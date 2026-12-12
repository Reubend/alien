% [Alien pure view (erlang) | 47 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xan_t21a_present_p/2, xan_t21a_nom_pred_target/3, xan_t21a_eval_nom_pred/6, xan_t21a_desugar/1, xan_t21a_nominal_scalars/1]).

%% True when `f` is a raw `(newtype ...)` or `(macros/newtype ...)` declaration (or `<alias>/newtype`).
% local
% -spec xan_t21a_raw_head_p(any(), any()) -> boolean().
xan_t21a_raw_head_p(F, Aliases) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(F)) of
                true ->
                    case is_atom(al_car(F)) of
                        true ->
                            case (not al_null(al_car(F))) of
                                true ->
                                    begin
                                        H = string:lowercase(al_str(al_car(F))),
                                        ((H =:= "newtype") orelse
                                            (H =:= "macros/newtype") orelse
                                            ((not (Aliases =:= nil orelse Aliases =:= [])) andalso maps:is_key(H, Aliases)))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `f` is a compiler `--macroexpand` carrier `(struct hdr (field (__xa_ntbase base)))`
%% or post-refinement-desugar carrier `(struct hdr (field (__xa_ntbase base) pred ...))`.
% local
% -spec xan_t21a_carrier_p(any()) -> boolean().
xan_t21a_carrier_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(F)) of
                true ->
                    case (xan_proper_list_len(F) =:= 3) of
                        true ->
                            case is_atom(al_car(F)) of
                                true ->
                                    case ((al_car(F) =:= struct) orelse (al_car(F) =:= defstruct)) of
                                        true ->
                                            begin
                                                Fld = al_nth(2, F),
                                                case (is_list(Fld) andalso Fld =/= []) of
                                                    true ->
                                                        case al_truthy(xan_proper_list_p(Fld)) of
                                                            true ->
                                                                case (xan_proper_list_len(Fld) >= 2) of
                                                                    true ->
                                                                        case is_atom(al_car(Fld)) of
                                                                            true ->
                                                                                case (not al_null(al_car(Fld))) of
                                                                                    true ->
                                                                                        begin
                                                                                            Bt = al_car(al_cdr(Fld)),
                                                                                            case (is_list(Bt) andalso Bt =/= []) of
                                                                                                true ->
                                                                                                    case al_truthy(xan_proper_list_p(Bt)) of
                                                                                                        true ->
                                                                                                            ((xan_proper_list_len(Bt) =:= 2) andalso
                                                                                                                is_atom(al_car(Bt)) andalso
                                                                                                                (string:lowercase(al_str(al_car(Bt))) =:= "__xa_ntbase"));
                                                                                                        false -> nil
                                                                                                    end;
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
        false -> nil
    end.

%% Collects `"<alias>/newtype"` keys from `(import macros :as <alias>)` forms in the current scope.
% local
xan_t21a_macro_aliases(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            xan_t21a_macro_aliases(
                al_cdr(Forms),
                case ((is_list(F) andalso F =/= []) andalso
                    al_truthy(xan_proper_list_p(F)) andalso
                    (xan_proper_list_len(F) >= 4) andalso
                    is_atom(al_car(F)) andalso
                    (string:lowercase(al_str(al_car(F))) =:= "import") andalso
                    is_atom(al_nth(1, F)) andalso
                    (string:lowercase(al_str(al_nth(1, F))) =:= "macros") andalso
                    is_atom(al_nth(2, F)) andalso
                    (string:lowercase(al_str(al_nth(2, F))) =:= ":as") andalso
                    is_atom(al_nth(3, F)) andalso
                    (not al_null(al_nth(3, F)))) of
                    true -> al_put(Acc, (string:lowercase(al_str(al_nth(3, F))) ++ "/newtype"), true);
                    false -> Acc
                end
            )
    end.

%% Fast-path check: true when `forms` (top-level or directly inside any `(module ...)`) contains a newtype or carrier.
% -spec xan_t21a_present_p(any(), any()) -> boolean().
xan_t21a_present_p(Forms, Aliases) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case (al_truthy(xan_t21a_raw_head_p(al_car(Forms), Aliases)) orelse
            al_truthy(xan_t21a_carrier_p(al_car(Forms)))) of
            true -> true;
            false -> case (al_pairp(al_car(Forms)) andalso
                al_truthy(xan_proper_list_p(al_car(Forms))) andalso
                (al_car(al_car(Forms)) =:= module) andalso
                al_pairp(al_cdr(al_car(Forms))) andalso
                al_truthy(begin
                    Mb = al_cdr(al_cdr(al_car(Forms))),
                    xan_t21a_present_p(Mb, xan_t21a_macro_aliases(Mb, Aliases))
                end)) of
                true -> true;
                false -> xan_t21a_present_p(al_cdr(Forms), Aliases)
            end
        end
    end.

%% Reserved type names that a newtype declaration cannot shadow (matching Section 2.2 / lib/macros.aln).
% local
% -spec xan_t21a_reserved_type_p(string()) -> boolean().
xan_t21a_reserved_type_p(S) ->
    case xan_builtin_type_name_p(S) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((S =:= "or") orelse
                (S =:= "?") orelse
                (S =:= "tuple") orelse
                (S =:= "fn") orelse
                (S =:= "function") orelse
                (S =:= "record") orelse
                (S =:= "!record") orelse
                (S =:= "values") orelse
                (S =:= "dyn") orelse
                (S =:= "t") orelse
                (S =:= "nil") orelse
                (S =:= "_") orelse
                (S =:= "newtype"))
    end.

%% True for a valid newtype name symbol (plain identifier, not reserved, not keyword or `!`/`&`-prefixed).
% local
% -spec xan_t21a_valid_type_name_p(any()) -> boolean().
xan_t21a_valid_type_name_p(S) ->
    case is_atom(S) of
        true ->
            case (not (S =:= nil orelse S =:= [])) of
                true ->
                    case (not (S =:= true)) of
                        true ->
                            begin
                                Low = string:lowercase(al_str(S)),
                                ((al_len(Low) > 0) andalso
                                    (not (al_at(Low, 0) =:= 58)) andalso
                                    (not (al_at(Low, 0) =:= 33)) andalso
                                    (not (al_at(Low, 0) =:= 38)) andalso
                                    (not al_truthy(xan_t21a_reserved_type_p(Low))))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True for a valid newtype parameter: plain type variable `a` or effect variable `!e` (not a capability or FBIP base).
% local
% -spec xan_t21a_valid_tparam_p(any()) -> boolean().
xan_t21a_valid_tparam_p(P) ->
    case is_atom(P) of
        true ->
            case (not (P =:= nil orelse P =:= [])) of
                true ->
                    case (not (P =:= true)) of
                        true ->
                            begin
                                Low = string:lowercase(al_str(P)),
                                case (al_len(Low) =:= 0) of
                                    true -> nil;
                                    false -> case (al_at(Low, 0) =:= 33) of
                                        true -> Rest = al_sub(Low, 1, al_len(Low)),
                                        ((al_len(Rest) > 0) andalso
                                            (not (Rest =:= "pure")) andalso
                                            (not (Rest =:= "unique")) andalso
                                            (not al_truthy(xan_bang_base_p(Rest))) andalso
                                            (not (Rest =:= "strbuf")) andalso
                                            (not al_truthy(member(Rest, ["io", "fs", "fs-ro", "fs-rw", "net", "exec", "actors", "jit", "try", "dyn", "ffi"]))));
                                        false -> ((not (al_at(Low, 0) =:= 58)) andalso
                                            (not (al_at(Low, 0) =:= 38)) andalso
                                            (not al_truthy(xan_t21a_reserved_type_p(Low))))
                                    end
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Validates a non-empty list of newtype type parameters with no duplicates.
% local
% -spec xan_t21a_chk_tparams(any(), any()) -> xan_respair().
xan_t21a_chk_tparams(Tps, Seen) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> al_cons(true, true);
        false -> case (not (is_list(Tps) andalso Tps =/= [])) of
            true -> al_cons(nil, "newtype: invalid type header");
            false -> case (not al_truthy(xan_t21a_valid_tparam_p(al_car(Tps)))) of
                true -> al_cons(nil, ("newtype: invalid type parameter " ++ al_str(al_car(Tps))));
                false -> case maps:is_key(string:lowercase(al_str(al_car(Tps))), Seen) of
                    true -> al_cons(nil, ("newtype: duplicate type parameter " ++ al_str(al_car(Tps))));
                    false -> xan_t21a_chk_tparams(al_cdr(Tps), al_put(Seen, string:lowercase(al_str(al_car(Tps))), true))
                end
            end
        end
    end.

%% Validates a newtype header `Name` or `(Name tparam ...)`, returning `(cons t (cons name tparams))`.
% local
% -spec xan_t21a_chk_hdr(any()) -> xan_respair().
xan_t21a_chk_hdr(Hdr) ->
    case is_atom(Hdr) of
        true -> case al_truthy(xan_t21a_valid_type_name_p(Hdr)) of
            true -> [true | [Hdr]];
            false -> al_cons(nil, ("newtype: invalid type name " ++ al_str(Hdr)))
        end;
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso al_truthy(xan_proper_list_p(Hdr))) of
            true -> case (not al_truthy(xan_t21a_valid_type_name_p(al_car(Hdr)))) of
                true -> al_cons(nil, ("newtype: invalid type name " ++ al_str(al_car(Hdr))));
                false -> case al_null(al_cdr(Hdr)) of
                    true -> al_cons(nil, ("newtype: generic type header expects at least 1 type parameter " ++ al_str(Hdr)));
                    false -> xan_let_ok(
                        (a__ok(xan_t21a_chk_tparams(al_cdr(Hdr), #{})))(),
                        [true | al_cons(al_car(Hdr), al_cdr(Hdr))]
                    )
                end
            end;
            false -> al_cons(nil, ("newtype: invalid type header " ++ al_str(Hdr)))
        end
    end.

%% True for a valid `!`-prefixed atomic base type (e.g. `!vec`, `!map`, `!strbuf`, `!i64-vec`).
% local
% -spec xan_t21a_valid_bang_sym_p(string()) -> boolean().
xan_t21a_valid_bang_sym_p(Low) ->
    case (al_len(Low) > 1) of
        true ->
            case (al_at(Low, 0) =:= 33) of
                true ->
                    begin
                        Rest = al_sub(Low, 1, al_len(Low)),
                        case xan_bang_base_p(Rest) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                ((Rest =:= "strbuf") orelse (Rest =:= "record"))
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Validates the surface base type expression of a newtype declaration.
% local
% -spec xan_t21a_chk_base(any()) -> xan_respair().
xan_t21a_chk_base(Base) ->
    case (is_atom(Base) andalso (not (Base =:= nil orelse Base =:= [])) andalso (not (Base =:= true))) of
        true -> Low = string:lowercase(al_str(Base)),
        case ((al_at(Low, 0) =:= 33) andalso (not al_truthy(xan_t21a_valid_bang_sym_p(Low)))) of
            true -> al_cons(nil, ("newtype: invalid base type " ++ al_str(Base)));
            false -> al_cons(true, Base)
        end;
        false -> case ((is_list(Base) andalso Base =/= []) andalso
            al_truthy(xan_proper_list_p(Base)) andalso
            (not al_null(al_car(Base)))) of
            true -> al_cons(true, Base);
            false -> al_cons(nil, ("newtype: invalid base type " ++ al_str(Base)))
        end
    end.

%% Validates the optional field name of a newtype declaration (rejecting `p`, `_`, keywords, booleans).
% local
% -spec xan_t21a_chk_field(any()) -> xan_respair().
xan_t21a_chk_field(Fld) ->
    case (is_atom(Fld) andalso
        (not (Fld =:= nil orelse Fld =:= [])) andalso
        (not (Fld =:= true)) andalso
        al_truthy(begin
            Low = string:lowercase(al_str(Fld)),
            ((al_len(Low) > 0) andalso
                (not (Low =:= "p")) andalso
                (not (Low =:= "_")) andalso
                (not (al_at(Low, 0) =:= 58)) andalso
                (not (al_at(Low, 0) =:= 33)) andalso
                (not (al_at(Low, 0) =:= 38)))
        end)) of
        true -> al_cons(true, Fld);
        false -> al_cons(nil, ("newtype: invalid field name " ++ al_str(Fld)))
    end.

%% Rejects any newtype header type parameter used as a vector length index in `base` (Section 2.1, message 17).
% local
% -spec xan_t21a_chk_no_len_param(any(), any()) -> xan_respair().
xan_t21a_chk_no_len_param(Stk, TpSet) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(true, true);
        false -> case al_pairp(al_car(Stk)) of
            true -> E = al_car(Stk),
            case (al_truthy(xan_proper_list_p(E)) andalso is_atom(al_car(E)) andalso (not al_null(al_car(E)))) of
                true ->
                    H = xan_unbang_type_str(al_car(E)),
                    Ln = xan_proper_list_len(E),
                    case (((H =:= "vec") orelse (H =:= "vector")) andalso
                        (Ln =:= 3) andalso
                        is_atom(al_nth(2, E)) andalso
                        maps:is_key(string:lowercase(al_str(al_nth(2, E))), TpSet)) of
                        true -> al_cons(nil, ("newtype: length parameter " ++ al_str(al_nth(2, E)) ++ " is not supported in a newtype header"));
                        false -> case (al_truthy(xan_packed_vec_base_p(H)) andalso
                            (Ln =:= 2) andalso
                            is_atom(al_nth(1, E)) andalso
                            maps:is_key(string:lowercase(al_str(al_nth(1, E))), TpSet)) of
                            true -> al_cons(nil, ("newtype: length parameter " ++ al_str(al_nth(1, E)) ++ " is not supported in a newtype header"));
                            false -> xan_t21a_chk_no_len_param(xan_append_fast(al_cdr(E), al_cdr(Stk)), TpSet)
                        end
                    end;
                false -> xan_t21a_chk_no_len_param([al_car(E) | al_cons(al_cdr(E), al_cdr(Stk))], TpSet)
            end;
            false -> xan_t21a_chk_no_len_param(al_cdr(Stk), TpSet)
        end
    end.

%% Builds a lowercase string set from a list of parameter symbols.
% local
xan_t21a_sym_set(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xan_t21a_sym_set(al_cdr(Xs), al_put(Acc, string:lowercase(al_str(al_car(Xs))), true))
    end.

%% Parses either a raw `(newtype hdr base [field])` or carrier `(struct hdr (field (__xa_ntbase base)))`
%% into `(cons t (vec name tparams hdr base field))`, or `(cons nil err)`.
% local
% -spec xan_t21a_parse_decl(any()) -> xan_respair().
xan_t21a_parse_decl(F) ->
    IsCar = xan_t21a_carrier_p(F),
    Ln = xan_proper_list_len(F),
    case ((not al_truthy(IsCar)) andalso (not ((Ln =:= 3) orelse (Ln =:= 4)))) of
        true -> al_cons(nil, "newtype: expected (newtype Name BaseType [field-name])");
        false ->
            Hdr = al_nth(1, F),
            Cfld = case al_truthy(IsCar) of
                true -> al_nth(2, F);
                false -> nil
            end,
            Base = case al_truthy(IsCar) of
                true ->
                    Inner = al_car(al_cdr(al_car(al_cdr(Cfld)))),
                    case (xan_proper_list_len(Cfld) =:= 2) of
                        true -> Inner;
                        false ->
                            Rr = xan_t12_refine_facts(
                                al_vec([al_car(Cfld), al_cdr(al_cdr(Cfld))]),
                                'nt-b',
                                ("newtype " ++ al_str(Hdr)),
                                nil
                            ),
                            [Inner | al_cons('nt-b', case al_truthy(al_car(Rr)) of
    true -> al_cdr(Rr);
    false -> xan_t12_subst_pred_list(al_cdr(al_cdr(Cfld)), al_car(Cfld), 'nt-b', nil)
end)]
                    end;
                false -> al_nth(2, F)
            end,
            Fld = case al_truthy(IsCar) of
                true -> al_car(Cfld);
                false -> case (Ln =:= 4) of
                    true -> al_nth(3, F);
                    false -> val
                end
            end,
            xan_let_ok(
                (hp(xan_t21a_chk_hdr(Hdr)))(a__b(xan_t21a_chk_base(Base)), a__f(xan_t21a_chk_field(Fld)), a__l(xan_t21a_chk_no_len_param([Base], xan_t21a_sym_set(al_cdr(hp), #{})))),
                al_cons(true, al_vec([al_car(hp), al_cdr(hp), Hdr, Base, Fld]))
            )
    end.

%% Extracts the unrefined base type head from `base` (stripping `(Base binder pred ...)` if refined).
% local
xan_t21a_unrefine(Base) ->
    case al_truthy(xan_t12_refine_shape_p(Base, nil)) of
        true -> al_car(Base);
        false -> Base
    end.

%% True when `base` is an affine `!` container type (`!vec`, `(!vec T)`, `!map`, `!strbuf`, packed `!*-vec`).
% local
% -spec xan_t21a_direct_affine_p(any()) -> boolean().
xan_t21a_direct_affine_p(Base) ->
    U = xan_t21a_unrefine(Base),
    case (is_atom(U) andalso (not (U =:= nil orelse U =:= []))) of
        true -> S = string:lowercase(al_str(U)),
        ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33));
        false -> case ((is_list(U) andalso U =/= []) andalso is_atom(al_car(U)) andalso (not al_null(al_car(U)))) of
            true -> S_1 = string:lowercase(al_str(al_car(U))),
            ((al_len(S_1) > 1) andalso (al_at(S_1, 0) =:= 33));
            false -> nil
        end
    end.

%% Follows a chain of local newtype declarations to find the underlying base type, failing on any cycle.
% local
% -spec xan_t21a_resolve_base(string(), #{string() => any()}, list(string())) -> xan_respair().
xan_t21a_resolve_base(Nm, Ntmap, Vis) ->
    case al_truthy(member(Nm, Vis)) of
        true -> al_cons(nil, ("newtype: cyclic newtype definition " ++ string_join(lists:reverse(al_cons(Nm, Vis)), " -> ")));
        false ->
            D = maps:get(Nm, Ntmap, nil),
            Base = xan_t21a_unrefine(al_at(D, 3)),
            Bhead = case (is_atom(Base) andalso (not (Base =:= nil orelse Base =:= []))) of
                true -> string:lowercase(al_str(Base));
                false -> case ((is_list(Base) andalso Base =/= []) andalso
                    is_atom(al_car(Base)) andalso
                    (not al_null(al_car(Base)))) of
                    true -> string:lowercase(al_str(al_car(Base)));
                    false -> ""
                end
            end,
            case ((al_len(Bhead) > 0) andalso maps:is_key(Bhead, Ntmap)) of
                true -> xan_t21a_resolve_base(Bhead, Ntmap, al_cons(Nm, Vis));
                false -> al_cons(true, Base)
            end
    end.

%% Validates that no declared newtype in `names` forms a cycle and builds `nm -> resolved-base`.
% local
% -spec xan_t21a_check_cycles(any(), any(), any()) -> xan_respair().
xan_t21a_check_cycles(Names, Ntmap, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(true, Acc);
        false ->
            xan_let_ok(
                (rb(xan_t21a_resolve_base(al_car(Names), Ntmap, nil)))(),
                xan_t21a_check_cycles(al_cdr(Names), Ntmap, al_put(Acc, al_car(Names), rb))
            )
    end.

%% Builds the representation-test expression for `<n>-p` over parameter `vsym` from the erased base type `rb`.
%% Returns `(cons t expr)` or fails closed with `(cons nil err)` for unmodelled bases (never falling back to `t`
%% except when `rb` is literally `any`/`val` or a type parameter in `tp-set`).
% local
% -spec xan_t21a_pred_expr(any(), any(), any(), any(), any(), integer()) -> xan_respair().
xan_t21a_pred_expr(Rb, Vsym, TpSet, Sdmap, Amap, Depth) ->
    case (Depth =< 0) of
        true -> al_cons(nil, ("Unmodelled newtype predicate: base type alias chain too deep for " ++ al_str(Rb)));
        false -> case al_truthy(xan_t12_symlit_p(Rb)) of
            true -> [true | ['and', [symbolp, Vsym], [eq, Vsym, Rb]]];
            false -> case (is_atom(Rb) andalso (not (Rb =:= nil orelse Rb =:= []))) of
                true -> S = string:lowercase(al_str(Rb)),
                case (maps:is_key(S, TpSet) orelse (S =:= "any") orelse (S =:= "val")) of
                    true -> al_cons(true, true);
                    false -> case ((S =:= "i64") orelse (S =:= "fixnum")) of
                        true -> [true | [fixnump, Vsym]];
                        false -> case ((S =:= "int") orelse (S =:= "integer")) of
                            true -> [true | [numberp, Vsym]];
                            false -> case ((S =:= "f64") orelse (S =:= "float")) of
                                true -> [true | [f64p, Vsym]];
                                false -> case ((S =:= "num") orelse (S =:= "number")) of
                                    true -> [true | ['or', [numberp, Vsym], [f64p, Vsym]]];
                                    false -> case ((S =:= "str") orelse (S =:= "string")) of
                                        true -> [true | [stringp, Vsym]];
                                        false -> case ((S =:= "sym") orelse (S =:= "symbol")) of
                                            true -> [true | [symbolp, Vsym]];
                                            false -> case ((S =:= "bool") orelse
                                                (S =:= "boolean") orelse
                                                (S =:= "null") orelse
                                                (S =:= "nil") orelse
                                                (S =:= "pvec")) of
                                                true -> al_cons(true, true);
                                                false -> case (S =:= "pair") of
                                                    true -> [true | [pairp, Vsym]];
                                                    false -> case (S =:= "list") of
                                                        true -> [true | ['or', [null, Vsym], [pairp, Vsym]]];
                                                        false -> case ((S =:= "vec") orelse (S =:= "vector")) of
                                                            true -> [true | [vecp, Vsym]];
                                                            false -> case (S =:= "map") of
                                                                true -> [true | [mapp, Vsym]];
                                                                false -> case ((S =:= "fn") orelse (S =:= "function")) of
                                                                    true -> [true | [functionp, Vsym]];
                                                                    false -> case (S =:= "pid") of
                                                                        true -> [true | [pidp, Vsym]];
                                                                        false -> case (S =:= "slice") of
                                                                            true -> [true | [slicep, Vsym]];
                                                                            false -> case (S =:= "i64-vec") of
                                                                                true -> [true | ['i64-vecp', Vsym]];
                                                                                false -> case (S =:= "i32-vec") of
                                                                                    true -> [true | ['i32-vecp', Vsym]];
                                                                                    false -> case (S =:= "u8-vec") of
                                                                                        true -> [true | ['u8-vecp', Vsym]];
                                                                                        false -> case (S =:= "f32-vec") of
                                                                                            true -> [true | ['f32-vecp', Vsym]];
                                                                                            false -> case (S =:= "f64-vec") of
                                                                                                true -> [true | ['f64-vecp', Vsym]];
                                                                                                false -> case maps:is_key(S, Sdmap) of
                                                                                                    true -> [true | [al_sym((al_str(maps:get(S, Sdmap, nil)) ++ "-p")), Vsym]];
                                                                                                    false -> case maps:is_key(S, Amap) of
                                                                                                        true -> xan_t21a_pred_expr(
                                                                                                            xan_t21a_unrefine(maps:get(S, Amap, nil)),
                                                                                                            Vsym,
                                                                                                            TpSet,
                                                                                                            Sdmap,
                                                                                                            Amap,
                                                                                                            al_wrap((Depth - 1))
                                                                                                        );
                                                                                                        false -> al_cons(nil, ("Unmodelled newtype predicate for base type " ++ al_str(Rb)))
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
                end;
                false -> case ((is_list(Rb) andalso Rb =/= []) andalso
                    al_truthy(xan_proper_list_p(Rb)) andalso
                    is_atom(al_car(Rb)) andalso
                    (not al_null(al_car(Rb)))) of
                    true -> H = string:lowercase(al_str(al_car(Rb))),
                    N = xan_proper_list_len(Rb),
                    case ((H =:= "?") orelse
                        (H =:= "or") orelse
                        (H =:= "record") orelse
                        (H =:= "tuple") orelse
                        (H =:= "pvec")) of
                        true -> al_cons(true, true);
                        false -> case ((H =:= "vec") orelse (H =:= "vector")) of
                            true -> case (N =:= 3) of
                                true -> al_cons(true, true);
                                false -> [true | [vecp, Vsym]]
                            end;
                            false -> case (H =:= "list") of
                                true -> [true | ['or', [null, Vsym], [pairp, Vsym]]];
                                false -> case (H =:= "pair") of
                                    true -> [true | [pairp, Vsym]];
                                    false -> case (H =:= "map") of
                                        true -> [true | [mapp, Vsym]];
                                        false -> case ((H =:= "fn") orelse (H =:= "function")) of
                                            true -> [true | [functionp, Vsym]];
                                            false -> case (H =:= "pid") of
                                                true -> [true | [pidp, Vsym]];
                                                false -> case ((H =:= "i64-vec") orelse
                                                    (H =:= "i32-vec") orelse
                                                    (H =:= "u8-vec") orelse
                                                    (H =:= "f32-vec") orelse
                                                    (H =:= "f64-vec")) of
                                                    true -> case (N =:= 2) of
                                                        true -> al_cons(true, true);
                                                        false -> [true | [al_sym((H ++ "p")), Vsym]]
                                                    end;
                                                    false -> case maps:is_key(H, Sdmap) of
                                                        true -> [true | [al_sym((al_str(maps:get(H, Sdmap, nil)) ++ "-p")), Vsym]];
                                                        false -> case maps:is_key(H, Amap) of
                                                            true -> xan_t21a_pred_expr(
                                                                xan_t21a_unrefine(maps:get(H, Amap, nil)),
                                                                Vsym,
                                                                TpSet,
                                                                Sdmap,
                                                                Amap,
                                                                al_wrap((Depth - 1))
                                                            );
                                                            false -> al_cons(nil, ("Unmodelled newtype predicate for base type " ++ al_str(Rb)))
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
                    false -> al_cons(nil, ("Unmodelled newtype predicate for base type " ++ al_str(Rb)))
                end
            end
        end
    end.

%% Recognizes a declared struct predicate `<S>-p` or ADT predicate `<D>-p`, returning `(cons 'struct S)` / `(cons 'data D)` or nil.
xan_t21a_nom_pred_target(Hd, Smap, Dmap) ->
    case (not (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= [])))) of
        true -> nil;
        false ->
            S = string:lowercase(al_str(Hd)),
            N = al_len(S),
            case ((N > 2) andalso (al_sub(S, al_wrap((N - 2)), N) =:= "-p")) of
                true ->
                    Base = al_sym(al_sub(S, 0, al_wrap((N - 2)))),
                    case ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Base, Smap)) of
                        true -> al_cons(struct, Base);
                        false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso maps:is_key(Base, Dmap)) of
                            true -> al_cons(data, Base);
                            false -> nil
                        end
                    end;
                false -> nil
            end
    end.

%% Classifies whether one atomic kind `m` matches nominal predicate target `(cons kind-tag name)`: `'yes`, `'no`, or `'maybe`.
% local
xan_t21a_nom_kind_match(Target, M) ->
    Tk = al_car(Target),
    Tn = al_cdr(Target),
    case ((M =:= any) orelse ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= tparam))) of
        true -> 'maybe';
        false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= Tk) andalso (al_car(al_cdr(M)) =:= Tn)) of
            true -> yes;
            false -> case (al_truthy(xan_vec_kind_p(M)) orelse
                al_truthy(xan_tuple_kind_p(M)) orelse
                (M =:= pvec) orelse
                ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= pvec))) of
                true -> 'maybe';
                false -> no
            end
        end
    end.

%% Filters atomic member kinds `ms` under nominal predicate `target` with branch `polarity` (`t` keeps `'yes`/`'maybe`, `nil` keeps `'no`/`'maybe`).
% local
xan_t21a_filter_nom_members(Target, Polarity, Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = al_car(Ms),
            R = xan_t21a_nom_kind_match(Target, M),
            Keep = case al_truthy(Polarity) of
                true -> (not (R =:= no));
                false -> (not (R =:= yes))
            end,
            xan_t21a_filter_nom_members(
                Target,
                Polarity,
                al_cdr(Ms),
                case al_truthy(Keep) of
                    true -> al_cons(M, Acc);
                    false -> Acc
                end
            )
    end.

%% Evaluates a 1-arg nominal predicate `(<S>-p x)` / `(<D>-p x)` on one evaluated argument branch `(vec vid k st)`.
% local
xan_t21a_eval_nom_one(Target, Hd, Br, Acc) ->
    Vid = al_at(Br, 0),
    K = al_at(Br, 1),
    St = al_at(Br, 2),
    RootVid = xan_vc_narrow_root_vid(Vid, al_at(St, 1)),
    Ar = xan_st_app(St, ("pred:" ++ al_str(Hd)), al_cons(pred, Hd), [RootVid], bool),
    Pid = al_car(Ar),
    S1 = al_cdr(Ar),
    TBase = xan_st_add_tne(
        xan_st_assert_val_tag_eq(xan_st_add_tne(S1, Pid, xan_st_false_id()), RootVid, 16),
        RootVid,
        xan_st_false_id()
    ),
    FBase = xan_st_add_teq(S1, Pid, xan_st_false_id()),
    case al_truthy(xan_utd_p(K)) of
        true -> [al_vec([xan_st_false_id(), bool, FBase]) | al_cons(al_vec([xan_st_true_id(), bool, TBase]), Acc)];
        false ->
            Ms = xan_kind_atomic_members(K),
            PosMs = xan_t21a_filter_nom_members(Target, true, Ms, nil),
            NegMs = xan_t21a_filter_nom_members(Target, nil, Ms, nil),
            NegK = case (NegMs =:= nil orelse NegMs =:= []) of
                true -> nil;
                false -> xan_make_union_kind(NegMs)
            end,
            Ntag = case (NegK =:= nil orelse NegK =:= []) of
                true -> nil;
                false -> xan_kind_disjoint_tag(NegK)
            end,
            FSt0 = case ((NegK =:= nil orelse NegK =:= []) orelse (Ntag =:= nil orelse Ntag =:= [])) of
                true -> FBase;
                false -> xan_st_assert_val_tag_eq(FBase, RootVid, Ntag)
            end,
            FSt = case (NegK =:= null) of
                true -> xan_st_add_teq(FSt0, RootVid, xan_st_false_id());
                false -> FSt0
            end,
            A1 = case (PosMs =:= nil orelse PosMs =:= []) of
                true -> Acc;
                false -> al_cons(al_vec([xan_st_true_id(), bool, TBase]), Acc)
            end,
            case (NegMs =:= nil orelse NegMs =:= []) of
                true -> A1;
                false -> al_cons(al_vec([xan_st_false_id(), bool, FSt]), A1)
            end
    end.

%% Evaluates a 1-arg nominal struct/ADT predicate call across all argument evaluation branches.
% local
xan_t21a_eval_nom_loop(Target, Hd, Brs, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> xan_t21a_eval_nom_loop(Target, Hd, al_cdr(Brs), xan_t21a_eval_nom_one(Target, Hd, al_car(Brs), Acc))
    end.

%% Symbolic evaluator entry for `<Struct>-p` and `<Data>-p` calls reached from `xan-vc-eval-app-b`.
% -spec xan_t21a_eval_nom_pred(any(), any(), any(), any(), any(), any()) -> xan_respair().
xan_t21a_eval_nom_pred(Target, Hd, Args, Env, St, Genv) ->
    xan_let_ok(
        (brs(xan_vc_eval(al_car(Args), Env, St, Genv, nil)))(),
        xan_t21a_eval_nom_loop(Target, Hd, brs, nil)
    ).

%% True when symbol `s` (case-insensitively) occurs anywhere in type expression `ty`.
% local
% -spec xan_t21a_mentions_sym_p(any(), string()) -> boolean().
xan_t21a_mentions_sym_p(Stk, Target) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (is_atom(al_car(Stk)) andalso
            (not al_null(al_car(Stk))) andalso
            (string:lowercase(al_str(al_car(Stk))) =:= Target)) of
            true -> true;
            false -> case al_pairp(al_car(Stk)) of
                true -> xan_t21a_mentions_sym_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Target);
                false -> xan_t21a_mentions_sym_p(al_cdr(Stk), Target)
            end
        end
    end.

%% Filters `tparams` to those actually mentioned in `base` (dropping phantom parameters for helper headers).
% local
xan_t21a_used_tparams(Tps, Base, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xan_t21a_used_tparams(
                al_cdr(Tps),
                Base,
                case al_truthy(xan_t21a_mentions_sym_p([Base], string:lowercase(al_str(al_car(Tps))))) of
                    true -> al_cons(al_car(Tps), Acc);
                    false -> Acc
                end
            )
    end.

%% Allocates a clean non-`__xa_` parameter name avoiding any symbol in `avoid`.
% local
% -spec xan_t21a_fresh_sym(string(), integer(), any()) -> any().
xan_t21a_fresh_sym(Pfx, K, Avoid) ->
    Cand = case (K =:= 0) of
        true -> Pfx;
        false -> (Pfx ++ al_str(K))
    end,
    case maps:is_key(Cand, Avoid) of
        true -> xan_t21a_fresh_sym(Pfx, al_wrap((K + 1)), Avoid);
        false -> al_sym(Cand)
    end.

%% Wraps each substituted refinement predicate in `(requires p)`.
% local
xan_t21a_req_clauses(Preds, Acc) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_t21a_req_clauses(al_cdr(Preds), al_cons([requires, al_car(Preds)], Acc))
    end.

%% Builds a `def` header: bare `fn-sym` when `tps` is empty, or `(fn-sym ,@tps)` when generic.
% local
xan_t21a_def_hdr(FnSym, Tps) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> FnSym;
        false -> al_cons(FnSym, Tps)
    end.

%% Synthesizes `(type ...)`, `make-<n>`, `<n>-<field>`, `<n>-with-<field>`, and (unless affine) `<n>-p`
%% for one validated newtype declaration `d = (vec name tparams hdr base field)` with resolved base `rb`.
% local
% -spec xan_t21a_synth_one(any(), any(), any(), any()) -> xan_respair().
xan_t21a_synth_one(D, Rb, Sdmap, Amap) ->
    Name = al_at(D, 0),
    Tparams = al_at(D, 1),
    Hdr = al_at(D, 2),
    Base = al_at(D, 3),
    Fld = al_at(D, 4),
    Nlow = string:lowercase(al_str(Name)),
    Flow = string:lowercase(al_str(Fld)),
    IsRef = xan_t12_refine_shape_p(Base, nil),
    BaseUnr = case al_truthy(IsRef) of
        true -> al_car(Base);
        false -> Base
    end,
    RefB = case al_truthy(IsRef) of
        true -> al_car(al_cdr(Base));
        false -> nil
    end,
    RefPs = case al_truthy(IsRef) of
        true -> al_cdr(al_cdr(Base));
        false -> nil
    end,
    UsedTps = xan_t21a_used_tparams(Tparams, BaseUnr, nil),
    AllUsed = (xan_proper_list_len(UsedTps) =:= xan_proper_list_len(Tparams)),
    NtTy = case (Tparams =:= nil orelse Tparams =:= []) of
        true -> Name;
        false -> case al_truthy(AllUsed) of
            true -> Hdr;
            false -> BaseUnr
        end
    end,
    Avoid0 = xan_t21a_sym_set(Tparams, al_put(al_put(#{}, Nlow, true), Flow, true)),
    SelfS = xan_t21a_fresh_sym("nt-self", 0, Avoid0),
    NewS = xan_t21a_fresh_sym("nt-new", 0, al_put(Avoid0, al_str(SelfS), true)),
    ValS = xan_t21a_fresh_sym("nt-v", 0, Avoid0),
    TpSet = xan_t21a_sym_set(Tparams, #{}),
    IsBoolB = xan_t21a_bool_base_p(Rb),
    MkBody = case al_truthy(IsBoolB) of
        true -> ['__xan_nt_bool_id', Fld];
        false -> Fld
    end,
    AccBody = case al_truthy(IsBoolB) of
        true -> ['__xan_nt_bool_id', SelfS];
        false -> SelfS
    end,
    WithBody = case al_truthy(IsBoolB) of
        true -> ['__xan_nt_bool_id', NewS];
        false -> NewS
    end,
    TypeForm = [type, Hdr, Base],
    IsAff = xan_t21a_direct_affine_p(Rb),
    PTvar = xan_t21a_fresh_sym("nt-t", 0, al_put(Avoid0, al_str(ValS), true)),
    xan_let_ok(
        (mk_ps(
            case al_truthy(IsRef) of
                true -> xan_t12_refine_facts(al_vec([RefB, RefPs]), Fld, ("newtype " ++ Nlow), nil);
                false -> [true]
            end
        ))(wi_ps(
            case al_truthy(IsRef) of
                true -> xan_t12_refine_facts(al_vec([RefB, RefPs]), NewS, ("newtype " ++ Nlow), nil);
                false -> [true]
            end
        )),
        begin
            MkReqs = case al_truthy(IsRef) of
                true -> xan_t21a_req_clauses('mk-ps', nil);
                false -> nil
            end,
            WiReqs = case al_truthy(IsRef) of
                true -> xan_t21a_req_clauses('wi-ps', nil);
                false -> nil
            end,
            MkForm = [def | [xan_t21a_def_hdr(al_sym(("make-" ++ Nlow)), UsedTps) | [[[Fld, BaseUnr]] | ['->' | al_cons(NtTy, xan_append_fast(MkReqs, [MkBody]))]]]],
            AccForm = [
                def,
                xan_t21a_def_hdr(al_sym((Nlow ++ "-" ++ Flow)), UsedTps),
                [[SelfS, NtTy]],
                '->',
                BaseUnr,
                AccBody
            ],
            WithForm = [def | [xan_t21a_def_hdr(al_sym((Nlow ++ "-with-" ++ Flow)), UsedTps) | [[[SelfS, NtTy], [NewS, BaseUnr]] | ['->' | al_cons(NtTy, xan_append_fast(WiReqs, [WithBody]))]]]],
            case al_truthy(IsAff) of
                true -> [true | [TypeForm, MkForm, AccForm, WithForm]];
                false ->
                    xan_let_ok(
                        (pexpr(xan_t21a_pred_expr(Rb, ValS, TpSet, Sdmap, Amap, 32)))(),
                        begin
                            PredForm = [def, [al_sym((Nlow ++ "-p")), PTvar], [[ValS, PTvar]], '->', bool, pexpr],
                            [true | [TypeForm, MkForm, AccForm, WithForm, PredForm]]
                        end
                    )
            end
        end
    ).

%% Strips leading `&` or `!` from a symbol naming a declared newtype in `ntmap` (or application `(&N ...)` / `(!N ...)`).
% local
xan_t21a_erase_nt_type(Ty, Ntmap) ->
    case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> S = string:lowercase(al_str(Ty)),
        case ((al_len(S) > 1) andalso
            ((al_at(S, 0) =:= 38) orelse (al_at(S, 0) =:= 33)) andalso
            maps:is_key(al_sub(S, 1, al_len(S)), Ntmap)) of
            true -> al_sym(al_sub(al_str(Ty), 1, al_len(al_str(Ty))));
            false -> Ty
        end;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xan_proper_list_p(Ty))) of
            true -> Hd = al_car(Ty),
            case (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= []))) of
                true ->
                    S_1 = string:lowercase(al_str(Hd)),
                    case ((al_len(S_1) > 1) andalso
                        ((al_at(S_1, 0) =:= 38) orelse (al_at(S_1, 0) =:= 33)) andalso
                        maps:is_key(al_sub(S_1, 1, al_len(S_1)), Ntmap)) of
                        true -> al_cons(al_sym(al_sub(al_str(Hd), 1, al_len(al_str(Hd)))), xan_t21a_erase_nt_types(al_cdr(Ty), Ntmap, nil));
                        false -> al_cons(Hd, xan_t21a_erase_nt_types(al_cdr(Ty), Ntmap, nil))
                    end;
                false -> Ty
            end;
            false -> Ty
        end
    end.

%% Maps `xan-t21a-erase-nt-type` over a list of type expressions.
% local
xan_t21a_erase_nt_types(Xs, Ntmap, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xan_t21a_erase_nt_types(al_cdr(Xs), Ntmap, al_cons(xan_t21a_erase_nt_type(al_car(Xs), Ntmap), Acc))
    end.

%% Erases `&N`/`!N` on parameter type annotations of a `def`/`def-` parameter list.
% local
xan_t21a_erase_params(Ps, Ntmap, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> xan_t18c_rev_tail(Acc, Ps);
        false ->
            P = al_car(Ps),
            xan_t21a_erase_params(
                al_cdr(Ps),
                Ntmap,
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> [al_car(P) | al_cons(xan_t21a_erase_nt_type(al_car(al_cdr(P)), Ntmap), al_cdr(al_cdr(P)))];
                    false -> P
                end, Acc)
            )
    end.

%% Erases `&N`/`!N` in a `def`/`def-` return type annotation (if `-> RetType` is present).
% local
xan_t21a_erase_ret(Rest, Ntmap) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (string:lowercase(al_str(al_car(Rest))) =:= "->") andalso
        al_pairp(al_cdr(Rest))) of
        true -> [al_car(Rest) | al_cons(xan_t21a_erase_nt_type(al_car(al_cdr(Rest)), Ntmap), al_cdr(al_cdr(Rest)))];
        false -> Rest
    end.

%% Applies `&N`/`!N` erasure to a single non-newtype form when declared newtypes exist in scope.
% local
xan_t21a_erase_form(F, Ntmap) ->
    case (al_len(Ntmap) =:= 0) of
        true -> F;
        false -> case (not ((is_list(F) andalso F =/= []) andalso
            al_truthy(xan_proper_list_p(F)) andalso
            is_atom(al_car(F)) andalso
            (not al_null(al_car(F))) andalso
            al_pairp(al_cdr(F)))) of
            true -> F;
            false -> H = string:lowercase(al_str(al_car(F))),
            case (((H =:= "def") orelse (H =:= "def-") orelse (H =:= "defun") orelse (H =:= "defun-local")) andalso
                al_pairp(al_cdr(al_cdr(F)))) of
                true -> [al_car(F) | [al_car(al_cdr(F)) | al_cons(xan_t21a_erase_params(al_nth(2, F), Ntmap, nil), xan_t21a_erase_ret(al_cdr(al_cdr(al_cdr(F))), Ntmap))]];
                false -> F
            end
        end
    end.

%% Collects declared `struct`/`defstruct`/`data` names into `sdmap` (`low -> sym`) and 0-arity `type` aliases into `amap` (`low -> target`) for one scope.
% local
xan_t21a_collect_type_env(Forms, Aliases, Sdmap, Amap) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_cons(Sdmap, Amap);
        false ->
            F = al_car(Forms),
            case (al_truthy(xan_t21a_raw_head_p(F, Aliases)) orelse al_truthy(xan_t21a_carrier_p(F))) of
                true -> xan_t21a_collect_type_env(al_cdr(Forms), Aliases, Sdmap, Amap);
                false -> case ((is_list(F) andalso F =/= []) andalso
                    al_truthy(xan_proper_list_p(F)) andalso
                    is_atom(al_car(F)) andalso
                    al_pairp(al_cdr(F))) of
                    true -> H = string:lowercase(al_str(al_car(F))),
                    Hdr = al_car(al_cdr(F)),
                    case ((H =:= "struct") orelse (H =:= "defstruct") orelse (H =:= "data")) of
                        true -> Nm = case (is_list(Hdr) andalso Hdr =/= []) of
                            true -> al_car(Hdr);
                            false -> Hdr
                        end,
                        xan_t21a_collect_type_env(
                            al_cdr(Forms),
                            Aliases,
                            case (is_atom(Nm) andalso (not (Nm =:= nil orelse Nm =:= []))) of
                                true -> al_put(Sdmap, string:lowercase(al_str(Nm)), Nm);
                                false -> Sdmap
                            end,
                            Amap
                        );
                        false -> case ((H =:= "type") andalso
                            (xan_proper_list_len(F) =:= 3) andalso
                            is_atom(Hdr) andalso
                            (not (Hdr =:= nil orelse Hdr =:= []))) of
                            true -> xan_t21a_collect_type_env(
                                al_cdr(Forms),
                                Aliases,
                                Sdmap,
                                al_put(Amap, string:lowercase(al_str(Hdr)), al_nth(2, F))
                            );
                            false -> xan_t21a_collect_type_env(al_cdr(Forms), Aliases, Sdmap, Amap)
                        end
                    end;
                    false -> xan_t21a_collect_type_env(al_cdr(Forms), Aliases, Sdmap, Amap)
                end
            end
    end.

%% First pass over one scope (top-level or module body): parses and validates every newtype/carrier, returning
%% `(cons t (vec ntmap order parsed-by-pos))` where `ntmap` maps lowercase name -> parsed decl vec.
% local
% -spec xan_t21a_collect_scope(any(), any(), any(), any()) -> xan_respair().
xan_t21a_collect_scope(Forms, Aliases, Ntmap, Order) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_cons(true, al_vec([Ntmap, lists:reverse(Order)]));
        false ->
            F = al_car(Forms),
            case (al_truthy(xan_t21a_raw_head_p(F, Aliases)) orelse al_truthy(xan_t21a_carrier_p(F))) of
                true ->
                    xan_let_ok(
                        (d(xan_t21a_parse_decl(F)))(),
                        begin
                            Nlow = string:lowercase(al_str(al_at(d, 0))),
                            xan_t21a_collect_scope(al_cdr(Forms), Aliases, al_put(Ntmap, Nlow, d), al_cons(Nlow, Order))
                        end
                    );
                false -> xan_t21a_collect_scope(al_cdr(Forms), Aliases, Ntmap, Order)
            end
    end.

%% Second pass over one scope: replaces each newtype/carrier with its synthesized `(type ...)` + helper forms,
%% erases `&N`/`!N` on sibling defs, and recursively desugars `(module ...)` bodies.
% local
% -spec xan_t21a_rewrite_scope(any(), any(), any(), any(), any(), any(), any()) -> xan_respair().
xan_t21a_rewrite_scope(Forms, Aliases, Ntmap, Rbmap, Sdmap, Amap, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            F = al_car(Forms),
            case (al_truthy(xan_t21a_raw_head_p(F, Aliases)) orelse al_truthy(xan_t21a_carrier_p(F))) of
                true -> xan_let_ok(
                    (d(xan_t21a_parse_decl(F)))(),
                    begin
                        Nlow = string:lowercase(al_str(al_at(d, 0))),
                        Rb = maps:get(Nlow, Rbmap, nil),
                        xan_let_ok(
                            (emitted(xan_t21a_synth_one(d, Rb, Sdmap, Amap)))(),
                            xan_t21a_rewrite_scope(
                                al_cdr(Forms),
                                Aliases,
                                Ntmap,
                                Rbmap,
                                Sdmap,
                                Amap,
                                xan_rev_append(emitted, Acc)
                            )
                        )
                    end
                );
                false -> case ((is_list(F) andalso F =/= []) andalso
                    al_truthy(xan_proper_list_p(F)) andalso
                    (al_car(F) =:= module) andalso
                    al_pairp(al_cdr(F))) of
                    true -> xan_let_ok(
                        (mb2(xan_t21a_desugar_scope(al_cdr(al_cdr(F)), xan_t21a_macro_aliases(al_cdr(al_cdr(F)), Aliases))))(),
                        xan_t21a_rewrite_scope(
                            al_cdr(Forms),
                            Aliases,
                            Ntmap,
                            Rbmap,
                            Sdmap,
                            Amap,
                            al_cons([module | al_cons(al_car(al_cdr(F)), mb2)], Acc)
                        )
                    );
                    false -> case ((is_list(F) andalso F =/= []) andalso
                        al_truthy(xan_proper_list_p(F)) andalso
                        is_atom(al_car(F)) andalso
                        (string:lowercase(al_str(al_car(F))) =:= "__xa_newtype_meta")) of
                        true -> xan_t21a_rewrite_scope(al_cdr(Forms), Aliases, Ntmap, Rbmap, Sdmap, Amap, Acc);
                        false -> xan_t21a_rewrite_scope(
                            al_cdr(Forms),
                            Aliases,
                            Ntmap,
                            Rbmap,
                            Sdmap,
                            Amap,
                            al_cons(xan_t21a_erase_form(F, Ntmap), Acc)
                        )
                    end
                end
            end
    end.

%% Desugars all newtype declarations and carriers in one scope (top-level or module body).
% local
% -spec xan_t21a_desugar_scope(any(), any()) -> xan_respair().
xan_t21a_desugar_scope(Forms, Aliases) ->
    Tenv = xan_t21a_collect_type_env(Forms, Aliases, #{}, #{}),
    xan_let_ok(
        (col(xan_t21a_collect_scope(Forms, Aliases, #{}, nil)))(rbmap(xan_t21a_check_cycles(al_at(col, 1), al_at(col, 0), #{}))),
        xan_t21a_rewrite_scope(Forms, Aliases, al_at(col, 0), rbmap, al_car(Tenv), al_cdr(Tenv), nil)
    ).

%% True when a resolved newtype base is `bool` or `(? bool)`, whose erased helpers perform no runtime validation.
% local
% -spec xan_t21a_bool_base_p(any()) -> boolean().
xan_t21a_bool_base_p(Rb) ->
    case (is_atom(Rb) andalso (not (Rb =:= nil orelse Rb =:= []))) of
        true -> S = string:lowercase(al_str(Rb)),
        ((S =:= "bool") orelse (S =:= "boolean"));
        false -> case ((is_list(Rb) andalso Rb =/= []) andalso
            al_truthy(xan_proper_list_p(Rb)) andalso
            (xan_proper_list_len(Rb) =:= 2) andalso
            is_atom(al_car(Rb)) andalso
            (string:lowercase(al_str(al_car(Rb))) =:= "?") andalso
            is_atom(al_car(al_cdr(Rb))) andalso
            (not al_null(al_car(al_cdr(Rb))))) of
            true -> S_1 = string:lowercase(al_str(al_car(al_cdr(Rb)))),
            ((S_1 =:= "bool") orelse (S_1 =:= "boolean"));
            false -> nil
        end
    end.

%% True if any form in `stk` mentions the internal `__xan_nt_bool_id` marker (forbidden in user source).
% local
% -spec xan_t21a_uses_bool_id_p(any()) -> boolean().
xan_t21a_uses_bool_id_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (al_car(Stk) =:= '__xan_nt_bool_id') of
            true -> true;
            false -> case al_pairp(al_car(Stk)) of
                true -> xan_t21a_uses_bool_id_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))]);
                false -> xan_t21a_uses_bool_id_p(al_cdr(Stk))
            end
        end
    end.

%% Top-level Wave-T21 Pillar A desugar pass for alien-verify: fast-paths when no newtype or carrier is present.
% -spec xan_t21a_desugar(any()) -> xan_respair().
xan_t21a_desugar(Forms) ->
    case al_truthy(xan_t21a_uses_bool_id_p(Forms)) of
        true -> al_cons(nil, "Reserved internal form __xan_nt_bool_id is not allowed in user code");
        false ->
            Aliases = xan_t21a_macro_aliases(Forms, #{}),
            case (not al_truthy(xan_t21a_present_p(Forms, Aliases))) of
                true -> al_cons(true, Forms);
                false -> xan_t21a_desugar_scope(Forms, Aliases)
            end
    end.

%% Lowercase names (module-qualified `mod/name` inside a module body) of the non-generic newtypes over a scalar the
%% trait desugar models exactly (`i64`, `int`, `bool`, `str`, refined or not). Wave-T9C admits these as impl types:
%% each keeps its own nominal receiver key, while every value stays the erased base in the verification conditions.
% -spec xan_t21a_nominal_scalars(any()) -> #{string() => boolean()}.
xan_t21a_nominal_scalars(Forms) ->
    xan_t21a_nominal_loop(Forms, xan_t21a_macro_aliases(Forms, #{}), "", #{}).

%% Scope walk of `xan-t21a-nominal-scalars`: `pfx` is `""` at top level and `"mod/"` inside a module body.
% local
% -spec xan_t21a_nominal_loop(any(), any(), string(), any()) -> #{string() => boolean()}.
xan_t21a_nominal_loop(Forms, Aliases, Pfx, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            xan_t21a_nominal_loop(
                al_cdr(Forms),
                Aliases,
                Pfx,
                case (al_truthy(xan_t21a_raw_head_p(F, Aliases)) orelse al_truthy(xan_t21a_carrier_p(F))) of
                    true -> R = xan_t21a_parse_decl(F),
                    case (al_truthy(al_car(R)) andalso
                        al_null(al_at(al_cdr(R), 1)) andalso
                        al_truthy(xan_t21a_scalar_base_p(xan_t21a_unrefine(al_at(al_cdr(R), 3))))) of
                        true -> al_put(Acc, (Pfx ++ string:lowercase(al_str(al_at(al_cdr(R), 0)))), true);
                        false -> Acc
                    end;
                    false -> case ((is_list(F) andalso F =/= []) andalso
                        al_truthy(xan_proper_list_p(F)) andalso
                        (al_car(F) =:= module) andalso
                        al_pairp(al_cdr(F)) andalso
                        is_atom(al_car(al_cdr(F))) andalso
                        (not al_null(al_car(al_cdr(F))))) of
                        true -> xan_t21a_nominal_loop(
                            al_cdr(al_cdr(F)),
                            xan_t21a_macro_aliases(al_cdr(al_cdr(F)), Aliases),
                            (string:lowercase(al_str(al_car(al_cdr(F)))) ++ "/"),
                            Acc
                        );
                        false -> Acc
                    end
                end
            )
    end.

%% True for an unrefined base the trait desugar models exactly as a scalar.
% local
% -spec xan_t21a_scalar_base_p(any()) -> boolean().
xan_t21a_scalar_base_p(B) ->
    case is_atom(B) of
        true ->
            case (not (B =:= nil orelse B =:= [])) of
                true ->
                    begin
                        S = string:lowercase(al_str(B)),
                        ((S =:= "i64") orelse
                            (S =:= "int") orelse
                            (S =:= "fixnum") orelse
                            (S =:= "bool") orelse
                            (S =:= "boolean") orelse
                            (S =:= "str") orelse
                            (S =:= "string"))
                    end;
                false -> nil
            end;
        false -> nil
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

