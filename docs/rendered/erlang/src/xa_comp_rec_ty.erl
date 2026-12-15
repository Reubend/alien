% [Alien pure view (erlang) | 250 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_gtrec_name_p/1, xa_gtrec_term_p/1, xa_gtrec_rigid/0, xa_gtrec_lit/0, xa_gtrec_shape_loop/2, xa_gtrec_req_tag/1, xa_gtrec_shape/2, xa_gtrec_field_types/2, xa_gtrec_mk/4, xa_gtrec_shape_fields/3, xa_gtrec_zip/3, xa_gtrec_view/1, xa_gtrec_row_name/1, xa_gtrec_merge_one/4, xa_gtrec_merge_fields/3, xa_gtrec_flat_loop/6, xa_gtrec_flat/2, xa_gtrec_f_fields/1, xa_gtrec_f_open/1, xa_gtrec_f_row/1, xa_gtrec_f_rigid_p/1, xa_gtrec_of_flat/1, xa_gtrec_resolved_fix/1, xa_gtrec_field_put/5, xa_gtrec_field_del/3, xa_gtrec_raw_row/3, xa_gtrec_raw_start/4, xa_gtrec_raw_cont/5, xa_gtrec_zip_types/3, xa_gtrec_from_code/1, xa_gtrec_cmp/6, xa_gtrec_all_opt_p/1, xa_gtrec_row_occurs_p/3, xa_gtrec_unify_rr/5, xa_gtrec_neg_claim_p/2, xa_gtrec_common_type/3, xa_gtrec_push_to_one/3, xa_gtrec_open_or_any_p/1, xa_gtrec_unify_rm/5, xa_gtrec_empty_builder_p/2, xa_gtrec_unify_mr/5, xa_gtrec_unify/5, xa_gtrec_claim_pairs/3, xa_gtrec_inv_eq_push/4, xa_gtrec_req_eq_p/2, xa_gtrec_cast_bad_loop/3, xa_gtrec_row_var_p/1, xa_gtrec_cast_bad_p/2, xa_gtrec_top_rec_p/2, xa_gtrec_top_any_p/4, xa_gtrec_map_boundary_p/3, xa_gtrec_uncheck_actual_p/2, xa_gtrec_chk_binder_cast/4, xa_gtrec_join_closed/5, xa_gtrec_join_common/5, xa_gtrec_join_rr/4, xa_gtrec_join/4, xa_gtrec_op_name/1, xa_gtrec_op_arity/1, xa_gtrec_key_lit/2, xa_gtrec_empty_map_expr_p/1, xa_gtrec_op_site_p/6, xa_gtrec_err/2, xa_gtrec_no_key/3, xa_gtrec_read_type/1, xa_gtrec_join_all/4, xa_gtrec_key_union/2, xa_gtrec_lit_names/2, xa_gtrec_get_union/5, xa_gtrec_op_get/4, xa_gtrec_fits/3, xa_gtrec_op_get_or/5, xa_gtrec_bad_val/5, xa_gtrec_put_rigid_keys/5, xa_gtrec_widen_map/5, xa_gtrec_op_put/6, xa_gtrec_op_del/5, xa_gtrec_key_types/2, xa_gtrec_op_keys/2, xa_gtrec_merge_closed/4, xa_gtrec_opt_in_fields_p/2, xa_gtrec_op_merge/4, xa_gtrec_merge_widen/4, xa_gtrec_bind_widen/2, xa_gtrec_op/5, xa_gtrec_narrow_has/3, xa_gtrec_fmt_fields/3, xa_gtrec_fmt/2, xa_gtrec_why_pairs/3, xa_gtrec_why_missing/2, xa_gtrec_why_optreq/2, xa_gtrec_why_rr/3, xa_gtrec_why_neg_extra/2, xa_gtrec_why/3, xa_gtrec_raise_why/4, xa_gtrec_narrow_has_env/4, xa_air_ptw_pick_params/4, xa_air_ptw_vk/1, xa_air_ptw_vroot/1, xa_air_ptw_meet_val/2, xa_air_ptw_param_kind/2, xa_air_ptw_seed_est/3, xa_air_ptw_local_sites_ok_p/7, xa_air_ptw_wrap_checks/7, xa_air_ptw_ext_tc_set/4, xa_air_opt_br_select_fn/1, xa_air_s3_fixnum_p/1, xa_air_opt_unbox_sar_fn/1, xa_air_sbb_no_escape_p/5, xa_air_sbb_insts_uses_any_p/4, xa_air_opt_licm_cnt_opt_dconst/3, xa_air_opt_licm_drop_opt_dconst/4, xa_air_s3_try_op/5, xa_air_s3_emit_r/5, xa_air_s3_try_cmp/10, xa_air_bp_objlen_def_blk/5, xa_air_bp_apply_ins/2, xa_air_opt_bce_pair_fn/1, xa_air_r1_dom_p/4, xa_air_r1_scan_blks/7, xa_air_r1_prop_blks/6, xa_air_r1_collect_in/5, xa_air_r1_prop_bparams/5, xa_air_r1_ucnt_blks/5, xa_air_r1_shl3_var/3, xa_air_opt_r1_sar3_fn_ex/2, xa_air_opt_r1_sar3_fn/1]).

%% True for a reserved record term name (`" rec:<shape>"`).
xa_gtrec_name_p(Nm) ->
    case is_list(Nm) of
        true ->
            case (al_len(Nm) >= 6) of true -> string_eq_at(Nm, 0, " rec:"); false -> nil end;
        false -> nil
    end.

%% True for a record term `("g" " rec:<shape>" args)`.
xa_gtrec_term_p(T0) ->
    case (is_list(T0) andalso T0 =/= []) of
        true ->
            case (al_car(T0) =:= "g") of
                true ->
                    case al_pairp(al_cdr(T0)) of true -> xa_gtrec_name_p(al_nth(1, T0)); false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% Mode leaf of a record built from an annotation (rigid: unknown keys are errors).
xa_gtrec_rigid() ->
    " rec-rigid".

%% Mode leaf of a record inferred from a literal (growable by `put`).
xa_gtrec_lit() ->
    " rec-lit".

%% Appends the `:<len>:<key>:<r|o>` segment of every sorted field to the shape string `acc`.
xa_gtrec_shape_loop(Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false ->
            K = al_car(al_car(Fields)),
            xa_gtrec_shape_loop(
                al_cdr(Fields),
                (Acc ++ (":" ++ (al_str(al_len(K)) ++ (":" ++ (K ++ xa_gtrec_req_tag(al_nth(1, al_car(Fields))))))))
            )
    end.

%% Shape tag of a field's requiredness: `:r` required, `:h` required only by `has` narrowing (still deletable),
%% `:o` optional.
xa_gtrec_req_tag(Rq) ->
    case (Rq =:= has) of
        true -> ":h";
        false -> case al_truthy(Rq) of
            true -> ":r";
            false -> ":o"
        end
    end.

%% Injective shape name of a record: open flag, then each sorted key length-prefixed with its requiredness.
xa_gtrec_shape(Fields, OpenP) ->
    xa_gtrec_shape_loop(
        Fields,
        (" rec:" ++ case al_truthy(OpenP) of
            true -> "o";
            false -> "c"
        end)
    ).

%% Field types of a field list, in order.
xa_gtrec_field_types(Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_gtrec_field_types(al_cdr(Fields), al_cons(al_nth(2, al_car(Fields)), Acc))
    end.

%% Builds a record term from sorted fields `((key req type) ...)`, the open flag, the row (nil when none) and
%% the mode leaf. A row variable makes the record open.
xa_gtrec_mk(Fields, OpenP, Row, Mode) ->
    [
        "g",
        xa_gtrec_shape(
            Fields,
            case OpenP of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not (Row =:= nil orelse Row =:= []))
            end
        ),
        xa_append_fast(
            xa_gtrec_field_types(Fields, nil),
            [
                case (Row =:= nil orelse Row =:= []) of
                    true -> " rec-nil";
                    false -> Row
                end,
                Mode
            ]
        )
    ].

%% Parses the `:<len>:<key>:<r|o>` segments of a shape name from index `i` into `((key req) ...)`.
xa_gtrec_shape_fields(Nm, I, Acc) ->
    case (I >= al_len(Nm)) of
        true -> lists:reverse(Acc);
        false ->
            J = string_find(Nm, ":", (I + 1)),
            Kl = xa_parse_uint_str(al_sub(Nm, (I + 1), J), 0, 0),
            K = al_sub(Nm, (J + 1), (J + (1 + Kl))),
            Rq = al_at(Nm, (J + (2 + Kl))),
            xa_gtrec_shape_fields(
                Nm,
                (J + (3 + Kl)),
                al_cons([
                    K,
                    case (Rq =:= 114) of
                        true -> true;
                        false -> case (Rq =:= 104) of
                            true -> has;
                            false -> nil
                        end
                    end
                ], Acc)
            )
    end.

%% Zips parsed `(key req)` pairs with their argument types into fields; returns `(fields . rest-args)`.
xa_gtrec_zip(Krs, Args, Acc) ->
    case (Krs =:= nil orelse Krs =:= []) of
        true -> al_cons(lists:reverse(Acc), Args);
        false ->
            xa_gtrec_zip(
                al_cdr(Krs),
                al_cdr(Args),
                al_cons([al_car(al_car(Krs)), al_nth(1, al_car(Krs)), al_car(Args)], Acc)
            )
    end.

%% Unflattened view `(fields open-p row mode)` of a record term (`row` nil when the slot holds `" rec-nil"`).
xa_gtrec_view(T0) ->
    Nm = al_nth(1, T0),
    Z = xa_gtrec_zip(xa_gtrec_shape_fields(Nm, 6, nil), al_nth(2, T0), nil),
    Rest = al_cdr(Z),
    Row = case (is_list(Rest) andalso Rest =/= []) of
        true -> al_car(Rest);
        false -> nil
    end,
    Mode = case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
        true -> al_nth(1, Rest);
        false -> xa_gtrec_rigid()
    end,
    [
        al_car(Z),
        (al_at(Nm, 5) =:= 111),
        case (Row =:= " rec-nil") of
            true -> nil;
            false -> Row
        end,
        Mode
    ].

%% Display name of a row variable term for diagnostics.
xa_gtrec_row_name(Row) ->
    case ((is_list(Row) andalso Row =/= []) andalso (al_car(Row) =:= "tp")) of
        true -> al_str(al_nth(1, Row));
        false -> "r"
    end.

%% Inserts field `f` into sorted fields `xs`, raising the row-label clash when the key is already present.
xa_gtrec_merge_one(F, Xs, Pre, Row) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_rev_prepend(Pre, [F]);
        false -> case (al_car(F) =:= al_car(al_car(Xs))) of
            true -> error(("Type error: row " ++ (xa_gtrec_row_name(Row) ++ (" already lacks key " ++ al_car(F)))));
            false -> case al_truthy(xa_rec_str_lt(al_car(F), al_car(al_car(Xs)))) of
                true -> xa_rev_prepend(Pre, al_cons(F, Xs));
                false -> xa_gtrec_merge_one(F, al_cdr(Xs), al_cons(al_car(Xs), Pre), Row)
            end
        end
    end.

%% Merges the fields a bound row contributes into the outer fields (duplicate labels rejected).
xa_gtrec_merge_fields(Fields, Extra, Row) ->
    case (Extra =:= nil orelse Extra =:= []) of
        true -> Fields;
        false -> xa_gtrec_merge_fields(xa_gtrec_merge_one(al_car(Extra), Fields, nil, Row), al_cdr(Extra), Row)
    end.

%% Flattening worker: follows bound rows, merging their fields, until an unbound row variable, a rigid row, an
%% anonymous open tail (`any`), or the end of a closed record.
xa_gtrec_flat_loop(Fields, OpenP, Row, Mode, Subst, N) ->
    case (Row =:= nil orelse Row =:= []) of
        true -> [Fields, OpenP, nil, Mode];
        false ->
            D = xa_gtyp_deref(Row, Subst),
            case (N > 64) of
                true -> error("Type error: record row chain exceeds the type size budget");
                false -> case al_truthy(xa_gtrec_term_p(D)) of
                    true -> V = xa_gtrec_view(D),
                    xa_gtrec_flat_loop(
                        xa_gtrec_merge_fields(Fields, al_nth(0, V), Row),
                        al_nth(1, V),
                        al_nth(2, V),
                        Mode,
                        Subst,
                        (N + 1)
                    );
                    false -> case ((D =:= nil orelse D =:= []) orelse is_list(D)) of
                        true -> [Fields, true, nil, Mode];
                        false -> [Fields, true, D, Mode]
                    end
                end
            end
    end.

%% Flattened view `(fields open-p row mode)` of a record term under `subst`: bound rows are merged in, so `row` is
%% nil (closed or anonymous open) or an unbound / rigid row variable.
xa_gtrec_flat(T0, Subst) ->
    V = xa_gtrec_view(T0),
    xa_gtrec_flat_loop(al_nth(0, V), al_nth(1, V), al_nth(2, V), al_nth(3, V), Subst, 0).

%% Fields of a flattened view.
xa_gtrec_f_fields(Fv) ->
    al_nth(0, Fv).

%% True when a flattened view is open (an anonymous tail or a row variable).
xa_gtrec_f_open(Fv) ->
    case al_nth(1, Fv) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_null(al_nth(2, Fv)))
    end.

%% Row variable of a flattened view, or nil.
xa_gtrec_f_row(Fv) ->
    al_nth(2, Fv).

%% True when a flattened view comes from an annotation (rigid mode).
xa_gtrec_f_rigid_p(Fv) ->
    (not (al_nth(3, Fv) =:= " rec-lit")).

%% Rebuilds a term from a flattened view.
xa_gtrec_of_flat(Fv) ->
    xa_gtrec_mk(al_nth(0, Fv), al_nth(1, Fv), al_nth(2, Fv), al_nth(3, Fv)).

%% Normalizes a resolved record term (every row already substituted) into one flat term, so `xa-gtyp-resolve-eval`
%% never leaves a record nested in another's row slot; any other term is returned unchanged.
xa_gtrec_resolved_fix(T0) ->
    case (al_truthy(xa_gtrec_term_p(T0)) andalso
        al_truthy(xa_gtrec_term_p(al_nth(2, xa_gtrec_view(T0))))) of
        true -> xa_gtrec_of_flat(xa_gtrec_flat(T0, nil));
        false -> T0
    end.

%% Fields with the entry of key `k` replaced (or inserted) by `(k req tp)`.
xa_gtrec_field_put(Fields, K, Req, Tp, Pre) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> xa_rev_prepend(Pre, [[K, Req, Tp]]);
        false -> case (al_car(al_car(Fields)) =:= K) of
            true -> xa_rev_prepend(Pre, al_cons([K, Req, Tp], al_cdr(Fields)));
            false -> case al_truthy(xa_rec_str_lt(K, al_car(al_car(Fields)))) of
                true -> xa_rev_prepend(Pre, al_cons([K, Req, Tp], Fields));
                false -> xa_gtrec_field_put(al_cdr(Fields), K, Req, Tp, al_cons(al_car(Fields), Pre))
            end
        end
    end.

%% Fields without key `k`.
xa_gtrec_field_del(Fields, K, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(al_car(Fields)) =:= K) of
            true -> xa_rev_prepend(Acc, al_cdr(Fields));
            false -> xa_gtrec_field_del(al_cdr(Fields), K, al_cons(al_car(Fields), Acc))
        end
    end.

%% Row term of a raw row variable name: its binding in `tmap` (an instantiated variable at a call site, a skolem in
%% its own body, `xa-gtyp-lr-get`), else a rigid `("tp" r)` when it is a declared type parameter, else nil (anonymous).
xa_gtrec_raw_row(Rv, Tmap, St0) ->
    case (Rv =:= nil orelse Rv =:= []) of
        true -> nil;
        false ->
            Hit = xa_gtyp_lr_get(Rv, Tmap),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> al_cdr(Hit);
                false -> case al_truthy(xa_sb_has_p(Rv, xa_sb_get_val(" ?all_tparams", St0))) of
                    true -> ["tp", Rv];
                    false -> nil
                end
            end
    end.

%% Starts evaluating a raw record annotation: parses it, then evaluates each field type through the raw
%% evaluator's frame kind 11 (`xa-gtrec-raw-cont`), building `("g" " rec:<shape>" ...)` in rigid mode.
xa_gtrec_raw_start(Rawt, Tmap, St0, Kstk) ->
    Pr = xa_rec_parse(Rawt),
    Fields = xa_rec_p_fields(Pr),
    Row = xa_gtrec_raw_row(xa_rec_p_row(Pr), Tmap, St0),
    OpenP = xa_rec_p_open(Pr),
    case (Fields =:= nil orelse Fields =:= []) of
        true -> xa_gtyp_raw_cont(xa_gtrec_mk(nil, OpenP, Row, xa_gtrec_rigid()), Tmap, St0, Kstk);
        false ->
            xa_gtyp_raw_eval(
                al_nth(2, al_car(Fields)),
                Tmap,
                St0,
                al_cons([11, Fields, nil, al_cdr(Fields), OpenP, Row], Kstk)
            )
    end.

%% Frame kind 11 of `xa-gtyp-raw-cont`: records the evaluated type of the current field and either evaluates the
%% next field type or assembles the record term.
xa_gtrec_raw_cont(Val, Tmap, St0, Fr, Rem) ->
    Done = al_cons(Val, al_nth(2, Fr)),
    Todo = al_nth(3, Fr),
    case (Todo =:= nil orelse Todo =:= []) of
        true ->
            xa_gtyp_raw_cont(
                xa_gtrec_mk(
                    xa_gtrec_zip_types(al_nth(1, Fr), lists:reverse(Done), nil),
                    al_nth(4, Fr),
                    al_nth(5, Fr),
                    xa_gtrec_rigid()
                ),
                Tmap,
                St0,
                Rem
            );
        false ->
            xa_gtyp_raw_eval(
                al_nth(2, al_car(Todo)),
                Tmap,
                St0,
                al_cons([11, al_nth(1, Fr), Done, al_cdr(Todo), al_nth(4, Fr), al_nth(5, Fr)], Rem)
            )
    end.

%% Pairs parsed raw fields `(key req rawT)` with their evaluated types.
xa_gtrec_zip_types(Fields, Ts, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_gtrec_zip_types(
                al_cdr(Fields),
                al_cdr(Ts),
                al_cons([al_car(al_car(Fields)), al_nth(1, al_car(Fields)), al_car(Ts)], Acc)
            )
    end.

%% Generic term of a record mono code (`"rec:<canon>"`), for signatures the checker reads from the mono table.
xa_gtrec_from_code(C) ->
    xa_gtyp_raw_eval(xa_rec_code_tree(C), nil, nil, nil).

%% Walks two sorted field lists (actual `as`, expected `es`) into `(ok pairs extra-actual missing-expected)`;
%% `ok` turns nil when an expected required key is only optional in the actual.
xa_gtrec_cmp(As, Es, Ok, Pairs, Extra, Missing) ->
    case ((As =:= nil orelse As =:= []) andalso (Es =:= nil orelse Es =:= [])) of
        true -> [Ok, Pairs, lists:reverse(Extra), lists:reverse(Missing)];
        false -> case ((Es =:= nil orelse Es =:= []) orelse
            ((not (As =:= nil orelse As =:= [])) andalso
                al_truthy(xa_rec_str_lt(al_car(al_car(As)), al_car(al_car(Es)))))) of
            true -> xa_gtrec_cmp(al_cdr(As), Es, Ok, Pairs, al_cons(al_car(As), Extra), Missing);
            false -> case ((As =:= nil orelse As =:= []) orelse
                al_truthy(xa_rec_str_lt(al_car(al_car(Es)), al_car(al_car(As))))) of
                true -> xa_gtrec_cmp(As, al_cdr(Es), Ok, Pairs, Extra, al_cons(al_car(Es), Missing));
                false -> A = al_car(As),
                E = al_car(Es),
                xa_gtrec_cmp(
                    al_cdr(As),
                    al_cdr(Es),
                    case al_truthy(Ok) of
                        true ->
                            case al_null(al_nth(1, E)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    al_nth(1, A)
                            end;
                        false -> nil
                    end,
                    al_cons(al_cons(al_nth(2, A), al_nth(2, E)), Pairs),
                    Extra,
                    Missing
                )
            end
        end
    end.

%% True when every field of `fs` is optional.
xa_gtrec_all_opt_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false -> case al_truthy(al_nth(1, al_car(Fs))) of
            true -> nil;
            false -> xa_gtrec_all_opt_p(al_cdr(Fs))
        end
    end.

%% True when unbound row variable `rv` occurs in the actual's field types or row.
xa_gtrec_row_occurs_p(Rv, Fa, Subst) ->
    case (is_list(Rv) andalso Rv =/= []) of
        true ->
            case (al_car(Rv) =:= "uv") of
                true ->
                    xa_gtyp_occurs_p(
                        al_nth(1, Rv),
                        al_cons(case al_null(xa_gtrec_f_row(Fa)) of
                            true -> " rec-nil";
                            false -> xa_gtrec_f_row(Fa)
                        end, xa_gtrec_field_types(xa_gtrec_f_fields(Fa), nil)),
                        Subst
                    );
                false -> nil
            end;
        false -> nil
    end.

%% Record-against-record subtyping (Section 4.3): width rules for closed / open / row-polymorphic expected
%% records, optional-key rules, row binding (a rigid row absorbs no label), then covariant field pairs. An extra
%% actual field owing a negative effect claim is never forgotten: neither an anonymous `&open` tail nor a row
%% variable (whose generic body may widen it to a map) may absorb it, so the tail of every open record owes none.
xa_gtrec_unify_rr(Fa, Fe, Rem, Subst, N) ->
    C = xa_gtrec_cmp(xa_gtrec_f_fields(Fa), xa_gtrec_f_fields(Fe), true, nil, nil, nil),
    Extra = al_nth(2, C),
    Missing = al_nth(3, C),
    AOpen = xa_gtrec_f_open(Fa),
    Erow = xa_gtrec_f_row(Fe),
    Arow = xa_gtrec_f_row(Fa),
    case al_null(al_nth(0, C)) of
        true -> al_cons(nil, Subst);
        false -> case al_null(xa_gtrec_all_opt_p(Missing)) of
            true -> al_cons(nil, Subst);
            false -> case ((not (Missing =:= nil orelse Missing =:= [])) andalso al_truthy(AOpen)) of
                true -> al_cons(nil, Subst);
                false -> case (al_null(xa_gtrec_f_open(Fe)) andalso
                    (al_truthy(AOpen) orelse (not (Extra =:= nil orelse Extra =:= [])))) of
                    true -> al_cons(nil, Subst);
                    false -> case al_truthy(xa_gtrec_neg_claim_p(Extra, Subst)) of
                        true -> al_cons(nil, Subst);
                        false -> case (Erow =:= nil orelse Erow =:= []) of
                            true -> xa_gtyp_unify_loop_n(xa_obj_wasm_bs(al_nth(1, C), Rem), Subst, N);
                            false -> case (al_car(Erow) =:= "uv") of
                                true -> case al_truthy(xa_gtrec_row_occurs_p(Erow, Fa, Subst)) of
                                    true -> al_cons(nil, Subst);
                                    false ->
                                        xa_gtyp_unify_loop_n(
                                            xa_obj_wasm_bs(al_nth(1, C), Rem),
                                            xa_avl_put(
                                                xa_gtyp_uv_key(al_nth(1, Erow)),
                                                xa_gtrec_mk(Extra, al_nth(1, Fa), Arow, al_nth(3, Fa)),
                                                Subst
                                            ),
                                            N
                                        )
                                end;
                                false -> case ((Extra =:= nil orelse Extra =:= []) andalso
                                    (not (Arow =:= nil orelse Arow =:= [])) andalso
                                    (xa_gtyp_deref(Arow, Subst) =:= Erow)) of
                                    true -> xa_gtyp_unify_loop_n(xa_obj_wasm_bs(al_nth(1, C), Rem), Subst, N);
                                    false -> al_cons(nil, Subst)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when some field type of a record makes a NEGATIVE effect claim, which widening to a map would erase.
xa_gtrec_neg_claim_p(Fields, Subst) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_eff_claim_neg_p(al_nth(2, al_car(Fields)), Subst)) of
            true -> true;
            false -> xa_gtrec_neg_claim_p(al_cdr(Fields), Subst)
        end
    end.

%% Common type of all field types when they are equal, closing heterogeneous closed records carrying typed `(pid M)`
%% protocols to `(or ...)` so widening to `(map sym V)` cannot erase them, else nil (gradual `any`).
xa_gtrec_common_type(Fields, Subst, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false -> case (Acc =:= none) of
            true -> xa_gtrec_common_type_close(Fields, Subst);
            false -> xa_gtrec_common_type_loop(Fields, Subst, Acc)
        end
    end.

%% Pushes `(field-type . v)` for every field.
xa_gtrec_push_to_one(Fields, V, Rem) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Rem;
        false -> xa_gtrec_push_to_one(al_cdr(Fields), V, al_cons(al_cons(al_nth(2, al_car(Fields)), V), Rem))
    end.

%% True when a type is unknown or an unbound unification variable.
xa_gtrec_open_or_any_p(D) ->
    ((D =:= nil orelse D =:= []) orelse
        ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "uv"))).

%% Record actual against a non-record expected type: widening to bare `map` (and `any`), to `(map K V)` for closed
%% records (`sym <: K`, fields `<: V`), to `(map any any)` only for open ones, never when a field makes a negative
%% effect claim.
xa_gtrec_unify_rm(T1, T2, Rem, Subst, N) ->
    Fa = xa_gtrec_flat(T1, Subst),
    Fs = xa_gtrec_f_fields(Fa),
    case al_truthy(xa_gtrec_neg_claim_p(Fs, Subst)) of
        true -> al_cons(nil, Subst);
        false -> case (T2 =:= "map") of
            true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
            false -> case ((is_list(T2) andalso T2 =/= []) andalso
                ((al_car(T2) =:= "g") orelse (al_car(T2) =:= "m")) andalso
                (al_nth(1, T2) =:= "map") andalso
                (xa_list_len(al_nth(2, T2)) =:= 2)) of
                true -> Dk = xa_gtyp_deref(al_nth(0, al_nth(2, T2)), Subst),
                Dv = xa_gtyp_deref(al_nth(1, al_nth(2, T2)), Subst),
                case al_truthy(xa_gtrec_f_open(Fa)) of
                    true -> case (al_truthy(xa_gtrec_open_or_any_p(Dk)) andalso al_truthy(xa_gtrec_open_or_any_p(Dv))) of
                        true -> xa_gtyp_unify_loop_n([al_cons(nil, Dk) | al_cons(al_cons(nil, Dv), Rem)], Subst, N);
                        false -> al_cons(nil, Subst)
                    end;
                    false -> case ((is_list(Dv) andalso Dv =/= []) andalso (al_car(Dv) =:= "uv")) of
                        true -> Ct = xa_gtrec_common_type(Fs, Subst, none),
                        xa_gtyp_unify_loop_n(
                            al_cons(al_cons("sym", Dk), Rem),
                            xa_avl_put(
                                xa_gtyp_uv_key(al_nth(1, Dv)),
                                case (Ct =:= none) of
                                    true -> nil;
                                    false -> Ct
                                end,
                                Subst
                            ),
                            N
                        );
                        false -> xa_gtyp_unify_loop_n(al_cons(al_cons("sym", Dk), xa_gtrec_push_to_one(Fs, Dv, Rem)), Subst, N)
                    end
                end;
                false -> al_cons(nil, Subst)
            end
        end
    end.

%% True for an empty inferred map builder `("m" "map" (uv uv))` (a fresh `(make-map)`), which is exactly the
%% closed empty record.
xa_gtrec_empty_builder_p(T1, Subst) ->
    case (is_list(T1) andalso T1 =/= []) of
        true ->
            case (al_car(T1) =:= "m") of
                true ->
                    case (al_nth(1, T1) =:= "map") of
                        true ->
                            case (xa_list_len(al_nth(2, T1)) =:= 2) of
                                true ->
                                    case al_truthy(xa_gtrec_open_or_any_p(xa_gtyp_deref(al_nth(0, al_nth(2, T1)), Subst))) of
                                        true ->
                                            xa_gtrec_open_or_any_p(xa_gtyp_deref(al_nth(1, al_nth(2, T1)), Subst));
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

%% Non-record actual against an expected record nested inside a type: an empty builder is the closed empty record;
%% anything else (a bare or typed map) proves no key and is rejected. A bare `map` is accepted only at a top-level
%% guarded boundary (`xa-gtrec-map-boundary-p`, from `xa-gtyp-unify-one`).
xa_gtrec_unify_mr(T1, T2, Rem, Subst, N) ->
    case al_truthy(xa_gtrec_empty_builder_p(T1, Subst)) of
        true -> xa_gtrec_unify_rr([nil, nil, nil, " rec-lit"], xa_gtrec_flat(T2, Subst), Rem, Subst, N);
        false -> al_cons(nil, Subst)
    end.

%% Entry of `xa-gtyp-unify-loop-n` when either side is a record (`t1` actual, `t2` expected, both dereferenced).
xa_gtrec_unify(T1, T2, Rem, Subst, N) ->
    case (al_truthy(xa_gtrec_term_p(T1)) andalso al_truthy(xa_gtrec_term_p(T2))) of
        true -> xa_gtrec_unify_rr(xa_gtrec_flat(T1, Subst), xa_gtrec_flat(T2, Subst), Rem, Subst, N);
        false -> case al_truthy(xa_gtrec_term_p(T1)) of
            true -> xa_gtrec_unify_rm(T1, T2, Rem, Subst, N);
            false -> xa_gtrec_unify_mr(T1, T2, Rem, Subst, N)
        end
    end.

%% Key-paired children of two record terms for the any-against-claim walk (`xa-gtyp-any-claim-push`): records of
%% different shapes pair field types by key, never by position, and share their row slots.
xa_gtrec_claim_pairs(A, B, Rem) ->
    Va = xa_gtrec_view(A),
    Vb = xa_gtrec_view(B),
    C = xa_gtrec_cmp(al_nth(0, Va), al_nth(0, Vb), true, nil, nil, nil),
    Rows = case ((not al_null(al_nth(2, Va))) andalso (not al_null(al_nth(2, Vb)))) of
        true -> al_cons(al_cons(al_nth(2, Va), al_nth(2, Vb)), Rem);
        false -> Rem
    end,
    xa_obj_wasm_bs(al_nth(1, C), Rows).

%% Invariant (`(pid ...)`) equality of two records: same keys, requiredness and openness, identical row, field
%% types compared pairwise; returns the extended worklist or `'fail`. The mode leaf is ignored, so a literal record
%% meets the same declared record.
xa_gtrec_inv_eq_push(A, B, Subst, Rem) ->
    Fa = xa_gtrec_flat(A, Subst),
    Fb = xa_gtrec_flat(B, Subst),
    C = xa_gtrec_cmp(xa_gtrec_f_fields(Fa), xa_gtrec_f_fields(Fb), true, nil, nil, nil),
    Ra = xa_gtrec_f_row(Fa),
    Rb = xa_gtrec_f_row(Fb),
    case (al_truthy(al_nth(0, C)) andalso
        al_null(al_nth(2, C)) andalso
        al_null(al_nth(3, C)) andalso
        (xa_gtrec_f_open(Fa) =:= xa_gtrec_f_open(Fb)) andalso
        al_truthy(xa_gtrec_req_eq_p(xa_gtrec_f_fields(Fa), xa_gtrec_f_fields(Fb))) andalso
        ((Ra =:= Rb) orelse
            ((is_list(Ra) andalso Ra =/= []) andalso (al_car(Ra) =:= "uv")) orelse
            ((is_list(Rb) andalso Rb =/= []) andalso (al_car(Rb) =:= "uv")))) of
        true -> xa_obj_wasm_bs(al_nth(1, C), Rem);
        false -> fail
    end.

%% True when two key-equal sorted field lists agree on requiredness.
xa_gtrec_req_eq_p(As, Bs) ->
    case ((As =:= nil orelse As =:= []) orelse (Bs =:= nil orelse Bs =:= [])) of
        true -> true;
        false -> case (not (al_null(al_nth(1, al_car(As))) =:= al_null(al_nth(1, al_car(Bs))))) of
            true -> nil;
            false -> xa_gtrec_req_eq_p(al_cdr(As), al_cdr(Bs))
        end
    end.

%% Explicit-stack test that a type holds a record somewhere an unchecked value would forge it: a record with a
%% named row (at any depth, even directly at a guarded boundary), or any record nested inside a container (whose
%% shallow guard never checks elements, length-indexed vectors included) or returned by a function type (a `functionp`
%% guard never checks results). `(? record)` at the top keeps the boundary guard and is allowed, and a `(pid M)` holds
%% no message value (its senders are checked), so it is not a container here.
xa_gtrec_cast_bad_loop(Stk, Subst, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 4096)) of
        true -> nil;
        false ->
            T0 = xa_gtyp_deref(al_car(al_car(Stk)), Subst),
            Inside = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            case al_truthy(xa_gtrec_term_p(T0)) of
                true -> Fv = xa_gtrec_flat(T0, Subst),
                case (al_truthy(Inside) orelse
                    al_truthy(xa_gtrec_row_var_p(al_nth(2, xa_gtrec_view(T0)))) orelse
                    (not al_null(xa_gtrec_f_row(Fv)))) of
                    true -> true;
                    false ->
                        xa_gtrec_cast_bad_loop(
                            xa_nt_gref_push_pol(xa_gtrec_field_types(xa_gtrec_f_fields(Fv), nil), nil, Rem),
                            Subst,
                            (N + 1)
                        )
                end;
                false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "?")) of
                    true -> xa_gtrec_cast_bad_loop(al_cons(al_cons(al_nth(1, T0), Inside), Rem), Subst, (N + 1));
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "g") andalso (al_nth(1, T0) =:= "pid")) of
                        true -> xa_gtrec_cast_bad_loop(Rem, Subst, (N + 1));
                        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "vn")) of
                            true -> xa_gtrec_cast_bad_loop(al_cons(al_cons(al_nth(2, T0), true), Rem), Subst, (N + 1));
                            false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) of
                                true -> xa_gtrec_cast_bad_loop(al_cons(al_cons(al_nth(2, T0), true), Rem), Subst, (N + 1));
                                false -> case ((is_list(T0) andalso T0 =/= []) andalso
                                    ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m") orelse (al_car(T0) =:= "h"))) of
                                    true -> xa_gtrec_cast_bad_loop(
                                        xa_nt_gref_push_pol(
                                            case (al_car(T0) =:= "h") of
                                                true -> xa_gtyp_het_elems(T0);
                                                false -> al_nth(2, T0)
                                            end,
                                            true,
                                            Rem
                                        ),
                                        Subst,
                                        (N + 1)
                                    );
                                    false -> case ((is_list(T0) andalso T0 =/= []) andalso
                                        ((al_car(T0) =:= "or") orelse (al_car(T0) =:= "values"))) of
                                        true -> xa_gtrec_cast_bad_loop(xa_nt_gref_push_pol(al_nth(1, T0), Inside, Rem), Subst, (N + 1));
                                        false -> xa_gtrec_cast_bad_loop(Rem, Subst, (N + 1))
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when a record's row slot holds a row variable term (instantiated or rigid), whatever it is bound to: the
%% cast checks run after an unknown actual already bound open variables to `any`.
xa_gtrec_row_var_p(Row) ->
    ((is_list(Row) andalso Row =/= []) andalso
        ((al_car(Row) =:= "uv") orelse (al_car(Row) =:= "tp"))).

%% True when no unknown value may be cast to `t2` even at a guarded boundary (a named row, or a record nested in
%% a container); joined into `xa-gtyp-eff-cast-bad-p`.
xa_gtrec_cast_bad_p(T2, Subst) ->
    xa_gtrec_cast_bad_loop([[T2]], Subst, 0).

%% True when a declared type holds a record at the top (directly, nullable, or as a union member), the binder
%% positions that reject an implicit cast.
xa_gtrec_top_rec_p(Declt, Subst) ->
    xa_gtrec_top_any_p([Declt], Subst, rec, 0).

%% Explicit-stack test that some member of the types in `stk`, looking through `?` and `or`, is a record (`what`
%% `'rec`) or an unchecked map-like actual (`'unchecked`: unknown, bare `map`, or a typed/inferred map).
xa_gtrec_top_any_p(Stk, Subst, What, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 256)) of
        true -> nil;
        false ->
            D = xa_gtyp_deref(al_car(Stk), Subst),
            case ((What =:= rec) andalso al_truthy(xa_gtrec_term_p(D))) of
                true -> true;
                false -> case ((What =:= unchecked) andalso
                    ((D =:= nil orelse D =:= []) orelse
                        (D =:= "map") orelse
                        ((is_list(D) andalso D =/= []) andalso
                            ((al_car(D) =:= "g") orelse (al_car(D) =:= "m")) andalso
                            (al_nth(1, D) =:= "map")))) of
                    true -> true;
                    false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "?")) of
                        true -> xa_gtrec_top_any_p(al_cons(al_nth(1, D), al_cdr(Stk)), Subst, What, (N + 1));
                        false -> case al_truthy(xa_gtyp_or_p(D)) of
                            true -> xa_gtrec_top_any_p(xa_append_fast(al_nth(1, D), al_cdr(Stk)), Subst, What, (N + 1));
                            false -> xa_gtrec_top_any_p(al_cdr(Stk), Subst, What, (N + 1))
                        end
                    end
                end
            end
    end.

%% True when a bare `map` (or `(? map)`) actual meets a record (or `(? record)`) at a top-level guarded boundary
%% (parameter, return or struct field): the runtime predicate checks it, so the gradual cast is allowed there.
xa_gtrec_map_boundary_p(T1, T2, Subst) ->
    D1 = xa_gtyp_deref(T1, Subst),
    D2 = xa_gtyp_deref(T2, Subst),
    case ((D1 =:= "map") orelse
        ((is_list(D1) andalso D1 =/= []) andalso
            (al_car(D1) =:= "?") andalso
            (xa_gtyp_deref(al_nth(1, D1), Subst) =:= "map"))) of
        true ->
            case (al_truthy(xa_gtrec_term_p(D2)) orelse
                ((is_list(D2) andalso D2 =/= []) andalso
                    (al_car(D2) =:= "?") andalso
                    al_truthy(xa_gtrec_term_p(xa_gtyp_deref(al_nth(1, D2), Subst))))) of
                true ->
                    al_null(xa_gtyp_eff_cast_bad_p(D2, Subst));
                false -> nil
            end;
        false -> nil
    end.

%% True for an actual a record binder cannot accept without a runtime guard: unknown, a bare `map`, or a typed or
%% inferred non-record map, also as a nullable or union member.
xa_gtrec_uncheck_actual_p(Cval, Subst) ->
    case al_null(xa_gtyp_deref(Cval, Subst)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_gtrec_top_any_p([Cval], Subst, unchecked, 0)
    end.

%% Rejects an implicit cast of an unchecked value into a record at an unguarded binder (`let`, `bind`, `setq`):
%% only parameters, returns and struct fields carry the runtime guard a cast needs.
xa_gtrec_chk_binder_cast(Cval, Declt, Subst, What) ->
    case (al_truthy(xa_gtrec_top_rec_p(Declt, Subst)) andalso
        al_truthy(xa_gtrec_uncheck_actual_p(Cval, Subst))) of
        true -> error(("Type error: cannot cast an untyped value into (record ...) at a " ++ (What ++ "; pass it through a typed function parameter")));
        false -> true
    end.

%% Joins the fields of two closed records: union of keys, a key on one side only (or optional on either) optional,
%% field types joined. Returns `(fields . dyn)`.
xa_gtrec_join_closed(As, Bs, Dyn, StrictP, Acc) ->
    case ((As =:= nil orelse As =:= []) andalso (Bs =:= nil orelse Bs =:= [])) of
        true -> al_cons(lists:reverse(Acc), Dyn);
        false -> case ((Bs =:= nil orelse Bs =:= []) orelse
            ((not (As =:= nil orelse As =:= [])) andalso
                al_truthy(xa_rec_str_lt(al_car(al_car(As)), al_car(al_car(Bs)))))) of
            true -> xa_gtrec_join_closed(
                al_cdr(As),
                Bs,
                Dyn,
                StrictP,
                al_cons([al_car(al_car(As)), nil, al_nth(2, al_car(As))], Acc)
            );
            false -> case ((As =:= nil orelse As =:= []) orelse
                al_truthy(xa_rec_str_lt(al_car(al_car(Bs)), al_car(al_car(As))))) of
                true -> xa_gtrec_join_closed(
                    As,
                    al_cdr(Bs),
                    Dyn,
                    StrictP,
                    al_cons([al_car(al_car(Bs)), nil, al_nth(2, al_car(Bs))], Acc)
                );
                false -> Jr = xa_gtyp_join2_strict(al_nth(2, al_car(As)), al_nth(2, al_car(Bs)), Dyn, StrictP),
                xa_gtrec_join_closed(
                    al_cdr(As),
                    al_cdr(Bs),
                    al_cdr(Jr),
                    StrictP,
                    al_cons([
                        al_car(al_car(As)),
                        case (al_truthy(al_nth(1, al_car(As))) andalso al_truthy(al_nth(1, al_car(Bs)))) of
                            true -> true;
                            false -> nil
                        end,
                        al_car(Jr)
                    ], Acc)
                )
            end
        end
    end.

%% Joins the common explicit keys of two records with an open side (keys on one side only drop into the open tail).
xa_gtrec_join_common(As, Bs, Dyn, StrictP, Acc) ->
    case ((As =:= nil orelse As =:= []) orelse (Bs =:= nil orelse Bs =:= [])) of
        true -> al_cons(lists:reverse(Acc), Dyn);
        false -> case al_truthy(xa_rec_str_lt(al_car(al_car(As)), al_car(al_car(Bs)))) of
            true -> xa_gtrec_join_common(al_cdr(As), Bs, Dyn, StrictP, Acc);
            false -> case al_truthy(xa_rec_str_lt(al_car(al_car(Bs)), al_car(al_car(As)))) of
                true -> xa_gtrec_join_common(As, al_cdr(Bs), Dyn, StrictP, Acc);
                false -> Jr = xa_gtyp_join2_strict(al_nth(2, al_car(As)), al_nth(2, al_car(Bs)), Dyn, StrictP),
                xa_gtrec_join_common(
                    al_cdr(As),
                    al_cdr(Bs),
                    al_cdr(Jr),
                    StrictP,
                    al_cons([
                        al_car(al_car(As)),
                        case (al_truthy(al_nth(1, al_car(As))) andalso al_truthy(al_nth(1, al_car(Bs)))) of
                            true -> true;
                            false -> nil
                        end,
                        al_car(Jr)
                    ], Acc)
                )
            end
        end
    end.

%% Join of two records (Section 4.3): closed with closed over the union of keys; with an open side over the common
%% keys, keeping a row only when both rows are the same variable and no key was dropped (a dropped key would let the
%% shared row later claim it at another type). Mode is rigid iff both are rigid. Never fails.
xa_gtrec_join_rr(D1, D2, Dyn, StrictP) ->
    F1 = xa_gtrec_flat(D1, al_car(Dyn)),
    F2 = xa_gtrec_flat(D2, al_car(Dyn)),
    Mode = case (al_truthy(xa_gtrec_f_rigid_p(F1)) andalso al_truthy(xa_gtrec_f_rigid_p(F2))) of
        true -> xa_gtrec_rigid();
        false -> xa_gtrec_lit()
    end,
    case (al_null(xa_gtrec_f_open(F1)) andalso al_null(xa_gtrec_f_open(F2))) of
        true ->
            Jr = xa_gtrec_join_closed(xa_gtrec_f_fields(F1), xa_gtrec_f_fields(F2), Dyn, StrictP, nil),
            al_cons(xa_gtrec_mk(al_car(Jr), nil, nil, Mode), al_cdr(Jr));
        false ->
            Jr_1 = xa_gtrec_join_common(xa_gtrec_f_fields(F1), xa_gtrec_f_fields(F2), Dyn, StrictP, nil),
            R1 = xa_gtrec_f_row(F1),
            Nj = xa_list_len(al_car(Jr_1)),
            Row = case ((not (R1 =:= nil orelse R1 =:= [])) andalso
                (R1 =:= xa_gtrec_f_row(F2)) andalso
                (Nj =:= xa_list_len(xa_gtrec_f_fields(F1))) andalso
                (Nj =:= xa_list_len(xa_gtrec_f_fields(F2)))) of
                true -> R1;
                false -> nil
            end,
            al_cons(xa_gtrec_mk(al_car(Jr_1), true, Row, Mode), al_cdr(Jr_1))
    end.

%% Join of a record with any other type: two records join structurally; a record with a map widens to bare `map`;
%% with a closed union it joins into the union (as does a record whose fields make a negative effect claim, which
%% widening would erase); anything else is gradual `any`, exactly as the map literal a record
%% literal replaces joined before Wave-T15 (so `(if c 'streamed (map ':streamed t))` keeps compiling).
xa_gtrec_join(D1, D2, Dyn, StrictP) ->
    case (al_truthy(xa_gtrec_term_p(D1)) andalso al_truthy(xa_gtrec_term_p(D2))) of
        true -> xa_gtrec_join_rr(D1, D2, Dyn, StrictP);
        false -> case al_truthy(xa_gtrec_neg_claim_p(
            xa_gtrec_f_fields(
                xa_gtrec_flat(
                    case al_truthy(xa_gtrec_term_p(D1)) of
                        true -> D1;
                        false -> D2
                    end,
                    al_car(Dyn)
                )
            ),
            al_car(Dyn)
        )) of
            true -> al_cons(xa_gtyp_mk_or_in([D1, D2], al_car(Dyn)), Dyn);
            false -> case ((D1 =:= "map") orelse (D2 =:= "map")) of
                true -> al_cons("map", Dyn);
                false -> case (((is_list(D1) andalso D1 =/= []) andalso
                        ((al_car(D1) =:= "g") orelse (al_car(D1) =:= "m")) andalso
                        (al_nth(1, D1) =:= "map")) orelse
                    ((is_list(D2) andalso D2 =/= []) andalso
                        ((al_car(D2) =:= "g") orelse (al_car(D2) =:= "m")) andalso
                        (al_nth(1, D2) =:= "map"))) of
                    true -> al_cons("map", Dyn);
                    false -> case (al_truthy(xa_gtyp_or_p(D1)) orelse al_truthy(xa_gtyp_or_p(D2))) of
                        true -> al_cons(xa_gtyp_mk_or_in([D1, D2], al_car(Dyn)), Dyn);
                        false -> al_cons(nil, Dyn)
                    end
                end
            end
        end
    end.

%% Record operation a (builtin-resolved) call name denotes, or nil.
xa_gtrec_op_name(Hn) ->
    case al_truthy(xa_str_in(Hn, "get", "map-get")) of
        true -> "get";
        false -> case al_truthy(xa_str_in(Hn, "get-or", "map-get-or")) of
            true -> "get-or";
            false -> case al_truthy(xa_str_in(Hn, "has", "map-has")) of
                true -> "has";
                false -> case al_truthy(xa_str_in(Hn, "put", "map-put")) of
                    true -> "put";
                    false -> case al_truthy(xa_str_in(Hn, "del", "map-del")) of
                        true -> "del";
                        false -> case al_truthy(xa_str_in(Hn, "len", "map-len")) of
                            true -> "len";
                            false -> case (Hn =:= "map-keys") of
                                true -> "keys";
                                false -> case (Hn =:= "map-merge") of
                                    true -> "merge";
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Arity each record operation takes.
xa_gtrec_op_arity(Op) ->
    case al_truthy(xa_str_in(Op, "get", "has", "del", "merge")) of
        true -> 2;
        false -> case al_truthy(xa_str_in(Op, "get-or", "put")) of
            true -> 3;
            false -> 1
        end
    end.

%% Keyword name a key's type pins (`"sym::host"` -> `":host"`), else nil.
xa_gtrec_key_lit(Kt, Subst) ->
    D = xa_gtyp_deref(Kt, Subst),
    case (al_truthy(xa_sym_lit_p(D)) andalso
        (al_len(xa_sym_lit_name(D)) > 1) andalso
        (al_at(xa_sym_lit_name(D), 0) =:= 58)) of
        true -> xa_sym_lit_name(D);
        false -> nil
    end.

%% True for an empty map literal `(make-map)` / `(map)` (unshadowed spelling), the start of a literal chain.
xa_gtrec_empty_map_expr_p(E) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case al_null(al_cdr(E)) of
                true ->
                    case is_atom(al_car(E)) of
                        true ->
                            xa_str_in(xa_bi_name(al_str(al_car(E))), "make-map", "map");
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when a call is a record operation site: a record operation of the right arity whose map argument is a
%% record, or the first `put` of a keyword-key literal chain. `user-p` marks a user definition of the name.
xa_gtrec_op_site_p(Hn, Argc, ArgsOrig, ArgVals, UserP, Subst) ->
    Op = xa_gtrec_op_name(xa_bi_name(Hn)),
    case (not (Op =:= nil orelse Op =:= [])) of
        true ->
            case (UserP =:= nil orelse UserP =:= []) of
                true ->
                    case (Argc =:= xa_gtrec_op_arity(Op)) of
                        true ->
                            case xa_gtrec_term_p(xa_gtyp_deref(al_car(ArgVals), Subst)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case case (Op =:= "merge") of
                                        true ->
                                            xa_gtrec_term_p(xa_gtyp_deref(al_nth(1, ArgVals), Subst));
                                        false -> nil
                                    end of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case (Op =:= "put") of
                                                true ->
                                                    case (is_list(ArgsOrig) andalso ArgsOrig =/= []) of
                                                        true ->
                                                            case al_truthy(xa_gtrec_empty_map_expr_p(al_car(ArgsOrig))) of
                                                                true ->
                                                                    (not al_null(xa_gtrec_key_lit(al_nth(1, ArgVals), Subst)));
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
    end.

%% Raises a record diagnostic inside function `fn`.
xa_gtrec_err(State, Msg) ->
    error(("Type error in " ++ (al_at(State, 0) ++ (": " ++ Msg)))).

%% `record has no key :k (declared keys: ...)`.
xa_gtrec_no_key(State, K, Fields) ->
    xa_gtrec_err(
        State,
        ("record has no key " ++ (K ++ (" (declared keys: " ++ (xa_rec_join_keys(xa_air_wproof_term_idxs(Fields, nil), "") ++ ")"))))
    ).

%% Value type of a field read: the field type, nullable when the key is optional.
xa_gtrec_read_type(F) ->
    case al_truthy(al_nth(1, F)) of
        true -> al_nth(2, F);
        false -> xa_gtyp_mk_opt(al_nth(2, F))
    end.

%% Join of every field's read type plus `acc` (`'none` when nothing joined yet); returns `(type . dyn)`.
xa_gtrec_join_all(Fields, Acc, Dyn, StrictP) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> al_cons(case (Acc =:= none) of
    true -> "nil";
    false -> Acc
end, Dyn);
        false -> case (Acc =:= none) of
            true -> xa_gtrec_join_all(al_cdr(Fields), al_nth(2, al_car(Fields)), Dyn, StrictP);
            false -> Jr = xa_gtyp_join2_strict(Acc, al_nth(2, al_car(Fields)), Dyn, StrictP),
            xa_gtrec_join_all(al_cdr(Fields), al_car(Jr), al_cdr(Jr), StrictP)
        end
    end.

%% Keyword names of a closed union of keyword singletons (`(or ':a ':b)`), else nil.
xa_gtrec_key_union(Kt, Subst) ->
    D = xa_gtyp_deref(Kt, Subst),
    Ms = xa_sym_members_gen(D),
    case (al_truthy(xa_gtyp_or_p(D)) andalso (is_list(Ms) andalso Ms =/= [])) of
        true -> xa_gtrec_lit_names(Ms, nil);
        false -> nil
    end.

%% Names of singleton members.
xa_gtrec_lit_names(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_gtrec_lit_names(al_cdr(Ms), al_cons(xa_sym_lit_name(al_car(Ms)), Acc))
    end.

%% `get` over a union of keys: the join of the named fields' read types; an undeclared member is an error on a
%% rigid record and contributes `nil` on a literal one.
xa_gtrec_get_union(Ks, Fv, Acc, State, Dyn) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true ->
            al_cons(case (Acc =:= none) of
    true -> "nil";
    false -> Acc
end, Dyn);
        false ->
            F = xa_air_opt_bw_head_group(xa_gtrec_f_fields(Fv), al_car(Ks)),
            Tp = case (not (F =:= nil orelse F =:= [])) of
                true -> xa_gtrec_read_type(F);
                false -> case al_truthy(xa_gtrec_f_rigid_p(Fv)) of
                    true -> xa_gtrec_no_key(State, al_car(Ks), xa_gtrec_f_fields(Fv));
                    false -> "nil"
                end
            end,
            Jr = case (Acc =:= none) of
                true -> al_cons(Tp, Dyn);
                false -> xa_gtyp_join2_strict(Acc, Tp, Dyn, true)
            end,
            xa_gtrec_get_union(al_cdr(Ks), Fv, al_car(Jr), State, al_cdr(Jr))
    end.

%% Types `(get r k)` (Section 4.4).
xa_gtrec_op_get(Fv, Kt, State, Dyn) ->
    K = xa_gtrec_key_lit(Kt, al_car(Dyn)),
    Ks = case (K =:= nil orelse K =:= []) of
        true -> xa_gtrec_key_union(Kt, al_car(Dyn));
        false -> nil
    end,
    Fs = xa_gtrec_f_fields(Fv),
    case (not (K =:= nil orelse K =:= [])) of
        true -> F = xa_air_opt_bw_head_group(Fs, K),
        case (not (F =:= nil orelse F =:= [])) of
            true -> al_cons(xa_gtrec_read_type(F), Dyn);
            false -> case al_truthy(xa_gtrec_f_rigid_p(Fv)) of
                true -> xa_gtrec_no_key(State, K, Fs);
                false -> al_cons("nil", Dyn)
            end
        end;
        false -> case (not (Ks =:= nil orelse Ks =:= [])) of
            true -> xa_gtrec_get_union(Ks, Fv, none, State, Dyn);
            false -> case (al_truthy(xa_gtrec_f_open(Fv)) andalso al_truthy(al_at(State, 10))) of
                true -> xa_gtrec_err(State, "dynamic-key read of an open record is any, rejected under --strict-types");
                false -> case al_truthy(xa_gtrec_f_open(Fv)) of
                    true -> al_cons(nil, Dyn);
                    false -> Jr = xa_gtrec_join_all(Fs, none, Dyn, al_at(State, 10)),
                    al_cons(xa_gtyp_mk_opt(al_car(Jr)), al_cdr(Jr))
                end
            end
        end
    end.

%% Checks that a value of type `vt` fits field type `ft`, returning the updated dyn or nil. `put` and `get-or` carry
%% no runtime guard, so an unchecked value never fits a record-typed field, and an unknown one never fits a type
%% making an effect claim, a named row or a record inside a container (`xa-gtyp-eff-cast-bad-p`).
xa_gtrec_fits(Vt, Ft, Dyn) ->
    D = xa_gtyp_deref(Vt, al_car(Dyn)),
    case (D =:= "__err__") of
        true -> Dyn;
        false -> case (al_truthy(xa_gtrec_top_rec_p(Ft, al_car(Dyn))) andalso
            al_truthy(xa_gtrec_uncheck_actual_p(Vt, al_car(Dyn)))) of
            true -> nil;
            false -> case (D =:= nil orelse D =:= []) of
                true -> case al_truthy(xa_gtyp_eff_cast_bad_p(Ft, al_car(Dyn))) of
                    true -> nil;
                    false -> Dyn
                end;
                false -> Ur = xa_gtyp_compat_one(Vt, Ft, Dyn),
                case al_truthy(al_car(Ur)) of
                    true -> al_cdr(Ur);
                    false -> nil
                end
            end
        end
    end.

%% Types `(get-or r k d)` (Section 4.4): presence-based, the default must fit the field's type on a declared record;
%% on an inferred literal record (pre-Wave-T15 map code such as a `'not-found` sentinel) the two types join.
xa_gtrec_op_get_or(Fv, Kt, Dt, State, Dyn) ->
    K = xa_gtrec_key_lit(Kt, al_car(Dyn)),
    Fs = xa_gtrec_f_fields(Fv),
    Dd = xa_gtyp_deref(Dt, al_car(Dyn)),
    Sp = al_at(State, 10),
    case ((K =:= nil orelse K =:= []) andalso al_truthy(xa_gtrec_f_open(Fv)) andalso al_truthy(Sp)) of
        true -> xa_gtrec_err(State, "dynamic-key read of an open record is any, rejected under --strict-types");
        false -> case (K =:= nil orelse K =:= []) of
            true -> case al_truthy(xa_gtrec_f_open(Fv)) of
                true -> al_cons(nil, Dyn);
                false -> xa_gtrec_join_all(Fs, Dt, Dyn, Sp)
            end;
            false -> case al_null(xa_air_opt_bw_head_group(Fs, K)) of
                true -> case al_truthy(xa_gtrec_f_rigid_p(Fv)) of
                    true -> xa_gtrec_no_key(State, K, Fs);
                    false -> al_cons(Dt, Dyn)
                end;
                false -> F = xa_air_opt_bw_head_group(Fs, K),
                Ft = al_nth(2, F),
                Fit = case (Dd =:= "nil") of
                    true -> Dyn;
                    false -> xa_gtrec_fits(Dt, Ft, Dyn)
                end,
                case (al_null(al_nth(1, F)) andalso al_truthy(xa_gtyp_ja_wash_p(Dt, Ft, al_car(Dyn)))) of
                    true -> xa_gtyp_join2_strict(xa_gtrec_read_type(F), Dt, Dyn, Sp);
                    false -> case ((Fit =:= nil orelse Fit =:= []) andalso
                        al_null(xa_gtrec_f_rigid_p(Fv)) andalso
                        al_null(xa_gtyp_eff_cast_bad_p(Ft, al_car(Dyn)))) of
                        true -> xa_gtyp_join2_strict(xa_gtrec_read_type(F), Dt, Dyn, Sp);
                        false -> case (Fit =:= nil orelse Fit =:= []) of
                            true -> xa_gtrec_err(
                                State,
                                ("default for record key " ++ (K ++ (" expects " ++ (xa_gtyp_fmt_eval(Ft, al_car(Dyn), nil) ++ (", got " ++ xa_gtyp_fmt_eval(Dt, al_car(Dyn), nil))))))
                            );
                            false -> case ((Dd =:= "nil") andalso al_null(al_nth(1, F))) of
                                true -> al_cons(xa_gtyp_mk_opt(Ft), Fit);
                                false -> al_cons(Ft, Fit)
                            end
                        end
                    end
                end
            end
        end
    end.

%% `record key :k expects T, got V`.
xa_gtrec_bad_val(State, K, Ft, Vt, Subst) ->
    xa_gtrec_err(
        State,
        ("record key " ++ (K ++ (" expects " ++ (xa_gtyp_fmt_eval(Ft, Subst, nil) ++ (", got " ++ xa_gtyp_fmt_eval(Vt, Subst, nil))))))
    ).

%% Checks `put` of value type `vt` into every named key of a rigid record (a literal or a union key).
xa_gtrec_put_rigid_keys(Ks, Fv, Vt, State, Dyn) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dyn;
        false ->
            F = xa_air_opt_bw_head_group(xa_gtrec_f_fields(Fv), al_car(Ks)),
            case (F =:= nil orelse F =:= []) of
                true -> xa_gtrec_no_key(State, al_car(Ks), xa_gtrec_f_fields(Fv));
                false ->
                    D1 = xa_gtrec_fits(Vt, al_nth(2, F), Dyn),
                    case (D1 =:= nil orelse D1 =:= []) of
                        true -> xa_gtrec_bad_val(State, al_car(Ks), al_nth(2, F), Vt, al_car(Dyn));
                        false -> xa_gtrec_put_rigid_keys(al_cdr(Ks), Fv, Vt, State, D1)
                    end
            end
    end.

%% Map type a literal record widens to once a non-literal key is written: `(map (K join sym) (V join fields))`.
xa_gtrec_widen_map(Fs, Kt, Vt, Dyn, StrictP) ->
    case al_truthy(xa_gtrec_neg_claim_p(Fs, al_car(Dyn))) of
        true -> error("Type error: a record whose fields make a negative effect claim cannot widen to a map");
        false ->
            Jk = xa_gtyp_join2_strict(Kt, "sym", Dyn, StrictP),
            Jv = case (Vt =:= none) of
                true -> xa_gtrec_join_all(Fs, none, al_cdr(Jk), StrictP);
                false -> xa_gtrec_join_all(Fs, Vt, al_cdr(Jk), StrictP)
            end,
            al_cons(["g", "map", [al_car(Jk), al_car(Jv)]], al_cdr(Jv))
    end.

%% Types `(put r k v)` (Section 4.4): rigid records keep their type and check the value; literal records grow or
%% replace the field; a non-literal key widens a literal record to a map.
xa_gtrec_op_put(T0, Fv, Kt, Vt, State, Dyn) ->
    K = xa_gtrec_key_lit(Kt, al_car(Dyn)),
    Ks = case (K =:= nil orelse K =:= []) of
        true -> xa_gtrec_key_union(Kt, al_car(Dyn));
        false -> [K]
    end,
    Pv = xa_gtyp_primary_type(Vt, al_car(Dyn)),
    case al_truthy(xa_gtrec_f_rigid_p(Fv)) of
        true -> case (Ks =:= nil orelse Ks =:= []) of
            true ->
                xa_gtrec_err(
                    State,
                    ("put on a record needs a declared key, got " ++ xa_gtyp_fmt_eval(Kt, al_car(Dyn), nil))
                );
            false -> al_cons(xa_gtyp_resolve_eval(T0, al_car(Dyn), nil), xa_gtrec_put_rigid_keys(Ks, Fv, Pv, State, Dyn))
        end;
        false -> case (not (K =:= nil orelse K =:= [])) of
            true -> al_cons(xa_gtrec_mk(
    xa_gtrec_field_put(xa_gtrec_f_fields(Fv), K, true, Pv, nil),
    al_nth(1, Fv),
    al_nth(2, Fv),
    al_nth(3, Fv)
), Dyn);
            false -> xa_gtrec_widen_map(xa_gtrec_f_fields(Fv), Kt, Pv, Dyn, al_at(State, 10))
        end
    end.

%% Types `(del r k)` (Section 4.4): a rigid record may drop only an optional declared key; a literal record removes
%% the field functionally.
xa_gtrec_op_del(T0, Fv, Kt, State, Dyn) ->
    K = xa_gtrec_key_lit(Kt, al_car(Dyn)),
    Fs = xa_gtrec_f_fields(Fv),
    F = case (K =:= nil orelse K =:= []) of
        true -> nil;
        false -> xa_air_opt_bw_head_group(Fs, K)
    end,
    case ((K =:= nil orelse K =:= []) andalso al_truthy(xa_gtrec_f_rigid_p(Fv))) of
        true -> xa_gtrec_err(
            State,
            ("del on a record needs a declared key, got " ++ xa_gtyp_fmt_eval(Kt, al_car(Dyn), nil))
        );
        false -> case (K =:= nil orelse K =:= []) of
            true -> xa_gtrec_widen_map(Fs, Kt, none, Dyn, al_at(State, 10));
            false -> case ((F =:= nil orelse F =:= []) andalso al_truthy(xa_gtrec_f_rigid_p(Fv))) of
                true -> xa_gtrec_no_key(State, K, Fs);
                false -> case (F =:= nil orelse F =:= []) of
                    true -> al_cons(T0, Dyn);
                    false -> case (al_truthy(xa_gtrec_f_rigid_p(Fv)) andalso (al_nth(1, F) =:= has)) of
                        true -> al_cons(xa_gtrec_mk(
    xa_gtrec_field_put(Fs, K, nil, al_nth(2, F), nil),
    al_nth(1, Fv),
    al_nth(2, Fv),
    al_nth(3, Fv)
), Dyn);
                        false -> case al_truthy(xa_gtrec_f_rigid_p(Fv)) of
                            true -> case al_truthy(al_nth(1, F)) of
                                true -> xa_gtrec_err(State, ("cannot delete required record key " ++ K));
                                false -> al_cons(xa_gtyp_resolve_eval(T0, al_car(Dyn), nil), Dyn)
                            end;
                            false -> al_cons(xa_gtrec_mk(xa_gtrec_field_del(Fs, K, nil), al_nth(1, Fv), al_nth(2, Fv), al_nth(3, Fv)), Dyn)
                        end
                    end
                end
            end
        end
    end.

%% Singleton key types of a field list.
xa_gtrec_key_types(Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_gtrec_key_types(al_cdr(Fields), al_cons(xa_sym_mk(al_car(al_car(Fields))), Acc))
    end.

%% Types `(map-keys r)`: a closed record lists the closed union of its keys (marked inferred for a literal record,
%% so the Wave-T12 open-dispatch rule applies under a catch-all); an open record lists `any`.
xa_gtrec_op_keys(Fv, Dyn) ->
    case al_truthy(xa_gtrec_f_open(Fv)) of
        true -> al_cons(["g", "list", [nil]], Dyn);
        false -> case al_null(xa_gtrec_f_fields(Fv)) of
            true -> al_cons("nil", Dyn);
            false -> al_cons([
    "g",
    "list",
    [
        xa_gtyp_mk_or_k(
            xa_gtrec_key_types(xa_gtrec_f_fields(Fv), nil),
            case al_truthy(xa_gtrec_f_rigid_p(Fv)) of
                true -> nil;
                false -> inf
            end
        )
    ]
], Dyn)
        end
    end.

%% Merges two closed records' fields (Section 4.4): a key in one side keeps that side's field; in both with a
%% required right field takes the right field; with an optional right field joins both value types and is
%% required iff it is required in either input.
xa_gtrec_merge_closed(As, Bs, Dyn, Acc) ->
    case ((As =:= nil orelse As =:= []) andalso (Bs =:= nil orelse Bs =:= [])) of
        true -> al_cons(lists:reverse(Acc), Dyn);
        false -> case ((Bs =:= nil orelse Bs =:= []) orelse
            ((not (As =:= nil orelse As =:= [])) andalso
                al_truthy(xa_rec_str_lt(al_car(al_car(As)), al_car(al_car(Bs)))))) of
            true -> xa_gtrec_merge_closed(al_cdr(As), Bs, Dyn, al_cons(al_car(As), Acc));
            false -> case ((As =:= nil orelse As =:= []) orelse
                al_truthy(xa_rec_str_lt(al_car(al_car(Bs)), al_car(al_car(As))))) of
                true -> xa_gtrec_merge_closed(As, al_cdr(Bs), Dyn, al_cons(al_car(Bs), Acc));
                false -> case al_truthy(al_nth(1, al_car(Bs))) of
                    true -> xa_gtrec_merge_closed(al_cdr(As), al_cdr(Bs), Dyn, al_cons(al_car(Bs), Acc));
                    false -> Jr = xa_gtyp_join2_strict(al_nth(2, al_car(As)), al_nth(2, al_car(Bs)), Dyn, true),
                    xa_gtrec_merge_closed(
                        al_cdr(As),
                        al_cdr(Bs),
                        al_cdr(Jr),
                        al_cons([al_car(al_car(As)), al_nth(1, al_car(As)), al_car(Jr)], Acc)
                    )
                end
            end
        end
    end.

%% True when every optional key of `bs` is already declared in `as` (so merging closed `bs` onto open `as`
%% cannot expose an untyped extra key from `as` under an optional field of `bs`).
xa_gtrec_opt_in_fields_p(Bs, As) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false -> case (al_truthy(al_nth(1, al_car(Bs))) orelse
            (not al_null(xa_air_opt_bw_head_group(As, al_car(al_car(Bs)))))) of
            true -> xa_gtrec_opt_in_fields_p(al_cdr(Bs), As);
            false -> nil
        end
    end.

%% Types `(map-merge r1 r2)`: two closed records merge per key; an open left record merged with a closed right
%% record (whose optional keys are all declared on the left) stays an open record; otherwise delegates to
%% `xa-gtrec-merge-widen`.
xa_gtrec_op_merge(T1, T2, State, Dyn) ->
    D1 = xa_gtyp_deref(T1, al_car(Dyn)),
    D2 = xa_gtyp_deref(T2, al_car(Dyn)),
    case (al_truthy(xa_gtrec_term_p(D1)) andalso al_truthy(xa_gtrec_term_p(D2))) of
        true ->
            F1 = xa_gtrec_flat(D1, al_car(Dyn)),
            F2 = xa_gtrec_flat(D2, al_car(Dyn)),
            O1 = xa_gtrec_f_open(F1),
            O2 = xa_gtrec_f_open(F2),
            case ((O1 =:= nil orelse O1 =:= []) andalso (O2 =:= nil orelse O2 =:= [])) of
                true -> Mr = xa_gtrec_merge_closed(xa_gtrec_f_fields(F1), xa_gtrec_f_fields(F2), Dyn, nil),
                al_cons(xa_gtrec_mk(
    al_car(Mr),
    nil,
    nil,
    case (al_truthy(xa_gtrec_f_rigid_p(F1)) andalso al_truthy(xa_gtrec_f_rigid_p(F2))) of
        true -> xa_gtrec_rigid();
        false -> xa_gtrec_lit()
    end
), al_cdr(Mr));
                false -> case ((O2 =:= nil orelse O2 =:= []) andalso
                    al_truthy(xa_gtrec_opt_in_fields_p(xa_gtrec_f_fields(F2), xa_gtrec_f_fields(F1)))) of
                    true -> Mr_1 = xa_gtrec_merge_closed(xa_gtrec_f_fields(F1), xa_gtrec_f_fields(F2), Dyn, nil),
                    al_cons(xa_gtrec_mk(al_car(Mr_1), true, nil, xa_gtrec_rigid()), al_cdr(Mr_1));
                    false -> xa_gtrec_merge_widen(D1, D2, State, Dyn)
                end
            end;
        false -> xa_gtrec_merge_widen(D1, D2, State, Dyn)
    end.

%% `map-merge` fallback when operands are not a closed-record merge: merges a closed record with a typed/inferred
%% map cleanly, preserves negative-claim checks, and forbids widening records to untyped `map` under `--strict-types`.
xa_gtrec_merge_widen(D1, D2, State, Dyn) ->
    StrictP = al_at(State, 10),
    case ((al_truthy(xa_gtrec_term_p(D1)) andalso
            al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat(D1, al_car(Dyn))), al_car(Dyn)))) orelse
        (al_truthy(xa_gtrec_term_p(D2)) andalso
            al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat(D2, al_car(Dyn))), al_car(Dyn))))) of
        true -> error("Type error: a record whose fields make a negative effect claim cannot widen to a map");
        false -> case (al_truthy(xa_gtrec_term_p(D1)) andalso
            (is_list(D2) andalso D2 =/= []) andalso
            al_truthy(xa_str_in(al_car(D2), "g", "m")) andalso
            (al_nth(1, D2) =:= "map") andalso
            (xa_list_len(al_nth(2, D2)) =:= 2)) of
            true -> Rm = xa_gtyp_rec_merge_map(D1, D2, Dyn, StrictP),
            case (not (Rm =:= nil orelse Rm =:= [])) of
                true -> Rm;
                false -> case al_truthy(StrictP) of
                    true -> error(("Type error in " ++ (al_at(State, 0) ++ ": map-merge cannot widen open record to untyped map under --strict-types")));
                    false -> al_cons("map", Dyn)
                end
            end;
            false -> case (al_truthy(xa_gtrec_term_p(D2)) andalso
                (is_list(D1) andalso D1 =/= []) andalso
                al_truthy(xa_str_in(al_car(D1), "g", "m")) andalso
                (al_nth(1, D1) =:= "map") andalso
                (xa_list_len(al_nth(2, D1)) =:= 2)) of
                true -> Rm_1 = xa_gtyp_rec_merge_map(D2, D1, Dyn, StrictP),
                case (not (Rm_1 =:= nil orelse Rm_1 =:= [])) of
                    true -> Rm_1;
                    false -> case al_truthy(StrictP) of
                        true -> error(("Type error in " ++ (al_at(State, 0) ++ ": map-merge cannot widen open record to untyped map under --strict-types")));
                        false -> al_cons("map", Dyn)
                    end
                end;
                false -> case al_truthy(StrictP) of
                    true -> error(("Type error in " ++ (al_at(State, 0) ++ ": map-merge cannot widen open record to untyped map under --strict-types")));
                    false -> al_cons("map", Dyn)
                end
            end
        end
    end.

%% Type a unification variable binds to for actual `t1`: a closed literal record (inferred from `(map ':k v ...)`)
%% widens to `(map sym V)` like the map literal it replaces, so generic code over keyword maps (`(pick (map ':a 1)
%% (map ':b 2))`, a fold accumulator) keeps typing as before Wave-T15; declared records and negative claims stay.
xa_gtrec_bind_widen(T1, Subst) ->
    case al_null(xa_gtrec_term_p(T1)) of
        true -> T1;
        false ->
            Fv = xa_gtrec_flat(T1, Subst),
            case (al_truthy(xa_gtrec_f_rigid_p(Fv)) orelse
                al_truthy(xa_gtrec_f_open(Fv)) orelse
                al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(Fv), Subst))) of
                true -> T1;
                false ->
                    Ct = xa_gtrec_common_type(xa_gtrec_f_fields(Fv), Subst, none),
                    [
                        "g",
                        "map",
                        [
                            "sym",
                            case (Ct =:= none) of
                                true -> nil;
                                false -> Ct
                            end
                        ]
                    ]
            end
    end.

%% Types a record operation site (`xa-gtrec-op-site-p`); returns `(type . dyn)`. The first `put` of a literal
%% chain `(map ':k v ...)` starts a closed literal record.
xa_gtrec_op(Hn, ArgsOrig, ArgVals, State, Dyn) ->
    Op = xa_gtrec_op_name(xa_bi_name(Hn)),
    T0 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
    case (Op =:= "merge") of
        true -> xa_gtrec_op_merge(al_nth(0, ArgVals), al_nth(1, ArgVals), State, Dyn);
        false -> case ((Op =:= "put") andalso al_null(xa_gtrec_term_p(T0))) of
            true -> al_cons(xa_gtrec_mk(
    [
        [
            xa_gtrec_key_lit(al_nth(1, ArgVals), al_car(Dyn)),
            true,
            xa_gtyp_primary_type(al_nth(2, ArgVals), al_car(Dyn))
        ]
    ],
    nil,
    nil,
    xa_gtrec_lit()
), Dyn);
            false -> Fv = xa_gtrec_flat(T0, al_car(Dyn)),
            case (Op =:= "get") of
                true -> xa_gtrec_op_get(Fv, al_nth(1, ArgVals), State, Dyn);
                false -> case (Op =:= "get-or") of
                    true -> xa_gtrec_op_get_or(Fv, al_nth(1, ArgVals), al_nth(2, ArgVals), State, Dyn);
                    false -> case (Op =:= "has") of
                        true -> al_cons("bool", Dyn);
                        false -> case (Op =:= "put") of
                            true -> xa_gtrec_op_put(T0, Fv, al_nth(1, ArgVals), al_nth(2, ArgVals), State, Dyn);
                            false -> case (Op =:= "del") of
                                true -> xa_gtrec_op_del(T0, Fv, al_nth(1, ArgVals), State, Dyn);
                                false -> case (Op =:= "len") of
                                    true -> al_cons("i64", Dyn);
                                    false -> xa_gtrec_op_keys(Fv, Dyn)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% `has` narrowing (Section 4.4.1): in the true branch of `(has r ':k)` on a local record `r`, an optional `:k`
%% becomes required (tagged `'has`, so `del` may still drop it). Returns the narrowed type, or nil when nothing narrows.
xa_gtrec_narrow_has(Cur, K, Subst) ->
    D = xa_gtyp_deref(Cur, Subst),
    case al_null(xa_gtrec_term_p(D)) of
        true -> nil;
        false ->
            Fv = xa_gtrec_flat(D, Subst),
            F = xa_air_opt_bw_head_group(xa_gtrec_f_fields(Fv), K),
            case ((F =:= nil orelse F =:= []) orelse al_truthy(al_nth(1, F))) of
                true -> nil;
                false ->
                    xa_gtrec_mk(
                        xa_gtrec_field_put(xa_gtrec_f_fields(Fv), K, has, al_nth(2, F), nil),
                        al_nth(1, Fv),
                        al_nth(2, Fv),
                        al_nth(3, Fv)
                    )
            end
    end.

%% Formats the fields of a record for diagnostics (`(:host str) (:timeout :opt i64)`).
xa_gtrec_fmt_fields(Fields, Subst, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fields),
            S = ("(" ++ (al_car(F) ++ (case al_truthy(al_nth(1, F)) of
    true -> " ";
    false -> " :opt "
end ++ (xa_gtyp_fmt_eval(al_nth(2, F), Subst, nil) ++ ")")))),
            xa_gtrec_fmt_fields(
                al_cdr(Fields),
                Subst,
                case (Acc =:= "") of
                    true -> S;
                    false -> (Acc ++ (" " ++ S))
                end
            )
    end.

%% Surface spelling of a record term (`(record (:host str) (:port i64) &open)`).
xa_gtrec_fmt(T0, Subst) ->
    Fv = xa_gtrec_flat(T0, Subst),
    Body = xa_gtrec_fmt_fields(xa_gtrec_f_fields(Fv), Subst, ""),
    Tail = case (not al_null(xa_gtrec_f_row(Fv))) of
        true -> ("&open " ++ xa_gtrec_row_name(xa_gtrec_f_row(Fv)));
        false -> case al_truthy(xa_gtrec_f_open(Fv)) of
            true -> "&open";
            false -> ""
        end
    end,
    ("(record" ++ (case (Body =:= "") of
    true -> "";
    false -> (" " ++ Body)
end ++ (case (Tail =:= "") of
    true -> "";
    false -> (" " ++ Tail)
end ++ ")"))).

%% First field type mismatch between paired actual/expected field types, as a `record key :k expects ...` message.
xa_gtrec_why_pairs(As, Es, Subst) ->
    case ((As =:= nil orelse As =:= []) orelse (Es =:= nil orelse Es =:= [])) of
        true -> nil;
        false -> case al_truthy(xa_rec_str_lt(al_car(al_car(As)), al_car(al_car(Es)))) of
            true -> xa_gtrec_why_pairs(al_cdr(As), Es, Subst);
            false -> case al_truthy(xa_rec_str_lt(al_car(al_car(Es)), al_car(al_car(As)))) of
                true -> xa_gtrec_why_pairs(As, al_cdr(Es), Subst);
                false -> case al_null(al_car(xa_gtyp_unify_loop([al_cons(al_nth(2, al_car(As)), al_nth(2, al_car(Es)))], Subst))) of
                    true -> case xa_gtrec_why(al_nth(2, al_car(As)), al_nth(2, al_car(Es)), Subst) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ("record key " ++ (al_car(al_car(Es)) ++ (" expects " ++ (xa_gtyp_fmt_eval(al_nth(2, al_car(Es)), Subst, nil) ++ (", got " ++ xa_gtyp_fmt_eval(al_nth(2, al_car(As)), Subst, nil))))))
                    end;
                    false -> xa_gtrec_why_pairs(al_cdr(As), al_cdr(Es), Subst)
                end
            end
        end
    end.

%% First required expected field missing from the actual, or an optional one an open actual cannot rule out.
xa_gtrec_why_missing(Missing, AOpen) ->
    case (Missing =:= nil orelse Missing =:= []) of
        true -> nil;
        false -> case al_truthy(al_nth(1, al_car(Missing))) of
            true -> ("record is missing required key " ++ al_car(al_car(Missing)));
            false -> case al_truthy(AOpen) of
                true -> ("open record may hold key " ++ (al_car(al_car(Missing)) ++ " at another type"));
                false -> xa_gtrec_why_missing(al_cdr(Missing), AOpen)
            end
        end
    end.

%% First expected required key that is only optional in the actual.
xa_gtrec_why_optreq(As, Es) ->
    case ((As =:= nil orelse As =:= []) orelse (Es =:= nil orelse Es =:= [])) of
        true -> nil;
        false -> case al_truthy(xa_rec_str_lt(al_car(al_car(As)), al_car(al_car(Es)))) of
            true -> xa_gtrec_why_optreq(al_cdr(As), Es);
            false -> case al_truthy(xa_rec_str_lt(al_car(al_car(Es)), al_car(al_car(As)))) of
                true -> xa_gtrec_why_optreq(As, al_cdr(Es));
                false -> case (al_truthy(al_nth(1, al_car(Es))) andalso al_null(al_nth(1, al_car(As)))) of
                    true -> ("optional record key " ++ (al_car(al_car(As)) ++ (" cannot satisfy required key " ++ al_car(al_car(Es)))));
                    false -> xa_gtrec_why_optreq(al_cdr(As), al_cdr(Es))
                end
            end
        end
    end.

%% Explanation of why actual record `fa` does not fit expected record `fe`, or nil.
xa_gtrec_why_rr(Fa, Fe, Subst) ->
    C = xa_gtrec_cmp(xa_gtrec_f_fields(Fa), xa_gtrec_f_fields(Fe), true, nil, nil, nil),
    AOpen = xa_gtrec_f_open(Fa),
    case xa_gtrec_why_optreq(xa_gtrec_f_fields(Fa), xa_gtrec_f_fields(Fe)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_gtrec_why_missing(al_nth(3, C), AOpen) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case case (al_null(xa_gtrec_f_open(Fe)) andalso al_pairp(al_nth(2, C))) of
                        true -> ("closed record does not accept key " ++ al_car(al_car(al_nth(2, C))));
                        false -> nil
                    end of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case case (al_null(xa_gtrec_f_open(Fe)) andalso al_truthy(AOpen)) of
                                true -> ("open record " ++ (xa_gtrec_fmt(xa_gtrec_of_flat(Fa), Subst) ++ " does not fit a closed record"));
                                false -> nil
                            end of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case case (al_pairp(xa_gtrec_f_row(Fe)) andalso
                                        (al_car(xa_gtrec_f_row(Fe)) =:= "tp") andalso
                                        al_pairp(al_nth(2, C))) of
                                        true -> ("row " ++ (xa_gtrec_row_name(xa_gtrec_f_row(Fe)) ++ (" is rigid and absorbs no key; got " ++ al_car(al_car(al_nth(2, C))))));
                                        false -> nil
                                    end of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xa_gtrec_why_neg_extra(al_nth(2, C), Subst) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    xa_gtrec_why_pairs(xa_gtrec_f_fields(Fa), xa_gtrec_f_fields(Fe), Subst)
                                            end
                                    end
                            end
                    end
            end
    end.

%% First extra actual field owing a negative effect claim, which an open expected record or row would forget.
xa_gtrec_why_neg_extra(Extra, Subst) ->
    case (Extra =:= nil orelse Extra =:= []) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_eff_claim_neg_p(al_nth(2, al_car(Extra)), Subst)) of
            true -> ("record key " ++ (al_car(al_car(Extra)) ++ " carries a negative effect claim and cannot be forgotten by an open record or row"));
            false -> xa_gtrec_why_neg_extra(al_cdr(Extra), Subst)
        end
    end.

%% Explanation of a record-related mismatch between an actual and an expected type (or nil when neither side is a
%% record): missing / extra / optional keys, wrong field types, and maps that prove no record key.
xa_gtrec_why(Ta, Te, Subst) ->
    A = xa_gtyp_deref(Ta, Subst),
    E = xa_gtyp_deref(Te, Subst),
    case ((is_list(E) andalso E =/= []) andalso
        (al_car(E) =:= "?") andalso
        al_truthy(xa_gtrec_term_p(xa_gtyp_deref(al_nth(1, E), Subst)))) of
        true -> xa_gtrec_why(A, al_nth(1, E), Subst);
        false -> case (al_truthy(xa_gtrec_term_p(A)) andalso al_truthy(xa_gtrec_term_p(E))) of
            true -> xa_gtrec_why_rr(xa_gtrec_flat(A, Subst), xa_gtrec_flat(E, Subst), Subst);
            false -> case (al_truthy(xa_gtrec_term_p(E)) andalso
                (is_list(A) andalso A =/= []) andalso
                ((al_car(A) =:= "g") orelse (al_car(A) =:= "m")) andalso
                (al_nth(1, A) =:= "map")) of
                true -> (xa_gtyp_fmt_eval(A, Subst, nil) ++ (" does not prove the keys of " ++ xa_gtrec_fmt(E, Subst)));
                false -> case (al_truthy(xa_gtrec_term_p(A)) andalso
                    al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat(A, Subst)), Subst))) of
                    true -> ("record " ++ (xa_gtrec_fmt(A, Subst) ++ " carries a negative effect claim and cannot widen to a map"));
                    false -> nil
                end
            end
        end
    end.

%% Raises the precise record mismatch message for an actual/expected pair when one applies (prefixed by the
%% checker's usual `Type error in <fn>:`), else returns nil so the caller raises its generic mismatch.
xa_gtrec_raise_why(State, Ta, Te, Subst) ->
    W = xa_gtrec_why(Ta, Te, Subst),
    case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> xa_gtrec_err(State, W)
    end.

%% Rebinds local `vnm` to its `has`-narrowed record type in `env` (unchanged when nothing narrows).
xa_gtrec_narrow_has_env(Vnm, K, Env, Dyn) ->
    Hit = xa_avl_get(Vnm, al_car(Env)),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> Env;
        false ->
            Nt = xa_gtrec_narrow_has(al_cdr(Hit), K, al_car(Dyn)),
            case (Nt =:= nil orelse Nt =:= []) of
                true -> Env;
                false -> xa_gtyp_env_put(Vnm, Nt, Env)
            end
    end.

%% True when `fs` does not statically rule out a tag-5 PTW packed-vector / strbuf container.
% local
xa_air_ptw_param_facts_ok_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false ->
            F = al_car(Fs),
            case ((al_str(F) =:= "fix") orelse (al_str(F) =:= "non-ptr")) of
                true -> nil;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    (al_str(al_car(F)) =:= "tag") andalso
                    al_pairp(al_cdr(F)) andalso
                    (not (al_nth(1, F) == 5))) of
                    true -> nil;
                    false -> case ((is_list(F) andalso F =/= []) andalso
                        (al_str(al_car(F)) =:= "kind") andalso
                        al_pairp(al_cdr(F))) of
                        true -> K = al_str(al_nth(1, F)),
                        case ((K =:= "f64-vec") orelse
                            (K =:= "f32-vec") orelse
                            (K =:= "i64-vec") orelse
                            (K =:= "i32-vec") orelse
                            (K =:= "u8-vec") orelse
                            (K =:= "strbuf")) of
                            true -> xa_air_ptw_param_facts_ok_p(al_cdr(Fs));
                            false -> nil
                        end;
                        false -> xa_air_ptw_param_facts_ok_p(al_cdr(Fs))
                    end
                end
            end
    end.

%% True when fact list `fs` carries an explicit packed-vector `(kind ...)` fact.
% local
xa_air_ptw_param_has_pvec_kind_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Fs)))) of
            true -> K = al_str(al_nth(1, al_car(Fs))),
            ((K =:= "f64-vec") orelse
                (K =:= "f32-vec") orelse
                (K =:= "i64-vec") orelse
                (K =:= "i32-vec") orelse
                (K =:= "u8-vec") orelse
                (K =:= "strbuf"));
            false -> xa_air_ptw_param_has_pvec_kind_p(al_cdr(Fs))
        end
    end.

%% Partition eligible `val` params into `(kind-annotated-rev . unannotated-rev)` in parameter order.
% local
% -spec xa_air_ptw_pick_part(any(), integer(), any(), any()) -> any().
xa_air_ptw_pick_part(Params, Idx, Kacc, Uacc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(lists:reverse(Kacc), lists:reverse(Uacc));
        false ->
            P = al_car(Params),
            Fs = xa_air_v_param_facts(P),
            Ok = case (al_str(xa_air_v_param_type(P)) =:= "val") of
                true ->
                    xa_air_ptw_param_facts_ok_p(Fs);
                false -> nil
            end,
            case (not al_truthy(Ok)) of
                true -> xa_air_ptw_pick_part(al_cdr(Params), al_wrap((Idx + 1)), Kacc, Uacc);
                false ->
                    Ent = al_cons(Idx, xa_air_v_param_name(P)),
                    case al_truthy(xa_air_ptw_param_has_pvec_kind_p(Fs)) of
                        true -> xa_air_ptw_pick_part(al_cdr(Params), al_wrap((Idx + 1)), al_cons(Ent, Kacc), Uacc);
                        false -> xa_air_ptw_pick_part(al_cdr(Params), al_wrap((Idx + 1)), Kacc, al_cons(Ent, Uacc))
                    end
            end
    end.

%% Merge two ascending-by-index param lists `a` and `b` in ascending parameter-index order.
% local
xa_air_ptw_pick_merge(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_rev_prepend(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_rev_prepend(Acc, A);
            false -> case (al_car(al_car(A)) < al_car(al_car(B))) of
                true -> xa_air_ptw_pick_merge(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> xa_air_ptw_pick_merge(A, al_cdr(B), al_cons(al_car(B), Acc))
            end
        end
    end.

%% Multi-param PTW param picker: prioritizes explicit packed-vector `(kind ...)` params over unannotated `val` params
%% (such as `bool`) before applying `limit`, keeping the selected list in ascending parameter-index order.
xa_air_ptw_pick_params(Params, Idx, Limit, Acc) ->
    _ = Acc,
    Pr = xa_air_ptw_pick_part(Params, Idx, nil, nil),
    Ks = xa_air_ptw_take_n(al_car(Pr), Limit, nil),
    Rem = al_wrap((Limit - xa_list_len(Ks))),
    Us = case (Rem > 0) of
        true -> xa_air_ptw_take_n(al_cdr(Pr), Rem, nil);
        false -> nil
    end,
    xa_air_ptw_pick_merge(Ks, Us, nil).

%% Extract kind symbol and object-provenance root from a PTW state entry `(kind . root)` (or nil).
xa_air_ptw_vk(V) ->
    case (is_list(V) andalso V =/= []) of
        true -> al_car(V);
        false -> V
    end.

xa_air_ptw_vroot(V) ->
    case (is_list(V) andalso V =/= []) of
        true -> al_cdr(V);
        false -> nil
    end.

%% Lattice meet of two PTW entries `(kind . root)`: keeps kind when equal, and keeps root only when equal & non-nil.
xa_air_ptw_meet_val(V1, V2) ->
    K1 = xa_air_ptw_vk(V1),
    K2 = xa_air_ptw_vk(V2),
    case ((K1 =:= nil orelse K1 =:= []) orelse (not (K1 =:= K2))) of
        true -> nil;
        false ->
            R1 = xa_air_ptw_vroot(V1),
            R2 = xa_air_ptw_vroot(V2),
            al_cons(K1, case ((not (R1 =:= nil orelse R1 =:= [])) andalso (R1 =:= R2)) of
    true -> R1;
    false -> nil
end)
    end.

%% Resolve the required PTW kind symbol for param index `pidx` from either a single kind symbol or a `pidx -> kind` map.
xa_air_ptw_param_kind(Sk, Pidx) ->
    case (Sk =:= nil orelse Sk =:= []) of
        true -> nil;
        false -> case (is_atom(Sk) andalso al_truthy(xa_air_ptw_kind_ok_p(Sk))) of
            true -> Sk;
            false -> case is_map(Sk) of
                true -> maps:get(Pidx, Sk, nil);
                false -> nil
            end
        end
    end.

%% Seed entry PTW state `pnm -> (kind . pnm)` for each `(pidx . pnm)` in `plist` using per-param kind `sk`.
xa_air_ptw_seed_est(Plist, Sk, Acc) ->
    case (Plist =:= nil orelse Plist =:= []) of
        true -> Acc;
        false ->
            P = al_car(Plist),
            Pk = xa_air_ptw_param_kind(Sk, al_car(P)),
            xa_air_ptw_seed_est(
                al_cdr(Plist),
                Sk,
                case (Pk =:= nil orelse Pk =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, al_cdr(P), al_cons(Pk, al_cdr(P)))
                end
            )
    end.

% local
xa_air_ptw_local_xfer(Insts, I, N, St) ->
    case (I >= N) of
        true -> St;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_pwf_op(Ins),
            Args = xa_air_inst_args(Ins),
            Dst = xa_air_pwf_dst(Ins),
            case ((Op =:= "l.copy") orelse (Op =:= "h.refine")) of
                true -> V = case (is_list(Args) andalso Args =/= []) of
                    true -> xa_air_pwf_var(al_car(Args));
                    false -> nil
                end,
                Vk = case (V =:= nil orelse V =:= []) of
                    true -> nil;
                    false -> maps:get(V, St, nil)
                end,
                St1 = case (Dst =:= nil orelse Dst =:= []) of
                    true -> St;
                    false -> case (Vk =:= nil orelse Vk =:= []) of
                        true -> xa_air_pwf_kill(St, Dst);
                        false -> al_put(St, Dst, Vk)
                    end
                end,
                xa_air_ptw_local_xfer(Insts, al_wrap((I + 1)), N, St1);
                false -> case ((Op =:= "l.select") andalso
                    (xa_list_len(Args) =:= 3) andalso
                    (not (Dst =:= nil orelse Dst =:= []))) of
                    true -> Va = xa_air_pwf_var(al_nth(1, Args)),
                    Vb = xa_air_pwf_var(al_nth(2, Args)),
                    Mv = case ((Va =:= nil orelse Va =:= []) orelse (Vb =:= nil orelse Vb =:= [])) of
                        true -> nil;
                        false -> xa_air_ptw_meet_val(maps:get(Va, St, nil), maps:get(Vb, St, nil))
                    end,
                    St1_1 = case (Mv =:= nil orelse Mv =:= []) of
                        true -> xa_air_pwf_kill(St, Dst);
                        false -> al_put(St, Dst, Mv)
                    end,
                    xa_air_ptw_local_xfer(Insts, al_wrap((I + 1)), N, St1_1);
                    false -> case ((Op =:= "call.rt") andalso al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(Args)))) of
                        true -> Fk = xa_air_pwf_rt_kind(xa_air_v_callee_name(Args)),
                        V_1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                            true -> xa_air_pwf_var(al_nth(1, Args));
                            false -> nil
                        end,
                        Ve = case (V_1 =:= nil orelse V_1 =:= []) of
                            true -> nil;
                            false -> maps:get(V_1, St, nil)
                        end,
                        St1_2 = case ((not (V_1 =:= nil orelse V_1 =:= [])) andalso
                            (xa_air_ptw_vk(Ve) =:= Fk) andalso
                            (not (Dst =:= nil orelse Dst =:= []))) of
                            true -> al_put(St, Dst, Ve);
                            false -> xa_air_ptw_kill_dsts(xa_air_inst_dsts(Ins), St)
                        end,
                        xa_air_ptw_local_xfer(Insts, al_wrap((I + 1)), N, St1_2);
                        false -> xa_air_ptw_local_xfer(Insts, al_wrap((I + 1)), N, xa_air_ptw_kill_dsts(xa_air_inst_dsts(Ins), St))
                    end
                end
            end
    end.

% local
xa_air_ptw_local_pass(Rpo, Blocks, Preds, Deadf, Exits, EntrySt, StrictP) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Exits;
        false ->
            B = al_car(Rpo),
            case maps:is_key(B, Deadf) of
                true -> xa_air_ptw_local_pass(al_cdr(Rpo), Blocks, Preds, Deadf, Exits, EntrySt, StrictP);
                false ->
                    Blk = al_at(Blocks, B),
                    Es = maps:get(B, Preds, nil),
                    Bps = xa_air_blk_params(Blk),
                    St0 = case ((B =:= 0) andalso (Es =:= nil orelse Es =:= [])) of
                        true -> EntrySt;
                        false -> case (B =:= 0) of
                            true -> al_cdr(xa_air_ptw_join_edges(Es, Exits, Bps, EntrySt, #{}, nil, StrictP, Deadf));
                            false -> Jr = xa_air_ptw_join_edges(Es, Exits, Bps, #{}, #{}, true, StrictP, Deadf),
                            xa_air_r2m_merge_map(maps:keys(al_cdr(Jr)), al_cdr(Jr), xa_air_ptw_kill_params(Bps, al_car(Jr)))
                        end
                    end,
                    Insts = xa_air_blk_insts(Blk),
                    St1 = xa_air_ptw_local_xfer(Insts, 0, xa_air_v_ninsts(Insts), St0),
                    xa_air_ptw_local_pass(al_cdr(Rpo), Blocks, Preds, Deadf, al_put(Exits, B, St1), EntrySt, StrictP)
            end
    end.

% local
xa_air_ptw_local_fp(Rpo, Blocks, Preds, Deadf, Est, Exits, Prev, Rounds) ->
    case (Rounds =< 0) of
        true -> nil;
        false ->
            Nex = xa_air_ptw_local_pass(
                Rpo,
                Blocks,
                Preds,
                Deadf,
                Exits,
                Est,
                (not (Prev =:= nil orelse Prev =:= []))
            ),
            case ((not (Prev =:= nil orelse Prev =:= [])) andalso (Nex =:= Prev)) of
                true -> Nex;
                false -> xa_air_ptw_local_fp(Rpo, Blocks, Preds, Deadf, Est, Nex, Nex, al_wrap((Rounds - 1)))
            end
    end.

xa_air_ptw_local_sites_ok_p(Rpo, Blocks, Preds, Deadf, Sites, Plist, Sk) ->
    Est = xa_air_ptw_seed_est(Plist, Sk, #{}),
    Ex = xa_air_ptw_local_fp(Rpo, Blocks, Preds, Deadf, Est, #{}, nil, 8),
    case (not (Ex =:= nil orelse Ex =:= [])) of
        true ->
            xa_air_ptw_sites_ok_p(Sites, Ex);
        false -> nil
    end.

%% Append pairwise pointer-disjointness checks `v-vb != ptw_vb[_j]` for all `0 <= j < k`; returns `(final-cond . rev-insts)`.
% local
% -spec xa_air_ptw_wrap_disj_ins(any(), any(), any(), integer(), integer(), any()) -> any().
xa_air_ptw_wrap_disj_ins(VVb, CurC, Ks, K, J, Acc) ->
    case (J >= K) of
        true -> al_cons(CurC, lists:reverse(Acc));
        false ->
            Js = case (J =:= 0) of
                true -> "";
                false -> ("_" ++ al_str(J))
            end,
            Vj = ("ptw_vb" ++ Js),
            VDx = ("ptw_dx" ++ (Ks ++ Js)),
            VDs = ("ptw_ds" ++ (Ks ++ Js)),
            VTd = ("ptw_td" ++ (Ks ++ Js)),
            I0 = xa_air_mk_inst([[VDx, "i64"]], "l.xor", [[var, VVb], [var, Vj]], nil, nil, nil),
            I1 = xa_air_mk_inst([[VDs, "i64"]], "l.select", [[var, CurC], [var, VDx], ['imm-i', 0]], nil, nil, nil),
            I2 = xa_air_mk_inst([[VTd, "b1"]], "l.ne", [[var, VDs], ['imm-i', 0]], nil, nil, nil),
            xa_air_ptw_wrap_disj_ins(VVb, VTd, Ks, K, al_wrap((J + 1)), [I2 | [I1 | al_cons(I0, Acc)]])
    end.

%% Emit chained `(tag==5, pairwise disjoint, subtag==sub_k, rt_w1d_vec_writable)` guard blocks for each `(pidx . _)` in `plist`.
xa_air_ptw_wrap_checks(Plist, K, Bid, Wvs, Sk, Fbref, Acc) ->
    case (Plist =:= nil orelse Plist =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pidx = al_car(al_car(Plist)),
            Sub = xa_air_pwf_subtag(xa_air_ptw_param_kind(Sk, Pidx)),
            Vp = al_nth(Pidx, Wvs),
            Ks = case (K =:= 0) of
                true -> "";
                false -> ("_" ++ al_str(K))
            end,
            Nxt = case al_null(al_cdr(Plist)) of
                true -> "ptw_go";
                false -> ("ptw_tg_" ++ al_str(al_wrap((K + 1))))
            end,
            VVb = ("ptw_vb" ++ Ks),
            VT = ("ptw_t" ++ Ks),
            VTc = ("ptw_tc" ++ Ks),
            VH = ("ptw_h" ++ Ks),
            VSt = ("ptw_st" ++ Ks),
            VHc = ("ptw_hc" ++ Ks),
            VOb = ("ptw_ob" ++ Ks),
            VOw = ("ptw_ow" ++ Ks),
            VOc = ("ptw_oc" ++ Ks),
            TgBase = [
                xa_air_mk_inst([[VVb, "i64"]], "l.val.bits", [Vp], nil, nil, nil),
                xa_air_mk_inst([[VT, "i64"]], "l.and", [[var, VVb], ['imm-i', 7]], nil, nil, nil),
                xa_air_mk_inst([[VTc, "b1"]], "l.eq", [[var, VT], ['imm-i', 5]], nil, nil, nil)
            ],
            Dj = case (K =:= 0) of
                true -> [VTc];
                false -> xa_air_ptw_wrap_disj_ins(VVb, VTc, Ks, K, 0, nil)
            end,
            TgIns = case (K =:= 0) of
                true -> TgBase;
                false -> xa_append_fast(TgBase, al_cdr(Dj))
            end,
            TgC = al_car(Dj),
            BTg = xa_air_mk_blk(
                Bid,
                ("ptw_tg" ++ Ks),
                nil,
                xa_air_list_to_vec(TgIns),
                xa_air_mk_term("br", [[var, TgC], ['blk-ref', ("ptw_hd" ++ Ks), nil], Fbref], nil, nil),
                nil
            ),
            BHd = xa_air_mk_blk(
                al_wrap((Bid + 1)),
                ("ptw_hd" ++ Ks),
                nil,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[VH, "i64"]], "l.load", [['imm-type', "i64"], Vp, ['imm-i', -5]], nil, nil, nil),
                        xa_air_mk_inst([[VSt, "i64"]], "l.and", [[var, VH], ['imm-i', 248]], nil, nil, nil),
                        xa_air_mk_inst([[VHc, "b1"]], "l.eq", [[var, VSt], ['imm-i', Sub]], nil, nil, nil)
                    ]
                ),
                xa_air_mk_term("br", [[var, VHc], ['blk-ref', ("ptw_ow" ++ Ks), nil], Fbref], nil, nil),
                nil
            ),
            BOw = xa_air_mk_blk(
                al_wrap((Bid + 2)),
                ("ptw_ow" ++ Ks),
                nil,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[VOb, "i64"]], "l.sub", [[var, VVb], ['imm-i', 5]], nil, nil, nil),
                        xa_air_mk_inst(
                            [[VOw, "i64"]],
                            "call.rt",
                            [['imm-sym', "rt_w1d_vec_writable"], [var, VOb]],
                            nil,
                            nil,
                            nil
                        ),
                        xa_air_mk_inst([[VOc, "b1"]], "l.ne", [[var, VOw], ['imm-i', 0]], nil, nil, nil)
                    ]
                ),
                xa_air_mk_term("br", [[var, VOc], ['blk-ref', Nxt, nil], Fbref], nil, nil),
                nil
            ),
            xa_air_ptw_wrap_checks(
                al_cdr(Plist),
                al_wrap((K + 1)),
                al_wrap((Bid + 3)),
                Wvs,
                Sk,
                Fbref,
                [BOw | [BHd | al_cons(BTg, Acc)]]
            )
    end.

%% True when any callee in `cs` is an external tailcall or reaches a candidate already in `ext-tc`.
% local
xa_air_ptw_has_ext_tc_p(Cs, Cands, RoFns, ExtTc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false ->
            C = al_car(Cs),
            Tag = al_car(C),
            Cn = al_car(al_cdr(C)),
            case (maps:is_key(Cn, ExtTc) orelse
                ((Tag =:= tc) andalso (not maps:is_key(Cn, Cands)) andalso (not maps:is_key(Cn, RoFns)))) of
                true -> true;
                false -> xa_air_ptw_has_ext_tc_p(al_cdr(Cs), Cands, RoFns, ExtTc)
            end
    end.

%% One fixpoint pass marking candidates in `ks` that can exit via an external `tailcall`.
% local
xa_air_ptw_ext_tc_step(Ks, Cands, RoFns, ExtTc, Chg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(ExtTc, Chg);
        false ->
            Nm = al_car(Ks),
            case maps:is_key(Nm, ExtTc) of
                true -> xa_air_ptw_ext_tc_step(al_cdr(Ks), Cands, RoFns, ExtTc, Chg);
                false ->
                    R = maps:get(Nm, Cands, nil),
                    case al_truthy(xa_air_ptw_has_ext_tc_p(al_at(R, 5), Cands, RoFns, ExtTc)) of
                        true -> xa_air_ptw_ext_tc_step(al_cdr(Ks), Cands, RoFns, al_put(ExtTc, Nm, true), true);
                        false -> xa_air_ptw_ext_tc_step(al_cdr(Ks), Cands, RoFns, ExtTc, Chg)
                    end
            end
    end.

%% Compute the closed set of candidates in `cands` that may transitively exit via an external `tailcall` (fails closed).
xa_air_ptw_ext_tc_set(Cands, RoFns, ExtTc, Rounds) ->
    case (Rounds =< 0) of
        true -> Cands;
        false ->
            Pr = xa_air_ptw_ext_tc_step(maps:keys(Cands), Cands, RoFns, ExtTc, nil),
            case al_truthy(al_cdr(Pr)) of
                true -> xa_air_ptw_ext_tc_set(Cands, RoFns, al_car(Pr), al_wrap((Rounds - 1)));
                false -> al_car(Pr)
            end
    end.

%% Collect all parameter and instruction destination names in `blocks` into map `taken` for fresh SSA naming.
% local
% -spec xa_air_brs_taken_insts(any(), integer(), integer(), any()) -> any().
xa_air_brs_taken_insts(Insts, I, N, Taken) ->
    case (I >= N) of
        true -> Taken;
        false ->
            Ds = xa_air_inst_dsts(xa_air_v_inst_at(Insts, I)),
            xa_air_brs_taken_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case (is_list(Ds) andalso Ds =/= []) of
                    true -> xa_air_pwf_gc_def_dsts(Ds, Taken);
                    false -> Taken
                end
            )
    end.

%% Collect all block parameter and instruction destination names across `blocks[i..nb-1]`.
% local
% -spec xa_air_brs_taken_blks(any(), integer(), integer(), any()) -> any().
xa_air_brs_taken_blks(Blocks, I, Nb, Taken) ->
    case (I >= Nb) of
        true -> Taken;
        false ->
            Blk = al_at(Blocks, I),
            T1 = xa_air_pwf_gc_def_dsts(xa_air_blk_params(Blk), Taken),
            Insts = xa_air_blk_insts(Blk),
            xa_air_brs_taken_blks(
                Blocks,
                al_wrap((I + 1)),
                Nb,
                xa_air_brs_taken_insts(Insts, 0, xa_air_v_ninsts(Insts), T1)
            )
    end.

%% Build a map from block name to block vector for `blocks[i..nb-1]`.
% local
% -spec xa_air_brs_blk_map(any(), integer(), integer(), any()) -> any().
xa_air_brs_blk_map(Blocks, I, Nb, M) ->
    case (I >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blocks, I),
            xa_air_brs_blk_map(Blocks, al_wrap((I + 1)), Nb, al_put(M, xa_air_blk_name(Blk), Blk))
    end.

%% Pick a fresh SSA name `brc_<k>` not in `taken`: returns `(name k1 taken1)`.
% local
% -spec xa_air_brs_fresh(integer(), any()) -> any().
xa_air_brs_fresh(K, Taken) ->
    Nm = ("brc_" ++ al_str(K)),
    case maps:is_key(Nm, Taken) of
        true -> xa_air_brs_fresh(al_wrap((K + 1)), Taken);
        false -> [Nm, al_wrap((K + 1)), al_put(Taken, Nm, true)]
    end.

%% True when `op` is a valid typed operand for an `l.select` arm of type `ty` (`val` or `i64`).
% local
xa_air_brs_arm_ok_p(Op, Ty) ->
    Tag = xa_air_v_op_tag(Op),
    case (Tag =:= var) of
        true -> true;
        false -> case (Ty =:= "i64") of
            true -> (Tag =:= 'imm-i');
            false -> case (Ty =:= "val") of
                true -> ((Tag =:= 'imm-nil') orelse (Tag =:= 'imm-t'));
                false -> nil
            end
        end
    end.

%% True when `ins` is a pure zero-effect scalar `h.const` (`(i N)`, `nil`, or `t`) safe to hoist into a dominating `br`.
% local
xa_air_brs_simple_const_p(Ins) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    Dsts = xa_air_inst_dsts(Ins),
    Args = xa_air_inst_args(Ins),
    case (Op =:= "h.const") of
        true ->
            case al_null(xa_air_inst_attrs(Ins)) of
                true ->
                    case (is_list(Dsts) andalso Dsts =/= []) of
                        true ->
                            case al_null(al_cdr(Dsts)) of
                                true ->
                                    case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            case al_null(al_cdr(Args)) of
                                                true ->
                                                    begin
                                                        Tag = xa_air_v_op_tag(al_car(Args)),
                                                        ((Tag =:= 'imm-i') orelse (Tag =:= 'imm-nil') orelse (Tag =:= 'imm-t'))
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
            end;
        false -> nil
    end.

%% Replace occurrences of `(var old-nm)` with `(var new-nm)` across jump argument list `args`.
% local
xa_air_brs_subst_args(Args, OldNm, NewNm, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            xa_air_brs_subst_args(
                al_cdr(Args),
                OldNm,
                NewNm,
                al_cons(case (al_truthy(xa_air_opt_licm_var_p(A)) andalso (xa_air_v_op_arg1(A) =:= OldNm)) of
                    true -> [var, NewNm];
                    false -> A
                end, Acc)
            )
    end.

%% Count occurrences of `(var nm)` inside operand list `ops` (Stage-0 tail-only worklist).
% local
% -spec xa_air_brs_count_in_ops(any(), any(), integer()) -> integer().
xa_air_brs_count_in_ops(Ops, Nm, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            A = al_car(Ops),
            T0 = xa_air_v_op_tag(A),
            case ((T0 =:= var) andalso (xa_air_v_op_arg1(A) =:= Nm)) of
                true -> xa_air_brs_count_in_ops(al_cdr(Ops), Nm, al_wrap((Acc + 1)));
                false -> case (T0 =:= 'blk-ref') of
                    true -> xa_air_brs_count_in_ops(xa_append_fast(al_nth(2, A), al_cdr(Ops)), Nm, Acc);
                    false -> case (T0 =:= 'sw-arm') of
                        true -> xa_air_brs_count_in_ops(al_cons(al_nth(2, A), al_cdr(Ops)), Nm, Acc);
                        false -> xa_air_brs_count_in_ops(al_cdr(Ops), Nm, Acc)
                    end
                end
            end
    end.

%% Accumulate SSA variable uses across instructions `insts[i..n-1]`.
% local
% -spec xa_air_brs_add_uses_insts(any(), integer(), integer(), any()) -> any().
xa_air_brs_add_uses_insts(Insts, I, N, UsesM) ->
    case (I >= N) of
        true -> UsesM;
        false ->
            xa_air_brs_add_uses_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_r2u64_ucnt_ops(xa_air_inst_args(xa_air_v_inst_at(Insts, I)), UsesM)
            )
    end.

%% Build a function-wide map from SSA variable name to total use count across `blocks[i..nb-1]`.
% local
% -spec xa_air_brs_count_uses_blks(any(), integer(), integer(), any()) -> any().
xa_air_brs_count_uses_blks(Blocks, I, Nb, UsesM) ->
    case (I >= Nb) of
        true -> UsesM;
        false ->
            Blk = al_at(Blocks, I),
            Insts = xa_air_blk_insts(Blk),
            U1 = xa_air_brs_add_uses_insts(Insts, 0, xa_air_v_ninsts(Insts), UsesM),
            Tm = xa_air_blk_term(Blk),
            xa_air_brs_count_uses_blks(
                Blocks,
                al_wrap((I + 1)),
                Nb,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> U1;
                    false -> xa_air_r2u64_ucnt_ops(xa_air_term_args(Tm), U1)
                end
            )
    end.

%% Resolve branch target `bref` through at most one 0-param non-handler empty or 1-const `(jump J ...)` block,
%% refusing to bypass any 1-const block whose defined SSA value is referenced outside its own jump args.
%% Returns `(target-name hoisted-insts jump-args k1 taken1)`.
% local
% -spec xa_air_brs_resolve_arm(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_brs_resolve_arm(Bref, BlkName, Bmap, UsesM, K, Taken) ->
    Tgt = al_nth(1, Bref),
    Args = al_nth(2, Bref),
    B = case ((Args =:= nil orelse Args =:= []) andalso (not (Tgt =:= BlkName))) of
        true -> maps:get(Tgt, Bmap, nil);
        false -> nil
    end,
    Tm = case (B =:= nil orelse B =:= []) of
        true -> nil;
        false -> xa_air_blk_term(B)
    end,
    Tas = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case ((not (B =:= nil orelse B =:= [])) andalso
        al_null(xa_air_blk_params(B)) andalso
        (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(B), "handler"))) andalso
        (not (Tm =:= nil orelse Tm =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "jump") andalso
        (is_list(Tas) andalso Tas =/= []) andalso
        al_null(al_cdr(Tas)) andalso
        al_pairp(al_car(Tas)) andalso
        (al_car(al_car(Tas)) =:= 'blk-ref') andalso
        (not (al_nth(1, al_car(Tas)) =:= Tgt)) andalso
        (not (al_nth(1, al_car(Tas)) =:= BlkName))) of
        true ->
            Jref = al_car(Tas),
            Jnm = al_nth(1, Jref),
            Jargs = al_nth(2, Jref),
            Insts = xa_air_blk_insts(B),
            Ni = xa_air_v_ninsts(Insts),
            case (Ni =:= 0) of
                true -> [Jnm, nil, Jargs, K, Taken];
                false -> case ((Ni =:= 1) andalso al_truthy(xa_air_brs_simple_const_p(xa_air_v_inst_at(Insts, 0)))) of
                    true -> Ins0 = xa_air_v_inst_at(Insts, 0),
                    D0 = al_car(xa_air_inst_dsts(Ins0)),
                    OldNm = xa_air_v_dst_name(D0),
                    TotU = begin
                        U = maps:get(OldNm, UsesM, nil),
                        case (U =:= nil orelse U =:= []) of
                            true -> 0;
                            false -> U
                        end
                    end,
                    JU = xa_air_brs_count_in_ops(Jargs, OldNm, 0),
                    case (not (TotU =:= JU)) of
                        true -> [Tgt, nil, Args, K, Taken];
                        false ->
                            Fr = xa_air_brs_fresh(K, Taken),
                            Nm = al_nth(0, Fr),
                            Cins = xa_air_mk_inst(
                                [al_cons(Nm, al_cdr(D0))],
                                "h.const",
                                xa_air_inst_args(Ins0),
                                xa_air_inst_facts(Ins0),
                                xa_air_inst_src(Ins0),
                                nil
                            ),
                            Nargs = xa_air_brs_subst_args(Jargs, OldNm, Nm, nil),
                            [Jnm, [Cins], Nargs, al_nth(1, Fr), al_nth(2, Fr)]
                    end;
                    false -> [Tgt, nil, Args, K, Taken]
                end
            end;
        false -> [Tgt, nil, Args, K, Taken]
    end.

%% True when `fs` is a single `fix` fact list (`'(fix)` or `'("fix")`).
% local
xa_air_brs_fix_only_p(Fs) ->
    ((is_list(Fs) andalso Fs =/= []) andalso
        al_null(al_cdr(Fs)) andalso
        (al_str(al_car(Fs)) =:= "fix")).

%% True when `op` is a `var` in `fix-m` (freshly hoisted `h.const (i N)` with `fix` fact).
% local
xa_air_brs_is_fix_op_p(Op, FixM) ->
    case al_truthy(xa_air_opt_licm_var_p(Op)) of
        true ->
            maps:is_key(xa_air_v_op_arg1(Op), FixM);
        false -> nil
    end.

%% Record hoisted `(h.const (i N))` var names into `fix-m` so `l.select` safely preserves `(facts fix)`.
% local
xa_air_brs_mark_fix(Cinsts, FixM) ->
    case (Cinsts =:= nil orelse Cinsts =:= []) of
        true -> FixM;
        false ->
            Ins = al_car(Cinsts),
            A0 = al_car(xa_air_inst_args(Ins)),
            Nm = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
            xa_air_brs_mark_fix(
                al_cdr(Cinsts),
                case ((xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                    al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(Ins), "fix"))) of
                    true -> al_put(FixM, Nm, true);
                    false -> FixM
                end
            )
    end.

%% Match `(tps, targs, fargs)` of a same-target `br cond (T targs) (T fargs)` into `(sels rargs k taken)` or nil.
% local
% -spec xa_air_brs_match(any(), any(), any(), any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_brs_match(CondOp, Tps, Targs, Fargs, Ndiff, K, Taken, FixM, Sels, Rargs) ->
    case ((Tps =:= nil orelse Tps =:= []) andalso
        (Targs =:= nil orelse Targs =:= []) andalso
        (Fargs =:= nil orelse Fargs =:= [])) of
        true -> [lists:reverse(Sels), lists:reverse(Rargs), K, Taken];
        false -> case ((Tps =:= nil orelse Tps =:= []) orelse
            (Targs =:= nil orelse Targs =:= []) orelse
            (Fargs =:= nil orelse Fargs =:= [])) of
            true -> nil;
            false -> case (al_car(Targs) =:= al_car(Fargs)) of
                true -> xa_air_brs_match(
                    CondOp,
                    al_cdr(Tps),
                    al_cdr(Targs),
                    al_cdr(Fargs),
                    Ndiff,
                    K,
                    Taken,
                    FixM,
                    Sels,
                    al_cons(al_car(Targs), Rargs)
                );
                false -> case (Ndiff >= 2) of
                    true -> nil;
                    false -> P = al_car(Tps),
                    Ty = xa_air_opt_licm_opstr(al_nth(1, P)),
                    Pfs = case (xa_list_len(P) >= 3) of
                        true -> al_nth(2, P);
                        false -> nil
                    end,
                    Ta = al_car(Targs),
                    Fa = al_car(Fargs),
                    BothFix = case (Ty =:= "val") of
                        true ->
                            case al_truthy(xa_air_brs_is_fix_op_p(Ta, FixM)) of
                                true ->
                                    xa_air_brs_is_fix_op_p(Fa, FixM);
                                false -> nil
                            end;
                        false -> nil
                    end,
                    FactsOk = case (Pfs =:= nil orelse Pfs =:= []) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(BothFix) of true -> xa_air_brs_fix_only_p(Pfs); false -> nil end
                    end,
                    case (al_truthy(FactsOk) andalso
                        ((Ty =:= "val") orelse (Ty =:= "i64")) andalso
                        al_truthy(xa_air_brs_arm_ok_p(Ta, Ty)) andalso
                        al_truthy(xa_air_brs_arm_ok_p(Fa, Ty))) of
                        true ->
                            Fr = xa_air_brs_fresh(K, Taken),
                            Nm = al_nth(0, Fr),
                            Sfs = case al_truthy(BothFix) of
                                true -> ["fix"];
                                false -> nil
                            end,
                            Ins = xa_air_mk_inst([[Nm, Ty]], "l.select", [CondOp, Ta, Fa], Sfs, nil, nil),
                            xa_air_brs_match(
                                CondOp,
                                al_cdr(Tps),
                                al_cdr(Targs),
                                al_cdr(Fargs),
                                al_wrap((Ndiff + 1)),
                                al_nth(1, Fr),
                                al_nth(2, Fr),
                                FixM,
                                al_cons(Ins, Sels),
                                al_cons([var, Nm], Rargs)
                            );
                        false -> nil
                    end
                end
            end
        end
    end.

%% Append a small list of `h.const`/`l.select` instructions onto `insts` (vector).
% local
xa_air_brs_append_insts(Insts, Extra) ->
    case (Extra =:= nil orelse Extra =:= []) of
        true -> Insts;
        false ->
            N = xa_air_v_ninsts(Insts),
            Lst = xa_air_brs_insts_to_list(Insts, 0, N, nil),
            xa_air_list_to_vec(xa_append_fast(Lst, Extra))
    end.

%% Convert instruction vector `insts[i..n-1]` into a list.
% local
% -spec xa_air_brs_insts_to_list(any(), integer(), integer(), any()) -> any().
xa_air_brs_insts_to_list(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_air_brs_insts_to_list(Insts, al_wrap((I + 1)), N, al_cons(xa_air_v_inst_at(Insts, I), Acc))
    end.

%% Rewrite same-target and 1-const-diamond `(br c T E)` blocks in `blocks[i..nb-1]` to `l.select` + `(jump (J r...))`.
%% Same-target `(br c T T)` folds directly to `T` without bypassing `T` (preserving SSA defs inside `T`).
% local
% -spec xa_air_brs_rewrite_blks(any(), integer(), integer(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_brs_rewrite_blks(Blocks, I, Nb, Bmap, UsesM, K, Taken, Acc, Changed) ->
    case (I >= Nb) of
        true -> al_cons(Changed, xa_air_list_to_vec(lists:reverse(Acc)));
        false ->
            Blk = al_at(Blocks, I),
            Bnm = xa_air_blk_name(Blk),
            Term = xa_air_blk_term(Blk),
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            IsBr = case (not (Term =:= nil orelse Term =:= [])) of
                true ->
                    case (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br") of
                        true ->
                            case (xa_list_len(Targs) =:= 3) of
                                true ->
                                    case al_truthy(xa_air_opt_licm_var_p(al_nth(0, Targs))) of
                                        true ->
                                            (al_pairp(al_nth(1, Targs)) andalso
                                                (al_car(al_nth(1, Targs)) =:= 'blk-ref') andalso
                                                al_pairp(al_nth(2, Targs)) andalso
                                                (al_car(al_nth(2, Targs)) =:= 'blk-ref'));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            RawSame = case al_truthy(IsBr) of
                true ->
                    (al_nth(1, al_nth(1, Targs)) =:= al_nth(1, al_nth(2, Targs)));
                false -> nil
            end,
            R1 = case (not al_truthy(IsBr)) of
                true -> nil;
                false -> case al_truthy(RawSame) of
                    true -> [al_nth(1, al_nth(1, Targs)), nil, al_nth(2, al_nth(1, Targs)), K, Taken];
                    false -> xa_air_brs_resolve_arm(al_nth(1, Targs), Bnm, Bmap, UsesM, K, Taken)
                end
            end,
            R2 = case (not al_truthy(IsBr)) of
                true -> nil;
                false -> case al_truthy(RawSame) of
                    true -> [al_nth(1, al_nth(2, Targs)), nil, al_nth(2, al_nth(2, Targs)), K, Taken];
                    false -> xa_air_brs_resolve_arm(al_nth(2, Targs), Bnm, Bmap, UsesM, al_nth(3, R1), al_nth(4, R1))
                end
            end,
            SameJ = case al_truthy(IsBr) of
                true ->
                    ((al_nth(0, R1) =:= al_nth(0, R2)) andalso (not (al_nth(0, R1) =:= Bnm)));
                false -> nil
            end,
            Tblk = case al_truthy(SameJ) of
                true -> maps:get(al_nth(0, R1), Bmap, nil);
                false -> nil
            end,
            TblkOk = ((not (Tblk =:= nil orelse Tblk =:= [])) andalso
                (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(Tblk), "handler")))),
            FixM = case (not al_truthy(TblkOk)) of
                true -> #{};
                false -> xa_air_brs_mark_fix(al_nth(1, R2), xa_air_brs_mark_fix(al_nth(1, R1), #{}))
            end,
            M = case (not al_truthy(TblkOk)) of
                true -> nil;
                false ->
                    xa_air_brs_match(
                        al_nth(0, Targs),
                        xa_air_blk_params(Tblk),
                        al_nth(2, R1),
                        al_nth(2, R2),
                        0,
                        al_nth(3, R2),
                        al_nth(4, R2),
                        FixM,
                        nil,
                        nil
                    )
            end,
            case (M =:= nil orelse M =:= []) of
                true ->
                    xa_air_brs_rewrite_blks(
                        Blocks,
                        al_wrap((I + 1)),
                        Nb,
                        Bmap,
                        UsesM,
                        K,
                        Taken,
                        al_cons(Blk, Acc),
                        Changed
                    );
                false ->
                    Extra = xa_append_fast(al_nth(1, R1), xa_append_fast(al_nth(1, R2), al_nth(0, M))),
                    Ninsts = xa_air_brs_append_insts(xa_air_blk_insts(Blk), Extra),
                    Nterm = xa_air_mk_term("jump", [['blk-ref', al_nth(0, R1), al_nth(1, M)]], xa_air_term_src(Term), nil),
                    Nblk = xa_air_mk_blk(xa_air_blk_id(Blk), Bnm, xa_air_blk_params(Blk), Ninsts, Nterm, xa_air_blk_attrs(Blk)),
                    xa_air_brs_rewrite_blks(
                        Blocks,
                        al_wrap((I + 1)),
                        Nb,
                        Bmap,
                        UsesM,
                        al_nth(2, M),
                        al_nth(3, M),
                        al_cons(Nblk, Acc),
                        true
                    )
            end
    end.

%% Fast O(nb) zero-allocation pre-check: true iff `blocks[i..nb-1]` contains at least one `br` terminator.
% local
% -spec xa_air_brs_has_br_p(any(), integer(), integer()) -> boolean().
xa_air_brs_has_br_p(Blocks, I, Nb) ->
    case (I >= Nb) of
        true -> nil;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, I)),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "br")) of
                true -> true;
                false -> xa_air_brs_has_br_p(Blocks, al_wrap((I + 1)), Nb)
            end
    end.

%% Bounded fixpoint driver collapsing cascading same-target and 1-const-diamond branches to `l.select` + `jump`.
% local
% -spec xa_air_opt_br_select_loop(any(), integer(), any()) -> any().
xa_air_opt_br_select_loop(Fn, Rem, AnyChg) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((Rem =< 0) orelse (Nb < 2) orelse (not al_truthy(xa_air_brs_has_br_p(Blocks, 0, Nb)))) of
        true -> al_cons(AnyChg, Fn);
        false ->
            Bmap = xa_air_brs_blk_map(Blocks, 0, Nb, #{}),
            UsesM = xa_air_brs_count_uses_blks(Blocks, 0, Nb, #{}),
            Taken = xa_air_brs_taken_blks(Blocks, 0, Nb, xa_air_pwf_gc_def_dsts(xa_air_fn_params(Fn), #{})),
            Res = xa_air_brs_rewrite_blks(Blocks, 0, Nb, Bmap, UsesM, 0, Taken, nil, nil),
            case al_truthy(al_car(Res)) of
                true ->
                    xa_air_opt_br_select_loop(
                        xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, al_cdr(Res))),
                        al_wrap((Rem - 1)),
                        true
                    );
                false -> al_cons(AnyChg, Fn)
            end
    end.

%% Same-target and 1-const-diamond `br` -> `l.select` + `jump` if-conversion so `cmp + l.select` fuses to `cmovcc`/`csel`/`select`.
xa_air_opt_br_select_fn(Fn) ->
    R1 = xa_air_opt_br_select_loop(Fn, 6, nil),
    case (not al_truthy(al_car(R1))) of
        true -> al_cdr(R1);
        false -> al_cdr(xa_air_opt_br_select_loop(xa_air_opt_l_fn_core(al_cdr(R1)), 2, nil))
    end.

%% Stage-0 predicate: true when `x` is a 61-bit signed fixnum safe for `fx*` operations.
xa_air_s3_fixnum_p(X) ->
    (is_number(X) andalso
        (not is_float(X)) andalso
        (X >= -1152921504606846976) andalso
        (X =< 1152921504606846975)).

%% True when `nm` is a parameter of the function entry block (guaranteed to dominate every block including `eb`).
% local
xa_air_usv_in_params_p(Ps, Nm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (xa_air_v_dst_name(al_car(Ps)) =:= Nm) of
            true -> true;
            false -> xa_air_usv_in_params_p(al_cdr(Ps), Nm)
        end
    end.

%% Scan all cloned blocks `cblks` to verify raw-IV unboxing of `(ivp val (fix))` -> `(sar0 i64)` is 100% closed.
% local
% -spec xa_air_usv_check(any(), any(), integer(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_usv_check(Cblks, Fh, Pidx, Ivp, Ivx, Sar0, C, Valtbl, Eps) ->
    Fblk = xa_air_opt_loop_find_named(Cblks, Fh),
    Fi = case (Fblk =:= nil orelse Fblk =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(Fblk)
    end,
    CmpR = case (Fi =:= nil orelse Fi =:= []) of
        true -> nil;
        false -> xa_air_usv_find_hdr_cmp(Fi, 0, al_len(Fi), Ivx, Valtbl, Eps)
    end,
    M0 = case (CmpR =:= nil orelse CmpR =:= []) of
        true -> nil;
        false -> xa_air_usv_collect_roles(Cblks, Ivp, C, al_put(#{}, Ivx, true), #{}, #{})
    end,
    case ((CmpR =:= nil orelse CmpR =:= []) orelse (M0 =:= nil orelse M0 =:= [])) of
        true -> nil;
        false ->
            Bm = al_nth(0, M0),
            Am = al_nth(1, M0),
            Fm = al_nth(2, M0),
            Cid = al_nth(0, CmpR),
            case al_truthy(xa_air_usv_all_uses_ok_p(Cblks, Fh, Pidx, Ivp, Ivx, Sar0, Cid, Bm, Am, Fm)) of
                true -> [Bm, Am, Fm, Cid, al_nth(1, CmpR), al_nth(2, CmpR), al_nth(3, CmpR)];
                false -> nil
            end
    end.

%% Find `(l.ge|gt|lt|le ivx lim)` in header `fi` where `lim` is `(i 8*K)` or `(l.val.bits lim_src)` with `lim_src` entry fix param.
% local
% -spec xa_air_usv_find_hdr_cmp(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_usv_find_hdr_cmp(Fi, I, N, Ivx, Valtbl, Eps) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Fi, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case (((Op =:= "l.ge") orelse (Op =:= "l.gt") orelse (Op =:= "l.lt") orelse (Op =:= "l.le")) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) =:= 2)) of
                true ->
                    A0 = al_nth(0, As),
                    A1 = al_nth(1, As),
                    Sw = case ((xa_air_v_op_tag(A0) =:= var) andalso (xa_air_v_op_arg1(A0) =:= Ivx)) of
                        true -> nil;
                        false -> case ((xa_air_v_op_tag(A1) =:= var) andalso (xa_air_v_op_arg1(A1) =:= Ivx)) of
                            true -> true;
                            false -> no
                        end
                    end,
                    Lo = case (Sw =:= no) of
                        true -> nil;
                        false -> case al_truthy(Sw) of
                            true -> A0;
                            false -> A1
                        end
                    end,
                    case (Sw =:= no) of
                        true -> xa_air_usv_find_hdr_cmp(Fi, al_wrap((I + 1)), N, Ivx, Valtbl, Eps);
                        false -> case ((xa_air_v_op_tag(Lo) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Lo))) andalso
                            ((xa_air_v_op_arg1(Lo) band 7) =:= 0)) of
                            true -> [xa_air_v_dst_name(al_car(Ds)), [imm, (xa_air_v_op_arg1(Lo) bsr 3)], Sw, Op];
                            false -> case (xa_air_v_op_tag(Lo) =:= var) of
                                true -> Ls = xa_air_usv_find_vbits(Fi, 0, I, xa_air_v_op_arg1(Lo), Valtbl, Eps),
                                case (Ls =:= nil orelse Ls =:= []) of
                                    true -> xa_air_usv_find_hdr_cmp(Fi, al_wrap((I + 1)), N, Ivx, Valtbl, Eps);
                                    false -> [xa_air_v_dst_name(al_car(Ds)), [val, Ls], Sw, Op]
                                end;
                                false -> xa_air_usv_find_hdr_cmp(Fi, al_wrap((I + 1)), N, Ivx, Valtbl, Eps)
                            end
                        end
                    end;
                false -> xa_air_usv_find_hdr_cmp(Fi, al_wrap((I + 1)), N, Ivx, Valtbl, Eps)
            end
    end.

%% Find `(= (ln i64) (l.val.bits src))` in `fi[0..lim)` where `src` is a function-entry `fix` param.
% local
% -spec xa_air_usv_find_vbits(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_usv_find_vbits(Fi, I, Lim, Ln, Valtbl, Eps) ->
    case (I >= Lim) of
        true -> nil;
        false ->
            Ins = al_at(Fi, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.val.bits") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                (xa_air_v_dst_name(al_car(Ds)) =:= Ln) andalso
                (is_list(As) andalso As =/= []) andalso
                al_null(al_cdr(As)) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                al_truthy(xa_air_usv_in_params_p(Eps, xa_air_v_op_arg1(al_car(As)))) andalso
                al_truthy(xa_air_opt_licm_tag_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_car(As)), Valtbl), "fix"))) of
                true -> xa_air_v_op_arg1(al_car(As));
                false -> xa_air_usv_find_vbits(Fi, al_wrap((I + 1)), Lim, Ln, Valtbl, Eps)
            end
    end.

%% Collect `bits-m` (`l.val.bits ivp`), `add-m` (`l.add b (i c)`), `fix-m` (`l.fix.word n` -> `n`) across `cblks`.
% local
% -spec xa_air_usv_collect_roles(any(), any(), integer(), any(), any(), any()) -> any().
xa_air_usv_collect_roles(Cblks, Ivp, C, Bm, Am, Fm) ->
    case (Cblks =:= nil orelse Cblks =:= []) of
        true -> [Bm, Am, Fm];
        false ->
            Insts = xa_air_blk_insts(al_car(Cblks)),
            R = xa_air_usv_col_insts(Insts, 0, al_len(Insts), Ivp, C, Bm, Am, Fm),
            xa_air_usv_collect_roles(al_cdr(Cblks), Ivp, C, al_nth(0, R), al_nth(1, R), al_nth(2, R))
    end.

% local
% -spec xa_air_usv_col_insts(list(), integer(), integer(), any(), integer(), any(), any(), any()) -> any().
xa_air_usv_col_insts(Insts, I, N, Ivp, C, Bm, Am, Fm) ->
    case (I >= N) of
        true -> [Bm, Am, Fm];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            D0 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (Op =:= "l.val.bits") andalso
                (is_list(As) andalso As =/= []) andalso
                al_null(al_cdr(As)) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(As)) =:= Ivp)) of
                true -> xa_air_usv_col_insts(Insts, al_wrap((I + 1)), N, Ivp, C, al_put(Bm, D0, true), Am, Fm);
                false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                    (Op =:= "l.add") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), Bm) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= C)) of
                    true -> xa_air_usv_col_insts(Insts, al_wrap((I + 1)), N, Ivp, C, Bm, al_put(Am, D0, true), Fm);
                    false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                        (Op =:= "l.fix.word") andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_null(al_cdr(As)) andalso
                        (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_car(As)), Am)) of
                        true -> xa_air_usv_col_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Ivp,
                            C,
                            Bm,
                            Am,
                            al_put(Fm, D0, xa_air_v_op_arg1(al_car(As)))
                        );
                        false -> xa_air_usv_col_insts(Insts, al_wrap((I + 1)), N, Ivp, C, Bm, Am, Fm)
                    end
                end
            end
    end.

%% Verify every use of `ivp`, `bm`, `am`, `fm` in `cblks` is strictly inside allowed IV-unboxing roles.
% local
% -spec xa_air_usv_all_uses_ok_p(any(), any(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_usv_all_uses_ok_p(Cblks, Fh, Pidx, Ivp, Ivx, Sar0, Cid, Bm, Am, Fm) ->
    case (Cblks =:= nil orelse Cblks =:= []) of
        true -> true;
        false ->
            Blk = al_car(Cblks),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            case (al_truthy(xa_air_usv_insts_ok_p(Insts, 0, al_len(Insts), Ivp, Sar0, Cid, Bm, Am, Fm)) andalso
                al_truthy(xa_air_usv_term_ok_p(Tm, Fh, Pidx, Ivp, Bm, Am, Fm))) of
                true -> xa_air_usv_all_uses_ok_p(al_cdr(Cblks), Fh, Pidx, Ivp, Ivx, Sar0, Cid, Bm, Am, Fm);
                false -> nil
            end
    end.

% local
% -spec xa_air_usv_insts_ok_p(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_usv_insts_ok_p(Insts, I, N, Ivp, Sar0, Cid, Bm, Am, Fm) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Ok = case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (maps:is_key(D0, Bm) orelse
                    maps:is_key(D0, Am) orelse
                    maps:is_key(D0, Fm) orelse
                    (D0 =:= Sar0) orelse
                    (D0 =:= Cid))) of
                true -> true;
                false -> xa_air_usv_ops_free_p(xa_air_inst_args(Ins), Ivp, Bm, Am, Fm)
            end,
            case al_truthy(Ok) of
                true -> xa_air_usv_insts_ok_p(Insts, al_wrap((I + 1)), N, Ivp, Sar0, Cid, Bm, Am, Fm);
                false -> nil
            end
    end.

% local
xa_air_usv_bref_free_p(As, Ivp, Bm, Am, Fm) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case ((xa_air_v_op_tag(al_car(As)) =:= var) andalso
            al_truthy(begin
                V = xa_air_v_op_arg1(al_car(As)),
                ((V =:= Ivp) orelse maps:is_key(V, Bm) orelse maps:is_key(V, Am) orelse maps:is_key(V, Fm))
            end)) of
            true -> nil;
            false -> xa_air_usv_bref_free_p(al_cdr(As), Ivp, Bm, Am, Fm)
        end
    end.

% local
xa_air_usv_ops_free_p(As, Ivp, Bm, Am, Fm) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case ((xa_air_v_op_tag(al_car(As)) =:= var) andalso
            al_truthy(begin
                V = xa_air_v_op_arg1(al_car(As)),
                ((V =:= Ivp) orelse maps:is_key(V, Bm) orelse maps:is_key(V, Am) orelse maps:is_key(V, Fm))
            end)) of
            true -> nil;
            false -> case ((xa_air_v_op_tag(al_car(As)) =:= 'blk-ref') andalso
                (not al_truthy(xa_air_usv_bref_free_p(xa_air_v_op_arg2(al_car(As)), Ivp, Bm, Am, Fm)))) of
                true -> nil;
                false -> case ((xa_air_v_op_tag(al_car(As)) =:= 'sw-arm') andalso
                    al_truthy(begin
                        Bref = xa_air_v_op_arg2(al_car(As)),
                        (not ((xa_air_v_op_tag(Bref) =:= 'blk-ref') andalso
                        al_truthy(xa_air_usv_bref_free_p(xa_air_v_op_arg2(Bref), Ivp, Bm, Am, Fm))))
                    end)) of
                    true -> nil;
                    false -> xa_air_usv_ops_free_p(al_cdr(As), Ivp, Bm, Am, Fm)
                end
            end
        end
    end.

% local
% -spec xa_air_usv_term_ok_p(any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_usv_term_ok_p(Tm, Fh, Pidx, Ivp, Bm, Am, Fm) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> true;
        false ->
            Top = al_str(xa_air_term_op(Tm)),
            Tas = xa_air_term_args(Tm),
            case ((Top =:= "jump") andalso
                (is_list(Tas) andalso Tas =/= []) andalso
                al_null(al_cdr(Tas)) andalso
                (xa_air_v_op_tag(al_car(Tas)) =:= 'blk-ref') andalso
                (xa_air_v_op_arg1(al_car(Tas)) =:= Fh)) of
                true ->
                    Jargs = xa_air_v_op_arg2(al_car(Tas)),
                    case (Pidx < xa_list_len(Jargs)) of
                        true ->
                            case (xa_air_v_op_tag(al_nth(Pidx, Jargs)) =:= var) of
                                true ->
                                    case maps:is_key(xa_air_v_op_arg1(al_nth(Pidx, Jargs)), Fm) of
                                        true ->
                                            xa_air_usv_ops_free_p(xa_word_ziv_list_set(Jargs, Pidx, ['imm-i', 0], nil), Ivp, Bm, Am, Fm);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> xa_air_usv_ops_free_p(Tas, Ivp, Bm, Am, Fm)
            end
    end.

%% Rewrite cloned loop blocks `cblks` to carry raw `(sar0 i64)` instead of tagged `(ivp val (fix))`.
% local
% -spec xa_air_usv_rw_blks(any(), any(), integer(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_usv_rw_blks(Cblks, Fh, Pidx, Sar0, Cu, Cid, LmOp, Sw, CmpOp, Bm, Am, Fm, Acc) ->
    case (Cblks =:= nil orelse Cblks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_car(Cblks),
            Bn = xa_air_blk_name(Blk),
            IsH = (Bn =:= Fh),
            Ps = case al_truthy(IsH) of
                true -> xa_word_ziv_list_set(xa_air_blk_params(Blk), Pidx, [Sar0, "i64"], nil);
                false -> xa_air_blk_params(Blk)
            end,
            Insts = xa_air_blk_insts(Blk),
            Ni = xa_air_usv_rw_insts(Insts, 0, al_len(Insts), Sar0, Cu, Cid, LmOp, Sw, CmpOp, Bm, Am, Fm, nil),
            Tm = xa_air_blk_term(Blk),
            Ntm = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "jump") andalso
                al_truthy(begin
                    Tas = xa_air_term_args(Tm),
                    ((is_list(Tas) andalso Tas =/= []) andalso
                        al_null(al_cdr(Tas)) andalso
                        (xa_air_v_op_tag(al_car(Tas)) =:= 'blk-ref') andalso
                        (xa_air_v_op_arg1(al_car(Tas)) =:= Fh))
                end)) of
                true ->
                    Jref = al_car(xa_air_term_args(Tm)),
                    Jargs = xa_air_v_op_arg2(Jref),
                    Fv = xa_air_v_op_arg1(al_nth(Pidx, Jargs)),
                    xa_air_mk_term(
                        "jump",
                        [['blk-ref', Fh, xa_word_ziv_list_set(Jargs, Pidx, [var, maps:get(Fv, Fm, nil)], nil)]],
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    );
                false -> Tm
            end,
            xa_air_usv_rw_blks(
                al_cdr(Cblks),
                Fh,
                Pidx,
                Sar0,
                Cu,
                Cid,
                LmOp,
                Sw,
                CmpOp,
                Bm,
                Am,
                Fm,
                al_cons(xa_air_mk_blk(xa_air_blk_id(Blk), Bn, Ps, Ni, Ntm, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

% local
% -spec xa_air_usv_rw_insts(list(), integer(), integer(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_usv_rw_insts(Insts, I, N, Sar0, Cu, Cid, LmOp, Sw, CmpOp, Bm, Am, Fm, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (maps:is_key(D0, Bm) orelse maps:is_key(D0, Fm) orelse (D0 =:= Sar0))) of
                true -> xa_air_usv_rw_insts(Insts, al_wrap((I + 1)), N, Sar0, Cu, Cid, LmOp, Sw, CmpOp, Bm, Am, Fm, Acc);
                false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso maps:is_key(D0, Am)) of
                    true -> xa_air_usv_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Sar0,
                        Cu,
                        Cid,
                        LmOp,
                        Sw,
                        CmpOp,
                        Bm,
                        Am,
                        Fm,
                        al_cons(xa_air_mk_inst(Ds, "l.add", [[var, Sar0], ['imm-i', Cu]], nil, xa_air_inst_src(Ins), nil), Acc)
                    );
                    false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso (D0 =:= Cid)) of
                        true -> Na = case al_truthy(Sw) of
                            true -> [LmOp, [var, Sar0]];
                            false -> [[var, Sar0], LmOp]
                        end,
                        xa_air_usv_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Sar0,
                            Cu,
                            Cid,
                            LmOp,
                            Sw,
                            CmpOp,
                            Bm,
                            Am,
                            Fm,
                            al_cons(xa_air_mk_inst(Ds, CmpOp, Na, xa_air_inst_facts(Ins), xa_air_inst_src(Ins), nil), Acc)
                        );
                        false -> xa_air_usv_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Sar0,
                            Cu,
                            Cid,
                            LmOp,
                            Sw,
                            CmpOp,
                            Bm,
                            Am,
                            Fm,
                            al_cons(Ins, Acc)
                        )
                    end
                end
            end
    end.

% local
% -spec xa_air_usv_find_sar0(list(), integer(), integer(), any()) -> any().
xa_air_usv_find_sar0(Fi, I, N, Ivx) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Fi, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.sar") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= Ivx) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> xa_air_usv_find_sar0(Fi, al_wrap((I + 1)), N, Ivx)
            end
    end.

%% Replace `xa-air-opt-loop-unbox-iv-sar` with post-DCE whole-function `xa-air-opt-unbox-sar-fn` that scans every
%% `loop-header` block carrying `(ivp val (fix))` with a hoisted `sar0 = (l.sar (l.val.bits ivp) 3)` and single
%% dominating entry edge (e.g. BCE fast clone `entry_lf0`), unboxing `(ivp val)` -> `(sar0 i64)` with zero dead-block interference.
% local
% -spec xa_air_usv_collect_preds(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_usv_collect_preds(Blocks, B, Nb, Hnm, EntAcc, BackAcc) ->
    case (B >= Nb) of
        true -> al_cons(EntAcc, BackAcc);
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Hits = xa_air_usv_brefs_to(Tas, Hnm, 0, nil),
            case (Hits =:= nil orelse Hits =:= []) of
                true -> xa_air_usv_collect_preds(Blocks, al_wrap((B + 1)), Nb, Hnm, EntAcc, BackAcc);
                false -> case ((al_str(xa_air_term_op(Tm)) =:= "jump") andalso (xa_list_len(Hits) =:= 1)) of
                    true -> xa_air_usv_collect_preds(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Hnm,
                        EntAcc,
                        al_cons(al_cons(B, al_car(Hits)), BackAcc)
                    );
                    false -> xa_air_usv_collect_preds(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Hnm,
                        al_cons(al_cons(B, Hits), EntAcc),
                        BackAcc
                    )
                end
            end
    end.

%% Collect all incoming edges targeting `hnm`, including nested `sw-arm` targets (which mark `'sw` so the pass rejects).
% local
% -spec xa_air_usv_brefs_to(any(), any(), integer(), any()) -> any().
xa_air_usv_brefs_to(Tas, Hnm, Idx, Acc) ->
    case (Tas =:= nil orelse Tas =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Tas),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (xa_air_v_op_arg1(A) =:= Hnm)) of
                true -> xa_air_usv_brefs_to(
                    al_cdr(Tas),
                    Hnm,
                    al_wrap((Idx + 1)),
                    al_cons(al_cons(Idx, xa_air_v_op_arg2(A)), Acc)
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> Bref = xa_air_v_op_arg2(A),
                    xa_air_usv_brefs_to(
                        al_cdr(Tas),
                        Hnm,
                        al_wrap((Idx + 1)),
                        case ((not (xa_air_v_op_tag(Bref) =:= 'blk-ref')) orelse (xa_air_v_op_arg1(Bref) =:= Hnm)) of
                            true -> al_cons([-1], Acc);
                            false -> Acc
                        end
                    );
                    false -> xa_air_usv_brefs_to(al_cdr(Tas), Hnm, al_wrap((Idx + 1)), Acc)
                end
            end
    end.

%% Infer constant positive multiple-of-8 stride `c` across all back-edge jump args at `pidx`, else -1.
% local
% -spec xa_air_usv_infer_stride(any(), list(), integer(), any(), integer()) -> integer().
xa_air_usv_infer_stride(Backs, Blocks, Pidx, Ivp, C) ->
    case (Backs =:= nil orelse Backs =:= []) of
        true -> C;
        false ->
            B = al_car(al_car(Backs)),
            Jargs = al_cdr(al_cdr(al_car(Backs))),
            Arg = case (Pidx < xa_list_len(Jargs)) of
                true -> al_nth(Pidx, Jargs);
                false -> nil
            end,
            case ((Arg =:= nil orelse Arg =:= []) orelse (not (xa_air_v_op_tag(Arg) =:= var))) of
                true -> -1;
                false ->
                    St = xa_air_usv_back_step(xa_air_blk_insts(al_at(Blocks, B)), xa_air_v_op_arg1(Arg), Ivp),
                    case ((St =< 8) orelse (not ((St band 7) =:= 0))) of
                        true -> -1;
                        false -> case ((C > 0) andalso (not (St =:= C))) of
                            true -> -1;
                            false -> xa_air_usv_infer_stride(al_cdr(Backs), Blocks, Pidx, Ivp, St)
                        end
                    end
            end
    end.

% local
% -spec xa_air_usv_back_step(list(), any(), any()) -> integer().
xa_air_usv_back_step(Insts, Fv, Ivp) ->
    N = al_len(Insts),
    Fi = xa_word_l_find_def(Insts, 0, N, Fv),
    Fop = case (Fi =:= nil orelse Fi =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(Fi))
    end,
    Fas = case (Fi =:= nil orelse Fi =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Fi)
    end,
    case (not ((Fop =:= "l.fix.word") andalso
        (is_list(Fas) andalso Fas =/= []) andalso
        al_null(al_cdr(Fas)) andalso
        (xa_air_v_op_tag(al_car(Fas)) =:= var))) of
        true -> -1;
        false ->
            Ai = xa_word_l_find_def(Insts, 0, N, xa_air_v_op_arg1(al_car(Fas))),
            Aop = case (Ai =:= nil orelse Ai =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Ai))
            end,
            Aas = case (Ai =:= nil orelse Ai =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ai)
            end,
            case (not ((Aop =:= "l.add") andalso
                (xa_list_len(Aas) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Aas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Aas)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Aas)))))) of
                true -> -1;
                false ->
                    Bi = xa_word_l_find_def(Insts, 0, N, xa_air_v_op_arg1(al_nth(0, Aas))),
                    Bop = case (Bi =:= nil orelse Bi =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Bi))
                    end,
                    Bas = case (Bi =:= nil orelse Bi =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Bi)
                    end,
                    case ((Bop =:= "l.val.bits") andalso
                        (is_list(Bas) andalso Bas =/= []) andalso
                        al_null(al_cdr(Bas)) andalso
                        (xa_air_v_op_tag(al_car(Bas)) =:= var) andalso
                        (xa_air_v_op_arg1(al_car(Bas)) =:= Ivp)) of
                        true -> xa_air_v_op_arg1(al_nth(1, Aas));
                        false -> -1
                    end
            end
    end.

%% Scan all `loop-header` blocks post-DCE and unbox `(ivp val (fix))` -> `(sar0 i64)` when safe.
% local
% -spec xa_air_usv_try_hdr(list(), integer(), integer(), any(), any()) -> any().
xa_air_usv_try_hdr(Blocks, H, Nb, Blkidx, Valtbl) ->
    Hblk = al_at(Blocks, H),
    Hnm = xa_air_blk_name(Hblk),
    Hps = xa_air_blk_params(Hblk),
    Hi = xa_air_blk_insts(Hblk),
    xa_air_usv_try_params(Blocks, H, Nb, Hnm, Hps, 0, Hi, Blkidx, Valtbl).

%% True when block `enm` terminates immediately (`ret` / `tailcall*`) and cannot reach `hnm`.
% local
% -spec xa_air_usv_exit_blk_p(list(), any(), any()) -> any().
xa_air_usv_exit_blk_p(Blocks, Blkidx, Enm) ->
    Bid = maps:get(Enm, Blkidx, nil),
    Tm = case (Bid =:= nil orelse Bid =:= []) of
        true -> nil;
        false -> xa_air_blk_term(al_at(Blocks, Bid))
    end,
    Op = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    ((Op =:= "ret") orelse
        (Op =:= "tailcall") orelse
        (Op =:= "tailcall.u") orelse
        (Op =:= "tailcall.rt")).

%% True when `lv` is defined in `blocks` as `(l.val.bits ls)` (matching `lspec = ('val ls)`).
% local
% -spec xa_air_usv_lv_matches_p(list(), integer(), integer(), any(), any()) -> any().
xa_air_usv_lv_matches_p(Blocks, B, Nb, Lv, Lspec) ->
    case (al_car(Lspec) =:= imm) of
        true -> nil;
        false -> case (B >= Nb) of
            true -> nil;
            false -> Insts = xa_air_blk_insts(al_at(Blocks, B)),
            Di = xa_word_l_find_def(Insts, 0, al_len(Insts), Lv),
            case (Di =:= nil orelse Di =:= []) of
                true -> xa_air_usv_lv_matches_p(Blocks, al_wrap((B + 1)), Nb, Lv, Lspec);
                false ->
                    As = xa_air_inst_args(Di),
                    ((al_str(xa_air_inst_op(Di)) =:= "l.val.bits") andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_null(al_cdr(As)) andalso
                        (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_car(As)) =:= al_nth(1, Lspec)))
            end
        end
    end.

%% Compute the set of `i64`/`b1` vars in `einsts` whose non-zero/true value is required by `ok` being true
%% (unwraps `ok = (l.ne a 0)`, `a = (l.and x y)`, `z = (l.zext i64 b)` in a bounded tail-recursive worklist).
% local
% -spec xa_air_usv_req_set(list(), integer(), any(), any(), integer()) -> any().
xa_air_usv_req_set(Einsts, N, Wl, Seen, Fuel) ->
    case ((Wl =:= nil orelse Wl =:= []) orelse (Fuel =< 0)) of
        true -> Seen;
        false ->
            V = al_car(Wl),
            case maps:is_key(V, Seen) of
                true -> xa_air_usv_req_set(Einsts, N, al_cdr(Wl), Seen, Fuel);
                false ->
                    Seen1 = al_put(Seen, V, true),
                    Ins = xa_word_l_find_def(Einsts, 0, N, V),
                    Op = case (Ins =:= nil orelse Ins =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Ins))
                    end,
                    As = case (Ins =:= nil orelse Ins =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Ins)
                    end,
                    Wl1 = case ((Op =:= "l.ne") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 0)) of
                        true -> al_cons(xa_air_v_op_arg1(al_nth(0, As)), al_cdr(Wl));
                        false -> case ((Op =:= "l.zext") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                            true -> al_cons(xa_air_v_op_arg1(al_nth(1, As)), al_cdr(Wl));
                            false -> case ((Op =:= "l.and") andalso (xa_list_len(As) =:= 2)) of
                                true -> W0 = case (xa_air_v_op_tag(al_nth(0, As)) =:= var) of
                                    true -> al_cons(xa_air_v_op_arg1(al_nth(0, As)), al_cdr(Wl));
                                    false -> al_cdr(Wl)
                                end,
                                W1 = case (xa_air_v_op_tag(al_nth(1, As)) =:= var) of
                                    true -> al_cons(xa_air_v_op_arg1(al_nth(1, As)), W0);
                                    false -> W0
                                end,
                                W1;
                                false -> al_cdr(Wl)
                            end
                        end
                    end,
                    xa_air_usv_req_set(Einsts, N, Wl1, Seen1, al_wrap((Fuel - 1)))
            end
    end.

%% Verify `hblk` carries `"lv-bce-fh"`, its header branch exits immediately on `iv >= lim` (`ret`/`tailcall*`),
%% and `eblk`'s true-arm `br` condition strictly requires `lc = (l.add lv (i c)); cg = (l.gt lc lv)` on the exact
%% same `lspec` limit — proving `iv < lim <= INT64_MAX - c`, so tagged `iv + c` can NEVER wrap signed `i64`.
% local
% -spec xa_air_usv_no_ovf_p(list(), any(), any(), any(), integer(), any(), any(), any(), any(), integer()) -> any().
xa_air_usv_no_ovf_p(Blocks, Blkidx, Hblk, Eblk, EargIdx, Cid, Lspec, CmpOp, Sw, C) ->
    Htm = xa_air_blk_term(Hblk),
    Etm = xa_air_blk_term(Eblk),
    Htas = case (Htm =:= nil orelse Htm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Htm)
    end,
    Etas = case (Etm =:= nil orelse Etm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Etm)
    end,
    ExArm = case ((not al_truthy(Sw)) andalso (CmpOp =:= "l.ge")) of
        true -> 1;
        false -> case ((not al_truthy(Sw)) andalso (CmpOp =:= "l.lt")) of
            true -> 2;
            false -> case (al_truthy(Sw) andalso (CmpOp =:= "l.le")) of
                true -> 1;
                false -> case (al_truthy(Sw) andalso (CmpOp =:= "l.gt")) of
                    true -> 2;
                    false -> -1
                end
            end
        end
    end,
    CmpOk = case (ExArm > 0) of
        true ->
            case (not (Htm =:= nil orelse Htm =:= [])) of
                true ->
                    case (al_str(xa_air_term_op(Htm)) =:= "br") of
                        true ->
                            case (xa_list_len(Htas) =:= 3) of
                                true ->
                                    case (xa_air_v_op_tag(al_nth(0, Htas)) =:= var) of
                                        true ->
                                            case (xa_air_v_op_arg1(al_nth(0, Htas)) =:= Cid) of
                                                true ->
                                                    case (xa_air_v_op_tag(al_nth(ExArm, Htas)) =:= 'blk-ref') of
                                                        true ->
                                                            xa_air_usv_exit_blk_p(Blocks, Blkidx, xa_air_v_op_arg1(al_nth(ExArm, Htas)));
                                                        false -> nil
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
            end;
        false -> nil
    end,
    Einsts = xa_air_blk_insts(Eblk),
    En = al_len(Einsts),
    OkV = case ((not (Etm =:= nil orelse Etm =:= [])) andalso
        (al_str(xa_air_term_op(Etm)) =:= "br") andalso
        (EargIdx =:= 1) andalso
        (xa_list_len(Etas) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Etas)) =:= var)) of
        true -> xa_air_v_op_arg1(al_nth(0, Etas));
        false -> nil
    end,
    Req = case (OkV =:= nil orelse OkV =:= []) of
        true -> nil;
        false -> xa_air_usv_req_set(Einsts, En, [OkV], #{}, 64)
    end,
    EbOk = case (not (Req =:= nil orelse Req =:= [])) of
        true ->
            xa_air_usv_eb_has_ovf_chk_p(Blocks, Einsts, 0, En, C, Lspec, Req);
        false -> nil
    end,
    case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Hblk), "lv-bce-fh")) of
        true ->
            case al_truthy(CmpOk) of true -> EbOk; false -> nil end;
        false -> nil
    end.

%% True when `einsts` contains `lc = (l.add lv (i c))` followed by `cg = (l.gt lc lv)` with `cg` in `req` and `lv` == `lspec`.
% local
% -spec xa_air_usv_eb_has_ovf_chk_p(list(), list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_usv_eb_has_ovf_chk_p(Blocks, Einsts, I, N, C, Lspec, Req) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Einsts, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.add") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= C) andalso
                al_truthy(xa_air_usv_lv_matches_p(Blocks, 0, al_len(Blocks), xa_air_v_op_arg1(al_nth(0, As)), Lspec)) andalso
                al_truthy(xa_air_usv_eb_has_gt_p(
                    Einsts,
                    al_wrap((I + 1)),
                    N,
                    xa_air_v_dst_name(al_car(Ds)),
                    xa_air_v_op_arg1(al_nth(0, As)),
                    Req
                ))) of
                true -> true;
                false -> xa_air_usv_eb_has_ovf_chk_p(Blocks, Einsts, al_wrap((I + 1)), N, C, Lspec, Req)
            end
    end.

% local
% -spec xa_air_usv_eb_has_gt_p(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_usv_eb_has_gt_p(Einsts, I, N, Lc, Lv, Req) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Einsts, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.gt") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                maps:is_key(xa_air_v_dst_name(al_car(Ds)), Req) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= Lc) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= Lv)) of
                true -> true;
                false -> xa_air_usv_eb_has_gt_p(Einsts, al_wrap((I + 1)), N, Lc, Lv, Req)
            end
    end.

% local
% -spec xa_air_usv_try_params(list(), integer(), integer(), any(), any(), integer(), list(), any(), any()) -> any().
xa_air_usv_try_params(Blocks, H, Nb, Hnm, Ps, Pidx, Hi, Blkidx, Valtbl) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            P = al_car(Ps),
            Ivp = xa_air_v_dst_name(P),
            IsFix = case (al_str(xa_air_v_param_type(P)) =:= "val") of
                true ->
                    xa_air_opt_licm_tag_p(xa_air_v_param_facts(P), "fix");
                false -> nil
            end,
            Ivx = case al_truthy(IsFix) of
                true -> xa_air_opt_loop_find_ivx(Hi, 0, al_len(Hi), Ivp);
                false -> nil
            end,
            Sar0 = case (Ivx =:= nil orelse Ivx =:= []) of
                true -> nil;
                false -> xa_air_usv_find_sar0(Hi, 0, al_len(Hi), Ivx)
            end,
            case ((Sar0 =:= nil orelse Sar0 =:= []) orelse
                (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, H)), "lv-bce-fh")))) of
                true -> xa_air_usv_try_params(Blocks, H, Nb, Hnm, al_cdr(Ps), al_wrap((Pidx + 1)), Hi, Blkidx, Valtbl);
                false ->
                    Pr = xa_air_usv_collect_preds(Blocks, 0, Nb, Hnm, nil, nil),
                    Ents = al_car(Pr),
                    Backs = al_cdr(Pr),
                    C = case ((xa_list_len(Ents) =:= 1) andalso
                        (xa_list_len(al_cdr(al_car(Ents))) =:= 1) andalso
                        (al_car(al_car(al_cdr(al_car(Ents)))) >= 0) andalso
                        (is_list(Backs) andalso Backs =/= [])) of
                        true -> xa_air_usv_infer_stride(Backs, Blocks, Pidx, Ivp, 0);
                        false -> -1
                    end,
                    case (C =< 8) of
                        true -> xa_air_usv_try_params(Blocks, H, Nb, Hnm, al_cdr(Ps), al_wrap((Pidx + 1)), Hi, Blkidx, Valtbl);
                        false ->
                            Eb = al_car(al_car(Ents)),
                            Ehit = al_car(al_cdr(al_car(Ents))),
                            EargIdx = al_car(Ehit),
                            Edps = al_cdr(Ehit),
                            Eblk = al_at(Blocks, Eb),
                            Blist = xa_air_usv_vec_to_list(Blocks, 0, Nb, Eb, nil),
                            Ck = xa_air_usv_check(Blist, Hnm, Pidx, Ivp, Ivx, Sar0, C, Valtbl, xa_air_blk_params(al_at(Blocks, 0))),
                            case ((Ck =:= nil orelse Ck =:= []) orelse
                                (not al_truthy(xa_air_usv_no_ovf_p(
                                    Blocks,
                                    Blkidx,
                                    al_at(Blocks, H),
                                    Eblk,
                                    EargIdx,
                                    al_nth(3, Ck),
                                    al_nth(4, Ck),
                                    al_nth(6, Ck),
                                    al_nth(5, Ck),
                                    C
                                ))) orelse
                                (not al_truthy(xa_air_usv_ops_free_p(
                                    xa_air_blk_insts_args_all(Eblk),
                                    Ivp,
                                    al_nth(0, Ck),
                                    al_nth(1, Ck),
                                    al_nth(2, Ck)
                                )))) of
                                true -> xa_air_usv_try_params(Blocks, H, Nb, Hnm, al_cdr(Ps), al_wrap((Pidx + 1)), Hi, Blkidx, Valtbl);
                                false ->
                                    B0B = xa_air_opt_loop_fresh_blk("lv_ub", "", 0, Valtbl, #{}),
                                    B0U = xa_air_opt_loop_fresh_blk("lv_u0", "", 0, Valtbl, al_put(#{}, B0B, true)),
                                    Tk1 = al_put(al_put(#{}, B0B, true), B0U, true),
                                    InitOp = al_nth(Pidx, Edps),
                                    I0 = xa_air_mk_inst([[B0B, "i64"]], "l.val.bits", [InitOp], nil, nil, nil),
                                    I1 = xa_air_mk_inst([[B0U, "i64"]], "l.sar", [[var, B0B], ['imm-i', 3]], nil, nil, nil),
                                    Lspec = al_nth(4, Ck),
                                    LmR = case (al_car(Lspec) =:= imm) of
                                        true -> [['imm-i', al_nth(1, Lspec)], [I0, I1]];
                                        false ->
                                            Lb = xa_air_opt_loop_fresh_blk("lv_lb", "", 0, Valtbl, Tk1),
                                            Lu = xa_air_opt_loop_fresh_blk("lv_lu", "", 0, Valtbl, al_put(Tk1, Lb, true)),
                                            [
                                                [var, Lu],
                                                [
                                                    I0,
                                                    I1,
                                                    xa_air_mk_inst([[Lb, "i64"]], "l.val.bits", [[var, al_nth(1, Lspec)]], nil, nil, nil),
                                                    xa_air_mk_inst([[Lu, "i64"]], "l.sar", [[var, Lb], ['imm-i', 3]], nil, nil, nil)
                                                ]
                                            ]
                                    end,
                                    Etm = xa_air_blk_term(Eblk),
                                    Etas = xa_word_ziv_list_set(
                                        xa_air_term_args(Etm),
                                        EargIdx,
                                        ['blk-ref', Hnm, xa_word_ziv_list_set(Edps, Pidx, [var, B0U], nil)],
                                        nil
                                    ),
                                    Neblk = xa_air_mk_blk(
                                        Eb,
                                        xa_air_blk_name(Eblk),
                                        xa_air_blk_params(Eblk),
                                        xa_air_list_to_vec((lists:reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(Eblk), 0, al_len(xa_air_blk_insts(Eblk)), nil)) ++ al_nth(1, LmR))),
                                        xa_air_mk_term(xa_air_term_op(Etm), Etas, xa_air_term_src(Etm), xa_air_term_attrs(Etm)),
                                        xa_air_blk_attrs(Eblk)
                                    ),
                                    Rblks = xa_air_usv_rw_blks(
                                        Blist,
                                        Hnm,
                                        Pidx,
                                        Sar0,
                                        (C bsr 3),
                                        al_nth(3, Ck),
                                        al_nth(0, LmR),
                                        al_nth(5, Ck),
                                        al_nth(6, Ck),
                                        al_nth(0, Ck),
                                        al_nth(1, Ck),
                                        al_nth(2, Ck),
                                        nil
                                    ),
                                    xa_air_usv_repack_blks(Rblks, Eb, Neblk, 0, Nb, nil)
                            end
                    end
            end
    end.

% local
% -spec xa_air_usv_vec_to_list(list(), integer(), integer(), integer(), any()) -> any().
xa_air_usv_vec_to_list(Blocks, I, Nb, Skip, Acc) ->
    case (I >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_usv_vec_to_list(
                Blocks,
                al_wrap((I + 1)),
                Nb,
                Skip,
                case (I =:= Skip) of
                    true -> Acc;
                    false -> al_cons(al_at(Blocks, I), Acc)
                end
            )
    end.

% local
% -spec xa_air_usv_repack_blks(any(), integer(), any(), integer(), integer(), any()) -> any().
xa_air_usv_repack_blks(Rblks, Eb, Neblk, I, Nb, Acc) ->
    case (I >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> case (I =:= Eb) of
            true -> xa_air_usv_repack_blks(Rblks, Eb, Neblk, al_wrap((I + 1)), Nb, al_cons(Neblk, Acc));
            false -> xa_air_usv_repack_blks(al_cdr(Rblks), Eb, Neblk, al_wrap((I + 1)), Nb, al_cons(al_car(Rblks), Acc))
        end
    end.

% local
xa_air_blk_insts_args_all(Blk) ->
    xa_air_usv_insts_args_loop(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), nil).

% local
% -spec xa_air_usv_insts_args_loop(list(), integer(), integer(), any()) -> any().
xa_air_usv_insts_args_loop(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_usv_insts_args_loop(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_rev_prepend(xa_air_inst_args(al_at(Insts, I)), Acc)
            )
    end.

%% Public entry: Post-DCE raw-IV unboxing for BCE fast-clone loop headers with hoisted `lv_s* = (l.sar iv 3)`.
xa_air_opt_unbox_sar_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Blkidx = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            Nb2 = xa_air_usv_scan_hdrs(Blocks, 0, Nb, Blkidx, Vt),
            case (Nb2 =:= nil orelse Nb2 =:= []) of
                true -> Fn;
                false -> xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, Nb2))
            end
    end.

% local
% -spec xa_air_usv_scan_hdrs(list(), integer(), integer(), any(), any()) -> any().
xa_air_usv_scan_hdrs(Blocks, B, Nb, Blkidx, Vt) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Hit = case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "loop-header")) of
                true -> xa_air_usv_try_hdr(Blocks, B, Nb, Blkidx, Vt);
                false -> nil
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xa_air_usv_scan_hdrs(Blocks, al_wrap((B + 1)), Nb, Blkidx, Vt)
            end
    end.

%% True when no block outside `bset` uses any variable in `dset` (traverses `var`, `blk-ref`, and `sw-arm`).
% -spec xa_air_sbb_no_escape_p(list(), integer(), integer(), any(), any()) -> any().
xa_air_sbb_no_escape_p(Blocks, B, Nb, Bset, Dset) ->
    case (B >= Nb) of
        true -> true;
        false -> case maps:is_key(B, Bset) of
            true -> xa_air_sbb_no_escape_p(Blocks, al_wrap((B + 1)), Nb, Bset, Dset);
            false -> Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            case (al_truthy(xa_air_sbb_insts_uses_any_p(Insts, 0, al_len(Insts), Dset)) orelse
                ((not (Tm =:= nil orelse Tm =:= [])) andalso
                    al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_term_args(Tm), Dset)))) of
                true -> nil;
                false -> xa_air_sbb_no_escape_p(Blocks, al_wrap((B + 1)), Nb, Bset, Dset)
            end
        end
    end.

% local
xa_air_sbb_ops_uses_any_p(As, Dset) ->
    case (As =:= nil orelse As =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(As)) =:= var) andalso maps:is_key(xa_air_v_op_arg1(al_car(As)), Dset)) of
            true -> true;
            false -> case ((xa_air_v_op_tag(al_car(As)) =:= 'blk-ref') andalso
                al_truthy(xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(al_car(As)), Dset))) of
                true -> true;
                false -> case ((xa_air_v_op_tag(al_car(As)) =:= 'sw-arm') andalso
                    al_truthy(begin
                        Bref = xa_air_v_op_arg2(al_car(As)),
                        case (not (xa_air_v_op_tag(Bref) =:= 'blk-ref')) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(Bref), Dset)
                        end
                    end)) of
                    true -> true;
                    false -> xa_air_sbb_ops_uses_any_p(al_cdr(As), Dset)
                end
            end
        end
    end.

% -spec xa_air_sbb_insts_uses_any_p(list(), integer(), integer(), any()) -> any().
xa_air_sbb_insts_uses_any_p(Insts, I, N, Dset) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_inst_args(al_at(Insts, I)), Dset)) of
            true -> true;
            false -> xa_air_sbb_insts_uses_any_p(Insts, al_wrap((I + 1)), N, Dset)
        end
    end.

%% Count distinct `(data sym)` LUTs among optional `dconst` moves in `us`.
% -spec xa_air_opt_licm_cnt_opt_dconst(any(), any(), any()) -> integer().
xa_air_opt_licm_cnt_opt_dconst(Us, Opt, Seen) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> al_len(Seen);
        false ->
            Ins = al_car(Us),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case (is_list(Ds) andalso Ds =/= []) of
                true -> al_nth(0, al_car(Ds));
                false -> nil
            end,
            xa_air_opt_licm_cnt_opt_dconst(
                al_cdr(Us),
                Opt,
                case ((not (Dn =:= nil orelse Dn =:= [])) andalso
                    maps:is_key(Dn, Opt) andalso
                    al_truthy(xa_air_opt_licm_dconst_p(Ins))) of
                    true -> al_put(Seen, xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins))), true);
                    false -> Seen
                end
            )
    end.

%% Drop optional `dconst` instructions when a safepoint-bearing loop has > 2 distinct LUTs.
xa_air_opt_licm_drop_opt_dconst(Us, Opt, Dropped, Acc) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Us),
            Dn = al_nth(0, al_car(xa_air_inst_dsts(Ins))),
            Drop = case case maps:is_key(Dn, Opt) of true -> xa_air_opt_licm_dconst_p(Ins); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_opt_licm_uses_dropped_p(Ins, Dropped)
            end,
            xa_air_opt_licm_drop_opt_dconst(
                al_cdr(Us),
                Opt,
                case al_truthy(Drop) of
                    true -> al_put(Dropped, Dn, true);
                    false -> Dropped
                end,
                case al_truthy(Drop) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

%% Depth-0 leaf `(l.sar opnd (i 3))` rewrite: `(i K)`, `(l.shl x 3)` when `fits60(x)`, `(l.shl x K)` when `uw+K <= 63`,
%% or safe constant `l.add`/`l.sub` of `(l.shl x 3)` (`uw <= 55`, `|K| <= 2^20`, `(K & 7) == 0`).
% local
xa_air_s3_try_op0(Opnd, DefM, UwM, Valtbl) ->
    case (xa_air_v_op_tag(Opnd) =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(Opnd),
        case al_truthy(xa_air_s3_fixnum_p(K)) of
            true -> [imm, (K bsr 3)];
            false -> nil
        end;
        false -> case (xa_air_v_op_tag(Opnd) =:= var) of
            true -> V = xa_air_v_op_arg1(Opnd),
            R0 = xa_air_s3_try_rw(V, DefM, UwM, Valtbl),
            case (not (R0 =:= nil orelse R0 =:= [])) of
                true -> R0;
                false ->
                    Ins = maps:get(V, DefM, nil),
                    case (Ins =:= nil orelse Ins =:= []) of
                        true -> nil;
                        false ->
                            Op = al_str(xa_air_inst_op(Ins)),
                            As = xa_air_inst_args(Ins),
                            case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                                (is_list(As) andalso As =/= []) andalso
                                al_pairp(al_cdr(As)) andalso
                                al_null(al_cdr(al_cdr(As))) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                ((xa_air_v_op_arg1(al_nth(1, As)) band 7) =:= 0) andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) >= -1048576) andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) =< 1048576)) of
                                true ->
                                    X = xa_air_s3_shl3_fit(xa_air_v_op_arg1(al_nth(0, As)), DefM, UwM, Valtbl),
                                    Ux = case (X =:= nil orelse X =:= []) of
                                        true -> nil;
                                        false -> maps:get(X, UwM, nil)
                                    end,
                                    case ((not (Ux =:= nil orelse Ux =:= [])) andalso (Ux =< 55)) of
                                        true -> [bw, Op, [copy, X], [imm, (xa_air_v_op_arg1(al_nth(1, As)) bsr 3)]];
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end;
            false -> nil
        end
    end.

% local
xa_air_s3_try_op1(Opnd, DefM, UwM, Valtbl) ->
    R0 = xa_air_s3_try_op0(Opnd, DefM, UwM, Valtbl),
    case (not (R0 =:= nil orelse R0 =:= [])) of
        true -> R0;
        false -> case (not (xa_air_v_op_tag(Opnd) =:= var)) of
            true -> nil;
            false -> Ins = maps:get(xa_air_v_op_arg1(Opnd), DefM, nil),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case (((Op =:= "l.or") orelse (Op =:= "l.and") orelse (Op =:= "l.xor")) andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_pairp(al_cdr(As)) andalso
                        al_null(al_cdr(al_cdr(As)))) of
                        true ->
                            Ra = xa_air_s3_try_op0(al_nth(0, As), DefM, UwM, Valtbl),
                            case (Ra =:= nil orelse Ra =:= []) of
                                true -> nil;
                                false ->
                                    Rb = xa_air_s3_try_op0(al_nth(1, As), DefM, UwM, Valtbl),
                                    case (Rb =:= nil orelse Rb =:= []) of
                                        true -> nil;
                                        false -> [bw, Op, Ra, Rb]
                                    end
                            end;
                        false -> nil
                    end
            end
        end
    end.

%% Depth-2 non-recursive `(l.sar opnd (i 3))` rewriter.
% -spec xa_air_s3_try_op(any(), any(), any(), any(), integer()) -> any().
xa_air_s3_try_op(Opnd, DefM, UwM, Valtbl, Depth) ->
    R0 = case (Depth =< 1) of
        true -> xa_air_s3_try_op1(Opnd, DefM, UwM, Valtbl);
        false -> xa_air_s3_try_op0(Opnd, DefM, UwM, Valtbl)
    end,
    case ((not (R0 =:= nil orelse R0 =:= [])) orelse
        (Depth =< 1) orelse
        (not (xa_air_v_op_tag(Opnd) =:= var))) of
        true -> R0;
        false ->
            Ins = maps:get(xa_air_v_op_arg1(Opnd), DefM, nil),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case (((Op =:= "l.or") orelse (Op =:= "l.and") orelse (Op =:= "l.xor")) andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_pairp(al_cdr(As)) andalso
                        al_null(al_cdr(al_cdr(As)))) of
                        true ->
                            Ra = xa_air_s3_try_op1(al_nth(0, As), DefM, UwM, Valtbl),
                            case (Ra =:= nil orelse Ra =:= []) of
                                true -> nil;
                                false ->
                                    Rb = xa_air_s3_try_op1(al_nth(1, As), DefM, UwM, Valtbl),
                                    case (Rb =:= nil orelse Rb =:= []) of
                                        true -> nil;
                                        false -> [bw, Op, Ra, Rb]
                                    end
                            end;
                        false -> nil
                    end
            end
    end.

%% Non-recursive depth-2 emitter for rewritten `(l.sar _ 3)` operand `r`.
% local
xa_air_s3_emit_r0(R, Pfx, Valtbl, Taken, Acc) ->
    case (al_car(R) =:= copy) of
        true -> [[var, al_nth(1, R)], Acc, Taken];
        false -> case (al_car(R) =:= imm) of
            true -> [['imm-i', al_nth(1, R)], Acc, Taken];
            false -> case (al_car(R) =:= shl) of
                true -> T0 = xa_air_opt_loop_fresh_blk(Pfx, "_s", 0, Valtbl, Taken),
                I0 = xa_air_mk_inst(
                    [[T0, "i64"]],
                    "l.shl",
                    [[var, al_nth(1, R)], ['imm-i', al_nth(2, R)]],
                    nil,
                    nil,
                    nil
                ),
                [[var, T0], al_cons(I0, Acc), al_put(Taken, T0, true)];
                false -> nil
            end
        end
    end.

% local
xa_air_s3_emit_r1(R, Pfx, Valtbl, Taken, Acc) ->
    case (not (al_car(R) =:= bw)) of
        true -> xa_air_s3_emit_r0(R, Pfx, Valtbl, Taken, Acc);
        false ->
            Ea = xa_air_s3_emit_r0(al_nth(2, R), (Pfx ++ "l"), Valtbl, Taken, Acc),
            Eb = xa_air_s3_emit_r0(al_nth(3, R), (Pfx ++ "r"), Valtbl, al_nth(2, Ea), al_nth(1, Ea)),
            T0 = xa_air_opt_loop_fresh_blk(Pfx, "_b", 0, Valtbl, al_nth(2, Eb)),
            I0 = xa_air_mk_inst([[T0, "i64"]], al_nth(1, R), [al_nth(0, Ea), al_nth(0, Eb)], nil, nil, nil),
            [[var, T0], al_cons(I0, al_nth(1, Eb)), al_put(al_nth(2, Eb), T0, true)]
    end.

xa_air_s3_emit_r(R, Pfx, Valtbl, Taken, Acc) ->
    case (not (al_car(R) =:= bw)) of
        true -> xa_air_s3_emit_r0(R, Pfx, Valtbl, Taken, Acc);
        false ->
            Ea = xa_air_s3_emit_r1(al_nth(2, R), (Pfx ++ "l"), Valtbl, Taken, Acc),
            Eb = xa_air_s3_emit_r1(al_nth(3, R), (Pfx ++ "r"), Valtbl, al_nth(2, Ea), al_nth(1, Ea)),
            T0 = xa_air_opt_loop_fresh_blk(Pfx, "_b", 0, Valtbl, al_nth(2, Eb)),
            I0 = xa_air_mk_inst([[T0, "i64"]], al_nth(1, R), [al_nth(0, Ea), al_nth(0, Eb)], nil, nil, nil),
            [[var, T0], al_cons(I0, al_nth(1, Eb)), al_put(al_nth(2, Eb), T0, true)]
    end.

%% Non-recursive depth-2 `shl 3`-cancelled operand tree builder & emitter for `xa-air-s3-try-cmp`.
% local
xa_air_s3_cmp_tree0(V, DefM, UwM, Valtbl) ->
    S0 = xa_air_s3_shl3_fit(V, DefM, UwM, Valtbl),
    case (not (S0 =:= nil orelse S0 =:= [])) of
        true -> [var, S0];
        false -> nil
    end.

% local
xa_air_s3_cmp_tree1(V, DefM, UwM, Valtbl) ->
    S0 = xa_air_s3_cmp_tree0(V, DefM, UwM, Valtbl),
    case (not (S0 =:= nil orelse S0 =:= [])) of
        true -> S0;
        false ->
            Ins = maps:get(V, DefM, nil),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case (((Op =:= "l.or") orelse (Op =:= "l.and") orelse (Op =:= "l.xor")) andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_pairp(al_cdr(As)) andalso
                        al_null(al_cdr(al_cdr(As))) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                        true ->
                            Ra = xa_air_s3_cmp_tree0(xa_air_v_op_arg1(al_nth(0, As)), DefM, UwM, Valtbl),
                            case (Ra =:= nil orelse Ra =:= []) of
                                true -> nil;
                                false ->
                                    Rb = xa_air_s3_cmp_tree0(xa_air_v_op_arg1(al_nth(1, As)), DefM, UwM, Valtbl),
                                    case (Rb =:= nil orelse Rb =:= []) of
                                        true -> nil;
                                        false -> [bw, Op, Ra, Rb]
                                    end
                            end;
                        false -> nil
                    end
            end
    end.

% local
% -spec xa_air_s3_cmp_tree(any(), any(), any(), any(), integer()) -> any().
xa_air_s3_cmp_tree(V, DefM, UwM, Valtbl, Depth) ->
    S0 = case (Depth =< 1) of
        true -> xa_air_s3_cmp_tree1(V, DefM, UwM, Valtbl);
        false -> xa_air_s3_cmp_tree0(V, DefM, UwM, Valtbl)
    end,
    case ((not (S0 =:= nil orelse S0 =:= [])) orelse (Depth =< 1)) of
        true -> S0;
        false ->
            Ins = maps:get(V, DefM, nil),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case (((Op =:= "l.or") orelse (Op =:= "l.and") orelse (Op =:= "l.xor")) andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_pairp(al_cdr(As)) andalso
                        al_null(al_cdr(al_cdr(As))) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                        true ->
                            Ra = xa_air_s3_cmp_tree1(xa_air_v_op_arg1(al_nth(0, As)), DefM, UwM, Valtbl),
                            case (Ra =:= nil orelse Ra =:= []) of
                                true -> nil;
                                false ->
                                    Rb = xa_air_s3_cmp_tree1(xa_air_v_op_arg1(al_nth(1, As)), DefM, UwM, Valtbl),
                                    case (Rb =:= nil orelse Rb =:= []) of
                                        true -> nil;
                                        false -> [bw, Op, Ra, Rb]
                                    end
                            end;
                        false -> nil
                    end
            end
    end.

% local
xa_air_s3_emit_ct1(Ct, Pfx, Valtbl, Taken, Acc) ->
    case (al_car(Ct) =:= var) of
        true -> [Ct, Acc, Taken];
        false ->
            T0 = xa_air_opt_loop_fresh_blk(Pfx, "_c", 0, Valtbl, Taken),
            I0 = xa_air_mk_inst([[T0, "i64"]], al_nth(1, Ct), [al_nth(2, Ct), al_nth(3, Ct)], nil, nil, nil),
            [[var, T0], al_cons(I0, Acc), al_put(Taken, T0, true)]
    end.

% local
xa_air_s3_emit_ct(Ct, Pfx, Valtbl, Taken, Acc) ->
    case (al_car(Ct) =:= var) of
        true -> [Ct, Acc, Taken];
        false ->
            Ea = xa_air_s3_emit_ct1(al_nth(2, Ct), (Pfx ++ "l"), Valtbl, Taken, Acc),
            Eb = xa_air_s3_emit_ct1(al_nth(3, Ct), (Pfx ++ "r"), Valtbl, al_nth(2, Ea), al_nth(1, Ea)),
            T0 = xa_air_opt_loop_fresh_blk(Pfx, "_c", 0, Valtbl, al_nth(2, Eb)),
            I0 = xa_air_mk_inst([[T0, "i64"]], al_nth(1, Ct), [al_nth(0, Ea), al_nth(0, Eb)], nil, nil, nil),
            [[var, T0], al_cons(I0, al_nth(1, Eb)), al_put(al_nth(2, Eb), T0, true)]
    end.

%% Try bit-exact `shl 3` cancellation on a `b1` comparison `(l.eq/ne/lt/le/gt/ge a b)`.
xa_air_s3_try_cmp(Ins, Op, Ds, As, DefM, UwM, Valtbl, Pfx, Taken, Acc) ->
    case (not (al_truthy(xa_air_s3_cmp_op_p(Op)) andalso
        (is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        (al_str(xa_air_v_param_type(al_car(Ds))) =:= "b1") andalso
        (is_list(As) andalso As =/= []) andalso
        al_pairp(al_cdr(As)) andalso
        al_null(al_cdr(al_cdr(As))))) of
        true -> nil;
        false ->
            A0 = al_nth(0, As),
            A1 = al_nth(1, As),
            T0 = xa_air_v_op_tag(A0),
            T1 = xa_air_v_op_tag(A1),
            S0 = case (T0 =:= var) of
                true -> xa_air_s3_shl3_fit(xa_air_v_op_arg1(A0), DefM, UwM, Valtbl);
                false -> nil
            end,
            S1 = case (T1 =:= var) of
                true -> xa_air_s3_shl3_fit(xa_air_v_op_arg1(A1), DefM, UwM, Valtbl);
                false -> nil
            end,
            case ((not (S0 =:= nil orelse S0 =:= [])) andalso (not (S1 =:= nil orelse S1 =:= []))) of
                true -> [
                    al_cons(xa_air_mk_inst(Ds, Op, [[var, S0], [var, S1]], xa_air_inst_facts(Ins), xa_air_inst_src(Ins), nil), Acc),
                    Taken
                ];
                false -> case ((not (S0 =:= nil orelse S0 =:= [])) andalso
                    (T1 =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1))) andalso
                    ((xa_air_v_op_arg1(A1) band 7) =:= 0)) of
                    true -> [
                        al_cons(xa_air_mk_inst(
                            Ds,
                            Op,
                            [[var, S0], ['imm-i', (xa_air_v_op_arg1(A1) bsr 3)]],
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            nil
                        ), Acc),
                        Taken
                    ];
                    false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso
                        (T0 =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0))) andalso
                        ((xa_air_v_op_arg1(A0) band 7) =:= 0)) of
                        true -> [
                            al_cons(xa_air_mk_inst(
                                Ds,
                                Op,
                                [['imm-i', (xa_air_v_op_arg1(A0) bsr 3)], [var, S1]],
                                xa_air_inst_facts(Ins),
                                xa_air_inst_src(Ins),
                                nil
                            ), Acc),
                            Taken
                        ];
                        false -> case ((T0 =:= var) andalso
                            (T1 =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1))) andalso
                            (xa_air_v_op_arg1(A1) >= 0) andalso
                            ((xa_air_v_op_arg1(A1) band 7) =:= 0)) of
                            true -> Ap = xa_air_s3_and_shl3(xa_air_v_op_arg1(A0), DefM),
                            case (not (Ap =:= nil orelse Ap =:= [])) of
                                true ->
                                    Ta = xa_air_opt_loop_fresh_blk(Pfx, "_m", 0, Valtbl, Taken),
                                    Ia = xa_air_mk_inst([[Ta, "i64"]], "l.and", [[var, al_car(Ap)], ['imm-i', al_cdr(Ap)]], nil, nil, nil),
                                    Ic = xa_air_mk_inst(
                                        Ds,
                                        Op,
                                        [[var, Ta], ['imm-i', (xa_air_v_op_arg1(A1) bsr 3)]],
                                        xa_air_inst_facts(Ins),
                                        xa_air_inst_src(Ins),
                                        nil
                                    ),
                                    [[Ic | al_cons(Ia, Acc)], al_put(Taken, Ta, true)];
                                false ->
                                    Ct = xa_air_s3_cmp_tree(xa_air_v_op_arg1(A0), DefM, UwM, Valtbl, 2),
                                    case (Ct =:= nil orelse Ct =:= []) of
                                        true -> nil;
                                        false ->
                                            Ec = xa_air_s3_emit_ct(Ct, Pfx, Valtbl, Taken, Acc),
                                            Ic_1 = xa_air_mk_inst(
                                                Ds,
                                                Op,
                                                [al_nth(0, Ec), ['imm-i', (xa_air_v_op_arg1(A1) bsr 3)]],
                                                xa_air_inst_facts(Ins),
                                                xa_air_inst_src(Ins),
                                                nil
                                            ),
                                            [al_cons(Ic_1, al_nth(1, Ec)), al_nth(2, Ec)]
                                    end
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Map every proven immutable object-length load `(l.load i64 base 3/6)` (guaranteed `0 <= len < 2^56`) to its defining block index `b`.
% -spec xa_air_bp_objlen_def_blk(list(), integer(), integer(), any(), any()) -> any().
xa_air_bp_objlen_def_blk(Blocks, B, Nb, Valtbl, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_bp_objlen_def_blk(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Valtbl,
                xa_air_bp_objlen_insts(Insts, 0, al_len(Insts), B, Valtbl, M)
            )
    end.

% local
% -spec xa_air_bp_objlen_insts(list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_bp_objlen_insts(Insts, I, N, B, Valtbl, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            Ok = case (al_str(xa_air_inst_op(Ins)) =:= "l.load") of
                true ->
                    case (is_list(Ds) andalso Ds =/= []) of
                        true ->
                            case al_null(al_cdr(Ds)) of
                                true ->
                                    case (al_str(xa_air_v_param_type(al_car(Ds))) =:= "i64") of
                                        true ->
                                            xa_air_opt_licm_vec_len_args_p(As, Valtbl);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_bp_objlen_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Valtbl,
                case al_truthy(Ok) of
                    true -> al_put(M, xa_air_v_dst_name(al_car(Ds)), B);
                    false -> M
                end
            )
    end.

%% Match single-pred `B2` with no params and exactly `(x2 = l.add x K; c2 = l.ult x2 ln; br c2 B3 Trap)` (`1 <= K <= 16`).
% local
xa_air_bp_match_b2(Blk, X, Ln, Trap) ->
    Ps = xa_air_blk_params(Blk),
    Insts = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    case ((is_list(Ps) andalso Ps =/= []) orelse
        (not (al_len(Insts) =:= 2)) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
        true -> nil;
        false ->
            I0 = al_at(Insts, 0),
            I1 = al_at(Insts, 1),
            D0 = xa_air_inst_dsts(I0),
            D1 = xa_air_inst_dsts(I1),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            Tas = xa_air_term_args(Tm),
            case ((al_str(xa_air_inst_op(I0)) =:= "l.add") andalso
                (is_list(D0) andalso D0 =/= []) andalso
                al_null(al_cdr(D0)) andalso
                (xa_list_len(A0) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A0)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A0)) =:= X) andalso
                (xa_air_v_op_tag(al_nth(1, A0)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, A0)))) andalso
                (xa_air_v_op_arg1(al_nth(1, A0)) >= 1) andalso
                (xa_air_v_op_arg1(al_nth(1, A0)) =< 16) andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.ult") andalso
                (is_list(D1) andalso D1 =/= []) andalso
                al_null(al_cdr(D1)) andalso
                (xa_list_len(A1) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A1)) =:= xa_air_v_dst_name(al_car(D0))) andalso
                (xa_air_v_op_tag(al_nth(1, A1)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, A1)) =:= Ln) andalso
                (xa_list_len(Tas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(D1))) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(1, Tas))) andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(2, Tas))) andalso
                (xa_air_v_op_arg1(al_nth(2, Tas)) =:= Trap)) of
                true ->
                    [
                        xa_air_v_op_arg1(al_nth(1, A0)),
                        xa_air_v_dst_name(al_car(D0)),
                        xa_air_v_dst_name(al_car(D1)),
                        xa_air_v_op_arg1(al_nth(1, Tas))
                    ];
                false -> nil
            end
    end.

%% Insert forward-ordered `extras` (`(list ge dm lm)`) right after `ln`'s definition inside `insts`.
% local
% -spec xa_air_bp_ins_after(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_bp_ins_after(Insts, I, N, Ln, Extras, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Hit = ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_dst_name(al_car(Ds)) =:= Ln)),
            xa_air_bp_ins_after(
                Insts,
                al_wrap((I + 1)),
                N,
                Ln,
                Extras,
                case al_truthy(Hit) of
                    true -> xa_rev_prepend(Extras, al_cons(Ins, Acc));
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

%% Merge `(x <u len) && (x+K <u len)` same-trap checks (`len` from proven object-length load) into `(x <u max(len-K,0))`.
% local
% -spec xa_air_bp_scan(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_bp_scan(Blocks, B, Nb, Blkidx, PredCnt, LenM, Valtbl, Taken, LimM, InsM, Edits, Chg) ->
    case (B >= Nb) of
        true -> [Edits, InsM, Chg];
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            N = al_len(Insts),
            Tm = xa_air_blk_term(Blk),
            case ((N < 1) orelse
                (Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
                true ->
                    xa_air_bp_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        PredCnt,
                        LenM,
                        Valtbl,
                        Taken,
                        LimM,
                        InsM,
                        Edits,
                        Chg
                    );
                false ->
                    Last = al_at(Insts, al_wrap((N - 1))),
                    Ld = xa_air_inst_dsts(Last),
                    La = xa_air_inst_args(Last),
                    Tas = xa_air_term_args(Tm),
                    Ok1 = ((al_str(xa_air_inst_op(Last)) =:= "l.ult") andalso
                        (is_list(Ld) andalso Ld =/= []) andalso
                        al_null(al_cdr(Ld)) andalso
                        (xa_list_len(La) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, La)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, La)) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(1, La)), LenM) andalso
                        (xa_list_len(Tas) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(Ld))) andalso
                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                        al_null(xa_air_v_op_arg2(al_nth(1, Tas))) andalso
                        (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                        al_null(xa_air_v_op_arg2(al_nth(2, Tas)))),
                    B2id = case al_truthy(Ok1) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(1, Tas)), Blkidx, nil);
                        false -> nil
                    end,
                    X = case al_truthy(Ok1) of
                        true -> xa_air_v_op_arg1(al_nth(0, La));
                        false -> nil
                    end,
                    Ln = case al_truthy(Ok1) of
                        true -> xa_air_v_op_arg1(al_nth(1, La));
                        false -> nil
                    end,
                    Trap = case al_truthy(Ok1) of
                        true -> xa_air_v_op_arg1(al_nth(2, Tas));
                        false -> nil
                    end,
                    M2 = case ((not (B2id =:= nil orelse B2id =:= [])) andalso
                        (not (B2id =:= B)) andalso
                        (maps:get(B2id, PredCnt, nil) =:= 1)) of
                        true -> xa_air_bp_match_b2(al_at(Blocks, B2id), X, Ln, Trap);
                        false -> nil
                    end,
                    case ((M2 =:= nil orelse M2 =:= []) orelse
                        (not al_truthy(xa_air_sbb_no_escape_p(
                            Blocks,
                            0,
                            Nb,
                            al_put(#{}, B2id, true),
                            al_put(al_put(#{}, al_nth(1, M2), true), al_nth(2, M2), true)
                        )))) of
                        true ->
                            xa_air_bp_scan(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Blkidx,
                                PredCnt,
                                LenM,
                                Valtbl,
                                Taken,
                                LimM,
                                InsM,
                                Edits,
                                Chg
                            );
                        false ->
                            K = al_nth(0, M2),
                            B3nm = al_nth(3, M2),
                            Lkey = (Ln ++ ":" ++ al_str(K)),
                            Hit = maps:get(Lkey, LimM, nil),
                            LmNm = case (not (Hit =:= nil orelse Hit =:= [])) of
                                true -> Hit;
                                false -> xa_air_opt_loop_fresh_blk(("_bpl_" ++ Ln ++ "_"), "", K, Valtbl, Taken)
                            end,
                            GeNm = case (not (Hit =:= nil orelse Hit =:= [])) of
                                true -> nil;
                                false -> xa_air_opt_loop_fresh_blk(("_bpg_" ++ Ln ++ "_"), "", K, Valtbl, al_put(Taken, LmNm, true))
                            end,
                            DmNm = case (not (Hit =:= nil orelse Hit =:= [])) of
                                true -> nil;
                                false ->
                                    xa_air_opt_loop_fresh_blk(
                                        ("_bpd_" ++ Ln ++ "_"),
                                        "",
                                        K,
                                        Valtbl,
                                        al_put(al_put(Taken, LmNm, true), GeNm, true)
                                    )
                            end,
                            Tk0 = case (not (Hit =:= nil orelse Hit =:= [])) of
                                true -> Taken;
                                false -> al_put(al_put(al_put(Taken, LmNm, true), GeNm, true), DmNm, true)
                            end,
                            NcNm = xa_air_opt_loop_fresh_blk(("_bpc_" ++ al_str(B) ++ "_"), "", K, Valtbl, Tk0),
                            Tk1 = al_put(Tk0, NcNm, true),
                            Ex = case (not (Hit =:= nil orelse Hit =:= [])) of
                                true -> nil;
                                false ->
                                    [
                                        xa_air_mk_inst([[GeNm, "b1"]], "l.uge", [[var, Ln], ['imm-i', K]], nil, nil, nil),
                                        xa_air_mk_inst([[DmNm, "i64"]], "l.sub", [[var, Ln], ['imm-i', K]], nil, nil, nil),
                                        xa_air_mk_inst([[LmNm, "i64"]], "l.select", [[var, GeNm], [var, DmNm], ['imm-i', 0]], nil, nil, nil)
                                    ]
                            end,
                            Db = maps:get(Ln, LenM, nil),
                            InsM1 = case (Ex =:= nil orelse Ex =:= []) of
                                true -> InsM;
                                false -> al_put(InsM, Db, al_cons(al_cons(Ln, Ex), maps:get(Db, InsM, nil)))
                            end,
                            Nlast = xa_air_mk_inst(
                                [[NcNm, "b1"]],
                                "l.ult",
                                [[var, X], [var, LmNm]],
                                xa_air_inst_facts(Last),
                                xa_air_inst_src(Last),
                                xa_air_inst_attrs(Last)
                            ),
                            Ninsts = xa_air_list_to_vec(lists:reverse(al_cons(Nlast, xa_air_opt_gvn_prefix(Insts, 0, al_wrap((N - 1)), nil)))),
                            Ntm = xa_air_mk_term(
                                "br",
                                [[var, NcNm], ['blk-ref', B3nm, nil], al_nth(2, Tas)],
                                xa_air_term_src(Tm),
                                xa_air_term_attrs(Tm)
                            ),
                            Nblk = xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Ninsts, Ntm, xa_air_blk_attrs(Blk)),
                            xa_air_bp_scan(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Blkidx,
                                PredCnt,
                                LenM,
                                Valtbl,
                                Tk1,
                                case (Hit =:= nil orelse Hit =:= []) of
                                    true -> al_put(LimM, Lkey, LmNm);
                                    false -> LimM
                                end,
                                InsM1,
                                al_put(Edits, B, Nblk),
                                true
                            )
                    end
            end
    end.

xa_air_bp_apply_ins(Insts, Pairs) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Insts;
        false ->
            xa_air_bp_apply_ins(
                xa_air_bp_ins_after(Insts, 0, al_len(Insts), al_car(al_car(Pairs)), al_cdr(al_car(Pairs)), nil),
                al_cdr(Pairs)
            )
    end.

% local
% -spec xa_air_bp_merge(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_bp_merge(Blocks, B, Nb, Edits, InsM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B0 = case maps:is_key(B, Edits) of
                true -> maps:get(B, Edits, nil);
                false -> al_at(Blocks, B)
            end,
            Ps = maps:get(B, InsM, nil),
            B1 = case (Ps =:= nil orelse Ps =:= []) of
                true -> B0;
                false ->
                    xa_air_mk_blk(
                        xa_air_blk_id(B0),
                        xa_air_blk_name(B0),
                        xa_air_blk_params(B0),
                        xa_air_bp_apply_ins(xa_air_blk_insts(B0), Ps),
                        xa_air_blk_term(B0),
                        xa_air_blk_attrs(B0)
                    )
            end,
            xa_air_bp_merge(Blocks, al_wrap((B + 1)), Nb, Edits, InsM, al_cons(B1, Acc))
    end.

%% Public entry: Merge consecutive `(x <u len) && (x+K <u len)` same-trap bounds checks on `-O2` functions.
xa_air_opt_bce_pair_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            case (Nb < 3) of
                true -> Fn;
                false ->
                    Blkidx = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    LenM = xa_air_bp_objlen_def_blk(Blocks, 0, Nb, Vt, #{}),
                    case (al_len(LenM) =:= 0) of
                        true -> Fn;
                        false ->
                            PredCnt = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Blkidx, #{}),
                            R = xa_air_bp_scan(Blocks, 0, Nb, Blkidx, PredCnt, LenM, Vt, #{}, #{}, #{}, #{}, nil),
                            case (not al_truthy(al_nth(2, R))) of
                                true -> Fn;
                                false -> xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, xa_air_bp_merge(Blocks, 0, Nb, al_nth(0, R), al_nth(1, R), nil)))
                            end
                    end
            end
    end.

%% Also expose `xa-air-r1-dom-p`, `xa-air-r1-pure-sink-op-p`, `xa-air-r1-no-val-args-p` for `xa_comp_mod_m4b_b.aln`.
% -spec xa_air_r1_dom_p(integer(), integer(), any(), integer()) -> any().
xa_air_r1_dom_p(A, B, Idom, Fuel) ->
    case (A =:= B) of
        true -> true;
        false -> case ((Fuel =< 0) orelse (B =< 0)) of
            true -> nil;
            false -> P = maps:get(B, Idom, nil),
            case ((P =:= nil orelse P =:= []) orelse (P =:= B)) of
                true -> nil;
                false -> xa_air_r1_dom_p(A, P, Idom, al_wrap((Fuel - 1)))
            end
        end
    end.

%% Minimum signed bit-width `w` (`1..61`) such that `k` lies in `[-2^(w-1), 2^(w-1)-1]` (requires fixnum `k`).
% local
% -spec xa_air_r1_ubits(integer(), integer()) -> integer().
xa_air_r1_ubits(U, W) ->
    case ((U =< 0) orelse (W >= 62)) of
        true -> W;
        false -> xa_air_r1_ubits((U bsr 1), al_wrap((W + 1)))
    end.

% local
% -spec xa_air_r1_imm_sw(integer()) -> integer().
xa_air_r1_imm_sw(K) ->
    case (K =:= 0) of
        true -> 1;
        false -> case (K > 0) of
            true -> al_wrap((xa_air_r1_ubits(K, 0) + 1));
            false -> case (K =:= -1) of
                true -> 1;
                false -> al_wrap((xa_air_r1_ubits(al_wrap((-1 - K)), 0) + 1))
            end
        end
    end.

%% Operand signed bit-width (`1..63`, or `64` if unknown/unbounded).
% local
% -spec xa_air_r1_op_sw(any(), any()) -> integer().
xa_air_r1_op_sw(Opnd, SwM) ->
    case (xa_air_v_op_tag(Opnd) =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(Opnd),
        case al_truthy(xa_air_s3_fixnum_p(K)) of
            true -> xa_air_r1_imm_sw(K);
            false -> 64
        end;
        false -> case (xa_air_v_op_tag(Opnd) =:= var) of
            true -> W = maps:get(xa_air_v_op_arg1(Opnd), SwM, nil),
            case (W =:= nil orelse W =:= []) of
                true -> 64;
                false -> W
            end;
            false -> 64
        end
    end.

%% True when operand is a proven multiple of 8 (`(val & 7) == 0`).
% local
xa_air_r1_op_m8_p(Opnd, M8M) ->
    case (xa_air_v_op_tag(Opnd) =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(Opnd),
        case al_truthy(xa_air_s3_fixnum_p(K)) of true -> ((K band 7) =:= 0); false -> nil end;
        false -> case (xa_air_v_op_tag(Opnd) =:= var) of
            true -> maps:is_key(xa_air_v_op_arg1(Opnd), M8M);
            false -> nil
        end
    end.

%% Collect single-dst defs (`def-m`), `(blk . idx)` (`dpos-m`), existing `(l.sar v 3)` lists (`s3e-m`), and shifted
%% `(l.sar (l.add b 8*K) 3)` lists (`s3a-m`: `b -> (list (dn K blk idx) ...)`).
% local
% -spec xa_air_r1_scan_blk(list(), integer(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r1_scan_blk(Insts, I, N, B, DefM, DposM, S3eM, S3aM) ->
    case (I >= N) of
        true -> [DefM, DposM, S3eM, S3aM];
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case (not ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds)))) of
                true -> xa_air_r1_scan_blk(Insts, al_wrap((I + 1)), N, B, DefM, DposM, S3eM, S3aM);
                false ->
                    Dn = xa_air_v_dst_name(al_car(Ds)),
                    Op = al_str(xa_air_inst_op(Ins)),
                    IsS3 = ((Op =:= "l.sar") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)),
                    V0 = case al_truthy(IsS3) of
                        true -> xa_air_v_op_arg1(al_nth(0, As));
                        false -> nil
                    end,
                    S3e1 = case al_truthy(IsS3) of
                        true -> al_put(S3eM, V0, al_cons([Dn, B, I], maps:get(V0, S3eM, nil)));
                        false -> S3eM
                    end,
                    Ai = case al_truthy(IsS3) of
                        true -> maps:get(V0, DefM, nil);
                        false -> nil
                    end,
                    Aas = case ((not (Ai =:= nil orelse Ai =:= [])) andalso (al_str(xa_air_inst_op(Ai)) =:= "l.add")) of
                        true -> xa_air_inst_args(Ai);
                        false -> nil
                    end,
                    S3a1 = case ((xa_list_len(Aas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Aas)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Aas)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Aas)))) andalso
                        ((xa_air_v_op_arg1(al_nth(1, Aas)) band 7) =:= 0) andalso
                        (xa_air_v_op_arg1(al_nth(1, Aas)) >= -1024) andalso
                        (xa_air_v_op_arg1(al_nth(1, Aas)) =< 1024)) of
                        true ->
                            Bv = xa_air_v_op_arg1(al_nth(0, Aas)),
                            al_put(S3aM, Bv, al_cons([Dn, (xa_air_v_op_arg1(al_nth(1, Aas)) bsr 3), B, I], maps:get(Bv, S3aM, nil)));
                        false -> S3aM
                    end,
                    xa_air_r1_scan_blk(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        B,
                        al_put(DefM, Dn, Ins),
                        al_put(DposM, Dn, al_cons(B, I)),
                        S3e1,
                        S3a1
                    )
            end
    end.

% -spec xa_air_r1_scan_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r1_scan_blks(Blocks, B, Nb, DefM, DposM, S3eM, S3aM) ->
    case (B >= Nb) of
        true -> [DefM, DposM, S3eM, S3aM];
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            R = xa_air_r1_scan_blk(Insts, 0, al_len(Insts), B, DefM, DposM, S3eM, S3aM),
            xa_air_r1_scan_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R)
            )
    end.

%% Compute signed bit-width `sw` (`1..63`, else `64`) and `m8` flag for one `i64` instruction.
% local
xa_air_r1_inst_sw_m8(Op, As, SwM, M8M, Vt) ->
    Na = xa_list_len(As),
    case ((Op =:= "l.sext") andalso (Na =:= 2) andalso (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
        true -> Ty = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, As)), Vt)),
        [case (Ty =:= "i32") of
    true -> 32;
    false -> case (Ty =:= "i16") of
        true -> 16;
        false -> case (Ty =:= "i8") of
            true -> 8;
            false -> 64
        end
    end
end];
        false -> case ((Op =:= "l.zext") andalso (Na =:= 2) andalso (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
            true -> Ty_1 = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, As)), Vt)),
            [case (Ty_1 =:= "i32") of
    true -> 33;
    false -> case (Ty_1 =:= "i16") of
        true -> 17;
        false -> case (Ty_1 =:= "i8") of
            true -> 9;
            false -> case (Ty_1 =:= "b1") of
                true -> 2;
                false -> 64
            end
        end
    end
end];
            false -> case ((Op =:= "l.sar") andalso
                (Na =:= 2) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                true -> K = xa_air_v_op_arg1(al_nth(1, As)),
                W0 = xa_air_r1_op_sw(al_nth(0, As), SwM),
                [case ((K >= 1) andalso (K =< 63)) of
    true ->
        W1 = al_wrap((W0 - K)),
        case (W1 < 1) of
            true -> 1;
            false -> W1
        end;
    false -> 64
end];
                false -> case ((Op =:= "l.shr") andalso
                    (Na =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                    true -> K_1 = xa_air_v_op_arg1(al_nth(1, As)),
                    [case ((K_1 >= 2) andalso (K_1 =< 63)) of
    true -> al_wrap((65 - K_1));
    false -> 64
end];
                    false -> case ((Op =:= "l.val.bits") andalso (Na =:= 1) andalso (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                        true -> Fs = xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(0, As)), Vt),
                        IsFix = xa_air_opt_tags_has_p(Fs, "fix"),
                        Rg = case al_truthy(IsFix) of
                            true -> xa_air_opt_bw_range_fact(Fs);
                            false -> nil
                        end,
                        Sw = case ((not (Rg =:= nil orelse Rg =:= [])) andalso
                            al_truthy(xa_air_s3_fixnum_p(al_car(Rg))) andalso
                            al_truthy(xa_air_s3_fixnum_p(al_cdr(Rg))) andalso
                            (al_car(Rg) >= -1000000000000) andalso
                            (al_cdr(Rg) =< 1000000000000)) of
                            true ->
                                Wa = xa_air_r1_imm_sw(al_wrap((al_car(Rg) * 8))),
                                Wb = xa_air_r1_imm_sw(al_wrap((al_cdr(Rg) * 8))),
                                case (Wa >= Wb) of
                                    true -> Wa;
                                    false -> Wb
                                end;
                            false -> 64
                        end,
                        al_cons(Sw, IsFix);
                        false -> case ((Op =:= "l.mul") andalso
                            (Na =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                            true -> K_2 = xa_air_v_op_arg1(al_nth(1, As)),
                            Wk = xa_air_r1_imm_sw(K_2),
                            Wa_1 = xa_air_r1_op_sw(al_nth(0, As), SwM),
                            al_cons(case ((Wa_1 =< 62) andalso (al_wrap((Wa_1 + Wk)) =< 63)) of
    true -> al_wrap((Wa_1 + Wk));
    false -> 64
end, case ((K_2 band 7) =:= 0) of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        xa_air_r1_op_m8_p(al_nth(0, As), M8M)
end);
                            false -> case (((Op =:= "l.rem") orelse (Op =:= "l.urem")) andalso
                                (Na =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                                true -> D = xa_air_v_op_arg1(al_nth(1, As)),
                                [case ((D >= 1) andalso (D =< 1073741823)) of
    true -> xa_air_r1_imm_sw(D);
    false -> 64
end];
                                false -> case ((Op =:= "l.select") andalso (Na =:= 3)) of
                                    true -> Wa_2 = xa_air_r1_op_sw(al_nth(1, As), SwM),
                                    Wb_1 = xa_air_r1_op_sw(al_nth(2, As), SwM),
                                    M8 = case al_truthy(xa_air_r1_op_m8_p(al_nth(1, As), M8M)) of
                                        true ->
                                            xa_air_r1_op_m8_p(al_nth(2, As), M8M);
                                        false -> nil
                                    end,
                                    al_cons(case ((Wa_2 =< 63) andalso (Wb_1 =< 63)) of
    true ->
        case (Wa_2 >= Wb_1) of
            true -> Wa_2;
            false -> Wb_1
        end;
    false -> 64
end, M8);
                                    false -> case ((Op =:= "l.shl") andalso
                                        (Na =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                                        true -> K_3 = xa_air_v_op_arg1(al_nth(1, As)),
                                        W0_1 = xa_air_r1_op_sw(al_nth(0, As), SwM),
                                        al_cons(case ((K_3 >= 1) andalso (K_3 =< 30) andalso (al_wrap((W0_1 + K_3)) =< 63)) of
    true -> al_wrap((W0_1 + K_3));
    false -> 64
end, ((K_3 >= 3) andalso (K_3 =< 63)));
                                        false -> case ((Op =:= "l.and") andalso (Na =:= 2)) of
                                            true -> M8_1 = case xa_air_r1_op_m8_p(al_nth(0, As), M8M) of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    xa_air_r1_op_m8_p(al_nth(1, As), M8M)
                                            end,
                                            K1 = case ((xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                                                true -> xa_air_v_op_arg1(al_nth(1, As));
                                                false -> -1
                                            end,
                                            W = case (K1 >= 0) of
                                                true -> xa_air_r1_imm_sw(K1);
                                                false ->
                                                    Wa_3 = xa_air_r1_op_sw(al_nth(0, As), SwM),
                                                    Wb_2 = xa_air_r1_op_sw(al_nth(1, As), SwM),
                                                    case ((Wa_3 =< 63) andalso (Wb_2 =< 63)) of
                                                        true ->
                                                            case (Wa_3 >= Wb_2) of
                                                                true -> Wa_3;
                                                                false -> Wb_2
                                                            end;
                                                        false -> 64
                                                    end
                                            end,
                                            al_cons(W, M8_1);
                                            false -> case (((Op =:= "l.or") orelse (Op =:= "l.xor")) andalso (Na =:= 2)) of
                                                true -> Wa_4 = xa_air_r1_op_sw(al_nth(0, As), SwM),
                                                Wb_3 = xa_air_r1_op_sw(al_nth(1, As), SwM),
                                                M8_2 = case al_truthy(xa_air_r1_op_m8_p(al_nth(0, As), M8M)) of
                                                    true ->
                                                        xa_air_r1_op_m8_p(al_nth(1, As), M8M);
                                                    false -> nil
                                                end,
                                                al_cons(case ((Wa_4 =< 63) andalso (Wb_3 =< 63)) of
    true ->
        case (Wa_4 >= Wb_3) of
            true -> Wa_4;
            false -> Wb_3
        end;
    false -> 64
end, M8_2);
                                                false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso (Na =:= 2)) of
                                                    true -> Wa_5 = xa_air_r1_op_sw(al_nth(0, As), SwM),
                                                    Wb_4 = xa_air_r1_op_sw(al_nth(1, As), SwM),
                                                    M8_3 = case al_truthy(xa_air_r1_op_m8_p(al_nth(0, As), M8M)) of
                                                        true ->
                                                            xa_air_r1_op_m8_p(al_nth(1, As), M8M);
                                                        false -> nil
                                                    end,
                                                    al_cons(case ((Wa_5 =< 61) andalso (Wb_4 =< 61)) of
    true ->
        al_wrap((case (Wa_5 >= Wb_4) of
    true -> Wa_5;
    false -> Wb_4
end + 1));
    false -> 64
end, M8_3);
                                                    false -> [64]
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

% local
% -spec xa_air_r1_prop_blk(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r1_prop_blk(Insts, I, N, SwM, M8M, Vt) ->
    case (I >= N) of
        true -> al_cons(SwM, M8M);
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            case (not ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (al_str(xa_air_v_param_type(al_car(Ds))) =:= "i64"))) of
                true -> xa_air_r1_prop_blk(Insts, al_wrap((I + 1)), N, SwM, M8M, Vt);
                false ->
                    Dn = xa_air_v_dst_name(al_car(Ds)),
                    R = xa_air_r1_inst_sw_m8(al_str(xa_air_inst_op(Ins)), xa_air_inst_args(Ins), SwM, M8M, Vt),
                    W = al_car(R),
                    M8 = al_cdr(R),
                    Old = maps:get(Dn, SwM, nil),
                    Sw1 = case ((W < 64) andalso ((Old =:= nil orelse Old =:= []) orelse (W < Old))) of
                        true -> al_put(SwM, Dn, W);
                        false -> SwM
                    end,
                    M81 = case al_truthy(M8) of
                        true -> al_put(M8M, Dn, true);
                        false -> M8M
                    end,
                    xa_air_r1_prop_blk(Insts, al_wrap((I + 1)), N, Sw1, M81, Vt)
            end
    end.

% -spec xa_air_r1_prop_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r1_prop_blks(Blocks, B, Nb, SwM, M8M, Vt) ->
    case (B >= Nb) of
        true -> al_cons(SwM, M8M);
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            R = xa_air_r1_prop_blk(Insts, 0, al_len(Insts), SwM, M8M, Vt),
            xa_air_r1_prop_blks(Blocks, al_wrap((B + 1)), Nb, al_car(R), al_cdr(R), Vt)
    end.

%% Collect per-block incoming `blk-ref` edge arg lists (`in-m`: `bid -> (list args ...)`), marking `'sw` if `sw-arm`.
% local
xa_air_r1_in_ops(Tas, Blkidx, InM) ->
    case (Tas =:= nil orelse Tas =:= []) of
        true -> InM;
        false ->
            A = al_car(Tas),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= 'blk-ref') of
                true -> Tid = maps:get(xa_air_v_op_arg1(A), Blkidx, nil),
                xa_air_r1_in_ops(
                    al_cdr(Tas),
                    Blkidx,
                    case ((Tid =:= nil orelse Tid =:= []) orelse (maps:get(Tid, InM, nil) =:= sw)) of
                        true -> InM;
                        false -> al_put(InM, Tid, al_cons(xa_air_v_op_arg2(A), maps:get(Tid, InM, nil)))
                    end
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> Br = xa_air_v_op_arg2(A),
                    Tid_1 = case (xa_air_v_op_tag(Br) =:= 'blk-ref') of
                        true -> maps:get(xa_air_v_op_arg1(Br), Blkidx, nil);
                        false -> nil
                    end,
                    xa_air_r1_in_ops(
                        al_cdr(Tas),
                        Blkidx,
                        case (Tid_1 =:= nil orelse Tid_1 =:= []) of
                            true -> InM;
                            false -> al_put(InM, Tid_1, sw)
                        end
                    );
                    false -> xa_air_r1_in_ops(al_cdr(Tas), Blkidx, InM)
                end
            end
    end.

% -spec xa_air_r1_collect_in(list(), integer(), integer(), any(), any()) -> any().
xa_air_r1_collect_in(Blocks, B, Nb, Blkidx, InM) ->
    case (B >= Nb) of
        true -> InM;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            xa_air_r1_collect_in(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> InM;
                    false -> xa_air_r1_in_ops(xa_air_term_args(Tm), Blkidx, InM)
                end
            )
    end.

%% Compute max signed width across all incoming edge args at param index `pi` (ignoring self-loops `arg == pnm`).
% local
% -spec xa_air_r1_bparam_sw(any(), integer(), any(), any(), integer()) -> integer().
xa_air_r1_bparam_sw(Edges, Pi, Pnm, SwM, Mx) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> Mx;
        false ->
            As = al_car(Edges),
            A = case (Pi < xa_list_len(As)) of
                true -> al_nth(Pi, As);
                false -> nil
            end,
            case (A =:= nil orelse A =:= []) of
                true -> 64;
                false -> case ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= Pnm)) of
                    true -> xa_air_r1_bparam_sw(al_cdr(Edges), Pi, Pnm, SwM, Mx);
                    false -> W = xa_air_r1_op_sw(A, SwM),
                    case (W >= 64) of
                        true -> 64;
                        false ->
                            xa_air_r1_bparam_sw(
                                al_cdr(Edges),
                                Pi,
                                Pnm,
                                SwM,
                                case (W > Mx) of
                                    true -> W;
                                    false -> Mx
                                end
                            )
                    end
                end
            end
    end.

% local
% -spec xa_air_r1_prop_bps_one(any(), integer(), any(), any()) -> any().
xa_air_r1_prop_bps_one(Ps, Pi, Edges, SwM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> SwM;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_dst_name(P),
            Pty = al_str(xa_air_v_param_type(P)),
            case (not (Pty =:= "i64")) of
                true -> xa_air_r1_prop_bps_one(al_cdr(Ps), al_wrap((Pi + 1)), Edges, SwM);
                false ->
                    W = xa_air_r1_bparam_sw(Edges, Pi, Pnm, SwM, 0),
                    xa_air_r1_prop_bps_one(
                        al_cdr(Ps),
                        al_wrap((Pi + 1)),
                        Edges,
                        case ((W >= 1) andalso (W =< 63)) of
                            true -> al_put(SwM, Pnm, W);
                            false -> SwM
                        end
                    )
            end
    end.

% -spec xa_air_r1_prop_bparams(list(), integer(), integer(), any(), any()) -> any().
xa_air_r1_prop_bparams(Blocks, B, Nb, InM, SwM) ->
    case (B >= Nb) of
        true -> SwM;
        false ->
            Ps = xa_air_blk_params(al_at(Blocks, B)),
            Es = maps:get(B, InM, nil),
            case ((B =:= 0) orelse
                (Ps =:= nil orelse Ps =:= []) orelse
                (Es =:= nil orelse Es =:= []) orelse
                (Es =:= sw)) of
                true -> xa_air_r1_prop_bparams(Blocks, al_wrap((B + 1)), Nb, InM, SwM);
                false -> xa_air_r1_prop_bparams(Blocks, al_wrap((B + 1)), Nb, InM, xa_air_r1_prop_bps_one(Ps, 0, Es, SwM))
            end
    end.

%% Count total var uses (`1` vs `2` = multi-use) and per-block var use sets (`buse-m`: `bid -> map(var -> t)`).
% local
xa_air_r1_ucnt_bargs(As, Ucnt, Bm) ->
    case (As =:= nil orelse As =:= []) of
        true -> al_cons(Ucnt, Bm);
        false ->
            A = al_car(As),
            case (xa_air_v_op_tag(A) =:= var) of
                true ->
                    V = xa_air_v_op_arg1(A),
                    C = maps:get(V, Ucnt, nil),
                    xa_air_r1_ucnt_bargs(
                        al_cdr(As),
                        al_put(Ucnt, V, case (C =:= nil orelse C =:= []) of
                            true -> 1;
                            false -> 2
                        end),
                        al_put(Bm, V, true)
                    );
                false -> xa_air_r1_ucnt_bargs(al_cdr(As), Ucnt, Bm)
            end
    end.

% local
xa_air_r1_ucnt_ops(As, Ucnt, Bm) ->
    case (As =:= nil orelse As =:= []) of
        true -> al_cons(Ucnt, Bm);
        false ->
            A = al_car(As),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= var) of
                true -> V = xa_air_v_op_arg1(A),
                C = maps:get(V, Ucnt, nil),
                xa_air_r1_ucnt_ops(
                    al_cdr(As),
                    al_put(Ucnt, V, case (C =:= nil orelse C =:= []) of
                        true -> 1;
                        false -> 2
                    end),
                    al_put(Bm, V, true)
                );
                false -> case (Tg =:= 'blk-ref') of
                    true -> R = xa_air_r1_ucnt_bargs(xa_air_v_op_arg2(A), Ucnt, Bm),
                    xa_air_r1_ucnt_ops(al_cdr(As), al_car(R), al_cdr(R));
                    false -> case (Tg =:= 'sw-arm') of
                        true -> Br = xa_air_v_op_arg2(A),
                        R_1 = case (xa_air_v_op_tag(Br) =:= 'blk-ref') of
                            true -> xa_air_r1_ucnt_bargs(xa_air_v_op_arg2(Br), Ucnt, Bm);
                            false -> al_cons(Ucnt, Bm)
                        end,
                        xa_air_r1_ucnt_ops(al_cdr(As), al_car(R_1), al_cdr(R_1));
                        false -> xa_air_r1_ucnt_ops(al_cdr(As), Ucnt, Bm)
                    end
                end
            end
    end.

% local
% -spec xa_air_r1_ucnt_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_r1_ucnt_insts(Insts, I, N, Ucnt, Bm) ->
    case (I >= N) of
        true -> al_cons(Ucnt, Bm);
        false ->
            R = xa_air_r1_ucnt_ops(xa_air_inst_args(al_at(Insts, I)), Ucnt, Bm),
            xa_air_r1_ucnt_insts(Insts, al_wrap((I + 1)), N, al_car(R), al_cdr(R))
    end.

% -spec xa_air_r1_ucnt_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r1_ucnt_blks(Blocks, B, Nb, Ucnt, BuseM) ->
    case (B >= Nb) of
        true -> al_cons(Ucnt, BuseM);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            R0 = xa_air_r1_ucnt_insts(Insts, 0, al_len(Insts), Ucnt, #{}),
            R1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> R0;
                false -> xa_air_r1_ucnt_ops(xa_air_term_args(Tm), al_car(R0), al_cdr(R0))
            end,
            xa_air_r1_ucnt_blks(Blocks, al_wrap((B + 1)), Nb, al_car(R1), al_put(BuseM, B, al_cdr(R1)))
    end.

%% Map `var -> single-pred true-branch block id` for `(br (l.ult var L) T F)` where `0 < L < 2^56` (`len-m` or imm).
%% NOTE: `ult-m` is used strictly to prove `0 <= var < 2^56` (no 64-bit signed overflow on small `+k`), NEVER as an object bound!
% local
% -spec xa_air_r1_collect_ult(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r1_collect_ult(Blocks, B, Nb, Blkidx, PredCnt, LenM, UltM) ->
    case (B >= Nb) of
        true -> UltM;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            N = al_len(Insts),
            Tm = xa_air_blk_term(Blk),
            case ((N < 1) orelse
                (Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
                true -> xa_air_r1_collect_ult(Blocks, al_wrap((B + 1)), Nb, Blkidx, PredCnt, LenM, UltM);
                false ->
                    Last = al_at(Insts, al_wrap((N - 1))),
                    Ld = xa_air_inst_dsts(Last),
                    La = xa_air_inst_args(Last),
                    Tas = xa_air_term_args(Tm),
                    LimOk = case (xa_list_len(La) =:= 2) of
                        true ->
                            case ((xa_air_v_op_tag(al_nth(1, La)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_nth(1, La)), LenM)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (xa_air_v_op_tag(al_nth(1, La)) =:= 'imm-i') of
                                        true ->
                                            case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, La)))) of
                                                true ->
                                                    ((xa_air_v_op_arg1(al_nth(1, La)) > 0) andalso
                                                        (xa_air_v_op_arg1(al_nth(1, La)) < 72057594037927936));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end,
                    Ok = case (al_str(xa_air_inst_op(Last)) =:= "l.ult") of
                        true ->
                            case (is_list(Ld) andalso Ld =/= []) of
                                true ->
                                    case al_null(al_cdr(Ld)) of
                                        true ->
                                            case (xa_list_len(La) =:= 2) of
                                                true ->
                                                    case (xa_air_v_op_tag(al_nth(0, La)) =:= var) of
                                                        true ->
                                                            case al_truthy(LimOk) of
                                                                true ->
                                                                    ((xa_list_len(Tas) =:= 3) andalso
                                                                        (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                                                                        (xa_air_v_op_arg1(al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(Ld))) andalso
                                                                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref'));
                                                                false -> nil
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
                    end,
                    Tid = case al_truthy(Ok) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(1, Tas)), Blkidx, nil);
                        false -> nil
                    end,
                    Vx = case al_truthy(Ok) of
                        true -> xa_air_v_op_arg1(al_nth(0, La));
                        false -> nil
                    end,
                    Ult1 = case ((not (Tid =:= nil orelse Tid =:= [])) andalso
                        (maps:get(Tid, PredCnt, nil) =:= 1) andalso
                        (not maps:is_key(Vx, UltM))) of
                        true -> al_put(UltM, Vx, Tid);
                        false -> UltM
                    end,
                    xa_air_r1_collect_ult(Blocks, al_wrap((B + 1)), Nb, Blkidx, PredCnt, LenM, Ult1)
            end
    end.

%% True when `v` is proven `0 <= v < obj_len < 2^56` at block `b` via a dominating single-pred `l.ult` true branch.
% local
% -spec xa_air_r1_ult_dom_p(any(), integer(), any(), any(), integer()) -> any().
xa_air_r1_ult_dom_p(V, B, UltM, Idom, Nb) ->
    Tb = maps:get(V, UltM, nil),
    case (not (Tb =:= nil orelse Tb =:= [])) of
        true ->
            xa_air_r1_dom_p(Tb, B, Idom, Nb);
        false -> nil
    end.

%% Look up an existing dominating `(l.sar v 3)` result before `(b, idx)` without extending live ranges across unrelated blocks.
% local
% -spec xa_air_r1_dom_s3_list(any(), integer(), integer(), any(), any()) -> any().
xa_air_r1_dom_s3_list(Es, B, Idx, SelfDn, Ctx) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false ->
            E = al_car(Es),
            Dn = al_nth(0, E),
            Db = al_nth(1, E),
            Di = al_nth(2, E),
            Idom = al_at(Ctx, 4),
            Nb = al_at(Ctx, 6),
            BuseM = al_at(Ctx, 8),
            PredCnt = al_at(Ctx, 9),
            DomOk = case (not (Dn =:= SelfDn)) of
                true ->
                    case (Db =:= B) of
                        true -> (Di < Idx);
                        false -> xa_air_r1_dom_p(Db, B, Idom, Nb)
                    end;
                false -> nil
            end,
            NearOk = ((Db =:= B) orelse
                (Db =:= 0) orelse
                maps:is_key(Dn, maps:get(B, BuseM, nil)) orelse
                ((maps:get(B, Idom, nil) =:= Db) andalso (maps:get(B, PredCnt, nil) =:= 1))),
            case (al_truthy(DomOk) andalso al_truthy(NearOk)) of
                true -> Dn;
                false -> xa_air_r1_dom_s3_list(al_cdr(Es), B, Idx, SelfDn, Ctx)
            end
    end.

% local
% -spec xa_air_r1_dom_s3(any(), integer(), integer(), any(), any()) -> any().
xa_air_r1_dom_s3(V, B, Idx, SelfDn, Ctx) ->
    xa_air_r1_dom_s3_list(maps:get(V, al_at(Ctx, 3), nil), B, Idx, SelfDn, Ctx).

% local
% -spec xa_air_r1_dom_s3a_list(any(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_r1_dom_s3a_list(Es, K, B, Idx, SelfDn, Ctx) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false ->
            E = al_car(Es),
            S1 = al_nth(0, E),
            K1 = al_nth(1, E),
            Db = al_nth(2, E),
            Di = al_nth(3, E),
            Dk = al_wrap((K - K1)),
            DomOk = case (not (S1 =:= SelfDn)) of
                true ->
                    case (Db =:= B) of
                        true -> (Di < Idx);
                        false -> xa_air_r1_dom_p(Db, B, al_at(Ctx, 4), al_at(Ctx, 6))
                    end;
                false -> nil
            end,
            case (al_truthy(DomOk) andalso
                (Dk >= 1) andalso
                (Dk =< 16) andalso
                al_truthy(xa_air_r1_ult_dom_p(S1, B, al_at(Ctx, 5), al_at(Ctx, 4), al_at(Ctx, 6)))) of
                true -> [bin, "l.add", [var, S1], [imm, Dk]];
                false -> xa_air_r1_dom_s3a_list(al_cdr(Es), K, B, Idx, SelfDn, Ctx)
            end
    end.

%% Non-recursive depth-3 `(l.sar opnd 3)` planner (`ctx = [def-m sw-m m8-m s3e-m idom ult-m nb ucnt buse-m pred-cnt]`).
% local
% -spec xa_air_r1_plan0(any(), integer(), integer(), any(), any(), integer()) -> any().
xa_air_r1_plan0(Opnd, B, Idx, SelfDn, Ctx, AllowDom) ->
    case (xa_air_v_op_tag(Opnd) =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(Opnd),
        case al_truthy(xa_air_s3_fixnum_p(K)) of
            true -> [imm, (K bsr 3)];
            false -> nil
        end;
        false -> case (xa_air_v_op_tag(Opnd) =:= var) of
            true -> V = xa_air_v_op_arg1(Opnd),
            DefM = al_at(Ctx, 0),
            SwM = al_at(Ctx, 1),
            Ins = maps:get(V, DefM, nil),
            Op = case (Ins =:= nil orelse Ins =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Ins))
            end,
            As = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ins)
            end,
            case ((Op =:= "l.shl") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                true -> X = xa_air_v_op_arg1(al_nth(0, As)),
                K_1 = xa_air_v_op_arg1(al_nth(1, As)),
                Wx = xa_air_r1_op_sw(al_nth(0, As), SwM),
                case ((K_1 =:= 3) andalso (Wx =< 61)) of
                    true -> [var, X];
                    false -> case ((K_1 > 3) andalso (K_1 =< 60) andalso (al_wrap((Wx + K_1)) =< 64)) of
                        true -> [shl, X, al_wrap((K_1 - 3))];
                        false -> nil
                    end
                end;
                false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                    (xa_list_len(As) =:= 2) andalso
                    (maps:get(V, al_at(Ctx, 7), nil) =:= 1) andalso
                    (((xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) orelse
                        ((Op =:= "l.add") andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var)))) of
                    true -> Swp = (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i'),
                    Vop = case al_truthy(Swp) of
                        true -> al_nth(1, As);
                        false -> al_nth(0, As)
                    end,
                    Iop = case al_truthy(Swp) of
                        true -> al_nth(0, As);
                        false -> al_nth(1, As)
                    end,
                    Ik = xa_air_v_op_arg1(Iop),
                    case (not (al_truthy(xa_air_s3_fixnum_p(Ik)) andalso
                        ((Ik band 7) =:= 0) andalso
                        (Ik >= -8388608) andalso
                        (Ik =< 8388608))) of
                        true -> nil;
                        false ->
                            Bv = xa_air_v_op_arg1(Vop),
                            K_2 = (Ik bsr 3),
                            S = xa_air_r1_dom_s3(Bv, B, Idx, SelfDn, Ctx),
                            NarrowOk = (maps:is_key(Bv, al_at(Ctx, 2)) andalso (xa_air_r1_op_sw(Vop, al_at(Ctx, 1)) =< 61)),
                            case ((not (S =:= nil orelse S =:= [])) andalso
                                (al_truthy(NarrowOk) orelse
                                    al_truthy(xa_air_r1_ult_dom_p(S, B, al_at(Ctx, 5), al_at(Ctx, 4), al_at(Ctx, 6))))) of
                                true -> [bin, Op, [var, S], [imm, K_2]];
                                false -> case (Op =:= "l.add") of
                                    true -> xa_air_r1_dom_s3a_list(maps:get(Bv, al_at(Ctx, 10), nil), K_2, B, Idx, SelfDn, Ctx);
                                    false -> nil
                                end
                            end
                    end;
                    false -> case (AllowDom =:= 1) of
                        true -> S_1 = xa_air_r1_dom_s3(V, B, Idx, SelfDn, Ctx),
                        case (S_1 =:= nil orelse S_1 =:= []) of
                            true -> nil;
                            false -> [var, S_1]
                        end;
                        false -> nil
                    end
                end
            end;
            false -> nil
        end
    end.

%% Allow 1-op bitwise `l.and`/`l.or`/`l.xor` of `(l.shl x 3)` + `(i 8*M)` unconditionally (even multi-use: same cost
%% as `l.sar` and kills `l.shl`/`l.and` once all `l.sar`s fold!); multi-op / arithmetic trees require single-use `ucnt == 1`.
% local
xa_air_r1_cheap_bw_p(Op, As, Ctx) ->
    case ((Op =:= "l.and") orelse (Op =:= "l.or") orelse (Op =:= "l.xor")) of
        true ->
            case (xa_list_len(As) =:= 2) of
                true ->
                    case (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') of
                        true ->
                            case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) of
                                true ->
                                    (not al_null(xa_air_r1_shl3_var(al_nth(0, As), al_at(Ctx, 0), al_at(Ctx, 1))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

% local
xa_air_r1_bin_ok_p(V, Op, As, Ctx) ->
    U = maps:get(V, al_at(Ctx, 7), nil),
    case (xa_list_len(As) =:= 2) of
        true ->
            case xa_air_r1_cheap_bw_p(Op, As, Ctx) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (not (U =:= nil orelse U =:= [])) of
                        true ->
                            case (U =< 4) of true -> xa_air_r1_shl_imm_add_p(Op, As, Ctx); false -> nil end;
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case ((not (U =:= nil orelse U =:= [])) andalso
                                (U =< 4) andalso
                                ((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                                (not al_null(xa_air_r1_shl3_var(al_nth(0, As), al_at(Ctx, 0), al_at(Ctx, 1)))) andalso
                                (not al_null(xa_air_r1_shl3_var(al_nth(1, As), al_at(Ctx, 0), al_at(Ctx, 1)))) andalso
                                (xa_air_r1_op_sw(al_nth(0, As), al_at(Ctx, 1)) =< 62) andalso
                                (xa_air_r1_op_sw(al_nth(1, As), al_at(Ctx, 1)) =< 62)) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (U =:= 1) of
                                        true ->
                                            case (Op =:= "l.and") of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    case (Op =:= "l.or") of
                                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                        _ ->
                                                            case (Op =:= "l.xor") of
                                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                _ ->
                                                                    case ((Op =:= "l.add") orelse (Op =:= "l.sub")) of
                                                                        true ->
                                                                            case al_truthy(xa_air_r1_op_m8_p(al_nth(0, As), al_at(Ctx, 2))) of
                                                                                true ->
                                                                                    case al_truthy(xa_air_r1_op_m8_p(al_nth(1, As), al_at(Ctx, 2))) of
                                                                                        true ->
                                                                                            ((xa_air_r1_op_sw(al_nth(0, As), al_at(Ctx, 1)) =< 62) andalso
                                                                                                (xa_air_r1_op_sw(al_nth(1, As), al_at(Ctx, 1)) =< 62));
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end
                                                            end
                                                    end
                                            end;
                                        false -> nil
                                    end
                            end
                    end
            end;
        false -> nil
    end.

% local
% -spec xa_air_r1_plan1(any(), integer(), integer(), any(), any(), integer()) -> any().
xa_air_r1_plan1(Opnd, B, Idx, SelfDn, Ctx, AllowDom) ->
    P0 = xa_air_r1_plan0(Opnd, B, Idx, SelfDn, Ctx, AllowDom),
    case ((not (P0 =:= nil orelse P0 =:= [])) orelse (not (xa_air_v_op_tag(Opnd) =:= var))) of
        true -> P0;
        false ->
            V = xa_air_v_op_arg1(Opnd),
            Ins = maps:get(V, al_at(Ctx, 0), nil),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case (not al_truthy(xa_air_r1_bin_ok_p(V, Op, As, Ctx))) of
                        true -> nil;
                        false ->
                            Pa = xa_air_r1_plan0(al_nth(0, As), B, Idx, SelfDn, Ctx, 1),
                            case (Pa =:= nil orelse Pa =:= []) of
                                true -> nil;
                                false ->
                                    Pb = xa_air_r1_plan0(al_nth(1, As), B, Idx, SelfDn, Ctx, 1),
                                    case (Pb =:= nil orelse Pb =:= []) of
                                        true -> nil;
                                        false -> [bin, Op, Pa, Pb]
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r1_plan2(any(), integer(), integer(), any(), any(), integer()) -> any().
xa_air_r1_plan2(Opnd, B, Idx, SelfDn, Ctx, AllowDom) ->
    P0 = xa_air_r1_plan1(Opnd, B, Idx, SelfDn, Ctx, AllowDom),
    case ((not (P0 =:= nil orelse P0 =:= [])) orelse (not (xa_air_v_op_tag(Opnd) =:= var))) of
        true -> P0;
        false ->
            V = xa_air_v_op_arg1(Opnd),
            Ins = maps:get(V, al_at(Ctx, 0), nil),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case (not al_truthy(xa_air_r1_bin_ok_p(V, Op, As, Ctx))) of
                        true -> nil;
                        false ->
                            Pa = xa_air_r1_plan1(al_nth(0, As), B, Idx, SelfDn, Ctx, 1),
                            case (Pa =:= nil orelse Pa =:= []) of
                                true -> nil;
                                false ->
                                    Pb = xa_air_r1_plan1(al_nth(1, As), B, Idx, SelfDn, Ctx, 1),
                                    case (Pb =:= nil orelse Pb =:= []) of
                                        true -> nil;
                                        false -> [bin, Op, Pa, Pb]
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r1_plan3(any(), integer(), integer(), any(), any()) -> any().
xa_air_r1_plan3(Opnd, B, Idx, SelfDn, Ctx) ->
    P0 = xa_air_r1_plan2(Opnd, B, Idx, SelfDn, Ctx, 0),
    case ((not (P0 =:= nil orelse P0 =:= [])) orelse (not (xa_air_v_op_tag(Opnd) =:= var))) of
        true -> P0;
        false ->
            V = xa_air_v_op_arg1(Opnd),
            Ins = maps:get(V, al_at(Ctx, 0), nil),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case (not al_truthy(xa_air_r1_bin_ok_p(V, Op, As, Ctx))) of
                        true -> nil;
                        false ->
                            Pa = xa_air_r1_plan2(al_nth(0, As), B, Idx, SelfDn, Ctx, 1),
                            case (Pa =:= nil orelse Pa =:= []) of
                                true -> nil;
                                false ->
                                    Pb = xa_air_r1_plan2(al_nth(1, As), B, Idx, SelfDn, Ctx, 1),
                                    case (Pb =:= nil orelse Pb =:= []) of
                                        true -> nil;
                                        false -> [bin, Op, Pa, Pb]
                                    end
                            end
                    end
            end
    end.

%% Non-recursive depth-3 plan emitter.
% local
xa_air_r1_emit0(P, Pfx, Vt, Taken, Acc) ->
    case (al_car(P) =:= var) of
        true -> [[var, al_nth(1, P)], Acc, Taken];
        false -> case (al_car(P) =:= imm) of
            true -> [['imm-i', al_nth(1, P)], Acc, Taken];
            false -> case (al_car(P) =:= shl) of
                true -> T0 = xa_air_opt_loop_fresh_blk(Pfx, "_s", 0, Vt, Taken),
                I0 = xa_air_mk_inst(
                    [[T0, "i64"]],
                    "l.shl",
                    [[var, al_nth(1, P)], ['imm-i', al_nth(2, P)]],
                    nil,
                    nil,
                    nil
                ),
                [[var, T0], al_cons(I0, Acc), al_put(Taken, T0, true)];
                false -> nil
            end
        end
    end.

% local
xa_air_r1_emit1(P, Pfx, Vt, Taken, Acc) ->
    case (not (al_car(P) =:= bin)) of
        true -> xa_air_r1_emit0(P, Pfx, Vt, Taken, Acc);
        false ->
            Ea = xa_air_r1_emit0(al_nth(2, P), (Pfx ++ "a"), Vt, Taken, Acc),
            Eb = xa_air_r1_emit0(al_nth(3, P), (Pfx ++ "b"), Vt, al_nth(2, Ea), al_nth(1, Ea)),
            T0 = xa_air_opt_loop_fresh_blk(Pfx, "_r", 0, Vt, al_nth(2, Eb)),
            I0 = xa_air_mk_inst([[T0, "i64"]], al_nth(1, P), [al_nth(0, Ea), al_nth(0, Eb)], nil, nil, nil),
            [[var, T0], al_cons(I0, al_nth(1, Eb)), al_put(al_nth(2, Eb), T0, true)]
    end.

% local
xa_air_r1_emit2(P, Pfx, Vt, Taken, Acc) ->
    case (not (al_car(P) =:= bin)) of
        true -> xa_air_r1_emit0(P, Pfx, Vt, Taken, Acc);
        false ->
            Ea = xa_air_r1_emit1(al_nth(2, P), (Pfx ++ "a"), Vt, Taken, Acc),
            Eb = xa_air_r1_emit1(al_nth(3, P), (Pfx ++ "b"), Vt, al_nth(2, Ea), al_nth(1, Ea)),
            T0 = xa_air_opt_loop_fresh_blk(Pfx, "_r", 0, Vt, al_nth(2, Eb)),
            I0 = xa_air_mk_inst([[T0, "i64"]], al_nth(1, P), [al_nth(0, Ea), al_nth(0, Eb)], nil, nil, nil),
            [[var, T0], al_cons(I0, al_nth(1, Eb)), al_put(al_nth(2, Eb), T0, true)]
    end.

% local
xa_air_r1_emit3(P, Pfx, Vt, Taken, Acc) ->
    case (not (al_car(P) =:= bin)) of
        true -> xa_air_r1_emit0(P, Pfx, Vt, Taken, Acc);
        false ->
            Ea = xa_air_r1_emit2(al_nth(2, P), (Pfx ++ "a"), Vt, Taken, Acc),
            Eb = xa_air_r1_emit2(al_nth(3, P), (Pfx ++ "b"), Vt, al_nth(2, Ea), al_nth(1, Ea)),
            T0 = xa_air_opt_loop_fresh_blk(Pfx, "_r", 0, Vt, al_nth(2, Eb)),
            I0 = xa_air_mk_inst([[T0, "i64"]], al_nth(1, P), [al_nth(0, Ea), al_nth(0, Eb)], nil, nil, nil),
            [[var, T0], al_cons(I0, al_nth(1, Eb)), al_put(al_nth(2, Eb), T0, true)]
    end.

%% Emit top-level plan (up to 4 binary levels matching `plan3` wrapping `plan0`'s 1-level `bin`) into `ds`.
% local
xa_air_r1_emit_top(P, Ds, Ins, Pfx, Vt, Taken, Acc) ->
    case (al_car(P) =:= var) of
        true -> [
            al_cons(xa_air_mk_inst(
                Ds,
                "l.add",
                [[var, al_nth(1, P)], ['imm-i', 0]],
                xa_air_inst_facts(Ins),
                xa_air_inst_src(Ins),
                xa_air_inst_attrs(Ins)
            ), Acc),
            Taken
        ];
        false -> case (al_car(P) =:= imm) of
            true -> [
                al_cons(xa_air_mk_inst(
                    Ds,
                    "l.add",
                    [['imm-i', al_nth(1, P)], ['imm-i', 0]],
                    xa_air_inst_facts(Ins),
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ), Acc),
                Taken
            ];
            false -> case (al_car(P) =:= shl) of
                true -> [
                    al_cons(xa_air_mk_inst(
                        Ds,
                        "l.shl",
                        [[var, al_nth(1, P)], ['imm-i', al_nth(2, P)]],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ), Acc),
                    Taken
                ];
                false -> case (al_car(P) =:= bin) of
                    true -> Ea = xa_air_r1_emit3(al_nth(2, P), (Pfx ++ "a"), Vt, Taken, Acc),
                    Eb = xa_air_r1_emit3(al_nth(3, P), (Pfx ++ "b"), Vt, al_nth(2, Ea), al_nth(1, Ea)),
                    I0 = xa_air_mk_inst(
                        Ds,
                        al_nth(1, P),
                        [al_nth(0, Ea), al_nth(0, Eb)],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    [al_cons(I0, al_nth(1, Eb)), al_nth(2, Eb)];
                    false -> nil
                end
            end
        end
    end.

%% Match `v = (l.shl x (i 3))` where `sw(x) <= 61`, returning `x` else nil.
xa_air_r1_shl3_var(Opnd, DefM, SwM) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            Ins = maps:get(xa_air_v_op_arg1(Opnd), DefM, nil),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false ->
                    As = xa_air_inst_args(Ins),
                    case ((al_str(xa_air_inst_op(Ins)) =:= "l.shl") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 3) andalso
                        (xa_air_r1_op_sw(al_nth(0, As), SwM) =< 61)) of
                        true -> xa_air_v_op_arg1(al_nth(0, As));
                        false -> nil
                    end
            end
    end.

%% Try folding constant positive index offset `(l.add x (i K))` into `l.loadx`/`l.storex` `disp` (`0 <= disp+S*K <= 255`).
% local
% -spec xa_air_r1_try_memdisp(any(), any(), any(), integer(), any()) -> any().
xa_air_r1_try_memdisp(Ins, Op, As, B, Ctx) ->
    IsLd = (Op =:= "l.loadx"),
    IsSt = (Op =:= "l.storex"),
    Na = xa_list_len(As),
    case (not ((al_truthy(IsLd) andalso (Na =:= 5)) orelse (al_truthy(IsSt) andalso (Na =:= 6)))) of
        true -> nil;
        false ->
            Idx = al_nth(2, As),
            Sc = al_nth(3, As),
            Dp = al_nth(4, As),
            case (not ((xa_air_v_op_tag(Idx) =:= var) andalso
                (xa_air_v_op_tag(Sc) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Sc))) andalso
                (xa_air_v_op_tag(Dp) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Dp))))) of
                true -> nil;
                false ->
                    S = xa_air_v_op_arg1(Sc),
                    D0 = xa_air_v_op_arg1(Dp),
                    Dins = maps:get(xa_air_v_op_arg1(Idx), al_at(Ctx, 0), nil),
                    Dop = case (Dins =:= nil orelse Dins =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Dins))
                    end,
                    case ((Dins =:= nil orelse Dins =:= []) orelse
                        (not ((Dop =:= "l.add") orelse (Dop =:= "l.sub"))) orelse
                        (not ((S =:= 1) orelse (S =:= 2) orelse (S =:= 4) orelse (S =:= 8))) orelse
                        (D0 < 0)) of
                        true -> nil;
                        false ->
                            Das = xa_air_inst_args(Dins),
                            case (not ((xa_list_len(Das) =:= 2) andalso
                                (((xa_air_v_op_tag(al_nth(0, Das)) =:= var) andalso
                                        (xa_air_v_op_tag(al_nth(1, Das)) =:= 'imm-i') andalso
                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Das))))) orelse
                                    ((Dop =:= "l.add") andalso
                                        (xa_air_v_op_tag(al_nth(0, Das)) =:= 'imm-i') andalso
                                        (xa_air_v_op_tag(al_nth(1, Das)) =:= var) andalso
                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, Das)))))))) of
                                true -> nil;
                                false ->
                                    Swp = (xa_air_v_op_tag(al_nth(0, Das)) =:= 'imm-i'),
                                    X = xa_air_v_op_arg1(
                                        case al_truthy(Swp) of
                                            true -> al_nth(1, Das);
                                            false -> al_nth(0, Das)
                                        end
                                    ),
                                    Kraw = xa_air_v_op_arg1(
                                        case al_truthy(Swp) of
                                            true -> al_nth(0, Das);
                                            false -> al_nth(1, Das)
                                        end
                                    ),
                                    K = case (Dop =:= "l.sub") of
                                        true -> al_wrap((0 - Kraw));
                                        false -> Kraw
                                    end,
                                    D1 = al_wrap((D0 + al_wrap((S * K)))),
                                    case ((K >= -64) andalso
                                        (K =< 128) andalso
                                        (not (K =:= 0)) andalso
                                        (D1 >= 0) andalso
                                        (D1 =< 255) andalso
                                        ((xa_air_r1_op_sw([var, X], al_at(Ctx, 1)) =< 61) orelse
                                            al_truthy(xa_air_r1_ult_dom_p(X, B, al_at(Ctx, 5), al_at(Ctx, 4), al_at(Ctx, 6))))) of
                                        true ->
                                            xa_air_mk_inst(
                                                xa_air_inst_dsts(Ins),
                                                Op,
                                                case al_truthy(IsLd) of
                                                    true -> [al_nth(0, As), al_nth(1, As), [var, X], Sc, ['imm-i', D1]];
                                                    false -> [al_nth(0, As), al_nth(1, As), [var, X], Sc, ['imm-i', D1], al_nth(5, As)]
                                                end,
                                                xa_air_inst_facts(Ins),
                                                xa_air_inst_src(Ins),
                                                xa_air_inst_attrs(Ins)
                                            );
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Match `(l.shl x (i 3))` for ANY `i64` var `x` (mod-2^64 factor-of-8 extraction; no width guard needed when
%% the outer `(l.shl ... 3)` + `(l.sar ... 3)` preserves exact 61-bit signed wrap).
% local
xa_air_r1_raw_shl3(Opnd, DefM) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            Ins = maps:get(xa_air_v_op_arg1(Opnd), DefM, nil),
            case ((Ins =:= nil orelse Ins =:= []) orelse (not (al_str(xa_air_inst_op(Ins)) =:= "l.shl"))) of
                true -> nil;
                false ->
                    As = xa_air_inst_args(Ins),
                    case ((xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                        true -> al_nth(0, As);
                        false -> nil
                    end
            end
    end.

%% Match single-use `(l.mul p (l.shl b 3))` or `(l.mul (l.shl b 3) p)` -> `(cons p b)`, else nil.
% local
xa_air_r1_mul_shl3(Opnd, DefM, Ucnt) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            V = xa_air_v_op_arg1(Opnd),
            Ins = case (maps:get(V, Ucnt, nil) =:= 1) of
                true -> maps:get(V, DefM, nil);
                false -> nil
            end,
            case ((Ins =:= nil orelse Ins =:= []) orelse (not (al_str(xa_air_inst_op(Ins)) =:= "l.mul"))) of
                true -> nil;
                false ->
                    As = xa_air_inst_args(Ins),
                    case (not (xa_list_len(As) =:= 2)) of
                        true -> nil;
                        false ->
                            S1 = xa_air_r1_raw_shl3(al_nth(1, As), DefM),
                            S0 = xa_air_r1_raw_shl3(al_nth(0, As), DefM),
                            case (not (S1 =:= nil orelse S1 =:= [])) of
                                true -> al_cons(al_nth(0, As), S1);
                                false -> case (not (S0 =:= nil orelse S0 =:= [])) of
                                    true -> al_cons(al_nth(1, As), S0);
                                    false -> nil
                                end
                            end
                    end
            end
    end.

%% True when every reference to `v` in `blocks` is `(l.sar (var v) (i 3))` (so rewriting every `(l.sar v 3)` kills `v`).
% local
% -spec xa_air_r1_op_uses_v_p(any(), any()) -> boolean().
xa_air_r1_op_uses_v_p(Ops, V) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case ((Tg =:= var) andalso (xa_air_v_op_arg1(O) =:= V)) of
                true -> true;
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r1_op_uses_v_p(xa_append_fast(xa_air_v_op_arg2(O), al_cdr(Ops)), V);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r1_op_uses_v_p(al_cons(xa_air_v_op_arg2(O), al_cdr(Ops)), V);
                        false -> xa_air_r1_op_uses_v_p(al_cdr(Ops), V)
                    end
                end
            end
    end.

% local
% -spec xa_air_r1_all_sar3_iv(list(), integer(), integer(), any()) -> boolean().
xa_air_r1_all_sar3_iv(Iv, I, N, V) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            As = xa_air_inst_args(Ins),
            case (not al_truthy(xa_air_r1_op_uses_v_p(As, V))) of
                true -> xa_air_r1_all_sar3_iv(Iv, al_wrap((I + 1)), N, V);
                false -> case ((al_str(xa_air_inst_op(Ins)) =:= "l.sar") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(0, As)) =:= V) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                    true -> xa_air_r1_all_sar3_iv(Iv, al_wrap((I + 1)), N, V);
                    false -> nil
                end
            end
    end.

% local
% -spec xa_air_r1_all_sar3_blks(list(), integer(), integer(), any(), any()) -> boolean().
xa_air_r1_all_sar3_blks(Blocks, B, Nb, V, BuseM) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Bm = maps:get(B, BuseM, nil),
            case ((Bm =:= nil orelse Bm =:= []) orelse (not maps:is_key(V, Bm))) of
                true -> xa_air_r1_all_sar3_blks(Blocks, al_wrap((B + 1)), Nb, V, BuseM);
                false ->
                    Blk = al_at(Blocks, B),
                    Iv = xa_air_blk_insts(Blk),
                    Tm = xa_air_blk_term(Blk),
                    case (al_truthy(xa_air_r1_all_sar3_iv(Iv, 0, al_len(Iv), V)) andalso
                        ((Tm =:= nil orelse Tm =:= []) orelse
                            (not al_truthy(xa_air_r1_op_uses_v_p(xa_air_term_args(Tm), V))))) of
                        true -> xa_air_r1_all_sar3_blks(Blocks, al_wrap((B + 1)), Nb, V, BuseM);
                        false -> nil
                    end
            end
    end.

%% Factor `(l.add/l.sub (l.mul p (l.shl b 3)) (l.shl c 3))` IN PLACE into `(l.shl (l.add/l.sub (l.mul p b) c) 3)`
%% whenever every use of the destination is `(l.sar v 3)`. Unconditionally bit-exact mod 2^64, keeps `b`/`c` live
%% ranges local (zero added register pressure across blocks!), and eliminates both inner `l.shl 3`s.
% local
% -spec xa_air_r1_try_fma_shl3(any(), any(), any(), any(), any(), list(), any(), any(), any(), any()) -> any().
xa_air_r1_try_fma_shl3(Op, As, Ds, Ins, Pfx, Blocks, Ctx, Vt, Taken, Acc) ->
    case (not (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
        (xa_list_len(As) =:= 2) andalso
        (is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        al_null(xa_air_inst_facts(Ins)))) of
        true -> nil;
        false ->
            DefM = al_at(Ctx, 0),
            Ucnt = al_at(Ctx, 7),
            V = xa_air_v_dst_name(al_car(Ds)),
            M0 = xa_air_r1_mul_shl3(al_nth(0, As), DefM, Ucnt),
            C1 = case (not (M0 =:= nil orelse M0 =:= [])) of
                true -> xa_air_r1_raw_shl3(al_nth(1, As), DefM);
                false -> nil
            end,
            M1 = case ((C1 =:= nil orelse C1 =:= []) andalso (Op =:= "l.add")) of
                true -> xa_air_r1_mul_shl3(al_nth(1, As), DefM, Ucnt);
                false -> nil
            end,
            C0 = case (not (M1 =:= nil orelse M1 =:= [])) of
                true -> xa_air_r1_raw_shl3(al_nth(0, As), DefM);
                false -> nil
            end,
            M = case (not (C1 =:= nil orelse C1 =:= [])) of
                true -> M0;
                false -> M1
            end,
            C = case (not (C1 =:= nil orelse C1 =:= [])) of
                true -> C1;
                false -> C0
            end,
            case ((C =:= nil orelse C =:= []) orelse
                (not al_truthy(xa_air_r1_all_sar3_blks(Blocks, 0, al_at(Ctx, 6), V, al_at(Ctx, 8))))) of
                true -> nil;
                false ->
                    Tm = xa_air_opt_loop_fresh_blk(Pfx, "_fm", 0, Vt, Taken),
                    T1 = al_put(Taken, Tm, true),
                    Ta = xa_air_opt_loop_fresh_blk(Pfx, "_fa", 0, Vt, T1),
                    T2 = al_put(T1, Ta, true),
                    Im = xa_air_mk_inst([[Tm, "i64"]], "l.mul", [al_car(M), al_cdr(M)], nil, nil, nil),
                    Ia = xa_air_mk_inst([[Ta, "i64"]], Op, [[var, Tm], C], nil, nil, nil),
                    Is = xa_air_mk_inst(
                        Ds,
                        "l.shl",
                        [[var, Ta], ['imm-i', 3]],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    [[Is | [Ia | al_cons(Im, Acc)]], T2]
            end
    end.

%% Rewrite instructions of one block for R1-A (`sar3`, `fma-shl3`, `cmp-shl3`, `loadx/storex` disp fold).
% local
% -spec xa_air_r1_rw_insts(list(), integer(), integer(), integer(), list(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_rw_insts(Insts, I, N, B, Blocks, Ctx, Vt, Taken, SubM, Acc, Chg) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Taken, SubM, Chg];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            Md = xa_air_r1_try_memdisp(Ins, Op, As, B, Ctx),
            case (not (Md =:= nil orelse Md =:= [])) of
                true -> xa_air_r1_rw_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    B,
                    Blocks,
                    Ctx,
                    Vt,
                    Taken,
                    SubM,
                    al_cons(Md, Acc),
                    true
                );
                false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                    (is_list(Ds) andalso Ds =/= []) andalso
                    al_null(al_cdr(Ds)) andalso
                    (xa_list_len(As) =:= 2)) of
                    true -> Fma = xa_air_r1_try_fma_shl3(
                        Op,
                        As,
                        Ds,
                        Ins,
                        ("_r1f_" ++ al_str(B) ++ "_" ++ al_str(I)),
                        Blocks,
                        Ctx,
                        Vt,
                        Taken,
                        Acc
                    ),
                    case (Fma =:= nil orelse Fma =:= []) of
                        true ->
                            xa_air_r1_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Blocks,
                                Ctx,
                                Vt,
                                Taken,
                                SubM,
                                al_cons(Ins, Acc),
                                Chg
                            );
                        false ->
                            xa_air_r1_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Blocks,
                                Ctx,
                                Vt,
                                al_nth(1, Fma),
                                SubM,
                                al_nth(0, Fma),
                                true
                            )
                    end;
                    false -> case ((Op =:= "l.sar") andalso
                        (is_list(Ds) andalso Ds =/= []) andalso
                        al_null(al_cdr(Ds)) andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                        true -> Plan = xa_air_r1_plan3(al_nth(0, As), B, I, xa_air_v_dst_name(al_car(Ds)), Ctx),
                        case (Plan =:= nil orelse Plan =:= []) of
                            true ->
                                xa_air_r1_rw_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    B,
                                    Blocks,
                                    Ctx,
                                    Vt,
                                    Taken,
                                    SubM,
                                    al_cons(Ins, Acc),
                                    Chg
                                );
                            false ->
                                Em = xa_air_r1_emit_top(Plan, Ds, Ins, ("_r1s_" ++ al_str(B) ++ "_" ++ al_str(I)), Vt, Taken, Acc),
                                Sm1 = case (al_car(Plan) =:= var) of
                                    true -> al_put(SubM, xa_air_v_dst_name(al_car(Ds)), [var, al_nth(1, Plan)]);
                                    false -> SubM
                                end,
                                xa_air_r1_rw_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    B,
                                    Blocks,
                                    Ctx,
                                    Vt,
                                    al_nth(1, Em),
                                    Sm1,
                                    al_nth(0, Em),
                                    true
                                )
                        end;
                        false -> case (al_truthy(xa_air_s3_cmp_op_p(Op)) andalso
                            (is_list(Ds) andalso Ds =/= []) andalso
                            al_null(al_cdr(Ds)) andalso
                            (xa_list_len(As) =:= 2)) of
                            true -> A0 = al_nth(0, As),
                            A1 = al_nth(1, As),
                            DefM = al_at(Ctx, 0),
                            SwM = al_at(Ctx, 1),
                            M8M = al_at(Ctx, 2),
                            S0 = xa_air_r1_shl3_var(A0, DefM, SwM),
                            S1 = xa_air_r1_shl3_var(A1, DefM, SwM),
                            D1 = case ((not (S0 =:= nil orelse S0 =:= [])) andalso
                                (S1 =:= nil orelse S1 =:= []) andalso
                                (xa_air_v_op_tag(A1) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(A1), M8M)) of
                                true -> xa_air_r1_dom_s3(xa_air_v_op_arg1(A1), B, I, "", Ctx);
                                false -> nil
                            end,
                            D0 = case ((not (S1 =:= nil orelse S1 =:= [])) andalso
                                (S0 =:= nil orelse S0 =:= []) andalso
                                (xa_air_v_op_tag(A0) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(A0), M8M)) of
                                true -> xa_air_r1_dom_s3(xa_air_v_op_arg1(A0), B, I, "", Ctx);
                                false -> nil
                            end,
                            Nins = case ((not (S0 =:= nil orelse S0 =:= [])) andalso (not (S1 =:= nil orelse S1 =:= []))) of
                                true -> xa_air_mk_inst(Ds, Op, [[var, S0], [var, S1]], xa_air_inst_facts(Ins), xa_air_inst_src(Ins), nil);
                                false -> case (not (D1 =:= nil orelse D1 =:= [])) of
                                    true -> xa_air_mk_inst(Ds, Op, [[var, S0], [var, D1]], xa_air_inst_facts(Ins), xa_air_inst_src(Ins), nil);
                                    false -> case (not (D0 =:= nil orelse D0 =:= [])) of
                                        true -> xa_air_mk_inst(Ds, Op, [[var, D0], [var, S1]], xa_air_inst_facts(Ins), xa_air_inst_src(Ins), nil);
                                        false -> case ((not (S0 =:= nil orelse S0 =:= [])) andalso
                                            (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1))) andalso
                                            ((xa_air_v_op_arg1(A1) band 7) =:= 0)) of
                                            true -> xa_air_mk_inst(
                                                Ds,
                                                Op,
                                                [[var, S0], ['imm-i', (xa_air_v_op_arg1(A1) bsr 3)]],
                                                xa_air_inst_facts(Ins),
                                                xa_air_inst_src(Ins),
                                                nil
                                            );
                                            false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso
                                                (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0))) andalso
                                                ((xa_air_v_op_arg1(A0) band 7) =:= 0)) of
                                                true -> xa_air_mk_inst(
                                                    Ds,
                                                    Op,
                                                    [['imm-i', (xa_air_v_op_arg1(A0) bsr 3)], [var, S1]],
                                                    xa_air_inst_facts(Ins),
                                                    xa_air_inst_src(Ins),
                                                    nil
                                                );
                                                false -> nil
                                            end
                                        end
                                    end
                                end
                            end,
                            case (Nins =:= nil orelse Nins =:= []) of
                                true ->
                                    xa_air_r1_rw_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        B,
                                        Blocks,
                                        Ctx,
                                        Vt,
                                        Taken,
                                        SubM,
                                        al_cons(Ins, Acc),
                                        Chg
                                    );
                                false ->
                                    xa_air_r1_rw_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        B,
                                        Blocks,
                                        Ctx,
                                        Vt,
                                        Taken,
                                        SubM,
                                        al_cons(Nins, Acc),
                                        true
                                    )
                            end;
                            false -> xa_air_r1_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Blocks,
                                Ctx,
                                Vt,
                                Taken,
                                SubM,
                                al_cons(Ins, Acc),
                                Chg
                            )
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_r1_rw_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_rw_blks(Blocks, B, Nb, Ctx, Vt, Taken, SubM, Acc, Chg) ->
    case (B >= Nb) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), SubM, Chg];
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_r1_rw_insts(Insts, 0, al_len(Insts), B, Blocks, Ctx, Vt, Taken, SubM, nil, nil),
            Nblk = case al_truthy(al_nth(3, R)) of
                true ->
                    xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_nth(0, R),
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_r1_rw_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Ctx,
                Vt,
                al_nth(1, R),
                al_nth(2, R),
                al_cons(Nblk, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(3, R) end
            )
    end.

%% Public entry R1-A: Signed-width-aware depth-3 sar3/shl3/cmp/loadx-disp optimizer (2 rounds to expose disp folds).
% local
xa_air_opt_r1_sar3_once(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Fn),
    Vt = xa_air_fn_valtbl(Fn),
    Pri = case (Nb =< 1) of
        true -> [#{}, [0], al_put(#{}, 0, 0)];
        false -> xa_air_opt_blks_pri(Blocks, Blkidx)
    end,
    Idom = al_nth(2, Pri),
    Sc = xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{}),
    InM = xa_air_r1_collect_in(Blocks, 0, Nb, Blkidx, #{}),
    P1 = xa_air_r1_prop_blks(Blocks, 0, Nb, #{}, #{}, Vt),
    Sw1b = xa_air_r1_prop_bparams(Blocks, 0, Nb, InM, al_car(P1)),
    P2 = xa_air_r1_prop_blks(Blocks, 0, Nb, Sw1b, al_cdr(P1), Vt),
    Sw2b = xa_air_r1_prop_bparams(Blocks, 0, Nb, InM, al_car(P2)),
    LenM = xa_air_bp_objlen_def_blk(Blocks, 0, Nb, Vt, #{}),
    PredCnt = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Blkidx, #{}),
    UltM = xa_air_r1_collect_ult(Blocks, 0, Nb, Blkidx, PredCnt, LenM, #{}),
    Ur = xa_air_r1_ucnt_blks(Blocks, 0, Nb, #{}, #{}),
    Ctx = al_vec([
        al_nth(0, Sc),
        Sw2b,
        al_cdr(P2),
        al_nth(2, Sc),
        Idom,
        UltM,
        Nb,
        al_car(Ur),
        al_cdr(Ur),
        PredCnt,
        al_nth(3, Sc)
    ]),
    Res = xa_air_r1_rw_blks(Blocks, 0, Nb, Ctx, Vt, #{}, #{}, nil, nil),
    case (not al_truthy(al_nth(2, Res))) of
        true -> Fn;
        false ->
            Blks1 = al_nth(0, Res),
            Sm = al_nth(1, Res),
            Blks2 = case (al_len(Sm) =:= 0) of
                true -> Blks1;
                false -> xa_air_opt_apply_subst_blks(Blks1, 0, Nb, Sm, nil)
            end,
            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, Blks2))
    end.

%% Factor `(l.sar (l.add/l.sub v (i 8*K)) 3)` when `sw(v) <= 61` and `m8(v)` and `v` has `>= 2` such shifted uses
%% and no dominating `(l.sar v 3)` yet: insert ONE `(= _r2s_v (l.sar v 3))` right after `v`'s definition so R1-A
%% immediately collapses every `lea + sar` into constant `l.loadx`/`l.storex` displacements!
% local
xa_air_r2_s3f_in_blk_p(Es, Db) ->
    case ((Es =:= nil orelse Es =:= []) orelse (Db =:= nil orelse Db =:= [])) of
        true -> nil;
        false -> case (al_nth(1, al_car(Es)) =:= Db) of
            true -> true;
            false -> xa_air_r2_s3f_in_blk_p(al_cdr(Es), Db)
        end
    end.

% local
% -spec xa_air_r2_s3f_count(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r2_s3f_count(Blocks, B, Nb, DefM, SwM, M8M, S3eM, DefbM, PostP, CntM) ->
    case (B >= Nb) of
        true -> CntM;
        false ->
            xa_air_r2_s3f_count(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                DefM,
                SwM,
                M8M,
                S3eM,
                DefbM,
                PostP,
                xa_air_r2_s3f_cinsts(
                    xa_air_blk_insts(al_at(Blocks, B)),
                    0,
                    al_len(xa_air_blk_insts(al_at(Blocks, B))),
                    DefM,
                    SwM,
                    M8M,
                    S3eM,
                    DefbM,
                    PostP,
                    CntM
                )
            )
    end.

% local
xa_air_r2_s3f_cmp_var(Op, As, DefM, SwM, M8M) ->
    case (not (al_truthy(xa_air_s3_cmp_op_p(Op)) andalso (xa_list_len(As) =:= 2))) of
        true -> nil;
        false ->
            A0 = al_nth(0, As),
            A1 = al_nth(1, As),
            case ((not al_null(xa_air_r1_shl3_var(A0, DefM, SwM))) andalso
                (xa_air_v_op_tag(A1) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(A1), M8M) andalso
                al_truthy(begin
                    Di = maps:get(xa_air_v_op_arg1(A1), DefM, nil),
                    ((not (Di =:= nil orelse Di =:= [])) andalso (al_str(xa_air_inst_op(Di)) =:= "l.val.bits"))
                end)) of
                true -> xa_air_v_op_arg1(A1);
                false -> case ((not al_null(xa_air_r1_shl3_var(A1, DefM, SwM))) andalso
                    (xa_air_v_op_tag(A0) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(A0), M8M) andalso
                    al_truthy(begin
                        Di_1 = maps:get(xa_air_v_op_arg1(A0), DefM, nil),
                        ((not (Di_1 =:= nil orelse Di_1 =:= [])) andalso
                            (al_str(xa_air_inst_op(Di_1)) =:= "l.val.bits"))
                    end)) of
                    true -> xa_air_v_op_arg1(A0);
                    false -> nil
                end
            end
    end.

% local
% -spec xa_air_r2_s3f_cinsts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r2_s3f_cinsts(Insts, I, N, DefM, SwM, M8M, S3eM, DefbM, PostP, CntM) ->
    case (I >= N) of
        true -> CntM;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ok = ((Op =:= "l.sar") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)),
            Di = case al_truthy(Ok) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(0, As)), DefM, nil);
                false -> nil
            end,
            Dop = case (Di =:= nil orelse Di =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Di))
            end,
            Das = case (Di =:= nil orelse Di =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Di)
            end,
            Bv = case (((Dop =:= "l.add") orelse (Dop =:= "l.sub")) andalso
                (xa_list_len(Das) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Das)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Das)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Das)))) andalso
                ((xa_air_v_op_arg1(al_nth(1, Das)) band 7) =:= 0)) of
                true -> xa_air_v_op_arg1(al_nth(0, Das));
                false -> case ((Dop =:= "l.add") andalso
                    (xa_list_len(Das) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, Das)) =:= 'imm-i') andalso
                    (xa_air_v_op_tag(al_nth(1, Das)) =:= var) andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, Das)))) andalso
                    ((xa_air_v_op_arg1(al_nth(0, Das)) band 7) =:= 0)) of
                    true -> xa_air_v_op_arg1(al_nth(1, Das));
                    false -> nil
                end
            end,
            Bv2 = case ((Bv =:= nil orelse Bv =:= []) andalso
                ((Dop =:= "l.add") orelse (Dop =:= "l.sub")) andalso
                (xa_list_len(Das) =:= 2)) of
                true ->
                    case ((xa_air_v_op_tag(al_nth(0, Das)) =:= var) andalso
                        (not al_null(xa_air_r1_shl3_var(al_nth(1, Das), DefM, SwM))) andalso
                        al_truthy(begin
                            Bi = maps:get(xa_air_v_op_arg1(al_nth(0, Das)), DefM, nil),
                            ((not (Bi =:= nil orelse Bi =:= [])) andalso (al_str(xa_air_inst_op(Bi)) =:= "l.val.bits"))
                        end)) of
                        true -> xa_air_v_op_arg1(al_nth(0, Das));
                        false -> case ((Dop =:= "l.add") andalso
                            (xa_air_v_op_tag(al_nth(1, Das)) =:= var) andalso
                            (not al_null(xa_air_r1_shl3_var(al_nth(0, Das), DefM, SwM))) andalso
                            al_truthy(begin
                                Bi_1 = maps:get(xa_air_v_op_arg1(al_nth(1, Das)), DefM, nil),
                                ((not (Bi_1 =:= nil orelse Bi_1 =:= [])) andalso
                                    (al_str(xa_air_inst_op(Bi_1)) =:= "l.val.bits"))
                            end)) of
                            true -> xa_air_v_op_arg1(al_nth(1, Das));
                            false -> nil
                        end
                    end;
                false -> nil
            end,
            Cv = case ((Bv =:= nil orelse Bv =:= []) andalso (Bv2 =:= nil orelse Bv2 =:= [])) of
                true -> xa_air_r2_s3f_cmp_var(Op, As, DefM, SwM, M8M);
                false -> nil
            end,
            Tv = case (not (Bv =:= nil orelse Bv =:= [])) of
                true -> Bv;
                false -> case (not (Bv2 =:= nil orelse Bv2 =:= [])) of
                    true -> Bv2;
                    false -> Cv
                end
            end,
            Dp = case (Tv =:= nil orelse Tv =:= []) of
                true -> nil;
                false -> maps:get(Tv, DefbM, nil)
            end,
            NoS3 = case al_truthy(PostP) of
                true ->
                    ((is_list(Dp) andalso Dp =/= []) andalso
                        (not al_truthy(xa_air_r2_s3f_in_blk_p(maps:get(Tv, S3eM, nil), al_car(Dp)))));
                false -> al_null(maps:get(Tv, S3eM, nil))
            end,
            Good = case (not (Tv =:= nil orelse Tv =:= [])) of
                true ->
                    case al_truthy(NoS3) of
                        true ->
                            (maps:is_key(Tv, M8M) andalso
                                ((not (Cv =:= nil orelse Cv =:= [])) orelse (xa_air_r1_op_sw([var, Tv], SwM) =< 61)));
                        false -> nil
                    end;
                false -> nil
            end,
            W = case (Bv =:= nil orelse Bv =:= []) of
                true -> 2;
                false -> 1
            end,
            C1 = case al_truthy(Good) of
                true ->
                    Old = maps:get(Tv, CntM, nil),
                    al_put(CntM, Tv, case (Old =:= nil orelse Old =:= []) of
    true -> W;
    false -> al_wrap((Old + W))
end);
                false -> CntM
            end,
            xa_air_r2_s3f_cinsts(Insts, al_wrap((I + 1)), N, DefM, SwM, M8M, S3eM, DefbM, PostP, C1)
    end.

% local
% -spec xa_air_r2_s3f_ins_blk(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r2_s3f_ins_blk(Insts, I, N, WantM, Vt, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Insts
end, Chg);
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Hit = ((not (Dn =:= nil orelse Dn =:= [])) andalso maps:is_key(Dn, WantM)),
            case (not al_truthy(Hit)) of
                true -> xa_air_r2_s3f_ins_blk(Insts, al_wrap((I + 1)), N, WantM, Vt, al_cons(Ins, Acc), Chg);
                false ->
                    Snm = maps:get(Dn, WantM, nil),
                    Sins = xa_air_mk_inst([[Snm, "i64"]], "l.sar", [[var, Dn], ['imm-i', 3]], nil, nil, nil),
                    xa_air_r2_s3f_ins_blk(Insts, al_wrap((I + 1)), N, WantM, Vt, [Sins | al_cons(Ins, Acc)], true)
            end
    end.

% local
% -spec xa_air_r2_s3f_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r2_s3f_blks(Blocks, B, Nb, WantM, Vt, Acc, Chg) ->
    case (B >= Nb) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Chg);
        false ->
            Blk = al_at(Blocks, B),
            R = xa_air_r2_s3f_ins_blk(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), WantM, Vt, nil, nil),
            Nbk = case al_truthy(al_cdr(R)) of
                true ->
                    xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_car(R),
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_r2_s3f_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                WantM,
                Vt,
                al_cons(Nbk, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
            )
    end.

% local
xa_air_r2_s3f_want(Ks, CntM, Vt, Taken, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            K = al_car(Ks),
            case (maps:get(K, CntM, nil) >= 2) of
                true ->
                    Snm = xa_air_opt_loop_fresh_blk(("_r2s_" ++ K), "", 0, Vt, Taken),
                    xa_air_r2_s3f_want(al_cdr(Ks), CntM, Vt, al_put(Taken, Snm, true), al_put(M, K, Snm));
                false -> xa_air_r2_s3f_want(al_cdr(Ks), CntM, Vt, Taken, M)
            end
    end.

% local
xa_air_r2_s3_factor_fn(Fn, PostP) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Vt = xa_air_fn_valtbl(Fn),
    Sc = xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{}),
    P1 = xa_air_r1_prop_blks(Blocks, 0, Nb, #{}, #{}, Vt),
    CntM = xa_air_r2_s3f_count(
        Blocks,
        0,
        Nb,
        al_nth(0, Sc),
        al_car(P1),
        al_cdr(P1),
        al_nth(2, Sc),
        al_nth(1, Sc),
        PostP,
        #{}
    ),
    WantM = xa_air_r2_s3f_want(maps:keys(CntM), CntM, Vt, #{}, #{}),
    case (al_len(WantM) =:= 0) of
        true -> Fn;
        false ->
            R = xa_air_r2_s3f_blks(Blocks, 0, Nb, WantM, Vt, nil, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_opt_rebuild_fn(Fn, al_car(R));
                false -> Fn
            end
    end.

xa_air_opt_r1_sar3_fn_ex(Fn, PostP) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            F0 = xa_air_r2_s3_factor_fn(Fn, PostP),
            F1 = xa_air_opt_r1_sar3_once(F0),
            case ((F1 =:= F0) andalso (F0 =:= Fn)) of
                true -> Fn;
                false -> xa_air_opt_r1_sar3_once(F1)
            end
    end.

xa_air_opt_r1_sar3_fn(Fn) ->
    xa_air_opt_r1_sar3_fn_ex(Fn, nil).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

