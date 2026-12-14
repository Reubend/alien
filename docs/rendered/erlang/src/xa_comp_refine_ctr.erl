% [Alien pure view (erlang) | 94 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_ref_len_idx_p/1, xa_ref_ctr_parts/2, xa_ref_talias_target_p/2, xa_ref_ctr_alias_entry/3, xa_ref_collect_ctr_aliases/3, xa_ref_ctr_acyclic_p/4, xa_ref_ctr_acyc_walk/6, xa_ref_ctr_acyc_type/7, xa_ref_ctr_acyc_push/2, xa_ref_ctr_prune/5, xa_ref_type_kids/2, xa_ref_spec_leaves/3, xa_ref_el_var/0, xa_ref_el_lam/5, xa_ref_ctr_uniq_chk/3, xa_ref_ctr_pred/6, xa_ref_ctr_type_pred/6, xa_ref_ctr_alias_pred/6, xa_ref_ctab_final/3, xa_ref_ctr_strip/3, xa_ref_ctr_strip_items/4, xa_ref_ctr_scan_p/1, xa_ref_ctr_scan_loop/2, xa_ref_ctr_scan_rec/2, xa_ref_ctr_used/2, xa_ref_ctr_helper/1, xa_ref_defines_p/2, xa_ref_ctr_add_helpers/1, xa_ref_ctr_helpers_for/4, xa_ref_wr_var/0, xa_ref_wr_parts/3, xa_ref_wr_bnd/2, xa_ref_wr_env_add/2, xa_ref_wr_recv/1, xa_ref_wr_let_bnd/2, xa_ref_wr_env_lets/3, xa_ref_wr_env_adds/3, xa_ref_wr_env_shadow/2, xa_ref_wr_items/3, xa_ref_wr_let_items/3, xa_ref_wr_letstar_items/3, xa_ref_wr_clause_items/4, xa_ref_wr_cond_items/3, xa_ref_wr_lam_items/2, xa_ref_wr_plan_bind/3, xa_ref_wr_plan_some/3, xa_ref_wr_plan_ifm/3, xa_ref_wr_plan/2, xa_ref_wr_wrap/5, xa_ref_wr_fix/3, xa_ref_wr_recv_parts/4, xa_ref_wr_merge_fix/5, xa_ref_wr_fix_direct/3, xa_ref_wr_wrap_all/5, xa_ref_wr_eval/4, xa_ref_wr_pat_items/3, xa_ref_wr_pat_rec_items/3, xa_ref_wr_pat/4, xa_ref_wr_step/2, xa_ref_wr_cont/3, xa_ref_wr_any_ctr_p/3, xa_ref_wr_binders_p/2, xa_ref_wr_body/6, xa_ref_mark_lim/0, xa_ref_mark_clean_p/2, xa_ref_mark_err/1, xa_ref_chk_level/2, xa_ref_chk_levels/2, xa_ref_chk_mark/2, xa_ref_mark_top_type_p/1, xa_ref_chk_type_mark/3, xa_ref_mark_shape_p/1, xa_ref_foreign_raw/3, xa_ref_plain_ctr_target/1, xa_ref_foreign_resolve/4, xa_ref_foreign_levels/3, xa_ref_foreign_tabs/3, xa_ref_foreign_tnames/2, xa_ref_add_foreign/3, xa_ref_foreign_ctr_aliases/2, xa_ref_foreign_rec_aliases/2, xa_ref_foreign_split/5, xa_ref_build_tabs/3, xa_ref_lower_ctab/5, xa_ref_ctr_rec_set/5, xa_ref_ctr_reaches_p/6, xa_ref_chk_ctr_self/4, xa_ref_fv_chk_type_forms/2, xa_ref_fv_chk_type/4, xa_ref_own_mark/3, xa_ref_ctr_final_form/2, xa_ref_ctab_opt_p/3, xa_ref_export_marks/2, xa_ref_export_loop/4]).

%% True for the length index of a length-indexed `(vec E N)`: an integer literal, a length variable symbol, or a
%% compound linear length expression headed by `+`, `-` or `*`.
xa_ref_len_idx_p(X) ->
    case (is_number(X) andalso (not is_float(X))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (is_list(X) andalso X =/= []) of
                        true ->
                            case al_truthy(xa_asm_proper_list_p(X)) of
                                true ->
                                    case is_atom(al_car(X)) of
                                        true ->
                                            case (not al_null(al_car(X))) of
                                                true ->
                                                    xa_str_in(al_str(al_car(X)), "+", "-", "*");
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Splits a container annotation whose element types may carry refinements into `(kind key-type elem-type)`:
%% `(list E)`, `(vec E)`, `(vec E N)`, `(&vec E)`, `(&vec E N)`, `(pvec E)` give a nil key type and `(map K V)` /
%% `(&map K V)` give both; a unique `(!vec E)` / `(!vec E N)` / `(!map K V)` reports kind `"uniq"`. Nil for every
%% other type, including a head the unit declares itself.
xa_ref_ctr_parts(Rawt, Tnames) ->
    case ((is_list(Rawt) andalso Rawt =/= []) andalso
        al_truthy(xa_asm_proper_list_p(Rawt)) andalso
        is_atom(al_car(Rawt)) andalso
        (not al_null(al_car(Rawt)))) of
        true ->
            H = xa_ref_low(al_car(Rawt)),
            N = xa_list_len(Rawt),
            case (not al_null(xa_sb_has_p(H, Tnames))) of
                true -> nil;
                false -> case ((N =:= 2) andalso al_truthy(xa_str_in(H, "list", "vec", "pvec"))) of
                    true -> [H, nil, al_nth(1, Rawt)];
                    false -> case ((N =:= 2) andalso al_truthy(xa_str_in(H, "vector", "&vec"))) of
                        true -> ["vec", nil, al_nth(1, Rawt)];
                        false -> case ((N =:= 3) andalso
                            al_truthy(xa_str_in(H, "vec", "vector", "&vec")) andalso
                            al_truthy(xa_ref_len_idx_p(al_nth(2, Rawt)))) of
                            true -> ["vec", nil, al_nth(1, Rawt)];
                            false -> case ((N =:= 3) andalso al_truthy(xa_str_in(H, "map", "&map"))) of
                                true -> ["map", al_nth(1, Rawt), al_nth(2, Rawt)];
                                false -> case ((N =:= 2) andalso (H =:= "!vec")) of
                                    true -> ["uniq", nil, al_nth(1, Rawt)];
                                    false -> case ((N =:= 3) andalso (H =:= "!vec") andalso al_truthy(xa_ref_len_idx_p(al_nth(2, Rawt)))) of
                                        true -> ["uniq", nil, al_nth(1, Rawt)];
                                        false -> case ((N =:= 3) andalso (H =:= "!map")) of
                                            true -> ["uniq", al_nth(1, Rawt), al_nth(2, Rawt)];
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end;
        false -> nil
    end.

%% True for an alias target the container-alias table follows: a non-borrow container form (whose head the unit does
%% not redeclare), a nullable `(? T)`, or another alias name (`(type MorePorts Ports)`).
xa_ref_talias_target_p(Tgt, Tnames) ->
    case al_null(xa_bor_type_p(Tgt)) of
        true ->
            case (not al_null(xa_ref_ctr_parts(Tgt, Tnames))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (is_atom(Tgt) andalso (not (Tgt =:= nil orelse Tgt =:= [])) andalso (not (Tgt =:= true))) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (is_list(Tgt) andalso Tgt =/= []) of
                                true ->
                                    case al_truthy(xa_asm_proper_list_p(Tgt)) of
                                        true ->
                                            case (xa_list_len(Tgt) =:= 2) of true -> xa_rec_sym_is_p(al_car(Tgt), "?"); false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end;
        false -> nil
    end.

%% Container-alias table entry of a 0-arity `(type Name T)` whose target `xa-ref-talias-target-p` accepts.
xa_ref_ctr_alias_entry(F, Tnames, Acc) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (xa_ref_low(al_car(F)) =:= "type") andalso
        al_truthy(xa_asm_proper_list_p(F)) andalso
        (xa_list_len(F) =:= 3) andalso
        is_atom(al_nth(1, F)) andalso
        (not al_null(al_nth(1, F))) andalso
        al_truthy(xa_ref_talias_target_p(al_nth(2, F), Tnames))) of
        true -> xa_avl_put(xa_ref_low(al_nth(1, F)), al_nth(2, F), Acc);
        false -> Acc
    end.

%% Collects the unit's container-valued aliases (`(type Ports (vec Port))`) so a parameter typed by the alias
%% name carries the element refinement of its target.
xa_ref_collect_ctr_aliases(Forms, Tnames, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            xa_ref_collect_ctr_aliases(
                al_cdr(Forms),
                Tnames,
                xa_ref_ctr_alias_entry(al_car(Forms), Tnames, Acc)
            )
    end.

%% True when expanding the container alias named `nm` (a key of `ctab`) never re-enters an alias on its own expansion
%% path, so the element-predicate recursion through `xa-ref-type-pred` and `xa-ref-ctr-alias-pred` is finite. The walk
%% reads the types that recursion reads (`xa-ref-ctr-acyc-type`), never a predicate, which is code: a binder `p` of
%% `(type P (vec (i64 p (> p 0))))` names no alias.
xa_ref_ctr_acyclic_p(Nm, Ctab, Ratab, Tnames) ->
    xa_ref_ctr_acyc_walk([al_cons(0, al_sym(Nm))], Ctab, Ratab, Tnames, nil, 0).

%% Depth-first worker of `xa-ref-ctr-acyclic-p` over `(tag . x)` items: tag 0 enters type `x`, tag 1 leaves alias `x`.
%% `st` maps each alias on the current path to 1 and each finished one to 2, so an alias two paths share (`X` of
%% `(type A (map X X))`) is walked once and is no cycle. The starting name used to be a string the walk never matched,
%% so nothing was ever pruned and `(type A (map str A))` overflowed the compiler's stack. Past its node budget the walk
%% fails closed instead of dropping the alias's element checks.
xa_ref_ctr_acyc_walk(Stk, Ctab, Ratab, Tnames, St, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case (N > 65536) of
            true -> error("Type error: container type alias expansion too large to check for cycles");
            false -> case (al_car(al_car(Stk)) =:= 1) of
                true -> xa_ref_ctr_acyc_walk(
                    al_cdr(Stk),
                    Ctab,
                    Ratab,
                    Tnames,
                    xa_avl_put(al_cdr(al_car(Stk)), 2, St),
                    (N + 1)
                );
                false -> xa_ref_ctr_acyc_type(
                    al_car(xa_ref_unwrap_opt(al_cdr(al_car(Stk)), 0)),
                    al_cdr(Stk),
                    Ctab,
                    Ratab,
                    Tnames,
                    St,
                    (N + 1)
                )
            end
        end
    end.

%% One tag-0 item of `xa-ref-ctr-acyc-walk`, its `(? ...)` wrappers peeled: a container alias name, or a record alias
%% name (`xa-rec-refine-target`), is entered unless it is on the path (a cycle) or finished, and any other type pushes
%% the types inside it (`xa-ref-type-kids`).
xa_ref_ctr_acyc_type(U, Rem, Ctab, Ratab, Tnames, St, N) ->
    Nm = case (is_atom(U) andalso (not (U =:= nil orelse U =:= []))) of
        true -> xa_ref_low(U);
        false -> ""
    end,
    Tgt = case (Nm =:= "") of
        true -> nil;
        false -> case (not al_null(xa_sb_get_val(Nm, Ctab))) of
            true -> xa_sb_get_val(Nm, Ctab);
            false -> xa_rec_refine_target(U, Ratab)
        end
    end,
    S = case (Tgt =:= nil orelse Tgt =:= []) of
        true -> nil;
        false -> xa_sb_get_val(Nm, St)
    end,
    case (S =:= 1) of
        true -> nil;
        false -> case (S =:= 2) of
            true -> xa_ref_ctr_acyc_walk(Rem, Ctab, Ratab, Tnames, St, N);
            false -> case (not (Tgt =:= nil orelse Tgt =:= [])) of
                true -> xa_ref_ctr_acyc_walk(
                    [al_cons(0, Tgt) | al_cons(al_cons(1, Nm), Rem)],
                    Ctab,
                    Ratab,
                    Tnames,
                    xa_avl_put(Nm, 1, St),
                    N
                );
                false -> xa_ref_ctr_acyc_walk(
                    xa_ref_ctr_acyc_push(xa_ref_type_kids(U, Tnames), Rem),
                    Ctab,
                    Ratab,
                    Tnames,
                    St,
                    N
                )
            end
        end
    end.

%% Pushes each type of `ts` onto the worklist of `xa-ref-ctr-acyc-walk` as a tag-0 item.
xa_ref_ctr_acyc_push(Ts, Stk) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Stk;
        false -> xa_ref_ctr_acyc_push(al_cdr(Ts), al_cons(al_cons(0, al_car(Ts)), Stk))
    end.

%% Keeps only the container aliases whose expansion is acyclic (`xa-ref-ctr-acyclic-p`); a cyclic one is left for the
%% type-alias expander to reject with its own diagnostic.
xa_ref_ctr_prune(Names, Ctab, Ratab, Tnames, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            xa_ref_ctr_prune(
                al_cdr(Names),
                Ctab,
                Ratab,
                Tnames,
                case al_truthy(xa_ref_ctr_acyclic_p(al_car(Names), Ctab, Ratab, Tnames)) of
                    true -> xa_avl_put(al_car(Names), xa_sb_get_val(al_car(Names), Ctab), Acc);
                    false -> Acc
                end
            )
    end.

%% The types directly inside a type the refinement checks read through, its `(? ...)` wrappers already peeled: the
%% field types of an inline record (`xa-ref-rec-leaves`) or the key and element types of a container
%% (`xa-ref-ctr-elems`); nil for any other type.
xa_ref_type_kids(U, Tnames) ->
    case al_truthy(xa_rec_type_p(U)) of
        true -> xa_ref_rec_leaves([U], nil);
        false -> xa_ref_ctr_elems(U, Tnames)
    end.

%% The leaf types of a worklist of types read through `(? ...)` wrappers, inline record field types and container key
%% and element types (`xa-ref-type-kids`): the positions whose refinement specs a record or element check runs.
xa_ref_spec_leaves(Stk, Tnames, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            U = al_car(xa_ref_unwrap_opt(al_car(Stk), 0)),
            Ks = xa_ref_type_kids(U, Tnames),
            case (Ks =:= nil orelse Ks =:= []) of
                true -> xa_ref_spec_leaves(al_cdr(Stk), Tnames, al_cons(U, Acc));
                false -> xa_ref_spec_leaves(xa_append_fast(Ks, al_cdr(Stk)), Tnames, Acc)
            end
    end.

%% Element variable of the generated element-check `lambda`; each nesting level rebinds the same reserved name,
%% and the reserved `__xa_` namespace keeps user code from capturing it.
xa_ref_el_var() ->
    '__xa_re'.

%% `(lambda ((__xa_re any)) pred)` checking one element against `etype`, or nil when the element type is
%% unrefined. The binder is typed `any` (the container's own guard already checks element kinds), so
%% `--strict-types` accepts the lambda and no alias inside a generated predicate needs expanding.
xa_ref_el_lam(Etype, Rtab, Tnames, Tpset, Ctx) ->
    case (Etype =:= nil orelse Etype =:= []) of
        true -> nil;
        false ->
            R = xa_ref_type_pred(Etype, xa_ref_el_var(), Rtab, Tnames, Tpset, Ctx),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> [lambda, [[xa_ref_el_var(), any]], al_cdr(R)]
            end
    end.

%% Rejects an element refinement inside a unique `!vec` / `!map`: the generated all-elements check would read a
%% linear value outside its single owner, so it fails closed rather than dropping the predicate.
xa_ref_ctr_uniq_chk(Lk, Lv, Ctx) ->
    case ((Lk =:= nil orelse Lk =:= []) andalso (Lv =:= nil orelse Lv =:= [])) of
        true -> true;
        false -> error(("Type error: refined element type in a unique container is not supported in " ++ (Ctx ++ "; use (vec T) / (map K V)")))
    end.

%% All-elements predicate over `to` of a container split by `xa-ref-ctr-parts`: a call of the shadow-proof,
%% tail-recursive `__xa_ref_all_<kind>` loop the desugaring appends to the unit, or nil when no element (or map
%% key) type is refined.
xa_ref_ctr_pred(Parts, To, Rtab, Tnames, Tpset, Ctx) ->
    Kind = al_nth(0, Parts),
    Lk = xa_ref_el_lam(al_nth(1, Parts), Rtab, Tnames, Tpset, Ctx),
    Lv = xa_ref_el_lam(al_nth(2, Parts), Rtab, Tnames, Tpset, Ctx),
    case (Kind =:= "uniq") of
        true -> _U = xa_ref_ctr_uniq_chk(Lk, Lv, Ctx),
        nil;
        false -> case ((Lk =:= nil orelse Lk =:= []) andalso (Lv =:= nil orelse Lv =:= [])) of
            true -> nil;
            false -> case (Kind =:= "list") of
                true -> ['__xa_ref_all_list', To, Lv];
                false -> case (Kind =:= "vec") of
                    true -> ['__xa_ref_all_vec', To, Lv, 0, ['__xa_b_len', To]];
                    false -> case (Kind =:= "pvec") of
                        true -> ['__xa_ref_all_pvec', To, Lv];
                        false -> ['__xa_ref_all_map', To, ['__xa_b_map-keys', To], Lk, Lv]
                    end
                end
            end
        end
    end.

%% `(base . pred)` of a container annotation with a refined element type, the base keeping its spelling with inline
%% element refinements stripped (`xa-rec-strip-ref`); nil when nothing inside is refined.
xa_ref_ctr_type_pred(Rawt, To, Rtab, Tnames, Tpset, Ctx) ->
    Parts = xa_ref_ctr_parts(Rawt, Tnames),
    case (Parts =:= nil orelse Parts =:= []) of
        true -> nil;
        false ->
            P = xa_ref_ctr_pred(Parts, To, Rtab, Tnames, Tpset, Ctx),
            case (P =:= nil orelse P =:= []) of
                true -> nil;
                false -> al_cons(xa_rec_strip_ref(Rawt, Tnames, Tpset), P)
            end
    end.

%% `(Name . pred)` for an alias name of the container-alias table (`Ports` from `(type Ports (vec Port))`, a chained
%% `(type MorePorts Ports)`, a nullable `(type OptPorts (? (vec Port)))`), or nil. The table is pruned acyclic, so
%% the recursion through `xa-ref-type-pred` is finite.
xa_ref_ctr_alias_pred(Rawt, To, Rtab, Tnames, Tpset, Ctx) ->
    Tgt = xa_sb_get_val(xa_ref_low(Rawt), xa_sb_get_val(" ?ctralias", Rtab)),
    case (Tgt =:= nil orelse Tgt =:= []) of
        true -> nil;
        false ->
            R = xa_ref_type_pred(Tgt, To, Rtab, Tnames, Tpset, Ctx),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> al_cons(Rawt, al_cdr(R))
            end
    end.

%% Final non-alias target of a container-alias chain from `t0` (following alias names and peeling `(? ...)`),
%% bounded by 32 hops; `t0` itself when it is no alias.
xa_ref_ctab_final(T0, Rtab, N) ->
    T1 = al_car(xa_ref_unwrap_opt(T0, 0)),
    case (is_atom(T1) andalso (not (T1 =:= nil orelse T1 =:= [])) andalso (N < 32)) of
        true ->
            Tgt = xa_sb_get_val(xa_ref_low(T1), xa_sb_get_val(" ?ctralias", Rtab)),
            case (Tgt =:= nil orelse Tgt =:= []) of
                true -> T1;
                false -> xa_ref_ctab_final(Tgt, Rtab, (N + 1))
            end;
        false -> T1
    end.

%% Strips inline element refinements out of a container annotation (`(vec (i64 p (> p 0)))` -> `(vec i64)`) at
%% any depth, through `xa-rec-strip-ref` so records nested in elements and containers nested in record fields agree.
xa_ref_ctr_strip(Rawt, Tnames, Tpset) ->
    al_cons(al_car(Rawt), xa_ref_ctr_strip_items(al_cdr(Rawt), Tnames, Tpset, nil)).

%% Strips each type argument of a container annotation.
xa_ref_ctr_strip_items(Xs, Tnames, Tpset, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_ref_ctr_strip_items(
                al_cdr(Xs),
                Tnames,
                Tpset,
                al_cons(xa_rec_strip_ref(al_car(Xs), Tnames, Tpset), Acc)
            )
    end.

%% True when a type nests a list of 3+ items inside a container element position (also under `(? ...)` and
%% record fields), the shallow signal that an inline element refinement may be present.
xa_ref_ctr_scan_p(Typ) ->
    xa_ref_ctr_scan_loop([[Typ]], 0).

%% Worklist worker of `xa-ref-ctr-scan-p`; each item is `(type . inside-element-p)`.
xa_ref_ctr_scan_loop(Stk, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 4096)) of
        true -> nil;
        false ->
            X = al_car(al_car(Stk)),
            Inel = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            Parts = xa_ref_ctr_parts(X, nil),
            case (not (Parts =:= nil orelse Parts =:= [])) of
                true -> xa_ref_ctr_scan_loop(
                    [al_cons(al_nth(2, Parts), true) | al_cons(al_cons(al_nth(1, Parts), true), Rem)],
                    (N + 1)
                );
                false -> case al_null(case (is_list(X) andalso X =/= []) of true -> xa_asm_proper_list_p(X); false -> nil end) of
                    true -> xa_ref_ctr_scan_loop(Rem, (N + 1));
                    false -> case ((xa_list_len(X) =:= 2) andalso al_truthy(xa_rec_sym_is_p(al_car(X), "?"))) of
                        true -> xa_ref_ctr_scan_loop(al_cons(al_cons(al_nth(1, X), Inel), Rem), (N + 1));
                        false -> case al_truthy(xa_rec_type_p(X)) of
                            true -> xa_ref_ctr_scan_loop(xa_ref_ctr_scan_rec(al_cdr(X), Rem), (N + 1));
                            false -> case (al_truthy(Inel) andalso al_truthy(xa_ref_spec_maybe_p(X))) of
                                true -> true;
                                false -> xa_ref_ctr_scan_loop(Rem, (N + 1))
                            end
                        end
                    end
                end
            end
    end.

%% Pushes the field types of a record's items onto the container scan worklist (not as element positions).
xa_ref_ctr_scan_rec(Items, Stk) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Items)) andalso
            al_truthy(xa_asm_proper_list_p(al_car(Items))) andalso
            (xa_list_len(al_car(Items)) >= 2)) of
            true -> xa_ref_ctr_scan_rec(al_cdr(Items), al_cons([al_car(lists:reverse(al_car(Items)))], Stk));
            false -> xa_ref_ctr_scan_rec(al_cdr(Items), Stk)
        end
    end.

%% Collects, as a lookup set, every generated `__xa_ref_all_<kind>` loop name the worklist `stk` of rewritten forms
%% mentions outside quoted data.
xa_ref_ctr_used(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case al_pairp(al_car(Stk)) of
            true -> X = al_car(Stk),
            case (is_atom(al_car(X)) andalso al_truthy(xa_str_in(xa_ref_low(al_car(X)), "quote", "quasiquote"))) of
                true -> xa_ref_ctr_used(al_cdr(Stk), Acc);
                false -> xa_ref_ctr_used([al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))], Acc)
            end;
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                al_truthy(xa_ref_prefix_p(al_str(al_car(Stk)), "__xa_ref_all_"))) of
                true -> xa_ref_ctr_used(al_cdr(Stk), xa_avl_put(al_str(al_car(Stk)), true, Acc));
                false -> xa_ref_ctr_used(al_cdr(Stk), Acc)
            end
        end
    end.

%% Generated all-elements loop of one container kind: tail recursive, element reads through the shadow-proof
%% `__xa_b_` builtins (a `pvec` through the private stdlib readers `xa-pvec-len` / `xa-pvec-ref`, which no user
%% definition may replace, read inside the top-level helper so no local binding can shadow them either), and a map
%% checks each key and value test that is present.
xa_ref_ctr_helper(Nm) ->
    case (Nm =:= "__xa_ref_all_list") of
        true -> [
            'def-',
            '__xa_ref_all_list',
            [xs, f],
            [
                'if',
                ['__xa_b_pairp', xs],
                ['if', ['__xa_b_funcall', f, ['__xa_b_car', xs]], ['__xa_ref_all_list', ['__xa_b_cdr', xs], f], nil],
                true
            ]
        ];
        false -> case (Nm =:= "__xa_ref_all_vec") of
            true -> [
                'def-',
                '__xa_ref_all_vec',
                [[v, al_sym("&vec")], f, i, n],
                [
                    'if',
                    ['__xa_b_fx<', i, n],
                    [
                        'if',
                        ['__xa_b_funcall', f, ['__xa_b_at', v, i]],
                        ['__xa_ref_all_vec', v, f, ['__xa_b_fx+', i, 1], n],
                        nil
                    ],
                    true
                ]
            ];
            false -> case (Nm =:= "__xa_ref_all_pvec") of
                true -> ['def-', '__xa_ref_all_pvec', [v, f], ['__xa_ref_all_pvec_l', v, f, 0, ['xa-pvec-len', v]]];
                false -> case (Nm =:= "__xa_ref_all_pvec_l") of
                    true -> [
                        'def-',
                        '__xa_ref_all_pvec_l',
                        [v, f, i, n],
                        [
                            'if',
                            ['__xa_b_fx<', i, n],
                            [
                                'if',
                                ['__xa_b_funcall', f, ['xa-pvec-ref', v, i]],
                                ['__xa_ref_all_pvec_l', v, f, ['__xa_b_fx+', i, 1], n],
                                nil
                            ],
                            true
                        ]
                    ];
                    false -> [
                        'def-',
                        '__xa_ref_all_map',
                        [[m, al_sym("&map")], ks, kf, vf],
                        [
                            'if',
                            ['__xa_b_pairp', ks],
                            [
                                'if',
                                ['if', ['__xa_b_null', kf], true, ['__xa_b_funcall', kf, ['__xa_b_car', ks]]],
                                [
                                    'if',
                                    ['if', ['__xa_b_null', vf], true, ['__xa_b_funcall', vf, ['__xa_b_map-get', m, ['__xa_b_car', ks]]]],
                                    ['__xa_ref_all_map', m, ['__xa_b_cdr', ks], kf, vf],
                                    nil
                                ],
                                nil
                            ],
                            true
                        ]
                    ]
                end
            end
        end
    end.

%% True when the unit already defines `nm` at top level (a second desugaring run over its own output).
xa_ref_defines_p(Forms, Nm) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            is_atom(al_nth(1, al_car(Forms))) andalso
            (al_str(al_nth(1, al_car(Forms))) =:= Nm)) of
            true -> true;
            false -> xa_ref_defines_p(al_cdr(Forms), Nm)
        end
    end.

%% Appends the generated loop of every container kind the rewritten unit references and does not define yet.
xa_ref_ctr_add_helpers(Forms) ->
    Used = xa_ref_ctr_used(Forms, nil),
    case (Used =:= nil orelse Used =:= []) of
        true -> Forms;
        false ->
            xa_append_fast(
                Forms,
                xa_ref_ctr_helpers_for(
                    [
                        "__xa_ref_all_list",
                        "__xa_ref_all_vec",
                        "__xa_ref_all_pvec",
                        "__xa_ref_all_pvec_l",
                        "__xa_ref_all_map"
                    ],
                    Used,
                    Forms,
                    nil
                )
            )
    end.

%% Helper definitions for the used, not yet defined loop names of `nms`.
xa_ref_ctr_helpers_for(Nms, Used, Forms, Acc) ->
    case (Nms =:= nil orelse Nms =:= []) of
        true -> lists:reverse(Acc);
        false -> case (((not al_null(xa_sb_has_p(al_car(Nms), Used))) orelse
                ((al_car(Nms) =:= "__xa_ref_all_pvec_l") andalso
                    (not al_null(xa_sb_has_p("__xa_ref_all_pvec", Used))))) andalso
            al_null(xa_ref_defines_p(Forms, al_car(Nms)))) of
            true -> xa_ref_ctr_helpers_for(al_cdr(Nms), Used, Forms, al_cons(xa_ref_ctr_helper(al_car(Nms)), Acc));
            false -> xa_ref_ctr_helpers_for(al_cdr(Nms), Used, Forms, Acc)
        end
    end.

%% Value variable of a generated write check; reserved, so user code can neither bind nor capture it.
xa_ref_wr_var() ->
    '__xa_rv'.

%% Container parts `(kind key-type elem-type)` a declared binder type denotes, peeling `(? ...)` and following
%% container-alias chains; nil when the type is no container.
xa_ref_wr_parts(Rawt, Rtab, Tnames) ->
    xa_ref_ctr_parts(xa_ref_ctab_final(Rawt, Rtab, 0), Tnames).

%% Name a `let` / `let*` binding, `lambda` parameter or `bind` variable entry introduces (`x`, `(x T)`, `(x init)`,
%% `((x T) init)`), with its declared type when the entry carries one: `(name . type-or-nil)`, or nil.
xa_ref_wr_bnd(B, LetP) ->
    case (is_atom(B) andalso (not (B =:= nil orelse B =:= []))) of
        true -> [B];
        false -> case al_null((is_list(B) andalso B =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(B)) andalso is_atom(al_car(al_car(B))) andalso al_pairp(al_cdr(al_car(B)))) of
                true -> al_cons(al_car(al_car(B)), al_nth(1, al_car(B)));
                false -> case (is_atom(al_car(B)) andalso al_truthy(LetP)) of
                    true -> [al_car(B)];
                    false -> case (is_atom(al_car(B)) andalso al_pairp(al_cdr(B))) of
                        true -> al_cons(al_car(B), al_nth(1, B));
                        false -> case is_atom(al_car(B)) of
                            true -> [al_car(B)];
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Extends the write-check scope with one binder: a typed binder records its declared type, an untyped one
%% shadows any outer tracked binder of the same name.
xa_ref_wr_env_add(Env, Nb) ->
    case ((Nb =:= nil orelse Nb =:= []) orelse al_null(al_car(Nb))) of
        true -> Env;
        false ->
            xa_avl_put(
                xa_ref_low(al_car(Nb)),
                case al_null(al_cdr(Nb)) of
                    true -> " ?sh";
                    false -> al_cdr(Nb)
                end,
                Env
            )
    end.

%% Receiver a write or alias names, seen through `(progn ... last)` wrappers: the symbol or the original form.
xa_ref_wr_recv(C) ->
    case ((is_list(C) andalso C =/= []) andalso
        is_atom(al_car(C)) andalso
        (xa_ref_low(al_car(C)) =:= "progn") andalso
        al_pairp(al_cdr(C)) andalso
        al_truthy(xa_asm_proper_list_p(C))) of
        true -> xa_ref_wr_recv(al_car(lists:reverse(C)));
        false -> C
    end.

%% One `let` binding `(nm init)` as a scope entry: an untyped binding whose initializer names a tracked binder of
%% `oenv` (directly or through `progn`) inherits that binder's declared type, so `(let ((ys xs)) ...)` keeps the
%% write check; every other entry goes through `xa-ref-wr-bnd`.
xa_ref_wr_let_bnd(B, Oenv) ->
    Init = case ((is_list(B) andalso B =/= []) andalso
        is_atom(al_car(B)) andalso
        al_pairp(al_cdr(B)) andalso
        al_null(al_cdr(al_cdr(B)))) of
        true -> xa_ref_wr_recv(al_nth(1, B));
        false -> nil
    end,
    Ty = case (is_atom(Init) andalso (not (Init =:= nil orelse Init =:= []))) of
        true -> xa_sb_get_val(xa_ref_low(Init), Oenv);
        false -> nil
    end,
    case ((Ty =:= nil orelse Ty =:= []) orelse (Ty =:= " ?sh")) of
        true -> xa_ref_wr_bnd(B, true);
        false -> al_cons(al_car(B), Ty)
    end.

%% Extends `env` with every binding of a parallel `let` list, initializers read in the outer scope `oenv`.
xa_ref_wr_env_lets(Env, Bs, Oenv) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> Env;
        false -> xa_ref_wr_env_lets(xa_ref_wr_env_add(Env, xa_ref_wr_let_bnd(al_car(Bs), Oenv)), al_cdr(Bs), Oenv)
    end.

%% Extends the scope with every entry of a binding or parameter list.
xa_ref_wr_env_adds(Env, Bs, LetP) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> Env;
        false -> xa_ref_wr_env_adds(xa_ref_wr_env_add(Env, xa_ref_wr_bnd(al_car(Bs), LetP)), al_cdr(Bs), LetP)
    end.

%% Shadows every variable a pattern (a `match`/`recv-match`/`if-match`/`when-match` pattern or loop spec) binds,
%% handling `record` puns/sub-patterns and `(: pat T)` type patterns without shadowing default expressions or types.
xa_ref_wr_env_shadow(Stk, Env) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Env;
        false -> case al_pairp(al_car(Stk)) of
            true -> P = al_car(Stk),
            Hn = case is_atom(al_car(P)) of
                true -> xa_ref_low(al_car(P));
                false -> ""
            end,
            case al_truthy(xa_str_in(Hn, "quote", "__xa_vec_lit")) of
                true -> xa_ref_wr_env_shadow(al_cdr(Stk), Env);
                false -> case (Hn =:= "record") of
                    true -> xa_ref_wr_env_shadow(xa_ref_fv_push_rec_items(al_cdr(P), al_cdr(Stk)), Env);
                    false -> case ((Hn =:= ":") andalso al_truthy(xa_asm_proper_list_p(P)) andalso (xa_list_len(P) =:= 3)) of
                        true -> xa_ref_wr_env_shadow(al_cons(al_nth(1, P), al_cdr(Stk)), Env);
                        false -> xa_ref_wr_env_shadow([al_car(P) | al_cons(al_cdr(P), al_cdr(Stk))], Env)
                    end
                end
            end;
            false -> case (is_atom(al_car(Stk)) andalso (not al_null(al_car(Stk)))) of
                true -> xa_ref_wr_env_shadow(al_cdr(Stk), xa_avl_put(xa_ref_low(al_car(Stk)), " ?sh", Env));
                false -> xa_ref_wr_env_shadow(al_cdr(Stk), Env)
            end
        end
    end.

%% Plan items walking every element of `xs` as an expression under `env` (an improper tail stays verbatim).
xa_ref_wr_items(Xs, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_rev_prepend(Acc, [al_cons(tail, Xs)]);
            false -> xa_ref_wr_items(al_cdr(Xs), Env, al_cons([e, al_car(Xs), Env], Acc))
        end
    end.

%% Plan items of a parallel `let` binding list: each initializer under the outer scope.
xa_ref_wr_let_items(Bs, Env, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Bs) andalso Bs =/= [])) of
            true -> xa_rev_prepend(Acc, [al_cons(tail, Bs)]);
            false -> case (al_pairp(al_car(Bs)) andalso
                al_truthy(xa_asm_proper_list_p(al_car(Bs))) andalso
                (xa_list_len(al_car(Bs)) =:= 2)) of
                true -> xa_ref_wr_let_items(
                    al_cdr(Bs),
                    Env,
                    al_cons([s, [al_cons(r, al_car(al_car(Bs))), [e, al_nth(1, al_car(Bs)), Env]]], Acc)
                );
                false -> xa_ref_wr_let_items(al_cdr(Bs), Env, al_cons(al_cons(r, al_car(Bs)), Acc))
            end
        end
    end.

%% Plan items of a sequential `let*` binding list: each initializer under the scope its predecessors extend;
%% returns `(items . body-env)`.
xa_ref_wr_letstar_items(Bs, Env, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(lists:reverse(Acc), Env);
        false -> case al_null((is_list(Bs) andalso Bs =/= [])) of
            true -> al_cons(xa_rev_prepend(Acc, [al_cons(tail, Bs)]), Env);
            false -> case (al_pairp(al_car(Bs)) andalso
                al_truthy(xa_asm_proper_list_p(al_car(Bs))) andalso
                (xa_list_len(al_car(Bs)) =:= 2)) of
                true -> xa_ref_wr_letstar_items(
                    al_cdr(Bs),
                    xa_ref_wr_env_add(Env, xa_ref_wr_let_bnd(al_car(Bs), Env)),
                    al_cons([s, [al_cons(r, al_car(al_car(Bs))), [e, al_nth(1, al_car(Bs)), Env]]], Acc)
                );
                false -> xa_ref_wr_letstar_items(
                    al_cdr(Bs),
                    xa_ref_wr_env_add(Env, xa_ref_wr_bnd(al_car(Bs), true)),
                    al_cons(al_cons(r, al_car(Bs)), Acc)
                )
            end
        end
    end.

%% Plan items of `match` / `case` / `recv-match` clauses: a `match`/`recv-match` pattern walks record default
%% expressions under `env` and shadows its bound variables for the guard and body; `case` keys stay verbatim.
xa_ref_wr_clause_items(Cls, Env, PatP, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> xa_rev_prepend(Acc, [al_cons(tail, Cls)]);
            false -> case (al_pairp(al_car(Cls)) andalso al_truthy(xa_asm_proper_list_p(al_car(Cls)))) of
                true -> Cenv = case al_truthy(PatP) of
                    true -> xa_ref_wr_env_shadow([al_car(al_car(Cls))], Env);
                    false -> Env
                end,
                Hitem = case al_truthy(PatP) of
                    true -> [p, al_car(al_car(Cls)), Env];
                    false -> al_cons(r, al_car(al_car(Cls)))
                end,
                xa_ref_wr_clause_items(
                    al_cdr(Cls),
                    Env,
                    PatP,
                    al_cons([s, al_cons(Hitem, xa_ref_wr_items(al_cdr(al_car(Cls)), Cenv, nil))], Acc)
                );
                false -> xa_ref_wr_clause_items(al_cdr(Cls), Env, PatP, al_cons(al_cons(r, al_car(Cls)), Acc))
            end
        end
    end.

%% Plan items of `cond` clauses: every element of a clause (test and body) is walked as an expression, but the
%% clause list itself is never a call, so `(cond (vec-set xs 0 0) ...)` is not mistaken for a write.
xa_ref_wr_cond_items(Cls, Env, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> xa_rev_prepend(Acc, [al_cons(tail, Cls)]);
            false -> case al_pairp(al_car(Cls)) of
                true -> xa_ref_wr_cond_items(al_cdr(Cls), Env, al_cons([s, xa_ref_wr_items(al_car(Cls), Env, nil)], Acc));
                false -> xa_ref_wr_cond_items(al_cdr(Cls), Env, al_cons(al_cons(r, al_car(Cls)), Acc))
            end
        end
    end.

%% Plan items of a `lambda`: parameters and an optional `-> T` stay verbatim, the body is walked under the
%% parameters' scope (a typed refined-container parameter is tracked).
xa_ref_wr_lam_items(X, Env) ->
    Benv = xa_ref_wr_env_adds(Env, al_nth(1, X), nil),
    Rest = al_cdr(al_cdr(X)),
    Arrow = ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (xa_ref_low(al_car(Rest)) =:= "->") andalso
        al_pairp(al_cdr(Rest))),
    [al_cons(r, al_car(X)) | al_cons(al_cons(r, al_nth(1, X)), case al_truthy(Arrow) of
    true -> [al_cons(r, al_car(Rest)) | al_cons(al_cons(r, al_nth(1, Rest)), xa_ref_wr_items(al_cdr(al_cdr(Rest)), Benv, nil))];
    false -> xa_ref_wr_items(Rest, Benv, nil)
end)].

%% Plan of the binding forms (`let`, `let*`, `par-let`, `lambda`, `bind`, `mv-let`) for the write-check walk.
xa_ref_wr_plan_bind(X, Hs, Env) ->
    case (Hs =:= "lambda") of
        true -> xa_ref_wr_lam_items(X, Env);
        false -> case al_truthy(xa_str_in(Hs, "let", "par-let")) of
            true -> [al_cons(r, al_car(X)) | al_cons([s, xa_ref_wr_let_items(al_nth(1, X), Env, nil)], xa_ref_wr_items(al_cdr(al_cdr(X)), xa_ref_wr_env_lets(Env, al_nth(1, X), Env), nil))];
            false -> case (Hs =:= "let*") of
                true -> R = xa_ref_wr_letstar_items(al_nth(1, X), Env, nil),
                [al_cons(r, al_car(X)) | al_cons([s, al_car(R)], xa_ref_wr_items(al_cdr(al_cdr(X)), al_cdr(R), nil))];
                false -> [al_cons(r, al_car(X)) | [al_cons(r, al_nth(1, X)) | al_cons([e, al_nth(2, X), Env], xa_ref_wr_items(al_cdr(al_cdr(al_cdr(X))), xa_ref_wr_env_adds(Env, al_nth(1, X), nil), nil))]]
            end
        end
    end.

%% Plan of `if-some` / `when-some` for the write-check walk: tracks typed refined-container bindings in the
%% then-branch while keeping the else-branch under the outer scope `env`.
xa_ref_wr_plan_some(X, Hs, Env) ->
    Bs0 = al_nth(1, X),
    Rest = al_cdr(al_cdr(X)),
    IsIf = (Hs =:= "if-some"),
    ThenEs = case al_truthy(IsIf) of
        true ->
            case (is_list(Rest) andalso Rest =/= []) of
                true -> [al_car(Rest)];
                false -> nil
            end;
        false -> Rest
    end,
    ElseEs = case (al_truthy(IsIf) andalso (is_list(Rest) andalso Rest =/= [])) of
        true -> al_cdr(Rest);
        false -> nil
    end,
    case ((is_list(Bs0) andalso Bs0 =/= []) andalso
        is_atom(al_car(Bs0)) andalso
        al_truthy(xa_asm_proper_list_p(Bs0)) andalso
        (xa_list_len(Bs0) =:= 2)) of
        true -> Benv = xa_ref_wr_env_add(Env, xa_ref_wr_let_bnd(Bs0, Env)),
        [al_cons(r, al_car(X)) | al_cons([s, [al_cons(r, al_car(Bs0)), [e, al_nth(1, Bs0), Env]]], xa_append_fast(xa_ref_wr_items(ThenEs, Benv, nil), xa_ref_wr_items(ElseEs, Env, nil)))];
        false -> case (is_list(Bs0) andalso Bs0 =/= []) of
            true -> R = xa_ref_wr_letstar_items(Bs0, Env, nil),
            [al_cons(r, al_car(X)) | al_cons([s, al_car(R)], xa_append_fast(xa_ref_wr_items(ThenEs, al_cdr(R), nil), xa_ref_wr_items(ElseEs, Env, nil)))];
            false -> xa_ref_wr_items(X, Env, nil)
        end
    end.

%% Plan of `if-match` / `when-match` for the write-check walk: walks record pattern defaults and the scrutinee
%% under `env`, shadows pattern binders in the then-branch, and keeps any else-branch under `env`.
xa_ref_wr_plan_ifm(X, Hs, Env) ->
    Pat = al_nth(1, X),
    Scrut = al_nth(2, X),
    Rest = al_cdr(al_cdr(al_cdr(X))),
    IsIf = (Hs =:= "if-match"),
    Penv = xa_ref_wr_env_shadow([Pat], Env),
    ThenEs = case al_truthy(IsIf) of
        true ->
            case (is_list(Rest) andalso Rest =/= []) of
                true -> [al_car(Rest)];
                false -> nil
            end;
        false -> Rest
    end,
    ElseEs = case (al_truthy(IsIf) andalso (is_list(Rest) andalso Rest =/= [])) of
        true -> al_cdr(Rest);
        false -> nil
    end,
    [al_cons(r, al_car(X)) | [[p, Pat, Env] | al_cons([e, Scrut, Env], xa_append_fast(xa_ref_wr_items(ThenEs, Penv, nil), xa_ref_wr_items(ElseEs, Env, nil)))]].

%% Plan items of one pair node: how each element is rebuilt (`r` verbatim, `e` walked under a scope, `p` pattern
%% walked for record defaults, `s` a nested list of items, `tail` an improper tail). Quoted data is never walked.
xa_ref_wr_plan(X, Env) ->
    Hs = case is_atom(al_car(X)) of
        true -> xa_ref_low(al_car(X));
        false -> ""
    end,
    case al_null(xa_asm_proper_list_p(X)) of
        true -> xa_ref_wr_items(X, Env, nil);
        false -> case al_truthy(xa_str_in(Hs, "quote", "quasiquote")) of
            true -> nil;
            false -> case (al_truthy(xa_str_in(Hs, "let", "let*", "par-let", "lambda")) andalso
                al_pairp(al_cdr(X)) andalso
                al_pairp(al_cdr(al_cdr(X)))) of
                true -> xa_ref_wr_plan_bind(X, Hs, Env);
                false -> case (al_truthy(xa_str_in(Hs, "bind", "mv-let")) andalso (xa_list_len(X) >= 3)) of
                    true -> xa_ref_wr_plan_bind(X, Hs, Env);
                    false -> case (al_truthy(xa_str_in(Hs, "if-some", "when-some")) andalso (xa_list_len(X) >= 3)) of
                        true -> xa_ref_wr_plan_some(X, Hs, Env);
                        false -> case (al_truthy(xa_str_in(Hs, "if-match", "when-match")) andalso (xa_list_len(X) >= 4)) of
                            true -> xa_ref_wr_plan_ifm(X, Hs, Env);
                            false -> case (al_truthy(xa_str_in(Hs, "match", "case")) andalso al_pairp(al_cdr(X))) of
                                true -> [al_cons(r, al_car(X)) | al_cons([e, al_nth(1, X), Env], xa_ref_wr_clause_items(al_cdr(al_cdr(X)), Env, (Hs =:= "match"), nil))];
                                false -> case (Hs =:= "recv-match") of
                                    true -> al_cons(al_cons(r, al_car(X)), xa_ref_wr_clause_items(al_cdr(X), Env, true, nil));
                                    false -> case (Hs =:= "cond") of
                                        true -> al_cons(al_cons(r, al_car(X)), xa_ref_wr_cond_items(al_cdr(X), Env, nil));
                                        false -> case (al_truthy(xa_str_in(Hs, "for", "dolist", "dotimes", "do")) andalso al_pairp(al_cdr(X))) of
                                            true -> Benv = xa_ref_wr_env_shadow([al_nth(1, X)], Env),
                                            [al_cons(r, al_car(X)) | al_cons(al_cons(r, al_nth(1, X)), xa_ref_wr_items(al_cdr(al_cdr(X)), Benv, nil))];
                                            false -> xa_ref_wr_items(X, Env, nil)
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

%% Wraps a written element `expr` in the `__xa_contract_check` marker testing it against `etype` (lowered to an
%% active check under `--check-contracts`, to `expr` itself otherwise); unchanged when `etype` is unrefined.
xa_ref_wr_wrap(Expr, Etype, Cx, Hs, Nm) ->
    P = case (Etype =:= nil orelse Etype =:= []) of
        true -> nil;
        false -> xa_ref_type_pred(Etype, xa_ref_wr_var(), al_nth(0, Cx), al_nth(1, Cx), al_nth(2, Cx), al_nth(3, Cx))
    end,
    case (P =:= nil orelse P =:= []) of
        true -> Expr;
        false ->
            [
                '__xa_contract_check',
                Expr,
                xa_ref_wr_var(),
                al_cdr(P),
                ("Contract violation: " ++ (Hs ++ (" element written into " ++ (al_str(Nm) ++ " failed refinement check"))))
            ]
    end.

%% Rewrites one rebuilt write `(vec-set c i v)`, `(vec-push c v)`, `(vec-append c other)`, `(put c k v)`,
%% `(map-put m k v)`, `(pvec-set c i v)`, `(pvec-push c v)` or `(map-merge m other)`, also called through
%% `(funcall vec-set ...)`, whose container is a binder in scope with a refined-element container type, so the written
%% key and element are checked; every other node is returned unchanged.
xa_ref_wr_fix(Node, Env, Cx) ->
    Hs = case ((is_list(Node) andalso Node =/= []) andalso is_atom(al_car(Node))) of
        true -> xa_ref_low(al_car(Node));
        false -> ""
    end,
    case ((Hs =:= "funcall") andalso
        al_pairp(al_cdr(Node)) andalso
        is_atom(al_nth(1, Node)) andalso
        (not al_null(al_nth(1, Node))) andalso
        al_null(xa_sb_get_val("funcall", Env))) of
        true -> al_cons(al_car(Node), xa_ref_wr_fix_direct(al_cdr(Node), Env, Cx));
        false -> xa_ref_wr_fix_direct(Node, Env, Cx)
    end.

%% Looks up the container parts `(kind key-type elem-type)` of receiver expression `c` in scope `env`, or nil.
xa_ref_wr_recv_parts(C, Hs, Env, Cx) ->
    Rc = xa_ref_wr_recv(C),
    Ty = case (is_atom(Rc) andalso
        (not (Rc =:= nil orelse Rc =:= [])) andalso
        al_null(xa_sb_get_val(Hs, Env))) of
        true -> xa_sb_get_val(xa_ref_low(Rc), Env);
        false -> nil
    end,
    case ((Ty =:= nil orelse Ty =:= []) orelse (Ty =:= " ?sh")) of
        true -> nil;
        false -> al_cons(Rc, xa_ref_wr_parts(Ty, al_nth(0, Cx), al_nth(1, Cx)))
    end.

%% Rewrites a 2-container merge/append `(vec-append a b)` or `(map-merge a b)` checking whichever operand joins a
%% refined binder of matching container kind `want` (`"vec"` or `"map"`).
xa_ref_wr_merge_fix(Node, Hs, Want, Env, Cx) ->
    A = al_nth(1, Node),
    B = al_nth(2, Node),
    Pa = xa_ref_wr_recv_parts(A, Hs, Env, Cx),
    Pb = xa_ref_wr_recv_parts(B, Hs, Env, Cx),
    AOk = ((not (Pa =:= nil orelse Pa =:= [])) andalso
        (not al_null(al_cdr(Pa))) andalso
        (al_nth(0, al_cdr(Pa)) =:= Want)),
    BOk = ((not (Pb =:= nil orelse Pb =:= [])) andalso
        (not al_null(al_cdr(Pb))) andalso
        (al_nth(0, al_cdr(Pb)) =:= Want)),
    case (al_truthy(AOk) andalso al_truthy(BOk)) of
        true -> [
            al_car(Node),
            xa_ref_wr_wrap_all(A, al_cdr(Pb), Cx, Hs, al_car(Pb)),
            xa_ref_wr_wrap_all(B, al_cdr(Pa), Cx, Hs, al_car(Pa))
        ];
        false -> case al_truthy(AOk) of
            true -> [al_car(Node), A, xa_ref_wr_wrap_all(B, al_cdr(Pa), Cx, Hs, al_car(Pa))];
            false -> case al_truthy(BOk) of
                true -> [al_car(Node), xa_ref_wr_wrap_all(A, al_cdr(Pb), Cx, Hs, al_car(Pb)), B];
                false -> Node
            end
        end
    end.

%% `xa-ref-wr-fix` of a direct call node (also the callee-and-arguments tail of `(funcall vec-set ...)`): the
%% container is a refined binder in scope, named directly or through `progn` (and an untyped `let` alias of one,
%% see `xa-ref-wr-let-bnd`). `(map-merge a b)` and `(vec-append a b)` check entries joined into a refined binder.
xa_ref_wr_fix_direct(Node, Env, Cx) ->
    Hs = case ((is_list(Node) andalso Node =/= []) andalso is_atom(al_car(Node))) of
        true -> xa_ref_low(al_car(Node));
        false -> ""
    end,
    N = case al_truthy(xa_str_in(
        Hs,
        "vec-set",
        "vec-push",
        "vec-append",
        "put",
        "map-put",
        "pvec-set",
        "pvec-push",
        "map-merge"
    )) of
        true -> xa_list_len(Node);
        false -> 0
    end,
    case ((N =:= 3) andalso (Hs =:= "vec-append")) of
        true -> xa_ref_wr_merge_fix(Node, Hs, "vec", Env, Cx);
        false -> case ((N =:= 3) andalso (Hs =:= "map-merge")) of
            true -> xa_ref_wr_merge_fix(Node, Hs, "map", Env, Cx);
            false -> case (N =< 2) of
                true -> Node;
                false -> C = al_nth(1, Node),
                Rp = xa_ref_wr_recv_parts(C, Hs, Env, Cx),
                Rc = case (Rp =:= nil orelse Rp =:= []) of
                    true -> nil;
                    false -> al_car(Rp)
                end,
                Parts = case (Rp =:= nil orelse Rp =:= []) of
                    true -> nil;
                    false -> al_cdr(Rp)
                end,
                Kind = case (Parts =:= nil orelse Parts =:= []) of
                    true -> "";
                    false -> al_nth(0, Parts)
                end,
                case ((N =:= 4) andalso (Kind =:= "vec") andalso al_truthy(xa_str_in(Hs, "vec-set", "put"))) of
                    true -> [al_car(Node), C, al_nth(2, Node), xa_ref_wr_wrap(al_nth(3, Node), al_nth(2, Parts), Cx, Hs, Rc)];
                    false -> case ((N =:= 3) andalso (Kind =:= "vec") andalso (Hs =:= "vec-push")) of
                        true -> [al_car(Node), C, xa_ref_wr_wrap(al_nth(2, Node), al_nth(2, Parts), Cx, Hs, Rc)];
                        false -> case ((N =:= 4) andalso (Kind =:= "map") andalso al_truthy(xa_str_in(Hs, "put", "map-put"))) of
                            true -> [
                                al_car(Node),
                                C,
                                xa_ref_wr_wrap(al_nth(2, Node), al_nth(1, Parts), Cx, Hs, Rc),
                                xa_ref_wr_wrap(al_nth(3, Node), al_nth(2, Parts), Cx, Hs, Rc)
                            ];
                            false -> case ((N =:= 4) andalso (Kind =:= "pvec") andalso (Hs =:= "pvec-set")) of
                                true -> [al_car(Node), C, al_nth(2, Node), xa_ref_wr_wrap(al_nth(3, Node), al_nth(2, Parts), Cx, Hs, Rc)];
                                false -> case ((N =:= 3) andalso (Kind =:= "pvec") andalso (Hs =:= "pvec-push")) of
                                    true -> [al_car(Node), C, xa_ref_wr_wrap(al_nth(2, Node), al_nth(2, Parts), Cx, Hs, Rc)];
                                    false -> Node
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Wraps a whole merged-in map `expr` in a `__xa_contract_check` of the refined map's all-entries predicate.
xa_ref_wr_wrap_all(Expr, Parts, Cx, Hs, Nm) ->
    P = xa_ref_ctr_pred(Parts, xa_ref_wr_var(), al_nth(0, Cx), al_nth(1, Cx), al_nth(2, Cx), al_nth(3, Cx)),
    case (P =:= nil orelse P =:= []) of
        true -> Expr;
        false ->
            [
                '__xa_contract_check',
                Expr,
                xa_ref_wr_var(),
                P,
                ("Contract violation: " ++ (Hs ++ (" entries merged into " ++ (al_str(Nm) ++ " failed refinement check"))))
            ]
    end.

%% Starts walking expression `x` under scope `env`: a leaf or quoted datum is a finished value, a pair pushes a
%% node frame `(n items acc env tail)` holding its rebuild plan.
xa_ref_wr_eval(X, Env, Cx, Kstk) ->
    case al_null((is_list(X) andalso X =/= [])) of
        true -> xa_ref_wr_cont(X, Cx, Kstk);
        false -> case (is_atom(al_car(X)) andalso al_truthy(xa_str_in(xa_ref_low(al_car(X)), "quote", "quasiquote"))) of
            true -> xa_ref_wr_cont(X, Cx, Kstk);
            false -> xa_ref_wr_step(Cx, al_cons([n, xa_ref_wr_plan(X, Env), nil, Env, nil], Kstk))
        end
    end.

%% Plan items walking sub-patterns of a compound pattern for nested record default expressions.
xa_ref_wr_pat_items(Xs, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_rev_prepend(Acc, [al_cons(tail, Xs)]);
            false -> xa_ref_wr_pat_items(al_cdr(Xs), Env, al_cons([p, al_car(Xs), Env], Acc))
        end
    end.

%% Plan items walking `(record ...)` field items: default expressions (`n = 4`) are walked as code under `env`,
%% nested sub-patterns (`n = 2` / `n = 3`) are walked as patterns, and keys/puns/`&open` stay verbatim.
xa_ref_wr_pat_rec_items(Its, Env, Acc) ->
    case (Its =:= nil orelse Its =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Its) andalso Its =/= [])) of
            true -> xa_rev_prepend(Acc, [al_cons(tail, Its)]);
            false -> case (al_null(al_pairp(al_car(Its))) orelse al_null(xa_asm_proper_list_p(al_car(Its)))) of
                true -> xa_ref_wr_pat_rec_items(al_cdr(Its), Env, al_cons(al_cons(r, al_car(Its)), Acc));
                false -> It = al_car(Its),
                N = xa_list_len(It),
                Item = case (N =:= 4) of
                    true -> [
                        s,
                        [
                            al_cons(r, al_nth(0, It)),
                            al_cons(r, al_nth(1, It)),
                            al_cons(r, al_nth(2, It)),
                            [e, al_nth(3, It), Env]
                        ]
                    ];
                    false -> case (N =:= 3) of
                        true -> [s, [al_cons(r, al_nth(0, It)), al_cons(r, al_nth(1, It)), [p, al_nth(2, It), Env]]];
                        false -> case (N =:= 2) of
                            true -> [s, [al_cons(r, al_nth(0, It)), [p, al_nth(1, It), Env]]];
                            false -> al_cons(r, It)
                        end
                    end
                end,
                xa_ref_wr_pat_rec_items(al_cdr(Its), Env, al_cons(Item, Acc))
            end
        end
    end.

%% Walks a pattern `p` for record default expressions under `env`, skipping patterns with no record/type slots.
xa_ref_wr_pat(P, Env, Cx, Kstk) ->
    case (al_null((is_list(P) andalso P =/= [])) orelse al_null(xa_mpat_pslots_p(P))) of
        true -> xa_ref_wr_cont(P, Cx, Kstk);
        false ->
            Hn = xa_mpat_hn(P),
            case (Hn =:= "record") of
                true -> xa_ref_wr_step(
                    Cx,
                    al_cons([s, al_cons(al_cons(r, al_car(P)), xa_ref_wr_pat_rec_items(al_cdr(P), Env, nil)), nil, nil, nil], Kstk)
                );
                false -> case ((Hn =:= ":") andalso al_truthy(xa_asm_proper_list_p(P)) andalso (xa_list_len(P) =:= 3)) of
                    true -> xa_ref_wr_step(
                        Cx,
                        al_cons([s, [al_cons(r, al_car(P)), [p, al_nth(1, P), Env], al_cons(r, al_nth(2, P))], nil, nil, nil], Kstk)
                    );
                    false -> xa_ref_wr_step(
                        Cx,
                        al_cons([s, al_cons(al_cons(r, al_car(P)), xa_ref_wr_pat_items(al_cdr(P), Env, nil)), nil, nil, nil], Kstk)
                    )
                end
            end
    end.

%% Advances the top frame by one plan item; a finished node frame is rebuilt and passed through
%% `xa-ref-wr-fix`, a finished nested list frame is rebuilt as is.
xa_ref_wr_step(Cx, Kstk) ->
    Fr = al_car(Kstk),
    Items = al_nth(1, Fr),
    Acc = al_nth(2, Fr),
    Rem = al_cdr(Kstk),
    case (Items =:= nil orelse Items =:= []) of
        true ->
            V = xa_rev_prepend(Acc, al_nth(4, Fr)),
            xa_ref_wr_cont(
                case (al_car(Fr) =:= n) of
                    true -> xa_ref_wr_fix(V, al_nth(3, Fr), Cx);
                    false -> V
                end,
                Cx,
                Rem
            );
        false ->
            It = al_car(Items),
            Nfr = [al_car(Fr), al_cdr(Items), Acc, al_nth(3, Fr), al_nth(4, Fr)],
            case (al_car(It) =:= r) of
                true -> xa_ref_wr_step(
                    Cx,
                    al_cons([al_car(Fr), al_cdr(Items), al_cons(al_cdr(It), Acc), al_nth(3, Fr), al_nth(4, Fr)], Rem)
                );
                false -> case (al_car(It) =:= tail) of
                    true -> xa_ref_wr_step(Cx, al_cons([al_car(Fr), al_cdr(Items), Acc, al_nth(3, Fr), al_cdr(It)], Rem));
                    false -> case (al_car(It) =:= s) of
                        true -> xa_ref_wr_step(Cx, [[s, al_nth(1, It), nil, nil, nil] | al_cons(Nfr, Rem)]);
                        false -> case (al_car(It) =:= p) of
                            true -> xa_ref_wr_pat(al_nth(1, It), al_nth(2, It), Cx, al_cons(Nfr, Rem));
                            false -> xa_ref_wr_eval(al_nth(1, It), al_nth(2, It), Cx, al_cons(Nfr, Rem))
                        end
                    end
                end
            end
    end.

%% Hands a finished value to the frame below it (or returns it when the stack is empty).
xa_ref_wr_cont(V, Cx, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> V;
        false ->
            Fr = al_car(Kstk),
            xa_ref_wr_step(
                Cx,
                al_cons([al_car(Fr), al_nth(1, Fr), al_cons(V, al_nth(2, Fr)), al_nth(3, Fr), al_nth(4, Fr)], al_cdr(Kstk))
            )
    end.

%% True when a definition's parameters declare a container type, the cheap gate for the write-check walk.
xa_ref_wr_any_ctr_p(Ps, Rtab, Tnames) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            (not al_null(xa_ref_wr_parts(al_nth(1, al_car(Ps)), Rtab, Tnames)))) of
            true -> true;
            false -> xa_ref_wr_any_ctr_p(al_cdr(Ps), Rtab, Tnames)
        end
    end.

%% True when a body mentions a lambda or typed binder that may declare a container (a cheap textual gate: any
%% `lambda`, `let`, `let*`, `par-let`, `bind`, `mv-let`, `if-some` or `when-some` head outside quoted data).
xa_ref_wr_binders_p(Stk, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 200000)) of
        true -> (N > 200000);
        false -> case al_pairp(al_car(Stk)) of
            true -> X = al_car(Stk),
            case (is_atom(al_car(X)) andalso al_truthy(xa_str_in(xa_ref_low(al_car(X)), "quote", "quasiquote"))) of
                true -> xa_ref_wr_binders_p(al_cdr(Stk), (N + 1));
                false -> case (is_atom(al_car(X)) andalso
                    al_truthy(xa_str_in(
                        xa_ref_low(al_car(X)),
                        "lambda",
                        "let",
                        "let*",
                        "par-let",
                        "bind",
                        "mv-let",
                        "if-some",
                        "when-some"
                    ))) of
                    true -> true;
                    false -> xa_ref_wr_binders_p([al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))], (N + 1))
                end
            end;
            false -> xa_ref_wr_binders_p(al_cdr(Stk), (N + 1))
        end
    end.

%% Write-check walk of one definition body (a list of forms) under the scope of its raw parameter list `ps`.
xa_ref_wr_body(Body, Ps, Rtab, Tnames, Tpset, Ctx) ->
    case (al_null(xa_ref_wr_any_ctr_p(Ps, Rtab, Tnames)) andalso al_null(xa_ref_wr_binders_p([Body], 0))) of
        true -> Body;
        false -> xa_ref_wr_eval(Body, xa_ref_wr_env_adds(nil, Ps, nil), [Rtab, Tnames, Tpset, Ctx], nil)
    end.

%% Node budget of one serialized refinement mark, so a hostile interface record cannot make validation loop.
xa_ref_mark_lim() ->
    4096.

%% True when the worklist `stk` holds no symbol in the reserved `__xa_` namespace and fits the node budget.
xa_ref_mark_clean_p(Stk, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case (N > xa_ref_mark_lim()) of
            true -> nil;
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_ref_mark_clean_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], (N + 1));
                false -> case (is_atom(al_car(Stk)) andalso
                    (not al_null(al_car(Stk))) andalso
                    al_truthy(xa_ref_prefix_p(xa_ref_low(al_car(Stk)), "__xa_"))) of
                    true -> nil;
                    false -> xa_ref_mark_clean_p(al_cdr(Stk), (N + 1))
                end
            end
        end
    end.

%% Fails closed on a malformed refinement mark of foreign alias `nm`.
xa_ref_mark_err(Nm) ->
    error(("Type error: malformed refinement predicate in __xa_type_meta record for " ++ Nm)).

%% Validates one serialized chain level `(binder pred ...)` of foreign alias `nm` exactly as a local refined alias
%% is validated (binder shape, predicate grammar, free variables, and the frontend's internal-op scan).
xa_ref_chk_level(Lv, Nm) ->
    case al_null(case (is_list(Lv) andalso Lv =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(Lv)) of
                true ->
                    case (xa_list_len(Lv) >= 2) of
                        true ->
                            case al_truthy(xa_ref_binder_sym_p(al_car(Lv))) of
                                true ->
                                    xa_ref_preds_shape_p(al_cdr(Lv));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end) of
        true -> xa_ref_mark_err(Nm);
        false ->
            _Fv = xa_ref_fv_chk_preds(al_cdr(Lv), al_car(Lv), ("type " ++ Nm), nil),
            _Fe = xa_fe_scan_forms_opts(al_cdr(Lv), nil),
            true
    end.

%% Validates every chain level of a `(refine lv ...)` mark.
xa_ref_chk_levels(Lvs, Nm) ->
    case (Lvs =:= nil orelse Lvs =:= []) of
        true -> true;
        false -> case al_null((is_list(Lvs) andalso Lvs =/= [])) of
            true -> xa_ref_mark_err(Nm);
            false -> _L = xa_ref_chk_level(al_car(Lvs), Nm),
            xa_ref_chk_levels(al_cdr(Lvs), Nm)
        end
    end.

%% Validates slot 5 of a foreign `__xa_type_meta`: `(refine lv ...)` (a refined alias with its base-first chain
%% levels) or `(ctr T)` (a container alias whose raw target carries element refinements); returns the mark.
xa_ref_chk_mark(Nm, Mark) ->
    case al_null(case (is_list(Mark) andalso Mark =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(Mark)) of
                true ->
                    case al_pairp(al_cdr(Mark)) of true -> xa_ref_mark_clean_p([Mark], 0); false -> nil end;
                false -> nil
            end;
        false -> nil
    end) of
        true -> xa_ref_mark_err(Nm);
        false -> case (is_atom(al_car(Mark)) andalso (xa_ref_low(al_car(Mark)) =:= "refine")) of
            true -> _C = xa_ref_chk_levels(al_cdr(Mark), Nm),
            Mark;
            false -> case (is_atom(al_car(Mark)) andalso
                (xa_ref_low(al_car(Mark)) =:= "ctr") andalso
                al_null(al_cdr(al_cdr(Mark))) andalso
                al_truthy(xa_ref_mark_top_type_p(al_nth(1, Mark)))) of
                true -> _T = xa_ref_chk_type_mark([al_nth(1, Mark)], Nm, 0),
                Mark;
                false -> xa_ref_mark_err(Nm)
            end
        end
    end.

%% True for the top of a `(ctr T)` mark: a non-borrow container, a nullable `(? container)` or `(? Name)`, or a record form.
xa_ref_mark_top_type_p(X) ->
    Uw = xa_ref_unwrap_opt(X, 0),
    T0 = al_car(Uw),
    case al_null(xa_bor_type_p(T0)) of
        true ->
            case xa_rec_type_p(T0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (((al_cdr(Uw) > 0) andalso
                            is_atom(T0) andalso
                            (not (T0 =:= nil orelse T0 =:= [])) andalso
                            (not (T0 =:= true))) orelse
                        ((not al_null(xa_ref_ctr_parts(T0, nil))) andalso
                            (not (al_car(xa_ref_ctr_parts(T0, nil)) =:= "uniq"))))
            end;
        false -> nil
    end.

%% Validates every type node of a `(ctr T)` mark: names, length indices, containers (never unique or borrow), `(? T)`,
%% record forms and inline refinement specs, each spec's predicates checked like a `(refine ...)` level.
xa_ref_chk_type_mark(Stk, Nm, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (N > xa_ref_mark_lim()) of
                true -> xa_ref_mark_err(Nm);
                false -> case al_truthy(xa_bor_type_p(X)) of
                    true -> xa_ref_mark_err(Nm);
                    false -> case (is_atom(X) orelse al_truthy(xa_ref_len_idx_p(X))) of
                        true -> xa_ref_chk_type_mark(Rem, Nm, (N + 1));
                        false -> case al_null(case (is_list(X) andalso X =/= []) of true -> xa_asm_proper_list_p(X); false -> nil end) of
                            true -> xa_ref_mark_err(Nm);
                            false -> case (not al_null(xa_ref_ctr_parts(X, nil))) of
                                true -> case (al_car(xa_ref_ctr_parts(X, nil)) =:= "uniq") of
                                    true -> xa_ref_mark_err(Nm);
                                    false -> xa_ref_chk_type_mark(xa_append_fast(al_cdr(X), Rem), Nm, (N + 1))
                                end;
                                false -> case ((xa_list_len(X) =:= 2) andalso al_truthy(xa_rec_sym_is_p(al_car(X), "?"))) of
                                    true -> xa_ref_chk_type_mark(al_cons(al_nth(1, X), Rem), Nm, (N + 1));
                                    false -> case al_truthy(xa_rec_type_p(X)) of
                                        true -> xa_ref_chk_type_mark(xa_rec_ref_scan_items(al_cdr(X), Rem), Nm, (N + 1));
                                        false -> case (xa_ref_spec_kind(X, nil, nil) =:= 2) of
                                            true -> _L = xa_ref_chk_level(al_cons(al_nth(1, X), al_cdr(al_cdr(X))), Nm),
                                            xa_ref_chk_type_mark(al_cons(al_car(X), Rem), Nm, (N + 1));
                                            false -> xa_ref_mark_err(Nm)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Shallow shape of a slot-5 refinement mark, the interface-reader check (`xa-ta-valid-meta-p`); the full
%% validation runs when a unit's refinement pass seeds itself from the record (`xa-ref-chk-mark`).
xa_ref_mark_shape_p(Mark) ->
    case (is_list(Mark) andalso Mark =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(Mark)) of
                true ->
                    case is_atom(al_car(Mark)) of
                        true ->
                            case al_pairp(al_cdr(Mark)) of
                                true ->
                                    xa_str_in(xa_ref_low(al_car(Mark)), "refine", "ctr");
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Raw foreign alias tables `(alias-table . container-table)` read from the sibling interface metas `ifm`: every
%% `__xa_type_meta` maps to `(own-levels . target)` (own levels from a validated `(refine ...)` mark, else nil), and a
%% validated `(ctr T)` mark maps the alias to its raw container target.
xa_ref_foreign_raw(Ifm, At, Ct) ->
    case al_null((is_list(Ifm) andalso Ifm =/= [])) of
        true -> al_cons(At, Ct);
        false ->
            M = al_car(Ifm),
            case ((is_list(M) andalso M =/= []) andalso
                is_atom(al_car(M)) andalso
                (xa_ref_low(al_car(M)) =:= "__xa_type_meta") andalso
                al_truthy(xa_asm_proper_list_p(M)) andalso
                (xa_list_len(M) >= 5) andalso
                is_list(al_nth(1, M))) of
                true ->
                    Nm = string:lowercase(al_nth(1, M)),
                    Mark = case ((xa_list_len(M) =:= 6) andalso al_pairp(al_nth(5, M))) of
                        true -> xa_ref_chk_mark(Nm, al_nth(5, M));
                        false -> nil
                    end,
                    Refp = ((not (Mark =:= nil orelse Mark =:= [])) andalso (xa_ref_low(al_car(Mark)) =:= "refine")),
                    At1 = xa_avl_put(
                        Nm,
                        al_cons(case al_truthy(Refp) of
                            true -> al_cdr(Mark);
                            false -> nil
                        end, al_nth(4, M)),
                        At
                    ),
                    Ctgt = case al_truthy(Refp) of
                        true -> nil;
                        false -> case (not (Mark =:= nil orelse Mark =:= [])) of
                            true -> al_nth(1, Mark);
                            false -> xa_ref_plain_ctr_target(al_nth(4, M))
                        end
                    end,
                    xa_ref_foreign_raw(
                        al_cdr(Ifm),
                        At1,
                        case (Ctgt =:= nil orelse Ctgt =:= []) of
                            true -> Ct;
                            false -> xa_avl_put(Nm, Ctgt, Ct)
                        end
                    );
                false -> xa_ref_foreign_raw(al_cdr(Ifm), At, Ct)
            end
    end.

%% Container-alias table target an UNMARKED foreign alias contributes: its target when it is an alias name, a
%% nullable, container or record form carrying no inline refinement spec (an interface written before a sibling's
%% refined element alias was known keeps that name, so the importer still resolves it); else nil.
xa_ref_plain_ctr_target(Tgt) ->
    case (is_atom(Tgt) andalso (not (Tgt =:= nil orelse Tgt =:= [])) andalso (not (Tgt =:= true))) of
        true -> Tgt;
        false -> case (al_null(xa_ref_mark_top_type_p(Tgt)) orelse
            al_truthy(xa_ref_ctr_scan_p(Tgt)) orelse
            al_truthy(xa_rec_ref_scan_p(Tgt))) of
            true -> nil;
            false -> case al_null(xa_ref_mark_clean_p([Tgt], 0)) of
                true -> nil;
                false -> Tgt
            end
        end
    end.

%% Base-first refinement levels of foreign alias `nm`: its own serialized levels after those of the foreign alias
%% its target names, followed through plain and refined foreign aliases alike (an interface written before its
%% siblings were known keeps a chained base unexpanded); a cycle stops the walk for the alias validator to reject.
xa_ref_foreign_resolve(Nm, At, Seen, Acc) ->
    E = xa_sb_get_val(Nm, At),
    case ((E =:= nil orelse E =:= []) orelse (not al_null(xa_sb_has_p(Nm, Seen)))) of
        true -> Acc;
        false ->
            Acc1 = xa_append_fast(al_car(E), Acc),
            Tg = al_cdr(E),
            case (is_atom(Tg) andalso (not (Tg =:= nil orelse Tg =:= []))) of
                true -> xa_ref_foreign_resolve(xa_ref_low(Tg), At, xa_avl_put(Nm, true, Seen), Acc1);
                false -> Acc1
            end
    end.

%% Resolved foreign levels table over every name of the raw alias table, keeping the refined ones.
xa_ref_foreign_levels(Names, At, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Lvs = xa_ref_foreign_resolve(al_car(Names), At, nil, nil),
            xa_ref_foreign_levels(
                al_cdr(Names),
                At,
                case (Lvs =:= nil orelse Lvs =:= []) of
                    true -> Acc;
                    false -> xa_avl_put(al_car(Names), Lvs, Acc)
                end
            )
    end.

%% Foreign refinement tables `(levels-table . container-table)` seeded from the sibling interface metas `ifm`,
%% validating every serialized mark; nil tables when no sibling publishes a refinement.
xa_ref_foreign_tabs(Ifm, Lt, Ct) ->
    Raw = xa_ref_foreign_raw(Ifm, nil, Ct),
    At = al_car(Raw),
    al_cons(case (At =:= nil orelse At =:= []) of
    true -> Lt;
    false -> xa_ref_foreign_levels(xa_avl_keys_stk([At], nil), At, Lt)
end, al_cdr(Raw)).

%% Type names (with arities) the sibling metas `ifm` declare, so the pass reads a foreign `Score` as a whole-program
%% compile would: unseen, `(struct Wrap (x Score))` was spliced as two bare fields ("make-wrap expects 2 arguments").
xa_ref_foreign_tnames(Ifm, Acc) ->
    case al_null((is_list(Ifm) andalso Ifm =/= [])) of
        true -> Acc;
        false ->
            M = al_car(Ifm),
            Hd = case ((is_list(M) andalso M =/= []) andalso
                is_atom(al_car(M)) andalso
                al_pairp(al_cdr(M)) andalso
                is_list(al_nth(1, M))) of
                true -> xa_ref_low(al_car(M));
                false -> ""
            end,
            Ar = case al_truthy(xa_str_in(Hd, "__xa_type_meta", "__xa_newtype_meta")) of
                true -> xa_nth_safe(2, M);
                false -> case al_truthy(xa_str_in(Hd, "__xa_struct_meta", "__xa_data_meta")) of
                    true -> case is_number(xa_nth_safe(4, M)) of
                        true -> al_nth(4, M);
                        false -> 0
                    end;
                    false -> nil
                end
            end,
            xa_ref_foreign_tnames(
                al_cdr(Ifm),
                case is_number(Ar) of
                    true -> xa_avl_put(string:lowercase(al_nth(1, M)), Ar, Acc);
                    false -> Acc
                end
            )
    end.

%% Copies every foreign alias's levels into the resolved table unless the unit resolved that name itself.
xa_ref_add_foreign(Names, Lt, Rtab) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Rtab;
        false ->
            xa_ref_add_foreign(
                al_cdr(Names),
                Lt,
                case al_null(xa_sb_has_p(al_car(Names), Rtab)) of
                    true -> xa_avl_put(al_car(Names), xa_sb_get_val(al_car(Names), Lt), Rtab);
                    false -> Rtab
                end
            )
    end.

%% Foreign container-alias table entries (every non-record target of the foreign table `ct`).
xa_ref_foreign_ctr_aliases(Ct, Tnames) ->
    xa_ref_foreign_split(xa_avl_keys_stk([Ct], nil), Ct, nil, Tnames, nil).

%% Record alias table seeded with the record-form targets of the foreign table `ct`.
xa_ref_foreign_rec_aliases(Ct, Ratab) ->
    xa_ref_foreign_split(xa_avl_keys_stk([Ct], nil), Ct, true, nil, Ratab).

%% Worker of the two foreign splits: copies the record-form targets when `rec-p`, every other accepted target
%% otherwise, keeping an entry the unit already declares.
xa_ref_foreign_split(Names, Ct, RecP, Tnames, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Tg = xa_sb_get_val(al_car(Names), Ct),
            Isrec = xa_rec_type_p(Tg),
            Take = case al_null(xa_sb_has_p(al_car(Names), Acc)) of
                true ->
                    case al_truthy(RecP) of
                        true -> Isrec;
                        false ->
                            case (Isrec =:= nil orelse Isrec =:= []) of
                                true ->
                                    xa_ref_talias_target_p(Tg, Tnames);
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            xa_ref_foreign_split(
                al_cdr(Names),
                Ct,
                RecP,
                Tnames,
                case al_truthy(Take) of
                    true -> xa_avl_put(al_car(Names), Tg, Acc);
                    false -> Acc
                end
            )
    end.

%% Builds `(rtab tnames rtabl tnr raw)` for a unit seeded with the foreign tables `ft`: local refined aliases (a local
%% alias whose chain reaches a foreign refined alias inherits its levels) and foreign refined aliases, their predicates'
%% `lambda`s and typed binders lowered (`xa-ref-lower-lams`), record aliases, and local plus foreign container aliases.
%% The alias audits run first: a refined alias's predicate may name no refined, record or container alias
%% (`xa-ref-chk-no-self`; `(let (((v Evens) ...)) t)` there was never lowered, so a `let` or `lambda` binder typed with
%% such an alias dropped the container check), a record alias's field specs no record alias and no container alias that
%% reaches one (`xa-ref-chk-rec-self`), a container alias's element specs neither (`xa-ref-chk-ctr-self`), and record
%% alias declarations and exported aliases take the hygiene, type-parameter and private-helper checks. Those bans layer
%% the lowering: refined aliases first, then container alias targets over them (`xa-ref-lower-ctab`), then record alias
%% field specs over both (`xa-ref-lower-ratab`), so `rtabl`, `rtab` with the lowered container and record tables, holds
%% every nested refined `let`, `bind` and `lambda` already lowered for the lambda pass, which never walks the checks it
%% synthesizes. `tnr` is the type names carrying the raw record and container alias tables for the use-site hygiene walk
%% (`xa-ref-hy-push-recal`), and `raw` the table with every predicate as written, which the unit's interface marks
%% publish (`xa-ref-export-marks`). `ftn` seeds the type names with the sibling units' (`xa-ref-foreign-tnames`).
xa_ref_build_tabs(Forms, Ft, Ftn) ->
    Tnames = xa_ref_collect_vars(Forms, xa_ref_collect_tnames(Forms, Ftn)),
    Col = xa_ref_collect_refs(Forms, Tnames, nil, nil, nil),
    Lt = al_car(Ft),
    Tab = case (Lt =:= nil orelse Lt =:= []) of
        true -> al_nth(0, Col);
        false -> xa_avl_put(" ?foreign", Lt, al_nth(0, Col))
    end,
    Rtab00 = xa_ref_resolve_all(al_nth(2, Col), Tab, al_nth(1, Col), nil),
    Rtab0 = case (Lt =:= nil orelse Lt =:= []) of
        true -> Rtab00;
        false -> xa_ref_add_foreign(xa_avl_keys_stk([Lt], nil), Lt, Rtab00)
    end,
    Ratab = xa_ref_foreign_rec_aliases(al_cdr(Ft), xa_rec_collect_aliases(Forms, nil)),
    Ctab0 = xa_ref_collect_ctr_aliases(Forms, Tnames, xa_ref_foreign_ctr_aliases(al_cdr(Ft), Tnames)),
    Cks = xa_avl_keys_stk([Ctab0], nil),
    Ctab = case (Ctab0 =:= nil orelse Ctab0 =:= []) of
        true -> nil;
        false -> xa_ref_ctr_prune(Cks, Ctab0, Ratab, Tnames, nil)
    end,
    Rset = xa_ref_rec_alias_set(Forms, xa_avl_keys_stk([Ratab], nil)),
    _Self = xa_ref_chk_no_self(
        al_nth(2, Col),
        Rtab0,
        xa_str_list_to_avl(Cks, xa_str_list_to_avl(xa_avl_keys_stk([Rset], nil), Rtab0))
    ),
    _Rself = xa_ref_chk_rec_self(Forms, xa_ref_ctr_rec_set(Cks, Ctab0, Rset, Ratab, Tnames), Tnames),
    _Cself = xa_ref_chk_ctr_self(Forms, Ctab0, xa_str_list_to_avl(Cks, Rset), Tnames),
    Rtab1 = xa_ref_lower_lams(xa_append_fast(al_nth(2, Col), xa_avl_keys_stk([Lt], nil)), Rtab0, Tnames, Rtab0),
    Ctabl = case (Ctab =:= nil orelse Ctab =:= []) of
        true -> nil;
        false -> xa_ref_lower_ctab(xa_avl_keys_stk([Ctab], nil), Ctab, Rtab1, Tnames, nil)
    end,
    Rtab2 = case (Ratab =:= nil orelse Ratab =:= []) of
        true -> Rtab1;
        false -> xa_avl_put(" ?recalias", Ratab, Rtab1)
    end,
    Rtab = case (Ctab =:= nil orelse Ctab =:= []) of
        true -> Rtab2;
        false -> xa_avl_put(" ?ctralias", Ctab, Rtab2)
    end,
    Raw2 = case (Ratab =:= nil orelse Ratab =:= []) of
        true -> Rtab0;
        false -> xa_avl_put(" ?recalias", Ratab, Rtab0)
    end,
    Raw = case (Ctab =:= nil orelse Ctab =:= []) of
        true -> Raw2;
        false -> xa_avl_put(" ?ctralias", Ctab, Raw2)
    end,
    Tnr0 = case (Ratab =:= nil orelse Ratab =:= []) of
        true -> Tnames;
        false -> xa_avl_put(" ?recalias", Ratab, Tnames)
    end,
    Tnr = case (Ctab =:= nil orelse Ctab =:= []) of
        true -> Tnr0;
        false -> xa_avl_put(" ?ctralias", Ctab, Tnr0)
    end,
    _Rcyc = xa_ref_chk_rec_cycles(Forms, Ratab, Ctab0, Tnames),
    _Tfv = xa_ref_fv_chk_type_forms(Forms, Tnames),
    _Dec = xa_ref_chk_rec_decls(Forms, Rtab, Tnames),
    _Exp = xa_ref_chk_exported(Forms, al_nth(2, Col), Rtab, Tnames),
    Rtabc = case (Ctabl =:= nil orelse Ctabl =:= []) of
        true -> Rtab1;
        false -> xa_avl_put(" ?ctralias", Ctabl, Rtab1)
    end,
    Rtabl0 = case (Ctabl =:= nil orelse Ctabl =:= []) of
        true -> Rtab;
        false -> xa_avl_put(" ?ctralias", Ctabl, Rtab)
    end,
    Rtabl = case (Ratab =:= nil orelse Ratab =:= []) of
        true -> Rtabl0;
        false ->
            xa_avl_put(
                " ?recalias",
                xa_ref_lower_ratab(xa_avl_keys_stk([Ratab], nil), Ratab, Rtabc, Tnames, nil),
                Rtabl0
            )
    end,
    [Rtab, Tnames, Rtabl, Tnr, Raw].

%% The container alias table with every target's inline element specs lowered by the lambda pass under `rtab1`, the
%% lowered refined aliases (`xa-ref-lower-rec`), as `xa-ref-lower-ratab` lowers a record alias's field specs: a `let` or
%% `lambda` binder typed `(type Vs (vec (i64 p (let (((z Even) p)) t))))` got an element check whose `z` binder was never
%% lowered, so `Even` was silently dropped. Those specs name no container or record alias (`xa-ref-chk-ctr-self`).
xa_ref_lower_ctab(Ks, Ctab, Rtab1, Tnames, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_ref_lower_ctab(
                al_cdr(Ks),
                Ctab,
                Rtab1,
                Tnames,
                xa_avl_put(al_car(Ks), xa_ref_lower_rec(xa_sb_get_val(al_car(Ks), Ctab), Rtab1, Tnames, nil), Acc)
            )
    end.

%% `rset` with every container alias of `ks` (keys of `ctab`) added whose expansion reaches a record alias
%% (`xa-ref-ctr-reaches-p`): its use expands that record's field contracts, so a record alias's field spec may not name it
%% (`xa-ref-chk-rec-self`) any more than the record alias itself, or `(type Rs (vec Rec))` let `Rec` re-enter itself.
xa_ref_ctr_rec_set(Ks, Ctab, Rset, Ratab, Tnames) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Rset;
        false -> case al_truthy(xa_ref_ctr_reaches_p([xa_sb_get_val(al_car(Ks), Ctab)], Ctab, Ratab, Tnames, nil, 0)) of
            true -> xa_ref_ctr_rec_set(al_cdr(Ks), Ctab, xa_avl_put(al_car(Ks), true, Rset), Ratab, Tnames);
            false -> xa_ref_ctr_rec_set(al_cdr(Ks), Ctab, Rset, Ratab, Tnames)
        end
    end.

%% True when a type on the worklist names a record (a record alias name or application, `xa-rec-refine-target`),
%% directly or through `(? ...)`, container key and element types, inline record field types and container alias names,
%% each alias followed once (at most 4096 steps).
xa_ref_ctr_reaches_p(Stk, Ctab, Ratab, Tnames, Seen, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 4096)) of
        true -> nil;
        false ->
            U = al_car(xa_ref_unwrap_opt(al_car(Stk), 0)),
            Nm = case (is_atom(U) andalso (not (U =:= nil orelse U =:= []))) of
                true -> xa_ref_low(U);
                false -> ""
            end,
            Ct = case ((Nm =:= "") orelse (not al_null(xa_sb_has_p(Nm, Seen)))) of
                true -> nil;
                false -> xa_sb_get_val(Nm, Ctab)
            end,
            case (al_null(xa_rec_type_p(U)) andalso (not al_null(xa_rec_refine_target(U, Ratab)))) of
                true -> true;
                false -> case (not (Ct =:= nil orelse Ct =:= [])) of
                    true -> xa_ref_ctr_reaches_p(
                        al_cons(Ct, al_cdr(Stk)),
                        Ctab,
                        Ratab,
                        Tnames,
                        xa_avl_put(Nm, true, Seen),
                        (N + 1)
                    );
                    false -> xa_ref_ctr_reaches_p(
                        xa_append_fast(xa_ref_type_kids(U, Tnames), al_cdr(Stk)),
                        Ctab,
                        Ratab,
                        Tnames,
                        Seen,
                        (N + 1)
                    )
                end
            end
    end.

%% Rejects a container alias whose inline element specs (through `(? ...)`, nested containers and inline records) name a
%% container or record alias (`ban`), itself included: the element specs are lowered once, over the refined aliases only
%% (`xa-ref-lower-ctab`), so a nested alias check there would go unlowered or re-enter the alias, as `(type Vs (vec (i64
%% p (let (((w Vs) (vec p))) t))))` does. A refined alias stays nameable, as in a record alias's field spec.
xa_ref_chk_ctr_self(Forms, Ctab, Ban, Tn) ->
    case ((Forms =:= nil orelse Forms =:= []) orelse (Ctab =:= nil orelse Ctab =:= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            (xa_ref_low2(al_car(al_car(Forms))) =:= "type") andalso
            al_truthy(xa_asm_proper_list_p(al_car(Forms))) andalso
            (xa_list_len(al_car(Forms)) =:= 3) andalso
            is_atom(al_nth(1, al_car(Forms))) andalso
            al_pairp(al_nth(2, al_car(Forms))) andalso
            (not al_null(xa_sb_has_p(xa_ref_low2(al_nth(1, al_car(Forms))), Ctab)))) of
            true -> Hit = xa_ref_rec_self_hit(xa_ref_spec_leaves([al_nth(2, al_car(Forms))], Tn, nil), Ban, Tn, nil),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_ref_chk_ctr_self(al_cdr(Forms), Ctab, Ban, Tn);
                false -> error(("Type error: refinement predicate of " ++ (xa_ref_low(al_nth(1, al_car(Forms))) ++ (" may not name the refined type alias " ++ Hit))))
            end;
            false -> xa_ref_chk_ctr_self(al_cdr(Forms), Ctab, Ban, Tn)
        end
    end.

%% Runs the free-variable check over the inline refinement specs nested inside every compound `(type Name T)` target
%% (container elements, `(? ...)`, record fields): an alias is expanded at every use site, so such a predicate may
%% name only its own binder and functions, exactly like a top-level refined alias.
xa_ref_fv_chk_type_forms(Forms, Tnames) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            (xa_ref_low(al_car(al_car(Forms))) =:= "type") andalso
            al_truthy(xa_asm_proper_list_p(al_car(Forms))) andalso
            (xa_list_len(al_car(Forms)) =:= 3) andalso
            al_pairp(al_nth(2, al_car(Forms))) andalso
            (not (xa_ref_spec_kind(al_nth(2, al_car(Forms)), Tnames, nil) =:= 2))) of
            true -> _C = xa_ref_fv_chk_type(
                [al_nth(2, al_car(Forms))],
                Tnames,
                ("type " ++ al_str(al_nth(1, al_car(Forms)))),
                0
            ),
            xa_ref_fv_chk_type_forms(al_cdr(Forms), Tnames);
            false -> xa_ref_fv_chk_type_forms(al_cdr(Forms), Tnames)
        end
    end.

%% Worklist worker of `xa-ref-fv-chk-type-forms` over one target's type nodes, bounded by a node budget.
xa_ref_fv_chk_type(Stk, Tnames, Ctx, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 4096)) of
        true -> true;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null(case (is_list(X) andalso X =/= []) of true -> xa_asm_proper_list_p(X); false -> nil end) of
                true -> xa_ref_fv_chk_type(Rem, Tnames, Ctx, (N + 1));
                false -> case (not al_null(xa_ref_ctr_parts(X, Tnames))) of
                    true -> xa_ref_fv_chk_type(xa_append_fast(al_cdr(X), Rem), Tnames, Ctx, (N + 1));
                    false -> case ((xa_list_len(X) =:= 2) andalso al_truthy(xa_rec_sym_is_p(al_car(X), "?"))) of
                        true -> xa_ref_fv_chk_type(al_cons(al_nth(1, X), Rem), Tnames, Ctx, (N + 1));
                        false -> case al_truthy(xa_rec_type_p(X)) of
                            true -> xa_ref_fv_chk_type(xa_rec_ref_scan_items(al_cdr(X), Rem), Tnames, Ctx, (N + 1));
                            false -> case (xa_ref_spec_kind(X, Tnames, nil) =:= 2) of
                                true -> _F = xa_ref_fv_chk_preds(al_cdr(al_cdr(X)), al_nth(1, X), Ctx, Tnames),
                                xa_ref_fv_chk_type(Rem, Tnames, Ctx, (N + 1));
                                false -> xa_ref_fv_chk_type(Rem, Tnames, Ctx, (N + 1))
                            end
                        end
                    end
                end
            end
    end.

%% Slot-5 mark the unit publishes for its own alias `nm`: `(refine lv ...)` when it resolves to refinement levels
%% (refined, chained, or a plain alias of a refined one), `(ctr T)` with `T` the raw container (or `(? container)`)
%% a container-alias chain ends at, or the raw record form of a record alias, when it carries a refinement; else nil.
xa_ref_own_mark(Nm, Rtab, Tnames) ->
    Lvs = xa_sb_get_val(Nm, Rtab),
    Ctgt = xa_sb_get_val(Nm, xa_sb_get_val(" ?ctralias", Rtab)),
    Cfin = case (Ctgt =:= nil orelse Ctgt =:= []) of
        true -> nil;
        false -> xa_ref_ctr_final_form(Ctgt, Rtab)
    end,
    Rtgt = xa_rec_refine_target(al_sym(Nm), xa_sb_get_val(" ?recalias", Rtab)),
    case (not (Lvs =:= nil orelse Lvs =:= [])) of
        true -> al_cons(refine, Lvs);
        false -> case ((not (Cfin =:= nil orelse Cfin =:= [])) andalso
            (not (al_car(xa_ref_ctr_parts(al_car(xa_ref_unwrap_opt(Cfin, 0)), Tnames)) =:= "uniq")) andalso
            (not al_null(xa_ref_type_pred(Cfin, '__xa_re', Rtab, Tnames, nil, ("type " ++ Nm))))) of
            true -> [ctr, Cfin];
            false -> case ((not (Rtgt =:= nil orelse Rtgt =:= [])) andalso
                (not al_null(xa_rec_refine_pred(
                    Rtgt,
                    '__xa_re',
                    Rtab,
                    Tnames,
                    nil,
                    ("type " ++ Nm),
                    xa_sb_get_val(" ?recalias", Rtab)
                )))) of
                true -> [ctr, Rtgt];
                false -> nil
            end
        end
    end.

%% Raw form a container-alias chain ends at, keeping one `(? ...)` wrapper when any link is nullable: the container
%% form, `(? container)` or `(? Name)` (a nullable refined alias) a `(ctr T)` mark publishes, or nil otherwise.
xa_ref_ctr_final_form(Tgt, Rtab) ->
    Fin = xa_ref_ctab_final(Tgt, Rtab, 0),
    Opt = xa_ref_ctab_opt_p(Tgt, Rtab, 0),
    case (al_truthy(Opt) andalso is_atom(Fin) andalso (not (Fin =:= nil orelse Fin =:= []))) of
        true -> ['?', Fin];
        false -> case al_null(xa_ref_ctr_parts(Fin, nil)) of
            true -> nil;
            false -> case al_truthy(Opt) of
                true -> ['?', Fin];
                false -> Fin
            end
        end
    end.

%% True when some link of a container-alias chain from `t0` is a nullable `(? ...)`.
xa_ref_ctab_opt_p(T0, Rtab, N) ->
    case (N > 32) of
        true -> nil;
        false -> case (al_cdr(xa_ref_unwrap_opt(T0, 0)) > 0) of
            true -> true;
            false -> case (is_atom(T0) andalso (not (T0 =:= nil orelse T0 =:= []))) of
                true -> Tgt = xa_sb_get_val(xa_ref_low(T0), xa_sb_get_val(" ?ctralias", Rtab)),
                case (Tgt =:= nil orelse Tgt =:= []) of
                    true -> nil;
                    false -> xa_ref_ctab_opt_p(Tgt, Rtab, (N + 1))
                end;
                false -> nil
            end
        end
    end.

%% Marks of the unit's own `(type Name ...)` aliases as a table name -> mark, read from the RAW forms (the
%% desugaring rewrites refined aliases into plain ones) under the foreign tables of `ifm`.
xa_ref_export_marks(Forms0, Ifm) ->
    Ft = xa_ref_foreign_tabs(Ifm, nil, nil),
    case (al_null(al_car(Ft)) andalso
        al_null(al_cdr(Ft)) andalso
        al_null(xa_ref_needs_top_p(Forms0)) andalso
        al_null(xa_ref_collect_ctr_aliases(Forms0, nil, nil))) of
        true -> nil;
        false ->
            Bt = xa_ref_build_tabs(Forms0, Ft, xa_ref_foreign_tnames(Ifm, nil)),
            xa_ref_export_loop(Forms0, al_nth(4, Bt), al_nth(1, Bt), nil)
    end.

%% Worker of `xa-ref-export-marks`.
xa_ref_export_loop(Forms, Rtab, Tnames, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (xa_ref_low(al_car(F)) =:= "type") andalso
                al_truthy(xa_asm_proper_list_p(F)) andalso
                (xa_list_len(F) =:= 3)) of
                true ->
                    Nm = string:lowercase(al_nth(0, xa_parse_type_hdr(al_nth(1, F), "Type error"))),
                    Mk = xa_ref_own_mark(Nm, Rtab, Tnames),
                    xa_ref_export_loop(
                        al_cdr(Forms),
                        Rtab,
                        Tnames,
                        case (Mk =:= nil orelse Mk =:= []) of
                            true -> Acc;
                            false -> xa_avl_put(Nm, Mk, Acc)
                        end
                    );
                false -> xa_ref_export_loop(al_cdr(Forms), Rtab, Tnames, Acc)
            end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

