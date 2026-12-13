% [Alien pure view (erlang) | 63 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xae_t15r_reg_struct/2, xae_t15r_proj_head_p/1, xae_t15r_map_rec_read/4, xae_t15r_raw_hook_p/2, xae_t15r_raw_hook/4, xae_t15r_static_hook_p/3, xae_t15r_static_hook/4, xae_t15r_chk_rec_targets/2, xae_t15r_ctx_ivs/2, xae_t15r_def_tpset/2, xae_t15r_chk_rigid_ret/5, xae_t15r_assoc_clash/5, xae_t15r_binder_word/1, xae_t15r_tgt_disp/1, xae_t15r_chk_optreq/3, xae_t15r_chk_missing/4, xae_t15r_chk_binding/3, xae_t15r_chk_mp_sigs/7, xae_t15r_strip_refine/3]).

%% Lowercase type parameter names of a struct header `(Name a !e ...)`, or nil for a plain `Name` header.
% local
xae_t15r_hdr_tps(Hdr, Acc) ->
    case (not (is_list(Hdr) andalso Hdr =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Hdr)) andalso (not al_null(al_car(Hdr)))) of
            true -> xae_t15r_hdr_tps(al_cdr(Hdr), al_cons(string:lowercase(al_str(al_car(Hdr))), Acc));
            false -> xae_t15r_hdr_tps(al_cdr(Hdr), Acc)
        end
    end.

%% Builds a lowercase name set from a list of strings.
% local
xae_t15r_str_set(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> xae_t15r_str_set(al_cdr(Xs), al_put(Acc, al_car(Xs), true))
    end.

%% Registers `__t15_acc:<struct>-<field>` -> `#(struct tparams field-type)` in `smap` for every typed field of a raw
%% `(struct ...)` / `(defstruct ...)` form, so the static record audit can type accessor results.
xae_t15r_reg_struct(F, Smap) ->
    Hdr = al_car(al_cdr(F)),
    Nsym = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> al_car(Hdr);
        false -> Hdr
    end,
    case (not (is_atom(Nsym) andalso (not (Nsym =:= nil orelse Nsym =:= [])))) of
        true -> Smap;
        false ->
            Nstr = string:lowercase(al_str(Nsym)),
            Tps = case (is_list(Hdr) andalso Hdr =/= []) of
                true -> xae_t15r_hdr_tps(al_cdr(Hdr), nil);
                false -> nil
            end,
            Tpset = xae_t15r_str_set(Tps, #{}),
            Fields = xae_defstruct_raw_fields(al_cdr(al_cdr(F)), Tpset, Smap),
            xae_t15r_reg_fields(Fields, Nstr, Tps, Smap)
    end.

%% Walks raw struct field specs, recording each `(field T)` accessor's declared type.
% local
% -spec xae_t15r_reg_fields(any(), string(), any(), any()) -> any().
xae_t15r_reg_fields(Fields, Nstr, Tps, Smap) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Smap;
        false ->
            Fs = al_car(Fields),
            xae_t15r_reg_fields(
                al_cdr(Fields),
                Nstr,
                Tps,
                case ((is_list(Fs) andalso Fs =/= []) andalso
                    is_atom(al_car(Fs)) andalso
                    (not al_null(al_car(Fs))) andalso
                    al_pairp(al_cdr(Fs))) of
                    true -> al_put(Smap, al_sym(("__t15_acc:" ++ Nstr ++ "-" ++ string:lowercase(al_str(al_car(Fs))))), al_vec([Nstr, Tps, al_car(al_cdr(Fs))]));
                    false -> Smap
                end
            )
    end.

%% True for builtin heads whose result type is a projection of a typed container argument.
% -spec xae_t15r_proj_head_p(string()) -> boolean().
xae_t15r_proj_head_p(H) ->
    ((H =:= "car") orelse
        (H =:= "cdr") orelse
        (H =:= "cadr") orelse
        (H =:= "cddr") orelse
        (H =:= "nth") orelse
        (H =:= "at") orelse
        (H =:= "elt") orelse
        (H =:= "vec-ref") orelse
        (H =:= "pvec-ref") orelse
        (H =:= "reverse") orelse
        (H =:= "list-head-or") orelse
        (H =:= "vec-get-or") orelse
        (H =:= "pvec-get-or")).

%% Expands a named type alias and strips any refinement wrapper from `ty`.
% local
xae_t15r_unalias(Ty, Smap) ->
    Et = case (is_atom(Ty) andalso
        (not (Ty =:= nil orelse Ty =:= [])) andalso
        (not al_null(maps:get(al_sym(("__typ_decl:" ++ string:lowercase(al_str(Ty)))), Smap, nil)))) of
        true -> xae_expand_type(Ty, Smap, #{}, #{}, #{});
        false -> Ty
    end,
    case ((is_list(Et) andalso Et =/= []) andalso al_truthy(xae_t12_refine_p(Et, Smap, #{}))) of
        true -> xae_t15r_unalias(al_car(Et), Smap);
        false -> Et
    end.

%% Normalizes a raw container type to `(kind . elem)` (`kind` one of "list", "vec", "pvec"), expanding a named alias
%% and stripping a refinement wrapper; returns nil for anything else (unknown, optional, map, or scalar types).
% local
xae_t15r_cont_of(Ty, Smap) ->
    Et = xae_t15r_unalias(Ty, Smap),
    case (not ((is_list(Et) andalso Et =/= []) andalso
        is_atom(al_car(Et)) andalso
        (not al_null(al_car(Et))) andalso
        al_pairp(al_cdr(Et)))) of
        true -> nil;
        false ->
            Hs = xae_unbang_type_str(al_car(Et)),
            case ((Hs =:= "list") orelse (Hs =:= "vec") orelse (Hs =:= "pvec")) of
                true -> al_cons(Hs, al_car(al_cdr(Et)));
                false -> nil
            end
    end.

%% Projection of a `(pair A B)` type for `car`/`cdr`/`cadr`/`cddr`, or nil when `cty` is not a pair.
% local
% -spec xae_t15r_pair_proj(string(), any(), any()) -> any().
xae_t15r_pair_proj(H, Cty, Smap) ->
    Et = xae_t15r_unalias(Cty, Smap),
    case ((is_list(Et) andalso Et =/= []) andalso
        al_truthy(xae_proper_list_p(Et)) andalso
        is_atom(al_car(Et)) andalso
        (not al_null(al_car(Et))) andalso
        (xae_unbang_type_str(al_car(Et)) =:= "pair") andalso
        (xae_proper_list_len_loop(al_cdr(Et), 0) =:= 2)) of
        true ->
            case (H =:= "car") of
                true -> al_car(al_cdr(Et));
                false -> case (H =:= "cdr") of
                    true -> al_nth(2, Et);
                    false -> case (H =:= "cadr") of
                        true -> xae_t15r_proj_res("car", al_nth(2, Et), Smap, nil);
                        false -> case (H =:= "cddr") of
                            true -> xae_t15r_proj_res("cdr", al_nth(2, Et), Smap, nil);
                            false -> nil
                        end
                    end
                end
            end;
        false -> nil
    end.

%% Element type of a `(tuple T0 T1 ...)` at literal integer index `idx` (negative indices count from end), or nil.
% local
% -spec xae_t15r_tuple_proj(string(), any(), any(), any()) -> any().
xae_t15r_tuple_proj(H, Cty, Idx, Smap) ->
    case (not (((H =:= "vec-ref") orelse (H =:= "at") orelse (H =:= "elt")) andalso
        is_number(Idx) andalso
        (not is_float(Idx)))) of
        true -> nil;
        false ->
            Et = xae_t15r_unalias(Cty, Smap),
            case ((is_list(Et) andalso Et =/= []) andalso
                al_truthy(xae_proper_list_p(Et)) andalso
                is_atom(al_car(Et)) andalso
                (not al_null(al_car(Et))) andalso
                (xae_unbang_type_str(al_car(Et)) =:= "tuple")) of
                true ->
                    Ts = al_cdr(Et),
                    N = xae_proper_list_len_loop(Ts, 0),
                    I = case (Idx < 0) of
                        true -> al_wrap((Idx + N));
                        false -> Idx
                    end,
                    case ((I >= 0) andalso (I < N)) of
                        true -> al_nth(I, Ts);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Keyword string `":k"` of a literal quoted keyword expression `':k`, or nil.
% local
xae_t15r_lit_kw(Arg) ->
    case ((is_list(Arg) andalso Arg =/= []) andalso
        is_atom(al_car(Arg)) andalso
        (not al_null(al_car(Arg))) andalso
        (string:lowercase(al_str(al_car(Arg))) =:= "quote") andalso
        al_pairp(al_cdr(Arg)) andalso
        is_atom(al_car(al_cdr(Arg))) andalso
        (not al_null(al_car(al_cdr(Arg))))) of
        true ->
            S = string:lowercase(al_str(al_car(al_cdr(Arg)))),
            case ((al_len(S) > 1) andalso (al_at(S, 0) =:= 58)) of
                true -> S;
                false -> nil
            end;
        false -> nil
    end.

%% Finds field descriptor `#(key opt-p ty)` matching keyword `k` in parsed record fields, or nil.
% local
% -spec xae_t15r_rec_find(any(), string()) -> any().
xae_t15r_rec_find(Flds, K) ->
    case (not (is_list(Flds) andalso Flds =/= [])) of
        true -> nil;
        false -> case (al_at(al_car(Flds), 0) =:= K) of
            true -> al_car(Flds);
            false -> xae_t15r_rec_find(al_cdr(Flds), K)
        end
    end.

%% Wraps `ty` in `(? ty)` unless it is already an option type.
% local
xae_t15r_wrap_opt(Ty, Smap) ->
    case (not al_null(xae_t15_unwrap_opt_ty(Ty, Smap, 0))) of
        true -> Ty;
        false -> ['?', Ty]
    end.

%% Raw surface type for `(get|map-get|get-or|map-get-or m k [d])` on a `(record ...)` or typed `(map K V)`.
% -spec xae_t15r_map_rec_read(string(), any(), any(), any()) -> any().
xae_t15r_map_rec_read(H, Args, Env, Ctx) ->
    IsOr = ((H =:= "get-or") orelse (H =:= "map-get-or")),
    N = xae_proper_list_len_loop(Args, 0),
    case (not (N =:= case al_truthy(IsOr) of
        true -> 3;
        false -> 2
    end)) of
        true -> nil;
        false ->
            Smap = al_at(Ctx, 0),
            Cty = xae_t15r_unalias(xae_t15_infer_raw_ty(al_car(Args), Env, Ctx), Smap),
            case al_truthy(xae_t15_record_form_p(Cty)) of
                true -> Kw = xae_t15r_lit_kw(al_car(al_cdr(Args))),
                Fld = case (Kw =:= nil orelse Kw =:= []) of
                    true -> nil;
                    false -> xae_t15r_rec_find(al_at(xae_t15_parse_record(Cty), 1), Kw)
                end,
                case (Fld =:= nil orelse Fld =:= []) of
                    true -> nil;
                    false ->
                        Ft = al_at(Fld, 2),
                        OptP = al_at(Fld, 1),
                        case (not al_truthy(OptP)) of
                            true -> Ft;
                            false -> case ((not al_truthy(IsOr)) orelse al_null(al_nth(2, Args))) of
                                true -> xae_t15r_wrap_opt(Ft, Smap);
                                false -> Dt = xae_t15_infer_raw_ty(al_nth(2, Args), Env, Ctx),
                                case ((Dt =:= nil orelse Dt =:= []) orelse (xae_t15_ty_norm_str(Dt) =:= xae_t15_ty_norm_str(Ft))) of
                                    true -> Ft;
                                    false -> nil
                                end
                            end
                        end
                end;
                false -> case ((is_list(Cty) andalso Cty =/= []) andalso
                    al_truthy(xae_proper_list_p(Cty)) andalso
                    is_atom(al_car(Cty)) andalso
                    (not al_null(al_car(Cty))) andalso
                    (xae_unbang_type_str(al_car(Cty)) =:= "map") andalso
                    (xae_proper_list_len_loop(al_cdr(Cty), 0) =:= 2)) of
                    true -> Vt = al_nth(2, Cty),
                    case ((not al_truthy(IsOr)) orelse al_null(al_nth(2, Args))) of
                        true -> xae_t15r_wrap_opt(Vt, Smap);
                        false -> Dt_1 = xae_t15_infer_raw_ty(al_nth(2, Args), Env, Ctx),
                        case ((Dt_1 =:= nil orelse Dt_1 =:= []) orelse
                            (xae_t15_ty_norm_str(Dt_1) =:= xae_t15_ty_norm_str(Vt))) of
                            true -> Vt;
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end
    end.

%% Container kind each projection head accepts: "seq" (list or vec) or exactly one of "list", "vec", "pvec".
% local
% -spec xae_t15r_proj_kind(string()) -> string().
xae_t15r_proj_kind(H) ->
    case ((H =:= "car") orelse
        (H =:= "cadr") orelse
        (H =:= "nth") orelse
        (H =:= "cdr") orelse
        (H =:= "cddr") orelse
        (H =:= "reverse") orelse
        (H =:= "list-head-or")) of
        true -> "list";
        false -> case ((H =:= "elt") orelse (H =:= "at")) of
            true -> "seq";
            false -> case ((H =:= "vec-ref") orelse (H =:= "vec-get-or")) of
                true -> "vec";
                false -> "pvec"
            end
        end
    end.

%% True when projection `h` accepts a container of kind `k`.
% local
% -spec xae_t15r_kind_ok_p(string(), string()) -> boolean().
xae_t15r_kind_ok_p(H, K) ->
    Pk = xae_t15r_proj_kind(H),
    ((Pk =:= K) orelse ((Pk =:= "seq") andalso (not (K =:= "pvec")))).

%% True for heads returning the container type itself rather than an element.
% local
% -spec xae_t15r_keep_cont_p(string()) -> boolean().
xae_t15r_keep_cont_p(H) ->
    ((H =:= "cdr") orelse (H =:= "cddr") orelse (H =:= "reverse")).

%% True for `*-get-or` heads whose literal `nil` default makes the result optional.
% local
% -spec xae_t15r_getor_p(string()) -> boolean().
xae_t15r_getor_p(H) ->
    ((H =:= "list-head-or") orelse (H =:= "vec-get-or") orelse (H =:= "pvec-get-or")).

%% Result raw type of a container projection `h` given the container's raw type `cty`: the element type for element
%% projections (`(? T)` for a `*-get-or` whose default `dflt-nil` is a literal nil), the list type itself for
%% `cdr`/`cddr`/`reverse`, or pair component projections; nil when the container type is unknown or of the wrong kind.
% local
% -spec xae_t15r_proj_res(string(), any(), any(), any()) -> any().
xae_t15r_proj_res(H, Cty, Smap, DfltNil) ->
    C = xae_t15r_cont_of(Cty, Smap),
    case (C =:= nil orelse C =:= []) of
        true -> xae_t15r_pair_proj(H, Cty, Smap);
        false -> case (not al_truthy(xae_t15r_kind_ok_p(H, al_car(C)))) of
            true -> nil;
            false -> case al_truthy(xae_t15r_keep_cont_p(H)) of
                true -> [list, al_cdr(C)];
                false -> case (al_truthy(DfltNil) andalso al_truthy(xae_t15r_getor_p(H))) of
                    true -> ['?', al_cdr(C)];
                    false -> al_cdr(C)
                end
            end
        end
    end.

%% Container argument of projection `h` (`nth` takes the index first), or nil when the arity does not fit.
% local
xae_t15r_proj_arg(H, Args) ->
    N = xae_proper_list_len_loop(Args, 0),
    case ((N =:= 1) andalso
        ((H =:= "car") orelse
            (H =:= "cdr") orelse
            (H =:= "cadr") orelse
            (H =:= "cddr") orelse
            (H =:= "reverse"))) of
        true -> al_car(Args);
        false -> case ((N =:= 2) andalso (H =:= "nth")) of
            true -> al_car(al_cdr(Args));
            false -> case ((N =:= 2) andalso
                ((H =:= "at") orelse
                    (H =:= "elt") orelse
                    (H =:= "vec-ref") orelse
                    (H =:= "pvec-ref") orelse
                    (H =:= "list-head-or"))) of
                true -> al_car(Args);
                false -> case ((N =:= 3) andalso ((H =:= "vec-get-or") orelse (H =:= "pvec-get-or"))) of
                    true -> al_car(Args);
                    false -> nil
                end
            end
        end
    end.

%% True when the `*-get-or` default (the last argument) is a literal nil.
% local
% -spec xae_t15r_dflt_nil_p(any()) -> boolean().
xae_t15r_dflt_nil_p(Args) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false -> case al_null(al_cdr(Args)) of
            true -> al_null(al_car(Args));
            false -> xae_t15r_dflt_nil_p(al_cdr(Args))
        end
    end.

%% Instantiates an accessor's declared field type for a generic struct from the argument's raw type `(S T ...)`;
%% a monomorphic struct returns the field type unchanged and an uninstantiable generic one returns nil.
% local
xae_t15r_acc_inst(Ent, Aty, Ctx) ->
    Tps = al_at(Ent, 1),
    case (Tps =:= nil orelse Tps =:= []) of
        true -> al_at(Ent, 2);
        false -> case ((is_list(Aty) andalso Aty =/= []) andalso
            is_atom(al_car(Aty)) andalso
            (not al_null(al_car(Aty))) andalso
            (string:lowercase(al_str(al_car(Aty))) =:= al_at(Ent, 0)) andalso
            (xae_proper_list_len_loop(al_cdr(Aty), 0) =:= xae_proper_list_len_loop(Tps, 0))) of
            true -> xae_t15_subst_and_proj(al_at(Ent, 2), xae_t15r_zip_map(Tps, al_cdr(Aty), #{}), Ctx, 0);
            false -> nil
        end
    end.

%% Zips parallel name and type lists into a substitution map.
% local
xae_t15r_zip_map(Ks, Vs, Acc) ->
    case ((not (is_list(Ks) andalso Ks =/= [])) orelse (not (is_list(Vs) andalso Vs =/= []))) of
        true -> Acc;
        false -> xae_t15r_zip_map(al_cdr(Ks), al_cdr(Vs), al_put(Acc, al_car(Ks), al_car(Vs)))
    end.

%% True when raw inference has a projection rule for call head `h`: a container projection builtin or a registered
%% struct accessor (callers have already ruled out local bindings and user definitions of `h`).
% -spec xae_t15r_raw_hook_p(string(), any()) -> boolean().
xae_t15r_raw_hook_p(H, Smap) ->
    case xae_t15r_proj_head_p(H) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_null(maps:get(al_sym(("__t15_acc:" ++ H)), Smap, nil)))
    end.

%% Raw surface type of a container projection or struct accessor call, or nil when the argument type is unknown.
% -spec xae_t15r_raw_hook(string(), any(), any(), any()) -> any().
xae_t15r_raw_hook(H, Args, Env, Ctx) ->
    Smap = al_at(Ctx, 0),
    case al_truthy(xae_t15r_proj_head_p(H)) of
        true -> Ca = xae_t15r_proj_arg(H, Args),
        case (Ca =:= nil orelse Ca =:= []) of
            true -> nil;
            false ->
                Cty = xae_t15_infer_raw_ty(Ca, Env, Ctx),
                Tt = case al_pairp(al_cdr(Args)) of
                    true -> xae_t15r_tuple_proj(H, Cty, al_car(al_cdr(Args)), Smap);
                    false -> nil
                end,
                case (not (Tt =:= nil orelse Tt =:= [])) of
                    true -> Tt;
                    false -> xae_t15r_getor_agree(H, xae_t15r_proj_res(H, Cty, Smap, xae_t15r_dflt_nil_p(Args)), Args, Env, Ctx)
                end
        end;
        false -> case (xae_proper_list_len_loop(Args, 0) =:= 1) of
            true -> xae_t15r_acc_inst(
                maps:get(al_sym(("__t15_acc:" ++ H)), Smap, nil),
                xae_t15_infer_raw_ty(al_car(Args), Env, Ctx),
                Ctx
            );
            false -> nil
        end
    end.

%% Keeps a `*-get-or` result type only when its non-nil default agrees with it (or has no inferred type); a default
%% of another type is the compiler's type error, so the result stays unknown rather than steering resolution.
% local
% -spec xae_t15r_getor_agree(string(), any(), any(), any(), any()) -> any().
xae_t15r_getor_agree(H, Rt, Args, Env, Ctx) ->
    case ((Rt =:= nil orelse Rt =:= []) orelse
        (not al_truthy(xae_t15r_getor_p(H))) orelse
        al_truthy(xae_t15r_dflt_nil_p(Args))) of
        true -> Rt;
        false ->
            Dt = xae_t15_infer_raw_ty(xae_t15r_last(Args), Env, Ctx),
            case ((Dt =:= nil orelse Dt =:= []) orelse (xae_t15_ty_norm_str(Dt) =:= xae_t15_ty_norm_str(Rt))) of
                true -> Rt;
                false -> nil
            end
    end.

%% True when the static audit types call head `h` by projection: it names the builtin or accessor itself.
% -spec xae_t15r_static_hook_p(string(), any(), any()) -> boolean().
xae_t15r_static_hook_p(H, Env, Ctx) ->
    case (not maps:is_key(H, Env)) of
        true ->
            case (not maps:is_key(H, al_at(Ctx, 4))) of
                true ->
                    xae_t15r_raw_hook_p(H, al_at(Ctx, 0));
                false -> nil
            end;
        false -> nil
    end.

%% Static audit type of a projection call: the element (or list) of a typed container argument's static type, or the
%% static form of an accessor's declared field type; arguments are audited first and unknown results stay `'any`.
% -spec xae_t15r_static_hook(string(), any(), any(), any()) -> any().
xae_t15r_static_hook(H, Args, Env, Ctx) ->
    Ca = case al_truthy(xae_t15r_proj_head_p(H)) of
        true -> xae_t15r_proj_arg(H, Args);
        false -> nil
    end,
    case (al_truthy(xae_t15r_proj_head_p(H)) andalso (not (Ca =:= nil orelse Ca =:= []))) of
        true ->
            xae_t15r_walk_others(Args, Ca, Env, Ctx),
            xae_t15r_static_proj(H, xae_t15_rec_expr_ty(Ca, Env, nil, Ctx), xae_t15r_dflt_nil_p(Args));
        false ->
            xae_t15r_walk_others(Args, nil, Env, Ctx),
            Rt = xae_t15_infer_raw_ty(al_cons(al_sym(H), Args), al_map_get_or(Env, '__raw_env', #{}), Ctx),
            case (Rt =:= nil orelse Rt =:= []) of
                true -> any;
                false -> xae_t15_static_ty(Rt, al_at(Ctx, 0), #{})
            end
    end.

%% Audits every argument except the container argument `skip` (already audited by the caller).
% local
xae_t15r_walk_others(Args, Skip, Env, Ctx) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false -> case ((not (Skip =:= nil orelse Skip =:= [])) andalso (al_car(Args) =:= Skip)) of
            true -> xae_t15r_walk_others(al_cdr(Args), nil, Env, Ctx);
            false -> xae_t15_rec_expr_ty(al_car(Args), Env, nil, Ctx),
            xae_t15r_walk_others(al_cdr(Args), Skip, Env, Ctx)
        end
    end.

%% Static projection of a container descriptor `#(cont kind elem)` mirroring `xae-t15r-proj-res`.
% local
% -spec xae_t15r_static_proj(string(), any(), any()) -> any().
xae_t15r_static_proj(H, St, DfltNil) ->
    case (not ((is_tuple(St) andalso element(1, St) =:= al_vec) andalso
        (al_len(St) >= 3) andalso
        (al_at(St, 0) =:= cont))) of
        true -> any;
        false -> case (not al_truthy(xae_t15r_kind_ok_p(H, al_at(St, 1)))) of
            true -> any;
            false -> case al_truthy(xae_t15r_keep_cont_p(H)) of
                true -> case (al_at(St, 1) =:= "list") of
                    true -> St;
                    false -> any
                end;
                false -> case (al_truthy(DfltNil) andalso al_truthy(xae_t15r_getor_p(H))) of
                    true -> al_vec([opt, al_at(St, 2)]);
                    false -> al_at(St, 2)
                end
            end
        end
    end.

%% Lowercase names of a parameterized impl's variables from `(a (b Trait ...) ...)`, as a set; malformed entries are
%% skipped here and reported by the impl's own validation.
% local
xae_t15r_ivars(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
            true -> xae_t15r_ivars(al_cdr(Xs), al_put(Acc, string:lowercase(al_str(al_car(Xs))), true));
            false -> case (al_pairp(al_car(Xs)) andalso
                is_atom(al_car(al_car(Xs))) andalso
                (not al_null(al_car(al_car(Xs))))) of
                true -> xae_t15r_ivars(al_cdr(Xs), al_put(Acc, string:lowercase(al_str(al_car(al_car(Xs)))), true));
                false -> xae_t15r_ivars(al_cdr(Xs), Acc)
            end
        end
    end.

%% Expands type aliases at the head of `ty` without validating it (unknown names stay as written), letting the impl
%% variables in `ivs` shadow aliases of the same name; depth-bounded so a cyclic alias cannot loop.
% local
% -spec xae_t15r_alias_head(any(), any(), any(), integer()) -> any().
xae_t15r_alias_head(Ty, Ivs, Smap, D) ->
    Hd = case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> Ty;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            al_truthy(xae_proper_list_p(Ty)) andalso
            is_atom(al_car(Ty)) andalso
            (not al_null(al_car(Ty)))) of
            true -> al_car(Ty);
            false -> nil
        end
    end,
    Low = case (Hd =:= nil orelse Hd =:= []) of
        true -> "";
        false -> string:lowercase(al_str(Hd))
    end,
    Al = case ((Hd =:= nil orelse Hd =:= []) orelse maps:is_key(Low, Ivs) orelse (D > 32)) of
        true -> nil;
        false -> maps:get(al_sym(("__typ_alias:" ++ Low)), Smap, nil)
    end,
    Args = case (is_list(Ty) andalso Ty =/= []) of
        true -> al_cdr(Ty);
        false -> nil
    end,
    case (Al =:= nil orelse Al =:= []) of
        true -> Ty;
        false -> case (not (xae_proper_list_len_loop(al_at(Al, 0), 0) =:= xae_proper_list_len_loop(Args, 0))) of
            true -> Ty;
            false -> xae_t15r_alias_head(
                xae_t15_subst_many(al_at(Al, 1), xae_t15r_zip_map(al_at(Al, 0), Args, #{})),
                Ivs,
                Smap,
                al_wrap((D + 1))
            )
        end
    end.

%% Rejects an impl whose target position is a structural record type, written directly or through an alias, with the
%% native compiler's exact diagnostic (`xa-trmp-chk-rec-targets`) before any other impl validation; returns `args`.
xae_t15r_chk_rec_targets(Args, Smap) ->
    Isp = case al_truthy(xae_t15_impl_par_form_p(Args)) of
        true ->
            (not al_truthy(xae_impl_plain_hdr_p(al_car(Args), Smap)));
        false -> nil
    end,
    Hdr = case al_truthy(Isp) of
        true -> al_car(al_cdr(Args));
        false -> case (is_list(Args) andalso Args =/= []) of
            true -> al_car(Args);
            false -> nil
        end
    end,
    Ivs = case al_truthy(Isp) of
        true -> xae_t15r_ivars(al_car(Args), #{});
        false -> #{}
    end,
    case ((is_list(Hdr) andalso Hdr =/= []) andalso al_truthy(xae_proper_list_p(Hdr))) of
        true ->
            xae_t15r_chk_rec_loop(al_cdr(Hdr), Ivs, Smap),
            Args;
        false -> Args
    end.

%% Walks the target positions for `xae-t15r-chk-rec-targets`.
% local
% -spec xae_t15r_chk_rec_loop(any(), any(), any()) -> boolean().
xae_t15r_chk_rec_loop(Tys, Ivs, Smap) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> true;
        false -> case al_truthy(xae_t15_record_form_p(xae_t15r_alias_head(al_car(Tys), Ivs, Smap, 0))) of
            true -> xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct");
            false -> xae_t15r_chk_rec_loop(al_cdr(Tys), Ivs, Smap)
        end
    end.

%% Returns the audit context extended with slot 5, the variable set of the parameterized impl whose `(a (b Trait) ...)`
%% list is `tpdecls`, so its method signatures read those variables as type variables, shadowing same-named aliases.
xae_t15r_ctx_ivs(Ctx, Tpdecls) ->
    case (Tpdecls =:= nil orelse Tpdecls =:= []) of
        true -> Ctx;
        false ->
            al_vec([
                al_at(Ctx, 0),
                al_at(Ctx, 1),
                al_at(Ctx, 2),
                al_at(Ctx, 3),
                al_at(Ctx, 4),
                xae_t15r_ivars(Tpdecls, #{})
            ])
    end.

%% A method's own type-parameter set merged with the enclosing impl's variables (audit context slot 5).
xae_t15r_def_tpset(Tpset, Ctx) ->
    Ivs = al_vec_get_or(Ctx, 5, #{}),
    xae_t15r_add_keys(maps:keys(Ivs), Tpset).

%% Adds every key of `ks` to set `m`.
% local
xae_t15r_add_keys(Ks, M) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> M;
        false -> xae_t15r_add_keys(al_cdr(Ks), al_put(M, al_car(Ks), true))
    end.

%% Rejects a definition whose declared scalar return type `want` receives a value whose type is one of its own rigid
%% type variables (as the compiler's generic body check does): some tail of the body infers to a variable of `tpset`.
% -spec xae_t15r_chk_rigid_ret(any(), any(), any(), any(), any()) -> boolean().
xae_t15r_chk_rigid_ret(Want, Body, Env, Tpset, Ctx) ->
    case (not (is_list(Want) andalso (is_list(Body) andalso Body =/= []))) of
        true -> true;
        false ->
            Tv = xae_t15r_rigid_tail(
                al_cons(progn, Body),
                al_map_get_or(Env, '__raw_env', #{}),
                Tpset,
                Ctx,
                0,
                maps:is_key("else", Env)
            ),
            case (Tv =:= nil orelse Tv =:= []) of
                true -> true;
                false -> xae_raise(("Type error: return expected " ++ Want ++ ", got " ++ Tv))
            end
    end.

%% Lowercase name of the first rigid type variable of `tpset` that a tail position of `e` (through `progn`, `let`,
%% `let*`, both `if` branches and every `cond` clause) has as its raw inferred type, or nil. `eb` is true while a
%% local binding named `else` is in scope, which makes an `(else ...)` clause an ordinary test.
% local
% -spec xae_t15r_rigid_tail(any(), any(), any(), any(), integer(), any()) -> any().
xae_t15r_rigid_tail(E, Renv, Tpset, Ctx, D, Eb) ->
    H = case ((is_list(E) andalso E =/= []) andalso
        al_truthy(xae_proper_list_p(E)) andalso
        is_atom(al_car(E)) andalso
        (not al_null(al_car(E)))) of
        true -> string:lowercase(al_str(al_car(E)));
        false -> ""
    end,
    case (D > 64) of
        true -> nil;
        false -> case ((H =:= "progn") andalso al_pairp(al_cdr(E))) of
            true -> xae_t15r_rigid_tail(xae_t15r_last(al_cdr(E)), Renv, Tpset, Ctx, al_wrap((D + 1)), Eb);
            false -> case (((H =:= "let") orelse (H =:= "let*")) andalso
                al_pairp(al_cdr(E)) andalso
                al_pairp(al_cdr(al_cdr(E)))) of
                true -> xae_t15r_rigid_tail(
                    xae_t15r_last(al_cdr(al_cdr(E))),
                    xae_t15_infer_let_env(al_car(al_cdr(E)), Renv, Renv, (H =:= "let*"), Ctx),
                    Tpset,
                    Ctx,
                    al_wrap((D + 1)),
                    case Eb of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xae_t15r_binds_else_p(al_car(al_cdr(E)))
                    end
                );
                false -> case ((H =:= "if") andalso (xae_proper_list_len_loop(al_cdr(E), 0) =:= 3)) of
                    true -> A = xae_t15r_rigid_tail(al_nth(2, E), Renv, Tpset, Ctx, al_wrap((D + 1)), Eb),
                    case (A =:= nil orelse A =:= []) of
                        true -> xae_t15r_rigid_tail(al_nth(3, E), Renv, Tpset, Ctx, al_wrap((D + 1)), Eb);
                        false -> A
                    end;
                    false -> case (H =:= "cond") of
                        true -> xae_t15r_rigid_cls(al_cdr(E), Renv, Tpset, Ctx, al_wrap((D + 1)), Eb);
                        false -> case (not (H =:= "")) of
                            true -> xae_t15r_tv_of(xae_t15_infer_raw_ty(E, Renv, Ctx), Tpset);
                            false -> case is_atom(E) of
                                true -> xae_t15r_tv_of(xae_t15_infer_raw_ty(E, Renv, Ctx), Tpset);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Checks the tail expression of each `cond` clause for `xae-t15r-rigid-tail`, stopping after an unconditional
%% `(t ...)` / `(else ...)` clause: the clauses after it are dead and the compiler does not type them. An `else`
%% test is unconditional only while no local binding named `else` is in scope (`eb`).
% local
% -spec xae_t15r_rigid_cls(any(), any(), any(), any(), integer(), any()) -> any().
xae_t15r_rigid_cls(Cls, Renv, Tpset, Ctx, D, Eb) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false ->
            A = case (al_pairp(al_car(Cls)) andalso al_pairp(al_cdr(al_car(Cls)))) of
                true -> xae_t15r_rigid_tail(xae_t15r_last(al_cdr(al_car(Cls))), Renv, Tpset, Ctx, D, Eb);
                false -> nil
            end,
            case (not (A =:= nil orelse A =:= [])) of
                true -> A;
                false -> case (al_pairp(al_car(Cls)) andalso al_truthy(xae_t15r_uncond_test_p(al_car(al_car(Cls)), Eb))) of
                    true -> nil;
                    false -> xae_t15r_rigid_cls(al_cdr(Cls), Renv, Tpset, Ctx, D, Eb)
                end
            end
    end.

%% True for a `cond` test that always holds: `t`, or `else` when no local binding named `else` shadows it.
% local
% -spec xae_t15r_uncond_test_p(any(), any()) -> boolean().
xae_t15r_uncond_test_p(C, Eb) ->
    ((C =:= true) orelse
        ((not al_truthy(Eb)) andalso
            is_atom(C) andalso
            (not (C =:= nil orelse C =:= [])) andalso
            (string:lowercase(al_str(C)) =:= "else"))).

%% True when a `let` / `let*` binding list (or a named `let`'s name) binds the name `else`.
% local
% -spec xae_t15r_binds_else_p(any()) -> boolean().
xae_t15r_binds_else_p(Bnds) ->
    case (is_atom(Bnds) andalso (not (Bnds =:= nil orelse Bnds =:= []))) of
        true -> (string:lowercase(al_str(Bnds)) =:= "else");
        false -> case (not (is_list(Bnds) andalso Bnds =/= [])) of
            true -> nil;
            false -> case al_truthy(xae_t15r_else_binder_p(al_car(Bnds))) of
                true -> true;
                false -> xae_t15r_binds_else_p(al_cdr(Bnds))
            end
        end
    end.

%% True when one binding `(else v)`, `((else T) v)` or a bare `else` names `else`.
% local
% -spec xae_t15r_else_binder_p(any()) -> boolean().
xae_t15r_else_binder_p(B) ->
    Lhs = case (is_list(B) andalso B =/= []) of
        true -> al_car(B);
        false -> B
    end,
    case ((is_list(Lhs) andalso Lhs =/= []) andalso
        is_atom(al_car(Lhs)) andalso
        (not al_null(al_car(Lhs)))) of
        true -> (string:lowercase(al_str(al_car(Lhs))) =:= "else");
        false -> case (is_atom(Lhs) andalso (not (Lhs =:= nil orelse Lhs =:= []))) of
            true -> (string:lowercase(al_str(Lhs)) =:= "else");
            false -> nil
        end
    end.

%% Lowercase name of raw type `rt` when it is a variable of `tpset`, else nil.
% local
xae_t15r_tv_of(Rt, Tpset) ->
    case (is_atom(Rt) andalso
        (not (Rt =:= nil orelse Rt =:= [])) andalso
        maps:is_key(string:lowercase(al_str(Rt)), Tpset)) of
        true -> string:lowercase(al_str(Rt));
        false -> nil
    end.

%% Last element of a proper list.
% local
xae_t15r_last(Xs) ->
    case al_pairp(al_cdr(Xs)) of
        true -> xae_t15r_last(al_cdr(Xs));
        false -> al_car(Xs)
    end.

%% Checks a new associated type name against the Section 3.2 namespace in the compiler's order and wording
%% (`xa-trat-chk-name`): builtin type, trait type parameter, declared type or alias, another trait's method or
%% associated type, then a duplicate in the same trait. Returns t when the name is free and raises otherwise.
% -spec xae_t15r_assoc_clash(string(), string(), any(), any(), any()) -> boolean().
xae_t15r_assoc_clash(Anm, Tname, Tpset, Smap, Seen) ->
    Base = xae_base_name(Anm),
    Mt = xae_trait_of_method(Anm, Smap),
    Oat = maps:get(al_sym(("__trait_at:" ++ Anm)), Smap, nil),
    What = case (al_truthy(xae_known_type_sym_p(al_sym(Base))) orelse (Base =:= "record")) of
        true -> ("builtin type " ++ Base);
        false -> case maps:is_key(Anm, Tpset) of
            true -> ("type parameter " ++ Anm);
            false -> case ((not al_null(maps:get(al_sym(("__stype:" ++ Anm)), Smap, nil))) orelse
                (not al_null(maps:get(al_sym(("__dtype:" ++ Anm)), Smap, nil))) orelse
                (not al_null(xae_lookup_alias(Anm, Smap)))) of
                true -> ("type " ++ Anm);
                false -> case (not (Mt =:= nil orelse Mt =:= [])) of
                    true -> ("trait " ++ string:lowercase(al_str(Mt)));
                    false -> case (not (Oat =:= nil orelse Oat =:= [])) of
                        true -> ("trait " ++ string:lowercase(al_str(al_at(Oat, 0))));
                        false -> case maps:is_key(Anm, Seen) of
                            true -> xae_raise(("Trait error: duplicate associated type " ++ Anm ++ " in trait " ++ Tname));
                            false -> ""
                        end
                    end
                end
            end
        end
    end,
    case (What =:= "") of
        true -> true;
        false -> xae_raise(("Trait error: associated type " ++ Anm ++ " of trait " ++ Tname ++ " collides with " ++ What))
    end.

%% Binder wording of the compiler's unguarded record cast diagnostic (`xa-gtrec-chk-binder-cast`) for an audit flow
%% context: `let binder`, `bind binder`, or `setq`.
% -spec xae_t15r_binder_word(atom()) -> string().
xae_t15r_binder_word(K) ->
    case (K =:= bind) of
        true -> "bind binder";
        false -> case (K =:= setq) of
            true -> "setq";
            false -> "let binder"
        end
    end.

%% Compiler-style display of an impl's target tuple for diagnostics: the lone target as written, or the whole tuple.
% -spec xae_t15r_tgt_disp(any()) -> string().
xae_t15r_tgt_disp(Targets) ->
    string:lowercase(xae_format_sexp(
    case ((is_list(Targets) andalso Targets =/= []) andalso al_null(al_cdr(Targets))) of
        true -> al_car(Targets);
        false -> Targets
    end
)).

%% Rejects the first expected required key that the actual record only has as optional.
% -spec xae_t15r_chk_optreq(any(), any(), any()) -> boolean().
xae_t15r_chk_optreq(Ks, AFm, EFm) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> true;
        false -> case (maps:is_key(al_car(Ks), AFm) andalso
            (not al_truthy(al_at(maps:get(al_car(Ks), EFm, nil), 0))) andalso
            al_truthy(al_at(maps:get(al_car(Ks), AFm, nil), 0))) of
            true -> xae_raise(("Type error: optional record key " ++ al_car(Ks) ++ " cannot satisfy required key " ++ al_car(Ks)));
            false -> xae_t15r_chk_optreq(al_cdr(Ks), AFm, EFm)
        end
    end.

%% Rejects the first expected key absent from the actual record: a required one always, an optional one when the
%% open actual might hold it at another type.
% -spec xae_t15r_chk_missing(any(), any(), any(), any()) -> boolean().
xae_t15r_chk_missing(Ks, ACl, AFm, EFm) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> true;
        false -> case maps:is_key(al_car(Ks), AFm) of
            true -> xae_t15r_chk_missing(al_cdr(Ks), ACl, AFm, EFm);
            false -> case (not al_truthy(al_at(maps:get(al_car(Ks), EFm, nil), 0))) of
                true -> xae_raise(("Type error: record is missing required key " ++ al_car(Ks)));
                false -> case (not al_truthy(ACl)) of
                    true -> xae_raise(("Type error: open record may hold key " ++ al_car(Ks) ++ " at another type"));
                    false -> xae_t15r_chk_missing(al_cdr(Ks), ACl, AFm, EFm)
                end
            end
        end
    end.

%% Rejects an associated type binding that names a variable the impl cannot declare, with the compiler's wording and
%% walk order (`xa-trat-chk-bind-loop`): an effect variable such as `!e`, a row variable after `&open`, a symbolic
%% `vec` length, or a constructor head that is neither builtin nor declared (`(i64 str)`, `(Foo i64)`). A `fn`
%% parameter list is a list of types. Uniqueness annotations and plain symbols are left to the regular validation.
% -spec xae_t15r_chk_binding(any(), any(), any()) -> boolean().
xae_t15r_chk_binding(X, Whole, Smap) ->
    H = case ((is_list(X) andalso X =/= []) andalso
        al_truthy(xae_proper_list_p(X)) andalso
        is_atom(al_car(X)) andalso
        (not al_null(al_car(X)))) of
        true -> string:lowercase(al_str(al_car(X)));
        false -> ""
    end,
    case (is_atom(X) andalso al_truthy(xae_eff_sym_shape_p(X))) of
        true -> Base = xae_unbang_type_str(X),
        case ((Base =:= "pure") orelse al_truthy(xae_cap_name_valid_p(Base))) of
            true -> true;
            false -> xae_t15r_undeclared(Whole, X)
        end;
        false -> case ((H =:= "") orelse (H =:= "quote") orelse (al_at(H, 0) =:= 33)) of
            true -> true;
            false -> case ((H =:= "fn") orelse (H =:= "function")) of
                true -> case al_pairp(al_car(al_cdr(X))) of
                    true -> xae_t15r_chk_binding_list(al_car(al_cdr(X)), Whole, Smap);
                    false -> xae_t15r_chk_binding(al_car(al_cdr(X)), Whole, Smap)
                end,
                xae_t15r_chk_binding_list(al_cdr(al_cdr(X)), Whole, Smap);
                false -> case al_truthy(xae_t15_record_head_p(H)) of
                    true -> xae_t15r_chk_binding_rec(al_cdr(X), Whole, Smap);
                    false -> case ((H =:= "dyn") andalso (xae_proper_list_len_loop(X, 0) =:= 2)) of
                        true -> xae_t15r_chk_binding_dyn(al_car(al_cdr(X)), Whole, Smap);
                        false -> case (not al_null(xae_t15r_vecn_len(X, H))) of
                            true -> N = al_car(xae_t15r_vecn_len(X, H)),
                            case (not (is_number(N) andalso (not is_float(N)) andalso (N >= 0) andalso (N =< 1048576))) of
                                true -> xae_t15r_undeclared(Whole, N);
                                false -> case (H =:= "vec") of
                                    true -> xae_t15r_chk_binding(al_car(al_cdr(X)), Whole, Smap);
                                    false -> true
                                end
                            end;
                            false -> case al_truthy(xae_t15r_bind_head_ok_p(H, Smap)) of
                                true -> xae_t15r_chk_binding_list(al_cdr(X), Whole, Smap);
                                false -> xae_t15r_undeclared(Whole, al_car(X))
                            end
                        end
                    end
                end
            end
        end
    end.

%% Length slot of a length-indexed vector type, as the compiler's `xa-vecn-parse` reads one: `(list N)` for
%% `(vec T N)` or a packed `(f64-vec N)` / `(i64-vec N)` / `(f32-vec N)` / `(i32-vec N)` / `(u8-vec N)` whose `N` is an
%% integer literal or a plausible length name, else nil.
% local
% -spec xae_t15r_vecn_len(any(), string()) -> any().
xae_t15r_vecn_len(X, H) ->
    N = xae_proper_list_len_loop(X, 0),
    case ((H =:= "vec") andalso (N =:= 3) andalso al_truthy(xae_t15r_len_arg_p(al_nth(2, X)))) of
        true -> [al_nth(2, X)];
        false -> case (((H =:= "f64-vec") orelse
                (H =:= "i64-vec") orelse
                (H =:= "f32-vec") orelse
                (H =:= "i32-vec") orelse
                (H =:= "u8-vec")) andalso
            (N =:= 2) andalso
            al_truthy(xae_t15r_len_arg_p(al_car(al_cdr(X))))) of
            true -> [al_car(al_cdr(X))];
            false -> nil
        end
    end.

%% True for a value that may sit in a vector length slot (`xa-vecn-len-arg-p`): an integer literal, or a symbol that
%% is not an effect token, a reserved builtin type name or a numeric type name.
% local
% -spec xae_t15r_len_arg_p(any()) -> boolean().
xae_t15r_len_arg_p(X) ->
    case is_number(X) of
        true -> (not is_float(X));
        false -> case (not (is_atom(X) andalso (not (X =:= nil orelse X =:= [])))) of
            true -> nil;
            false -> S = string:lowercase(al_str(X)),
            (not ((al_len(S) =:= 0) orelse
    (al_at(S, 0) =:= 33) orelse
    al_truthy(xae_t15r_reserved_type_name_p(S))))
        end
    end.

%% The compiler's reserved builtin type names (`xa-builtin-type-name-p`) plus the numeric names `num` / `number`.
% local
% -spec xae_t15r_reserved_type_name_p(string()) -> boolean().
xae_t15r_reserved_type_name_p(S) ->
    maps:is_key(S, xae_t15r_str_set(
    [
        "any",
        "t",
        "nil",
        "_",
        "i64",
        "int",
        "fixnum",
        "f64",
        "float",
        "bool",
        "boolean",
        "str",
        "string",
        "sym",
        "symbol",
        "slice",
        "strbuf",
        "f64-vec",
        "i64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec",
        "vec",
        "vector",
        "pvec",
        "map",
        "pid",
        "pair",
        "list",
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
        "future",
        "or",
        "record",
        "num",
        "number"
    ],
    #{}
)).

%% Raises the compiler's undeclared-variable diagnostic for associated type binding `whole`.
% local
xae_t15r_undeclared(Whole, X) ->
    xae_raise(
        ("Type error: associated type binding " ++ xae_format_sexp(Whole) ++ " names undeclared variable " ++ string:lowercase(case is_list(X) of
            true -> X;
            false -> xae_format_sexp(X)
        end))
    ).

%% Walks the elements of a compound binding type for `xae-t15r-chk-binding`.
% local
% -spec xae_t15r_chk_binding_list(any(), any(), any()) -> boolean().
xae_t15r_chk_binding_list(Xs, Whole, Smap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false ->
            xae_t15r_chk_binding(al_car(Xs), Whole, Smap),
            xae_t15r_chk_binding_list(al_cdr(Xs), Whole, Smap)
    end.

%% Walks a `(dyn spec)` associated type binding: verifies the trait exists and checks effect and `(= (A) Ty)` args.
% local
% -spec xae_t15r_chk_binding_dyn(any(), any(), any()) -> boolean().
xae_t15r_chk_binding_dyn(Spec, Whole, Smap) ->
    case (is_atom(Spec) andalso (not (Spec =:= nil orelse Spec =:= []))) of
        true -> Tn = string:lowercase(al_str(Spec)),
        case al_null(maps:get(al_sym(("__trait:" ++ Tn)), Smap, nil)) of
            true -> xae_raise(("Type error: unknown trait " ++ Tn ++ " in a dyn type"));
            false -> true
        end;
        false -> case ((is_list(Spec) andalso Spec =/= []) andalso
            al_truthy(xae_proper_list_p(Spec)) andalso
            is_atom(al_car(Spec)) andalso
            (not al_null(al_car(Spec)))) of
            true -> Tn_1 = string:lowercase(al_str(al_car(Spec))),
            case al_null(maps:get(al_sym(("__trait:" ++ Tn_1)), Smap, nil)) of
                true -> xae_raise(("Type error: unknown trait " ++ Tn_1 ++ " in a dyn type"));
                false -> xae_t15r_chk_binding_dyn_args(al_cdr(Spec), Whole, Smap)
            end;
            false -> xae_raise(("Type error: malformed dyn type " ++ xae_format_sexp(Spec)))
        end
    end.

%% Checks effect arguments and `(= (A) Ty)` bindings inside a `(dyn (Trait ...))` associated type binding.
% local
% -spec xae_t15r_chk_binding_dyn_args(any(), any(), any()) -> boolean().
xae_t15r_chk_binding_dyn_args(Xs, Whole, Smap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false ->
            A = al_car(Xs),
            case ((is_list(A) andalso A =/= []) andalso
                al_truthy(xae_proper_list_p(A)) andalso
                (xae_proper_list_len_loop(A, 0) =:= 3) andalso
                is_atom(al_car(A)) andalso
                (not al_null(al_car(A))) andalso
                (al_str(al_car(A)) =:= "=")) of
                true -> xae_t15r_chk_binding(al_nth(2, A), Whole, Smap);
                false -> case (is_list(A) andalso A =/= []) of
                    true -> xae_t15r_chk_binding_list(A, Whole, Smap);
                    false -> xae_t15r_chk_binding(A, Whole, Smap)
                end
            end,
            xae_t15r_chk_binding_dyn_args(al_cdr(Xs), Whole, Smap)
    end.

%% Walks the arguments of a `record` binding type: a row variable after `&open` is undeclared, field types are walked.
% local
% -spec xae_t15r_chk_binding_rec(any(), any(), any()) -> boolean().
xae_t15r_chk_binding_rec(Xs, Whole, Smap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false -> case (is_atom(al_car(Xs)) andalso (string:lowercase(al_str(al_car(Xs))) =:= "&open")) of
            true -> case (al_pairp(al_cdr(Xs)) andalso
                is_atom(al_car(al_cdr(Xs))) andalso
                (not al_null(al_car(al_cdr(Xs))))) of
                true -> xae_t15r_undeclared(Whole, al_car(al_cdr(Xs)));
                false -> true
            end;
            false -> case al_pairp(al_car(Xs)) of
                true -> xae_t15r_chk_binding_list(al_cdr(al_car(Xs)), Whole, Smap),
                xae_t15r_chk_binding_rec(al_cdr(Xs), Whole, Smap);
                false -> xae_t15r_chk_binding_rec(al_cdr(Xs), Whole, Smap)
            end
        end
    end.

%% True for a constructor head a binding may apply: a builtin constructor (the compiler's `xa-builtin-type-ctor-p`)
%% or a declared struct, data type, alias or associated type.
% local
% -spec xae_t15r_bind_head_ok_p(string(), any()) -> boolean().
xae_t15r_bind_head_ok_p(H, Smap) ->
    ((H =:= "vec") orelse
        (H =:= "list") orelse
        (H =:= "pvec") orelse
        (H =:= "map") orelse
        (H =:= "pair") orelse
        (H =:= "values") orelse
        (H =:= "struct") orelse
        (H =:= "?") orelse
        (H =:= "tuple") orelse
        (H =:= "future") orelse
        (H =:= "pid") orelse
        (H =:= "or") orelse
        (not al_null(maps:get(al_sym(("__typ_decl:" ++ H)), Smap, nil))) orelse
        (not al_null(maps:get(al_sym(("__trait_at:" ++ H)), Smap, nil))) orelse
        (not al_null(xae_lookup_alias(H, Smap)))).

%% Checks each method of a Wave-T15 impl against the trait signature instantiated at the impl's targets, as the
%% compiler's `xa-tr-chk-params` and return check do: the trait type is alias-expanded with the trait parameters
%% shadowing aliases, then instantiated through `submap`, and the impl type is expanded with the impl variables `btp`
%% shadowing aliases. Positions whose trait type mentions an associated projection are left to resolution.
% -spec xae_t15r_chk_mp_sigs(any(), any(), string(), string(), any(), any(), any()) -> boolean().
xae_t15r_chk_mp_sigs(Dfs, Trec, Tname, Disp, Submap, Btp, Smap) ->
    case (not (is_list(Dfs) andalso Dfs =/= [])) of
        true -> true;
        false ->
            D = al_car(Dfs),
            Rec = case ((is_list(D) andalso D =/= []) andalso
                al_truthy(xae_proper_list_p(D)) andalso
                al_pairp(al_cdr(D)) andalso
                is_atom(al_car(al_cdr(D))) andalso
                (not al_null(al_car(al_cdr(D))))) of
                true -> xae_trait_method_rec(al_at(Trec, 2), string:lowercase(al_str(al_car(al_cdr(D)))));
                false -> nil
            end,
            case ((Rec =:= nil orelse Rec =:= []) orelse (not al_pairp(al_cdr(al_cdr(D))))) of
                true -> xae_t15r_chk_mp_sigs(al_cdr(Dfs), Trec, Tname, Disp, Submap, Btp, Smap);
                false ->
                    Mlow = al_at(Rec, 0),
                    Ttps = xae_t15r_str_set(xae_t15_trec_tps(Trec), #{}),
                    After = al_cdr(al_cdr(al_cdr(D))),
                    xae_t15r_chk_mp_params(al_nth(2, D), al_at(Rec, 1), Mlow, Tname, Disp, Ttps, Submap, Btp, Smap),
                    case (al_truthy(xae_return_arrow_p(After)) andalso al_pairp(al_cdr(After))) of
                        true ->
                            xae_t15r_chk_mp_one(
                                al_car(xae_split_ret_refinement(al_car(al_cdr(After)), Smap, Btp)),
                                al_car(xae_split_ret_refinement(al_at(Rec, 2), Smap, Ttps)),
                                ("method " ++ Mlow),
                                "must return",
                                Tname,
                                Disp,
                                Ttps,
                                Submap,
                                Btp,
                                Smap,
                                true
                            );
                        false -> true
                    end,
                    xae_t15r_chk_mp_sigs(al_cdr(Dfs), Trec, Tname, Disp, Submap, Btp, Smap)
            end
    end.

%% Checks impl parameters `ps` against trait parameter signatures `sigs` position by position.
% local
% -spec xae_t15r_chk_mp_params(any(), any(), string(), string(), string(), any(), any(), any(), any()) -> boolean().
xae_t15r_chk_mp_params(Ps, Sigs, Mlow, Tname, Disp, Ttps, Submap, Btp, Smap) ->
    case ((not (is_list(Ps) andalso Ps =/= [])) orelse (not (is_list(Sigs) andalso Sigs =/= []))) of
        true -> true;
        false -> case (not (al_pairp(al_car(Ps)) andalso
            is_atom(al_car(al_car(Ps))) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            al_pairp(al_car(Sigs)) andalso
            al_pairp(al_cdr(al_car(Sigs))))) of
            true -> xae_t15r_chk_mp_params(al_cdr(Ps), al_cdr(Sigs), Mlow, Tname, Disp, Ttps, Submap, Btp, Smap);
            false -> xae_t15r_chk_mp_one(
                al_car(al_cdr(al_car(Ps))),
                al_car(al_cdr(al_car(Sigs))),
                ("parameter " ++ string:lowercase(al_str(al_car(al_car(Ps)))) ++ " of method " ++ Mlow),
                "must have type",
                Tname,
                Disp,
                Ttps,
                Submap,
                Btp,
                Smap,
                nil
            ),
            xae_t15r_chk_mp_params(al_cdr(Ps), al_cdr(Sigs), Mlow, Tname, Disp, Ttps, Submap, Btp, Smap)
        end
    end.

%% Compares one impl signature type with the instantiated trait type (effect arguments covariant, as for N = 1).
% local
% -spec xae_t15r_chk_mp_one(any(), any(), string(), string(), string(), string(), any(), any(), any(), any(), boolean()) -> boolean().
xae_t15r_chk_mp_one(Actual, Expected, Pre, Verb, Tname, Disp, Ttps, Submap, Btp, Smap, IsRet) ->
    case (al_truthy(xae_t15_has_open_ty_p(Expected, #{}, Smap)) orelse
        (not al_truthy(xae_type_tree_proper_p([Actual]))) orelse
        (not al_truthy(xae_type_tree_proper_p([Expected])))) of
        true -> true;
        false ->
            Want = xae_impl_sig_type(
                xae_t15_subst_many(
                    xae_expand_type(xae_t15r_strip_refine(Expected, Smap, Ttps), Smap, Ttps, #{}, #{}),
                    Submap
                ),
                Smap,
                Btp
            ),
            Got = xae_impl_sig_type(xae_t15r_strip_refine(Actual, Smap, Btp), Smap, Btp),
            case al_truthy(case al_truthy(IsRet) of
                true -> xae_ty_flows_p(Got, Want, Smap);
                false -> xae_ty_flows_p(Want, Got, Smap)
            end) of
                true -> true;
                false -> xae_raise(("Impl error: " ++ Pre ++ " of trait " ++ Tname ++ " for " ++ Disp ++ " " ++ Verb ++ " " ++ xae_format_sexp(Want)))
            end
    end.

%% Base type of an inline refinement type `(T v pred)` (the refinement is a contract, not part of the signature the
%% impl checks compare, as the compiler's refinement desugaring leaves it); any other type is returned unchanged.
xae_t15r_strip_refine(Ty, Smap, Tpset) ->
    case al_truthy(xae_t12_refine_p(Ty, Smap, Tpset)) of
        true -> al_car(Ty);
        false -> Ty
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

