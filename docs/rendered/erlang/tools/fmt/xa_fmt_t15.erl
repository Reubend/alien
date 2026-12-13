% [Alien pure view (erlang) | 24 fns, 0 structs | 4 effectful]
-module(alien_mod).
-export([xaf_t15_record_head_p/1, xaf_t15_kw_sym_p/1, xaf_t15_assoc_entry_p/1, xaf_t15_assoc_member_name/1, xaf_t15_pimpl_hdr_p/2, xaf_t15_no_fold_trait_impl_p/3, xaf_t15_flags_no_fold/1, xaf_t15_xform_record_type/5, xaf_t15_split_where/2, xaf_t15_xform_where_hdr/2, xaf_t15_emit_record/6, xaf_t15_emit_where_hdr/3, xaf_run_wave_t15_self_tests/0]).

%% True when `hn` names a structural record type head (`record` or `!record`).
% -spec xaf_t15_record_head_p(any()) -> boolean().
xaf_t15_record_head_p(Hn) ->
    ((Hn =:= "record") orelse (Hn =:= "!record")).

%% True when `s` is a keyword symbol name (`:foo`, length >= 2).
% -spec xaf_t15_kw_sym_p(any()) -> boolean().
xaf_t15_kw_sym_p(S) ->
    (is_list(S) andalso (al_len(S) > 1) andalso (al_at(S, 0) =:= 58)).

%% True when `nd` is an associated type entry `(:type Name ...)` inside a `trait` or `impl`.
% -spec xaf_t15_assoc_entry_p(any()) -> boolean().
xaf_t15_assoc_entry_p(Nd) ->
    ((al_at(Nd, 0) =:= list) andalso
        al_pairp(al_at(Nd, 1)) andalso
        (xaf_sym_low(xaf_item_node(al_car(al_at(Nd, 1)))) =:= ":type")).

%% Lowercase associated type member name declared by `(:type Name ...)`, or nil.
xaf_t15_assoc_member_name(Nd) ->
    case (al_truthy(xaf_t15_assoc_entry_p(Nd)) andalso al_pairp(al_cdr(al_at(Nd, 1)))) of
        true -> xaf_sym_low(xaf_item_node(al_car(al_cdr(al_at(Nd, 1)))));
        false -> nil
    end.

%% Collect bare lowercase type variable names from a list of symbol items into a map.
% local
xaf_t15_bare_tyvar_set(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false -> case al_truthy(xaf_impl_tyvar_sym_p(xaf_item_node(al_car(Items)))) of
            true -> xaf_t15_bare_tyvar_set(al_cdr(Items), al_put(Acc, xaf_sym_low(xaf_item_node(al_car(Items))), true));
            false -> nil
        end
    end.

%% True when any CST node under `nd` mentions a symbol present in `vset`.
% local
% -spec xaf_t15_node_uses_var_p(any(), any()) -> boolean().
xaf_t15_node_uses_var_p(Nd, Vset) ->
    case al_truthy(xaf_is_sym_node(Nd)) of
        true -> maps:is_key(al_at(Nd, 2), Vset);
        false -> case (al_at(Nd, 0) =:= list) of
            true -> xaf_any_p(al_at(Nd, 1), fun(It) -> xaf_t15_node_uses_var_p(xaf_item_node(It), Vset) end);
            false -> nil
        end
    end.

%% Shared parameterized-impl header predicate (Section 2.2): `a1` must be a list whose head is neither a
%% defun head nor a keyword (`:type`), and `a0` must be a constraint list `((a T) ...)` / `(a)` or bare
%% tyvar list `(a b ...)` whose variables appear in an N-ary trait target `a1`.
% -spec xaf_t15_pimpl_hdr_p(list(), list()) -> boolean().
xaf_t15_pimpl_hdr_p(A0, A1) ->
    case (al_at(A1, 0) =:= list) of
        true ->
            case al_pairp(al_at(A1, 1)) of
                true ->
                    case al_pairp(al_cdr(al_at(A1, 1))) of
                        true ->
                            begin
                                H1 = xaf_sym_low(xaf_item_node(al_car(al_at(A1, 1)))),
                                case (not (H1 =:= nil orelse H1 =:= [])) of
                                    true ->
                                        case (not al_truthy(xaf_defun_head_p(H1))) of
                                            true ->
                                                case (not al_truthy(xaf_t15_kw_sym_p(H1))) of
                                                    true ->
                                                        case xaf_t18b_impl_prefix_p(A0) of
                                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                            _ ->
                                                                case xaf_impl_cons_shape_p(A0) of
                                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                    _ ->
                                                                        case (al_at(A0, 0) =:= list) of
                                                                            true ->
                                                                                case al_pairp(al_at(A0, 1)) of
                                                                                    true ->
                                                                                        case al_pairp(al_cdr(al_at(A0, 1))) of
                                                                                            true ->
                                                                                                begin
                                                                                                    Vset = xaf_t15_bare_tyvar_set(al_at(A0, 1), #{}),
                                                                                                    case (not (Vset =:= nil orelse Vset =:= [])) of
                                                                                                        true ->
                                                                                                            xaf_any_p(al_cdr(al_at(A1, 1)), fun(It) -> xaf_t15_node_uses_var_p(xaf_item_node(It), Vset) end);
                                                                                                        false -> nil
                                                                                                    end
                                                                                                end;
                                                                                            false -> nil
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end
                                                                end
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
    end.

%% True when a trait or impl form is N-ary (>= 2 type arguments) or carries `:type` associated-type entries,
%% preventing macro folding inside its members while preserving Wave-T11 unary folding behavior.
% -spec xaf_t15_no_fold_trait_impl_p(string(), list(list()), list(list())) -> boolean().
xaf_t15_no_fold_trait_impl_p(Hn, Hdr, Members) ->
    case xaf_any_p(Members, fun(It) -> xaf_t15_assoc_entry_p(xaf_item_node(It)) end) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                AppIt = case ((Hn =:= "impl") andalso al_pairp(al_cdr(Hdr))) of
                    true -> al_car(al_cdr(Hdr));
                    false -> al_car(Hdr)
                end,
                AppNd = xaf_item_node(AppIt),
                ((al_at(AppNd, 0) =:= list) andalso (xaf_list_len(al_at(AppNd, 1)) >= 3))
            end
    end.

%% Return a copy of `flags` with macro folding (slots 4 and 5) disabled for protected Wave-T15 trait/impl bodies.
% -spec xaf_t15_flags_no_fold(list()) -> list().
xaf_t15_flags_no_fold(Flags) ->
    al_vec([al_at(Flags, 0), al_at(Flags, 1), al_at(Flags, 2), al_at(Flags, 3), nil, nil]).

%% Construct a rebuilt record type CST list node tagged `'type-rec` so the emitter formats it with record layout.
% local
xaf_t15_mk_rec_node(Items, Trail) ->
    al_vec([list, Items, Trail, -1, -1, -1, 'type-rec']).

%% Construct a rebuilt generic header CST list node tagged `'t15-where-hdr` so the emitter wraps `:where` clauses.
% local
xaf_t15_mk_where_hdr_node(Items, Trail) ->
    al_vec([list, Items, Trail, -1, -1, -1, 't15-where-hdr']).

%% Transform one field entry `(:k T)` or `(:k :opt T)` inside a `(record ...)` type node.
% local
xaf_t15_xform_rec_field(It, Bound, Flags) ->
    Nd = xaf_item_node(It),
    case (not (al_at(Nd, 0) =:= list)) of
        true -> {values, nil, It};
        false ->
            Xs = al_at(Nd, 1),
            case ((xaf_list_len(Xs) =:= 2) andalso
                al_truthy(xaf_t15_kw_sym_p(xaf_sym_low(xaf_item_node(al_car(Xs)))))) of
                true -> {values, Chg, Ty2} = xaf_xform_type_node(xaf_item_node(al_car(al_cdr(Xs))), Bound, Flags),
                case al_truthy(Chg) of
                    true ->
                        {values, true, xaf_item_with_node(
    It,
    xaf_mk_list_node([al_car(Xs), xaf_item_with_node(al_car(al_cdr(Xs)), Ty2)], al_at(Nd, 2))
)};
                    false -> {values, nil, It}
                end;
                false -> case ((xaf_list_len(Xs) =:= 3) andalso
                    al_truthy(xaf_t15_kw_sym_p(xaf_sym_low(xaf_item_node(al_car(Xs))))) andalso
                    (xaf_sym_low(xaf_item_node(al_car(al_cdr(Xs)))) =:= ":opt")) of
                    true -> {values, Chg_1, Ty2_1} = xaf_xform_type_node(xaf_item_node(al_nth(2, Xs)), Bound, Flags),
                    case al_truthy(Chg_1) of
                        true ->
                            {values, true, xaf_item_with_node(
    It,
    xaf_mk_list_node(
        [al_car(Xs), al_car(al_cdr(Xs)), xaf_item_with_node(al_nth(2, Xs), Ty2_1)],
        al_at(Nd, 2)
    )
)};
                        false -> {values, nil, It}
                    end;
                    false -> {values, nil, It}
                end
            end
    end.

%% Transform every field entry of a `(record ...)` or `(!record ...)` argument list.
% local
xaf_t15_xform_rec_args(Args, Bound, Flags, Acc, AnyChg) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> {values, AnyChg, lists:reverse(Acc)};
        false ->
            {values, Chg, It2} = xaf_t15_xform_rec_field(al_car(Args), Bound, Flags),
            xaf_t15_xform_rec_args(
                al_cdr(Args),
                Bound,
                Flags,
                al_cons(It2, Acc),
                case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
            )
    end.

%% Transform a `(record ...)` or `(!record ...)` type node, wrapping multi-field forms that exceed 88 columns.
xaf_t15_xform_record_type(Nd, Items, Bound, Flags, Src) ->
    HdIt = al_car(Items),
    Args = al_cdr(Items),
    {values, Chg, Args2} = xaf_t15_xform_rec_args(Args, Bound, Flags, nil, nil),
    NewArgs = case al_truthy(Chg) of
        true -> Args2;
        false -> Args
    end,
    WrapP = case (not al_truthy(Chg)) of
        true ->
            case (is_list(Args) andalso Args =/= []) of
                true ->
                    case al_pairp(al_cdr(Args)) of true -> xaf_node_over_col_p(Nd, Src, 88); false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    case (al_truthy(Chg) orelse al_truthy(WrapP)) of
        true -> {values, true, xaf_t15_mk_rec_node(al_cons(HdIt, NewArgs), al_at(Nd, 2))};
        false -> {values, nil, Nd}
    end.

%% Split a generic header item list at `:where`, returning `(values before where-it constraints)`.
xaf_t15_split_where(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, lists:reverse(Acc), nil, nil};
        false -> case (xaf_sym_low(xaf_item_node(al_car(Items))) =:= ":where") of
            true -> {values, lists:reverse(Acc), al_car(Items), al_cdr(Items)};
            false -> xaf_t15_split_where(al_cdr(Items), al_cons(al_car(Items), Acc))
        end
    end.

%% Tag a generic `def` header containing `:where` when its single-line span exceeds 80 columns so `:where` wraps.
xaf_t15_xform_where_hdr(HdrNd, Bound) ->
    case (not ((al_at(HdrNd, 0) =:= list) andalso al_pairp(al_at(HdrNd, 1)))) of
        true -> {values, nil, HdrNd};
        false ->
            {values, Pre, WIt, Ctrs} = xaf_t15_split_where(al_at(HdrNd, 1), nil),
            case ((is_list(Pre) andalso Pre =/= []) andalso
                (not (WIt =:= nil orelse WIt =:= [])) andalso
                (is_list(Ctrs) andalso Ctrs =/= []) andalso
                (al_truthy(xaf_node_over_col_p(HdrNd, maps:get("__xaf_src__", Bound, nil), 80)) orelse
                    al_truthy(xaf_t18b_trait_hdr_change_p(Ctrs, Bound)))) of
                true -> {values, true, xaf_t15_mk_where_hdr_node(al_at(HdrNd, 1), al_at(HdrNd, 2))};
                false -> {values, nil, HdrNd}
            end
    end.

%% Emit record field lines at `fcol`, keeping `&open` and an optional row variable `r` together on the final line.
% local
xaf_t15_emit_rec_lines(Src, Args, Fcol, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> string_join(lists:reverse(Acc), "\n");
        false ->
            It = al_car(Args),
            Rem = al_cdr(Args),
            Hn = xaf_sym_low(xaf_item_node(It)),
            case ((Hn =:= "&open") andalso
                (is_list(Rem) andalso Rem =/= []) andalso
                al_null(al_cdr(Rem)) andalso
                (al_len(xaf_item_eol(It)) =:= 0) andalso
                al_null(xaf_item_triv(al_car(Rem)))) of
                true ->
                    Tr = xaf_emit_triv(xaf_item_triv(It), Fcol, nil),
                    AS = xaf_emit_item_body(Src, It, Fcol),
                    RS = xaf_emit_item_body(Src, al_car(Rem), al_wrap((Fcol + al_wrap((al_len(AS) + 1))))),
                    xaf_t15_emit_rec_lines(Src, nil, Fcol, al_cons((Tr ++ xaf_spaces(Fcol) ++ AS ++ " " ++ RS), Acc));
                false ->
                    Tr_1 = xaf_emit_triv(xaf_item_triv(It), Fcol, nil),
                    Bs = xaf_emit_item_body(Src, It, Fcol),
                    xaf_t15_emit_rec_lines(Src, Rem, Fcol, al_cons((Tr_1 ++ xaf_spaces(Fcol) ++ Bs), Acc))
            end
    end.

%% Pretty-print a `(record ...)` or `(!record ...)` node inline when <= 88 columns, else one field per line.
xaf_t15_emit_record(Src, Nd, HdS, Args, Trail, Col) ->
    Inl = case ((Trail =:= nil orelse Trail =:= []) andalso (not al_truthy(xaf_has_nl(HdS)))) of
        true -> xaf_try_emit_inline_args(Src, Args, ((Col + 1) + al_len(HdS)), 87, nil);
        false -> nil
    end,
    case ((not (Inl =:= nil orelse Inl =:= [])) andalso
        ((((Col + 2) + al_len(HdS)) + al_len(Inl)) =< 88)) of
        true -> ("(" ++ HdS ++ Inl ++ ")");
        false -> case (Args =:= nil orelse Args =:= []) of
            true -> xaf_emit_close(("(" ++ HdS), Trail, al_wrap((Col + 2)));
            false -> xaf_emit_close(
                ("(" ++ HdS ++ "\n" ++ xaf_t15_emit_rec_lines(Src, Args, al_wrap((Col + 2)), nil)),
                Trail,
                al_wrap((Col + 2))
            )
        end
    end.

%% Emit `:where` constraints one per line aligned at `ccol`.
% local
xaf_t15_emit_where_ctrs(Src, Ctrs, Ccol, Acc) ->
    case (Ctrs =:= nil orelse Ctrs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            It = al_car(Ctrs),
            Tr = xaf_emit_triv(xaf_item_triv(It), Ccol, nil),
            Bs = xaf_t18b_emit_trait_hdr_item(Src, It, Ccol),
            xaf_t15_emit_where_ctrs(
                Src,
                al_cdr(Ctrs),
                Ccol,
                al_cons(("\n" ++ Tr ++ xaf_spaces(Ccol) ++ Bs), Acc)
            )
    end.

%% Pretty-print a generic `def` header `(name tp ... :where c1 c2 ...)` inline when <= 80 cols, else one
%% constraint per line aligned under the first constraint.
xaf_t15_emit_where_hdr(Src, Nd, Col) ->
    Items = al_at(Nd, 1),
    Trail = al_at(Nd, 2),
    Flat = xaf_t18b_flat_effect_header(Src, Nd, Col),
    Inl = case (Trail =:= nil orelse Trail =:= []) of
        true -> xaf_try_emit_inline_args(Src, Items, al_wrap((Col + 1)), 80, nil);
        false -> nil
    end,
    case ((not (Flat =:= nil orelse Flat =:= [])) andalso (al_wrap((Col + al_len(Flat))) =< 80)) of
        true -> Flat;
        false -> case ((not (Inl =:= nil orelse Inl =:= [])) andalso (((Col + 1) + al_len(Inl)) =< 80)) of
            true -> ("(" ++ al_sub(Inl, 1, al_len(Inl)) ++ ")");
            false -> {values, Pre, WIt, Ctrs} = xaf_t15_split_where(Items, nil),
            PreInl = case (Pre =:= nil orelse Pre =:= []) of
                true -> nil;
                false -> xaf_try_emit_inline_args(Src, Pre, al_wrap((Col + 1)), -1, nil)
            end,
            PreS = case (Pre =:= nil orelse Pre =:= []) of
                true -> "";
                false -> case ((not (PreInl =:= nil orelse PreInl =:= [])) andalso (al_len(PreInl) > 0)) of
                    true -> al_sub(PreInl, 1, al_len(PreInl));
                    false -> xaf_emit_lines_loop(Src, Pre, al_wrap((Col + 2)), nil)
                end
            end,
            WS = xaf_emit_item_body(Src, WIt, al_wrap((Col + 2))),
            C0 = al_car(Ctrs),
            OnSameCol = (((Col + 3) + al_len(PreS)) + al_len(WS)),
            C0Same = case ((not (PreInl =:= nil orelse PreInl =:= [])) andalso
                al_null(xaf_item_triv(WIt)) andalso
                al_null(xaf_item_triv(C0)) andalso
                (al_len(xaf_item_eol(WIt)) =:= 0)) of
                true -> xaf_t18b_emit_trait_hdr_item(Src, C0, OnSameCol);
                false -> nil
            end,
            SameOk = ((not (C0Same =:= nil orelse C0Same =:= [])) andalso
                (not al_truthy(xaf_has_nl(C0Same))) andalso
                (al_wrap((OnSameCol + al_len(C0Same))) =< 80)),
            case al_truthy(SameOk) of
                true ->
                    RestS = xaf_t15_emit_where_ctrs(Src, al_cdr(Ctrs), OnSameCol, nil),
                    xaf_emit_close(("(" ++ PreS ++ " " ++ WS ++ " " ++ C0Same ++ RestS), Trail, OnSameCol);
                false ->
                    Wcol = al_wrap((Col + 2)),
                    OpenP = case ((PreInl =:= nil orelse PreInl =:= []) andalso (not (Pre =:= nil orelse Pre =:= []))) of
                        true -> "(\n";
                        false -> "("
                    end,
                    Wtr = xaf_emit_triv(xaf_item_triv(WIt), Wcol, nil),
                    case ((al_len(xaf_item_eol(WIt)) > 0) orelse (not al_null(xaf_item_triv(C0)))) of
                        true ->
                            Ccol = al_wrap((Wcol + 2)),
                            AllS = xaf_t15_emit_where_ctrs(Src, Ctrs, Ccol, nil),
                            xaf_emit_close((OpenP ++ PreS ++ "\n" ++ Wtr ++ xaf_spaces(Wcol) ++ WS ++ AllS), Trail, Ccol);
                        false ->
                            Ccol_1 = al_wrap((Wcol + al_wrap((al_len(WS) + 1)))),
                            C0S = xaf_t18b_emit_trait_hdr_item(Src, C0, Ccol_1),
                            RestS_1 = xaf_t15_emit_where_ctrs(Src, al_cdr(Ctrs), Ccol_1, nil),
                            xaf_emit_close(
                                (OpenP ++ PreS ++ "\n" ++ Wtr ++ xaf_spaces(Wcol) ++ WS ++ " " ++ C0S ++ RestS_1),
                                Trail,
                                Ccol_1
                            )
                    end
            end
        end
    end.

%% Self-test part 1: multi-parameter traits, N-ary concrete and parameterized impls, `(def- ...)` concrete impl,
%% and `:where` constraints (both short inline and long wrapped) stay clean and idempotent.
% local
% !caps: (!io !fs !exec)
xaf_st_t15_traits() ->
    All = al_vec([true, true, true, true, nil, nil]),
    AllFold = al_vec([true, true, true, true, true, nil]),
    xaf_all_pass(
        xaf_st_unchanged(
            "t15-mp-trait-impl-where-inline",
            ("(trait (Convert a b)\n" ++ "  (convert ((x a)) -> b))\n" ++ "(impl (Convert i64 str)\n" ++ "  (def convert ((x i64)) -> str (number-to-string x)))\n" ++ "(impl ((a Show) (b Show)) (Convert (pair a b) str)\n" ++ "  (def convert ((x (pair a b))) -> str (cat (shw (car x)) (shw (cdr x)))))\n" ++ "(impl (a b) (Convert (pair a b) i64)\n" ++ "  (def convert ((x (pair a b))) -> i64 0))\n" ++ "(impl (a b) (Show (pair a b))\n" ++ "  (def show ((x (pair a b))) -> str \"p\"))\n" ++ "(trait (Bijection a b) :super ((Convert a b) (Convert b a))\n" ++ "  (def consistent-p ((x a) (y b)) -> bool\n" ++ "    (and (equal (convert x) y) (equal (convert y) x))))\n" ++ "(def (to-pair a b :where (Convert a b)) ((x a)) -> (pair a b)\n" ++ "  (cons x (convert x)))\n"),
            All
        ),
        xaf_st_case(
            "t15-impl-defminus-is-concrete",
            ("(impl (Show i64)\n" ++ "  (def- helper ((x i64)) -> str (let ((s (number-to-string x))) (let ((t2 (cat s \"!\"))) t2)))\n" ++ "  (def show ((x i64)) -> str (helper x)))\n"),
            ("(impl (Show i64)\n" ++ "  (def- helper ((x i64)) -> str\n" ++ "    (let* ((s (number-to-string x))\n" ++ "           (t2 (cat s \"!\")))\n" ++ "      t2))\n" ++ "  (def show ((x i64)) -> str (helper x)))\n"),
            All
        ),
        xaf_st_case(
            "t15-where-long-wraps-under-first",
            ("(def (transform-seq-values a b c :where (Convert a b) (Convert b c) (Show a) (Show c)) ((x a)) -> c\n" ++ "  (convert (convert x)))\n"),
            ("(def (transform-seq-values a b c :where (Convert a b)\n" ++ "                                        (Convert b c)\n" ++ "                                        (Show a)\n" ++ "                                        (Show c))\n" ++ "  ((x a)) -> c\n" ++ "  (convert (convert x)))\n"),
            All
        ),
        xaf_st_unchanged(
            "t15-where-empty-prefix-malformed-no-corrupt",
            "(def (:where (Show a) (Eq b) (Ord c) (Convert a b) (Convert b c) (Show d) (Show e) (Show f)) ((x a)) -> a x)\n",
            All
        ),
        xaf_st_unchanged(
            "t15-nary-impl-no-fold",
            ("(defmacro inc1 (x) `(+ (* ,x 2) 1))\n" ++ "(impl (Convert i64 i64)\n" ++ "  (def convert ((x i64)) -> i64 (+ (* x 2) 1)))\n" ++ "(impl ((a Show) (b Show)) (Convert (pair a b) i64)\n" ++ "  (def convert ((x (pair a b))) -> i64 (+ (* 3 2) 1)))\n"),
            AllFold
        )
    ).

%% Self-test part 2: associated types `(:type Elem)`, bounds, bindings, `(Elem c)` projections,
%% equality constraints, member shadowing, and no false discovery.
% local
% !caps: (!io !fs !exec)
xaf_st_t15_assoc() ->
    All = al_vec([true, true, true, true, nil, nil]),
    AllFold = al_vec([true, true, true, true, true, nil]),
    DcfgLow = al_vec([true, "auto-mac-", 1, 15, nil]),
    DcfgHo = al_vec([true, "auto-mac-", 1, 15, true]),
    xaf_all_pass(
        xaf_st_unchanged(
            "t15-assoc-types-and-eq-constraints",
            ("(trait (Seq c)\n" ++ "  (:type Elem Show)\n" ++ "  (seq-head ((xs c)) -> (? Elem))\n" ++ "  (seq-len ((xs c)) -> i64))\n" ++ "(impl (a) (Seq (list a))\n" ++ "  (:type Elem a)\n" ++ "  (def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs)))\n" ++ "  (def seq-len ((xs (list a))) -> i64 (len xs)))\n" ++ "(impl (Seq str)\n" ++ "  (:type Elem i64)\n" ++ "  (def seq-head ((xs str)) -> (? i64) (if (fx= (len xs) 0) nil (byte xs 0)))\n" ++ "  (def seq-len ((xs str)) -> i64 (len xs)))\n" ++ "(def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c)\n" ++ "  (let ((h (seq-head xs))) (if (null h) d h)))\n" ++ "(def (sum-seq c :where (Seq c) (= (Elem c) i64)) ((xs c)) -> i64\n" ++ "  (seq-len xs))\n"),
            All
        ),
        xaf_st_unchanged(
            "t15-assoc-no-fold-and-member-shadow",
            ("(defmacro inc1 (x) `(+ (* ,x 2) 1))\n" ++ "(defmacro elem (x) `(+ ,x 10))\n" ++ "(trait (Seq c)\n" ++ "  (:type Elem)\n" ++ "  (seq-len ((xs c)) -> i64))\n" ++ "(impl (Seq str)\n" ++ "  (:type Elem i64)\n" ++ "  (def seq-len ((xs str)) -> i64 (+ (* (len xs) 2) 1)))\n" ++ "(def use-it ((x i64)) -> i64 (+ x 10))\n"),
            AllFold
        ),
        xaf_st_no_type_candidates(
            "t15-assoc-no-false-discover",
            "t15-assoc.aln",
            ("(trait (Seq c)\n" ++ "  (:type Elem Show)\n" ++ "  (seq-head ((xs c)) -> (? Elem)))\n" ++ "(impl (Seq str)\n" ++ "  (:type Elem i64)\n" ++ "  (def seq-head ((xs str)) -> (? i64) nil))\n"),
            DcfgLow,
            DcfgHo
        )
    ).

%% Self-test part 3: typed structural records `(record ...)` and `(!record ...)`, optional keys, `&open r`,
%% wrapping when over 88 cols, uniqueness threading safety, comment preservation, and stream-mode parity.
% local
% !caps: (!io !fs !exec)
xaf_st_t15_records() ->
    All = al_vec([true, true, true, true, nil, nil]),
    SRecInline = ("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n" ++ "(type Config (record (:host str) (:port Port) (:tls (? bool)) (:timeout :opt i64)))\n" ++ "(def (get-host r) ((cfg (record (:host str) &open r))) -> str (get cfg ':host))\n" ++ "(def (with-host r) ((cfg (record (:host str) &open r)) (h str))\n" ++ "  -> (record (:host str) &open r)\n" ++ "  (put cfg ':host h))\n" ++ "(def bump ((c (!record (:host str) (:port i64)))) -> (!record (:host str) (:port i64))\n" ++ "  (put c ':port 443))\n"),
    SRecLong = "(type BigCfg (record (:host str) (:port i64) (:tls (? bool)) (:timeout :opt i64) (:retries :opt i64) &open r))\n",
    SRecLongOut = ("(type BigCfg\n" ++ "  (record\n" ++ "    (:host str)\n" ++ "    (:port i64)\n" ++ "    (:tls (? bool))\n" ++ "    (:timeout :opt i64)\n" ++ "    (:retries :opt i64)\n" ++ "    &open r))\n"),
    xaf_all_pass(
        xaf_st_unchanged("t15-records-inline-and-open-row", SRecInline, All),
        xaf_st_case("t15-records-long-wraps-with-open-last", SRecLong, SRecLongOut, All),
        xaf_st_thread_typing(
            "t15-record-uniq-threading-safety",
            All,
            "(import ext)\n",
            ("(def f-rec ((c (record (:k str)))) -> (record (:k str))")("c", "a", "b", nil),
            ("(def f-urec ((c (!record (:k str)))) -> (!record (:k str))")("c", "a", "b", true)
        ),
        xaf_st_cmt_ok(
            "t15-records-and-where-comments-preserved",
            (";; Config record\n" ++ "(type Cfg (record (:host str) ; hostname\n" ++ "                  (:timeout :opt i64) ; ms\n" ++ "                  &open r))\n" ++ "(def (f a b :where (Convert a b)) ((x a)) -> b ; return-only\n" ++ "  (let ((y (convert x))) (let ((z y)) z)))\n"),
            All
        ),
        xaf_st_cmt_ok(
            "t15-where-eol-and-c0-leading-comments-preserved",
            ("(def (load-a s :where ; where eol\n" ++ "  (Store s\n" ++ "    (!io !fs))\n" ++ "  (Show s)) ((x s)) -> str\n" ++ "  (store-get x))\n" ++ "(def (load-b s :where\n" ++ "  ; c0 leading\n" ++ "  (Show s)\n" ++ "  (Store s\n" ++ "    (!io !fs))) ((x s)) -> str\n" ++ "  (store-get x))\n"),
            All
        ),
        xaf_st_case(
            "t15-where-pre-comment-breaks-after-open-paren",
            ("(def (load-a s ; cmt\n" ++ "  :where (Store s\n" ++ "    (!io !fs))) ((x s)) -> str\n" ++ "  (store-get x))\n"),
            ("(def (\n" ++ "       load-a\n" ++ "       s ; cmt\n" ++ "       :where (Store s (!io !fs)))\n" ++ "  ((x s)) -> str\n" ++ "  (store-get x))\n"),
            All
        ),
        begin
            Pad = xaf_st_repeat(60, ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n", nil),
            BigSrc = (Pad ++ SRecLong),
            {values, Ok1, Chg1, Out1} = xaf_format_source(BigSrc, All),
            {values, Ok2, Chg2, Out2} = xaf_format_source(Out1, All),
            case (al_truthy(Ok1) andalso
                al_truthy(Chg1) andalso
                (Out1 =:= (Pad ++ SRecLongOut)) andalso
                al_truthy(Ok2) andalso
                (not al_truthy(Chg2)) andalso
                (Out2 =:= Out1)) of
                true ->
                    print("  [PASS] t15-stream-mode-parity-and-idempotence"),
                    true;
                false ->
                    print(("[FAIL] t15-stream-mode-parity-and-idempotence:\n" ++ Out1)),
                    nil
            end
        end
    ).

%% Run all Wave-T15 formatting self-test groups.
% !caps: (!io !fs !exec)
xaf_run_wave_t15_self_tests() ->
    xaf_all_pass(xaf_st_t15_traits(), xaf_st_t15_assoc(), xaf_st_t15_records()).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

