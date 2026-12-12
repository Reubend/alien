% [Alien pure view (erlang) | 332 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xan_t15_kw_p/1, xan_t15_space_sym_p/1, xan_t15_rec_pfx/0, xan_t15_fnv32_hex/1, xan_t15_rec_form_p/1, xan_t15_rec_op/2, xan_t15_subst_sym_list/3, xan_t15_subst_sym/3, xan_t15_str_lt/3, xan_t15_canon_rec/3, xan_t15_refined_rec_p/2, xan_t15_rw_types/2, xan_t15_ty_rec/2, xan_t15_rw_expr/3, xan_t15_pat_syms/2, xan_t15_env_none/2, xan_t15_rec_def/3, xan_t15_taken/2, xan_t15_dropn/2, xan_t15_records/1, xan_t15_rec_impl_err/1, xan_t15_desugar/1, xan_t15_trait_p/1, xan_t15_pimpl_p/1, xan_t15_tsubst/2, xan_t15_match/5, xan_t15_norm/3, xan_t15_find_inst/3, xan_t15_has_impl1/3, xan_t15_subst_def/2, xan_t15_map_annots/2, xan_t15_zip_map/3, xan_t15_impl_name/3, xan_t15_gen_inst_name/2, xan_t15_tw/4, xan_t15_tw_def/2, xan_t15_alias_names/2, xan_t15_trait_names/2, xan_t15_mentions_alias_p/2, xan_t15_alias_targets/3, xan_t15_traits/1]).

%% Case-folded name test, the reader's symbol identity.
% local
% -spec xan_t15_is(any(), string()) -> boolean().
xan_t15_is(X, Name) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= Name)).

%% Keyword symbol (`:host`, `:where`, `:type`, `:opt`).
% -spec xan_t15_kw_p(any()) -> boolean().
xan_t15_kw_p(X) ->
    case is_atom(X) of
        true ->
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    begin
                        S = al_str(X),
                        ((al_len(S) > 0) andalso (al_at(S, 0) =:= 58))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Declared names may never start with a space (design 4.3): the checker's record encoding reserves them.
% -spec xan_t15_space_sym_p(any()) -> boolean().
xan_t15_space_sym_p(X) ->
    case is_atom(X) of
        true ->
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    begin
                        S = al_str(X),
                        ((al_len(S) > 0) andalso (al_at(S, 0) =:= 32))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% The reserved-name diagnostic of design 4.3.
% local
xan_t15_space_err(X) ->
    al_cons(nil, ("Type error: type name |" ++ al_str(X) ++ "| is reserved: names may not start with a space")).

%% Prefix of every synthesized record struct; user source may never spell it.
xan_t15_rec_pfx() ->
    "__xan_rec_".

%% Hex digit of a nibble.
% local
% -spec xan_t15_hexd(integer()) -> string().
xan_t15_hexd(V) ->
    al_sub("0123456789abcdef", V, al_wrap((V + 1))).

%% FNV-1a-32 of a string, over its bytes.
% local
% -spec xan_t15_fnv_loop(string(), integer(), integer()) -> integer().
xan_t15_fnv_loop(S, I, H) ->
    case (I >= al_len(S)) of
        true -> H;
        false -> xan_t15_fnv_loop(S, al_wrap((I + 1)), (al_wrap(((H bxor al_at(S, I)) * 16777619)) band 4294967295))
    end.

%% Eight lowercase hex digits of FNV-1a-32 (the design's content-derived record name).
% -spec xan_t15_fnv32_hex(string()) -> string().
xan_t15_fnv32_hex(S) ->
    xan_t15_hex8(xan_t15_fnv_loop(S, 0, 2166136261), 7, "").

%% Format the low 32 bits of `h` as eight hex digits.
% local
% -spec xan_t15_hex8(integer(), integer(), string()) -> string().
xan_t15_hex8(H, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xan_t15_hex8((H bsr 4), al_wrap((I - 1)), (xan_t15_hexd((H band 15)) ++ Acc))
    end.

%% Shallow walk: does any subterm satisfy a symbol predicate keyed by name? Quoted data is skipped.
% local
% -spec xan_t15_find_sym(any(), string()) -> any().
xan_t15_find_sym(Stk, Needle) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> case (al_car(al_car(Stk)) =:= quote) of
                true -> xan_t15_find_sym(al_cdr(Stk), Needle);
                false -> xan_t15_find_sym([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Needle)
            end;
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                al_truthy(xan_str_contains_p(string:lowercase(al_str(al_car(Stk))), Needle))) of
                true -> al_car(Stk);
                false -> xan_t15_find_sym(al_cdr(Stk), Needle)
            end
        end
    end.

%% Recognize a `(record ...)` / `(!record ...)` type form.
% -spec xan_t15_rec_form_p(any()) -> boolean().
xan_t15_rec_form_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(X)) of
                true ->
                    case xan_t15_is(al_car(X), "record") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xan_t15_is(al_car(X), "!record")
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Most record types one annotation may nest (design 4.1).
% local
xan_t15_rec_depth_cap() ->
    16.

%% Record context: #(ralias reg canon refs aliases defs) where `ralias` maps a record alias to its struct name,
%% `reg` a struct name to its record info, `canon` a canonical text to its struct name, `refs` a refined alias to
%% `(base binder preds)`, `aliases` every plain alias to its body and `defs` the names the program defines.
% local
xan_t15_rctx(Ralias, Reg, Canon, Refs, Aliases, Defs) ->
    al_vec([Ralias, Reg, Canon, Refs, Aliases, Defs]).

%% Record info: #(sname closed fields) with fields `#(key-lc req type idx nullable preds)` sorted by key.
% local
xan_t15_rinfo(Sname, Closed, Fields) ->
    al_vec([Sname, Closed, Fields]).

%% Value-field name of record field `idx`.
% local
% -spec xan_t15_kfield(integer()) -> string().
xan_t15_kfield(Idx) ->
    ("k" ++ al_str(Idx)).

%% Presence-flag field name of optional record field `idx`.
% local
% -spec xan_t15_hfield(integer()) -> string().
xan_t15_hfield(Idx) ->
    ("h" ++ al_str(Idx)).

%% Accessor or updater symbol of a synthesized record struct.
% -spec xan_t15_rec_op(string(), string()) -> any().
xan_t15_rec_op(Sname, Op) ->
    al_sym((string:lowercase(Sname) ++ "-" ++ Op)).

%% Refinement shape of a type: `(Base binder pred ...)` with a symbol binder, returned as `(base binder preds)`.
% local
xan_t15_refine_shape(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xan_proper_list_p(Ty)) andalso
        (xan_proper_list_len(Ty) >= 3) andalso
        is_atom(al_car(Ty)) andalso
        al_truthy(xan_name_sym_p(al_car(al_cdr(Ty)))) andalso
        (not al_truthy(xan_t15_kw_p(al_car(al_cdr(Ty))))) andalso
        al_pairp(al_nth(2, Ty))) of
        true -> [al_car(Ty), al_car(al_cdr(Ty)), al_cdr(al_cdr(Ty))];
        false -> nil
    end.

%% Resolve a field type to `(base preds)` through refined aliases (chains included, depth-capped); preds are
%% already instantiated over the binder symbol `p` returned alongside: `(base binder preds)`.
% local
% -spec xan_t15_field_refine(any(), any(), any(), integer()) -> any().
xan_t15_field_refine(Ty, Refs, Aliases, Depth) ->
    case (Depth > 32) of
        true -> nil;
        false -> case (is_atom(Ty) andalso
            (not (Ty =:= nil orelse Ty =:= [])) andalso
            maps:is_key(string:lowercase(al_str(Ty)), Aliases)) of
            true -> R = xan_t18_rec_follow_refine(Ty, Aliases, 0),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xan_t15_refine_merge(R, Refs, Aliases, Depth)
            end;
            false -> R_1 = xan_t15_refine_shape(Ty),
            case (R_1 =:= nil orelse R_1 =:= []) of
                true -> nil;
                false -> xan_t15_refine_merge(R_1, Refs, Aliases, Depth)
            end
        end
    end.

%% Combine one refinement layer with the layers of its base alias, renaming the base's binder to ours.
% local
% -spec xan_t15_refine_merge(any(), any(), any(), integer()) -> any().
xan_t15_refine_merge(R, Refs, Aliases, Depth) ->
    Inner = xan_t15_field_refine(al_car(R), Refs, Aliases, al_wrap((Depth + 1))),
    case (Inner =:= nil orelse Inner =:= []) of
        true -> R;
        false ->
            [
                al_car(Inner),
                al_car(al_cdr(R)),
                xan_append_fast(
                    xan_t15_subst_sym_list(al_nth(2, Inner), al_car(al_cdr(Inner)), al_car(al_cdr(R))),
                    al_nth(2, R)
                )
            ]
    end.

%% Substitute a symbol by a term in every form of a list (quoted data untouched).
xan_t15_subst_sym_list(Xs, From, To) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Xs;
        false -> al_cons(xan_t15_subst_sym(al_car(Xs), From, To), xan_t15_subst_sym_list(al_cdr(Xs), From, To))
    end.

%% Substitute a symbol by a term in one form, leaving quoted data and shadowed `let`/`let*` scopes untouched.
xan_t15_subst_sym(E, From, To) ->
    xan_t12_subst_pred(E, From, To).

%% True when a type (through plain aliases) contains a record anywhere below a container head (a quoted singleton
%% symbol `'circle` is a literal, never a type reference, even when it case-folds to an alias name).
% local
% -spec xan_t15_nested_rec_p(any(), any(), boolean(), integer()) -> boolean().
xan_t15_nested_rec_p(Ty, Rc, Top, Depth) ->
    case (Depth > 64) of
        true -> true;
        false -> case al_truthy(xan_t15_rec_form_p(Ty)) of
            true -> (not al_truthy(Top));
            false -> case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
                true -> S = string:lowercase(al_str(Ty)),
                case ((not al_truthy(Top)) andalso maps:is_key(S, al_at(Rc, 0))) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (not al_truthy(Top)) of true -> string_eq_at(S, 0, xan_t15_rec_pfx()); false -> nil end
                end;
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= quote)) of
                    true -> nil;
                    false -> case ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xan_proper_list_p(Ty))) of
                        true -> xan_t15_nested_rec_list_p(al_cdr(Ty), Rc, Depth);
                        false -> nil
                    end
                end
            end
        end
    end.

%% xan-t15-nested-rec-p over the arguments of a container type.
% local
% -spec xan_t15_nested_rec_list_p(any(), any(), integer()) -> boolean().
xan_t15_nested_rec_list_p(Xs, Rc, Depth) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xan_t15_nested_rec_p(al_car(Xs), Rc, nil, al_wrap((Depth + 1)))) of
            true -> true;
            false -> xan_t15_nested_rec_list_p(al_cdr(Xs), Rc, Depth)
        end
    end.

%% Wave-T12 features below a container inside a record field (refined aliases, singleton unions, length variables)
%% are beyond the direct-field boundary of design 4.7 and fail closed.
% local
% -spec xan_t15_nested_t12_p(any(), any(), boolean(), integer()) -> boolean().
xan_t15_nested_t12_p(Ty, Aliases, Top, Depth) ->
    case (Depth > 64) of
        true -> true;
        false -> case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
            true -> ((not al_truthy(Top)) andalso (not al_null(xan_t18_rec_follow_refine(Ty, Aliases, 0))));
            false -> case (not ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xan_proper_list_p(Ty)))) of
                true -> nil;
                false -> case (al_car(Ty) =:= quote) of
                    true -> (not al_truthy(Top));
                    false -> case ((not al_truthy(Top)) andalso (not al_null(xan_t15_refine_shape(Ty)))) of
                        true -> true;
                        false -> case (al_truthy(xan_t15_is(al_car(Ty), "vec")) andalso
                            (xan_proper_list_len(Ty) =:= 3) andalso
                            is_atom(al_nth(2, Ty))) of
                            true -> true;
                            false -> case al_truthy(xan_t15_is(al_car(Ty), "or")) of
                                true -> xan_t15_nested_t12_list_p(al_cdr(Ty), Aliases, Top, Depth);
                                false -> xan_t15_nested_t12_list_p(al_cdr(Ty), Aliases, nil, Depth)
                            end
                        end
                    end
                end
            end
        end
    end.

%% xan-t15-nested-t12-p over a list of type arguments.
% local
% -spec xan_t15_nested_t12_list_p(any(), any(), boolean(), integer()) -> boolean().
xan_t15_nested_t12_list_p(Xs, Aliases, Top, Depth) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xan_t15_nested_t12_p(al_car(Xs), Aliases, Top, al_wrap((Depth + 1)))) of
            true -> true;
            false -> xan_t15_nested_t12_list_p(al_cdr(Xs), Aliases, Top, Depth)
        end
    end.

%% Parse the fields of a record form into `#(key-lc req raw-type)` triples plus the openness flag, or an error.
% local
% -spec xan_t15_parse_fields(any(), #{string() => boolean()}, any()) -> any().
xan_t15_parse_fields(Fs, Seen, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> [true | al_cons(true, lists:reverse(Acc))];
        false -> case al_truthy(xan_t15_is(al_car(Fs), "&open")) of
            true -> case al_null(al_cdr(Fs)) of
                true -> [true | al_cons(nil, lists:reverse(Acc))];
                false -> case (al_pairp(al_cdr(Fs)) andalso
                    al_null(al_cdr(al_cdr(Fs))) andalso
                    is_atom(al_car(al_cdr(Fs))) andalso
                    (not al_truthy(xan_t15_kw_p(al_car(al_cdr(Fs)))))) of
                    true -> al_cons(nil, ("Unmodelled record operation: row variable " ++ al_str(al_car(al_cdr(Fs)))));
                    false -> al_cons(nil, "Type error: &open must end a record type")
                end
            end;
            false -> F = al_car(Fs),
            case (not ((is_list(F) andalso F =/= []) andalso al_truthy(xan_proper_list_p(F)))) of
                true -> al_cons(nil, ("Type error: malformed record field " ++ format_sexp(F) ++ ", expected (:key T) or (:key :opt T)"));
                false -> case (not al_truthy(xan_t15_kw_p(al_car(F)))) of
                    true -> al_cons(nil, ("Type error: record key must be a keyword symbol, got " ++ format_sexp(al_car(F))));
                    false -> case (not (((xan_proper_list_len(F) =:= 2) andalso (not al_truthy(xan_t15_kw_p(al_car(al_cdr(F)))))) orelse
                        ((xan_proper_list_len(F) =:= 3) andalso
                            al_truthy(xan_t15_is(al_car(al_cdr(F)), ":opt")) andalso
                            (not al_truthy(xan_t15_kw_p(al_nth(2, F))))))) of
                        true -> al_cons(nil, ("Type error: malformed record field " ++ format_sexp(F) ++ ", expected (:key T) or (:key :opt T)"));
                        false -> case maps:is_key(string:lowercase(al_str(al_car(F))), Seen) of
                            true -> al_cons(nil, ("Type error: duplicate record key " ++ string:lowercase(al_str(al_car(F)))));
                            false -> xan_t15_parse_fields(
                                al_cdr(Fs),
                                al_put(Seen, string:lowercase(al_str(al_car(F))), true),
                                al_cons(al_vec([
                                    string:lowercase(al_str(al_car(F))),
                                    (xan_proper_list_len(F) =:= 2),
                                    case (xan_proper_list_len(F) =:= 2) of
                                        true -> al_car(al_cdr(F));
                                        false -> al_nth(2, F)
                                    end
                                ]), Acc)
                            )
                        end
                    end
                end
            end
        end
    end.

%% Insert one parsed field into a key-sorted list.
% local
xan_t15_ins_field(F, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [F];
        false -> case al_truthy(xan_t15_str_lt(al_at(F, 0), al_at(al_car(Xs), 0), 0)) of
            true -> al_cons(F, Xs);
            false -> al_cons(al_car(Xs), xan_t15_ins_field(F, al_cdr(Xs)))
        end
    end.

%% Bytewise string order (shorter prefix first), the canonical key order.
% -spec xan_t15_str_lt(string(), string(), integer()) -> boolean().
xan_t15_str_lt(A, B, I) ->
    case (I >= al_len(B)) of
        true -> nil;
        false -> case (I >= al_len(A)) of
            true -> true;
            false -> case (al_at(A, I) < al_at(B, I)) of
                true -> true;
                false -> case (al_at(A, I) > al_at(B, I)) of
                    true -> nil;
                    false -> xan_t15_str_lt(A, B, al_wrap((I + 1)))
                end
            end
        end
    end.

%% Sort parsed fields by key.
% local
xan_t15_sort_fields(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xan_t15_sort_fields(al_cdr(Xs), xan_t15_ins_field(al_car(Xs), Acc))
    end.

%% True when a type admits nil, so an optional key of that type needs its presence flag to tell absent from nil.
% local
% -spec xan_t15_nullable_p(any()) -> boolean().
xan_t15_nullable_p(Ty) ->
    case (Ty =:= nil orelse Ty =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xan_t15_is(Ty, "any") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xan_t15_is(Ty, "nil") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (is_list(Ty) andalso Ty =/= []) of
                                true ->
                                    case xan_t15_is(al_car(Ty), "?") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case al_truthy(xan_t15_is(al_car(Ty), "or")) of
                                                true ->
                                                    (not al_null(member(nil, al_cdr(Ty))));
                                                false -> nil
                                            end
                                    end;
                                false -> nil
                            end
                    end
            end
    end.

%% Canonicalize a record form, registering it (and every record nested in a field) in the context. Returns
%% `(vec ok sname-or-error rc)`.
% -spec xan_t15_canon_rec(any(), any(), integer()) -> any().
xan_t15_canon_rec(R, Rc, Depth) ->
    case (Depth > xan_t15_rec_depth_cap()) of
        true -> al_vec([nil, "Type error: record type nests deeper than 16 levels", Rc]);
        false ->
            Pf = xan_t15_parse_fields(al_cdr(R), #{}, nil),
            case al_null(al_car(Pf)) of
                true -> al_vec([nil, al_cdr(Pf), Rc]);
                false ->
                    Fr = xan_t15_canon_fields(xan_t15_sort_fields(al_cdr(al_cdr(Pf)), nil), Rc, Depth, 0, nil),
                    case al_null(al_at(Fr, 0)) of
                        true -> Fr;
                        false -> xan_t15_register(al_car(al_cdr(Pf)), al_at(Fr, 1), al_at(Fr, 2))
                    end
            end
    end.

%% True when a canonical field type names a registered record shape any of whose fields (recursively) is refined.
% -spec xan_t15_refined_rec_p(any(), any()) -> boolean().
xan_t15_refined_rec_p(Ty, Rc) ->
    Ri = case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> al_map_get_or(al_at(Rc, 1), string:lowercase(al_str(Ty)), nil);
        false -> nil
    end,
    case (not (Ri =:= nil orelse Ri =:= [])) of
        true ->
            xan_t15_refined_fields_p(al_at(Ri, 2), Rc);
        false -> nil
    end.

%% True when some field carries refinement predicates or is itself a refined nested record.
% local
% -spec xan_t15_refined_fields_p(any(), any()) -> boolean().
xan_t15_refined_fields_p(Fs, Rc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (not al_null(al_at(al_car(Fs), 5))) of
            true -> true;
            false -> case al_truthy(xan_t15_refined_rec_p(al_at(al_car(Fs), 2), Rc)) of
                true -> true;
                false -> xan_t15_refined_fields_p(al_cdr(Fs), Rc)
            end
        end
    end.

%% Canonicalize each sorted field: nested records become their struct names, refined field types are reduced to
%% their base with the predicates kept, and fail-closed shapes are rejected. Returns `(vec ok fields-or-err rc)`.
% local
% -spec xan_t15_canon_fields(any(), any(), integer(), integer(), any()) -> any().
xan_t15_canon_fields(Fs, Rc, Depth, Idx, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_vec([true, lists:reverse(Acc), Rc]);
        false ->
            F = al_car(Fs),
            Raw = al_at(F, 2),
            Aliases = al_at(Rc, 4),
            Rr = xan_t15_canon_ftype(Raw, Rc, Depth),
            case al_null(al_at(Rr, 0)) of
                true -> Rr;
                false -> case al_truthy(xan_t15_nested_rec_p(al_at(Rr, 1), al_at(Rr, 2), true, 0)) of
                    true -> al_vec([
                        nil,
                        ("Unmodelled record operation: record nested inside a container in field " ++ al_at(F, 0)),
                        Rc
                    ]);
                    false -> case al_truthy(xan_t15_nested_t12_p(Raw, Aliases, true, 0)) of
                        true -> al_vec([
                            nil,
                            ("Unmodelled record operation: Wave-T12 type nested inside record field " ++ al_at(F, 0)),
                            Rc
                        ]);
                        false -> case al_truthy(xan_t15_refined_rec_p(al_at(Rr, 1), al_at(Rr, 2))) of
                            true -> al_vec([
                                nil,
                                ("Unmodelled record operation: record with refined fields nested in record field " ++ al_at(F, 0)),
                                Rc
                            ]);
                            false -> Ref = xan_t15_field_refine(Raw, al_at(Rc, 3), Aliases, 0),
                            Ty = case (Ref =:= nil orelse Ref =:= []) of
                                true -> al_at(Rr, 1);
                                false -> al_car(Ref)
                            end,
                            Preds = case (Ref =:= nil orelse Ref =:= []) of
                                true -> nil;
                                false -> xan_t15_subst_sym_list(al_nth(2, Ref), al_car(al_cdr(Ref)), '__xan_fld')
                            end,
                            xan_t15_canon_fields(
                                al_cdr(Fs),
                                al_at(Rr, 2),
                                Depth,
                                al_wrap((Idx + 1)),
                                al_cons(al_vec([al_at(F, 0), al_at(F, 1), Ty, Idx, xan_t15_nullable_p(Ty), Preds]), Acc)
                            )
                        end
                    end
                end
            end
    end.

%% Canonicalize one field type: a direct record form or record alias becomes its struct name.
% local
% -spec xan_t15_canon_ftype(any(), any(), integer()) -> any().
xan_t15_canon_ftype(Raw, Rc, Depth) ->
    case al_truthy(xan_t15_rec_form_p(Raw)) of
        true -> xan_t15_canon_rec(Raw, Rc, al_wrap((Depth + 1)));
        false -> case (is_atom(Raw) andalso
            (not (Raw =:= nil orelse Raw =:= [])) andalso
            maps:is_key(string:lowercase(al_str(Raw)), al_at(Rc, 0))) of
            true -> al_vec([true, al_sym(maps:get(string:lowercase(al_str(Raw)), al_at(Rc, 0), nil)), Rc]);
            false -> case ((is_list(Raw) andalso Raw =/= []) andalso
                al_truthy(xan_proper_list_p(Raw)) andalso
                al_truthy(xan_t15_find_rec_form([Raw]))) of
                true -> al_vec([nil, "Unmodelled record operation: record nested inside a container", Rc]);
                false -> al_vec([true, Raw, Rc])
            end
        end
    end.

%% True when a record form occurs anywhere inside a type.
% local
% -spec xan_t15_find_rec_form(any()) -> boolean().
xan_t15_find_rec_form(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_truthy(xan_t15_rec_form_p(al_car(Stk))) of
            true -> true;
            false -> case al_pairp(al_car(Stk)) of
                true -> xan_t15_find_rec_form([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))]);
                false -> xan_t15_find_rec_form(al_cdr(Stk))
            end
        end
    end.

%% Canonical text of a canonicalized field list (keys sorted, base types, refinement predicates included).
% local
% -spec xan_t15_canon_text(boolean(), any()) -> string().
xan_t15_canon_text(Closed, Fs) ->
    format_sexp(
        al_cons(record, xan_t15_canon_text_fields(
            Fs,
            case al_truthy(Closed) of
                true -> nil;
                false -> ['&open']
            end
        ))
    ).

%% Field part of xan-t15-canon-text.
% local
xan_t15_canon_text_fields(Fs, Tail) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Tail;
        false ->
            F = al_car(Fs),
            al_cons([
    al_sym(al_at(F, 0)),
    case al_truthy(al_at(F, 1)) of
        true -> ':req';
        false -> ':opt'
    end,
    al_at(F, 2),
    al_at(F, 5)
], xan_t15_canon_text_fields(al_cdr(Fs), Tail))
    end.

%% Register a canonical shape under its content-derived struct name (a `_N` suffix resolves hash collisions).
% local
% -spec xan_t15_register(boolean(), any(), any()) -> any().
xan_t15_register(Closed, Fs, Rc) ->
    Txt = xan_t15_canon_text(Closed, Fs),
    case maps:is_key(Txt, al_at(Rc, 2)) of
        true -> al_vec([true, maps:get(Txt, al_at(Rc, 2), nil), Rc]);
        false ->
            Nm = xan_t15_fresh_name((xan_t15_rec_pfx() ++ xan_t15_fnv32_hex(Txt)), al_at(Rc, 1), 1),
            al_vec([
                true,
                Nm,
                xan_t15_rctx(
                    al_at(Rc, 0),
                    al_put(al_at(Rc, 1), Nm, xan_t15_rinfo(Nm, Closed, Fs)),
                    al_put(al_at(Rc, 2), Txt, Nm),
                    al_at(Rc, 3),
                    al_at(Rc, 4),
                    al_at(Rc, 5)
                )
            ])
    end.

%% First free struct name for a hash (the base, then `_2`, `_3`, ...).
% local
% -spec xan_t15_fresh_name(string(), any(), integer()) -> string().
xan_t15_fresh_name(Base, Reg, N) ->
    Nm = case (N =:= 1) of
        true -> Base;
        false -> (Base ++ "_" ++ al_str(N))
    end,
    case maps:is_key(Nm, Reg) of
        true -> xan_t15_fresh_name(Base, Reg, al_wrap((N + 1)));
        false -> Nm
    end.

%% Collect plain aliases and record aliases (`(type Name (record ...))`, possibly through other aliases).
% local
xan_t15_collect_aliases(Forms, Aliases) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Aliases;
        false -> case (al_pairp(al_car(Forms)) andalso
            (al_car(al_car(Forms)) =:= type) andalso
            al_truthy(xan_proper_list_p(al_car(Forms))) andalso
            (xan_proper_list_len(al_car(Forms)) =:= 3) andalso
            is_atom(al_car(al_cdr(al_car(Forms))))) of
            true -> xan_t15_collect_aliases(
                al_cdr(Forms),
                al_put(Aliases, string:lowercase(al_str(al_car(al_cdr(al_car(Forms))))), al_nth(2, al_car(Forms)))
            );
            false -> xan_t15_collect_aliases(al_cdr(Forms), Aliases)
        end
    end.

%% Register every record alias, following alias-of-alias chains; generic record aliases fail closed.
% local
xan_t15_reg_aliases(Ks, Rc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_vec([true, nil, Rc]);
        false ->
            R = xan_t15_alias_rec(al_car(Ks), Rc, 0),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t15_reg_aliases(al_cdr(Ks), al_at(R, 2))
            end
    end.

%% Resolve one alias: when it reaches a record, register the shape and map the alias to the struct.
% local
% -spec xan_t15_alias_rec(string(), any(), integer()) -> any().
xan_t15_alias_rec(K, Rc, Depth) ->
    Body = maps:get(K, al_at(Rc, 4), nil),
    case (Depth > 32) of
        true -> al_vec([true, nil, Rc]);
        false -> case maps:is_key(K, al_at(Rc, 0)) of
            true -> al_vec([true, maps:get(K, al_at(Rc, 0), nil), Rc]);
            false -> case al_truthy(xan_t15_rec_form_p(Body)) of
                true -> R = xan_t15_canon_rec(Body, Rc, 0),
                case al_null(al_at(R, 0)) of
                    true -> R;
                    false ->
                        Rc2 = al_at(R, 2),
                        al_vec([
                            true,
                            al_at(R, 1),
                            xan_t15_rctx(
                                al_put(al_at(Rc2, 0), K, al_at(R, 1)),
                                al_at(Rc2, 1),
                                al_at(Rc2, 2),
                                al_at(Rc2, 3),
                                al_at(Rc2, 4),
                                al_at(Rc2, 5)
                            )
                        ])
                end;
                false -> case (is_atom(Body) andalso
                    (not (Body =:= nil orelse Body =:= [])) andalso
                    maps:is_key(string:lowercase(al_str(Body)), al_at(Rc, 4))) of
                    true -> R_1 = xan_t15_alias_rec(string:lowercase(al_str(Body)), Rc, al_wrap((Depth + 1))),
                    case (al_null(al_at(R_1, 0)) orelse al_null(al_at(R_1, 1))) of
                        true -> R_1;
                        false ->
                            Rc2_1 = al_at(R_1, 2),
                            al_vec([
                                true,
                                al_at(R_1, 1),
                                xan_t15_rctx(
                                    al_put(al_at(Rc2_1, 0), K, al_at(R_1, 1)),
                                    al_at(Rc2_1, 1),
                                    al_at(Rc2_1, 2),
                                    al_at(Rc2_1, 3),
                                    al_at(Rc2_1, 4),
                                    al_at(Rc2_1, 5)
                                )
                            ])
                    end;
                    false -> al_vec([true, nil, Rc])
                end
            end
        end
    end.

%% Generic record aliases `(type (Box a) (record ...))` are outside the modelled subset.
% local
xan_t15_generic_rec_alias(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            (al_car(al_car(Forms)) =:= type) andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            al_pairp(al_car(al_cdr(al_car(Forms)))) andalso
            al_truthy(xan_t15_find_rec_form(al_cdr(al_cdr(al_car(Forms)))))) of
            true -> al_car(al_car(al_cdr(al_car(Forms))));
            false -> xan_t15_generic_rec_alias(al_cdr(Forms))
        end
    end.

%% Rewrite every record type form of a program into its struct name (quoted data untouched). Returns
%% `(vec ok form-or-err rc)`.
xan_t15_rw_types(E, Rc) ->
    case al_truthy(xan_t15_rec_form_p(E)) of
        true -> R = xan_t15_canon_rec(E, Rc, 0),
        case al_null(al_at(R, 0)) of
            true -> R;
            false -> al_vec([true, al_sym(al_at(R, 1)), al_at(R, 2)])
        end;
        false -> case (not (is_list(E) andalso E =/= [])) of
            true -> al_vec([true, E, Rc]);
            false -> case (al_car(E) =:= quote) of
                true -> al_vec([true, E, Rc]);
                false -> A = xan_t15_rw_types(al_car(E), Rc),
                case al_null(al_at(A, 0)) of
                    true -> A;
                    false ->
                        D = xan_t15_rw_types(al_cdr(E), al_at(A, 2)),
                        case al_null(al_at(D, 0)) of
                            true -> D;
                            false -> al_vec([true, al_cons(al_at(A, 1), al_at(D, 1)), al_at(D, 2)])
                        end
                end
            end
        end
    end.

%% Struct declaration of one record shape: a value field per key and a presence flag per optional key.
% local
xan_t15_struct_decl(Ri) ->
    [struct | al_cons(al_sym(al_at(Ri, 0)), xan_t18_rec_open_struct_fields(Ri, xan_t15_struct_fields(al_at(Ri, 2), nil)))].

%% Field list of xan-t15-struct-decl.
% local
xan_t15_struct_fields(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fs),
            Ty = case (al_truthy(al_at(F, 1)) orelse al_truthy(al_at(F, 4))) of
                true -> al_at(F, 2);
                false -> ['?', al_at(F, 2)]
            end,
            A1 = al_cons([al_sym(xan_t15_kfield(al_at(F, 3))), Ty], Acc),
            xan_t15_struct_fields(
                al_cdr(Fs),
                case al_truthy(al_at(F, 1)) of
                    true -> A1;
                    false -> al_cons([al_sym(xan_t15_hfield(al_at(F, 3))), bool], A1)
                end
            )
    end.

%% Struct declarations of every registered shape, dependencies (nested shapes) first.
% local
xan_t15_struct_decls(Rc) ->
    xan_t15_struct_decls_loop(maps:keys(al_at(Rc, 1)), Rc, #{}, nil).

%% Depth-first emission of shapes so a nested shape is declared before its container.
% local
xan_t15_struct_decls_loop(Ks, Rc, Done, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = xan_t15_emit_shape(al_car(Ks), Rc, Done, Acc),
            xan_t15_struct_decls_loop(al_cdr(Ks), Rc, al_car(R), al_cdr(R))
    end.

%% Emit one shape after the shapes its fields name.
% local
% -spec xan_t15_emit_shape(string(), any(), any(), any()) -> any().
xan_t15_emit_shape(Nm, Rc, Done, Acc) ->
    case maps:is_key(Nm, Done) of
        true -> al_cons(Done, Acc);
        false ->
            Ri = maps:get(Nm, al_at(Rc, 1), nil),
            R = xan_t15_emit_deps(al_at(Ri, 2), Rc, al_put(Done, Nm, true), Acc),
            [al_car(R) | al_cons(xan_t15_struct_decl(Ri), al_cdr(R))]
    end.

%% Emit the shapes named by a field list.
% local
xan_t15_emit_deps(Fs, Rc, Done, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(Done, Acc);
        false ->
            Ty = al_at(al_car(Fs), 2),
            case (is_atom(Ty) andalso
                (not (Ty =:= nil orelse Ty =:= [])) andalso
                maps:is_key(al_str(Ty), al_at(Rc, 1))) of
                true ->
                    R = xan_t15_emit_shape(al_str(Ty), Rc, Done, Acc),
                    xan_t15_emit_deps(al_cdr(Fs), Rc, al_car(R), al_cdr(R));
                false -> xan_t15_emit_deps(al_cdr(Fs), Rc, Done, Acc)
            end
    end.

%% Struct name a (rewritten) type denotes when it is exactly a record, following record aliases.
xan_t15_ty_rec(Ty, Rc) ->
    case (not (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= [])))) of
        true -> nil;
        false -> case maps:is_key(al_str(Ty), al_at(Rc, 1)) of
            true -> al_str(Ty);
            false -> case maps:is_key(string:lowercase(al_str(Ty)), al_at(Rc, 0)) of
                true -> maps:get(string:lowercase(al_str(Ty)), al_at(Rc, 0), nil);
                false -> nil
            end
        end
    end.

%% Walker environment: #(vars rc sigs) where `vars` maps a bound name to its record kind (`'none` when bound but
%% not a record, `'clo` when bound to a closure result) and `sigs` maps a def or constructor name to
%% `(param-types ret-type)`.
% local
xan_t15_wenv(Vars, Rc, Sigs) ->
    al_vec([Vars, Rc, Sigs]).

%% Look up a field of a record by key.
% local
% -spec xan_t15_field_of(any(), string()) -> any().
xan_t15_field_of(Ri, K) ->
    xan_t15_field_of_loop(al_at(Ri, 2), K).

%% Loop of xan-t15-field-of.
% local
% -spec xan_t15_field_of_loop(any(), string()) -> any().
xan_t15_field_of_loop(Fs, K) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_at(al_car(Fs), 0) =:= K) of
            true -> al_car(Fs);
            false -> xan_t15_field_of_loop(al_cdr(Fs), K)
        end
    end.

%% Literal record key `(quote :k)`, case-folded, or nil.
% local
xan_t15_lit_key(K) ->
    case ((is_list(K) andalso K =/= []) andalso
        (al_car(K) =:= quote) andalso
        al_pairp(al_cdr(K)) andalso
        al_null(al_cdr(al_cdr(K))) andalso
        al_truthy(xan_t15_kw_p(al_car(al_cdr(K))))) of
        true -> string:lowercase(al_str(al_car(al_cdr(K))));
        false -> nil
    end.

%% Walk result constructors: success `(vec t expr kind)` or failure `(vec nil msg nil)`.
% local
xan_t15_ok(E, K) ->
    al_vec([true, E, K]).

%% Failure result of the record walker.
% local
% -spec xan_t15_bad(string()) -> any().
xan_t15_bad(Msg) ->
    al_vec([nil, Msg, nil]).

%% Rewrite a list of argument forms, each with no record context, returning `(vec ok exprs kinds)`.
% local
xan_t15_rw_args(Xs, Wenv, Acc, Kacc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), lists:reverse(Kacc)]);
        false ->
            R = xan_t15_rw_expr(al_car(Xs), Wenv, nil),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t15_rw_args(al_cdr(Xs), Wenv, al_cons(al_at(R, 1), Acc), al_cons(al_at(R, 2), Kacc))
            end
    end.

%% True when any kind in a list is a record (a record value escaping into an unmodelled position).
% local
% -spec xan_t15_any_rec_k(any()) -> boolean().
xan_t15_any_rec_k(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case is_list(al_car(Ks)) of
            true -> true;
            false -> xan_t15_any_rec_k(al_cdr(Ks))
        end
    end.

%% A map literal `(map ':k v ...)` with literal keyword keys.
% local
% -spec xan_t15_map_lit_p(any()) -> boolean().
xan_t15_map_lit_p(E) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(E)) of
                true ->
                    case (al_car(E) =:= map) of true -> xan_t15_lit_pairs_p(al_cdr(E)); false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% Even list whose keys are literal keywords.
% local
% -spec xan_t15_lit_pairs_p(any()) -> boolean().
xan_t15_lit_pairs_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            al_pairp(al_cdr(Xs)) andalso
            (not al_null(xan_t15_lit_key(al_car(Xs))))) of
            true -> xan_t15_lit_pairs_p(al_cdr(al_cdr(Xs)));
            false -> nil
        end
    end.

%% Rewrite an expression expected to produce record `want` (a struct name or nil): a literal map becomes a checked
%% struct construction, anything else is rewritten normally.
xan_t15_rw_expr(E, Wenv, Want) ->
    case (is_list(Want) andalso al_truthy(xan_t15_map_lit_p(E))) of
        true -> xan_t15_rw_lit(E, Wenv, Want);
        false -> case is_atom(E) of
            true -> K = case ((not (E =:= nil orelse E =:= [])) andalso maps:is_key(E, al_at(Wenv, 0))) of
                true -> maps:get(E, al_at(Wenv, 0), nil);
                false -> nil
            end,
            xan_t15_ok(
                E,
                case (is_list(K) orelse (K =:= clo)) of
                    true -> K;
                    false -> nil
                end
            );
            false -> case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xan_proper_list_p(E)))) of
                true -> xan_t15_ok(E, nil);
                false -> case (not is_atom(al_car(E))) of
                    true -> R = xan_t15_rw_args(E, Wenv, nil, nil),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false -> case al_truthy(xan_t15_any_rec_k(al_at(R, 2))) of
                            true -> xan_t15_bad("Unmodelled record operation: record value in a dynamic call");
                            false -> xan_t15_ok(al_at(R, 1), nil)
                        end
                    end;
                    false -> case (al_car(E) =:= quote) of
                        true -> xan_t15_ok(E, nil);
                        false -> xan_t15_rw_form(E, Wenv, Want)
                    end
                end
            end
        end
    end.

%% Dispatch a symbol-headed form: binders, control flow, record operations, known calls and everything else.
% local
xan_t15_rw_form(E, Wenv, Want) ->
    Hd = al_car(E),
    case maps:is_key(Hd, al_at(Wenv, 0)) of
        true -> xan_t15_rw_generic(E, Wenv);
        false -> case al_truthy(member(Hd, ['let', 'let*', 'par-let'])) of
            true -> xan_t15_rw_let(E, Wenv, Want);
            false -> case al_truthy(member(Hd, [bind, 'mv-let', match, 'case'])) of
                true -> xan_t15_rw_scoped(E, Wenv, Want);
                false -> case (Hd =:= lambda) of
                    true -> xan_t15_rw_lambda(E, Wenv);
                    false -> case al_truthy(member(Hd, ['if', progn, 'when', unless])) of
                        true -> xan_t15_rw_ctl(E, Wenv, Want);
                        false -> case (Hd =:= 'cond') of
                            true -> xan_t15_rw_cond(E, Wenv, Want);
                            false -> case al_truthy(member(Hd, [funcall, apply])) of
                                true -> R = xan_t15_rw_generic(E, Wenv),
                                case al_null(al_at(R, 0)) of
                                    true -> R;
                                    false -> xan_t15_ok(al_at(R, 1), clo)
                                end;
                                false -> case (al_truthy(xan_t15_rec_op_name_p(Hd)) andalso
                                    (not maps:is_key(string:lowercase(al_str(Hd)), al_at(Wenv, 2)))) of
                                    true -> xan_t15_rw_recop(E, Wenv);
                                    false -> case maps:is_key(string:lowercase(al_str(Hd)), al_at(Wenv, 2)) of
                                        true -> xan_t15_rw_call(E, Wenv);
                                        false -> xan_t15_rw_generic(E, Wenv)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Every name a binding pattern introduces (quoted data excluded); keywords, `t` and `nil` bind nothing.
xan_t15_pat_syms(P, Acc) ->
    case (is_atom(P) andalso
        (not (P =:= nil orelse P =:= [])) andalso
        (not (P =:= true)) andalso
        (not al_truthy(xan_t15_kw_p(P)))) of
        true -> al_cons(P, Acc);
        false -> case (not (is_list(P) andalso P =/= [])) of
            true -> Acc;
            false -> case (al_car(P) =:= quote) of
                true -> Acc;
                false -> xan_t15_pat_syms(al_cdr(P), xan_t15_pat_syms(al_car(P), Acc))
            end
        end
    end.

%% Shadow every listed name (bound to a non-record local).
xan_t15_env_none(Syms, Env) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Env;
        false -> xan_t15_env_none(al_cdr(Syms), al_put(Env, al_car(Syms), none))
    end.

%% `bind` / `mv-let` / `match` / `case`: the producer or scrutinee keeps the outer scope, the names a binder or
%% pattern introduces shadow outer bindings in the bodies, and `case` datums are never rewritten.
% local
xan_t15_rw_scoped(E, Wenv, Want) ->
    case (not (al_pairp(al_cdr(E)) andalso al_pairp(al_cdr(al_cdr(E))))) of
        true -> xan_t15_rw_generic(E, Wenv);
        false -> case al_truthy(member(al_car(E), [bind, 'mv-let'])) of
            true -> Pr = xan_t15_rw_expr(al_nth(2, E), Wenv, nil),
            case al_null(al_at(Pr, 0)) of
                true -> Pr;
                false -> case al_truthy(xan_t15_reck_p(al_at(Pr, 2))) of
                    true -> xan_t15_bad("Unmodelled record operation: record value in a bind producer");
                    false -> W2 = xan_t15_wenv(
                        xan_t15_env_none(xan_t15_pat_syms(al_car(al_cdr(E)), nil), al_at(Wenv, 0)),
                        al_at(Wenv, 1),
                        al_at(Wenv, 2)
                    ),
                    R = xan_t15_rw_tails(al_cdr(al_cdr(al_cdr(E))), W2, Want, nil, nil, nil),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false -> xan_t15_ok([al_car(E) | [al_car(al_cdr(E)) | al_cons(al_at(Pr, 1), al_at(R, 1))]], al_at(R, 2))
                    end
                end
            end;
            false -> Sr = xan_t15_rw_expr(al_car(al_cdr(E)), Wenv, nil),
            case al_null(al_at(Sr, 0)) of
                true -> Sr;
                false -> case ((al_car(E) =:= match) andalso
                    is_list(al_at(Sr, 2)) andalso
                    al_truthy(xan_t18a_t15_arms_p(al_cdr(al_cdr(E))))) of
                    true -> xan_t18a_t15_match(E, Sr, Wenv, Want);
                    false -> case al_truthy(xan_t15_reck_p(al_at(Sr, 2))) of
                        true -> xan_t15_bad("Unmodelled record operation: record value as a match or case scrutinee");
                        false -> R_1 = xan_t15_rw_arms(al_cdr(al_cdr(E)), Wenv, Want, (al_car(E) =:= match), nil, nil),
                        case al_null(al_at(R_1, 0)) of
                            true -> R_1;
                            false -> xan_t15_ok([al_car(E) | al_cons(al_at(Sr, 1), al_at(R_1, 1))], xan_t15_join_kinds(al_at(R_1, 2)))
                        end
                    end
                end
            end
        end
    end.

%% Clauses of `match` (pattern names shadow) or `case` (datums kept verbatim); every body is a tail.
% local
% -spec xan_t15_rw_arms(any(), any(), any(), boolean(), any(), any()) -> any().
xan_t15_rw_arms(Cls, Wenv, Want, Pat, Acc, Ks) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), Ks]);
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xan_proper_list_p(Cl)))) of
                true -> xan_t15_bad("Unmodelled record operation: malformed match or case clause");
                false ->
                    W2 = case al_truthy(Pat) of
                        true ->
                            xan_t15_wenv(
                                xan_t15_env_none(xan_t15_pat_syms(al_car(Cl), nil), al_at(Wenv, 0)),
                                al_at(Wenv, 1),
                                al_at(Wenv, 2)
                            );
                        false -> Wenv
                    end,
                    Br = xan_t15_rw_tails(al_cdr(Cl), W2, Want, nil, nil, nil),
                    case al_null(al_at(Br, 0)) of
                        true -> Br;
                        false ->
                            xan_t15_rw_arms(
                                al_cdr(Cls),
                                Wenv,
                                Want,
                                Pat,
                                al_cons(al_cons(al_car(Cl), al_at(Br, 1)), Acc),
                                al_cons(al_at(Br, 2), Ks)
                            )
                    end
            end
    end.

%% Builtins that read or update maps: the record operations of design 4.4.
% local
% -spec xan_t15_rec_op_name_p(any()) -> boolean().
xan_t15_rec_op_name_p(Hd) ->
    (not al_null(member(
    Hd,
    [
        get,
        'map-get',
        'get-or',
        'map-get-or',
        has,
        'map-has',
        put,
        'map-put',
        del,
        'map-del',
        len,
        'map-len',
        'map-merge',
        'map-keys',
        'map-vals'
    ]
))).

%% An ordinary form: rewrite the arguments; a record argument here would escape the model, so it fails closed.
% local
xan_t15_rw_generic(E, Wenv) ->
    R = xan_t15_rw_args(al_cdr(E), Wenv, nil, nil),
    case al_null(al_at(R, 0)) of
        true -> R;
        false -> case al_truthy(xan_t15_any_rec_k(al_at(R, 2))) of
            true -> xan_t15_bad(("Unmodelled record operation: record value passed to " ++ al_str(al_car(E))));
            false -> xan_t15_ok(al_cons(al_car(E), al_at(R, 1)), nil)
        end
    end.

%% `if` / `progn` / `when` / `unless`: tails inherit the expected record and must agree on their record kind.
% local
xan_t15_rw_ctl(E, Wenv, Want) ->
    N = xan_proper_list_len(E),
    case (N < 2) of
        true -> xan_t15_ok(E, nil);
        false ->
            C = case (al_car(E) =:= progn) of
                true -> nil;
                false -> xan_t15_rw_expr(al_car(al_cdr(E)), Wenv, nil)
            end,
            case ((not (C =:= nil orelse C =:= [])) andalso al_null(al_at(C, 0))) of
                true -> C;
                false ->
                    Head = case (al_car(E) =:= progn) of
                        true -> [progn];
                        false -> [al_car(E), al_at(C, 1)]
                    end,
                    Rest = case (al_car(E) =:= progn) of
                        true -> al_cdr(E);
                        false -> al_cdr(al_cdr(E))
                    end,
                    R = xan_t15_rw_tails(Rest, Wenv, Want, (al_car(E) =:= 'if'), nil, nil),
                    ImplicitNil = case member(al_car(E), ['when', unless]) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((al_car(E) =:= 'if') andalso (N =:= 3))
                    end,
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false ->
                            xan_t15_ok(
                                xan_append_fast(Head, al_at(R, 1)),
                                case al_truthy(ImplicitNil) of
                                    true -> xan_t15_join_kinds([al_at(R, 2), nil]);
                                    false -> al_at(R, 2)
                                end
                            )
                    end
            end
    end.

%% Rewrite body forms: non-final forms of a sequence carry no record context; for `if` every branch is a tail.
%% Returns `(vec ok exprs kind)`; tails that disagree on their record kind yield no kind.
% local
% -spec xan_t15_rw_tails(any(), any(), any(), boolean(), any(), any()) -> any().
xan_t15_rw_tails(Xs, Wenv, Want, AllTails, Acc, Ks) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), xan_t15_join_kinds(Ks)]);
        false ->
            TailP = case AllTails of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_null(al_cdr(Xs))
            end,
            R0 = xan_t15_rw_expr(
                al_car(Xs),
                Wenv,
                case al_truthy(TailP) of
                    true -> Want;
                    false -> nil
                end
            ),
            Co = case (al_truthy(TailP) andalso
                al_truthy(al_at(R0, 0)) andalso
                is_list(Want) andalso
                is_list(al_at(R0, 2)) andalso
                (not (al_at(R0, 2) =:= Want))) of
                true -> xan_t18_rec_coerce_open(al_at(R0, 1), al_at(R0, 2), Want, al_at(Wenv, 1));
                false -> nil
            end,
            R = case (Co =:= nil orelse Co =:= []) of
                true -> R0;
                false -> Co
            end,
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> case ((not al_truthy(TailP)) andalso is_list(al_at(R, 2))) of
                    true -> xan_t15_bad("Unmodelled record operation: discarded record value");
                    false -> xan_t15_rw_tails(
                        al_cdr(Xs),
                        Wenv,
                        Want,
                        AllTails,
                        al_cons(al_at(R, 1), Acc),
                        case al_truthy(TailP) of
                            true -> al_cons(al_at(R, 2), Ks);
                            false -> Ks
                        end
                    )
                end
            end
    end.

%% One record kind when every tail agrees on it, else nil (the caller then treats the value as unmodelled).
% local
xan_t15_join_kinds(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case (not is_list(al_car(Ks))) of
            true -> case al_truthy(xan_t15_any_rec_k(Ks)) of
                true -> mixed;
                false -> nil
            end;
            false -> case al_null(al_cdr(Ks)) of
                true -> al_car(Ks);
                false -> case (al_car(Ks) =:= xan_t15_join_kinds(al_cdr(Ks))) of
                    true -> al_car(Ks);
                    false -> mixed
                end
            end
        end
    end.

%% `cond` clauses: tests carry no record context, bodies are tails.
% local
xan_t15_rw_cond(E, Wenv, Want) ->
    R = xan_t15_rw_clauses(al_cdr(E), Wenv, Want, nil, nil),
    case al_null(al_at(R, 0)) of
        true -> R;
        false -> xan_t15_ok(al_cons('cond', al_at(R, 1)), xan_t15_join_kinds(al_at(R, 2)))
    end.

%% Loop of xan-t15-rw-cond.
% local
xan_t15_rw_clauses(Cls, Wenv, Want, Acc, Ks) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), Ks]);
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xan_proper_list_p(Cl)))) of
                true -> xan_t15_rw_clauses(al_cdr(Cls), Wenv, Want, al_cons(Cl, Acc), Ks);
                false ->
                    Tr = case ((al_car(Cl) =:= true) orelse al_truthy(xan_t15_is(al_car(Cl), "else"))) of
                        true -> xan_t15_ok(al_car(Cl), nil);
                        false -> xan_t15_rw_expr(al_car(Cl), Wenv, nil)
                    end,
                    case al_null(al_at(Tr, 0)) of
                        true -> Tr;
                        false ->
                            Br = xan_t15_rw_tails(al_cdr(Cl), Wenv, Want, nil, nil, nil),
                            case al_null(al_at(Br, 0)) of
                                true -> Br;
                                false ->
                                    xan_t15_rw_clauses(
                                        al_cdr(Cls),
                                        Wenv,
                                        Want,
                                        al_cons(al_cons(al_at(Tr, 1), al_at(Br, 1)), Acc),
                                        al_cons(al_at(Br, 2), Ks)
                                    )
                            end
                    end
            end
    end.

%% True for a kind that carries a record (a struct name, or tails disagreeing on one).
% local
% -spec xan_t15_reck_p(any()) -> boolean().
xan_t15_reck_p(K) ->
    (is_list(K) orelse (K =:= mixed)).

%% Bind one let binder (`x` or `(x T)`) given its rewritten initializer's kind, enforcing the no-cast rule.
% local
xan_t15_bind_one(B, Wenv, InitR) ->
    Typed = al_pairp(al_car(B)),
    Nm = case al_truthy(Typed) of
        true -> al_car(al_car(B));
        false -> al_car(B)
    end,
    Want = case al_truthy(Typed) of
        true -> xan_t15_ty_rec(al_car(al_cdr(al_car(B))), al_at(Wenv, 1));
        false -> nil
    end,
    Co = case (is_list(Want) andalso is_list(al_at(InitR, 2)) andalso (not (Want =:= al_at(InitR, 2)))) of
        true -> xan_t18_rec_coerce_open(al_at(InitR, 1), al_at(InitR, 2), Want, al_at(Wenv, 1));
        false -> nil
    end,
    Ir = case (Co =:= nil orelse Co =:= []) of
        true -> InitR;
        false -> Co
    end,
    K = al_at(Ir, 2),
    case al_null(al_at(Ir, 0)) of
        true -> Ir;
        false -> case (K =:= mixed) of
            true -> xan_t15_bad("Unmodelled record operation: record value with an ambiguous shape");
            false -> case (is_list(Want) andalso (not (Want =:= K))) of
                true -> xan_t15_bad(("Type error: cannot cast an untyped value into (record ...) at a let binder; pass it" ++ " through a typed function parameter"));
                false -> case (al_truthy(Typed) andalso is_list(K) andalso (not (Want =:= K))) of
                    true -> xan_t15_bad(("Unmodelled record operation: record bound to " ++ al_str(Nm) ++ " at another type"));
                    false -> xan_t15_ok(
                        [al_car(B), al_at(Ir, 1)],
                        case is_list(K) of
                            true -> K;
                            false -> case (K =:= clo) of
                                true -> clo;
                                false -> none
                            end
                        end
                    )
                end
            end
        end
    end.

%% Rewrite let/let* bindings: `seq` threads the environment through the initializers (let*), otherwise every
%% initializer sees the outer environment. Returns `(vec ok binds vars)`.
% local
% -spec xan_t15_rw_binds(any(), any(), boolean(), any(), any()) -> any().
xan_t15_rw_binds(Bs, Wenv, Seq, Vars, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), Vars]);
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B))))) of
                true -> xan_t15_rw_binds(al_cdr(Bs), Wenv, Seq, Vars, al_cons(B, Acc));
                false ->
                    Ienv = case al_truthy(Seq) of
                        true -> xan_t15_wenv(Vars, al_at(Wenv, 1), al_at(Wenv, 2));
                        false -> Wenv
                    end,
                    Want = case al_pairp(al_car(B)) of
                        true -> xan_t15_ty_rec(al_car(al_cdr(al_car(B))), al_at(Wenv, 1));
                        false -> nil
                    end,
                    Ir = xan_t15_rw_expr(al_car(al_cdr(B)), Ienv, Want),
                    case al_null(al_at(Ir, 0)) of
                        true -> Ir;
                        false ->
                            Br = xan_t15_bind_one(B, Wenv, Ir),
                            case al_null(al_at(Br, 0)) of
                                true -> Br;
                                false ->
                                    Nm = case al_pairp(al_car(B)) of
                                        true -> al_car(al_car(B));
                                        false -> al_car(B)
                                    end,
                                    xan_t15_rw_binds(
                                        al_cdr(Bs),
                                        Wenv,
                                        Seq,
                                        case is_atom(Nm) of
                                            true -> al_put(Vars, Nm, al_at(Br, 2));
                                            false -> Vars
                                        end,
                                        al_cons(al_at(Br, 1), Acc)
                                    )
                            end
                    end
            end
    end.

%% `let` / `let*`: bind, then rewrite the body with the record expectation on its tail.
% local
xan_t15_rw_let(E, Wenv, Want) ->
    case (not (al_pairp(al_cdr(E)) andalso al_truthy(xan_proper_list_p(al_car(al_cdr(E)))))) of
        true -> xan_t15_rw_generic(E, Wenv);
        false ->
            Br = xan_t15_rw_binds(al_car(al_cdr(E)), Wenv, (al_car(E) =:= 'let*'), al_at(Wenv, 0), nil),
            case al_null(al_at(Br, 0)) of
                true -> Br;
                false ->
                    R = xan_t15_rw_tails(
                        al_cdr(al_cdr(E)),
                        xan_t15_wenv(al_at(Br, 2), al_at(Wenv, 1), al_at(Wenv, 2)),
                        Want,
                        nil,
                        nil,
                        nil
                    ),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false -> xan_t15_ok([al_car(E) | al_cons(al_at(Br, 1), al_at(R, 1))], al_at(R, 2))
                    end
            end
    end.

%% Bind a parameter list: a parameter of record type carries its record kind (guarded at the boundary), every other
%% parameter shadows outer bindings of its name.
% local
xan_t15_bind_params(Ps, Rc, Vars) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Vars;
        false -> case is_atom(al_car(Ps)) of
            true -> xan_t15_bind_params(
                al_cdr(Ps),
                Rc,
                case al_null(al_car(Ps)) of
                    true -> Vars;
                    false -> al_put(Vars, al_car(Ps), none)
                end
            );
            false -> case (al_pairp(al_car(Ps)) andalso is_atom(al_car(al_car(Ps))) andalso al_pairp(al_cdr(al_car(Ps)))) of
                true -> K = xan_t15_ty_rec(al_car(al_cdr(al_car(Ps))), Rc),
                xan_t15_bind_params(
                    al_cdr(Ps),
                    Rc,
                    al_put(Vars, al_car(al_car(Ps)), case is_list(K) of
                        true -> K;
                        false -> none
                    end)
                );
                false -> xan_t15_bind_params(al_cdr(Ps), Rc, Vars)
            end
        end
    end.

%% `lambda`: parameters bind, an annotated record return is the body's expectation; the closure itself is no record.
% local
xan_t15_rw_lambda(E, Wenv) ->
    case (not (al_pairp(al_cdr(E)) andalso al_truthy(xan_proper_list_p(al_car(al_cdr(E)))))) of
        true -> xan_t15_rw_generic(E, Wenv);
        false ->
            HasRet = case al_pairp(al_cdr(al_cdr(E))) of
                true ->
                    case al_truthy(xan_arrow_sym_p(al_nth(2, E))) of
                        true ->
                            al_pairp(al_cdr(al_cdr(al_cdr(E))));
                        false -> nil
                    end;
                false -> nil
            end,
            Want = case al_truthy(HasRet) of
                true -> xan_t15_ty_rec(al_nth(3, E), al_at(Wenv, 1));
                false -> nil
            end,
            Head = case al_truthy(HasRet) of
                true -> [lambda, al_car(al_cdr(E)), al_nth(2, E), al_nth(3, E)];
                false -> [lambda, al_car(al_cdr(E))]
            end,
            Body = case al_truthy(HasRet) of
                true -> al_cdr(al_cdr(al_cdr(al_cdr(E))));
                false -> al_cdr(al_cdr(E))
            end,
            R = xan_t15_rw_tails(
                Body,
                xan_t15_wenv(
                    xan_t15_bind_params(al_car(al_cdr(E)), al_at(Wenv, 1), al_at(Wenv, 0)),
                    al_at(Wenv, 1),
                    al_at(Wenv, 2)
                ),
                Want,
                nil,
                nil,
                nil
            ),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t15_ok(xan_append_fast(Head, al_at(R, 1)), nil)
            end
    end.

%% A call to a known def, constructor, accessor or updater: each argument meets its parameter's record type, a
%% record never flows into a non-record parameter, and the result carries the declared return's record kind.
% local
xan_t15_rw_call(E, Wenv) ->
    Sig = maps:get(string:lowercase(al_str(al_car(E))), al_at(Wenv, 2), nil),
    Pts = al_car(Sig),
    case ((not (xan_proper_list_len(Pts) =:= xan_proper_list_len(al_cdr(E)))) orelse
        (not al_null(member('&rest', Pts)))) of
        true -> xan_t15_rw_generic(E, Wenv);
        false ->
            R = xan_t15_rw_call_args(al_cdr(E), Pts, Wenv, al_car(E), 1, nil),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t15_ok(al_cons(al_car(E), al_at(R, 1)), xan_t15_ty_rec(al_car(al_cdr(Sig)), al_at(Wenv, 1)))
            end
    end.

%% Loop of xan-t15-rw-call over arguments and parameter types.
% local
% -spec xan_t15_rw_call_args(any(), any(), any(), any(), integer(), any()) -> any().
xan_t15_rw_call_args(As, Pts, Wenv, F, I, Acc) ->
    case (not (is_list(As) andalso As =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), nil]);
        false ->
            Want = xan_t15_ty_rec(al_car(Pts), al_at(Wenv, 1)),
            R0 = xan_t15_rw_expr(al_car(As), Wenv, Want),
            Co = case (al_truthy(al_at(R0, 0)) andalso
                is_list(Want) andalso
                is_list(al_at(R0, 2)) andalso
                (not (al_at(R0, 2) =:= Want))) of
                true -> xan_t18_rec_coerce_open(al_at(R0, 1), al_at(R0, 2), Want, al_at(Wenv, 1));
                false -> nil
            end,
            R = case (Co =:= nil orelse Co =:= []) of
                true -> R0;
                false -> Co
            end,
            K = al_at(R, 2),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> case (al_truthy(xan_t15_reck_p(K)) andalso (not (K =:= Want))) of
                    true -> xan_t15_bad(
                        ("Unmodelled record operation: record value passed as argument " ++ al_str(I) ++ " of " ++ al_str(F) ++ case is_list(Want) of
                            true -> " at another record shape";
                            false -> ""
                        end)
                    );
                    false -> case (is_list(Want) andalso (K =:= clo)) of
                        true -> xan_t15_bad(("Unmodelled record operation: record obtained from a closure result (argument " ++ al_str(I) ++ " of " ++ al_str(F) ++ ")"));
                        false -> xan_t15_rw_call_args(al_cdr(As), al_cdr(Pts), Wenv, F, al_wrap((I + 1)), al_cons(al_at(R, 1), Acc))
                    end
                end
            end
    end.

%% Check a literal record construction against its declared shape and build it in source evaluation order.
% local
% -spec xan_t15_rw_lit(any(), any(), string()) -> any().
xan_t15_rw_lit(E, Wenv, Want) ->
    Ri = maps:get(Want, al_at(al_at(Wenv, 1), 1), nil),
    xan_t15_lit_loop(al_cdr(E), Ri, Wenv, 0, nil, nil, #{}).

%% Bind every literal value to a temporary in source order, then construct the struct from the bound fields.
% local
% -spec xan_t15_lit_loop(any(), any(), any(), integer(), any(), any(), #{string() => boolean()}) -> any().
xan_t15_lit_loop(Xs, Ri, Wenv, I, Binds, Got, Seen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xan_t15_lit_finish(Ri, lists:reverse(Binds), Got);
        false ->
            K = xan_t15_lit_key(al_car(Xs)),
            F = xan_t15_field_of(Ri, K),
            case maps:is_key(K, Seen) of
                true -> xan_t15_bad(("Type error: duplicate record key " ++ K));
                false -> case ((F =:= nil orelse F =:= []) andalso al_truthy(al_at(Ri, 1))) of
                    true -> xan_t15_bad(("Type error: closed record does not accept key " ++ K));
                    false -> case (F =:= nil orelse F =:= []) of
                        true -> R = xan_t15_rw_expr(al_car(al_cdr(Xs)), Wenv, nil),
                        Tmp = al_sym(("__xan_m" ++ al_str(I))),
                        case al_null(al_at(R, 0)) of
                            true -> R;
                            false -> case al_truthy(xan_t15_reck_p(al_at(R, 2))) of
                                true -> xan_t15_bad(("Unmodelled record operation: record value in extra key " ++ K));
                                false -> xan_t15_lit_loop(
                                    al_cdr(al_cdr(Xs)),
                                    Ri,
                                    Wenv,
                                    al_wrap((I + 1)),
                                    al_cons([Tmp, al_at(R, 1)], Binds),
                                    Got,
                                    al_put(Seen, K, true)
                                )
                            end
                        end;
                        false -> Want = xan_t15_ty_rec(al_at(F, 2), al_at(Wenv, 1)),
                        R_1 = xan_t15_rw_expr(al_car(al_cdr(Xs)), Wenv, Want),
                        Tmp_1 = al_sym(("__xan_m" ++ al_str(I))),
                        case al_null(al_at(R_1, 0)) of
                            true -> R_1;
                            false -> case (al_truthy(xan_t15_reck_p(al_at(R_1, 2))) andalso (not (al_at(R_1, 2) =:= Want))) of
                                true -> xan_t15_bad(("Unmodelled record operation: record value in field " ++ K));
                                false -> xan_t15_lit_loop(
                                    al_cdr(al_cdr(Xs)),
                                    Ri,
                                    Wenv,
                                    al_wrap((I + 1)),
                                    al_cons([
                                        Tmp_1,
                                        case al_truthy(al_at(F, 1)) of
                                            true -> al_at(R_1, 1);
                                            false -> xan_t15_opt_val(F, al_at(R_1, 1))
                                        end
                                    ], Binds),
                                    al_put(case (Got =:= nil orelse Got =:= []) of
                                        true -> #{};
                                        false -> Got
                                    end, K, Tmp_1),
                                    al_put(Seen, K, true)
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Constructor call over the bound temporaries; a missing required key is the design's checked-literal error.
% local
xan_t15_lit_finish(Ri, Binds, Got) ->
    Args = xan_t15_lit_args(
        al_at(Ri, 2),
        case (Got =:= nil orelse Got =:= []) of
            true -> #{};
            false -> Got
        end,
        nil
    ),
    case is_list(Args) of
        true -> xan_t15_bad(("Type error: record is missing required key " ++ Args));
        false ->
            xan_t15_ok(
                [
                    'let*',
                    Binds,
                    al_cons(al_sym(("make-" ++ string:lowercase(al_at(Ri, 0)))), xan_t18_rec_open_lit_args(Ri, Args))
                ],
                al_at(Ri, 0)
            )
    end.

%% Constructor arguments in struct field order: a required key's temporary, an optional key's temporary and `t`
%% when present or `nil nil` when absent; the first missing required key is returned as a string instead.
% local
xan_t15_lit_args(Fs, Got, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_at(al_car(Fs), 0), Got) of
            true -> V = maps:get(al_at(al_car(Fs), 0), Got, nil),
            xan_t15_lit_args(
                al_cdr(Fs),
                Got,
                case al_truthy(al_at(al_car(Fs), 1)) of
                    true -> al_cons(V, Acc);
                    false -> [true | al_cons(V, Acc)]
                end
            );
            false -> case al_truthy(al_at(al_car(Fs), 1)) of
                true -> al_at(al_car(Fs), 0);
                false -> xan_t15_lit_args(al_cdr(Fs), Got, [nil | al_cons(nil, Acc)])
            end
        end
    end.

%% Rewrite a record operation whose receiver is a validated record; any other receiver keeps the plain map
%% operation (which the kernel does not model, so it still fails closed downstream).
% local
xan_t15_rw_recop(E, Wenv) ->
    R0 = case al_pairp(al_cdr(E)) of
        true -> xan_t15_rw_expr(al_car(al_cdr(E)), Wenv, nil);
        false -> xan_t15_ok(nil, nil)
    end,
    case al_null(al_at(R0, 0)) of
        true -> R0;
        false -> case (al_at(R0, 2) =:= clo) of
            true -> xan_t15_bad(("Unmodelled record operation: record obtained from a closure result in " ++ al_str(al_car(E))));
            false -> case (al_at(R0, 2) =:= mixed) of
                true -> xan_t15_bad("Unmodelled record operation: record value with an ambiguous shape");
                false -> case (not is_list(al_at(R0, 2))) of
                    true -> xan_t15_rw_generic(E, Wenv);
                    false -> xan_t15_recop_on(
                        al_car(E),
                        al_at(R0, 1),
                        maps:get(al_at(R0, 2), al_at(al_at(Wenv, 1), 1), nil),
                        al_cdr(al_cdr(E)),
                        Wenv
                    )
                end
            end
        end
    end.

%% Dispatch one record operation by its (case-folded) builtin name.
% local
xan_t15_recop_on(Op, Rx, Ri, Rest, Wenv) ->
    S = string:lowercase(al_str(Op)),
    case al_truthy(member(Op, ['map-merge'])) of
        true -> xan_t15_op_merge(Rx, Ri, Rest, Wenv);
        false -> case al_truthy(member(Op, [len, 'map-len'])) of
            true -> xan_t15_op_len(Rx, Ri, Rest);
            false -> case al_truthy(member(Op, ['map-keys', 'map-vals'])) of
                true -> xan_t15_bad(("Unmodelled record operation: " ++ S ++ " of a record"));
                false -> case (not ((is_list(Rest) andalso Rest =/= []) andalso (not al_null(xan_t15_lit_key(al_car(Rest)))))) of
                    true -> xan_t15_bad(("Unmodelled record operation: dynamic key in " ++ S));
                    false -> K = xan_t15_lit_key(al_car(Rest)),
                    F = xan_t15_field_of(Ri, K),
                    case ((F =:= nil orelse F =:= []) andalso
                        (not al_truthy(al_at(Ri, 1))) andalso
                        (not al_truthy(member(Op, [put, 'map-put'])))) of
                        true -> xan_t15_bad(("Unmodelled record operation: undeclared key " ++ K ++ " of an open record in " ++ S));
                        false -> case al_truthy(member(Op, [get, 'map-get'])) of
                            true -> xan_t15_op_get(Rx, Ri, F, K, al_cdr(Rest));
                            false -> case al_truthy(member(Op, ['get-or', 'map-get-or'])) of
                                true -> xan_t15_op_get_or(Rx, Ri, F, K, al_cdr(Rest), Wenv);
                                false -> case al_truthy(member(Op, [has, 'map-has'])) of
                                    true -> xan_t15_op_has(Rx, Ri, F, al_cdr(Rest));
                                    false -> case al_truthy(member(Op, [put, 'map-put'])) of
                                        true -> xan_t15_op_put(Rx, Ri, F, K, al_cdr(Rest), Wenv);
                                        false -> xan_t15_op_del(Rx, Ri, F, K, al_cdr(Rest))
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% The declared keys of a record, for the unknown-key diagnostic.
% local
% -spec xan_t15_keys_text(any(), string()) -> string().
xan_t15_keys_text(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            xan_t15_keys_text(
                al_cdr(Fs),
                case (Acc =:= "") of
                    true -> al_at(al_car(Fs), 0);
                    false -> (Acc ++ ", " ++ al_at(al_car(Fs), 0))
                end
            )
    end.

%% Unknown-key diagnostic of design 4.8.
% local
% -spec xan_t15_no_key(any(), string()) -> any().
xan_t15_no_key(Ri, K) ->
    xan_t15_bad(("Type error: record has no key " ++ K ++ " (declared keys: " ++ xan_t15_keys_text(al_at(Ri, 2), "") ++ ")")).

%% Struct name of a canonicalized field type that is itself a record, else nil.
% local
xan_t15_sname_of(Ty) ->
    case (is_atom(Ty) andalso
        (not (Ty =:= nil orelse Ty =:= [])) andalso
        al_truthy(string_eq_at(al_str(Ty), 0, xan_t15_rec_pfx()))) of
        true -> al_str(Ty);
        false -> nil
    end.

%% Value accessor of a field.
% local
xan_t15_kacc(Ri, F) ->
    xan_t15_rec_op(al_at(Ri, 0), xan_t15_kfield(al_at(F, 3))).

%% Presence accessor of an optional field.
% local
xan_t15_hacc(Ri, F) ->
    xan_t15_rec_op(al_at(Ri, 0), xan_t15_hfield(al_at(F, 3))).

%% `(get r 'k)`: the field (nil when absent, which the struct holds for an absent optional key). A required nested
%% record field stays a validated record.
% local
% -spec xan_t15_op_get(any(), any(), any(), string(), any()) -> any().
xan_t15_op_get(Rx, Ri, F, K, More) ->
    case (not (More =:= nil orelse More =:= [])) of
        true -> xan_t15_bad("Unmodelled record operation: get with extra arguments");
        false -> case (F =:= nil orelse F =:= []) of
            true -> xan_t15_no_key(Ri, K);
            false -> xan_t15_ok(
                [xan_t15_kacc(Ri, F), Rx],
                case al_truthy(al_at(F, 1)) of
                    true -> xan_t15_sname_of(al_at(F, 2));
                    false -> nil
                end
            )
        end
    end.

%% `(get-or r 'k d)`: every argument is evaluated once, left to right; presence decides the result.
% local
% -spec xan_t15_op_get_or(any(), any(), any(), string(), any(), any()) -> any().
xan_t15_op_get_or(Rx, Ri, F, K, More, Wenv) ->
    case (not ((is_list(More) andalso More =/= []) andalso al_null(al_cdr(More)))) of
        true -> xan_t15_bad("Unmodelled record operation: get-or needs exactly one default");
        false ->
            Dr = xan_t15_rw_expr(al_car(More), Wenv, nil),
            case al_null(al_at(Dr, 0)) of
                true -> Dr;
                false -> case al_truthy(xan_t15_reck_p(al_at(Dr, 2))) of
                    true -> xan_t15_bad("Unmodelled record operation: record value as a get-or default");
                    false -> case (F =:= nil orelse F =:= []) of
                        true -> xan_t15_no_key(Ri, K);
                        false -> case al_truthy(al_at(F, 1)) of
                            true -> xan_t15_ok(
                                ['let', [['__xan_r', Rx], ['__xan_d', al_at(Dr, 1)]], [xan_t15_kacc(Ri, F), '__xan_r']],
                                xan_t15_sname_of(al_at(F, 2))
                            );
                            false -> case al_truthy(xan_t15_nonnil_ty_p(al_at(F, 2))) of
                                true -> xan_t15_ok(
                                    [
                                        'let',
                                        [['__xan_r', Rx], ['__xan_d', al_at(Dr, 1)]],
                                        [
                                            'let',
                                            [['__xan_v', [xan_t15_kacc(Ri, F), '__xan_r']]],
                                            ['if', [null, '__xan_v'], '__xan_d', '__xan_v']
                                        ]
                                    ],
                                    nil
                                );
                                false -> xan_t15_ok(
                                    [
                                        'let',
                                        [['__xan_r', Rx], ['__xan_d', al_at(Dr, 1)]],
                                        ['if', [xan_t15_hacc(Ri, F), '__xan_r'], [xan_t15_kacc(Ri, F), '__xan_r'], '__xan_d']
                                    ],
                                    nil
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Field types whose values are never nil (`false`, `'()` and nullable types all are, or may be, nil).
% local
% -spec xan_t15_nonnil_ty_p(any()) -> boolean().
xan_t15_nonnil_ty_p(Ty) ->
    (is_atom(Ty) andalso
        (not (Ty =:= nil orelse Ty =:= [])) andalso
        (not al_null(member(
            string:lowercase(al_str(Ty)),
            ["i64", "fixnum", "int", "integer", "num", "number", "f64", "str", "string", "sym", "symbol"]
        )))).

%% `(has r 'k)`: a required key is always present, an optional key reads its flag, an undeclared key of a closed
%% record is never present.
% local
xan_t15_op_has(Rx, Ri, F, More) ->
    case (not (More =:= nil orelse More =:= [])) of
        true -> xan_t15_bad("Unmodelled record operation: has with extra arguments");
        false -> case (F =:= nil orelse F =:= []) of
            true -> xan_t15_ok([progn, Rx, nil], nil);
            false -> case al_truthy(al_at(F, 1)) of
                true -> xan_t15_ok([progn, Rx, true], nil);
                false -> xan_t15_ok(['if', [xan_t15_hacc(Ri, F), Rx], true, nil], nil)
            end
        end
    end.

%% `(put r 'k v)`: a declared key only; the value meets the field type through the struct updater (whose kind
%% check is the verifier's), and an optional key becomes present. Refinement facts of the field are not carried.
% local
% -spec xan_t15_op_put(any(), any(), any(), string(), any(), any()) -> any().
xan_t15_op_put(Rx, Ri, F, K, More, Wenv) ->
    case (not ((is_list(More) andalso More =/= []) andalso al_null(al_cdr(More)))) of
        true -> xan_t15_bad("Unmodelled record operation: put needs exactly one value");
        false -> case (F =:= nil orelse F =:= []) of
            true -> case al_truthy(al_at(Ri, 1)) of
                true -> xan_t15_no_key(Ri, K);
                false -> xan_t15_bad(("Type error: record has no key " ++ K ++ " (an open record's row may hold it at another type)"))
            end;
            false -> Want = xan_t15_ty_rec(al_at(F, 2), al_at(Wenv, 1)),
            Vr = xan_t15_rw_expr(al_car(More), Wenv, Want),
            UpdK = xan_t15_rec_op(al_at(Ri, 0), ("with-" ++ xan_t15_kfield(al_at(F, 3)))),
            case al_null(al_at(Vr, 0)) of
                true -> Vr;
                false -> case (al_truthy(xan_t15_reck_p(al_at(Vr, 2))) andalso (not (al_at(Vr, 2) =:= Want))) of
                    true -> xan_t15_bad(("Type error: record key " ++ K ++ " expects " ++ format_sexp(al_at(F, 2)) ++ ", got a record"));
                    false -> case (is_list(Want) andalso (not (al_at(Vr, 2) =:= Want))) of
                        true -> xan_t15_bad(("Unmodelled record operation: unvalidated value stored in record field " ++ K));
                        false -> case al_truthy(al_at(F, 1)) of
                            true -> xan_t15_ok([UpdK, Rx, al_at(Vr, 1)], al_at(Ri, 0));
                            false -> xan_t15_ok(
                                [
                                    xan_t15_rec_op(al_at(Ri, 0), ("with-" ++ xan_t15_hfield(al_at(F, 3)))),
                                    [UpdK, Rx, xan_t15_opt_val(F, al_at(Vr, 1))],
                                    true
                                ],
                                al_at(Ri, 0)
                            )
                        end
                    end
                end
            end
        end
    end.

%% A value stored under a present optional key meets the declared field type itself (the struct slot is widened
%% to `(? T)` only so an absent key can hold nil), so `nil` is rejected for a non-nullable optional field.
% local
xan_t15_opt_val(F, V) ->
    case al_truthy(al_at(F, 4)) of
        true -> V;
        false -> ['let', [[['__xan_ov', al_at(F, 2)], V]], '__xan_ov']
    end.

%% `(del r 'k)`: deleting a required or undeclared key is rejected (design 4.4); an optional key becomes absent.
% local
% -spec xan_t15_op_del(any(), any(), any(), string(), any()) -> any().
xan_t15_op_del(Rx, Ri, F, K, More) ->
    case (not (More =:= nil orelse More =:= [])) of
        true -> xan_t15_bad("Unmodelled record operation: del with extra arguments");
        false -> case (F =:= nil orelse F =:= []) of
            true -> xan_t15_bad(("Type error: record has no key " ++ K ++ " to delete"));
            false -> case al_truthy(al_at(F, 1)) of
                true -> xan_t15_bad(("Type error: cannot delete required record key " ++ K));
                false -> xan_t15_ok(
                    [
                        xan_t15_rec_op(al_at(Ri, 0), ("with-" ++ xan_t15_hfield(al_at(F, 3)))),
                        [xan_t15_rec_op(al_at(Ri, 0), ("with-" ++ xan_t15_kfield(al_at(F, 3)))), Rx, nil],
                        nil
                    ],
                    al_at(Ri, 0)
                )
            end
        end
    end.

%% `(len r)` of a closed record: its required key count plus one per present optional key.
% local
xan_t15_op_len(Rx, Ri, Rest) ->
    case (not (Rest =:= nil orelse Rest =:= [])) of
        true -> xan_t15_bad("Unmodelled record operation: len with extra arguments");
        false -> case (not al_truthy(al_at(Ri, 1))) of
            true -> xan_t15_bad("Unmodelled record operation: len of an open record");
            false -> xan_t15_ok(
                ['let', [['__xan_r', Rx]], xan_t15_len_sum(al_at(Ri, 2), Ri, xan_t15_count_req(al_at(Ri, 2), 0))],
                nil
            )
        end
    end.

%% Number of required fields.
% local
% -spec xan_t15_count_req(any(), integer()) -> integer().
xan_t15_count_req(Fs, N) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> N;
        false -> case al_truthy(al_at(al_car(Fs), 1)) of
            true -> xan_t15_count_req(al_cdr(Fs), al_wrap((N + 1)));
            false -> xan_t15_count_req(al_cdr(Fs), N)
        end
    end.

%% Sum term adding one per present optional field to the required count.
% local
xan_t15_len_sum(Fs, Ri, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false -> case al_truthy(al_at(al_car(Fs), 1)) of
            true -> xan_t15_len_sum(al_cdr(Fs), Ri, Acc);
            false -> xan_t15_len_sum(al_cdr(Fs), Ri, ['+', Acc, ['if', [xan_t15_hacc(Ri, al_car(Fs)), '__xan_r'], 1, 0]])
        end
    end.

%% `(map-merge r1 r2)` of two closed records: per key, a right required field wins, a right optional field falls
%% back to the left one (both must have one type), and the result shape must be a declared record shape.
% local
xan_t15_op_merge(Rx, Ri, Rest, Wenv) ->
    case (not ((is_list(Rest) andalso Rest =/= []) andalso al_null(al_cdr(Rest)))) of
        true -> xan_t15_bad("Unmodelled record operation: map-merge needs two records");
        false ->
            R2 = xan_t15_rw_expr(al_car(Rest), Wenv, nil),
            case al_null(al_at(R2, 0)) of
                true -> R2;
                false -> case (not is_list(al_at(R2, 2))) of
                    true -> xan_t15_bad("Unmodelled record operation: map-merge of a record and an unvalidated map");
                    false -> Rj = maps:get(al_at(R2, 2), al_at(al_at(Wenv, 1), 1), nil),
                    case (not (al_truthy(al_at(Ri, 1)) andalso al_truthy(al_at(Rj, 1)))) of
                        true -> xan_t15_bad("Unmodelled record operation: map-merge of an open record");
                        false -> xan_t15_merge_build(Rx, al_at(R2, 1), Ri, Rj, al_at(Wenv, 1))
                    end
                end
            end
    end.

%% Compute the merged shape, look it up among the declared shapes and emit its construction.
% local
xan_t15_merge_build(Ra, Rb, Ri, Rj, Rc) ->
    Mf = xan_t15_merge_fields(al_at(Ri, 2), al_at(Rj, 2), nil),
    case is_list(Mf) of
        true -> xan_t15_bad(Mf);
        false ->
            Fs = xan_t15_renumber(xan_t15_sort_fields(Mf, nil), 0, nil),
            Txt = xan_t15_canon_text(true, Fs),
            case (not maps:is_key(Txt, al_at(Rc, 2))) of
                true -> xan_t15_bad(("Unmodelled record operation: map-merge result shape " ++ Txt ++ " is not a declared record type"));
                false ->
                    Nm = maps:get(Txt, al_at(Rc, 2), nil),
                    xan_t15_ok(
                        [
                            'let',
                            [['__xan_a', Ra], ['__xan_b', Rb]],
                            al_cons(al_sym(("make-" ++ string:lowercase(Nm))), xan_t15_merge_args(Fs, Ri, Rj, nil))
                        ],
                        Nm
                    )
            end
    end.

%% Merged field records `#(key req type idx nullable preds)` (indices assigned later), or an error string.
% local
xan_t15_merge_fields(Fa, Fb, Acc) ->
    case (Fa =:= nil orelse Fa =:= []) of
        true -> xan_append_fast(lists:reverse(Acc), xan_t15_only_fields(Fb, nil));
        false -> F = al_car(Fa),
        G = xan_t15_field_of_loop(Fb, al_at(F, 0)),
        case (G =:= nil orelse G =:= []) of
            true -> xan_t15_merge_fields(al_cdr(Fa), Fb, al_cons(F, Acc));
            false -> case al_truthy(al_at(G, 1)) of
                true -> xan_t15_merge_fields(al_cdr(Fa), xan_t15_drop_key(Fb, al_at(F, 0)), al_cons(G, Acc));
                false -> case (not ((al_at(F, 2) =:= al_at(G, 2)) andalso (al_at(F, 5) =:= al_at(G, 5)))) of
                    true -> ("Unmodelled record operation: map-merge joins key " ++ al_at(F, 0) ++ " at two types");
                    false -> xan_t15_merge_fields(
                        al_cdr(Fa),
                        xan_t15_drop_key(Fb, al_at(F, 0)),
                        al_cons(al_vec([al_at(F, 0), al_at(F, 1), al_at(F, 2), 0, al_at(F, 4), al_at(F, 5)]), Acc)
                    )
                end
            end
        end
    end.

%% Copy of a field list.
% local
xan_t15_only_fields(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_t15_only_fields(al_cdr(Fs), al_cons(al_car(Fs), Acc))
    end.

%% A field list without one key.
% local
% -spec xan_t15_drop_key(any(), string()) -> any().
xan_t15_drop_key(Fs, K) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_at(al_car(Fs), 0) =:= K) of
            true -> al_cdr(Fs);
            false -> al_cons(al_car(Fs), xan_t15_drop_key(al_cdr(Fs), K))
        end
    end.

%% Reassign field indices in key order.
% local
% -spec xan_t15_renumber(any(), integer(), any()) -> any().
xan_t15_renumber(Fs, I, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fs),
            xan_t15_renumber(
                al_cdr(Fs),
                al_wrap((I + 1)),
                al_cons(al_vec([al_at(F, 0), al_at(F, 1), al_at(F, 2), I, al_at(F, 4), al_at(F, 5)]), Acc)
            )
    end.

%% Constructor arguments of a merge, in the merged struct's field order.
% local
xan_t15_merge_args(Fs, Ri, Rj, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_at(al_car(Fs), 0),
            Fa = xan_t15_field_of(Ri, K),
            Fb = xan_t15_field_of(Rj, K),
            Va = case (Fa =:= nil orelse Fa =:= []) of
                true -> nil;
                false -> [xan_t15_kacc(Ri, Fa), '__xan_a']
            end,
            Vb = case (Fb =:= nil orelse Fb =:= []) of
                true -> nil;
                false -> [xan_t15_kacc(Rj, Fb), '__xan_b']
            end,
            Ha = case ((Fa =:= nil orelse Fa =:= []) orelse al_truthy(al_at(Fa, 1))) of
                true -> (not (Fa =:= nil orelse Fa =:= []));
                false -> [xan_t15_hacc(Ri, Fa), '__xan_a']
            end,
            Hb = case ((Fb =:= nil orelse Fb =:= []) orelse al_truthy(al_at(Fb, 1))) of
                true -> (not (Fb =:= nil orelse Fb =:= []));
                false -> [xan_t15_hacc(Rj, Fb), '__xan_b']
            end,
            V = case (Fb =:= nil orelse Fb =:= []) of
                true -> Va;
                false -> case (Fa =:= nil orelse Fa =:= []) of
                    true -> Vb;
                    false -> case al_truthy(al_at(Fb, 1)) of
                        true -> Vb;
                        false -> ['if', Hb, Vb, Va]
                    end
                end
            end,
            H = case (Fb =:= nil orelse Fb =:= []) of
                true -> Ha;
                false -> case (Fa =:= nil orelse Fa =:= []) of
                    true -> Hb;
                    false -> case al_truthy(al_at(Fb, 1)) of
                        true -> true;
                        false -> ['if', ['or', Hb, Ha], true, nil]
                    end
                end
            end,
            xan_t15_merge_args(
                al_cdr(Fs),
                Ri,
                Rj,
                case al_truthy(al_at(al_car(Fs), 1)) of
                    true -> al_cons(V, Acc);
                    false -> [H | al_cons(V, Acc)]
                end
            )
    end.

%% Contract clauses binding a refined record field at a boundary (design 4.7): for each refined field of `subj`'s
%% record, its predicates over the field read, guarded by the presence flag for an optional key.
% local
xan_t15_ref_clauses(Head, Ri, Subj, Acc) ->
    xan_t18_rec_ref_clauses(Head, Ri, Subj, Acc).

%% `requires` clauses for every record parameter with refined fields.
% local
xan_t15_param_ref_reqs(Ps, Rc, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Ps)) andalso
            is_atom(al_car(al_car(Ps))) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            is_list(xan_t15_ty_rec(al_car(al_cdr(al_car(Ps))), Rc))) of
            true -> xan_t15_param_ref_reqs(
                al_cdr(Ps),
                Rc,
                xan_t15_ref_clauses(
                    requires,
                    maps:get(xan_t15_ty_rec(al_car(al_cdr(al_car(Ps))), Rc), al_at(Rc, 1), nil),
                    al_car(al_car(Ps)),
                    Acc
                )
            );
            false -> xan_t15_param_ref_reqs(al_cdr(Ps), Rc, Acc)
        end
    end.

%% Split a def tail into `(prefix . rest)`: the `-> R` spec and capability form stay in the prefix.
% local
xan_t15_split_tail(Tail) ->
    HasRet = case (is_list(Tail) andalso Tail =/= []) of
        true ->
            case al_truthy(xan_arrow_sym_p(al_car(Tail))) of
                true ->
                    al_pairp(al_cdr(Tail));
                false -> nil
            end;
        false -> nil
    end,
    R1 = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(Tail));
        false -> Tail
    end,
    HasCap = case (is_list(R1) andalso R1 =/= []) of
        true ->
            case al_truthy(xan_cap_form_p(al_car(R1))) of true -> al_pairp(al_cdr(R1)); false -> nil end;
        false -> nil
    end,
    al_cons(xan_append_fast(
    case al_truthy(HasRet) of
        true -> [al_car(Tail), al_car(al_cdr(Tail))];
        false -> nil
    end,
    case al_truthy(HasCap) of
        true -> [al_car(R1)];
        false -> nil
    end
), case al_truthy(HasCap) of
    true -> al_cdr(R1);
    false -> R1
end).

%% True for a contract clause head.
% local
% -spec xan_t15_contract_p(any()) -> boolean().
xan_t15_contract_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        (not al_null(member(al_car(X), [requires, ensures, decreases])))).

%% Rewrite leading contract clauses (with `result` bound to the return's record kind in `ensures`).
% local
xan_t15_rw_contracts(Xs, Wenv, Rk, Acc) ->
    case (not ((is_list(Xs) andalso Xs =/= []) andalso
        al_truthy(xan_t15_contract_p(al_car(Xs))) andalso
        al_pairp(al_cdr(Xs)))) of
        true -> al_vec([true, lists:reverse(Acc), Xs]);
        false ->
            Cl = al_car(Xs),
            Env2 = case (al_car(Cl) =:= ensures) of
                true ->
                    xan_t15_wenv(
                        al_put(al_at(Wenv, 0), result, case is_list(Rk) of
                            true -> Rk;
                            false -> none
                        end),
                        al_at(Wenv, 1),
                        al_at(Wenv, 2)
                    );
                false -> Wenv
            end,
            R = xan_t15_rw_args(al_cdr(Cl), Env2, nil, nil),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> case al_truthy(xan_t15_any_rec_k(al_at(R, 2))) of
                    true -> xan_t15_bad("Unmodelled record operation: record value as a contract");
                    false -> xan_t15_rw_contracts(al_cdr(Xs), Wenv, Rk, al_cons(al_cons(al_car(Cl), al_at(R, 1)), Acc))
                end
            end
    end.

%% Rewrite one def: bind its parameters, rewrite contracts and body, add the refinement contracts of record
%% parameters and of a record return, and keep every record value inside record-typed positions.
xan_t15_rec_def(F, Rc, Sigs) ->
    case (not (al_truthy(xan_proper_list_p(F)) andalso
        (xan_proper_list_len(F) >= 4) andalso
        al_truthy(xan_proper_list_p(al_nth(2, F))))) of
        true -> xan_t15_ok(F, nil);
        false ->
            Ps = al_nth(2, F),
            Sp = xan_t15_split_tail(al_cdr(al_cdr(al_cdr(F)))),
            Rt = case (al_pairp(al_car(Sp)) andalso al_truthy(xan_arrow_sym_p(al_car(al_car(Sp))))) of
                true -> al_car(al_cdr(al_car(Sp)));
                false -> nil
            end,
            Rk = xan_t15_ty_rec(Rt, Rc),
            Wenv = xan_t15_wenv(xan_t15_bind_params(Ps, Rc, #{}), Rc, Sigs),
            Cr = xan_t15_rw_contracts(al_cdr(Sp), Wenv, Rk, nil),
            case al_null(al_at(Cr, 0)) of
                true -> Cr;
                false ->
                    Br = xan_t15_rw_tails(al_at(Cr, 2), Wenv, Rk, nil, nil, nil),
                    case al_null(al_at(Br, 0)) of
                        true -> Br;
                        false -> case (al_truthy(xan_t15_reck_p(al_at(Br, 2))) andalso (not (al_at(Br, 2) =:= Rk))) of
                            true -> xan_t15_bad(("Unmodelled record operation: record value returned by " ++ format_sexp(al_car(al_cdr(F)))));
                            false -> case (is_list(Rk) andalso (al_at(Br, 2) =:= clo)) of
                                true -> xan_t15_bad(("Unmodelled record operation: record obtained from a closure result returned by " ++ format_sexp(al_car(al_cdr(F)))));
                                false -> Extra = xan_t15_param_ref_reqs(
                                    Ps,
                                    Rc,
                                    case is_list(Rk) of
                                        true -> xan_t15_ref_clauses(ensures, maps:get(Rk, al_at(Rc, 1), nil), result, nil);
                                        false -> nil
                                    end
                                ),
                                xan_t15_ok(
                                    xan_append_fast(
                                        [al_car(F), al_car(al_cdr(F)), Ps],
                                        xan_append_fast(
                                            al_car(Sp),
                                            xan_append_fast(lists:reverse(Extra), xan_append_fast(al_at(Cr, 1), al_at(Br, 1)))
                                        )
                                    ),
                                    nil
                                )
                            end
                        end
                    end
            end
    end.

%% Declared type of a parameter spec (`x`, `(x T)`, `(x T pred)`), or nil.
% local
xan_t15_param_ty(P) ->
    case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
        true -> al_car(al_cdr(P));
        false -> nil
    end.

%% Parameter types of a parameter list (`&rest` kept so callers can refuse variadic signatures).
% local
xan_t15_param_tys(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xan_t15_is(al_car(Ps), "&rest")) of
            true -> lists:reverse(al_cons('&rest', Acc));
            false -> xan_t15_param_tys(al_cdr(Ps), al_cons(xan_t15_param_ty(al_car(Ps)), Acc))
        end
    end.

%% Signatures of a struct declaration's constructor, accessors and functional updaters.
% local
xan_t15_struct_sigs(Nm, Fields, Sigs) ->
    Ns = string:lowercase(al_str(Nm)),
    Ftys = xan_t15_field_tys(Fields, nil),
    xan_t15_struct_acc_sigs(Ns, Nm, Fields, al_put(Sigs, ("make-" ++ Ns), [Ftys, Nm])).

%% Field types of struct field specs.
% local
xan_t15_field_tys(Fs, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Fs)) andalso al_pairp(al_cdr(al_car(Fs)))) of
            true -> xan_t15_field_tys(al_cdr(Fs), al_cons(al_car(al_cdr(al_car(Fs))), Acc));
            false -> xan_t15_field_tys(al_cdr(Fs), al_cons(nil, Acc))
        end
    end.

%% Accessor and updater signatures of each struct field.
% local
% -spec xan_t15_struct_acc_sigs(string(), any(), any(), any()) -> any().
xan_t15_struct_acc_sigs(Ns, Nm, Fields, Sigs) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Sigs;
        false -> case (al_pairp(al_car(Fields)) andalso
            is_atom(al_car(al_car(Fields))) andalso
            al_pairp(al_cdr(al_car(Fields)))) of
            true -> Fnm = string:lowercase(al_str(al_car(al_car(Fields)))),
            Fty = al_car(al_cdr(al_car(Fields))),
            xan_t15_struct_acc_sigs(
                Ns,
                Nm,
                al_cdr(Fields),
                al_put(al_put(Sigs, (Ns ++ "-" ++ Fnm), [[Nm], Fty]), (Ns ++ "-with-" ++ Fnm), [[Nm, Fty], Nm])
            );
            false -> xan_t15_struct_acc_sigs(Ns, Nm, al_cdr(Fields), Sigs)
        end
    end.

%% Signatures of every top-level def and struct (records already rewritten to their structs).
% local
xan_t15_collect_sigs(Forms, Sigs) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Sigs;
        false -> F = al_car(Forms),
        case ((is_list(F) andalso F =/= []) andalso
            al_truthy(xan_def_head_p(al_car(F))) andalso
            (xan_proper_list_len(F) >= 4) andalso
            al_truthy(xan_proper_list_p(al_nth(2, F)))) of
            true -> Hdr = al_car(al_cdr(F)),
            Nm = case (is_list(Hdr) andalso Hdr =/= []) of
                true -> al_car(Hdr);
                false -> Hdr
            end,
            Sp = xan_t15_split_tail(al_cdr(al_cdr(al_cdr(F)))),
            Rt = case (al_pairp(al_car(Sp)) andalso al_truthy(xan_arrow_sym_p(al_car(al_car(Sp))))) of
                true -> al_car(al_cdr(al_car(Sp)));
                false -> nil
            end,
            xan_t15_collect_sigs(
                al_cdr(Forms),
                case is_atom(Nm) of
                    true -> al_put(Sigs, string:lowercase(al_str(Nm)), [xan_t15_param_tys(al_nth(2, F), nil), Rt]);
                    false -> Sigs
                end
            );
            false -> case ((is_list(F) andalso F =/= []) andalso
                al_truthy(member(al_car(F), [struct, defstruct])) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F)))) of
                true -> xan_t15_collect_sigs(al_cdr(Forms), xan_t15_struct_sigs(al_car(al_cdr(F)), al_cdr(al_cdr(F)), Sigs));
                false -> xan_t15_collect_sigs(al_cdr(Forms), Sigs)
            end
        end
    end.

%% Rewrite the defs of a member list (impl bodies, trait default methods), leaving other entries alone.
% local
xan_t15_rec_members(Ms, Rc, Sigs, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), nil]);
        false ->
            M = al_car(Ms),
            case ((is_list(M) andalso M =/= []) andalso al_truthy(xan_def_head_p(al_car(M)))) of
                true ->
                    R = xan_t15_rec_def(M, Rc, Sigs),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false -> xan_t15_rec_members(al_cdr(Ms), Rc, Sigs, al_cons(al_at(R, 1), Acc))
                    end;
                false -> xan_t15_rec_members(al_cdr(Ms), Rc, Sigs, al_cons(M, Acc))
            end
    end.

%% Rewrite every def of a program, impl members and trait default methods included.
% local
xan_t15_rec_forms(Forms, Rc, Sigs, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_vec([true, lists:reverse(Acc), nil]);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso al_truthy(xan_def_head_p(al_car(F)))) of
                true -> R = xan_t15_rec_def(F, Rc, Sigs),
                case al_null(al_at(R, 0)) of
                    true -> R;
                    false -> xan_t15_rec_forms(al_cdr(Forms), Rc, Sigs, al_cons(al_at(R, 1), Acc))
                end;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    al_truthy(member(al_car(F), [impl, trait])) andalso
                    al_pairp(al_cdr(F))) of
                    true -> Skip = case ((al_car(F) =:= impl) andalso
                        al_pairp(al_cdr(al_cdr(F))) andalso
                        al_pairp(al_nth(2, F)) andalso
                        (not al_truthy(xan_def_head_p(al_car(al_nth(2, F))))) andalso
                        (not al_truthy(xan_t15_kw_p(al_car(al_nth(2, F)))))) of
                        true -> 3;
                        false -> 2
                    end,
                    R_1 = xan_t15_rec_members(xan_t15_dropn(F, Skip), Rc, Sigs, nil),
                    case al_null(al_at(R_1, 0)) of
                        true -> R_1;
                        false ->
                            xan_t15_rec_forms(
                                al_cdr(Forms),
                                Rc,
                                Sigs,
                                al_cons(xan_append_fast(xan_t15_taken(F, Skip), al_at(R_1, 1)), Acc)
                            )
                    end;
                    false -> xan_t15_rec_forms(al_cdr(Forms), Rc, Sigs, al_cons(F, Acc))
                end
            end
    end.

%% First `n` elements of a list.
% -spec xan_t15_taken(any(), integer()) -> any().
xan_t15_taken(Xs, N) ->
    case ((N =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> nil;
        false -> al_cons(al_car(Xs), xan_t15_taken(al_cdr(Xs), al_wrap((N - 1))))
    end.

%% The list after its first `n` elements.
% -spec xan_t15_dropn(any(), integer()) -> any().
xan_t15_dropn(Xs, N) ->
    case ((N =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> Xs;
        false -> xan_t15_dropn(al_cdr(Xs), al_wrap((N - 1)))
    end.

%% A struct field whose record carries refinement predicates is beyond the direct-field boundary (design 4.7).
% local
xan_t15_struct_ref_rec(Forms, Rc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            al_truthy(member(al_car(al_car(Forms)), [struct, defstruct, data]))) of
            true -> Bad = xan_t15_ref_rec_in(al_cdr(al_cdr(al_car(Forms))), Rc),
            case (Bad =:= nil orelse Bad =:= []) of
                true -> xan_t15_struct_ref_rec(al_cdr(Forms), Rc);
                false -> Bad
            end;
            false -> xan_t15_struct_ref_rec(al_cdr(Forms), Rc)
        end
    end.

%% First record struct name with refined fields mentioned in a declaration body.
% local
xan_t15_ref_rec_in(Stk, Rc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> xan_t15_ref_rec_in([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Rc);
            false -> case (is_list(xan_t15_ty_rec(al_car(Stk), Rc)) andalso
                al_truthy(xan_t15_has_preds(al_at(maps:get(xan_t15_ty_rec(al_car(Stk), Rc), al_at(Rc, 1), nil), 2)))) of
                true -> al_str(al_car(Stk));
                false -> xan_t15_ref_rec_in(al_cdr(Stk), Rc)
            end
        end
    end.

%% True when a field list carries any refinement predicate.
% local
% -spec xan_t15_has_preds(any()) -> boolean().
xan_t15_has_preds(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (not al_null(al_at(al_car(Fs), 5))) of
            true -> true;
            false -> xan_t15_has_preds(al_cdr(Fs))
        end
    end.

%% True when a program mentions a record type at all (a record form or a record alias), so other programs take the
%% untouched fast path.
% local
% -spec xan_t15_records_present_p(any()) -> boolean().
xan_t15_records_present_p(Forms) ->
    xan_t15_find_rec_form(xan_t15_strip_quotes(Forms)).

%% A program with quoted data removed (quoted lists are values, never types).
% local
xan_t15_strip_quotes(E) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> E;
        false -> case (al_car(E) =:= quote) of
            true -> nil;
            false -> al_cons(xan_t15_strip_quotes(al_car(E)), xan_t15_strip_quotes(al_cdr(E)))
        end
    end.

%% True when the program defines a function named `record`, whose calls a type rewrite could not tell apart.
% local
% -spec xan_t15_defines_record_p(any()) -> boolean().
xan_t15_defines_record_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            al_truthy(xan_def_head_p(al_car(al_car(Forms)))) andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            al_truthy(xan_t15_is(
                case al_pairp(al_car(al_cdr(al_car(Forms)))) of
                    true -> al_car(al_car(al_cdr(al_car(Forms))));
                    false -> al_car(al_cdr(al_car(Forms)))
                end,
                "record"
            ))) of
            true -> true;
            false -> xan_t15_defines_record_p(al_cdr(Forms))
        end
    end.

%% Wave-T15 record pass: canonicalize every record type into a synthesized struct, rewrite record operations onto
%% it with the presence and refinement facts of design 4.7, and fail closed outside the modelled subset.
xan_t15_records(Forms) ->
    case (not al_truthy(xan_t15_records_present_p(Forms))) of
        true -> al_cons(true, Forms);
        false -> case (not al_null(xan_t15_find_sym([Forms], "__xan_"))) of
            true -> al_cons(nil, ("Reserved verifier name is not allowed in source: " ++ al_str(xan_t15_find_sym([Forms], "__xan_"))));
            false -> case al_truthy(xan_t15_defines_record_p(Forms)) of
                true -> al_cons(nil, "Unmodelled record operation: a function named record shadows the record type head");
                false -> case (not al_null(xan_t15_generic_rec_alias(Forms))) of
                    true -> al_cons(nil, ("Unmodelled record operation: generic record alias " ++ al_str(xan_t15_generic_rec_alias(Forms))));
                    false -> Aliases = xan_t15_collect_aliases(Forms, #{}),
                    Ra = xan_t15_reg_aliases(maps:keys(Aliases), xan_t15_rctx(#{}, #{}, #{}, #{}, Aliases, nil)),
                    case al_null(al_at(Ra, 0)) of
                        true -> al_cons(nil, al_at(Ra, 1));
                        false ->
                            Tr = xan_t15_rw_types(Forms, al_at(Ra, 2)),
                            case al_null(al_at(Tr, 0)) of
                                true -> al_cons(nil, al_at(Tr, 1));
                                false ->
                                    Rc = al_at(Tr, 2),
                                    Bad = xan_t15_struct_ref_rec(al_at(Tr, 1), Rc),
                                    case (not (Bad =:= nil orelse Bad =:= [])) of
                                        true -> al_cons(nil, ("Unmodelled record operation: refined record fields inside struct field type " ++ Bad));
                                        false ->
                                            Wr = xan_t15_rec_forms(al_at(Tr, 1), Rc, xan_t15_collect_sigs(al_at(Tr, 1), #{}), nil),
                                            case al_null(al_at(Wr, 0)) of
                                                true -> al_cons(nil, al_at(Wr, 1));
                                                false -> al_cons(true, xan_append_fast(xan_t15_struct_decls(Rc), al_at(Wr, 1)))
                                            end
                                    end
                            end
                    end
                end
            end
        end
    end.

%% First space-led symbol anywhere in a declaration header (names, type parameters, impl targets, assoc names).
% local
xan_t15_space_in(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> xan_t15_space_in([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))]);
            false -> case al_truthy(xan_t15_space_sym_p(al_car(Stk))) of
                true -> al_car(Stk);
                false -> xan_t15_space_in(al_cdr(Stk))
            end
        end
    end.

%% Declared names may never start with a space (design 4.3): scan every declaration header, trait bodies'
%% associated type names included.
% local
xan_t15_space_decls(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (not (al_pairp(al_car(Forms)) andalso al_pairp(al_cdr(al_car(Forms))))) of
            true -> xan_t15_space_decls(al_cdr(Forms));
            false -> F = al_car(Forms),
            Hit = case al_truthy(member(al_car(F), [struct, defstruct, data, type, newtype])) of
                true -> xan_t15_space_in([al_car(al_cdr(F))]);
                false -> case (al_car(F) =:= trait) of
                    true -> xan_t15_space_in([al_car(al_cdr(F)), xan_t15_assoc_names(al_cdr(al_cdr(F)))]);
                    false -> case (al_car(F) =:= impl) of
                        true -> xan_t15_space_in(
                            [
                                al_car(al_cdr(F)),
                                case al_pairp(al_cdr(al_cdr(F))) of
                                    true -> al_nth(2, F);
                                    false -> nil
                                end
                            ]
                        );
                        false -> case al_truthy(xan_def_head_p(al_car(F))) of
                            true -> case al_pairp(al_car(al_cdr(F))) of
                                true -> xan_t15_space_in([al_cdr(al_car(al_cdr(F)))]);
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xan_t15_space_decls(al_cdr(Forms));
                false -> Hit
            end
        end
    end.

%% Associated type names declared in a trait body.
% local
xan_t15_assoc_names(Ms) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Ms)) andalso
            al_truthy(xan_t15_is(al_car(al_car(Ms)), ":type")) andalso
            al_pairp(al_cdr(al_car(Ms)))) of
            true -> al_cons(al_car(al_cdr(al_car(Ms))), xan_t15_assoc_names(al_cdr(Ms)));
            false -> xan_t15_assoc_names(al_cdr(Ms))
        end
    end.

%% Wave-T15 A+B: a structural record written as an impl target position fails with the compiler's diagnostic,
%% for single-parameter (Wave-T9C) traits as well as Wave-T15 ones, before any trait pass reads the impl.
xan_t15_rec_impl_err(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            (al_car(al_car(Forms)) =:= impl) andalso
            al_pairp(al_cdr(al_car(Forms)))) of
            true -> F = al_car(Forms),
            Hdr = case al_truthy(xan_t15_pimpl_p(F)) of
                true -> al_nth(2, F);
                false -> al_car(al_cdr(F))
            end,
            case ((is_list(Hdr) andalso Hdr =/= []) andalso al_truthy(xan_t15_rec_target_p(al_cdr(Hdr)))) of
                true -> "Impl error: a structural record type cannot be an impl target; wrap it in a struct";
                false -> xan_t15_rec_impl_err(al_cdr(Forms))
            end;
            false -> xan_t15_rec_impl_err(al_cdr(Forms))
        end
    end.

%% True when some position of an impl target tuple is a `(record ...)` / `(!record ...)` form.
% local
% -spec xan_t15_rec_target_p(any()) -> boolean().
xan_t15_rec_target_p(Ts) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> nil;
        false -> case al_truthy(xan_t15_rec_form_p(al_car(Ts))) of
            true -> true;
            false -> xan_t15_rec_target_p(al_cdr(Ts))
        end
    end.

%% Wave-T15 desugar run before the Wave-T9C one: reserved-name checks, then traits (so record arguments reach plain
%% monomorphic defs), then records.
xan_t15_desugar(Forms) ->
    Sp = xan_t15_space_decls(Forms),
    Rs = xan_t15_find_sym([Forms], "__xt15_"),
    case (not (Sp =:= nil orelse Sp =:= [])) of
        true -> xan_t15_space_err(Sp);
        false -> case (not (Rs =:= nil orelse Rs =:= [])) of
            true -> al_cons(nil, ("Trait error: symbol " ++ al_str(Rs) ++ " uses the reserved __xt15_ namespace"));
            false -> case (not al_null(xan_t15_rec_impl_err(Forms))) of
                true -> al_cons(nil, xan_t15_rec_impl_err(Forms));
                false -> xan_let_ok((tf(xan_t15_traits(Forms)))(), xan_t15_records(tf))
            end
        end
    end.

%% Canonical key of a type expression (the reader already case-folds symbols).
% local
% -spec xan_t15_tkey(any()) -> string().
xan_t15_tkey(Ty) ->
    format_sexp(Ty).

%% Trait-pass context: #(traits mmap insts pimpls gens legacy assocs sigs) where `traits` maps a Wave-T15 trait to
%% `#(name tps assocs methods supers)`, `mmap` a method to its trait, `insts` a trait to its instances
%% `#(trait tuple defs bindings origin)`, `pimpls` a trait to its parameterized impls, `gens` a constrained generic
%% to `#(name vars constraints form instances)`, `legacy` a single-parameter trait to its concrete impl type keys,
%% `assocs` an associated type to `(trait . index)` and `sigs` a plain def to `(tvars params ret)`.
% local
xan_t15_gt(Traits, Mmap, Insts, Pimpls, Gens, Legacy, Assocs, Sigs) ->
    al_vec([Traits, Mmap, Insts, Pimpls, Gens, Legacy, Assocs, Sigs]).

%% Header type parameters of a trait form, or nil.
% local
xan_t15_trait_tps(F) ->
    case (al_pairp(al_cdr(F)) andalso
        al_pairp(al_car(al_cdr(F))) andalso
        al_truthy(xan_proper_list_p(al_car(al_cdr(F))))) of
        true -> al_cdr(al_car(al_cdr(F)));
        false -> nil
    end.

%% True when a trait body declares an associated type.
% local
% -spec xan_t15_has_assoc_p(any()) -> boolean().
xan_t15_has_assoc_p(Ms) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Ms)) andalso al_truthy(xan_t15_is(al_car(al_car(Ms)), ":type"))) of
            true -> true;
            false -> xan_t15_has_assoc_p(al_cdr(Ms))
        end
    end.

%% A Wave-T15 trait: two or more parameters, or associated types.
% -spec xan_t15_trait_p(any()) -> boolean().
xan_t15_trait_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case (al_car(F) =:= trait) of
                true ->
                    case al_truthy(xan_proper_list_p(F)) of
                        true ->
                            case (xan_proper_list_len(xan_t15_trait_tps(F)) >= 2) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xan_t15_has_assoc_p(al_cdr(al_cdr(F)))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% A generic header with a `:where` tail.
% local
% -spec xan_t15_where_hdr_p(any()) -> boolean().
xan_t15_where_hdr_p(Hdr) ->
    case (is_list(Hdr) andalso Hdr =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(Hdr)) of
                true ->
                    (not al_null(member(':where', al_cdr(Hdr))));
                false -> nil
            end;
        false -> nil
    end.

%% Program-level presence test for the trait pass.
% local
% -spec xan_t15_traits_present_p(any()) -> boolean().
xan_t15_traits_present_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case al_truthy(xan_t15_trait_p(al_car(Forms))) of
            true -> true;
            false -> case (al_pairp(al_car(Forms)) andalso
                al_truthy(xan_def_head_p(al_car(al_car(Forms)))) andalso
                al_pairp(al_cdr(al_car(Forms))) andalso
                al_truthy(xan_t15_where_hdr_p(al_car(al_cdr(al_car(Forms)))))) of
                true -> true;
                false -> xan_t15_traits_present_p(al_cdr(Forms))
            end
        end
    end.

%% Shared parameterized-impl rule (design 2.2).
% -spec xan_t15_pimpl_p(any()) -> boolean().
xan_t15_pimpl_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case (al_car(F) =:= impl) of
                true ->
                    case al_truthy(xan_proper_list_p(F)) of
                        true ->
                            case (xan_proper_list_len(F) >= 3) of
                                true ->
                                    begin
                                        Y = al_nth(2, F),
                                        case (is_list(Y) andalso Y =/= []) of
                                            true ->
                                                case al_truthy(xan_proper_list_p(Y)) of
                                                    true ->
                                                        (is_atom(al_car(Y)) andalso
                                                            (not al_null(al_car(Y))) andalso
                                                            (not al_truthy(xan_def_head_p(al_car(Y)))) andalso
                                                            (not al_truthy(xan_t15_kw_p(al_car(Y)))));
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
    end.

%% Validate a distinct, non-keyword, non-space type-variable list.
% local
% -spec xan_t15_chk_tvars(any(), #{string() => boolean()}, string()) -> any().
xan_t15_chk_tvars(Xs, Seen, What) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true];
        false -> case (not (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs))))) of
            true -> al_cons(nil, ("Type error: malformed type parameter in " ++ What));
            false -> case al_truthy(xan_t15_space_sym_p(al_car(Xs))) of
                true -> xan_t15_space_err(al_car(Xs));
                false -> case al_truthy(xan_t15_kw_p(al_car(Xs))) of
                    true -> al_cons(nil, ("Type error: keyword " ++ al_str(al_car(Xs)) ++ " is not a type parameter"));
                    false -> case maps:is_key(al_str(al_car(Xs)), Seen) of
                        true -> al_cons(nil, ("Trait error: " ++ What ++ " declares type parameter " ++ al_str(al_car(Xs)) ++ " twice"));
                        false -> xan_t15_chk_tvars(al_cdr(Xs), al_put(Seen, al_str(al_car(Xs)), true), What)
                    end
                end
            end
        end
    end.

%% True when a symbol occurs in a type outside every projection argument.
% local
% -spec xan_t15_mentions_p(any(), string(), any()) -> boolean().
xan_t15_mentions_p(Ty, V, Assocs) ->
    case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> (al_str(Ty) =:= V);
        false -> case (not (is_list(Ty) andalso Ty =/= [])) of
            true -> nil;
            false -> case (is_atom(al_car(Ty)) andalso maps:is_key(al_str(al_car(Ty)), Assocs)) of
                true -> nil;
                false -> xan_t15_mentions_list_p(al_cdr(Ty), V, Assocs)
            end
        end
    end.

%% xan-t15-mentions-p over a list of types.
% local
% -spec xan_t15_mentions_list_p(any(), string(), any()) -> boolean().
xan_t15_mentions_list_p(Xs, V, Assocs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xan_t15_mentions_p(al_car(Xs), V, Assocs)) of
            true -> true;
            false -> xan_t15_mentions_list_p(al_cdr(Xs), V, Assocs)
        end
    end.

%% Parse a method spec `(m ((x T) ...) -> R ...)` or default `(def m ((x T) ...) -> R body...)` into
%% `#(name params ret tail default)`.
% local
xan_t15_parse_method(M) ->
    IsDef = xan_def_head_p(al_car(M)),
    Nm = case al_truthy(IsDef) of
        true -> al_car(al_cdr(M));
        false -> al_car(M)
    end,
    Ps = case al_truthy(IsDef) of
        true -> al_nth(2, M);
        false -> al_car(al_cdr(M))
    end,
    Rest = case al_truthy(IsDef) of
        true -> al_cdr(al_cdr(al_cdr(M)));
        false -> al_cdr(al_cdr(M))
    end,
    Rt = case ((is_list(Rest) andalso Rest =/= []) andalso
        al_truthy(xan_arrow_sym_p(al_car(Rest))) andalso
        al_pairp(al_cdr(Rest))) of
        true -> al_car(al_cdr(Rest));
        false -> nil
    end,
    al_vec([
        string:lowercase(al_str(Nm)),
        Ps,
        Rt,
        Rest,
        case al_truthy(IsDef) of
            true -> M;
            false -> nil
        end
    ]).

%% Collect one Wave-T15 trait: parameters, associated types, methods (each mentioning every parameter) and
%% supertrait index maps.
% local
xan_t15_add_trait(F, Gt) ->
    Nm = string:lowercase(al_str(al_car(al_car(al_cdr(F))))),
    Tps = xan_t15_trait_tps(F),
    xan_let_ok(
        (a__n(
            case al_truthy(xan_t15_space_sym_p(al_car(al_car(al_cdr(F))))) of
                true -> xan_t15_space_err(al_car(al_car(al_cdr(F))));
                false -> [true]
            end
        ))(a__p_2(xan_t15_chk_tvars(Tps, #{}, ("trait " ++ Nm))), body(xan_t15_trait_body(al_cdr(al_cdr(F)), #{}, nil, nil, nil))),
        begin
            Assocs = al_at(body, 0),
            Methods = al_at(body, 1),
            Supers = al_at(body, 2),
            xan_let_ok(
                (a__m(xan_t15_chk_methods(Methods, Tps, Assocs, Nm)))(a__s(xan_t15_chk_supers(Supers, Tps, Nm)), a__c(
                    begin
                        Mc = xan_t15_name_clash(xan_t15_mnames(Methods, nil), al_at(Gt, 1)),
                        Ac = xan_t15_name_clash(maps:keys(Assocs), al_at(Gt, 6)),
                        case (not (Mc =:= nil orelse Mc =:= [])) of
                            true -> al_cons(nil, ("Trait error: method " ++ Mc ++ " is declared by traits " ++ maps:get(Mc, al_at(Gt, 1), nil) ++ " and " ++ Nm));
                            false -> case (not (Ac =:= nil orelse Ac =:= [])) of
                                true -> al_cons(nil, ("Trait error: associated type " ++ Ac ++ " is declared by traits " ++ maps:get(Ac, al_at(Gt, 6), nil) ++ " and " ++ Nm));
                                false -> case maps:is_key(Nm, al_at(Gt, 0)) of
                                    true -> al_cons(nil, ("Trait error: duplicate trait " ++ Nm));
                                    false -> [true]
                                end
                            end
                        end
                    end
                )),
                al_cons(true, xan_t15_gt(
                    al_put(al_at(Gt, 0), Nm, al_vec([Nm, xan_t15_strs(Tps), Assocs, Methods, Supers])),
                    xan_t15_reg_methods(Methods, Nm, al_at(Gt, 1)),
                    al_at(Gt, 2),
                    al_at(Gt, 3),
                    al_at(Gt, 4),
                    al_at(Gt, 5),
                    xan_t15_reg_assocs(maps:keys(Assocs), Nm, al_at(Gt, 6)),
                    al_at(Gt, 7)
                ))
            )
        end
    ).

%% Names of a symbol list as strings.
% local
xan_t15_strs(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> al_cons(al_str(al_car(Xs)), xan_t15_strs(al_cdr(Xs)))
    end.

%% Parse a trait body into `(vec assocs methods supers)` (assocs: name -> bounds).
% local
xan_t15_trait_body(Ms, Assocs, Methods, Supers, Err) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> al_cons(true, al_vec([Assocs, lists:reverse(Methods), Supers]));
        false -> case al_truthy(xan_t15_is(al_car(Ms), ":super")) of
            true -> case (not al_pairp(al_cdr(Ms))) of
                true -> al_cons(nil, "Trait error: :super needs a supertrait");
                false -> xan_t15_trait_body(al_cdr(al_cdr(Ms)), Assocs, Methods, xan_t15_super_list(al_car(al_cdr(Ms))), Err)
            end;
            false -> case (al_pairp(al_car(Ms)) andalso al_truthy(xan_t15_is(al_car(al_car(Ms)), ":type"))) of
                true -> D = al_car(Ms),
                case (not (al_pairp(al_cdr(D)) andalso
                    is_atom(al_car(al_cdr(D))) andalso
                    (not al_null(al_car(al_cdr(D)))))) of
                    true -> al_cons(nil, "Trait error: malformed associated type");
                    false -> case al_truthy(xan_t15_space_sym_p(al_car(al_cdr(D)))) of
                        true -> xan_t15_space_err(al_car(al_cdr(D)));
                        false -> case maps:is_key(al_str(al_car(al_cdr(D))), Assocs) of
                            true -> al_cons(nil, ("Trait error: associated type " ++ al_str(al_car(al_cdr(D))) ++ " declared twice"));
                            false -> xan_t15_trait_body(
                                al_cdr(Ms),
                                al_put(Assocs, al_str(al_car(al_cdr(D))), xan_t15_strs(al_cdr(al_cdr(D)))),
                                Methods,
                                Supers,
                                Err
                            )
                        end
                    end
                end;
                false -> case (al_pairp(al_car(Ms)) andalso
                    is_atom(al_car(al_car(Ms))) andalso
                    al_truthy(xan_proper_list_p(al_car(Ms)))) of
                    true -> xan_t15_trait_body(
                        al_cdr(Ms),
                        Assocs,
                        al_cons(xan_t15_parse_method(al_car(Ms)), Methods),
                        Supers,
                        Err
                    );
                    false -> al_cons(nil, "Trait error: malformed trait entry")
                end
            end
        end
    end.

%% Normalize a `:super` spec to a list of `(Super tp ...)` forms.
% local
xan_t15_super_list(Sv) ->
    case ((is_list(Sv) andalso Sv =/= []) andalso al_pairp(al_car(Sv))) of
        true -> Sv;
        false -> case (is_list(Sv) andalso Sv =/= []) of
            true -> [Sv];
            false -> [[Sv]]
        end
    end.

%% Every method mentions every trait parameter outside projections and carries a non-reserved name.
% local
% -spec xan_t15_chk_methods(any(), any(), any(), string()) -> any().
xan_t15_chk_methods(Ms, Tps, Assocs, Tn) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> [true];
        false -> case al_truthy(xan_t9c_reserved_name_p(al_sym(al_at(al_car(Ms), 0)))) of
            true -> al_cons(nil, ("Trait error: method name " ++ al_at(al_car(Ms), 0) ++ " is reserved"));
            false -> Miss = xan_t15_first_unmentioned(Tps, al_car(Ms), Assocs),
            case (Miss =:= nil orelse Miss =:= []) of
                true -> xan_t15_chk_methods(al_cdr(Ms), Tps, Assocs, Tn);
                false -> al_cons(nil, ("Trait error: method " ++ al_at(al_car(Ms), 0) ++ " of trait " ++ Tn ++ " does not mention type parameter " ++ Miss))
            end
        end
    end.

%% First trait parameter a method's signature never mentions.
% local
xan_t15_first_unmentioned(Tps, M, Assocs) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> nil;
        false -> case (al_truthy(xan_t15_mentions_list_p(xan_t15_param_tys(al_at(M, 1), nil), al_str(al_car(Tps)), Assocs)) orelse
            al_truthy(xan_t15_mentions_p(al_at(M, 2), al_str(al_car(Tps)), Assocs))) of
            true -> xan_t15_first_unmentioned(al_cdr(Tps), M, Assocs);
            false -> al_str(al_car(Tps))
        end
    end.

%% Every supertrait argument is one of the declaring trait's parameters.
% local
% -spec xan_t15_chk_supers(any(), any(), string()) -> any().
xan_t15_chk_supers(Ss, Tps, Tn) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> [true];
        false -> case (not (al_pairp(al_car(Ss)) andalso
            is_atom(al_car(al_car(Ss))) andalso
            al_truthy(xan_t15_all_in(al_cdr(al_car(Ss)), Tps)))) of
            true -> al_cons(nil, ("Trait error: malformed supertrait of " ++ Tn));
            false -> xan_t15_chk_supers(al_cdr(Ss), Tps, Tn)
        end
    end.

%% True when every element of `xs` is a member of `ys`.
% local
% -spec xan_t15_all_in(any(), any()) -> boolean().
xan_t15_all_in(Xs, Ys) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(member(al_car(Xs), Ys)) of
            true -> xan_t15_all_in(al_cdr(Xs), Ys);
            false -> nil
        end
    end.

%% Register a trait's method names.
% local
% -spec xan_t15_reg_methods(any(), string(), any()) -> any().
xan_t15_reg_methods(Ms, Tn, Mmap) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Mmap;
        false -> xan_t15_reg_methods(al_cdr(Ms), Tn, al_put(Mmap, al_at(al_car(Ms), 0), Tn))
    end.

%% First name already registered by another trait (methods and associated types share one namespace per kind).
% local
% -spec xan_t15_name_clash(any(), #{string() => string()}) -> any().
xan_t15_name_clash(Names, M) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Names), M) of
            true -> al_car(Names);
            false -> xan_t15_name_clash(al_cdr(Names), M)
        end
    end.

%% Method names of a method record list.
% local
xan_t15_mnames(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_t15_mnames(al_cdr(Ms), al_cons(al_at(al_car(Ms), 0), Acc))
    end.

%% Register a trait's associated type names.
% local
% -spec xan_t15_reg_assocs(any(), string(), any()) -> any().
xan_t15_reg_assocs(Ks, Tn, Amap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Amap;
        false -> xan_t15_reg_assocs(al_cdr(Ks), Tn, al_put(Amap, al_car(Ks), Tn))
    end.

%% Substitute type variables (a string-keyed map to types) in a type.
xan_t15_tsubst(Ty, Bm) ->
    case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= [])) andalso maps:is_key(al_str(Ty), Bm)) of
        true -> maps:get(al_str(Ty), Bm, nil);
        false -> case (not (is_list(Ty) andalso Ty =/= [])) of
            true -> Ty;
            false -> case (al_car(Ty) =:= quote) of
                true -> Ty;
                false -> al_cons(xan_t15_tsubst(al_car(Ty), Bm), xan_t15_tsubst_list(al_cdr(Ty), Bm))
            end
        end
    end.

%% xan-t15-tsubst over a list.
% local
xan_t15_tsubst_list(Xs, Bm) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Xs;
        false -> al_cons(xan_t15_tsubst(al_car(Xs), Bm), xan_t15_tsubst_list(al_cdr(Xs), Bm))
    end.

%% An imprecise inferred type that binds nothing and contradicts nothing (design 2.6.1).
% local
% -spec xan_t15_wild_p(any()) -> boolean().
xan_t15_wild_p(Aty) ->
    case (Aty =:= nil orelse Aty =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xan_t15_is(Aty, "any") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (Aty =:= 0)
            end
    end.

%% Checked matcher: match a declared type over `vars` against an inferred type, extending `bm`. Fails on a
%% constructor or arity mismatch or a conflicting binding; projections are skipped (matched after the rest).
xan_t15_match(Pty, Aty, Vars, Bm, Assocs) ->
    case al_truthy(xan_t15_wild_p(Aty)) of
        true -> al_cons(true, Bm);
        false -> case (is_atom(Pty) andalso
            (not (Pty =:= nil orelse Pty =:= [])) andalso
            al_truthy(member(al_str(Pty), Vars))) of
            true -> case (not maps:is_key(al_str(Pty), Bm)) of
                true -> al_cons(true, al_put(Bm, al_str(Pty), Aty));
                false -> case (xan_t15_tkey(maps:get(al_str(Pty), Bm, nil)) =:= xan_t15_tkey(Aty)) of
                    true -> al_cons(true, Bm);
                    false -> al_cons(nil, Bm)
                end
            end;
            false -> case ((is_list(Pty) andalso Pty =/= []) andalso
                is_atom(al_car(Pty)) andalso
                maps:is_key(al_str(al_car(Pty)), Assocs)) of
                true -> al_cons(true, Bm);
                false -> case (is_atom(Pty) andalso
                    (not (Pty =:= nil orelse Pty =:= [])) andalso
                    maps:is_key(al_str(Pty), Assocs)) of
                    true -> al_cons(true, Bm);
                    false -> case (not (is_list(Pty) andalso Pty =/= [])) of
                        true -> al_cons((xan_t15_tkey(Pty) =:= xan_t15_tkey(Aty)), Bm);
                        false -> case (is_atom(Aty) andalso al_truthy(xan_t15_is(Aty, string:lowercase(al_str(al_car(Pty)))))) of
                            true -> al_cons(true, Bm);
                            false -> case (not ((is_list(Aty) andalso Aty =/= []) andalso
                                al_truthy(xan_proper_list_p(Aty)) andalso
                                (al_car(Aty) =:= al_car(Pty)) andalso
                                (xan_proper_list_len(Aty) =:= xan_proper_list_len(Pty)))) of
                                true -> al_cons(nil, Bm);
                                false -> xan_t15_match_list(al_cdr(Pty), al_cdr(Aty), Vars, Bm, Assocs)
                            end
                        end
                    end
                end
            end
        end
    end.

%% xan-t15-match over two equal-length lists.
% local
xan_t15_match_list(Ps, As, Vars, Bm, Assocs) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_cons(true, Bm);
        false ->
            R = xan_t15_match(al_car(Ps), al_car(As), Vars, Bm, Assocs),
            case al_null(al_car(R)) of
                true -> R;
                false -> xan_t15_match_list(al_cdr(Ps), al_cdr(As), Vars, al_cdr(R), Assocs)
            end
    end.

%% Most normalization steps one top-level form may spend (design 2.6 step 7).
% local
xan_t15_budget() ->
    4096.

%% Normalize every projection in a concrete type through the instance table; returns `(cons ok ty-or-err)`.
%% Unresolvable projections fail closed; the step budget bounds cyclic bindings.
% -spec xan_t15_norm(any(), any(), integer()) -> any().
xan_t15_norm(Ty, Gt, Fuel) ->
    case (Fuel =< 0) of
        true -> al_cons(nil, "Type error: trait resolution exceeded its work budget");
        false -> case (not (is_list(Ty) andalso Ty =/= [])) of
            true -> al_cons(true, Ty);
            false -> case (al_car(Ty) =:= quote) of
                true -> al_cons(true, Ty);
                false -> Args = xan_t15_norm_list(al_cdr(Ty), Gt, al_wrap((Fuel - 1)), nil),
                case al_null(al_car(Args)) of
                    true -> Args;
                    false -> case (is_atom(al_car(Ty)) andalso maps:is_key(al_str(al_car(Ty)), al_at(Gt, 6))) of
                        true -> B = xan_t15_proj_binding(al_str(al_car(Ty)), al_cdr(Args), Gt),
                        case al_null(al_car(B)) of
                            true -> B;
                            false -> xan_t15_norm(al_cdr(B), Gt, al_wrap((Fuel - 8)))
                        end;
                        false -> [true | al_cons(al_car(Ty), al_cdr(Args))]
                    end
                end
            end
        end
    end.

%% xan-t15-norm over a list of types.
% local
% -spec xan_t15_norm_list(any(), any(), integer(), any()) -> any().
xan_t15_norm_list(Xs, Gt, Fuel, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            R = xan_t15_norm(al_car(Xs), Gt, Fuel),
            case al_null(al_car(R)) of
                true -> R;
                false -> xan_t15_norm_list(al_cdr(Xs), Gt, Fuel, al_cons(al_cdr(R), Acc))
            end
    end.

%% The binding of associated type `a` at a concrete tuple, through the instance table.
% local
% -spec xan_t15_proj_binding(string(), any(), any()) -> any().
xan_t15_proj_binding(A, Tuple, Gt) ->
    Tn = maps:get(A, al_at(Gt, 6), nil),
    Inst = xan_t15_find_inst(Tn, Tuple, Gt),
    case (Inst =:= nil orelse Inst =:= []) of
        true -> al_cons(nil, ("Type error: projection (" ++ A ++ " " ++ xan_t15_tuple_text(Tuple) ++ ") has no impl"));
        false -> al_cons(true, al_map_get_or(al_at(Inst, 3), A, nil))
    end.

%% Space-separated type keys of a tuple.
% local
% -spec xan_t15_tuple_text(any()) -> string().
xan_t15_tuple_text(Tuple) ->
    case (Tuple =:= nil orelse Tuple =:= []) of
        true -> "";
        false -> case al_null(al_cdr(Tuple)) of
            true -> xan_t15_tkey(al_car(Tuple));
            false -> (xan_t15_tkey(al_car(Tuple)) ++ " " ++ xan_t15_tuple_text(al_cdr(Tuple)))
        end
    end.

%% Instance of trait `tn` at an exact tuple, or nil.
% -spec xan_t15_find_inst(string(), any(), any()) -> any().
xan_t15_find_inst(Tn, Tuple, Gt) ->
    xan_t15_find_inst_loop(al_map_get_or(al_at(Gt, 2), Tn, nil), xan_t15_tkey(Tuple)).

%% Loop of xan-t15-find-inst.
% local
% -spec xan_t15_find_inst_loop(any(), string()) -> any().
xan_t15_find_inst_loop(Is, K) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case (xan_t15_tkey(al_at(al_car(Is), 1)) =:= K) of
            true -> al_car(Is);
            false -> xan_t15_find_inst_loop(al_cdr(Is), K)
        end
    end.

%% Split impl members into `(vec defs bindings)` (method name -> def form, associated type -> bound type).
% local
% -spec xan_t15_impl_members(any(), any(), any(), string()) -> any().
xan_t15_impl_members(Ms, Defs, Binds, Tn) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> al_cons(true, al_vec([Defs, Binds]));
        false -> case (al_pairp(al_car(Ms)) andalso
            al_truthy(xan_def_head_p(al_car(al_car(Ms)))) andalso
            al_pairp(al_cdr(al_car(Ms))) andalso
            is_atom(al_car(al_cdr(al_car(Ms))))) of
            true -> Mn = string:lowercase(al_str(al_car(al_cdr(al_car(Ms))))),
            case maps:is_key(Mn, Defs) of
                true -> al_cons(nil, ("Impl error: method " ++ Mn ++ " defined twice in an impl of " ++ Tn));
                false -> xan_t15_impl_members(al_cdr(Ms), al_put(Defs, Mn, al_car(Ms)), Binds, Tn)
            end;
            false -> case (al_pairp(al_car(Ms)) andalso
                al_truthy(xan_t15_is(al_car(al_car(Ms)), ":type")) andalso
                (xan_proper_list_len(al_car(Ms)) =:= 3) andalso
                is_atom(al_car(al_cdr(al_car(Ms))))) of
                true -> An = al_str(al_car(al_cdr(al_car(Ms)))),
                case maps:is_key(An, Binds) of
                    true -> al_cons(nil, ("Impl error: associated type " ++ An ++ " bound twice in an impl of " ++ Tn));
                    false -> xan_t15_impl_members(al_cdr(Ms), Defs, al_put(Binds, An, al_nth(2, al_car(Ms))), Tn)
                end;
                false -> al_cons(nil, ("Impl error: malformed impl member in an impl of " ++ Tn))
            end
        end
    end.

%% Every method is defined or defaulted, every defined name is a method, and every associated type is bound once.
% local
% -spec xan_t15_chk_impl(any(), any(), any(), string()) -> any().
xan_t15_chk_impl(Tr, Defs, Binds, What) ->
    Missing = xan_t15_missing_method(al_at(Tr, 3), Defs),
    Unknown = xan_t15_unknown_key(maps:keys(Defs), xan_t15_method_names(al_at(Tr, 3), #{})),
    Unbound = xan_t15_unknown_key(maps:keys(al_at(Tr, 2)), Binds),
    Stray = xan_t15_unknown_key(maps:keys(Binds), al_at(Tr, 2)),
    case (not (Missing =:= nil orelse Missing =:= [])) of
        true -> al_cons(nil, ("Impl error: impl of trait " ++ al_at(Tr, 0) ++ " for " ++ What ++ " does not define method " ++ Missing));
        false -> case (not (Unknown =:= nil orelse Unknown =:= [])) of
            true -> al_cons(nil, ("Impl error: " ++ Unknown ++ " is not a method of trait " ++ al_at(Tr, 0)));
            false -> case (not (Unbound =:= nil orelse Unbound =:= [])) of
                true -> al_cons(nil, ("Impl error: impl of trait " ++ al_at(Tr, 0) ++ " for " ++ What ++ " does not bind associated type " ++ Unbound));
                false -> case (not (Stray =:= nil orelse Stray =:= [])) of
                    true -> al_cons(nil, ("Impl error: " ++ Stray ++ " is not an associated type of trait " ++ al_at(Tr, 0)));
                    false -> [true]
                end
            end
        end
    end.

%% First method with neither an impl definition nor a default.
% local
xan_t15_missing_method(Ms, Defs) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case (maps:is_key(al_at(al_car(Ms), 0), Defs) orelse (not al_null(al_at(al_car(Ms), 4)))) of
            true -> xan_t15_missing_method(al_cdr(Ms), Defs);
            false -> al_at(al_car(Ms), 0)
        end
    end.

%% Method names as a set.
% local
xan_t15_method_names(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false -> xan_t15_method_names(al_cdr(Ms), al_put(Acc, al_at(al_car(Ms), 0), true))
    end.

%% First key absent from a map.
% local
xan_t15_unknown_key(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Ks), M) of
            true -> xan_t15_unknown_key(al_cdr(Ks), M);
            false -> al_car(Ks)
        end
    end.

%% An impl target: a non-space type name or a symbol-headed type, never a structural record.
% local
xan_t15_target_bad(Ts) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> nil;
        false -> case al_truthy(xan_t15_space_sym_p(al_car(Ts))) of
            true -> ("Type error: type name |" ++ al_str(al_car(Ts)) ++ "| is reserved: names may not start with a space");
            false -> case al_truthy(xan_t15_rec_form_p(al_car(Ts))) of
                true -> "Impl error: a structural record type cannot be an impl target; wrap it in a struct";
                false -> case (not ((is_atom(al_car(Ts)) andalso
                        (not al_null(al_car(Ts))) andalso
                        (not al_truthy(xan_t15_kw_p(al_car(Ts))))) orelse
                    (al_pairp(al_car(Ts)) andalso
                        al_truthy(xan_proper_list_p(al_car(Ts))) andalso
                        is_atom(al_car(al_car(Ts)))))) of
                    true -> "Impl error: malformed impl target";
                    false -> xan_t15_target_bad(al_cdr(Ts))
                end
            end
        end
    end.

%% Collect one concrete impl of a Wave-T15 trait as an instance.
% local
xan_t15_add_cimpl(F, Gt) ->
    Tn = string:lowercase(al_str(al_car(al_car(al_cdr(F))))),
    Tr = maps:get(Tn, al_at(Gt, 0), nil),
    Tuple = al_cdr(al_car(al_cdr(F))),
    case (not (xan_proper_list_len(Tuple) =:= xan_proper_list_len(al_at(Tr, 1)))) of
        true -> al_cons(nil, ("Type error: trait " ++ Tn ++ " expects " ++ al_str(xan_proper_list_len(al_at(Tr, 1))) ++ " type arguments, got " ++ al_str(xan_proper_list_len(Tuple))));
        false -> case (not al_null(xan_t15_target_bad(Tuple))) of
            true -> al_cons(nil, xan_t15_target_bad(Tuple));
            false -> xan_let_ok(
                (mb(xan_t15_impl_members(al_cdr(al_cdr(F)), #{}, #{}, Tn)))(a__c(xan_t15_chk_impl(Tr, al_at(mb, 0), al_at(mb, 1), xan_t15_tuple_text(Tuple)))),
                al_cons(true, xan_t15_gt(
                    al_at(Gt, 0),
                    al_at(Gt, 1),
                    al_put(al_at(Gt, 2), Tn, xan_append_fast(
                        al_map_get_or(al_at(Gt, 2), Tn, nil),
                        [al_vec([Tn, Tuple, al_at(mb, 0), al_at(mb, 1), concrete])]
                    )),
                    al_at(Gt, 3),
                    al_at(Gt, 4),
                    al_at(Gt, 5),
                    al_at(Gt, 6),
                    al_at(Gt, 7)
                ))
            )
        end
    end.

%% Variables of a parameterized impl's declarations, with their single-parameter bounds: `((var bound ...) ...)`.
% local
xan_t15_pdecls(Ds, Acc) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_pairp(al_car(Ds)) of
            true -> xan_t15_pdecls(al_cdr(Ds), al_cons(xan_t15_strs(al_car(Ds)), Acc));
            false -> xan_t15_pdecls(al_cdr(Ds), al_cons([al_str(al_car(Ds))], Acc))
        end
    end.

%% Every impl variable occurring in a pattern list, in order (so repeats are visible).
% local
xan_t15_pat_vars(Ps, Vars, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Ps)) andalso
            (not al_null(al_car(Ps))) andalso
            al_truthy(member(al_str(al_car(Ps)), Vars))) of
            true -> xan_t15_pat_vars(al_cdr(Ps), Vars, al_cons(al_str(al_car(Ps)), Acc));
            false -> case al_pairp(al_car(Ps)) of
                true -> xan_t15_pat_vars(al_cdr(Ps), Vars, xan_t15_pat_vars(al_cdr(al_car(Ps)), Vars, Acc));
                false -> xan_t15_pat_vars(al_cdr(Ps), Vars, Acc)
            end
        end
    end.

%% First repeated element of a list.
% local
% -spec xan_t15_first_dup(any(), #{string() => boolean()}) -> any().
xan_t15_first_dup(Xs, Seen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Xs), Seen) of
            true -> al_car(Xs);
            false -> xan_t15_first_dup(al_cdr(Xs), al_put(Seen, al_car(Xs), true))
        end
    end.

%% True when some pattern position is not a bare impl variable.
% local
% -spec xan_t15_anchored_p(any(), any()) -> boolean().
xan_t15_anchored_p(Ps, Vars) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Ps)) andalso al_truthy(member(al_str(al_car(Ps)), Vars))) of
            true -> xan_t15_anchored_p(al_cdr(Ps), Vars);
            false -> true
        end
    end.

%% Collect one parameterized impl of a Wave-T15 trait: linear anchored patterns over its declared variables.
% local
xan_t15_add_pimpl(F, Gt) ->
    Head = al_nth(2, F),
    Tn = string:lowercase(al_str(al_car(Head))),
    Tr = maps:get(Tn, al_at(Gt, 0), nil),
    Decls = xan_t15_pdecls(al_car(al_cdr(F)), nil),
    Vars = xan_t15_map_car(Decls),
    Pats = al_cdr(Head),
    xan_let_ok(
        (a__v(xan_t15_chk_tvars(xan_t15_syms(Vars), #{}, ("an impl of " ++ Tn))))(mb(xan_t15_impl_members(xan_t15_dropn(F, 3), #{}, #{}, Tn))),
        case (not (xan_proper_list_len(Pats) =:= xan_proper_list_len(al_at(Tr, 1)))) of
            true -> al_cons(nil, ("Type error: trait " ++ Tn ++ " expects " ++ al_str(xan_proper_list_len(al_at(Tr, 1))) ++ " type arguments, got " ++ al_str(xan_proper_list_len(Pats))));
            false -> case (not al_null(xan_t15_target_bad(Pats))) of
                true -> al_cons(nil, xan_t15_target_bad(Pats));
                false -> case (not al_null(xan_t15_first_dup(xan_t15_pat_vars(Pats, Vars, nil), #{}))) of
                    true -> al_cons(nil, ("Impl error: impl variable " ++ xan_t15_first_dup(xan_t15_pat_vars(Pats, Vars, nil), #{}) ++ " occurs twice in the target of trait " ++ Tn));
                    false -> case (not al_truthy(xan_t15_anchored_p(Pats, Vars))) of
                        true -> al_cons(nil, ("Impl error: impl of " ++ Tn ++ " must anchor at least one position"));
                        false -> xan_let_ok(
                            (a__c(xan_t15_chk_impl(Tr, al_at(mb, 0), al_at(mb, 1), xan_t15_tuple_text(Pats))))(),
                            al_cons(true, xan_t15_gt(
                                al_at(Gt, 0),
                                al_at(Gt, 1),
                                al_at(Gt, 2),
                                al_put(al_at(Gt, 3), Tn, al_cons(al_vec([Tn, Decls, Pats, al_at(mb, 0), al_at(mb, 1)]), al_map_get_or(al_at(Gt, 3), Tn, nil))),
                                al_at(Gt, 4),
                                al_at(Gt, 5),
                                al_at(Gt, 6),
                                al_at(Gt, 7)
                            ))
                        )
                    end
                end
            end
        end
    ).

%% First elements of a list of lists.
% local
xan_t15_map_car(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> al_cons(al_car(al_car(Xs)), xan_t15_map_car(al_cdr(Xs)))
    end.

%% Strings as symbols.
% local
xan_t15_syms(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> al_cons(al_sym(al_car(Xs)), xan_t15_syms(al_cdr(Xs)))
    end.

%% Instantiate a parameterized impl at a concrete tuple when its patterns match and its variable bounds hold.
% local
xan_t15_pimpl_try(Pi, Tuple, Gt) ->
    Vars = xan_t15_map_car(al_at(Pi, 1)),
    M = xan_t15_match_list(al_at(Pi, 2), Tuple, Vars, #{}, #{}),
    case (al_null(al_car(M)) orelse
        (not al_truthy(xan_t15_all_bound(Vars, al_cdr(M)))) orelse
        (not al_truthy(xan_t15_bounds_ok(al_at(Pi, 1), al_cdr(M), Gt)))) of
        true -> nil;
        false ->
            al_vec([
                al_at(Pi, 0),
                Tuple,
                xan_t15_subst_defs(maps:keys(al_at(Pi, 3)), al_at(Pi, 3), al_cdr(M), #{}),
                xan_t15_subst_binds(maps:keys(al_at(Pi, 4)), al_at(Pi, 4), al_cdr(M), #{}),
                param
            ])
    end.

%% True when every variable is bound.
% local
% -spec xan_t15_all_bound(any(), any()) -> boolean().
xan_t15_all_bound(Vars, Bm) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Vars), Bm) of
            true -> xan_t15_all_bound(al_cdr(Vars), Bm);
            false -> nil
        end
    end.

%% Single-parameter bounds of impl variables, checked against legacy impls and Wave-T15 instances.
% local
% -spec xan_t15_bounds_ok(any(), any(), any()) -> boolean().
xan_t15_bounds_ok(Decls, Bm, Gt) ->
    case (Decls =:= nil orelse Decls =:= []) of
        true -> true;
        false -> case al_truthy(xan_t15_has_all(al_cdr(al_car(Decls)), maps:get(al_car(al_car(Decls)), Bm, nil), Gt)) of
            true -> xan_t15_bounds_ok(al_cdr(Decls), Bm, Gt);
            false -> nil
        end
    end.

%% True when a type implements every listed single-parameter trait.
% local
% -spec xan_t15_has_all(any(), any(), any()) -> boolean().
xan_t15_has_all(Trs, Ty, Gt) ->
    case (Trs =:= nil orelse Trs =:= []) of
        true -> true;
        false -> case al_truthy(xan_t15_has_impl1(al_car(Trs), Ty, Gt)) of
            true -> xan_t15_has_all(al_cdr(Trs), Ty, Gt);
            false -> nil
        end
    end.

%% True when a type implements a single-parameter trait: a legacy concrete impl or a Wave-T15 instance. A legacy
%% parameterized impl never counts here (its element bounds are not re-checked), so such a bound fails closed.
% -spec xan_t15_has_impl1(string(), any(), any()) -> boolean().
xan_t15_has_impl1(Tn, Ty, Gt) ->
    ((not al_null(member(xan_t15_tkey(Ty), al_map_get_or(al_at(Gt, 5), Tn, nil)))) orelse
        (not al_null(xan_t15_find_inst(Tn, [Ty], Gt)))).

%% Substitute impl variables in the parameter and return annotations of every member def.
% local
xan_t15_subst_defs(Ks, Defs, Bm, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xan_t15_subst_defs(
                al_cdr(Ks),
                Defs,
                Bm,
                al_put(Acc, al_car(Ks), xan_t15_subst_def(maps:get(al_car(Ks), Defs, nil), Bm))
            )
    end.

%% Substitute impl variables in the bound types of associated types.
% local
xan_t15_subst_binds(Ks, Binds, Bm, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xan_t15_subst_binds(
                al_cdr(Ks),
                Binds,
                Bm,
                al_put(Acc, al_car(Ks), xan_t15_tsubst(maps:get(al_car(Ks), Binds, nil), Bm))
            )
    end.

%% Substitute type variables in a def's annotations (value symbols of the same spelling are untouched).
xan_t15_subst_def(D, Bm) ->
    xan_t15_map_annots(D, fun(Ty) -> xan_t15_tsubst(Ty, Bm) end).

%% Apply a type function to every annotation of a def: parameter types, the return type, typed let binders and
%% lambda parameters and returns in the body.
xan_t15_map_annots(D, Fn) ->
    Sp = xan_t15_split_tail(al_cdr(al_cdr(al_cdr(D)))),
    xan_append_fast(
        [al_car(D), al_car(al_cdr(D)), xan_t15_ma_params(al_nth(2, D), Fn)],
        xan_append_fast(xan_t15_ma_prefix(al_car(Sp), Fn), xan_t15_ma_body_list(al_cdr(Sp), Fn))
    ).

%% Map the `-> R` part of a def prefix.
% local
xan_t15_ma_prefix(Pre, Fn) ->
    case ((is_list(Pre) andalso Pre =/= []) andalso
        al_truthy(xan_arrow_sym_p(al_car(Pre))) andalso
        al_pairp(al_cdr(Pre))) of
        true -> [al_car(Pre) | al_cons(Fn(al_car(al_cdr(Pre))), al_cdr(al_cdr(Pre)))];
        false -> Pre
    end.

%% Map the types of a parameter list.
% local
xan_t15_ma_params(Ps, Fn) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Ps;
        false -> case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
            true -> al_cons([al_car(al_car(Ps)) | al_cons(Fn(al_car(al_cdr(al_car(Ps)))), al_cdr(al_cdr(al_car(Ps))))], xan_t15_ma_params(al_cdr(Ps), Fn));
            false -> al_cons(al_car(Ps), xan_t15_ma_params(al_cdr(Ps), Fn))
        end
    end.

%% Map the annotations of a list of body forms.
% local
xan_t15_ma_body_list(Xs, Fn) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Xs;
        false -> al_cons(xan_t15_ma_body(al_car(Xs), Fn), xan_t15_ma_body_list(al_cdr(Xs), Fn))
    end.

%% Map the annotations of one body form.
% local
xan_t15_ma_body(E, Fn) ->
    case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xan_proper_list_p(E)))) of
        true -> E;
        false -> case (al_car(E) =:= quote) of
            true -> E;
            false -> case (al_truthy(member(al_car(E), ['let', 'let*'])) andalso
                al_pairp(al_cdr(E)) andalso
                al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                true -> [al_car(E) | al_cons(xan_t15_ma_binders(al_car(al_cdr(E)), Fn), xan_t15_ma_body_list(al_cdr(al_cdr(E)), Fn))];
                false -> case ((al_car(E) =:= lambda) andalso
                    al_pairp(al_cdr(E)) andalso
                    al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                    true -> [lambda | al_cons(xan_t15_ma_params(al_car(al_cdr(E)), Fn), case (al_pairp(al_cdr(al_cdr(E))) andalso
    al_truthy(xan_arrow_sym_p(al_nth(2, E))) andalso
    al_pairp(al_cdr(al_cdr(al_cdr(E))))) of
    true -> [al_nth(2, E) | al_cons(Fn(al_nth(3, E)), xan_t15_ma_body_list(al_cdr(al_cdr(al_cdr(al_cdr(E)))), Fn))];
    false -> xan_t15_ma_body_list(al_cdr(al_cdr(E)), Fn)
end)];
                    false -> al_cons(al_car(E), xan_t15_ma_body_list(al_cdr(E), Fn))
                end
            end
        end
    end.

%% Map typed let binders.
% local
xan_t15_ma_binders(Bs, Fn) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Bs;
        false -> case (al_pairp(al_car(Bs)) andalso
            al_pairp(al_car(al_car(Bs))) andalso
            al_pairp(al_cdr(al_car(al_car(Bs))))) of
            true -> al_cons(al_cons([al_car(al_car(al_car(Bs))), Fn(al_car(al_cdr(al_car(al_car(Bs)))))], xan_t15_ma_body_list(al_cdr(al_car(Bs)), Fn)), xan_t15_ma_binders(al_cdr(Bs), Fn));
            false -> al_cons(xan_t15_ma_body_list(al_car(Bs), Fn), xan_t15_ma_binders(al_cdr(Bs), Fn))
        end
    end.

%% Two impl target positions unify (a bare impl variable unifies with anything).
% local
% -spec xan_t15_unify_pos(any(), any(), any(), any()) -> boolean().
xan_t15_unify_pos(P, Q, Vp, Vq) ->
    case (is_atom(P) andalso (not (P =:= nil orelse P =:= [])) andalso al_truthy(member(al_str(P), Vp))) of
        true -> true;
        false -> case (is_atom(Q) andalso (not (Q =:= nil orelse Q =:= [])) andalso al_truthy(member(al_str(Q), Vq))) of
            true -> true;
            false -> case ((is_list(P) andalso P =/= []) andalso
                (is_list(Q) andalso Q =/= []) andalso
                (al_car(P) =:= al_car(Q)) andalso
                (xan_proper_list_len(P) =:= xan_proper_list_len(Q))) of
                true -> xan_t15_unify_list(al_cdr(P), al_cdr(Q), Vp, Vq);
                false -> (xan_t15_tkey(P) =:= xan_t15_tkey(Q))
            end
        end
    end.

%% xan-t15-unify-pos over two equal-length position lists.
% local
% -spec xan_t15_unify_list(any(), any(), any(), any()) -> boolean().
xan_t15_unify_list(Ps, Qs, Vp, Vq) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false -> case al_truthy(xan_t15_unify_pos(al_car(Ps), al_car(Qs), Vp, Vq)) of
            true -> xan_t15_unify_list(al_cdr(Ps), al_cdr(Qs), Vp, Vq);
            false -> nil
        end
    end.

%% Coherence (design 2.5): no two impls of one trait may have unifying target tuples.
% local
xan_t15_chk_overlap(Tns, Gt) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> [true];
        false ->
            Tn = al_car(Tns),
            Pats = xan_append_fast(
                xan_t15_inst_pats(al_map_get_or(al_at(Gt, 2), Tn, nil), nil),
                xan_t15_pimpl_pats(al_map_get_or(al_at(Gt, 3), Tn, nil), nil)
            ),
            Bad = xan_t15_first_overlap(Pats),
            case (Bad =:= nil orelse Bad =:= []) of
                true -> xan_t15_chk_overlap(al_cdr(Tns), Gt);
                false -> al_cons(nil, ("Impl error: overlapping impls of trait " ++ Tn ++ " for " ++ Bad))
            end
    end.

%% Concrete impl targets as `(tuple . vars)` (instances made from parameterized impls are covered by their pattern).
% local
xan_t15_inst_pats(Is, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false -> case (al_at(al_car(Is), 4) =:= concrete) of
            true -> xan_t15_inst_pats(al_cdr(Is), al_cons([al_at(al_car(Is), 1)], Acc));
            false -> xan_t15_inst_pats(al_cdr(Is), Acc)
        end
    end.

%% Parameterized impl targets as `(patterns . vars)`.
% local
xan_t15_pimpl_pats(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            xan_t15_pimpl_pats(
                al_cdr(Ps),
                al_cons(al_cons(al_at(al_car(Ps), 2), xan_t15_map_car(al_at(al_car(Ps), 1))), Acc)
            )
    end.

%% First overlapping pair, described as `<t1> and <t2>`.
% local
xan_t15_first_overlap(Pats) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> nil;
        false -> Hit = xan_t15_overlap_with(al_car(Pats), al_cdr(Pats)),
        case (Hit =:= nil orelse Hit =:= []) of
            true -> xan_t15_first_overlap(al_cdr(Pats));
            false -> Hit
        end
    end.

%% Overlap of one target with any later one.
% local
xan_t15_overlap_with(P, Qs) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> nil;
        false -> case al_truthy(xan_t15_unify_list(al_car(P), al_car(al_car(Qs)), al_cdr(P), al_cdr(al_car(Qs)))) of
            true -> ("(" ++ xan_t15_tuple_text(al_car(P)) ++ ") and (" ++ xan_t15_tuple_text(al_car(al_car(Qs))) ++ ")");
            false -> xan_t15_overlap_with(P, al_cdr(Qs))
        end
    end.

%% A bound associated type must be a modelled type: no function types, no uniqueness and no unresolved projection.
% local
% -spec xan_t15_modelled_ty_p(any()) -> boolean().
xan_t15_modelled_ty_p(Ty) ->
    case is_atom(Ty) of
        true -> (not (al_truthy(xan_sym_bang_p(Ty)) orelse al_truthy(xan_t15_is(Ty, "fn"))));
        false -> case (not ((is_list(Ty) andalso Ty =/= []) andalso
            al_truthy(xan_proper_list_p(Ty)) andalso
            is_atom(al_car(Ty)))) of
            true -> nil;
            false -> case (al_truthy(xan_t15_is(al_car(Ty), "fn")) orelse
                al_truthy(xan_sym_bang_p(al_car(Ty))) orelse
                (al_car(Ty) =:= quote)) of
                true -> nil;
                false -> xan_t15_modelled_list_p(al_cdr(Ty))
            end
        end
    end.

%% xan-t15-modelled-ty-p over type arguments.
% local
% -spec xan_t15_modelled_list_p(any()) -> boolean().
xan_t15_modelled_list_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false -> case al_truthy(xan_t15_modelled_ty_p(al_car(Xs))) of
            true -> xan_t15_modelled_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Per-instance checks: supertrait obligations (through their index maps) and associated type bindings (normalized,
%% modelled and meeting their declared bounds).
% local
xan_t15_chk_insts(Is, Gt) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> [true];
        false ->
            Inst = al_car(Is),
            Tr = maps:get(al_at(Inst, 0), al_at(Gt, 0), nil),
            xan_let_ok(
                (a__s(xan_t15_chk_inst_supers(al_at(Tr, 4), Tr, Inst, Gt)))(a__b(xan_t15_chk_inst_binds(maps:keys(al_at(Tr, 2)), Tr, Inst, Gt))),
                xan_t15_chk_insts(al_cdr(Is), Gt)
            )
    end.

%% Supertrait obligations of one instance.
% local
xan_t15_chk_inst_supers(Ss, Tr, Inst, Gt) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> [true];
        false ->
            Sup = string:lowercase(al_str(al_car(al_car(Ss)))),
            Bm = xan_t15_zip_map(al_at(Tr, 1), al_at(Inst, 1), #{}),
            Tup = xan_t15_tsubst_list(al_cdr(al_car(Ss)), Bm),
            Ok = case maps:is_key(Sup, al_at(Gt, 0)) of
                true -> (not al_null(xan_t15_find_inst(Sup, Tup, Gt)));
                false ->
                    case (xan_proper_list_len(Tup) =:= 1) of
                        true ->
                            xan_t15_has_impl1(Sup, al_car(Tup), Gt);
                        false -> nil
                    end
            end,
            case al_truthy(Ok) of
                true -> xan_t15_chk_inst_supers(al_cdr(Ss), Tr, Inst, Gt);
                false -> al_cons(nil, ("Type error: types (" ++ xan_t15_tuple_text(Tup) ++ ") do not implement trait " ++ Sup ++ " required by the impl of " ++ al_at(Tr, 0) ++ " for (" ++ xan_t15_tuple_text(al_at(Inst, 1)) ++ ")"))
            end
    end.

%% Map from names to values, pairwise.
xan_t15_zip_map(Ks, Vs, Acc) ->
    case ((not (is_list(Ks) andalso Ks =/= [])) orelse (not (is_list(Vs) andalso Vs =/= []))) of
        true -> Acc;
        false -> xan_t15_zip_map(al_cdr(Ks), al_cdr(Vs), al_put(Acc, al_car(Ks), al_car(Vs)))
    end.

%% Associated type bindings of one instance.
% local
xan_t15_chk_inst_binds(As, Tr, Inst, Gt) ->
    case (As =:= nil orelse As =:= []) of
        true -> [true];
        false ->
            A = al_car(As),
            N = xan_t15_norm(al_map_get_or(al_at(Inst, 3), A, nil), Gt, xan_t15_budget()),
            case al_null(al_car(N)) of
                true -> N;
                false -> case (not al_truthy(xan_t15_modelled_ty_p(al_cdr(N)))) of
                    true -> al_cons(nil, ("Unmodelled associated type binding: " ++ A ++ " = " ++ xan_t15_tkey(al_cdr(N)) ++ " in the impl of " ++ al_at(Tr, 0) ++ " for (" ++ xan_t15_tuple_text(al_at(Inst, 1)) ++ ")"));
                    false -> case (not al_truthy(xan_t15_has_all(maps:get(A, al_at(Tr, 2), nil), al_cdr(N), Gt))) of
                        true -> al_cons(nil, ("Type error: associated type " ++ A ++ " = " ++ xan_t15_tkey(al_cdr(N)) ++ " does not meet its bounds"));
                        false -> xan_t15_chk_inst_binds(al_cdr(As), Tr, Inst, Gt)
                    end
                end
            end
    end.

%% Split a generic header tail at `:where` into `(cons pre post)`; `post` is `'none` without `:where`.
% local
xan_t15_split_where(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_cons(lists:reverse(Acc), none);
        false -> case (al_car(Xs) =:= ':where') of
            true -> al_cons(lists:reverse(Acc), al_cdr(Xs));
            false -> xan_t15_split_where(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Variables and shorthand constraints of a header's pre-`:where` part: `(cons vars constraints)`.
% local
xan_t15_pre_vars(Ps, Vars, Cs) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_cons(lists:reverse(Vars), lists:reverse(Cs));
        false -> case (al_pairp(al_car(Ps)) andalso is_atom(al_car(al_car(Ps)))) of
            true -> xan_t15_pre_vars(
                al_cdr(Ps),
                al_cons(al_str(al_car(al_car(Ps))), Vars),
                xan_t15_shorthand(al_cdr(al_car(Ps)), al_car(al_car(Ps)), Cs)
            );
            false -> case (is_atom(al_car(Ps)) andalso
                (not al_null(al_car(Ps))) andalso
                (not al_truthy(xan_sym_bang_p(al_car(Ps)))) andalso
                (not is_number(al_car(Ps)))) of
                true -> xan_t15_pre_vars(al_cdr(Ps), al_cons(al_str(al_car(Ps)), Vars), Cs);
                false -> xan_t15_pre_vars(al_cdr(Ps), Vars, Cs)
            end
        end
    end.

%% `(a Ord Eq)` means `(Ord a) (Eq a)`.
% local
xan_t15_shorthand(Trs, V, Cs) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> Cs;
        false -> xan_t15_shorthand(al_cdr(Trs), V, al_cons([al_car(Trs), V], Cs))
    end.

%% True when a header (shorthand or `:where`) involves a Wave-T15 trait, so the generic is monomorphized here.
% local
% -spec xan_t15_gen_p(any(), any()) -> boolean().
xan_t15_gen_p(Hdr, Gt) ->
    case (is_list(Hdr) andalso Hdr =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(Hdr)) of
                true ->
                    begin
                        Sw = xan_t15_split_where(al_cdr(Hdr), nil),
                        case (not (al_cdr(Sw) =:= none)) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xan_t15_cs_t15_p(al_cdr(xan_t15_pre_vars(al_car(Sw), nil, nil)), Gt)
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when some constraint names a Wave-T15 trait.
% local
% -spec xan_t15_cs_t15_p(any(), any()) -> boolean().
xan_t15_cs_t15_p(Cs, Gt) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Cs)) andalso
            is_atom(al_car(al_car(Cs))) andalso
            maps:is_key(string:lowercase(al_str(al_car(al_car(Cs)))), al_at(Gt, 0))) of
            true -> true;
            false -> xan_t15_cs_t15_p(al_cdr(Cs), Gt)
        end
    end.

%% True when every constraint is a single-parameter legacy trait over a header variable (left to Wave-T9C).
% local
% -spec xan_t15_legacy_only_p(any(), any(), any()) -> boolean().
xan_t15_legacy_only_p(Cs, Vars, Gt) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Cs)) andalso
            (xan_proper_list_len(al_car(Cs)) =:= 2) andalso
            is_atom(al_car(al_car(Cs))) andalso
            (not (al_car(al_car(Cs)) =:= '=')) andalso
            (not maps:is_key(string:lowercase(al_str(al_car(al_car(Cs)))), al_at(Gt, 0))) andalso
            is_atom(al_car(al_cdr(al_car(Cs)))) andalso
            al_truthy(member(al_str(al_car(al_cdr(al_car(Cs)))), Vars))) of
            true -> xan_t15_legacy_only_p(al_cdr(Cs), Vars, Gt);
            false -> nil
        end
    end.

%% Rewrite a legacy-only `:where` header into the Wave-T9C shorthand `(f (a Ord Eq) ...)`.
% local
xan_t15_to_shorthand(Hdr, Cs) ->
    al_cons(al_car(Hdr), xan_t15_shorthand_params(al_car(xan_t15_split_where(al_cdr(Hdr), nil)), Cs)).

%% Attach every constraint on a variable to its header entry.
% local
xan_t15_shorthand_params(Ps, Cs) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false ->
            P = al_car(Ps),
            V = case (is_list(P) andalso P =/= []) of
                true -> al_car(P);
                false -> P
            end,
            Old = case (is_list(P) andalso P =/= []) of
                true -> al_cdr(P);
                false -> nil
            end,
            More = xan_t15_traits_on(V, Cs),
            al_cons(case ((Old =:= nil orelse Old =:= []) andalso (More =:= nil orelse More =:= [])) of
    true -> P;
    false -> al_cons(V, xan_append_fast(Old, More))
end, xan_t15_shorthand_params(al_cdr(Ps), Cs))
    end.

%% Trait names constraining one variable.
% local
xan_t15_traits_on(V, Cs) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Cs)) andalso (al_car(al_cdr(al_car(Cs))) =:= V)) of
            true -> al_cons(al_car(al_car(Cs)), xan_t15_traits_on(V, al_cdr(Cs)));
            false -> xan_t15_traits_on(V, al_cdr(Cs))
        end
    end.

%% Validate every constraint: known trait at its arity, or an equality over a projection; an empty `:where` and
%% malformed entries are rejected.
% local
% -spec xan_t15_chk_cs(any(), any(), string()) -> any().
xan_t15_chk_cs(Cs, Gt, G) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> [true];
        false -> case (not (al_pairp(al_car(Cs)) andalso
            al_truthy(xan_proper_list_p(al_car(Cs))) andalso
            is_atom(al_car(al_car(Cs))))) of
            true -> al_cons(nil, ("Type error: malformed constraint in " ++ G));
            false -> case (al_car(al_car(Cs)) =:= '=') of
                true -> case ((xan_proper_list_len(al_car(Cs)) =:= 3) andalso
                    al_pairp(al_car(al_cdr(al_car(Cs)))) andalso
                    is_atom(al_car(al_car(al_cdr(al_car(Cs))))) andalso
                    maps:is_key(al_str(al_car(al_car(al_cdr(al_car(Cs))))), al_at(Gt, 6))) of
                    true -> xan_t15_chk_cs(al_cdr(Cs), Gt, G);
                    false -> al_cons(nil, ("Type error: malformed equality constraint in " ++ G))
                end;
                false -> case maps:is_key(string:lowercase(al_str(al_car(al_car(Cs)))), al_at(Gt, 0)) of
                    true -> N = xan_proper_list_len(al_at(maps:get(string:lowercase(al_str(al_car(al_car(Cs)))), al_at(Gt, 0), nil), 1)),
                    case (N =:= xan_proper_list_len(al_cdr(al_car(Cs)))) of
                        true -> xan_t15_chk_cs(al_cdr(Cs), Gt, G);
                        false -> al_cons(nil, ("Type error: trait " ++ string:lowercase(al_str(al_car(al_car(Cs)))) ++ " expects " ++ al_str(N) ++ " type arguments, got " ++ al_str(xan_proper_list_len(al_cdr(al_car(Cs))))))
                    end;
                    false -> case (xan_proper_list_len(al_car(Cs)) =:= 2) of
                        true -> xan_t15_chk_cs(al_cdr(Cs), Gt, G);
                        false -> al_cons(nil, ("Type error: constraint " ++ format_sexp(al_car(Cs)) ++ " names no known trait"))
                    end
                end
            end
        end
    end.

%% First header variable that occurs in no parameter type and no return type outside projections (design A10).
% local
xan_t15_undetermined(Vars, Ptys, Rt, Assocs) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> nil;
        false -> case (al_truthy(xan_t15_mentions_list_p(Ptys, al_car(Vars), Assocs)) orelse
            al_truthy(xan_t15_mentions_p(Rt, al_car(Vars), Assocs))) of
            true -> xan_t15_undetermined(al_cdr(Vars), Ptys, Rt, Assocs);
            false -> al_car(Vars)
        end
    end.

%% Projections in a list of types: `((assoc . args) ...)`.
% local
xan_t15_projs(Stk, Assocs, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xan_t15_projs(al_cdr(Stk), Assocs, Acc);
            false -> case (is_atom(al_car(al_car(Stk))) andalso maps:is_key(al_str(al_car(al_car(Stk))), Assocs)) of
                true -> xan_t15_projs(al_cdr(Stk), Assocs, al_cons(al_car(Stk), Acc));
                false -> xan_t15_projs([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Assocs, Acc)
            end
        end
    end.

%% Every projection in a signature is entailed by a constraint naming its trait (design 3.4).
% local
xan_t15_chk_entail(Prs, Cs, Gt) ->
    case (Prs =:= nil orelse Prs =:= []) of
        true -> [true];
        false -> case al_truthy(xan_t15_entailed_p(
            maps:get(al_str(al_car(al_car(Prs))), al_at(Gt, 6), nil),
            al_cdr(al_car(Prs)),
            Cs
        )) of
            true -> xan_t15_chk_entail(al_cdr(Prs), Cs, Gt);
            false -> al_cons(nil, ("Type error: projection " ++ format_sexp(al_car(Prs)) ++ " requires a (" ++ maps:get(al_str(al_car(al_car(Prs))), al_at(Gt, 6), nil) ++ " " ++ xan_t15_tuple_text(al_cdr(al_car(Prs))) ++ ") constraint"))
        end
    end.

%% True when some constraint is exactly `(Trait args...)`.
% local
% -spec xan_t15_entailed_p(string(), any(), any()) -> boolean().
xan_t15_entailed_p(Tn, Args, Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Cs)) andalso
            is_atom(al_car(al_car(Cs))) andalso
            (string:lowercase(al_str(al_car(al_car(Cs)))) =:= Tn) andalso
            (xan_t15_tkey(al_cdr(al_car(Cs))) =:= xan_t15_tkey(Args))) of
            true -> true;
            false -> xan_t15_entailed_p(Tn, Args, al_cdr(Cs))
        end
    end.

%% Most instances one generic may have (closed-world enumeration cap, as Wave-T9C).
% local
xan_t15_inst_cap() ->
    64.

%% Closed-world solutions of a constraint list: bindings of header variables under which every Wave-T15
%% constraint has an instance, every legacy bound holds and every equality constraint normalizes equal.
% local
xan_t15_solve(Cs, Vars, Sols, Gt) ->
    case (Sols =:= nil orelse Sols =:= []) of
        true -> nil;
        false -> case (Cs =:= nil orelse Cs =:= []) of
            true -> Sols;
            false -> case (xan_proper_list_len(Sols) > xan_t15_inst_cap()) of
                true -> Sols;
                false -> xan_t15_solve(al_cdr(Cs), Vars, xan_t15_solve_one(al_car(Cs), Vars, Sols, Gt, nil), Gt)
            end
        end
    end.

%% Extend or filter every solution by one constraint.
% local
xan_t15_solve_one(C, Vars, Sols, Gt, Acc) ->
    case (Sols =:= nil orelse Sols =:= []) of
        true -> Acc;
        false ->
            xan_t15_solve_one(
                C,
                Vars,
                al_cdr(Sols),
                Gt,
                xan_append_fast(xan_t15_extend(C, Vars, al_car(Sols), Gt), Acc)
            )
    end.

%% All extensions of one solution by one constraint.
% local
xan_t15_extend(C, Vars, S, Gt) ->
    Tn = string:lowercase(al_str(al_car(C))),
    case (al_car(C) =:= '=') of
        true -> case al_truthy(xan_t15_eq_holds(al_car(al_cdr(C)), al_nth(2, C), S, Gt)) of
            true -> [S];
            false -> nil
        end;
        false -> case maps:is_key(Tn, al_at(Gt, 0)) of
            true -> xan_t15_ext_insts(al_cdr(C), Vars, S, al_map_get_or(al_at(Gt, 2), Tn, nil), nil);
            false -> case (is_atom(al_car(al_cdr(C))) andalso maps:is_key(al_str(al_car(al_cdr(C))), S)) of
                true -> case al_truthy(xan_t15_has_impl1(Tn, maps:get(al_str(al_car(al_cdr(C))), S, nil), Gt)) of
                    true -> [S];
                    false -> nil
                end;
                false -> case is_atom(al_car(al_cdr(C))) of
                    true -> xan_t15_ext_legacy(al_str(al_car(al_cdr(C))), S, al_map_get_or(al_at(Gt, 5), Tn, nil), nil);
                    false -> nil
                end
            end
        end
    end.

%% Extensions of a solution through every instance of a Wave-T15 trait.
% local
xan_t15_ext_insts(Args, Vars, S, Is, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false ->
            M = xan_t15_match_list(Args, al_at(al_car(Is), 1), Vars, S, #{}),
            xan_t15_ext_insts(
                Args,
                Vars,
                S,
                al_cdr(Is),
                case al_truthy(al_car(M)) of
                    true -> al_cons(al_cdr(M), Acc);
                    false -> Acc
                end
            )
    end.

%% Extensions of a solution through every concrete legacy impl type of a single-parameter trait.
% local
% -spec xan_t15_ext_legacy(string(), any(), any(), any()) -> any().
xan_t15_ext_legacy(V, S, Keys, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false -> case al_truthy(string_eq_at(al_car(Keys), 0, "ctor:")) of
            true -> xan_t15_ext_legacy(V, S, al_cdr(Keys), Acc);
            false -> Pr = al_try_parse_lisp(al_car(Keys)),
            xan_t15_ext_legacy(
                V,
                S,
                al_cdr(Keys),
                case (al_at(Pr, 0) =:= ok) of
                    true -> al_cons(al_put(S, V, al_at(Pr, 1)), Acc);
                    false -> Acc
                end
            )
        end
    end.

%% An equality constraint holds under a solution when both sides normalize to one type.
% local
% -spec xan_t15_eq_holds(any(), any(), any(), any()) -> boolean().
xan_t15_eq_holds(Lhs, Rhs, S, Gt) ->
    A = xan_t15_norm(xan_t15_tsubst(Lhs, S), Gt, xan_t15_budget()),
    B = xan_t15_norm(xan_t15_tsubst(Rhs, S), Gt, xan_t15_budget()),
    case al_truthy(al_car(A)) of
        true ->
            case al_truthy(al_car(B)) of
                true ->
                    (xan_t15_tkey(al_cdr(A)) =:= xan_t15_tkey(al_cdr(B)));
                false -> nil
            end;
        false -> nil
    end.

%% Variables a constraint list mentions (they must all be bound by every solution).
% local
xan_t15_cs_vars(Cs, Vars, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false -> xan_t15_cs_vars(al_cdr(Cs), Vars, xan_t15_vars_in([al_car(Cs)], Vars, Acc))
    end.

%% Header variables occurring in a form list.
% local
xan_t15_vars_in(Stk, Vars, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case al_pairp(al_car(Stk)) of
            true -> xan_t15_vars_in([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Vars, Acc);
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                al_truthy(member(al_str(al_car(Stk)), Vars)) andalso
                (not al_truthy(member(al_str(al_car(Stk)), Acc)))) of
                true -> xan_t15_vars_in(al_cdr(Stk), Vars, al_cons(al_str(al_car(Stk)), Acc));
                false -> xan_t15_vars_in(al_cdr(Stk), Vars, Acc)
            end
        end
    end.

%% Parse and solve one constrained generic: `(vec name vars cvars constraints form sols)`, failing on a header
%% variable no call could determine, an unentailed projection, or zero instances (design 6.1: every requested
%% target must check at least one instance).
% local
xan_t15_parse_gen(F, Gt) ->
    Hdr = al_car(al_cdr(F)),
    G = string:lowercase(al_str(al_car(Hdr))),
    Sw = xan_t15_split_where(al_cdr(Hdr), nil),
    Pv = xan_t15_pre_vars(al_car(Sw), nil, nil),
    Vars = al_car(Pv),
    Cs = xan_append_fast(
        al_cdr(Pv),
        case (al_cdr(Sw) =:= none) of
            true -> nil;
            false -> al_cdr(Sw)
        end
    ),
    Sp = xan_t15_split_tail(al_cdr(al_cdr(al_cdr(F)))),
    Rt = case (al_pairp(al_car(Sp)) andalso al_truthy(xan_arrow_sym_p(al_car(al_car(Sp))))) of
        true -> al_car(al_cdr(al_car(Sp)));
        false -> nil
    end,
    Ptys = xan_t15_param_tys(al_nth(2, F), nil),
    xan_let_ok(
        (a__v(xan_t15_chk_tvars(xan_t15_syms(Vars), #{}, ("generic " ++ G))))(a__e(
            case ((not (al_cdr(Sw) =:= none)) andalso al_null(al_cdr(Sw))) of
                true -> al_cons(nil, "Type error: :where needs at least one constraint");
                false -> [true]
            end
        ), a__c(xan_t15_chk_cs(Cs, Gt, G)), a__d(
            begin
                U = xan_t15_undetermined(Vars, Ptys, Rt, al_at(Gt, 6)),
                case (U =:= nil orelse U =:= []) of
                    true -> [true];
                    false -> al_cons(nil, ("Type error: type parameter " ++ U ++ " of " ++ G ++ " is not determined by its parameters or result" ++ " (it appears only in :where or inside projections)"))
                end
            end
        ), a__n(xan_t15_chk_entail(xan_t15_projs(al_cons(Rt, Ptys), al_at(Gt, 6), nil), Cs, Gt))),
        begin
            Cvars = xan_t15_cs_vars(Cs, Vars, nil),
            Sols = xan_t15_full_sols(xan_t15_solve(Cs, Vars, [#{}], Gt), Cvars, nil),
            case (xan_proper_list_len(Sols) > xan_t15_inst_cap()) of
                true -> al_cons(nil, ("Too many monomorphic instances of constrained generic " ++ G ++ " (limit 64)"));
                false -> case (Sols =:= nil orelse Sols =:= []) of
                    true -> al_cons(nil, ("Verification target " ++ G ++ " has zero checked instances: no impl satisfies its constraints"));
                    false -> al_cons(true, al_vec([G, Vars, Cvars, Cs, F, Sols]))
                end
            end
        end
    ).

%% Keep the solutions binding every constrained variable, de-duplicated by their binding key.
% local
xan_t15_full_sols(Sols, Cvars, Acc) ->
    case (Sols =:= nil orelse Sols =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not al_truthy(xan_t15_all_bound(Cvars, al_car(Sols)))) of
            true -> xan_t15_full_sols(al_cdr(Sols), Cvars, Acc);
            false -> case al_truthy(xan_t15_sol_member(xan_t15_sol_key(al_car(Sols), Cvars), Acc, Cvars)) of
                true -> xan_t15_full_sols(al_cdr(Sols), Cvars, Acc);
                false -> xan_t15_full_sols(al_cdr(Sols), Cvars, al_cons(al_car(Sols), Acc))
            end
        end
    end.

%% Binding key of a solution over the constrained variables.
% local
% -spec xan_t15_sol_key(any(), any()) -> string().
xan_t15_sol_key(S, Cvars) ->
    xan_t15_tkey(xan_t15_sol_tuple(S, Cvars)).

%% Bound types of the constrained variables, in order.
% local
xan_t15_sol_tuple(S, Cvars) ->
    case (Cvars =:= nil orelse Cvars =:= []) of
        true -> nil;
        false -> al_cons(maps:get(al_car(Cvars), S, nil), xan_t15_sol_tuple(S, al_cdr(Cvars)))
    end.

%% True when a solution with this key is already present.
% local
% -spec xan_t15_sol_member(string(), any(), any()) -> boolean().
xan_t15_sol_member(K, Sols, Cvars) ->
    case (Sols =:= nil orelse Sols =:= []) of
        true -> nil;
        false -> case (xan_t15_sol_key(al_car(Sols), Cvars) =:= K) of
            true -> true;
            false -> xan_t15_sol_member(K, al_cdr(Sols), Cvars)
        end
    end.

%% Lowered name of a method at an instance (design 2.7 naming contract; components are z-encoded type keys).
% -spec xan_t15_impl_name(string(), any(), string()) -> any().
xan_t15_impl_name(Tn, Tuple, M) ->
    al_sym(("__xt15_impl_" ++ xan_t9c_zenc(Tn) ++ "_" ++ xan_t15_comps(Tuple) ++ "_" ++ xan_t9c_zenc(M))).

%% Tuple components joined by `__`.
% local
% -spec xan_t15_comps(any()) -> string().
xan_t15_comps(Tuple) ->
    case al_null(al_cdr(Tuple)) of
        true -> xan_t9c_zenc(xan_t15_tkey(al_car(Tuple)));
        false -> (xan_t9c_zenc(xan_t15_tkey(al_car(Tuple))) ++ "__" ++ xan_t15_comps(al_cdr(Tuple)))
    end.

%% Name of a generic's instance at a solution tuple.
% -spec xan_t15_gen_inst_name(string(), any()) -> any().
xan_t15_gen_inst_name(G, Tuple) ->
    al_sym((G ++ "__xt15_" ++ case (Tuple =:= nil orelse Tuple =:= []) of
    true -> "unit";
    false -> xan_t15_comps(Tuple)
end)).

%% Walker results: `(vec t expr type nil)`, or `(vec nil msg nil need)` where `need` names a missing instance
%% `(trait . tuple)` a parameterized impl may still supply.
% local
xan_t15_wok(E, Ty) ->
    al_vec([true, E, Ty, nil]).

%% Failure result of the trait walker.
% local
% -spec xan_t15_wbad(string(), any()) -> any().
xan_t15_wbad(Msg, Need) ->
    al_vec([nil, Msg, nil, Need]).

%% Substitution of a trait's parameters by a tuple plus each bare associated type name by its projection.
% local
xan_t15_trait_bm(Tr, Tuple) ->
    xan_t15_assoc_bm(maps:keys(al_at(Tr, 2)), Tuple, xan_t15_zip_map(al_at(Tr, 1), Tuple, #{})).

%% Add `a -> (a t1 ... tn)` for every associated type name.
% local
xan_t15_assoc_bm(As, Tuple, Bm) ->
    case (As =:= nil orelse As =:= []) of
        true -> Bm;
        false -> xan_t15_assoc_bm(al_cdr(As), Tuple, al_put(Bm, al_car(As), al_cons(al_sym(al_car(As)), Tuple)))
    end.

%% Normalized type or nil (resolution failures read as unknown, which only weakens inference).
% local
xan_t15_norm_or_nil(Ty, Gt) ->
    R = xan_t15_norm(Ty, Gt, xan_t15_budget()),
    case al_truthy(al_car(R)) of
        true -> al_cdr(R);
        false -> nil
    end.

%% Resolve a trait method call from its argument types and the expected type (design 2.6): checked matching, the
%% expected result type, projection arguments checked last, no unique-impl fallback.
% local
xan_t15_res_method(Tr, Mrec, Atys, Want, Gt) ->
    Tps = al_at(Tr, 1),
    Ptys = xan_t15_param_tys(al_at(Mrec, 1), nil),
    M1 = xan_t15_match_list(Ptys, Atys, Tps, #{}, al_at(Gt, 6)),
    M2 = case (al_truthy(al_car(M1)) andalso
        (not (Want =:= nil orelse Want =:= [])) andalso
        (not al_null(al_at(Mrec, 2)))) of
        true -> xan_t15_match(al_at(Mrec, 2), Want, Tps, al_cdr(M1), al_at(Gt, 6));
        false -> M1
    end,
    case al_null(al_car(M1)) of
        true -> xan_t15_wbad(
            ("Type error: arguments of trait method " ++ al_at(Mrec, 0) ++ " do not match its declared types"),
            nil
        );
        false -> case al_null(al_car(M2)) of
            true -> xan_t15_wbad(
                ("Type error: result of trait method " ++ al_at(Mrec, 0) ++ " does not match the expected type"),
                nil
            );
            false -> case (not al_truthy(xan_t15_all_bound(Tps, al_cdr(M2)))) of
                true -> xan_t15_wbad(
                    ("Type error: cannot determine type parameter " ++ xan_t15_first_unbound(Tps, al_cdr(M2)) ++ " of trait " ++ al_at(Tr, 0) ++ " at call to " ++ al_at(Mrec, 0) ++ "; annotate the expected result type"),
                    nil
                );
                false -> Tuple = xan_t15_sol_tuple(al_cdr(M2), Tps),
                Inst = xan_t15_find_inst(al_at(Tr, 0), Tuple, Gt),
                Bm = xan_t15_trait_bm(Tr, Tuple),
                case (Inst =:= nil orelse Inst =:= []) of
                    true -> xan_t15_wbad(
                        ("Type error: types (" ++ xan_t15_tuple_text(Tuple) ++ ") do not implement trait " ++ al_at(Tr, 0)),
                        al_cons(al_at(Tr, 0), Tuple)
                    );
                    false -> case (not al_truthy(xan_t15_proj_args_ok(Ptys, Atys, Bm, Gt))) of
                        true -> xan_t15_wbad(
                            ("Type error: an argument of trait method " ++ al_at(Mrec, 0) ++ " does not match its associated type"),
                            nil
                        );
                        false -> xan_t15_wok(
                            xan_t15_impl_name(al_at(Tr, 0), Tuple, al_at(Mrec, 0)),
                            xan_t15_norm_or_nil(xan_t15_tsubst(al_at(Mrec, 2), Bm), Gt)
                        )
                    end
                end
            end
        end
    end.

%% First unbound variable.
% local
xan_t15_first_unbound(Vars, Bm) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> "?";
        false -> case maps:is_key(al_car(Vars), Bm) of
            true -> xan_t15_first_unbound(al_cdr(Vars), Bm);
            false -> al_car(Vars)
        end
    end.

%% Projection-typed parameters, normalized under the resolved tuple, agree with the argument types that are known.
% local
% -spec xan_t15_proj_args_ok(any(), any(), any(), any()) -> boolean().
xan_t15_proj_args_ok(Ptys, Atys, Bm, Gt) ->
    case (not (is_list(Ptys) andalso Ptys =/= [])) of
        true -> true;
        false -> case (al_truthy(xan_t15_wild_p(al_car(Atys))) orelse
            al_null(xan_t15_projs([al_car(Ptys)], al_at(Gt, 6), nil)) orelse
            (is_atom(al_car(Ptys)) andalso (not maps:is_key(al_str(al_car(Ptys)), al_at(Gt, 6))))) of
            true -> xan_t15_proj_args_ok(al_cdr(Ptys), al_cdr(Atys), Bm, Gt);
            false -> N = xan_t15_norm_or_nil(xan_t15_tsubst(al_car(Ptys), Bm), Gt),
            case (not (N =:= nil orelse N =:= [])) of
                true ->
                    case (xan_t15_tkey(N) =:= xan_t15_tkey(al_car(Atys))) of
                        true ->
                            xan_t15_proj_args_ok(al_cdr(Ptys), al_cdr(Atys), Bm, Gt);
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Resolve a call to a constrained generic to one of its instances.
% local
xan_t15_res_gen(Gr, Atys, Want, Gt) ->
    F = al_at(Gr, 4),
    Ptys = xan_t15_param_tys(al_nth(2, F), nil),
    Sp = xan_t15_split_tail(al_cdr(al_cdr(al_cdr(F)))),
    Rt = case (al_pairp(al_car(Sp)) andalso al_truthy(xan_arrow_sym_p(al_car(al_car(Sp))))) of
        true -> al_car(al_cdr(al_car(Sp)));
        false -> nil
    end,
    M1 = xan_t15_match_list(Ptys, Atys, al_at(Gr, 1), #{}, al_at(Gt, 6)),
    M2 = case (al_truthy(al_car(M1)) andalso
        (not (Want =:= nil orelse Want =:= [])) andalso
        (not (Rt =:= nil orelse Rt =:= []))) of
        true -> xan_t15_match(Rt, Want, al_at(Gr, 1), al_cdr(M1), al_at(Gt, 6));
        false -> M1
    end,
    case (not (al_truthy(al_car(M1)) andalso al_truthy(al_car(M2)))) of
        true -> xan_t15_wbad(
            ("Type error: arguments of " ++ al_at(Gr, 0) ++ " do not match its declared types"),
            nil
        );
        false -> case (not al_truthy(xan_t15_all_bound(al_at(Gr, 2), al_cdr(M2)))) of
            true -> xan_t15_wbad(
                ("Type error: cannot determine type parameter " ++ xan_t15_first_unbound(al_at(Gr, 2), al_cdr(M2)) ++ " of " ++ al_at(Gr, 0) ++ " at this call; annotate the expected result type"),
                nil
            );
            false -> Tuple = xan_t15_sol_tuple(al_cdr(M2), al_at(Gr, 2)),
            Sol = xan_t15_find_sol(al_at(Gr, 5), xan_t15_tkey(Tuple), al_at(Gr, 2)),
            case (Sol =:= nil orelse Sol =:= []) of
                true -> xan_t15_wbad(xan_t15_gen_miss(Gr, al_cdr(M2), Gt), nil);
                false ->
                    xan_t15_wok(
                        xan_t15_gen_inst_name(al_at(Gr, 0), Tuple),
                        xan_t15_norm_or_nil(xan_t15_tsubst(Rt, al_cdr(M2)), Gt)
                    )
            end
        end
    end.

%% Solution with a given binding key.
% local
% -spec xan_t15_find_sol(any(), string(), any()) -> any().
xan_t15_find_sol(Sols, K, Cvars) ->
    case (Sols =:= nil orelse Sols =:= []) of
        true -> nil;
        false -> case (xan_t15_sol_key(al_car(Sols), Cvars) =:= K) of
            true -> al_car(Sols);
            false -> xan_t15_find_sol(al_cdr(Sols), K, Cvars)
        end
    end.

%% Diagnostic for a call whose binding is not an instance: the failing equality constraint when there is one.
% local
% -spec xan_t15_gen_miss(any(), any(), any()) -> string().
xan_t15_gen_miss(Gr, Bm, Gt) ->
    Eqc = xan_t15_failing_eq(al_at(Gr, 3), Bm, Gt),
    case (Eqc =:= nil orelse Eqc =:= []) of
        true -> ("Type error: types (" ++ xan_t15_tuple_text(xan_t15_sol_tuple(Bm, al_at(Gr, 2))) ++ ") do not satisfy the constraints of " ++ al_at(Gr, 0));
        false ->
            ("Type error: " ++ format_sexp(xan_t15_tsubst(al_car(al_cdr(Eqc)), Bm)) ++ " is " ++ begin
    N = xan_t15_norm_or_nil(xan_t15_tsubst(al_car(al_cdr(Eqc)), Bm), Gt),
    case (N =:= nil orelse N =:= []) of
        true -> "unresolved";
        false -> xan_t15_tkey(N)
    end
end ++ ", but " ++ al_at(Gr, 0) ++ " requires " ++ xan_t15_tkey(al_nth(2, Eqc)))
    end.

%% First equality constraint that fails under a binding.
% local
xan_t15_failing_eq(Cs, Bm, Gt) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Cs)) =:= '=') andalso
            (not al_truthy(xan_t15_eq_holds(al_car(al_cdr(al_car(Cs))), al_nth(2, al_car(Cs)), Bm, Gt)))) of
            true -> al_car(Cs);
            false -> xan_t15_failing_eq(al_cdr(Cs), Bm, Gt)
        end
    end.

%% Type of a builtin call from the verifier's own operator tables (nil when unknown).
% local
xan_t15_builtin_ty(Hd, Atys) ->
    S = string:lowercase(al_str(Hd)),
    case al_truthy(xan_t9c_bool_op_p(S)) of
        true -> bool;
        false -> case al_truthy(xan_t9c_int_op_p(S)) of
            true -> i64;
            false -> case al_truthy(xan_t9c_str_op_p(S)) of
                true -> str;
                false -> case (al_truthy(xan_t9c_ring_op_p(S)) andalso
                    (is_list(Atys) andalso Atys =/= []) andalso
                    al_truthy(xan_t15_all_ty(Atys, i64))) of
                    true -> i64;
                    false -> case ((S =:= "car") andalso (is_list(Atys) andalso Atys =/= [])) of
                        true -> xan_t9c_car_ty(al_car(Atys));
                        false -> case ((S =:= "cdr") andalso (is_list(Atys) andalso Atys =/= [])) of
                            true -> xan_t9c_cdr_ty(al_car(Atys));
                            false -> case ((S =:= "cons") andalso
                                (xan_proper_list_len(Atys) =:= 2) andalso
                                (not al_null(al_car(Atys))) andalso
                                (not al_null(al_car(al_cdr(Atys))))) of
                                true -> case (al_pairp(al_car(al_cdr(Atys))) andalso
                                    (al_car(al_car(al_cdr(Atys))) =:= list) andalso
                                    (xan_t15_tkey(al_car(al_cdr(al_car(al_cdr(Atys))))) =:= xan_t15_tkey(al_car(Atys)))) of
                                    true -> al_car(al_cdr(Atys));
                                    false -> [pair, al_car(Atys), al_car(al_cdr(Atys))]
                                end;
                                false -> case ((S =:= "list") andalso
                                    (is_list(Atys) andalso Atys =/= []) andalso
                                    (not al_null(al_car(Atys))) andalso
                                    al_truthy(xan_t15_all_ty(Atys, al_car(Atys)))) of
                                    true -> [list, al_car(Atys)];
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when every type of a list has the key of `ty`.
% local
% -spec xan_t15_all_ty(any(), any()) -> boolean().
xan_t15_all_ty(Tys, Ty) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case ((not al_null(al_car(Tys))) andalso (xan_t15_tkey(al_car(Tys)) =:= xan_t15_tkey(Ty))) of
            true -> xan_t15_all_ty(al_cdr(Tys), Ty);
            false -> nil
        end
    end.

%% Rewrite arguments with per-argument expected types, returning `(vec ok exprs types need)`.
% local
xan_t15_tw_args(Xs, Wants, Env, Gt, Acc, Tacc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), lists:reverse(Tacc), nil]);
        false ->
            R = xan_t15_tw(
                al_car(Xs),
                Env,
                case (is_list(Wants) andalso Wants =/= []) of
                    true -> al_car(Wants);
                    false -> nil
                end,
                Gt
            ),
            case al_null(al_at(R, 0)) of
                true -> R;
                false ->
                    xan_t15_tw_args(
                        al_cdr(Xs),
                        case (is_list(Wants) andalso Wants =/= []) of
                            true -> al_cdr(Wants);
                            false -> nil
                        end,
                        Env,
                        Gt,
                        al_cons(al_at(R, 1), Acc),
                        al_cons(al_at(R, 2), Tacc)
                    )
            end
    end.

%% Expected types for a call's arguments: the declared parameter types that mention no type variable.
% local
xan_t15_closed_wants(Ptys, Vars, Assocs) ->
    case (not (is_list(Ptys) andalso Ptys =/= [])) of
        true -> nil;
        false -> case (al_null(al_car(Ptys)) orelse
            (not al_null(xan_t15_vars_in([al_car(Ptys)], Vars, nil))) orelse
            (not al_null(xan_t15_projs([al_car(Ptys)], Assocs, nil)))) of
            true -> al_cons(nil, xan_t15_closed_wants(al_cdr(Ptys), Vars, Assocs));
            false -> al_cons(al_car(Ptys), xan_t15_closed_wants(al_cdr(Ptys), Vars, Assocs))
        end
    end.

%% Rewrite one expression: resolve every Wave-T15 trait method and constrained generic call (from argument types
%% and the expected type `want`) into its monomorphic instance, threading local types through binders.
xan_t15_tw(E, Env, Want, Gt) ->
    case is_number(E) of
        true -> xan_t15_wok(
            E,
            case al_truthy(xan_bigint_lit_p(E)) of
                true -> int;
                false -> i64
            end
        );
        false -> case is_list(E) of
            true -> xan_t15_wok(E, str);
            false -> case (E =:= true) of
                true -> xan_t15_wok(E, bool);
                false -> case is_atom(E) of
                    true -> xan_t15_wok(
                        E,
                        case ((not (E =:= nil orelse E =:= [])) andalso
                            maps:is_key(E, Env) andalso
                            (not (maps:get(E, Env, nil) =:= none))) of
                            true -> maps:get(E, Env, nil);
                            false -> nil
                        end
                    );
                    false -> case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xan_proper_list_p(E)))) of
                        true -> xan_t15_wok(E, nil);
                        false -> case (al_car(E) =:= quote) of
                            true -> xan_t15_wok(
                                E,
                                case (al_pairp(al_cdr(E)) andalso is_atom(al_car(al_cdr(E)))) of
                                    true -> sym;
                                    false -> nil
                                end
                            );
                            false -> case (not is_atom(al_car(E))) of
                                true -> R = xan_t15_tw_args(E, nil, Env, Gt, nil, nil),
                                case al_null(al_at(R, 0)) of
                                    true -> R;
                                    false -> xan_t15_wok(al_at(R, 1), nil)
                                end;
                                false -> case maps:is_key(al_car(E), Env) of
                                    true -> xan_t15_tw_plain(E, Env, Gt);
                                    false -> case al_truthy(member(al_car(E), ['let', 'let*', 'par-let'])) of
                                        true -> xan_t15_tw_let(E, Env, Want, Gt);
                                        false -> case al_truthy(member(al_car(E), [bind, 'mv-let', match, 'case'])) of
                                            true -> xan_t15_tw_scoped(E, Env, Gt);
                                            false -> case (al_car(E) =:= lambda) of
                                                true -> xan_t15_tw_lambda(E, Env, Gt);
                                                false -> case al_truthy(member(al_car(E), ['if', progn, 'when', unless])) of
                                                    true -> xan_t15_tw_ctl(E, Env, Want, Gt);
                                                    false -> case (al_car(E) =:= 'cond') of
                                                        true -> xan_t15_tw_cond(E, Env, Want, Gt);
                                                        false -> xan_t15_tw_call(E, Env, Want, Gt)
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

%% `bind` / `mv-let` / `match` / `case` for the trait walker: the producer or scrutinee keeps the outer scope,
%% binder and pattern names shadow in the bodies, `case` datums and patterns are kept verbatim; the type is unknown.
% local
xan_t15_tw_scoped(E, Env, Gt) ->
    case (not (al_pairp(al_cdr(E)) andalso al_pairp(al_cdr(al_cdr(E))))) of
        true -> xan_t15_tw_plain(E, Env, Gt);
        false ->
            BindP = member(al_car(E), [bind, 'mv-let']),
            Pr = xan_t15_tw(
                case al_truthy(BindP) of
                    true -> al_nth(2, E);
                    false -> al_car(al_cdr(E))
                end,
                Env,
                nil,
                Gt
            ),
            case al_null(al_at(Pr, 0)) of
                true -> Pr;
                false -> case al_truthy(BindP) of
                    true -> R = xan_t15_tw_tails(
                        al_cdr(al_cdr(al_cdr(E))),
                        xan_t15_env_none(xan_t15_pat_syms(al_car(al_cdr(E)), nil), Env),
                        nil,
                        Gt,
                        nil,
                        nil
                    ),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false -> xan_t15_wok([al_car(E) | [al_car(al_cdr(E)) | al_cons(al_at(Pr, 1), al_at(R, 1))]], nil)
                    end;
                    false -> R_1 = xan_t15_tw_arms(al_cdr(al_cdr(E)), Env, (al_car(E) =:= match), Gt, nil),
                    case al_null(al_at(R_1, 0)) of
                        true -> R_1;
                        false -> xan_t15_wok([al_car(E) | al_cons(al_at(Pr, 1), al_at(R_1, 1))], nil)
                    end
                end
            end
    end.

%% Clauses of `match` / `case` for the trait walker.
% local
% -spec xan_t15_tw_arms(any(), any(), boolean(), any(), any()) -> any().
xan_t15_tw_arms(Cls, Env, Pat, Gt, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), nil, nil]);
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xan_proper_list_p(Cl)))) of
                true -> al_vec([nil, "Trait error: malformed match or case clause"]);
                false ->
                    R = xan_t15_tw_tails(
                        al_cdr(Cl),
                        case al_truthy(Pat) of
                            true -> xan_t15_env_none(xan_t15_pat_syms(al_car(Cl), nil), Env);
                            false -> Env
                        end,
                        nil,
                        Gt,
                        nil,
                        nil
                    ),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false -> xan_t15_tw_arms(al_cdr(Cls), Env, Pat, Gt, al_cons(al_cons(al_car(Cl), al_at(R, 1)), Acc))
                    end
            end
    end.

%% A call with no Wave-T15 meaning: rewrite its arguments; its type comes from the builtin tables.
% local
xan_t15_tw_plain(E, Env, Gt) ->
    R = xan_t15_tw_args(al_cdr(E), nil, Env, Gt, nil, nil),
    case al_null(al_at(R, 0)) of
        true -> R;
        false ->
            xan_t15_wok(
                al_cons(al_car(E), al_at(R, 1)),
                case maps:is_key(al_car(E), Env) of
                    true -> nil;
                    false -> xan_t15_builtin_ty(al_car(E), al_at(R, 2))
                end
            )
    end.

%% Calls: Wave-T15 trait methods, constrained generics, known plain defs, everything else.
% local
xan_t15_tw_call(E, Env, Want, Gt) ->
    H = string:lowercase(al_str(al_car(E))),
    case maps:is_key(H, al_at(Gt, 1)) of
        true -> Tr = maps:get(maps:get(H, al_at(Gt, 1), nil), al_at(Gt, 0), nil),
        Mrec = xan_t15_find_mrec(al_at(Tr, 3), H),
        R = xan_t15_tw_args(
            al_cdr(E),
            xan_t15_closed_wants(xan_t15_param_tys(al_at(Mrec, 1), nil), al_at(Tr, 1), al_at(Gt, 6)),
            Env,
            Gt,
            nil,
            nil
        ),
        case al_null(al_at(R, 0)) of
            true -> R;
            false ->
                Rr = xan_t15_res_method(Tr, Mrec, al_at(R, 2), Want, Gt),
                case al_null(al_at(Rr, 0)) of
                    true -> Rr;
                    false -> xan_t15_wok(al_cons(al_at(Rr, 1), al_at(R, 1)), al_at(Rr, 2))
                end
        end;
        false -> case maps:is_key(H, al_at(Gt, 4)) of
            true -> Gr = maps:get(H, al_at(Gt, 4), nil),
            R_1 = xan_t15_tw_args(
                al_cdr(E),
                xan_t15_closed_wants(xan_t15_param_tys(al_nth(2, al_at(Gr, 4)), nil), al_at(Gr, 1), al_at(Gt, 6)),
                Env,
                Gt,
                nil,
                nil
            ),
            case al_null(al_at(R_1, 0)) of
                true -> R_1;
                false ->
                    Rr_1 = xan_t15_res_gen(Gr, al_at(R_1, 2), Want, Gt),
                    case al_null(al_at(Rr_1, 0)) of
                        true -> Rr_1;
                        false -> xan_t15_wok(al_cons(al_at(Rr_1, 1), al_at(R_1, 1)), al_at(Rr_1, 2))
                    end
            end;
            false -> case maps:is_key(H, al_at(Gt, 7)) of
                true -> Sig = maps:get(H, al_at(Gt, 7), nil),
                R_2 = xan_t15_tw_args(
                    al_cdr(E),
                    xan_t15_closed_wants(al_car(al_cdr(Sig)), al_car(Sig), al_at(Gt, 6)),
                    Env,
                    Gt,
                    nil,
                    nil
                ),
                case al_null(al_at(R_2, 0)) of
                    true -> R_2;
                    false ->
                        xan_t15_wok(
                            al_cons(al_car(E), al_at(R_2, 1)),
                            case ((not al_null(al_nth(2, Sig))) andalso
                                al_null(xan_t15_vars_in([al_nth(2, Sig)], al_car(Sig), nil))) of
                                true -> al_nth(2, Sig);
                                false -> nil
                            end
                        )
                end;
                false -> xan_t15_tw_plain(E, Env, Gt)
            end
        end
    end.

%% Method record by name.
% local
% -spec xan_t15_find_mrec(any(), string()) -> any().
xan_t15_find_mrec(Ms, H) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case (al_at(al_car(Ms), 0) =:= H) of
            true -> al_car(Ms);
            false -> xan_t15_find_mrec(al_cdr(Ms), H)
        end
    end.

%% let / let*: typed binders give their initializer an expected type; untyped binders take the inferred one.
% local
xan_t15_tw_let(E, Env, Want, Gt) ->
    case (not (al_pairp(al_cdr(E)) andalso al_truthy(xan_proper_list_p(al_car(al_cdr(E)))))) of
        true -> xan_t15_tw_plain(E, Env, Gt);
        false ->
            Br = xan_t15_tw_binds(al_car(al_cdr(E)), Env, (al_car(E) =:= 'let*'), Env, Gt, nil),
            case al_null(al_at(Br, 0)) of
                true -> Br;
                false ->
                    R = xan_t15_tw_tails(al_cdr(al_cdr(E)), al_at(Br, 2), Want, Gt, nil, nil),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false -> xan_t15_wok([al_car(E) | al_cons(al_at(Br, 1), al_at(R, 1))], al_at(R, 2))
                    end
            end
    end.

%% Rewrite bindings; returns `(vec ok binds env need)`.
% local
% -spec xan_t15_tw_binds(any(), any(), boolean(), any(), any(), any()) -> any().
xan_t15_tw_binds(Bs, Env, Seq, Outer, Gt, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), Env, nil]);
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B))))) of
                true -> xan_t15_tw_binds(al_cdr(Bs), Env, Seq, Outer, Gt, al_cons(B, Acc));
                false ->
                    Typed = al_pairp(al_car(B)),
                    Nm = case al_truthy(Typed) of
                        true -> al_car(al_car(B));
                        false -> al_car(B)
                    end,
                    Ty = case al_truthy(Typed) of
                        true -> al_car(al_cdr(al_car(B)));
                        false -> nil
                    end,
                    R = xan_t15_tw(
                        al_car(al_cdr(B)),
                        case al_truthy(Seq) of
                            true -> Env;
                            false -> Outer
                        end,
                        Ty,
                        Gt
                    ),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false ->
                            xan_t15_tw_binds(
                                al_cdr(Bs),
                                case is_atom(Nm) of
                                    true ->
                                        al_put(Env, Nm, case al_truthy(Typed) of
                                    true -> Ty;
                                    false -> case al_null(al_at(R, 2)) of
                                        true -> none;
                                        false -> al_at(R, 2)
                                    end
                                end);
                                    false -> Env
                                end,
                                Seq,
                                Outer,
                                Gt,
                                al_cons([al_car(B), al_at(R, 1)], Acc)
                            )
                    end
            end
    end.

%% Body forms; the last (or every branch of an `if`) is a tail that inherits the expected type.
% local
xan_t15_tw_tails(Xs, Env, Want, Gt, Acc, Ty) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), Ty, nil]);
        false ->
            R = xan_t15_tw(
                al_car(Xs),
                Env,
                case al_null(al_cdr(Xs)) of
                    true -> Want;
                    false -> nil
                end,
                Gt
            ),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t15_tw_tails(al_cdr(Xs), Env, Want, Gt, al_cons(al_at(R, 1), Acc), al_at(R, 2))
            end
    end.

%% if / progn / when / unless.
% local
xan_t15_tw_ctl(E, Env, Want, Gt) ->
    case (al_car(E) =:= progn) of
        true -> R = xan_t15_tw_tails(al_cdr(E), Env, Want, Gt, nil, nil),
        case al_null(al_at(R, 0)) of
            true -> R;
            false -> xan_t15_wok(al_cons(progn, al_at(R, 1)), al_at(R, 2))
        end;
        false -> case (not al_pairp(al_cdr(E))) of
            true -> xan_t15_wok(E, nil);
            false -> C = xan_t15_tw(al_car(al_cdr(E)), Env, nil, Gt),
            case al_null(al_at(C, 0)) of
                true -> C;
                false ->
                    R_1 = xan_t15_tw_branches(al_cdr(al_cdr(E)), Env, Want, Gt, nil, nil, (al_car(E) =:= 'if')),
                    case al_null(al_at(R_1, 0)) of
                        true -> R_1;
                        false -> xan_t15_wok([al_car(E) | al_cons(al_at(C, 1), al_at(R_1, 1))], al_at(R_1, 2))
                    end
            end
        end
    end.

%% Branches of an `if` (each a tail; agreeing types survive) or the body of `when` / `unless`.
% local
% -spec xan_t15_tw_branches(any(), any(), any(), any(), any(), any(), boolean()) -> any().
xan_t15_tw_branches(Xs, Env, Want, Gt, Acc, Tys, All) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true ->
            al_vec([
                true,
                lists:reverse(Acc),
                case (al_truthy(All) andalso
                    (is_list(Tys) andalso Tys =/= []) andalso
                    al_truthy(xan_t15_all_ty(Tys, al_car(Tys)))) of
                    true -> al_car(Tys);
                    false -> case al_truthy(All) of
                        true -> nil;
                        false -> case (is_list(Tys) andalso Tys =/= []) of
                            true -> al_car(Tys);
                            false -> nil
                        end
                    end
                end,
                nil
            ]);
        false ->
            R = xan_t15_tw(
                al_car(Xs),
                Env,
                case (al_truthy(All) orelse al_null(al_cdr(Xs))) of
                    true -> Want;
                    false -> nil
                end,
                Gt
            ),
            case al_null(al_at(R, 0)) of
                true -> R;
                false ->
                    xan_t15_tw_branches(
                        al_cdr(Xs),
                        Env,
                        Want,
                        Gt,
                        al_cons(al_at(R, 1), Acc),
                        al_cons(al_at(R, 2), Tys),
                        All
                    )
            end
    end.

%% cond.
% local
xan_t15_tw_cond(E, Env, Want, Gt) ->
    R = xan_t15_tw_cls(al_cdr(E), Env, Want, Gt, nil),
    case al_null(al_at(R, 0)) of
        true -> R;
        false -> xan_t15_wok(al_cons('cond', al_at(R, 1)), nil)
    end.

%% Loop of xan-t15-tw-cond.
% local
xan_t15_tw_cls(Cls, Env, Want, Gt, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), nil, nil]);
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xan_proper_list_p(Cl)))) of
                true -> xan_t15_tw_cls(al_cdr(Cls), Env, Want, Gt, al_cons(Cl, Acc));
                false ->
                    R = xan_t15_tw_args(Cl, al_cons(nil, xan_t15_last_want(al_cdr(Cl), Want)), Env, Gt, nil, nil),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false -> xan_t15_tw_cls(al_cdr(Cls), Env, Want, Gt, al_cons(al_at(R, 1), Acc))
                    end
            end
    end.

%% Expected types for a clause body: only its last form inherits.
% local
xan_t15_last_want(Xs, Want) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_null(al_cdr(Xs)) of
            true -> [Want];
            false -> al_cons(nil, xan_t15_last_want(al_cdr(Xs), Want))
        end
    end.

%% Bind typed parameters to their types and shadow untyped ones.
% local
xan_t15_param_env(Ps, Env) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false -> case (is_atom(al_car(Ps)) andalso (not al_null(al_car(Ps)))) of
            true -> xan_t15_param_env(al_cdr(Ps), al_put(Env, al_car(Ps), none));
            false -> case (al_pairp(al_car(Ps)) andalso is_atom(al_car(al_car(Ps))) andalso al_pairp(al_cdr(al_car(Ps)))) of
                true -> xan_t15_param_env(al_cdr(Ps), al_put(Env, al_car(al_car(Ps)), al_car(al_cdr(al_car(Ps)))));
                false -> xan_t15_param_env(al_cdr(Ps), Env)
            end
        end
    end.

%% lambda.
% local
xan_t15_tw_lambda(E, Env, Gt) ->
    case (not (al_pairp(al_cdr(E)) andalso al_truthy(xan_proper_list_p(al_car(al_cdr(E)))))) of
        true -> xan_t15_tw_plain(E, Env, Gt);
        false ->
            HasRet = case al_pairp(al_cdr(al_cdr(E))) of
                true ->
                    case al_truthy(xan_arrow_sym_p(al_nth(2, E))) of
                        true ->
                            al_pairp(al_cdr(al_cdr(al_cdr(E))));
                        false -> nil
                    end;
                false -> nil
            end,
            Head = case al_truthy(HasRet) of
                true -> [lambda, al_car(al_cdr(E)), al_nth(2, E), al_nth(3, E)];
                false -> [lambda, al_car(al_cdr(E))]
            end,
            Body = case al_truthy(HasRet) of
                true -> al_cdr(al_cdr(al_cdr(al_cdr(E))));
                false -> al_cdr(al_cdr(E))
            end,
            R = xan_t15_tw_tails(
                Body,
                xan_t15_param_env(al_car(al_cdr(E)), Env),
                case al_truthy(HasRet) of
                    true -> al_nth(3, E);
                    false -> nil
                end,
                Gt,
                nil,
                nil
            ),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t15_wok(xan_append_fast(Head, al_at(R, 1)), nil)
            end
    end.

%% Rewrite one def's contracts and body under its parameter types, the return type being the body's expectation.
xan_t15_tw_def(D, Gt) ->
    case (not (al_truthy(xan_proper_list_p(D)) andalso
        (xan_proper_list_len(D) >= 4) andalso
        al_truthy(xan_proper_list_p(al_nth(2, D))))) of
        true -> xan_t15_wok(D, nil);
        false ->
            Sp = xan_t15_split_tail(al_cdr(al_cdr(al_cdr(D)))),
            Rt = case (al_pairp(al_car(Sp)) andalso al_truthy(xan_arrow_sym_p(al_car(al_car(Sp))))) of
                true -> al_car(al_cdr(al_car(Sp)));
                false -> nil
            end,
            Env = xan_t15_param_env(al_nth(2, D), #{}),
            R = xan_t15_tw_tails(al_cdr(Sp), Env, Rt, Gt, nil, nil),
            case al_null(al_at(R, 0)) of
                true -> R;
                false ->
                    xan_t15_wok(
                        xan_append_fast(
                            [al_car(D), al_car(al_cdr(D)), al_nth(2, D)],
                            xan_append_fast(al_car(Sp), al_at(R, 1))
                        ),
                        nil
                    )
            end
    end.

%% Normalize every annotation of a def; an unresolvable projection becomes a marker the caller rejects.
% local
xan_t15_norm_def(D, Gt) ->
    xan_t15_map_annots(
        D,
        fun(Ty) -> R = xan_t15_norm(Ty, Gt, xan_t15_budget()),
            case al_truthy(al_car(R)) of
                true -> al_cdr(R);
                false -> '__xan_unresolved'
            end end
    ).

%% Finish an emitted def: normalize, reject unresolved projections, rewrite its calls.
% local
xan_t15_finish_def(D, Gt) ->
    Nd = xan_t15_norm_def(D, Gt),
    case (not al_null(xan_t15_find_sym([Nd], "__xan_unresolved"))) of
        true ->
            xan_t15_wbad(
                ("Unmodelled associated type binding: unresolved projection in " ++ format_sexp(al_car(al_cdr(D)))),
                nil
            );
        false -> xan_t15_tw_def(Nd, Gt)
    end.

%% Emit every method of one instance as a monomorphic def.
% local
xan_t15_emit_inst(Inst, Gt, Acc) ->
    Tr = maps:get(al_at(Inst, 0), al_at(Gt, 0), nil),
    xan_t15_emit_methods(al_at(Tr, 3), Tr, Inst, Gt, Acc).

%% Loop of xan-t15-emit-inst over the trait's methods (impl definitions first, then defaults).
% local
xan_t15_emit_methods(Ms, Tr, Inst, Gt, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_vec([true, Acc, nil, nil]);
        false ->
            M = al_car(Ms),
            Own = al_map_get_or(al_at(Inst, 2), al_at(M, 0), nil),
            Bm = xan_t15_bind_assocs(
                maps:keys(al_at(Tr, 2)),
                Inst,
                case (Own =:= nil orelse Own =:= []) of
                    true -> xan_t15_zip_map(al_at(Tr, 1), al_at(Inst, 1), #{});
                    false -> #{}
                end
            ),
            D = xan_t15_subst_def(
                case (Own =:= nil orelse Own =:= []) of
                    true -> al_at(M, 4);
                    false -> Own
                end,
                Bm
            ),
            R = xan_t15_finish_def(
                [al_car(D) | al_cons(xan_t15_impl_name(al_at(Tr, 0), al_at(Inst, 1), al_at(M, 0)), al_cdr(al_cdr(D)))],
                Gt
            ),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t15_emit_methods(al_cdr(Ms), Tr, Inst, Gt, al_cons(al_at(R, 1), Acc))
            end
    end.

%% Map each bare associated type name to the instance's binding.
% local
xan_t15_bind_assocs(As, Inst, Bm) ->
    case (As =:= nil orelse As =:= []) of
        true -> Bm;
        false ->
            xan_t15_bind_assocs(
                al_cdr(As),
                Inst,
                al_put(Bm, al_car(As), al_map_get_or(al_at(Inst, 3), al_car(As), nil))
            )
    end.

%% Emit every instance of one constrained generic.
% local
xan_t15_emit_gen(Gr, Sols, Gt, Acc) ->
    case (Sols =:= nil orelse Sols =:= []) of
        true -> al_vec([true, Acc, nil, nil]);
        false ->
            F = al_at(Gr, 4),
            Tuple = xan_t15_sol_tuple(al_car(Sols), al_at(Gr, 2)),
            Free = xan_t15_free_vars(al_at(Gr, 1), al_at(Gr, 2)),
            Nm = xan_t15_gen_inst_name(al_at(Gr, 0), Tuple),
            D = xan_t15_subst_def(F, al_car(Sols)),
            R = xan_t15_finish_def(
                [al_car(D) | al_cons(case (Free =:= nil orelse Free =:= []) of
                    true -> Nm;
                    false -> al_cons(Nm, xan_t15_syms(Free))
                end, al_cdr(al_cdr(D)))],
                Gt
            ),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t15_emit_gen(Gr, al_cdr(Sols), Gt, al_cons(al_at(R, 1), Acc))
            end
    end.

%% Header variables no constraint binds (they stay ordinary type parameters of every instance).
% local
xan_t15_free_vars(Vars, Cvars) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> nil;
        false -> case al_truthy(member(al_car(Vars), Cvars)) of
            true -> xan_t15_free_vars(al_cdr(Vars), Cvars);
            false -> al_cons(al_car(Vars), xan_t15_free_vars(al_cdr(Vars), Cvars))
        end
    end.

%% True for an impl form of a Wave-T15 trait (either shape).
% local
% -spec xan_t15_t15_impl_p(any(), any()) -> boolean().
xan_t15_t15_impl_p(F, Gt) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case (al_car(F) =:= impl) of
                true ->
                    case al_truthy(xan_proper_list_p(F)) of
                        true ->
                            case (xan_proper_list_len(F) >= 2) of
                                true ->
                                    begin
                                        H = case al_truthy(xan_t15_pimpl_p(F)) of
                                            true -> al_nth(2, F);
                                            false -> al_car(al_cdr(F))
                                        end,
                                        ((is_list(H) andalso H =/= []) andalso
                                            is_atom(al_car(H)) andalso
                                            maps:is_key(string:lowercase(al_str(al_car(H))), al_at(Gt, 0)))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Rewrite one program form for emission: Wave-T15 declarations vanish (their instances are emitted separately),
%% legacy `:where` headers become Wave-T9C shorthand, and every def body is rewritten.
% local
xan_t15_emit_form(F, Gt) ->
    case (not (is_list(F) andalso F =/= [])) of
        true -> xan_t15_wok([F], nil);
        false -> case al_truthy(xan_t15_trait_p(F)) of
            true -> xan_t15_wok(nil, nil);
            false -> case al_truthy(xan_t15_t15_impl_p(F, Gt)) of
                true -> xan_t15_wok(nil, nil);
                false -> case (al_truthy(xan_def_head_p(al_car(F))) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_pairp(al_car(al_cdr(F))) andalso
                    maps:is_key(string:lowercase(al_str(al_car(al_car(al_cdr(F))))), al_at(Gt, 4))) of
                    true -> xan_t15_wok(nil, nil);
                    false -> case (al_truthy(xan_def_head_p(al_car(F))) andalso
                        al_pairp(al_cdr(F)) andalso
                        al_truthy(xan_t15_where_hdr_p(al_car(al_cdr(F))))) of
                        true -> Sw = xan_t15_split_where(al_cdr(al_car(al_cdr(F))), nil),
                        R = xan_t15_tw_def(
                            [al_car(F) | al_cons(xan_t15_to_shorthand(al_car(al_cdr(F)), al_cdr(Sw)), al_cdr(al_cdr(F)))],
                            Gt
                        ),
                        case al_null(al_at(R, 0)) of
                            true -> R;
                            false -> xan_t15_wok([al_at(R, 1)], nil)
                        end;
                        false -> case al_truthy(xan_def_head_p(al_car(F))) of
                            true -> R_1 = xan_t15_tw_def(F, Gt),
                            case al_null(al_at(R_1, 0)) of
                                true -> R_1;
                                false -> xan_t15_wok([al_at(R_1, 1)], nil)
                            end;
                            false -> case (al_truthy(member(al_car(F), [impl, trait])) andalso al_truthy(xan_proper_list_p(F))) of
                                true -> R_2 = xan_t15_tw_members(al_cdr(F), Gt, nil),
                                case al_null(al_at(R_2, 0)) of
                                    true -> R_2;
                                    false -> xan_t15_wok([al_cons(al_car(F), al_at(R_2, 1))], nil)
                                end;
                                false -> xan_t15_wok([F], nil)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Rewrite the defs among legacy impl and trait members.
% local
xan_t15_tw_members(Ms, Gt, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), nil, nil]);
        false -> case (al_pairp(al_car(Ms)) andalso al_truthy(xan_def_head_p(al_car(al_car(Ms))))) of
            true -> R = xan_t15_tw_def(al_car(Ms), Gt),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t15_tw_members(al_cdr(Ms), Gt, al_cons(al_at(R, 1), Acc))
            end;
            false -> xan_t15_tw_members(al_cdr(Ms), Gt, al_cons(al_car(Ms), Acc))
        end
    end.

%% Emit a whole program for one instance universe.
% local
xan_t15_emit_all(Forms, Gt, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_vec([true, lists:reverse(Acc), nil, nil]);
        false ->
            R = xan_t15_emit_form(al_car(Forms), Gt),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t15_emit_all(al_cdr(Forms), Gt, xan_rev_append(al_at(R, 1), Acc))
            end
    end.

%% Emit every Wave-T15 instance method and generic instance.
% local
xan_t15_emit_generated(Gt) ->
    R = xan_t15_emit_insts_of(maps:keys(al_at(Gt, 2)), Gt, nil),
    case al_null(al_at(R, 0)) of
        true -> R;
        false -> xan_t15_emit_gens_of(maps:keys(al_at(Gt, 4)), Gt, al_at(R, 1))
    end.

%% Instances of every trait.
% local
xan_t15_emit_insts_of(Tns, Gt, Acc) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> al_vec([true, Acc, nil, nil]);
        false ->
            R = xan_t15_emit_inst_list(maps:get(al_car(Tns), al_at(Gt, 2), nil), Gt, Acc),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t15_emit_insts_of(al_cdr(Tns), Gt, al_at(R, 1))
            end
    end.

%% Instances of one trait.
% local
xan_t15_emit_inst_list(Is, Gt, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> al_vec([true, Acc, nil, nil]);
        false ->
            R = xan_t15_emit_inst(al_car(Is), Gt, Acc),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t15_emit_inst_list(al_cdr(Is), Gt, al_at(R, 1))
            end
    end.

%% Instances of every generic.
% local
xan_t15_emit_gens_of(Gns, Gt, Acc) ->
    case (Gns =:= nil orelse Gns =:= []) of
        true -> al_vec([true, Acc, nil, nil]);
        false ->
            Gr = maps:get(al_car(Gns), al_at(Gt, 4), nil),
            R = xan_t15_emit_gen(Gr, al_at(Gr, 5), Gt, Acc),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t15_emit_gens_of(al_cdr(Gns), Gt, al_at(R, 1))
            end
    end.

%% Collect every Wave-T15 trait.
% local
xan_t15_collect_traits(Forms, Gt) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, Gt);
        false -> case al_truthy(xan_t15_trait_p(al_car(Forms))) of
            true -> xan_let_ok((g2(xan_t15_add_trait(al_car(Forms), Gt)))(), xan_t15_collect_traits(al_cdr(Forms), g2));
            false -> xan_t15_collect_traits(al_cdr(Forms), Gt)
        end
    end.

%% Legacy single-parameter impl targets: concrete type keys, and `ctor:<head>` for constructor-pattern impls.
% local
xan_t15_collect_legacy(Forms, Gt) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Gt;
        false -> case (al_pairp(al_car(Forms)) andalso
            (al_car(al_car(Forms)) =:= impl) andalso
            al_truthy(xan_proper_list_p(al_car(Forms))) andalso
            (xan_proper_list_len(al_car(Forms)) >= 2) andalso
            (not al_truthy(xan_t15_t15_impl_p(al_car(Forms), Gt)))) of
            true -> F = al_car(Forms),
            Pi = xan_t15_pimpl_p(F),
            H = case al_truthy(Pi) of
                true -> al_nth(2, F);
                false -> al_car(al_cdr(F))
            end,
            case ((is_list(H) andalso H =/= []) andalso is_atom(al_car(H)) andalso al_pairp(al_cdr(H))) of
                true ->
                    Tn = string:lowercase(al_str(al_car(H))),
                    K = case (al_truthy(Pi) andalso al_pairp(al_car(al_cdr(H)))) of
                        true -> ("ctor:" ++ string:lowercase(al_str(al_car(al_car(al_cdr(H))))));
                        false -> xan_t15_tkey(al_car(al_cdr(H)))
                    end,
                    xan_t15_collect_legacy(
                        al_cdr(Forms),
                        xan_t15_gt(
                            al_at(Gt, 0),
                            al_at(Gt, 1),
                            al_at(Gt, 2),
                            al_at(Gt, 3),
                            al_at(Gt, 4),
                            al_put(al_at(Gt, 5), Tn, al_cons(K, al_map_get_or(al_at(Gt, 5), Tn, nil))),
                            al_at(Gt, 6),
                            al_at(Gt, 7)
                        )
                    );
                false -> xan_t15_collect_legacy(al_cdr(Forms), Gt)
            end;
            false -> xan_t15_collect_legacy(al_cdr(Forms), Gt)
        end
    end.

%% Collect every impl of a Wave-T15 trait.
% local
xan_t15_collect_impls(Forms, Gt) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, Gt);
        false -> case al_truthy(xan_t15_t15_impl_p(al_car(Forms), Gt)) of
            true -> xan_let_ok(
                (g2(
                    case al_truthy(xan_t15_pimpl_p(al_car(Forms))) of
                        true -> xan_t15_add_pimpl(al_car(Forms), Gt);
                        false -> xan_t15_add_cimpl(al_car(Forms), Gt)
                    end
                ))(),
                xan_t15_collect_impls(al_cdr(Forms), g2)
            );
            false -> xan_t15_collect_impls(al_cdr(Forms), Gt)
        end
    end.

%% Signatures of plain (unconstrained) defs: `(tvars param-types ret)`.
% local
xan_t15_collect_psigs(Forms, Gt, Sigs) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Sigs;
        false -> case (al_pairp(al_car(Forms)) andalso
            al_truthy(xan_def_head_p(al_car(al_car(Forms)))) andalso
            (xan_proper_list_len(al_car(Forms)) >= 4) andalso
            al_truthy(xan_proper_list_p(al_nth(2, al_car(Forms)))) andalso
            (not al_truthy(xan_t15_gen_p(al_car(al_cdr(al_car(Forms))), Gt)))) of
            true -> F = al_car(Forms),
            Hdr = al_car(al_cdr(F)),
            Nm = case (is_list(Hdr) andalso Hdr =/= []) of
                true -> al_car(Hdr);
                false -> Hdr
            end,
            Sp = xan_t15_split_tail(al_cdr(al_cdr(al_cdr(F)))),
            Rt = case (al_pairp(al_car(Sp)) andalso al_truthy(xan_arrow_sym_p(al_car(al_car(Sp))))) of
                true -> al_car(al_cdr(al_car(Sp)));
                false -> nil
            end,
            xan_t15_collect_psigs(
                al_cdr(Forms),
                Gt,
                case is_atom(Nm) of
                    true ->
                        al_put(Sigs, string:lowercase(al_str(Nm)), [
                    case (is_list(Hdr) andalso Hdr =/= []) of
                        true -> al_car(xan_t15_pre_vars(al_cdr(Hdr), nil, nil));
                        false -> nil
                    end,
                    xan_t15_param_tys(al_nth(2, F), nil),
                    Rt
                ]);
                    false -> Sigs
                end
            );
            false -> xan_t15_collect_psigs(al_cdr(Forms), Gt, Sigs)
        end
    end.

%% Parse every Wave-T15 constrained generic (solutions over the current instance universe).
% local
xan_t15_collect_gens(Forms, Gt, Gens) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, Gens);
        false -> case (al_pairp(al_car(Forms)) andalso
            al_truthy(xan_def_head_p(al_car(al_car(Forms)))) andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            al_pairp(al_car(al_cdr(al_car(Forms)))) andalso
            al_truthy(xan_t15_gen_p(al_car(al_cdr(al_car(Forms))), Gt)) andalso
            al_truthy(begin
                Sw = xan_t15_split_where(al_cdr(al_car(al_cdr(al_car(Forms)))), nil),
                (not (al_pairp(al_cdr(Sw)) andalso
                al_truthy(xan_t15_legacy_only_p(al_cdr(Sw), al_car(xan_t15_pre_vars(al_car(Sw), nil, nil)), Gt)) andalso
                al_truthy(xan_t15_legacy_only_p(
                    al_cdr(xan_t15_pre_vars(al_car(Sw), nil, nil)),
                    al_car(xan_t15_pre_vars(al_car(Sw), nil, nil)),
                    Gt
                )) andalso
                al_null(xan_t15_projs(al_cdr(al_car(Forms)), al_at(Gt, 6), nil))))
            end)) of
            true -> xan_let_ok(
                (gr(xan_t15_parse_gen(al_car(Forms), Gt)))(),
                xan_t15_collect_gens(al_cdr(Forms), Gt, al_put(Gens, al_at(gr, 0), gr))
            );
            false -> xan_t15_collect_gens(al_cdr(Forms), Gt, Gens)
        end
    end.

%% Closed annotation types of plain defs (and all their subterms): the demand that instantiates parameterized impls.
% local
xan_t15_demand(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Forms)) andalso
            al_truthy(xan_def_head_p(al_car(al_car(Forms)))) andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            is_atom(al_car(al_cdr(al_car(Forms)))) andalso
            (xan_proper_list_len(al_car(Forms)) >= 4)) of
            true -> D = al_car(Forms),
            Sp = xan_t15_split_tail(al_cdr(al_cdr(al_cdr(D)))),
            Rt = case (al_pairp(al_car(Sp)) andalso al_truthy(xan_arrow_sym_p(al_car(al_car(Sp))))) of
                true -> [al_car(al_cdr(al_car(Sp)))];
                false -> nil
            end,
            xan_t15_demand(
                al_cdr(Forms),
                xan_t15_subterms(
                    xan_append_fast(
                        xan_t15_param_tys(al_nth(2, D), nil),
                        xan_append_fast(Rt, xan_t15_body_annots(al_cdr(Sp), nil))
                    ),
                    Acc
                )
            );
            false -> xan_t15_demand(al_cdr(Forms), Acc)
        end
    end.

%% Types annotated on let binders and lambda parameters inside body forms.
% local
xan_t15_body_annots(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case (not (al_pairp(al_car(Stk)) andalso al_truthy(xan_proper_list_p(al_car(Stk))))) of
            true -> xan_t15_body_annots(al_cdr(Stk), Acc);
            false -> case (al_car(al_car(Stk)) =:= quote) of
                true -> xan_t15_body_annots(al_cdr(Stk), Acc);
                false -> case (al_truthy(member(al_car(al_car(Stk)), ['let', 'let*'])) andalso al_pairp(al_cdr(al_car(Stk)))) of
                    true -> xan_t15_body_annots(
                        xan_append_fast(al_cdr(al_cdr(al_car(Stk))), al_cdr(Stk)),
                        xan_t15_binder_tys(al_car(al_cdr(al_car(Stk))), Acc)
                    );
                    false -> case ((al_car(al_car(Stk)) =:= lambda) andalso al_pairp(al_cdr(al_car(Stk)))) of
                        true -> xan_t15_body_annots(
                            xan_append_fast(al_cdr(al_cdr(al_car(Stk))), al_cdr(Stk)),
                            xan_append_fast(xan_t15_param_tys(al_car(al_cdr(al_car(Stk))), nil), Acc)
                        );
                        false -> xan_t15_body_annots(xan_append_fast(al_cdr(al_car(Stk)), al_cdr(Stk)), Acc)
                    end
                end
            end
        end
    end.

%% Binder types of a let binding list (initializers are scanned as body forms by the caller only through nesting).
% local
xan_t15_binder_tys(Bs, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Bs)) andalso
            al_pairp(al_car(al_car(Bs))) andalso
            al_pairp(al_cdr(al_car(al_car(Bs))))) of
            true -> xan_t15_binder_tys(al_cdr(Bs), al_cons(al_car(al_cdr(al_car(al_car(Bs)))), Acc));
            false -> xan_t15_binder_tys(al_cdr(Bs), Acc)
        end
    end.

%% Every subterm of a list of types that is a type (symbols and symbol-headed lists), de-duplicated by key.
% local
xan_t15_subterms(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Stk)) andalso
            al_truthy(xan_proper_list_p(al_car(Stk))) andalso
            is_atom(al_car(al_car(Stk)))) of
            true -> xan_t15_subterms(
                xan_append_fast(al_cdr(al_car(Stk)), al_cdr(Stk)),
                xan_t15_add_ty(al_car(Stk), Acc)
            );
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                (not al_truthy(xan_t15_kw_p(al_car(Stk))))) of
                true -> xan_t15_subterms(al_cdr(Stk), xan_t15_add_ty(al_car(Stk), Acc));
                false -> xan_t15_subterms(al_cdr(Stk), Acc)
            end
        end
    end.

%% Add a type to a key-deduplicated list.
% local
xan_t15_add_ty(Ty, Acc) ->
    case al_truthy(xan_t15_ty_member(xan_t15_tkey(Ty), Acc)) of
        true -> Acc;
        false -> al_cons(Ty, Acc)
    end.

%% True when a type with this key is present.
% local
% -spec xan_t15_ty_member(string(), any()) -> boolean().
xan_t15_ty_member(K, Tys) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> nil;
        false -> case (xan_t15_tkey(al_car(Tys)) =:= K) of
            true -> true;
            false -> xan_t15_ty_member(K, al_cdr(Tys))
        end
    end.

%% Candidate tuples of a parameterized impl over the demand: each position ranges over its matching demanded types.
% local
xan_t15_pimpl_cands(Pats, Vars, Dem) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> [nil];
        false ->
            Rest = xan_t15_pimpl_cands(al_cdr(Pats), Vars, Dem),
            Here = xan_t15_pos_cands(al_car(Pats), Vars, Dem, nil),
            xan_t15_cross(Here, Rest, nil)
    end.

%% Demanded types matching one pattern position.
% local
xan_t15_pos_cands(P, Vars, Dem, Acc) ->
    case (Dem =:= nil orelse Dem =:= []) of
        true -> Acc;
        false -> case al_truthy(al_car(xan_t15_match(P, al_car(Dem), Vars, #{}, #{}))) of
            true -> xan_t15_pos_cands(P, Vars, al_cdr(Dem), al_cons(al_car(Dem), Acc));
            false -> xan_t15_pos_cands(P, Vars, al_cdr(Dem), Acc)
        end
    end.

%% Cartesian product step, capped.
% local
xan_t15_cross(Xs, Rest, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (xan_proper_list_len(Acc) > 256)) of
        true -> Acc;
        false -> xan_t15_cross(al_cdr(Xs), Rest, xan_append_fast(xan_t15_cons_each(al_car(Xs), Rest, nil), Acc))
    end.

%% Prefix one element onto each tuple.
% local
xan_t15_cons_each(X, Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false -> xan_t15_cons_each(X, al_cdr(Ts), al_cons(al_cons(X, al_car(Ts)), Acc))
    end.

%% Add an instance unless its tuple is already present.
% local
xan_t15_add_inst(Inst, Gt) ->
    case ((Inst =:= nil orelse Inst =:= []) orelse
        (not al_null(xan_t15_find_inst(al_at(Inst, 0), al_at(Inst, 1), Gt)))) of
        true -> Gt;
        false ->
            xan_t15_gt(
                al_at(Gt, 0),
                al_at(Gt, 1),
                al_put(al_at(Gt, 2), al_at(Inst, 0), xan_append_fast(al_map_get_or(al_at(Gt, 2), al_at(Inst, 0), nil), [Inst])),
                al_at(Gt, 3),
                al_at(Gt, 4),
                al_at(Gt, 5),
                al_at(Gt, 6),
                al_at(Gt, 7)
            )
    end.

%% Instantiate every parameterized impl at every demanded tuple its patterns and bounds accept.
% local
xan_t15_instantiate(Tns, Dem, Gt) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> Gt;
        false ->
            xan_t15_instantiate(
                al_cdr(Tns),
                Dem,
                xan_t15_inst_pimpls(maps:get(al_car(Tns), al_at(Gt, 3), nil), Dem, Gt)
            )
    end.

%% Loop of xan-t15-instantiate over one trait's parameterized impls.
% local
xan_t15_inst_pimpls(Pis, Dem, Gt) ->
    case (Pis =:= nil orelse Pis =:= []) of
        true -> Gt;
        false ->
            xan_t15_inst_pimpls(
                al_cdr(Pis),
                Dem,
                xan_t15_inst_tuples(
                    al_at(al_car(Pis), 0),
                    al_car(Pis),
                    xan_t15_pimpl_cands(al_at(al_car(Pis), 2), xan_t15_map_car(al_at(al_car(Pis), 1)), Dem),
                    Gt
                )
            )
    end.

%% Add the instances of one parameterized impl at candidate tuples.
% local
% -spec xan_t15_inst_tuples(string(), any(), any(), any()) -> any().
xan_t15_inst_tuples(Tn, Pi, Tuples, Gt) ->
    case (Tuples =:= nil orelse Tuples =:= []) of
        true -> Gt;
        false ->
            xan_t15_inst_tuples(
                Tn,
                Pi,
                al_cdr(Tuples),
                xan_t15_add_inst(xan_t15_pimpl_try(Pi, al_car(Tuples), Gt), Gt)
            )
    end.

%% A missing instance request served by a parameterized impl, or nil.
% local
xan_t15_serve_need(Need, Gt) ->
    xan_t15_serve_loop(al_map_get_or(al_at(Gt, 3), al_car(Need), nil), al_cdr(Need), Gt).

%% Loop of xan-t15-serve-need.
% local
xan_t15_serve_loop(Pis, Tuple, Gt) ->
    case (Pis =:= nil orelse Pis =:= []) of
        true -> nil;
        false -> I = xan_t15_pimpl_try(al_car(Pis), Tuple, Gt),
        case (I =:= nil orelse I =:= []) of
            true -> xan_t15_serve_loop(al_cdr(Pis), Tuple, Gt);
            false -> I
        end
    end.

%% Every parameterized impl has at least one checked instance (design 6.1 per-target rule).
% local
xan_t15_chk_pimpl_used(Tns, Gt) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> [true];
        false -> Bad = xan_t15_unused_pimpl(
            maps:get(al_car(Tns), al_at(Gt, 3), nil),
            al_map_get_or(al_at(Gt, 2), al_car(Tns), nil)
        ),
        case (Bad =:= nil orelse Bad =:= []) of
            true -> xan_t15_chk_pimpl_used(al_cdr(Tns), Gt);
            false -> al_cons(nil, ("Verification target impl of " ++ al_car(Tns) ++ " for (" ++ xan_t15_tuple_text(al_at(Bad, 2)) ++ ") has zero checked instances"))
        end
    end.

%% A trait whose default methods no instance ever instantiates is a target with zero checked instances.
% local
xan_t15_chk_default_used(Tns, Gt) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> [true];
        false -> case (not al_null(xan_t15_unused_default(
            al_at(maps:get(al_car(Tns), al_at(Gt, 0), nil), 3),
            al_map_get_or(al_at(Gt, 2), al_car(Tns), nil)
        ))) of
            true -> al_cons(nil, ("Verification target default method " ++ xan_t15_unused_default(
    al_at(maps:get(al_car(Tns), al_at(Gt, 0), nil), 3),
    al_map_get_or(al_at(Gt, 2), al_car(Tns), nil)
) ++ " of trait " ++ al_car(Tns) ++ " has zero checked instances (every instance overrides it)"));
            false -> xan_t15_chk_default_used(al_cdr(Tns), Gt)
        end
    end.

%% True when some method carries a default body.
% local
% -spec xan_t15_has_default(any()) -> boolean().
xan_t15_has_default(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case (not al_null(al_at(al_car(Ms), 4))) of
            true -> true;
            false -> xan_t15_has_default(al_cdr(Ms))
        end
    end.

%% First default method that no instance inherits (each instance overrides it, or there is none), or nil.
% local
xan_t15_unused_default(Ms, Is) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case ((not al_null(al_at(al_car(Ms), 4))) andalso
            (not al_truthy(xan_t15_inherits_p(al_at(al_car(Ms), 0), Is)))) of
            true -> al_at(al_car(Ms), 0);
            false -> xan_t15_unused_default(al_cdr(Ms), Is)
        end
    end.

%% True when some instance does not override method `m`.
% local
% -spec xan_t15_inherits_p(string(), any()) -> boolean().
xan_t15_inherits_p(M, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case (not maps:is_key(M, al_at(al_car(Is), 2))) of
            true -> true;
            false -> xan_t15_inherits_p(M, al_cdr(Is))
        end
    end.

%% First parameterized impl no instance came from.
% local
xan_t15_unused_pimpl(Pis, Is) ->
    case (Pis =:= nil orelse Pis =:= []) of
        true -> nil;
        false -> case al_truthy(xan_t15_some_inst_of(al_car(Pis), Is)) of
            true -> xan_t15_unused_pimpl(al_cdr(Pis), Is);
            false -> al_car(Pis)
        end
    end.

%% True when some parameterized-impl instance matches this impl's patterns.
% local
% -spec xan_t15_some_inst_of(any(), any()) -> boolean().
xan_t15_some_inst_of(Pi, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case ((al_at(al_car(Is), 4) =:= param) andalso
            al_truthy(al_car(xan_t15_match_list(al_at(Pi, 2), al_at(al_car(Is), 1), xan_t15_map_car(al_at(Pi, 1)), #{}, #{})))) of
            true -> true;
            false -> xan_t15_some_inst_of(Pi, al_cdr(Is))
        end
    end.

%% One emission round over the current universe; a missing instance a parameterized impl can supply triggers
%% another round (bounded).
% local
% -spec xan_t15_rounds(any(), any(), integer()) -> any().
xan_t15_rounds(Forms, Gt, N) ->
    xan_let_ok(
        (a__o(xan_t15_chk_overlap(maps:keys(al_at(Gt, 0)), Gt)))(a__i(xan_t15_chk_all_insts(maps:keys(al_at(Gt, 2)), Gt)), gens(xan_t15_collect_gens(Forms, Gt, #{})), a__a(
            case (N =:= 0) of
                true -> xat9_audit_t15_gens(Forms, gens);
                false -> [true]
            end
        )),
        begin
            Gt2 = xan_t15_gt(
                al_at(Gt, 0),
                al_at(Gt, 1),
                al_at(Gt, 2),
                al_at(Gt, 3),
                gens,
                al_at(Gt, 5),
                al_at(Gt, 6),
                al_at(Gt, 7)
            ),
            R = xan_t15_emit_all(Forms, Gt2, nil),
            G = case al_truthy(al_at(R, 0)) of
                true -> xan_t15_emit_generated(Gt2);
                false -> R
            end,
            case (al_truthy(al_at(R, 0)) andalso al_truthy(al_at(G, 0))) of
                true -> xan_let_ok(
                    (a__u(xan_t15_chk_pimpl_used(maps:keys(al_at(Gt, 3)), Gt2)))(a__d(xan_t15_chk_default_used(maps:keys(al_at(Gt, 0)), Gt2))),
                    al_cons(true, xan_append_fast(al_at(R, 1), lists:reverse(al_at(G, 1))))
                );
                false -> case ((not al_null(al_at(G, 3))) andalso
                    (N < 8) andalso
                    (not al_null(xan_t15_serve_need(al_at(G, 3), Gt)))) of
                    true -> xan_t15_rounds(Forms, xan_t15_add_inst(xan_t15_serve_need(al_at(G, 3), Gt), Gt), al_wrap((N + 1)));
                    false -> al_cons(nil, al_at(G, 1))
                end
            end
        end
    ).

%% Per-instance checks over every trait.
% local
xan_t15_chk_all_insts(Tns, Gt) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> [true];
        false ->
            xan_let_ok(
                (a__c(xan_t15_chk_insts(maps:get(al_car(Tns), al_at(Gt, 2), nil), Gt)))(),
                xan_t15_chk_all_insts(al_cdr(Tns), Gt)
            )
    end.

%% Lowercased names of top-level type aliases (`(type Name T)` and generic `(type (Name a) T)`).
xan_t15_alias_names(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Forms)) andalso
            (al_car(al_car(Forms)) =:= type) andalso
            al_pairp(al_cdr(al_car(Forms)))) of
            true -> H = case al_pairp(al_car(al_cdr(al_car(Forms)))) of
                true -> al_car(al_car(al_cdr(al_car(Forms))));
                false -> al_car(al_cdr(al_car(Forms)))
            end,
            xan_t15_alias_names(
                al_cdr(Forms),
                case (is_atom(H) andalso (not (H =:= nil orelse H =:= []))) of
                    true -> al_put(Acc, string:lowercase(al_str(H)), true);
                    false -> Acc
                end
            );
            false -> xan_t15_alias_names(al_cdr(Forms), Acc)
        end
    end.

%% Lowercased names of every declared trait (Wave-T15 and legacy).
xan_t15_trait_names(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Forms)) andalso
            (al_car(al_car(Forms)) =:= trait) andalso
            al_pairp(al_cdr(al_car(Forms)))) of
            true -> H = case al_pairp(al_car(al_cdr(al_car(Forms)))) of
                true -> al_car(al_car(al_cdr(al_car(Forms))));
                false -> al_car(al_cdr(al_car(Forms)))
            end,
            xan_t15_trait_names(
                al_cdr(Forms),
                case (is_atom(H) andalso (not (H =:= nil orelse H =:= []))) of
                    true -> al_put(Acc, string:lowercase(al_str(H)), true);
                    false -> Acc
                end
            );
            false -> xan_t15_trait_names(al_cdr(Forms), Acc)
        end
    end.

%% True when a type expression mentions a type alias name.
% -spec xan_t15_mentions_alias_p(any(), any()) -> boolean().
xan_t15_mentions_alias_p(Ty, Aliases) ->
    case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> maps:is_key(string:lowercase(al_str(Ty)), Aliases);
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> case xan_t15_mentions_alias_p(al_car(Ty), Aliases) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xan_t15_mentions_alias_p(al_cdr(Ty), Aliases)
            end;
            false -> nil
        end
    end.

%% Impl targets naming a type alias fail closed: coherence and instance matching compare spelled types, so an
%% alias could hide an overlap.
xan_t15_alias_targets(Forms, Aliases, Tnames) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [true];
        false -> case (al_pairp(al_car(Forms)) andalso
            (al_car(al_car(Forms)) =:= impl) andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            al_pairp(al_car(al_cdr(al_car(Forms))))) of
            true -> F = al_car(Forms),
            Concrete = (is_atom(al_car(al_car(al_cdr(F)))) andalso
                maps:is_key(string:lowercase(al_str(al_car(al_car(al_cdr(F))))), Tnames)),
            App = case al_truthy(Concrete) of
                true -> al_car(al_cdr(F));
                false -> case al_pairp(al_cdr(al_cdr(F))) of
                    true -> al_nth(2, F);
                    false -> nil
                end
            end,
            case ((is_list(App) andalso App =/= []) andalso
                al_truthy(xan_t15_mentions_alias_p(al_cdr(App), Aliases))) of
                true -> al_cons(nil, ("Unmodelled trait: impl target " ++ format_sexp(App) ++ " names a type alias; write the aliased type (coherence is checked on spelled types)"));
                false -> xan_t15_alias_targets(al_cdr(Forms), Aliases, Tnames)
            end;
            false -> xan_t15_alias_targets(al_cdr(Forms), Aliases, Tnames)
        end
    end.

%% Wave-T15 trait pass: collect traits and impls, build the instance universe, monomorphize every method and
%% constrained generic, and rewrite every call site; programs without Wave-T15 trait forms pass through untouched.
xan_t15_traits(Forms) ->
    case (not al_truthy(xan_t15_traits_present_p(Forms))) of
        true -> al_cons(true, Forms);
        false ->
            xan_let_ok(
                (a__a(xan_t15_alias_targets(Forms, xan_t15_alias_names(Forms, #{}), xan_t15_trait_names(Forms, #{}))))(g1(xan_t15_collect_traits(Forms, xan_t15_gt(#{}, #{}, #{}, #{}, #{}, #{}, #{}, #{})))),
                begin
                    G2 = xan_t15_collect_legacy(Forms, g1),
                    xan_let_ok(
                        (g3(xan_t15_collect_impls(Forms, G2)))(),
                        begin
                            G4 = xan_t15_gt(
                                al_at(g3, 0),
                                al_at(g3, 1),
                                al_at(g3, 2),
                                al_at(g3, 3),
                                al_at(g3, 4),
                                al_at(g3, 5),
                                al_at(g3, 6),
                                xan_t15_collect_psigs(Forms, g3, #{})
                            ),
                            G5 = xan_t15_instantiate(maps:keys(al_at(G4, 3)), xan_t15_demand(Forms, nil), G4),
                            xan_t15_rounds(Forms, G5, 0)
                        end
                    )
                end
            )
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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

