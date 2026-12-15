% [Alien pure view (erlang) | 130 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_bor_head_p/1, xa_bor_type_p/1, xa_bor_tail/1, xa_bor_erase/1, xa_bor_to_bang/1, xa_bor_valid_bang_p/1, xa_bor_base/1, xa_bor_pos_msg/0, xa_bor_chk_not_here/1, xa_bor_chk_lambda_param/1, xa_bor_slot_p/1, xa_bor_mk_slot/1, xa_bor_param_slot/1, xa_bor_mask/3, xa_bor_mask_merge/5, xa_bor_env_pu/3, xa_bor_val_p/1, xa_bor_err/2, xa_bor_err_slot/3, xa_bor_read/5, xa_bor_alias_slot/1, xa_bor_bind_alias_list/6, xa_bor_store_ctor_p/1, xa_bor_call_arg/4, xa_bor_collect_lent/4, xa_bor_cast_binder/1, xa_bor_build_ext/5, xa_bor_drop/2, xa_bor_tv/1, xa_bor_tree_has_loop/1, xa_bor_chk_trait_sig/4, xa_bor_chk_type_name/1, xa_bor_uniq_only/1, xa_bor_uniq_only_loop/2, xa_bor_collect_bexp/3, xa_bor_collect_bchk/3, xa_bor_mod_bchk/1, xa_bor_emit_lines/3, xa_bor_fmt_xao/3, xa_bor_record_xb/3, xa_bor_cap60/3, xa_bor_chk_trait_rec/3, xa_bor_exp_param_tys/3, xa_bor_utbl_bmask/2, xa_bor_cmod_with_ext/1, xa_borp_thunk_p/1, xa_borp_thunks_p/1, xa_borp_shape_p/1, xa_borp_in_branch_p/1, xa_borp_err/3, xa_borp_eval/6, xa_borp_chk_result/3, xa_borp_uid_name/3, xa_borp_outer_dead/7, xa_borp_cont/6, xa_borp_chk_setq/3, xa_air_ptw_sk_nonempty_p/1, xa_air_ptw_sk_uniform/1, xa_air_ptw_kind_dup_p/4, xa_air_ptw_infer_local/7, xa_air_ptw_prop_callees/4, xa_air_ptw_st_mix3_ok_p/0, xa_air_ptw_st_root_fbox_ok_p/0, xa_air_ptw_nm_p/3, xa_air_ptw_val_fix_p/2, xa_air_ptw_match_fbox_at/4, xa_air_ptw_fixword_vt/4, xa_air_ptw_match_fbip1_at/3, xa_air_ptw_match_cold_at/6, xa_air_ptw_split_cold_blk/7, xa_air_ptw_inline_cold_blks_ex/9, xa_air_ptw_name_entries/8, xa_air_opt_loop_wf_scan_rs/7, xa_air_opt_loop_wf_hps_ex/7, xa_air_opt_loop_wf_site_reqs/2, xa_air_opt_loop_wf_expand_clone/8, xa_air_opt_loop_wbce_skip_ptw_p/1, xa_air_opt_loop_wbce/3, xa_air_ptw_root_collect/4, xa_air_ptw_root_apply/5]).

%% True for the exact borrow head names (lowercased). Matching is by whole name, never by prefix, so `&rest`,
%% `&open` and other `&` markers are never mistaken for a borrow type.
xa_bor_head_p(S) ->
    xa_str_in(
        S,
        "&vec",
        "&map",
        "&record",
        "&strbuf",
        "&i64-vec",
        "&f64-vec",
        "&f32-vec",
        "&i32-vec",
        "&u8-vec"
    ).

%% True when a raw type expression is a borrow type: a bare borrow symbol (`&strbuf`) or an application headed by
%% one (`(&vec i64)`).
xa_bor_type_p(Typ) ->
    case al_truthy(xa_nt_ntb_p(Typ)) of
        true -> true;
        false -> case (is_atom(Typ) andalso (not (Typ =:= nil orelse Typ =:= []))) of
            true -> xa_bor_head_p(string:lowercase(al_str(Typ)));
            false -> case ((is_list(Typ) andalso Typ =/= []) andalso
                is_atom(al_car(Typ)) andalso
                (not al_null(al_car(Typ)))) of
                true -> xa_bor_head_p(string:lowercase(al_str(al_car(Typ))));
                false -> nil
            end
        end
    end.

%% Name of a borrow head with its leading `&` removed (`&vec` -> `vec`).
xa_bor_tail(S) ->
    N = al_str(S),
    al_sub(N, 1, al_len(N)).

%% The base type a borrow type erases to: `(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`, `(&record ...)` ->
%% `(record ...)`. Any other type is returned unchanged.
xa_bor_erase(Typ) ->
    case al_truthy(xa_nt_ntb_p(Typ)) of
        true -> al_nth(1, Typ);
        false -> case al_null(xa_bor_type_p(Typ)) of
            true -> Typ;
            false -> case (is_list(Typ) andalso Typ =/= []) of
                true -> al_cons(al_sym(xa_bor_tail(al_car(Typ))), al_cdr(Typ));
                false -> al_sym(xa_bor_tail(Typ))
            end
        end
    end.

%% The `!` spelling of a borrow type, whose shape rules `xa-type-unique-base` already enforces.
xa_bor_to_bang(Typ) ->
    case (is_list(Typ) andalso Typ =/= []) of
        true -> al_cons(al_sym(("!" ++ xa_bor_tail(al_car(Typ)))), al_cdr(Typ));
        false -> al_sym(("!" ++ xa_bor_tail(Typ)))
    end.

%% True when the `!` spelling of a borrow type is a well-formed unique type (the same arities `!` accepts), so
%% `xa-type-unique-base` on it cannot fail.
xa_bor_valid_bang_p(Bang) ->
    case (is_list(Bang) andalso Bang =/= []) of
        true ->
            case al_truthy(xa_asm_proper_list_p(Bang)) of
                true ->
                    begin
                        S = string:lowercase(al_str(al_car(Bang))),
                        Base = al_sub(S, 1, al_len(S)),
                        Argc = xa_list_len(al_cdr(Bang)),
                        case (Base =:= "record") of
                            true -> true;
                            false -> case (Base =:= "vec") of
                                true -> ((Argc =:= 1) orelse ((Argc =:= 2) andalso (not al_null(xa_vecn_parse(Bang)))));
                                false -> case (Base =:= "map") of
                                    true -> (Argc =:= 2);
                                    false -> case al_truthy(xa_vecn_packed_kind_p(Base)) of
                                        true -> ((Argc =:= 1) andalso (not al_null(xa_vecn_parse(Bang))));
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end;
                false -> nil
            end;
        false ->
            S_1 = string:lowercase(al_str(Bang)),
            xa_type_fbip_base_p(al_sub(S_1, 1, al_len(S_1)))
    end.

%% Container base code of a borrow type (`"vec"`, `"map"`, `"strbuf"`, a packed kind), raising
%% `Type error: invalid borrow type <t>` for a malformed one.
xa_bor_base(Typ) ->
    Bang = case al_truthy(xa_nt_ntb_p(Typ)) of
        true -> xa_bor_to_bang(al_nth(2, Typ));
        false -> xa_bor_to_bang(Typ)
    end,
    case al_truthy(xa_bor_valid_bang_p(Bang)) of
        true -> xa_type_unique_base(Bang);
        false -> error(("Type error: invalid borrow type " ++ al_str(Typ)))
    end.

%% Message for a borrow type outside the top level of a `def` parameter.
xa_bor_pos_msg() ->
    "Type error: borrow annotation & is only allowed at the top level of a def parameter".

%% Rejects a borrow type in a non-parameter position (a return, binder, field or `&rest` type): returns `t`
%% when `typ` is not a borrow type.
xa_bor_chk_not_here(Typ) ->
    case al_truthy(xa_bor_type_p(Typ)) of
        true -> error(xa_bor_pos_msg());
        false -> true
    end.

%% Rejects a borrow type on a lambda or `bind` parameter.
xa_bor_chk_lambda_param(Typ) ->
    case al_truthy(xa_bor_type_p(Typ)) of
        true -> error("Type error: borrow annotation & is not supported in lambda/bind");
        false -> true
    end.

%% True for a borrow slot: `(bor . base)` in a uniqueness table or `(bor base fname)` in a checker environment.
xa_bor_slot_p(X) ->
    ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= 'bor')).

%% Uniqueness-table slot for a borrow parameter of container base `base`.
xa_bor_mk_slot(Base) ->
    al_cons('bor', Base).

%% Uniqueness-table slot of one parameter's raw type: a base string for `!`, `(bor . base)` for `&`, else nil.
xa_bor_param_slot(Rawt) ->
    case al_truthy(xa_type_is_unique_p(Rawt)) of
        true -> xa_type_unique_base(Rawt);
        false -> case al_truthy(xa_bor_type_p(Rawt)) of
            true -> xa_bor_mk_slot(xa_bor_base(Rawt));
            false -> nil
        end
    end.

%% 60-bit borrow mask of a uniqueness list: bit `i` set for a borrow slot at parameter index `i < 60`. A borrow at
%% index 60 or above is checked inside its unit but never published (a cross-unit caller then consumes, which is
%% sound).
xa_bor_mask(Pu, Idx, Acc) ->
    case ((Pu =:= nil orelse Pu =:= []) orelse (Idx >= 60)) of
        true -> Acc;
        false -> case al_truthy(xa_bor_slot_p(al_car(Pu))) of
            true -> xa_bor_mask(al_cdr(Pu), (Idx + 1), (Acc bor al_wrap((1 bsl (Idx band 63)))));
            false -> xa_bor_mask(al_cdr(Pu), (Idx + 1), Acc)
        end
    end.

%% Decodes a cross-unit borrow mask into a uniqueness list of arity `ar`, keeping every slot `pu0` already gives
%% and turning a set bit over a nil slot into `(bor . "!any")`.
xa_bor_mask_merge(Bmask, Pu0, Idx, Ar, Acc) ->
    case (Idx >= Ar) of
        true -> lists:reverse(Acc);
        false ->
            S0 = case (is_list(Pu0) andalso Pu0 =/= []) of
                true -> al_car(Pu0);
                false -> nil
            end,
            Bit = ((Idx < 60) andalso (not ((Bmask band al_wrap((1 bsl (Idx band 63)))) =:= 0))),
            S1 = case (al_truthy(Bit) andalso (S0 =:= nil orelse S0 =:= [])) of
                true -> xa_bor_mk_slot("!any");
                false -> S0
            end,
            xa_bor_mask_merge(
                Bmask,
                case (is_list(Pu0) andalso Pu0 =/= []) of
                    true -> al_cdr(Pu0);
                    false -> nil
                end,
                (Idx + 1),
                Ar,
                al_cons(S1, Acc)
            )
    end.

%% Checker-environment form of a function's uniqueness list: every borrow slot `(bor . base)` becomes
%% `(bor base fname)` so later diagnostics can name the borrowing function.
xa_bor_env_pu(Pu, Fname, Acc) ->
    case (Pu =:= nil orelse Pu =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Pu),
            xa_bor_env_pu(
                al_cdr(Pu),
                Fname,
                al_cons(case al_truthy(xa_bor_slot_p(S)) of
                    true -> ['bor', al_cdr(S), Fname];
                    false -> S
                end, Acc)
            )
    end.

%% True for a `ubor` checker value (a borrowed container read outside a borrow position).
xa_bor_val_p(V) ->
    ((is_list(V) andalso V =/= []) andalso (al_car(V) =:= ubor)).

%% Raises the borrow-escape diagnostic for value `v` with `verb` (`be returned`, `be stored in vec` ...).
xa_bor_err(V, Verb) ->
    error(("Borrow error: borrowed parameter " ++ (al_nth(3, V) ++ (" of " ++ (al_nth(4, V) ++ (" cannot " ++ Verb)))))).

%% Raises the borrow-escape diagnostic for a borrowed environment entry slot `(bor base fname)` read as `nm`.
xa_bor_err_slot(Nm, Slot, Verb) ->
    xa_bor_err([ubor, al_nth(1, Slot), 0, Nm, al_nth(2, Slot)], Verb).

%% Reads a borrowed variable: a read inside a closure body is a capture (checked first, so even a borrow position
%% inside a `lambda` is rejected); a borrow position yields `'shared`; anything else yields a `ubor` value.
xa_bor_read(Nm, Slot, Vuid, BorrowP, Env) ->
    case (Vuid < xa_uq_env_lamfloor(Env)) of
        true -> xa_bor_err_slot(Nm, Slot, "be captured by a closure");
        false -> case al_truthy(BorrowP) of
            true -> shared;
            false -> [ubor, al_nth(1, Slot), Vuid, Nm, al_nth(2, Slot)]
        end
    end.

%% Environment slot 0 of a borrowed alias bound from `ubor` value `v`: the alias obeys the same rules.
xa_bor_alias_slot(V) ->
    ['bor', al_nth(1, V), al_nth(4, V)].

%% Binds every name of `pnames` as a borrowed alias with slot `slot` (an `mv-let` destructuring a borrowed value).
xa_bor_bind_alias_list(Pnames, Vars, Ld, Ad, Uid, Slot) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> al_cons(Vars, Uid);
        false ->
            xa_bor_bind_alias_list(
                al_cdr(Pnames),
                xa_avl_put(al_str(al_car(Pnames)), [Slot, Ld, Ad, Uid], Vars),
                Ld,
                Ad,
                (Uid + 1),
                Slot
            )
    end.

%% Builtins that store an argument inside the container they build or update.
xa_bor_store_ctor_p(Fname) ->
    case is_list(Fname) of
        true ->
            xa_str_in(
                Fname,
                "cons",
                "list",
                "list*",
                "vec",
                "map",
                "make-map",
                "pvec",
                "pvec-conj",
                "pvec-set",
                "append",
                "put",
                "map-put",
                "vec-set",
                "vec-set!",
                "vec-push",
                "vec-make",
                "__xa_par_vec",
                "make-vec",
                "hash-set",
                "send",
                "spawn",
                "atom",
                "reset!",
                "box",
                "set-box!"
            );
        false -> nil
    end.

%% Decides a `ubor` value reaching a call argument of `fname` at 1-based index `i` with uniqueness slot `pt`:
%% a borrow slot re-lends (accepted, `t`); a result-position form (`return-val`, `values`, `catch-return`)
%% returns it; a constructor stores it; any other slot passes it to a non-borrowing parameter.
xa_bor_call_arg(V, Pt, I, Fname) ->
    case al_truthy(xa_bor_slot_p(Pt)) of
        true -> true;
        false -> case al_truthy(xa_str_in(
            case is_list(Fname) of
                true -> Fname;
                false -> ""
            end,
            "return-val",
            "values",
            "catch-return"
        )) of
            true -> xa_bor_err(V, "be returned");
            false -> case ((Pt =:= nil orelse Pt =:= []) andalso al_truthy(xa_bor_store_ctor_p(Fname))) of
                true -> xa_bor_err(V, ("be stored in " ++ Fname));
                false -> xa_bor_err(
                    V,
                    ("be passed to non-borrowing parameter " ++ (al_str(I) ++ (" of " ++ case is_list(Fname) of
                        true -> Fname;
                        false -> "funcall"
                    end)))
                )
            end
        end
    end.

%% Collects `(vuid . name)` for every bare-symbol `!T` variable an argument list lends to a borrow slot of `pu`,
%% so the call's `chk-borrows` frame rejects a sibling argument that consumes or updates it.
xa_bor_collect_lent(Args, Pu, Env, Acc) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Pu =:= nil orelse Pu =:= [])) of
        true -> Acc;
        false ->
            A0 = al_car(Args),
            case (al_truthy(xa_bor_slot_p(al_car(Pu))) andalso
                is_atom(A0) andalso
                (not (A0 =:= nil orelse A0 =:= []))) of
                true ->
                    Hit = xa_avl_get(al_str(A0), xa_uq_env_vars(Env)),
                    case ((not (Hit =:= nil orelse Hit =:= [])) andalso is_list(al_nth(0, al_cdr(Hit)))) of
                        true ->
                            xa_bor_collect_lent(
                                al_cdr(Args),
                                al_cdr(Pu),
                                Env,
                                al_cons(al_cons(al_nth(3, al_cdr(Hit)), al_str(A0)), Acc)
                            );
                        false -> xa_bor_collect_lent(al_cdr(Args), al_cdr(Pu), Env, Acc)
                    end;
                false -> xa_bor_collect_lent(al_cdr(Args), al_cdr(Pu), Env, Acc)
            end
    end.

%% Binder name of the `let` / `let*` frame directly under a `uniq-cast` frame, for the unique-binder diagnostic.
xa_bor_cast_binder(Rem) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> "?";
        false ->
            Fr = al_car(Rem),
            case ((al_car(Fr) =:= 'let-bnd') orelse (al_car(Fr) =:= 'letstar-bnd')) of
                true -> al_str(xa_mac_bnd_var(al_nth(1, Fr)));
                false -> case (al_car(Fr) =:= 'par-branch') of
                    true -> ("par-let branch " ++ al_str(al_nth(1, Fr)));
                    false -> "?"
                end
            end
    end.

%% Uniqueness-table update for the cross-unit borrow masks ` ?xb <name>` the linker seeded into `globs`: a callee
%% without a local entry in `utbl0` (no XIF1 stub) gets `(bor . "!any")` slots, merged with any ` ?xu` slots
%% `utbl` already holds for it, so a caller lends rather than consumes.
xa_bor_build_ext(Ks, Globs, Funs, Utbl0, Utbl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Utbl;
        false ->
            K = al_car(Ks),
            case (is_list(K) andalso (al_len(K) >= 6) andalso al_truthy(string_eq_at(K, 0, " ?xb "))) of
                true ->
                    Nm = al_sub(K, 5, al_len(K)),
                    Vhit = xa_sb_get(K, Globs),
                    Bmask = case (Vhit =:= nil orelse Vhit =:= []) of
                        true -> 0;
                        false -> al_cdr(Vhit)
                    end,
                    Fhit = xa_sb_get(Nm, Funs),
                    case (is_number(Bmask) andalso
                        (Bmask > 0) andalso
                        (not (Fhit =:= nil orelse Fhit =:= [])) andalso
                        al_null(xa_sb_has_p(Nm, Utbl0)) andalso
                        (al_nth(1, al_cdr(Fhit)) > 0)) of
                        true ->
                            Old = xa_sb_get_val(Nm, Utbl),
                            Pu0 = case (is_list(Old) andalso Old =/= []) of
                                true -> al_car(Old);
                                false -> nil
                            end,
                            Pu = xa_bor_mask_merge(Bmask, Pu0, 0, al_nth(1, al_cdr(Fhit)), nil),
                            Ut1 = xa_sb_put(
                                " ?has_uniq",
                                true,
                                xa_sb_put(
                                    Nm,
                                    al_cons(Pu, case (is_list(Old) andalso Old =/= []) of
                                        true -> al_cdr(Old);
                                        false -> nil
                                    end),
                                    Utbl
                                )
                            ),
                            xa_bor_build_ext(al_cdr(Ks), Globs, Funs, Utbl0, Ut1);
                        false -> xa_bor_build_ext(al_cdr(Ks), Globs, Funs, Utbl0, Utbl)
                    end;
                false -> xa_bor_build_ext(al_cdr(Ks), Globs, Funs, Utbl0, Utbl)
            end
    end.

%% Value of a `drop-shared` frame tagged `tag`: a `ubor` value assigned by `__xa_setq` escapes (`be stored by
%% assignment`), one that is the value arm of `and` / `or` stays borrowed for the enclosing join, and every other
%% dropped value is `'shared`.
xa_bor_drop(Val, Tag) ->
    case al_null(xa_bor_val_p(Val)) of
        true -> shared;
        false -> case (Tag =:= setq) of
            true -> xa_bor_err(Val, "be stored by assignment");
            false -> case (Tag =:= andor) of
                true -> Val;
                false -> shared
            end
        end
    end.

%% Value a body-less `cond` clause contributes: its test value when that is borrowed (the clause returns it), else
%% `'shared`.
xa_bor_tv(Val) ->
    case al_truthy(xa_bor_val_p(Val)) of
        true -> Val;
        false -> shared
    end.

%% Explicit-stack scan: true when any symbol inside a type tree is a borrow head, for positions such as trait method
%% signatures where a borrow may appear at no depth.
xa_bor_tree_has_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                true -> case al_truthy(xa_bor_head_p(string:lowercase(al_str(X)))) of
                    true -> true;
                    false -> xa_bor_tree_has_loop(al_cdr(Stk))
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_bor_tree_has_loop([al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))]);
                    false -> xa_bor_tree_has_loop(al_cdr(Stk))
                end
            end
    end.

%% Rejects a borrow type anywhere in a trait method's parameter or return types.
xa_bor_chk_trait_sig(Ps, Ret, Mdisp, Tdisp) ->
    case al_truthy(xa_bor_tree_has_loop([Ps, Ret])) of
        true -> error(("Trait error: borrow annotation & is not supported in the signature of method " ++ (Mdisp ++ (" of trait " ++ Tdisp))));
        false -> true
    end.

%% Rejects a user type name beginning with `&` (borrow heads are reserved spellings).
xa_bor_chk_type_name(Nm) ->
    case (is_list(Nm) andalso (al_len(Nm) > 0) andalso (al_at(Nm, 0) =:= 38)) of
        true -> error("Struct error: type names may not begin with &");
        false -> true
    end.

%% The `!T` part of a uniqueness list: borrow slots become nil, and a list with no `!T` slot left becomes nil, for
%% consumers (contract pre-state copies) that only track owned parameters.
xa_bor_uniq_only(Pu) ->
    case al_null(xa_uq_any_nonnull_p(Pu)) of
        true -> nil;
        false -> xa_bor_uniq_only_loop(Pu, nil)
    end.

%% Worker of `xa-bor-uniq-only`.
xa_bor_uniq_only_loop(Pu, Acc) ->
    case (Pu =:= nil orelse Pu =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_bor_uniq_only_loop(
                al_cdr(Pu),
                al_cons(case is_list(al_car(Pu)) of
                    true -> al_car(Pu);
                    false -> nil
                end, Acc)
            )
    end.

%% `(name . bmask)` pairs of every public function `names` whose uniqueness slots carry a borrow (`UNIQ_BORROW`).
xa_bor_collect_bexp(Names, Utbl, Acc) ->
    case ((Names =:= nil orelse Names =:= []) orelse (Utbl =:= nil orelse Utbl =:= [])) of
        true -> Acc;
        false ->
            Fname = al_car(Names),
            Uhit = begin
                H1 = xa_sb_get(Fname, Utbl),
                case (H1 =:= nil orelse H1 =:= []) of
                    true -> xa_sb_get(string:lowercase(Fname), Utbl);
                    false -> H1
                end
            end,
            Bm = case ((Uhit =:= nil orelse Uhit =:= []) orelse al_null(al_cdr(Uhit))) of
                true -> 0;
                false -> xa_bor_mask(al_car(al_cdr(Uhit)), 0, 0)
            end,
            xa_bor_collect_bexp(
                al_cdr(Names),
                Utbl,
                case (Bm > 0) of
                    true -> al_cons(al_cons(string:lowercase(Fname), Bm), Acc);
                    false -> Acc
                end
            )
    end.

%% `(name . bmask)` pairs of the ` ?xb <name>` extern borrow masks this unit's callers were checked against
%% (`UNIQ_BORROW_CHECKED`).
xa_bor_collect_bchk(Ks, Globs, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            case (is_list(K) andalso (al_len(K) >= 6) andalso al_truthy(string_eq_at(K, 0, " ?xb "))) of
                true ->
                    Vhit = xa_sb_get(K, Globs),
                    Bm = case (Vhit =:= nil orelse Vhit =:= []) of
                        true -> 0;
                        false -> al_cdr(Vhit)
                    end,
                    xa_bor_collect_bchk(
                        al_cdr(Ks),
                        Globs,
                        case (is_number(Bm) andalso (Bm > 0)) of
                            true -> al_cons(al_cons(al_sub(K, 5, al_len(K)), Bm), Acc);
                            false -> Acc
                        end
                    );
                false -> xa_bor_collect_bchk(al_cdr(Ks), Globs, Acc)
            end
    end.

%% Checked borrow pairs of a module (empty without globals).
xa_bor_mod_bchk(Mod) ->
    Globs = xa_cmod_xcmglobs(Mod),
    case (Globs =:= nil orelse Globs =:= []) of
        true -> nil;
        false -> xa_bor_collect_bchk(maps:keys(Globs), Globs, nil)
    end.

%% Prepends one `<tag> <name> <mask>` XAO1 line per pair (sorted by name) onto `acc`.
xa_bor_emit_lines(Tag, Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false ->
            P = al_car(Pairs),
            xa_bor_emit_lines(
                Tag,
                al_cdr(Pairs),
                al_cons(xa_cat5(Tag, xa_xao_esc(al_car(P)), " ", al_str(al_cdr(P)), "\n"), Acc)
            )
    end.

%% XAO1 borrow lines of a unit: `UNIQ_BORROW` for public borrowing functions, `UNIQ_BORROW_CHECKED` for checked
%% externs, each only for a non-zero mask (a borrow-free unit's XAO1 text is unchanged).
xa_bor_fmt_xao(Pubs, Mod, Acc) ->
    _Th1 = Acc,
    _Th2 = xa_bor_emit_lines(
        "UNIQ_BORROW ",
        xa_xao_sort_pairs(xa_bor_collect_bexp(Pubs, xa_cmod_utbl(Mod), nil), nil),
        _Th1
    ),
    xa_bor_emit_lines("UNIQ_BORROW_CHECKED ", xa_xao_sort_pairs(xa_bor_mod_bchk(Mod), nil), _Th2).

%% Records an imported sibling's published borrow mask under ` ?xb <name>` (from its XIF1 stub), so this unit's
%% `UNIQ_BORROW_CHECKED` names every borrow its callers relied on. A `&` at index 60 or above has no bit: the stub's
%% slot is dropped to an ordinary parameter by `xa-bor-cap60`.
xa_bor_record_xb(Name, Pu, Mod) ->
    Bm = xa_bor_mask(Pu, 0, 0),
    case (Bm > 0) of
        true ->
            xa_cmod_upd(
                Mod,
                ':globs',
                xa_sb_put((" ?xb " ++ string:lowercase(Name)), Bm, xa_cmod_xcmglobs(Mod))
            );
        false -> Mod
    end.

%% A cross-unit uniqueness list with every borrow slot at index 60 or above turned into an ordinary parameter: such a
%% borrow is never published, so a caller in another unit must consume rather than lend (sound, only less precise).
xa_bor_cap60(Pu, Idx, Acc) ->
    case (Pu =:= nil orelse Pu =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_bor_cap60(
                al_cdr(Pu),
                (Idx + 1),
                al_cons(case ((Idx >= 60) andalso al_truthy(xa_bor_slot_p(al_car(Pu)))) of
                    true -> nil;
                    false -> al_car(Pu)
                end, Acc)
            )
    end.

%% Alias-expanded twin of `xa-bor-chk-trait-sig` over a parsed trait method record `(mlow mdisp params ret ...)`
%% (`params` as `(name . type)` pairs): Pass A runs before alias expansion, so a `(type BV (&vec i64))` alias in a
%% method signature is expanded through the trait context's alias table before the borrow ban is applied.
xa_bor_chk_trait_rec(Rec, Tdisp, Ctx) ->
    xa_bor_chk_trait_sig(
        xa_bor_exp_param_tys(al_nth(2, Rec), Ctx, nil),
        xa_tr_exp_ty(al_nth(3, Rec), nil, Ctx),
        al_nth(1, Rec),
        Tdisp
    ).

%% Alias-expanded types of `(name . type)` parameter pairs.
xa_bor_exp_param_tys(Ps, Ctx, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xa_bor_exp_param_tys(
                al_cdr(Ps),
                Ctx,
                case (is_list(P) andalso P =/= []) of
                    true -> al_cons(xa_tr_exp_ty(al_cdr(P), nil, Ctx), Acc);
                    false -> Acc
                end
            )
    end.

%% 60-bit borrow mask of `fname` in uniqueness table `ut` (0 when `ut` is nil or `fname` has no `&` parameters).
xa_bor_utbl_bmask(Fname, Ut) ->
    case (Ut =:= nil orelse Ut =:= []) of
        true -> 0;
        false ->
            Uhit = xa_uq_utbl_get(Fname, Ut),
            case ((is_list(Uhit) andalso Uhit =/= []) andalso
                al_pairp(al_cdr(Uhit)) andalso
                al_pairp(al_car(al_cdr(Uhit)))) of
                true -> xa_bor_mask(al_car(al_cdr(Uhit)), 0, 0);
                false -> 0
            end
    end.

%% Returns `cmod` with cross-unit ` ?xu`/` ?xb` masks merged into its uniqueness table (a no-op when absent).
xa_bor_cmod_with_ext(Cmod) ->
    Ut0 = xa_cmod_utbl(Cmod),
    Ut1 = xa_uq_build_tbl(xa_cmod_xcmfuns(Cmod), Ut0, xa_cmod_xcmglobs(Cmod)),
    case (Ut1 =:= Ut0) of
        true -> Cmod;
        false -> xa_cmod_set_utbl(Cmod, Ut1)
    end.

%% True when `th` is a zero-arg compiler-generated `par-let` thunk `(lambda () body)`.
xa_borp_thunk_p(Th) ->
    ((is_list(Th) andalso Th =/= []) andalso
        is_atom(al_car(Th)) andalso
        (al_str(al_car(Th)) =:= "lambda") andalso
        al_pairp(al_cdr(Th)) andalso
        al_null(al_nth(1, Th)) andalso
        al_pairp(al_cdr(al_cdr(Th))) andalso
        al_null(al_cdr(al_cdr(al_cdr(Th))))).

%% True when every element of `ths` is a `(lambda () body)` thunk.
xa_borp_thunks_p(Ths) ->
    case (Ths =:= nil orelse Ths =:= []) of
        true -> true;
        false -> case al_null((is_list(Ths) andalso Ths =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_borp_thunk_p(al_car(Ths))) of
                true -> xa_borp_thunks_p(al_cdr(Ths));
                false -> nil
            end
        end
    end.

%% True when `args` of `__xa_par_run` is the compiler-generated shape `((__xa_par_vec (lambda () body) ...))`.
xa_borp_shape_p(Args) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case al_null(al_cdr(Args)) of
                true ->
                    begin
                        V = al_car(Args),
                        case (is_list(V) andalso V =/= []) of
                            true ->
                                case is_atom(al_car(V)) of
                                    true ->
                                        case (al_str(al_car(V)) =:= "__xa_par_vec") of
                                            true ->
                                                case al_pairp(al_cdr(V)) of true -> xa_borp_thunks_p(al_cdr(V)); false -> nil end;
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
    end.

%% True when `kstk` contains an enclosing `par-branch` frame (lexically nested `par-let`).
xa_borp_in_branch_p(Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Kstk)) andalso (al_car(al_car(Kstk)) =:= 'par-branch')) of
            true -> true;
            false -> xa_borp_in_branch_p(al_cdr(Kstk))
        end
    end.

%% Raises one of the exact Pillar B diagnostics (B1, B2, B3) for a branch index.
xa_borp_err(Kind, Ctx, Vnm) ->
    error(case (Kind =:= b1) of
    true -> ("Borrow error: par-let branch " ++ (al_str(Ctx) ++ (" cannot return the borrowed variable " ++ Vnm)));
    false -> case (Kind =:= b2) of
        true -> ("Borrow error: par-let branch " ++ (al_str(Ctx) ++ (" cannot consume or update the outer unique variable " ++ (Vnm ++ "; par-let branches may only read it"))));
        false -> ("Borrow error: par-let branch " ++ (al_str(Ctx) ++ (" cannot assign the outer variable " ++ Vnm)))
    end
end).

%% Enters a compiler-generated `par-let` under the outer lambda floor, or falls back to closure capture when lexically nested.
xa_borp_eval(Args, Env, Dead, Uid, Kstk, State) ->
    case al_truthy(xa_borp_in_branch_p(Kstk)) of
        true ->
            xa_uq_eval_fn_args(
                Args,
                0,
                nil,
                "__xa_par_run",
                Env,
                Dead,
                Uid,
                al_cons(['ret-shared'], Kstk),
                State
            );
        false ->
            Bodies = xa_mpat_field_subs(al_cdr(al_car(Args)), nil),
            xa_uq_eval(
                al_car(Bodies),
                nil,
                Env,
                Dead,
                Uid,
                al_cons(['par-branch', 1, al_cdr(Bodies), Dead, Uid, Env], Kstk),
                State
            )
    end.

%% Rejects a `par-let` branch result that is a borrowed `ubor` or an outer `!T` owner (`vuid < floor`) with B1.
xa_borp_chk_result(I, Val, Floor) ->
    case al_truthy(xa_bor_val_p(Val)) of
        true -> xa_borp_err(b1, I, al_nth(3, Val));
        false -> case ((is_list(Val) andalso Val =/= []) andalso
            (al_car(Val) =:= uvar) andalso
            (al_nth(2, Val) < Floor)) of
            true -> xa_borp_err(b1, I, al_nth(3, Val));
            false -> true
        end
    end.

%% Finds the outer variable name bound to `target-uid` in `vars` (or `"?"` if absent).
xa_borp_uid_name(Ks, Vars, TargetUid) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> "?";
        false ->
            K = al_car(Ks),
            Ent = maps:get(K, Vars, nil),
            case ((is_list(Ent) andalso Ent =/= []) andalso (al_nth(3, Ent) =:= TargetUid)) of
                true -> K;
                false -> xa_borp_uid_name(al_cdr(Ks), Vars, TargetUid)
            end
    end.

%% Rejects any outer unique variable (`uid < floor` live before `par-let`) consumed inside branch `i` with B2.
xa_borp_outer_dead(I, Us, Stop, PreDead, Floor, Env, Found) ->
    case ((Us =:= nil orelse Us =:= []) orelse (Us =:= Stop)) of
        true ->
            case (Found =:= nil orelse Found =:= []) of
                true -> true;
                false ->
                    Vars = xa_uq_env_vars(Env),
                    xa_borp_err(
                        b2,
                        I,
                        xa_borp_uid_name(
                            case (Vars =:= nil orelse Vars =:= []) of
                                true -> nil;
                                false -> maps:keys(Vars)
                            end,
                            Vars,
                            Found
                        )
                    )
            end;
        false ->
            U = al_car(Us),
            Hit = ((U < Floor) andalso al_null(xa_uq_dead_has_p(U, PreDead))),
            xa_borp_outer_dead(
                I,
                al_cdr(Us),
                Stop,
                PreDead,
                Floor,
                Env,
                case al_truthy(Hit) of
                    true -> U;
                    false -> Found
                end
            )
    end.

%% Continuation for a `par-branch` frame: enforces B1/B2 on branch `i`, then advances to the next branch or exits with `'shared`.
xa_borp_cont(Fr, Val, Dead, Uid, Rem, State) ->
    I = al_nth(1, Fr),
    Bodies = al_nth(2, Fr),
    PreDead = al_nth(3, Fr),
    Floor = al_nth(4, Fr),
    Env = al_nth(5, Fr),
    _Rchk = xa_borp_chk_result(I, Val, Floor),
    _Dchk = xa_borp_outer_dead(I, al_cdr(Dead), al_cdr(PreDead), PreDead, Floor, Env, nil),
    case (Bodies =:= nil orelse Bodies =:= []) of
        true -> xa_uq_cont(shared, PreDead, Uid, Rem, State);
        false ->
            xa_uq_eval(
                al_car(Bodies),
                nil,
                Env,
                PreDead,
                Uid,
                al_cons(['par-branch', (I + 1), al_cdr(Bodies), PreDead, Uid, Env], Rem),
                State
            )
    end.

%% Rejects `__xa_setq` of a global (`hit` nil) or outer local (`vuid < floor`) inside any enclosing `par-branch` with B3.
xa_borp_chk_setq(Vn, Hit, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Kstk)) andalso (al_car(al_car(Kstk)) =:= 'par-branch')) of
            true -> Fr = al_car(Kstk),
            I = al_nth(1, Fr),
            Floor = al_nth(4, Fr),
            case ((Hit =:= nil orelse Hit =:= []) orelse (al_nth(3, al_cdr(Hit)) < Floor)) of
                true -> xa_borp_err(b3, I, Vn);
                false -> xa_borp_chk_setq(Vn, Hit, al_cdr(Kstk))
            end;
            false -> xa_borp_chk_setq(Vn, Hit, al_cdr(Kstk))
        end
    end.

%% True when `sk` holds at least one valid PTW container kind (single kind symbol or non-empty `pidx -> kind` map).
xa_air_ptw_sk_nonempty_p(Sk) ->
    case (Sk =:= nil orelse Sk =:= []) of
        true -> nil;
        false -> case is_atom(Sk) of
            true -> xa_air_ptw_kind_ok_p(Sk);
            false -> case is_map(Sk) of
                true -> (al_len(Sk) > 0);
                false -> nil
            end
        end
    end.

%% Uniform kind symbol when every entry in `kmap` shares one kind, else nil (heterogeneous `'mix` or empty).
% local
xa_air_ptw_kmap_uniform(Ks, Kmap, Cur) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Cur;
        false ->
            K = maps:get(al_car(Ks), Kmap, nil),
            case (K =:= nil orelse K =:= []) of
                true -> nil;
                false -> case (Cur =:= nil orelse Cur =:= []) of
                    true -> xa_air_ptw_kmap_uniform(al_cdr(Ks), Kmap, K);
                    false -> case (K =:= Cur) of
                        true -> xa_air_ptw_kmap_uniform(al_cdr(Ks), Kmap, Cur);
                        false -> nil
                    end
                end
            end
    end.

%% Return the single uniform kind symbol of `sk` (for GFP return-kind seeding), or nil for heterogeneous `'mix` maps.
xa_air_ptw_sk_uniform(Sk) ->
    case (Sk =:= nil orelse Sk =:= []) of
        true -> nil;
        false -> case is_atom(Sk) of
            true -> case al_truthy(xa_air_ptw_kind_ok_p(Sk)) of
                true -> Sk;
                false -> nil
            end;
            false -> case is_map(Sk) of
                true -> xa_air_ptw_kmap_uniform(maps:keys(Sk), Sk, nil);
                false -> nil
            end
        end
    end.

%% True when at least two entries of `plist` require the same container kind `want-k` (requiring disjoint provenance roots).
xa_air_ptw_kind_dup_p(Plist, Sk, WantK, Seen) ->
    case (Plist =:= nil orelse Plist =:= []) of
        true -> nil;
        false -> case (xa_air_ptw_param_kind(Sk, al_car(al_car(Plist))) =:= WantK) of
            true -> case al_truthy(Seen) of
                true -> true;
                false -> xa_air_ptw_kind_dup_p(al_cdr(Plist), Sk, WantK, true)
            end;
            false -> xa_air_ptw_kind_dup_p(al_cdr(Plist), Sk, WantK, Seen)
        end
    end.

%% Seed entry provenance state `pnm -> ('any . pidx)` for local demand-driven writable-param discovery.
% local
xa_air_ptw_seed_prov(Vps, Acc) ->
    case (Vps =:= nil orelse Vps =:= []) of
        true -> Acc;
        false ->
            P = al_car(Vps),
            xa_air_ptw_seed_prov(al_cdr(Vps), al_put(Acc, al_cdr(P), al_cons(any, al_car(P))))
    end.

%% Transfer one block's instructions for local provenance discovery (propagates entry param index across copies and FBIP sets).
% local
xa_air_ptw_prov_xfer(Insts, I, N, St) ->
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
                xa_air_ptw_prov_xfer(Insts, al_wrap((I + 1)), N, St1);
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
                    xa_air_ptw_prov_xfer(Insts, al_wrap((I + 1)), N, St1_1);
                    false -> case ((Op =:= "call.rt") andalso al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(Args)))) of
                        true -> V_1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                            true -> xa_air_pwf_var(al_nth(1, Args));
                            false -> nil
                        end,
                        Ve = case (V_1 =:= nil orelse V_1 =:= []) of
                            true -> nil;
                            false -> maps:get(V_1, St, nil)
                        end,
                        St1_2 = case ((not (Ve =:= nil orelse Ve =:= [])) andalso (not (Dst =:= nil orelse Dst =:= []))) of
                            true -> al_put(St, Dst, Ve);
                            false -> xa_air_ptw_kill_dsts(xa_air_inst_dsts(Ins), St)
                        end,
                        xa_air_ptw_prov_xfer(Insts, al_wrap((I + 1)), N, St1_2);
                        false -> xa_air_ptw_prov_xfer(Insts, al_wrap((I + 1)), N, xa_air_ptw_kill_dsts(xa_air_inst_dsts(Ins), St))
                    end
                end
            end
    end.

%% Single RPO pass for local entry-parameter provenance discovery.
% local
xa_air_ptw_prov_pass(Rpo, Blocks, Preds, Deadf, Exits, EntrySt, StrictP) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Exits;
        false ->
            B = al_car(Rpo),
            case maps:is_key(B, Deadf) of
                true -> xa_air_ptw_prov_pass(al_cdr(Rpo), Blocks, Preds, Deadf, Exits, EntrySt, StrictP);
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
                    St1 = xa_air_ptw_prov_xfer(Insts, 0, xa_air_v_ninsts(Insts), St0),
                    xa_air_ptw_prov_pass(al_cdr(Rpo), Blocks, Preds, Deadf, al_put(Exits, B, St1), EntrySt, StrictP)
            end
    end.

%% Bounded fixpoint for local entry-parameter provenance discovery.
% local
xa_air_ptw_prov_fp(Rpo, Blocks, Preds, Deadf, Est, Exits, Prev, Rounds) ->
    case (Rounds =< 0) of
        true -> nil;
        false ->
            Nex = xa_air_ptw_prov_pass(Rpo, Blocks, Preds, Deadf, Exits, Est, (not (Prev =:= nil orelse Prev =:= []))),
            case ((not (Prev =:= nil orelse Prev =:= [])) andalso (Nex =:= Prev)) of
                true -> Nex;
                false -> xa_air_ptw_prov_fp(Rpo, Blocks, Preds, Deadf, Est, Nex, Nex, al_wrap((Rounds - 1)))
            end
    end.

%% Flatten per-block provenance exits `ex` into a `var -> pidx` map for caller-to-callee argument resolution.
% local
xa_air_ptw_flat_st(Ks, St, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            R = xa_air_ptw_vroot(maps:get(K, St, nil)),
            xa_air_ptw_flat_st(
                al_cdr(Ks),
                St,
                case is_number(R) of
                    true -> al_put(Acc, K, R);
                    false -> Acc
                end
            )
    end.

%% Collect `var -> pidx` across all converged blocks in `ex` (seeded with direct entry params `vps`).
% local
xa_air_ptw_flat_exits(Bs, Ex, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Acc;
        false ->
            St = maps:get(al_car(Bs), Ex, nil),
            xa_air_ptw_flat_exits(
                al_cdr(Bs),
                Ex,
                case (St =:= nil orelse St =:= []) of
                    true -> Acc;
                    false -> xa_air_ptw_flat_st(maps:keys(St), St, Acc)
                end
            )
    end.

%% Map each local setter site's container root to its required kind in `kmap`; returns `(kmap . unmatched-p)` or `'conflict`.
% local
xa_air_ptw_sites_kmap(Sites, Ex, Kmap, Unm) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> al_cons(Kmap, Unm);
        false ->
            S = al_car(Sites),
            St = maps:get(al_nth(0, S), Ex, nil),
            Ve = case (St =:= nil orelse St =:= []) of
                true -> nil;
                false -> maps:get(al_nth(4, S), St, nil)
            end,
            Pidx = xa_air_ptw_vroot(Ve),
            Sk = al_nth(5, S),
            case (not is_number(Pidx)) of
                true -> xa_air_ptw_sites_kmap(al_cdr(Sites), Ex, Kmap, true);
                false ->
                    Old = maps:get(Pidx, Kmap, nil),
                    case ((not (Old =:= nil orelse Old =:= [])) andalso (not (Old =:= Sk))) of
                        true -> conflict;
                        false -> case ((Old =:= nil orelse Old =:= []) andalso (al_len(Kmap) >= 4)) of
                            true -> conflict;
                            false -> xa_air_ptw_sites_kmap(al_cdr(Sites), Ex, al_put(Kmap, Pidx, Sk), Unm)
                        end
                    end
            end
    end.

%% Take at most `n` entries from list `xs` in order.
% local
% -spec xa_air_ptw_take_n(any(), integer(), any()) -> any().
xa_air_ptw_take_n(Xs, N, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (N =< 0)) of
        true -> lists:reverse(Acc);
        false -> xa_air_ptw_take_n(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Build a uniform `pidx -> sk` map for every `(pidx . _)` in `plist`.
% local
xa_air_ptw_uniform_kmap(Plist, Sk, Acc) ->
    case (Plist =:= nil orelse Plist =:= []) of
        true -> Acc;
        false -> xa_air_ptw_uniform_kmap(al_cdr(Plist), Sk, al_put(Acc, al_car(al_car(Plist)), Sk))
    end.

%% Try uniform-kind prefixes of `vps` of lengths `k..4` in ascending order so unannotated non-container tail params stay out.
% local
xa_air_ptw_try_uniform_prefix(K, Rpo, Blocks, Preds, Deadf, Sites, Vps, Sk0) ->
    case (K > 4) of
        true -> nil;
        false ->
            Vk = xa_air_ptw_take_n(Vps, K, nil),
            case al_truthy(xa_air_ptw_local_sites_ok_p(Rpo, Blocks, Preds, Deadf, Sites, Vk, Sk0)) of
                true -> [Vk, xa_air_ptw_uniform_kmap(Vk, Sk0, #{})];
                false ->
                    case (xa_list_len(Vk) < K) of
                        true -> nil;
                        false -> xa_air_ptw_try_uniform_prefix(al_wrap((K + 1)), Rpo, Blocks, Preds, Deadf, Sites, Vps, Sk0)
                    end
            end
    end.

%% Discover exact `(plist kmap prov-m)` for one PTW candidate (supports `'mix` kinds and up to 4 writable params), or nil.
%% Uses forward RPO pass `ex1` to seed `prov-m` (and callee-rejoined loop-param sites) so back-edges fed by callee twin
%% returns do not erase entry-param provenance before `prop-kinds`; `xa-air-ptw-verify-fp` enforces full strict soundness.
xa_air_ptw_infer_local(Rpo, Blocks, Preds, Deadf, Sites, Vps, Callees) ->
    Est = xa_air_ptw_seed_prov(Vps, #{}),
    Ex1 = xa_air_ptw_prov_pass(Rpo, Blocks, Preds, Deadf, #{}, Est, nil),
    Ex = xa_air_ptw_prov_fp(Rpo, Blocks, Preds, Deadf, Est, Ex1, Ex1, 7),
    Pm0 = xa_air_ptw_flat_st(maps:keys(Est), Est, #{}),
    Pm1 = xa_air_ptw_flat_exits(maps:keys(Ex1), Ex1, Pm0),
    ProvM = case (Ex =:= nil orelse Ex =:= []) of
        true -> Pm1;
        false -> xa_air_ptw_flat_exits(maps:keys(Ex), Ex, Pm1)
    end,
    case (Sites =:= nil orelse Sites =:= []) of
        true -> [nil, #{}, ProvM];
        false -> case (Ex =:= nil orelse Ex =:= []) of
            true -> nil;
            false -> Kr0 = xa_air_ptw_sites_kmap(Sites, Ex, #{}, nil),
            Kr = case ((is_list(Kr0) andalso Kr0 =/= []) andalso
                al_truthy(al_cdr(Kr0)) andalso
                (is_list(Callees) andalso Callees =/= [])) of
                true -> xa_air_ptw_sites_kmap(Sites, Ex1, #{}, nil);
                false -> Kr0
            end,
            case (Kr =:= conflict) of
                true -> nil;
                false -> case (not al_truthy(al_cdr(Kr))) of
                    true -> Km = al_car(Kr),
                    case (al_len(Km) =:= 0) of
                        true -> nil;
                        false -> [xa_air_ptw_filter_vps(Vps, Km, nil), Km, ProvM]
                    end;
                    false -> case (is_list(Callees) andalso Callees =/= []) of
                        true -> [xa_air_ptw_filter_vps(Vps, al_car(Kr), nil), al_car(Kr), ProvM];
                        false -> Sk0 = xa_air_ptw_sites_kind(Sites, nil),
                        case ((Sk0 =:= nil orelse Sk0 =:= []) orelse (Sk0 =:= mix)) of
                            true -> nil;
                            false ->
                                Pr = xa_air_ptw_try_uniform_prefix(1, Rpo, Blocks, Preds, Deadf, Sites, Vps, Sk0),
                                case (Pr =:= nil orelse Pr =:= []) of
                                    true -> nil;
                                    false -> [al_nth(0, Pr), al_nth(1, Pr), ProvM]
                                end
                        end
                    end
                end
            end
        end
    end.

%% Merge callee `cplist`/`csk` parameter demands for call args `cargs` into caller `kmap`, or return `'conflict`.
% local
xa_air_ptw_prop_merge_args(Cplist, Cargs, Csk, ProvM, Kmap) ->
    case ((Cplist =:= nil orelse Cplist =:= []) orelse (Kmap =:= conflict)) of
        true -> Kmap;
        false -> Cidx = al_car(al_car(Cplist)),
        Ck = xa_air_ptw_param_kind(Csk, Cidx),
        Ca = al_nth(Cidx, Cargs),
        Cv = case (Ca =:= nil orelse Ca =:= []) of
            true -> nil;
            false -> xa_air_pwf_var(Ca)
        end,
        Pidx = case (Cv =:= nil orelse Cv =:= []) of
            true -> nil;
            false -> maps:get(Cv, ProvM, nil)
        end,
        case ((Ck =:= nil orelse Ck =:= []) orelse (not is_number(Pidx))) of
            true -> xa_air_ptw_prop_merge_args(al_cdr(Cplist), Cargs, Csk, ProvM, Kmap);
            false ->
                Old = maps:get(Pidx, Kmap, nil),
                case ((not (Old =:= nil orelse Old =:= [])) andalso (not (Old =:= Ck))) of
                    true -> conflict;
                    false -> case ((Old =:= nil orelse Old =:= []) andalso (al_len(Kmap) >= 4)) of
                        true -> conflict;
                        false -> xa_air_ptw_prop_merge_args(al_cdr(Cplist), Cargs, Csk, ProvM, al_put(Kmap, Pidx, Ck))
                    end
                end
        end
    end.

%% Propagate per-param writable kind demands from candidate callees `cs` into caller `kmap` (up to 4 writable params).
xa_air_ptw_prop_callees(Cs, Cands, ProvM, Kmap) ->
    case ((Cs =:= nil orelse Cs =:= []) orelse (Kmap =:= conflict)) of
        true -> Kmap;
        false -> C = al_car(Cs),
        Cr = maps:get(al_car(al_cdr(C)), Cands, nil),
        case ((Cr =:= nil orelse Cr =:= []) orelse (not al_truthy(xa_air_ptw_sk_nonempty_p(al_at(Cr, 3))))) of
            true -> xa_air_ptw_prop_callees(al_cdr(Cs), Cands, ProvM, Kmap);
            false ->
                xa_air_ptw_prop_callees(
                    al_cdr(Cs),
                    Cands,
                    ProvM,
                    xa_air_ptw_prop_merge_args(al_at(Cr, 1), al_cdr(al_cdr(C)), al_at(Cr, 3), ProvM, Kmap)
                )
        end
    end.

%% Self-test helper verifying 3-param same-kind pairwise aliasing rejection (`0==1`, `0==2`, `1==2`) and heterogeneous
%% `'mix` kind-map validation (including mixed `{i64, f64, f64}` aliasing rejection) in `xa-air-ptw-call-args-ok-p`.
xa_air_ptw_st_mix3_ok_p() ->
    St = al_put(al_put(al_put(al_put(al_put(#{}, "a", al_cons(f64, "ra")), "b", al_cons(f64, "rb")), "c", al_cons(f64, "rc")), "iv", al_cons(i64, "ri")), "uv", al_cons(u8, "ru")),
    Pl3 = [al_cons(0, "p0"), al_cons(1, "p1"), al_cons(2, "p2")],
    Km3 = al_put(al_put(al_put(#{}, 0, i64), 1, f64), 2, u8),
    KmDup = al_put(al_put(al_put(#{}, 0, i64), 1, f64), 2, f64),
    case al_truthy(xa_air_ptw_call_args_ok_p(Pl3, [[var, "a"], [var, "b"], [var, "c"]], St, f64)) of
        true ->
            case (not al_truthy(xa_air_ptw_call_args_ok_p(Pl3, [[var, "a"], [var, "a"], [var, "c"]], St, f64))) of
                true ->
                    case (not al_truthy(xa_air_ptw_call_args_ok_p(Pl3, [[var, "a"], [var, "b"], [var, "a"]], St, f64))) of
                        true ->
                            case (not al_truthy(xa_air_ptw_call_args_ok_p(Pl3, [[var, "a"], [var, "b"], [var, "b"]], St, f64))) of
                                true ->
                                    case al_truthy(xa_air_ptw_call_args_ok_p(Pl3, [[var, "iv"], [var, "a"], [var, "uv"]], St, Km3)) of
                                        true ->
                                            case (not al_truthy(xa_air_ptw_call_args_ok_p(Pl3, [[var, "a"], [var, "iv"], [var, "uv"]], St, Km3))) of
                                                true ->
                                                    case al_truthy(xa_air_ptw_call_args_ok_p(Pl3, [[var, "iv"], [var, "a"], [var, "b"]], St, KmDup)) of
                                                        true ->
                                                            (not al_truthy(xa_air_ptw_call_args_ok_p(Pl3, [[var, "iv"], [var, "a"], [var, "a"]], St, KmDup)));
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
    end.

%% Self-test helper verifying root-PTW `cold-ok` `fbox` alignment (rejecting `fbox` after `call ro_id`, accepting clean `fbox`)
%% and `ext-tc` kill-on-return in `xa-air-ptw-root-xfer`.
xa_air_ptw_st_root_fbox_ok_p() ->
    IRo = xa_air_mk_inst([["y", "i64"]], "call", [['imm-sym', "ro_id"], [var, "i"]], nil, nil, nil),
    IAl = xa_air_mk_inst([["p0", "ptr"]], "l.alloc", [['imm-i', 16], ['imm-i', 4312]], nil, nil, nil),
    ISt = xa_air_mk_inst(
        nil,
        "l.store",
        [['imm-type', "f64"], [var, "p0"], ['imm-i', 8], [var, "fv"]],
        nil,
        nil,
        nil
    ),
    ITg = xa_air_mk_inst([["bx", "val"]], "l.tag", [[var, "p0"], ['imm-i', 5]], nil, nil, nil),
    IFb = xa_air_mk_inst(
        [["v1", "val"]],
        "call.rt",
        [['imm-sym', "rt_fbip_f64_vec_set"], [var, "v"], [var, "i"], [var, "bx"]],
        nil,
        nil,
        nil
    ),
    ILf = xa_air_mk_inst(
        [["v2", "val"]],
        "call",
        [['imm-sym', "leaf_f"], [var, "v1"], [var, "i"]],
        nil,
        nil,
        nil
    ),
    IEx = xa_air_mk_inst([["c", "val"]], "call", [['imm-sym', "b_ext"], [var, "v"]], nil, nil, nil),
    IL2 = xa_air_mk_inst(
        [["v3", "val"]],
        "call",
        [['imm-sym', "leaf_f"], [var, "v"], [var, "i"]],
        nil,
        nil,
        nil
    ),
    RecL = al_vec([nil, [[0 | "v"]], nil, f64, nil, nil, nil, nil, nil, nil, nil]),
    Tw = al_put(al_put(#{}, "leaf_f", RecL), "b_ext", RecL),
    Env = [Tw, al_put(#{}, "ro_id", true), al_put(#{}, "leaf_f", f64), al_put(#{}, "b_ext", true)],
    St0 = al_put(#{}, "v", al_cons(f64, "v")),
    Uses = al_put(al_put(#{}, "p0", 2), "bx", 1),
    RNeg = xa_air_ptw_root_xfer(
        al_vec([IRo, IAl, ISt, ITg, IFb, ILf]),
        0,
        6,
        true,
        St0,
        Env,
        Uses,
        #{},
        nil,
        0,
        nil
    ),
    RPos = xa_air_ptw_root_xfer(
        al_vec([IAl, ISt, ITg, IFb, ILf]),
        0,
        5,
        true,
        St0,
        Env,
        Uses,
        #{},
        nil,
        0,
        nil
    ),
    RExt = xa_air_ptw_root_xfer(al_vec([IEx, IL2]), 0, 2, nil, St0, Env, Uses, #{}, nil, 0, nil),
    ((al_len(al_car(RNeg)) =:= 0) andalso
        (al_car(al_cdr(RNeg)) =:= 0) andalso
        (al_len(al_car(RPos)) > 0) andalso
        (al_car(al_cdr(RPos)) =:= 1) andalso
        (al_len(al_car(RExt)) =:= 0) andalso
        (al_car(al_cdr(RExt)) =:= 1)).

%% Construct a prefixed fresh block/SSA name `<pfx><tag>_<sfx>`.
xa_air_ptw_nm_p(Pfx, S, Fs) ->
    (Pfx ++ (S ++ ("_" ++ Fs))).

%% True when operand `op` is a `var` carrying the `"fix"` fact in `valtbl`.
xa_air_ptw_val_fix_p(Op, Valtbl) ->
    case (not (Valtbl =:= nil orelse Valtbl =:= [])) of
        true ->
            case (xa_air_v_op_tag(Op) =:= var) of
                true ->
                    xa_air_opt_licm_tag_p(xa_air_v_val_facts(xa_air_v_op_arg1(Op), Valtbl), "fix");
                false -> nil
            end;
        false -> nil
    end.

%% Match a 4-inst cold `fbox` sequence (`l.alloc 16 4312`, `l.store f64`, `l.tag 5`, `call.rt rt_fbip_f{64,32}_vec_set`)
%% starting at `insts[k]`, verifying local-only uses of `p0` (2) and `bx` (1); returns `(kind v idx fv dst)` or nil.
% -spec xa_air_ptw_match_fbox_at(any(), integer(), integer(), any()) -> any().
xa_air_ptw_match_fbox_at(Insts, K, N, Uses) ->
    case (al_wrap((K + 4)) > N) of
        true -> nil;
        false ->
            I0 = xa_air_v_inst_at(Insts, K),
            I1 = xa_air_v_inst_at(Insts, al_wrap((K + 1))),
            I2 = xa_air_v_inst_at(Insts, al_wrap((K + 2))),
            I3 = xa_air_v_inst_at(Insts, al_wrap((K + 3))),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            A2 = xa_air_inst_args(I2),
            A3 = xa_air_inst_args(I3),
            P0 = xa_air_pwf_dst(I0),
            Bx = xa_air_pwf_dst(I2),
            Dst = xa_air_pwf_dst(I3),
            Rtn = case ((xa_air_pwf_op(I3) =:= "call.rt") andalso
                (xa_list_len(A3) =:= 4) andalso
                (not (Dst =:= nil orelse Dst =:= []))) of
                true -> xa_air_v_callee_name(A3);
                false -> nil
            end,
            Kind = case (Rtn =:= "rt_fbip_f64_vec_set") of
                true -> f64;
                false -> case (Rtn =:= "rt_fbip_f32_vec_set") of
                    true -> f32;
                    false -> nil
                end
            end,
            case ((not (Kind =:= nil orelse Kind =:= [])) andalso
                (not (P0 =:= nil orelse P0 =:= [])) andalso
                (not (Bx =:= nil orelse Bx =:= [])) andalso
                al_null(xa_air_inst_attrs(I0)) andalso
                al_null(xa_air_inst_attrs(I1)) andalso
                al_null(xa_air_inst_attrs(I2)) andalso
                al_null(xa_air_inst_attrs(I3)) andalso
                (xa_air_pwf_op(I0) =:= "l.alloc") andalso
                (A0 =:= [['imm-i', 16], ['imm-i', 4312]]) andalso
                (xa_air_pwf_op(I1) =:= "l.store") andalso
                (xa_list_len(A1) =:= 4) andalso
                (al_nth(0, A1) =:= ['imm-type', "f64"]) andalso
                (xa_air_pwf_var(al_nth(1, A1)) =:= P0) andalso
                (al_nth(2, A1) =:= ['imm-i', 8]) andalso
                (xa_air_pwf_op(I2) =:= "l.tag") andalso
                (xa_list_len(A2) =:= 2) andalso
                (xa_air_pwf_var(al_nth(0, A2)) =:= P0) andalso
                (al_nth(1, A2) =:= ['imm-i', 5]) andalso
                (xa_air_pwf_var(al_nth(3, A3)) =:= Bx) andalso
                (xa_air_ipa_get_cnt(Uses, P0) =:= 2) andalso
                (xa_air_ipa_get_cnt(Uses, Bx) =:= 1)) of
                true -> [Kind, al_nth(1, A3), al_nth(2, A3), al_nth(3, A1), Dst];
                false -> nil
            end
    end.

%% Add a `"fix"` fact to `vt` for every `l.fix.word` result of `insts[i..n)` (a fixnum by construction).
% local
% -spec xa_air_ptw_fixword_vt_insts(any(), integer(), integer(), any()) -> any().
xa_air_ptw_fixword_vt_insts(Insts, I, N, Vt) ->
    case (I >= N) of
        true -> Vt;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            D = xa_air_pwf_dst(Ins),
            E = case (D =:= nil orelse D =:= []) of
                true -> nil;
                false -> maps:get(D, Vt, nil)
            end,
            xa_air_ptw_fixword_vt_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((not (D =:= nil orelse D =:= [])) andalso (xa_air_pwf_op(Ins) =:= "l.fix.word")) of
                    true ->
                        al_put(Vt, D, case (is_list(E) andalso E =/= []) of
                    true -> [al_nth(0, E), al_nth(1, E), al_cons("fix", al_nth(2, E))];
                    false -> [D, "val", ["fix"]]
                end);
                    false -> Vt
                end
            )
    end.

%% Fixnum-augmented value table over `blocks[b..nb)` for cold `rt_fbip_i64_vec_set` expansion.
% -spec xa_air_ptw_fixword_vt(any(), integer(), integer(), any()) -> any().
xa_air_ptw_fixword_vt(Blocks, B, Nb, Vt) ->
    case (B >= Nb) of
        true -> Vt;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_ptw_fixword_vt(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_ptw_fixword_vt_insts(Insts, 0, xa_air_v_ninsts(Insts), Vt)
            )
    end.

%% Match an expandable 1-inst `rt_fbip_*_vec_set` at `insts[k]`: `(tag rk v idx val dst width)` or nil.
% -spec xa_air_ptw_match_fbip1_at(any(), integer(), any()) -> any().
xa_air_ptw_match_fbip1_at(Insts, K, Valtbl) ->
    Ins = xa_air_v_inst_at(Insts, K),
    Args = xa_air_inst_args(Ins),
    Dst = xa_air_pwf_dst(Ins),
    Rtn = case ((xa_air_pwf_op(Ins) =:= "call.rt") andalso
        al_null(xa_air_inst_attrs(Ins)) andalso
        (xa_list_len(Args) =:= 4) andalso
        (not (Dst =:= nil orelse Dst =:= []))) of
        true -> xa_air_v_callee_name(Args);
        false -> nil
    end,
    case (Rtn =:= nil orelse Rtn =:= []) of
        true -> nil;
        false -> case (Rtn =:= "rt_fbip_i32_vec_set") of
            true -> [i32, i32, al_nth(1, Args), al_nth(2, Args), al_nth(3, Args), Dst, 0];
            false -> case (Rtn =:= "rt_fbip_u8_vec_set") of
                true -> [u8, u8, al_nth(1, Args), al_nth(2, Args), al_nth(3, Args), Dst, 0];
                false -> case ((Rtn =:= "rt_fbip_i64_vec_set") andalso
                    al_truthy(xa_air_ptw_val_fix_p(al_nth(3, Args), Valtbl))) of
                    true -> [i64, i64, al_nth(1, Args), al_nth(2, Args), al_nth(3, Args), Dst, 0];
                    false -> case (Rtn =:= "rt_fbip_u8_vec_set_u16") of
                        true -> [u8w, u8, al_nth(1, Args), al_nth(2, Args), al_nth(3, Args), Dst, 2];
                        false -> case (Rtn =:= "rt_fbip_u8_vec_set_u32") of
                            true -> [u8w, u8, al_nth(1, Args), al_nth(2, Args), al_nth(3, Args), Dst, 4];
                            false -> case (Rtn =:= "rt_fbip_u8_vec_set_u56") of
                                true -> [u8w, u8, al_nth(1, Args), al_nth(2, Args), al_nth(3, Args), Dst, 7];
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Match any expandable cold FBIP setter at `insts[k]` whose container is proven of matching kind in `b-st`.
%% Returns `(tag step rk v idx val-or-fv dst width)` or nil.
% -spec xa_air_ptw_match_cold_at(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ptw_match_cold_at(Insts, K, N, BSt, Uses, Valtbl) ->
    Fb = xa_air_ptw_match_fbox_at(Insts, K, N, Uses),
    case (not (Fb =:= nil orelse Fb =:= [])) of
        true ->
            Vnm = xa_air_pwf_var(al_nth(1, Fb)),
            case ((not (Vnm =:= nil orelse Vnm =:= [])) andalso
                (xa_air_ptw_vk(maps:get(Vnm, BSt, nil)) =:= al_nth(0, Fb))) of
                true -> [fbox, 4, al_nth(0, Fb), al_nth(1, Fb), al_nth(2, Fb), al_nth(3, Fb), al_nth(4, Fb), 0];
                false -> nil
            end;
        false ->
            F1 = xa_air_ptw_match_fbip1_at(Insts, K, Valtbl),
            case (F1 =:= nil orelse F1 =:= []) of
                true -> nil;
                false ->
                    Vnm_1 = xa_air_pwf_var(al_nth(2, F1)),
                    case ((not (Vnm_1 =:= nil orelse Vnm_1 =:= [])) andalso
                        (xa_air_ptw_vk(maps:get(Vnm_1, BSt, nil)) =:= al_nth(1, F1))) of
                        true ->
                            [
                                al_nth(0, F1),
                                1,
                                al_nth(1, F1),
                                al_nth(2, F1),
                                al_nth(3, F1),
                                al_nth(4, F1),
                                al_nth(5, F1),
                                al_nth(6, F1)
                            ];
                        false -> nil
                    end
            end
    end.

%% Emit prefixed `u8` word-store instructions for `width` in `{2, 4, 7}`.
% local
xa_air_ptw_u8w_st_p(Width, VOp, VBi, VIv, Pfx, Fs) ->
    T1 = xa_air_ptw_nm_p(Pfx, "wt1", Fs),
    S1 = xa_air_ptw_nm_p(Pfx, "ws1", Fs),
    T2 = xa_air_ptw_nm_p(Pfx, "wt2", Fs),
    S2 = xa_air_ptw_nm_p(Pfx, "ws2", Fs),
    T3 = xa_air_ptw_nm_p(Pfx, "wt3", Fs),
    case (Width =:= 2) of
        true -> [
            xa_air_mk_inst([[T1, "i16"]], "l.trunc", [['imm-type', "i16"], [var, VIv]], nil, nil, nil),
            xa_air_mk_inst(
                nil,
                "l.storex",
                [['imm-type', "i16"], VOp, [var, VBi], ['imm-i', 1], ['imm-i', 11], [var, T1]],
                nil,
                nil,
                nil
            )
        ];
        false -> case (Width =:= 4) of
            true -> [
                xa_air_mk_inst([[T1, "i32"]], "l.trunc", [['imm-type', "i32"], [var, VIv]], nil, nil, nil),
                xa_air_mk_inst(
                    nil,
                    "l.storex",
                    [['imm-type', "i32"], VOp, [var, VBi], ['imm-i', 1], ['imm-i', 11], [var, T1]],
                    nil,
                    nil,
                    nil
                )
            ];
            false -> [
                xa_air_mk_inst([[T1, "i32"]], "l.trunc", [['imm-type', "i32"], [var, VIv]], nil, nil, nil),
                xa_air_mk_inst(
                    nil,
                    "l.storex",
                    [['imm-type', "i32"], VOp, [var, VBi], ['imm-i', 1], ['imm-i', 11], [var, T1]],
                    nil,
                    nil,
                    nil
                ),
                xa_air_mk_inst([[S1, "i64"]], "l.shr", [[var, VIv], ['imm-i', 32]], nil, nil, nil),
                xa_air_mk_inst([[T2, "i16"]], "l.trunc", [['imm-type', "i16"], [var, S1]], nil, nil, nil),
                xa_air_mk_inst(
                    nil,
                    "l.storex",
                    [['imm-type', "i16"], VOp, [var, VBi], ['imm-i', 1], ['imm-i', 15], [var, T2]],
                    nil,
                    nil,
                    nil
                ),
                xa_air_mk_inst([[S2, "i64"]], "l.shr", [[var, VIv], ['imm-i', 48]], nil, nil, nil),
                xa_air_mk_inst([[T3, "i8"]], "l.trunc", [['imm-type', "i8"], [var, S2]], nil, nil, nil),
                xa_air_mk_inst(
                    nil,
                    "l.storex",
                    [['imm-type', "i8"], VOp, [var, VBi], ['imm-i', 1], ['imm-i', 17], [var, T3]],
                    nil,
                    nil,
                    nil
                )
            ]
        end
    end.

%% Build zero-alloc `nogc` index-check + negative-wrap prefix `(b0 b1 b2 b2b b-oob)` jumping to `b-ok(bi)` or `b-oob`.
% local
xa_air_ptw_exp_idx_blks(Enm, Bid, VOp, IdxOp, BOk, Pfx, Fs) ->
    BIdx = xa_air_ptw_nm_p(Pfx, "idx", Fs),
    BNeg = xa_air_ptw_nm_p(Pfx, "neg", Fs),
    BNg2 = xa_air_ptw_nm_p(Pfx, "ng2", Fs),
    BOob = xa_air_ptw_nm_p(Pfx, "oob", Fs),
    VWi = xa_air_ptw_nm_p(Pfx, "wi", Fs),
    VItg = xa_air_ptw_nm_p(Pfx, "itg", Fs),
    VIok = xa_air_ptw_nm_p(Pfx, "iok", Fs),
    VI = xa_air_ptw_nm_p(Pfx, "i", Fs),
    VN = xa_air_ptw_nm_p(Pfx, "n", Fs),
    VIc = xa_air_ptw_nm_p(Pfx, "ic", Fs),
    VLt0 = xa_air_ptw_nm_p(Pfx, "lt0", Fs),
    VI2 = xa_air_ptw_nm_p(Pfx, "i2", Fs),
    VU2 = xa_air_ptw_nm_p(Pfx, "u2", Fs),
    B0 = xa_air_mk_blk(
        Bid,
        Enm,
        nil,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst([[VWi, "i64"]], "l.val.bits", [IdxOp], nil, nil, nil),
                xa_air_mk_inst([[VItg, "i64"]], "l.and", [[var, VWi], ['imm-i', 7]], nil, nil, nil),
                xa_air_mk_inst([[VIok, "b1"]], "l.eq", [[var, VItg], ['imm-i', 0]], nil, nil, nil)
            ]
        ),
        xa_air_mk_term("br", [[var, VIok], ['blk-ref', BIdx, nil], ['blk-ref', BOob, nil]], nil, nil),
        ["cold"]
    ),
    B1 = xa_air_mk_blk(
        0,
        BIdx,
        nil,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst([[VI, "i64"]], "l.sar", [[var, VWi], ['imm-i', 3]], nil, nil, nil),
                xa_air_mk_inst([[VN, "i64"]], "l.load", [['imm-type', "i64"], VOp, ['imm-i', 3]], nil, nil, nil),
                xa_air_mk_inst([[VIc, "b1"]], "l.ult", [[var, VI], [var, VN]], nil, nil, nil)
            ]
        ),
        xa_air_mk_term("br", [[var, VIc], ['blk-ref', BOk, [[var, VI]]], ['blk-ref', BNeg, nil]], nil, nil),
        ["cold"]
    ),
    B2 = xa_air_mk_blk(
        0,
        BNeg,
        nil,
        xa_air_list_to_vec([xa_air_mk_inst([[VLt0, "b1"]], "l.lt", [[var, VI], ['imm-i', 0]], nil, nil, nil)]),
        xa_air_mk_term("br", [[var, VLt0], ['blk-ref', BNg2, nil], ['blk-ref', BOob, nil]], nil, nil),
        ["cold"]
    ),
    B2b = xa_air_mk_blk(
        0,
        BNg2,
        nil,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst([[VI2, "i64"]], "l.add", [[var, VI], [var, VN]], nil, nil, nil),
                xa_air_mk_inst([[VU2, "b1"]], "l.ult", [[var, VI2], [var, VN]], nil, nil, nil)
            ]
        ),
        xa_air_mk_term("br", [[var, VU2], ['blk-ref', BOk, [[var, VI2]]], ['blk-ref', BOob, nil]], nil, nil),
        ["cold"]
    ),
    BOb = xa_air_mk_blk(
        0,
        BOob,
        nil,
        xa_air_list_to_vec(nil),
        xa_air_mk_term("trap", [['imm-sym', "bounds"]], nil, nil),
        ["cold"]
    ),
    [B0, B1, B2, B2b, BOb].

%% Build zero-alloc `nogc` blocks for an `i32`/`u8`/`i64` cold FBIP match `m`, jumping to `(blk-ref jbn jargs)`.
% local
xa_air_ptw_exp_int_blks(M, Enm, Bid, Pfx, Fs, Jbn, Jargs) ->
    Tag = al_nth(0, M),
    VOp = al_nth(3, M),
    IdxOp = al_nth(4, M),
    ValOp = al_nth(5, M),
    IsI32 = (Tag =:= i32),
    IsI64 = (Tag =:= i64),
    BCv = xa_air_ptw_nm_p(Pfx, "cv", Fs),
    BNv = xa_air_ptw_nm_p(Pfx, "nv", Fs),
    BRg = xa_air_ptw_nm_p(Pfx, "rg", Fs),
    BSt = xa_air_ptw_nm_p(Pfx, "st", Fs),
    BTi = xa_air_ptw_nm_p(Pfx, "ti", Fs),
    BRng = xa_air_ptw_nm_p(Pfx, "rng", Fs),
    VBi = xa_air_ptw_nm_p(Pfx, "bi", Fs),
    VWv = xa_air_ptw_nm_p(Pfx, "wv", Fs),
    VVtg = xa_air_ptw_nm_p(Pfx, "vtg", Fs),
    VVok = xa_air_ptw_nm_p(Pfx, "vok", Fs),
    VBig = xa_air_ptw_nm_p(Pfx, "big", Fs),
    VIv = xa_air_ptw_nm_p(Pfx, "iv", Fs),
    VTr = xa_air_ptw_nm_p(Pfx, "tr", Fs),
    VSx = xa_air_ptw_nm_p(Pfx, "sx", Fs),
    VRok = xa_air_ptw_nm_p(Pfx, "rok", Fs),
    Ib = xa_air_ptw_exp_idx_blks(Enm, Bid, VOp, IdxOp, BCv, Pfx, Fs),
    B3 = xa_air_mk_blk(
        0,
        BCv,
        [[VBi, "i64", nil]],
        xa_air_list_to_vec(
            [
                xa_air_mk_inst([[VWv, "i64"]], "l.val.bits", [ValOp], nil, nil, nil),
                xa_air_mk_inst([[VVtg, "i64"]], "l.and", [[var, VWv], ['imm-i', 7]], nil, nil, nil),
                xa_air_mk_inst([[VVok, "b1"]], "l.eq", [[var, VVtg], ['imm-i', 0]], nil, nil, nil)
            ]
        ),
        xa_air_mk_term(
            "br",
            [
                [var, VVok],
                [
                    'blk-ref',
                    case al_truthy(IsI64) of
                        true -> BSt;
                        false -> BRg
                    end,
                    nil
                ],
                [
                    'blk-ref',
                    case al_truthy(IsI64) of
                        true -> BTi;
                        false -> BNv
                    end,
                    nil
                ]
            ],
            nil,
            nil
        ),
        ["cold"]
    ),
    B6 = xa_air_mk_blk(
        0,
        BSt,
        nil,
        xa_air_list_to_vec(
            case al_truthy(IsI64) of
                true -> [
                    xa_air_mk_inst([[VIv, "i64"]], "l.sar", [[var, VWv], ['imm-i', 3]], nil, nil, nil),
                    xa_air_mk_inst(
                        nil,
                        "l.storex",
                        [['imm-type', "i64"], VOp, [var, VBi], ['imm-i', 8], ['imm-i', 11], [var, VIv]],
                        nil,
                        nil,
                        nil
                    )
                ];
                false -> case al_truthy(IsI32) of
                    true -> [
                        xa_air_mk_inst(
                            nil,
                            "l.storex",
                            [['imm-type', "i32"], VOp, [var, VBi], ['imm-i', 4], ['imm-i', 11], [var, VTr]],
                            nil,
                            nil,
                            nil
                        )
                    ];
                    false -> [
                        xa_air_mk_inst([[VTr, "i8"]], "l.trunc", [['imm-type', "i8"], [var, VIv]], nil, nil, nil),
                        xa_air_mk_inst(
                            nil,
                            "l.storex",
                            [['imm-type', "i8"], VOp, [var, VBi], ['imm-i', 1], ['imm-i', 11], [var, VTr]],
                            nil,
                            nil,
                            nil
                        )
                    ]
                end
            end
        ),
        xa_air_mk_term("jump", [['blk-ref', Jbn, Jargs]], nil, nil),
        ["cold"]
    ),
    B8 = xa_air_mk_blk(
        0,
        BTi,
        nil,
        xa_air_list_to_vec(nil),
        xa_air_mk_term("trap", [['imm-sym', "int"]], nil, nil),
        ["cold"]
    ),
    case al_truthy(IsI64) of
        true -> al_cons(al_car(Ib), xa_append_fast(al_cdr(Ib), [B3, B6, B8]));
        false ->
            B4 = xa_air_mk_blk(
                0,
                BNv,
                nil,
                xa_air_list_to_vec([xa_air_mk_inst([[VBig, "b1"]], "l.eq", [[var, VVtg], ['imm-i', 6]], nil, nil, nil)]),
                xa_air_mk_term("br", [[var, VBig], ['blk-ref', BRng, nil], ['blk-ref', BTi, nil]], nil, nil),
                ["cold"]
            ),
            B5 = xa_air_mk_blk(
                0,
                BRg,
                nil,
                xa_air_list_to_vec(
                    case al_truthy(IsI32) of
                        true ->
                            [
                                xa_air_mk_inst([[VIv, "i64"]], "l.sar", [[var, VWv], ['imm-i', 3]], nil, nil, nil),
                                xa_air_mk_inst([[VTr, "i32"]], "l.trunc", [['imm-type', "i32"], [var, VIv]], nil, nil, nil),
                                xa_air_mk_inst([[VSx, "i64"]], "l.sext", [['imm-type', "i64"], [var, VTr]], nil, nil, nil),
                                xa_air_mk_inst([[VRok, "b1"]], "l.eq", [[var, VSx], [var, VIv]], nil, nil, nil)
                            ];
                        false ->
                            [
                                xa_air_mk_inst([[VIv, "i64"]], "l.sar", [[var, VWv], ['imm-i', 3]], nil, nil, nil),
                                xa_air_mk_inst([[VRok, "b1"]], "l.ule", [[var, VIv], ['imm-i', 255]], nil, nil, nil)
                            ]
                    end
                ),
                xa_air_mk_term("br", [[var, VRok], ['blk-ref', BSt, nil], ['blk-ref', BRng, nil]], nil, nil),
                ["cold"]
            ),
            B9 = xa_air_mk_blk(
                0,
                BRng,
                nil,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst(
                            nil,
                            "call.rt",
                            [
                                [
                                    'imm-sym',
                                    case al_truthy(IsI32) of
                                        true -> "rt_err_i32_rng";
                                        false -> "rt_err_u8_rng"
                                    end
                                ]
                            ],
                            nil,
                            nil,
                            nil
                        )
                    ]
                ),
                xa_air_mk_term("unreachable", nil, nil, nil),
                ["cold"]
            ),
            al_cons(al_car(Ib), xa_append_fast(al_cdr(Ib), [B3, B4, B5, B6, B8, B9]))
    end.

%% Build zero-alloc `nogc` blocks for an `fbox` or `u8w` cold FBIP match `m`, jumping to `(blk-ref jbn jargs)`.
% local
xa_air_ptw_exp_other_blks(M, Enm, Bid, Pfx, Fs, Jbn, Jargs) ->
    Tag = al_nth(0, M),
    Rk = al_nth(2, M),
    VOp = al_nth(3, M),
    IdxOp = al_nth(4, M),
    ValOp = al_nth(5, M),
    W = al_nth(7, M),
    case (Tag =:= fbox) of
        true ->
            BSt = xa_air_ptw_nm_p(Pfx, "fst", Fs),
            VBi = xa_air_ptw_nm_p(Pfx, "fbi", Fs),
            VF32 = xa_air_ptw_nm_p(Pfx, "ff32", Fs),
            Ib = xa_air_ptw_exp_idx_blks(Enm, Bid, VOp, IdxOp, BSt, Pfx, Fs),
            Bst = xa_air_mk_blk(
                0,
                BSt,
                [[VBi, "i64", nil]],
                xa_air_list_to_vec(
                    case (Rk =:= f64) of
                        true ->
                            [
                                xa_air_mk_inst(
                                    nil,
                                    "l.storex",
                                    [['imm-type', "f64"], VOp, [var, VBi], ['imm-i', 8], ['imm-i', 11], ValOp],
                                    nil,
                                    nil,
                                    nil
                                )
                            ];
                        false ->
                            [
                                xa_air_mk_inst([[VF32, "f32"]], "l.cvt.f32.f64", [ValOp], nil, nil, nil),
                                xa_air_mk_inst(
                                    nil,
                                    "l.storex",
                                    [['imm-type', "f32"], VOp, [var, VBi], ['imm-i', 4], ['imm-i', 11], [var, VF32]],
                                    nil,
                                    nil,
                                    nil
                                )
                            ]
                    end
                ),
                xa_air_mk_term("jump", [['blk-ref', Jbn, Jargs]], nil, nil),
                ["cold"]
            ),
            al_cons(al_car(Ib), xa_append_fast(al_cdr(Ib), [Bst]));
        false ->
            BI1 = xa_air_ptw_nm_p(Pfx, "wi1", Fs),
            BI2 = xa_air_ptw_nm_p(Pfx, "wi2", Fs),
            BCv = xa_air_ptw_nm_p(Pfx, "wcv", Fs),
            BSt_1 = xa_air_ptw_nm_p(Pfx, "wst", Fs),
            BOob = xa_air_ptw_nm_p(Pfx, "woob", Fs),
            BTi = xa_air_ptw_nm_p(Pfx, "wti", Fs),
            VWi = xa_air_ptw_nm_p(Pfx, "wwi", Fs),
            VItg = xa_air_ptw_nm_p(Pfx, "wit", Fs),
            VIok = xa_air_ptw_nm_p(Pfx, "wik", Fs),
            VI = xa_air_ptw_nm_p(Pfx, "wi", Fs),
            VN = xa_air_ptw_nm_p(Pfx, "wn", Fs),
            VOkn = xa_air_ptw_nm_p(Pfx, "won", Fs),
            VLim = xa_air_ptw_nm_p(Pfx, "wlm", Fs),
            VIc = xa_air_ptw_nm_p(Pfx, "wic", Fs),
            VWv = xa_air_ptw_nm_p(Pfx, "wwv", Fs),
            VVtg = xa_air_ptw_nm_p(Pfx, "wvt", Fs),
            VVok = xa_air_ptw_nm_p(Pfx, "wvk", Fs),
            VIv = xa_air_ptw_nm_p(Pfx, "wiv", Fs),
            B0 = xa_air_mk_blk(
                Bid,
                Enm,
                nil,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[VWi, "i64"]], "l.val.bits", [IdxOp], nil, nil, nil),
                        xa_air_mk_inst([[VItg, "i64"]], "l.and", [[var, VWi], ['imm-i', 7]], nil, nil, nil),
                        xa_air_mk_inst([[VIok, "b1"]], "l.eq", [[var, VItg], ['imm-i', 0]], nil, nil, nil)
                    ]
                ),
                xa_air_mk_term("br", [[var, VIok], ['blk-ref', BI1, nil], ['blk-ref', BOob, nil]], nil, nil),
                ["cold"]
            ),
            B1 = xa_air_mk_blk(
                0,
                BI1,
                nil,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[VI, "i64"]], "l.sar", [[var, VWi], ['imm-i', 3]], nil, nil, nil),
                        xa_air_mk_inst([[VN, "i64"]], "l.load", [['imm-type', "i64"], VOp, ['imm-i', 3]], nil, nil, nil),
                        xa_air_mk_inst([[VOkn, "b1"]], "l.ule", [['imm-i', al_wrap((W - 1))], [var, VN]], nil, nil, nil)
                    ]
                ),
                xa_air_mk_term("br", [[var, VOkn], ['blk-ref', BI2, nil], ['blk-ref', BOob, nil]], nil, nil),
                ["cold"]
            ),
            B2 = xa_air_mk_blk(
                0,
                BI2,
                nil,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[VLim, "i64"]], "l.sub", [[var, VN], ['imm-i', al_wrap((W - 1))]], nil, nil, nil),
                        xa_air_mk_inst([[VIc, "b1"]], "l.ult", [[var, VI], [var, VLim]], nil, nil, nil)
                    ]
                ),
                xa_air_mk_term("br", [[var, VIc], ['blk-ref', BCv, nil], ['blk-ref', BOob, nil]], nil, nil),
                ["cold"]
            ),
            B3 = xa_air_mk_blk(
                0,
                BCv,
                nil,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[VWv, "i64"]], "l.val.bits", [ValOp], nil, nil, nil),
                        xa_air_mk_inst([[VVtg, "i64"]], "l.and", [[var, VWv], ['imm-i', 7]], nil, nil, nil),
                        xa_air_mk_inst([[VVok, "b1"]], "l.eq", [[var, VVtg], ['imm-i', 0]], nil, nil, nil)
                    ]
                ),
                xa_air_mk_term("br", [[var, VVok], ['blk-ref', BSt_1, nil], ['blk-ref', BTi, nil]], nil, nil),
                ["cold"]
            ),
            B4 = xa_air_mk_blk(
                0,
                BSt_1,
                nil,
                xa_air_list_to_vec(al_cons(xa_air_mk_inst([[VIv, "i64"]], "l.sar", [[var, VWv], ['imm-i', 3]], nil, nil, nil), xa_air_ptw_u8w_st_p(W, VOp, VI, VIv, Pfx, Fs))),
                xa_air_mk_term("jump", [['blk-ref', Jbn, Jargs]], nil, nil),
                ["cold"]
            ),
            B5 = xa_air_mk_blk(
                0,
                BOob,
                nil,
                xa_air_list_to_vec(nil),
                xa_air_mk_term("trap", [['imm-sym', "bounds"]], nil, nil),
                ["cold"]
            ),
            B6 = xa_air_mk_blk(
                0,
                BTi,
                nil,
                xa_air_list_to_vec(nil),
                xa_air_mk_term("trap", [['imm-sym', "int"]], nil, nil),
                ["cold"]
            ),
            [B0 | [B1, B2, B3, B4, B5, B6]]
    end.

%% Dispatch cold expansion block construction for any match `m` from `xa-air-ptw-match-cold-at`.
% local
xa_air_ptw_build_exp_blks(M, Enm, Bid, Pfx, Fs, Jbn, Jargs) ->
    Tag = al_nth(0, M),
    case ((Tag =:= i32) orelse (Tag =:= u8) orelse (Tag =:= i64)) of
        true -> xa_air_ptw_exp_int_blks(M, Enm, Bid, Pfx, Fs, Jbn, Jargs);
        false -> xa_air_ptw_exp_other_blks(M, Enm, Bid, Pfx, Fs, Jbn, Jargs)
    end.

%% Step proven-writable state `st` across one non-matched prefix instruction `ins` inside a cold block (kills on unsafe ops).
% local
xa_air_ptw_cold_step_st(Ins, St) ->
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
        case (Dst =:= nil orelse Dst =:= []) of
            true -> St;
            false -> case (Vk =:= nil orelse Vk =:= []) of
                true -> xa_air_pwf_kill(St, Dst);
                false -> al_put(St, Dst, Vk)
            end
        end;
        false -> case ((Op =:= "l.select") andalso
            (xa_list_len(Args) =:= 3) andalso
            (not (Dst =:= nil orelse Dst =:= []))) of
            true -> Va = xa_air_pwf_var(al_nth(1, Args)),
            Vb = xa_air_pwf_var(al_nth(2, Args)),
            Mv = case ((Va =:= nil orelse Va =:= []) orelse (Vb =:= nil orelse Vb =:= [])) of
                true -> nil;
                false -> xa_air_ptw_meet_val(maps:get(Va, St, nil), maps:get(Vb, St, nil))
            end,
            case (Mv =:= nil orelse Mv =:= []) of
                true -> xa_air_pwf_kill(St, Dst);
                false -> al_put(St, Dst, Mv)
            end;
            false -> case (al_truthy(xa_air_pwf_safe_inst_p(Ins)) orelse
                al_truthy(xa_air_ptw_ovf_alu_p(Op)) orelse
                ((Op =:= "call.rt") andalso
                    (al_truthy(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(Args))) orelse
                        al_truthy(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(Args)))))) of
                true -> xa_air_ptw_kill_dsts(xa_air_inst_dsts(Ins), St);
                false -> #{}
            end
        end
    end.

%% Collect instruction slice `insts[i..n)` into a list.
% local
% -spec xa_air_ptw_inst_slice(any(), integer(), integer(), any()) -> any().
xa_air_ptw_inst_slice(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_air_ptw_inst_slice(Insts, al_wrap((I + 1)), N, al_cons(xa_air_v_inst_at(Insts, I), Acc))
    end.

%% Find the first expandable cold FBIP setter in `insts[k..n)`: returns `(k m st-at-k)` or nil.
% local
% -spec xa_air_ptw_find_cold_split(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ptw_find_cold_split(Insts, K, N, St, Uses, Valtbl) ->
    case ((K >= N) orelse (al_len(St) =:= 0)) of
        true -> nil;
        false ->
            M = xa_air_ptw_match_cold_at(Insts, K, N, St, Uses, Valtbl),
            case (not (M =:= nil orelse M =:= [])) of
                true -> [K, M, St];
                false ->
                    xa_air_ptw_find_cold_split(
                        Insts,
                        al_wrap((K + 1)),
                        N,
                        xa_air_ptw_cold_step_st(xa_air_v_inst_at(Insts, K), St),
                        Uses,
                        Valtbl
                    )
            end
    end.

%% Strictly tail-recursive cold-block split loop accumulating `(head . extras)` in reverse into `acc`.
% local
% -spec xa_air_ptw_split_cold_loop(any(), integer(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ptw_split_cold_loop(Blk, B, BSt, Uses, Valtbl, Pfx, Step, Acc) ->
    case ((Step >= 64) orelse
        (BSt =:= nil orelse BSt =:= []) orelse
        (al_len(BSt) =:= 0) orelse
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold"))) orelse
        (not al_null(xa_air_blk_params(Blk)))) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> nil;
                false ->
                    Rs = lists:reverse(al_cons(Blk, Acc)),
                    al_cons(al_car(Rs), al_cdr(Rs))
            end;
        false ->
            Insts = xa_air_blk_insts(Blk),
            N = xa_air_v_ninsts(Insts),
            Hit = xa_air_ptw_find_cold_split(Insts, 0, N, BSt, Uses, Valtbl),
            case (Hit =:= nil orelse Hit =:= []) of
                true ->
                    case (Acc =:= nil orelse Acc =:= []) of
                        true -> nil;
                        false ->
                            Rs_1 = lists:reverse(al_cons(Blk, Acc)),
                            al_cons(al_car(Rs_1), al_cdr(Rs_1))
                    end;
                false ->
                    K = al_nth(0, Hit),
                    M = al_nth(1, Hit),
                    St = al_nth(2, Hit),
                    Slen = al_nth(1, M),
                    VOp = al_nth(3, M),
                    Dst = al_nth(6, M),
                    Term = xa_air_blk_term(Blk),
                    Targs = case (Term =:= nil orelse Term =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Term)
                    end,
                    Fs = case (Step =:= 0) of
                        true -> al_str(B);
                        false -> (al_str(B) ++ ("_" ++ al_str(Step)))
                    end,
                    SoleJump = ((K =:= 0) andalso
                        (Slen =:= N) andalso
                        (not (Term =:= nil orelse Term =:= [])) andalso
                        (al_str(xa_air_term_op(Term)) =:= "jump") andalso
                        (is_list(Targs) andalso Targs =/= []) andalso
                        al_null(al_cdr(Targs)) andalso
                        (xa_air_v_op_tag(al_car(Targs)) =:= 'blk-ref') andalso
                        (xa_air_ipa_get_cnt(Uses, Dst) =:= xa_air_ptw_count_var_ops(xa_air_v_op_arg2(al_car(Targs)), Dst, 0))),
                    case al_truthy(SoleJump) of
                        true ->
                            Jbn = xa_air_v_op_arg1(al_car(Targs)),
                            Jargs = xa_air_opt_subst_ops(xa_air_v_op_arg2(al_car(Targs)), al_put(#{}, Dst, VOp), nil),
                            Er = xa_air_ptw_build_exp_blks(
                                M,
                                xa_air_blk_name(Blk),
                                case (Acc =:= nil orelse Acc =:= []) of
                                    true -> B;
                                    false -> 0
                                end,
                                Pfx,
                                Fs,
                                Jbn,
                                Jargs
                            ),
                            case (Acc =:= nil orelse Acc =:= []) of
                                true -> Er;
                                false ->
                                    Rs_2 = xa_append_fast(lists:reverse(Acc), al_cons(al_car(Er), al_cdr(Er))),
                                    al_cons(al_car(Rs_2), al_cdr(Rs_2))
                            end;
                        false ->
                            CtNm = xa_air_ptw_nm_p(Pfx, "ct", Fs),
                            CopyI = xa_air_mk_inst(
                                [[Dst, "val"]],
                                "h.refine",
                                [VOp, ['imm-fact', ["kind", xa_air_ptw_kind_str(al_nth(2, M))]]],
                                nil,
                                nil,
                                nil
                            ),
                            CtIns = xa_air_list_to_vec(al_cons(CopyI, xa_air_ptw_inst_slice(Insts, al_wrap((K + Slen)), N, nil))),
                            CtBlk = xa_air_mk_blk(0, CtNm, nil, CtIns, Term, ["cold"]),
                            Vnm = xa_air_pwf_var(VOp),
                            St1 = al_put(St, Dst, maps:get(Vnm, St, nil)),
                            case (K =:= 0) of
                                true ->
                                    Er_1 = xa_air_ptw_build_exp_blks(
                                        M,
                                        xa_air_blk_name(Blk),
                                        case (Acc =:= nil orelse Acc =:= []) of
                                            true -> B;
                                            false -> 0
                                        end,
                                        Pfx,
                                        Fs,
                                        CtNm,
                                        nil
                                    ),
                                    xa_air_ptw_split_cold_loop(
                                        CtBlk,
                                        B,
                                        St1,
                                        Uses,
                                        Valtbl,
                                        Pfx,
                                        al_wrap((Step + 1)),
                                        xa_rev_prepend(al_cons(al_car(Er_1), al_cdr(Er_1)), Acc)
                                    );
                                false ->
                                    EnNm = xa_air_ptw_nm_p(Pfx, "en", Fs),
                                    HdBlk = xa_air_mk_blk(
                                        case (Acc =:= nil orelse Acc =:= []) of
                                            true -> B;
                                            false -> 0
                                        end,
                                        xa_air_blk_name(Blk),
                                        nil,
                                        xa_air_list_to_vec(xa_air_ptw_inst_slice(Insts, 0, K, nil)),
                                        xa_air_mk_term("jump", [['blk-ref', EnNm, nil]], nil, nil),
                                        xa_air_blk_attrs(Blk)
                                    ),
                                    Er_2 = xa_air_ptw_build_exp_blks(M, EnNm, 0, Pfx, Fs, CtNm, nil),
                                    xa_air_ptw_split_cold_loop(
                                        CtBlk,
                                        B,
                                        St1,
                                        Uses,
                                        Valtbl,
                                        Pfx,
                                        al_wrap((Step + 1)),
                                        xa_rev_prepend([HdBlk | al_cons(al_car(Er_2), al_cdr(Er_2))], Acc)
                                    )
                            end
                    end
            end
    end.

%% Generalized cold FBIP block splitter/expander: handles 1-inst, 4-inst fbox, prefix-sunk, and cfg-dce-merged
%% cold blocks (up to 16 splits/block), returning `(head-blk . extra-blks)` or nil when no expansion applies.
% -spec xa_air_ptw_split_cold_blk(any(), integer(), any(), any(), any(), any(), integer()) -> any().
xa_air_ptw_split_cold_blk(Blk, B, BSt, Uses, Valtbl, Pfx, Step) ->
    xa_air_ptw_split_cold_loop(Blk, B, BSt, Uses, Valtbl, Pfx, Step, nil).

%% Expand all proven cold FBIP blocks across `blocks[b..nb)` using `xa-air-ptw-split-cold-blk`.
% -spec xa_air_ptw_inline_cold_blks_ex(any(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ptw_inline_cold_blks_ex(Blocks, B, Nb, NameSt, Uses, Valtbl, Pfx, Acc, Extra) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(xa_append_fast(lists:reverse(Acc), Extra));
        false ->
            Blk = al_at(Blocks, B),
            BSt = maps:get(xa_air_blk_name(Blk), NameSt, nil),
            Er = xa_air_ptw_split_cold_blk(Blk, B, BSt, Uses, Valtbl, Pfx, 0),
            case (Er =:= nil orelse Er =:= []) of
                true ->
                    xa_air_ptw_inline_cold_blks_ex(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        NameSt,
                        Uses,
                        Valtbl,
                        Pfx,
                        al_cons(Blk, Acc),
                        Extra
                    );
                false ->
                    xa_air_ptw_inline_cold_blks_ex(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        NameSt,
                        Uses,
                        Valtbl,
                        Pfx,
                        al_cons(al_car(Er), Acc),
                        xa_append_fast(Extra, al_cdr(Er))
                    )
            end
    end.

%% Compute block-name -> entry-state map from converged `exits`, `preds`, `est`, and `deadf`.
% -spec xa_air_ptw_name_entries(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_ptw_name_entries(Blocks, I, Nb, Preds, Exits, Est, Deadf, Acc) ->
    case (I >= Nb) of
        true -> Acc;
        false ->
            case maps:is_key(I, Deadf) of
                true -> xa_air_ptw_name_entries(Blocks, al_wrap((I + 1)), Nb, Preds, Exits, Est, Deadf, Acc);
                false ->
                    Blk = al_at(Blocks, I),
                    Es = maps:get(I, Preds, nil),
                    Bps = xa_air_blk_params(Blk),
                    St0 = case ((I =:= 0) andalso (Es =:= nil orelse Es =:= [])) of
                        true -> Est;
                        false -> case (I =:= 0) of
                            true -> al_cdr(xa_air_ptw_join_edges(Es, Exits, Bps, Est, #{}, nil, true, Deadf));
                            false -> Jr = xa_air_ptw_join_edges(Es, Exits, Bps, #{}, #{}, true, true, Deadf),
                            xa_air_r2m_merge_map(maps:keys(al_cdr(Jr)), al_cdr(Jr), xa_air_ptw_kill_params(Bps, al_car(Jr)))
                        end
                    end,
                    xa_air_ptw_name_entries(
                        Blocks,
                        al_wrap((I + 1)),
                        Nb,
                        Preds,
                        Exits,
                        Est,
                        Deadf,
                        case (al_len(St0) > 0) of
                            true -> al_put(Acc, xa_air_blk_name(Blk), St0);
                            false -> Acc
                        end
                    )
            end
    end.

%% Scan one reachable body block `insts[i..n)` for `lv-wdisp` safety, allowing expandable cold FBIP setters.
% local
% -spec xa_air_opt_loop_wf_scan_insts(any(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_loop_wf_scan_insts(Insts, I, N, ColdP, Uses, Valtbl, ExpCalls, ExpReqs, HasExp) ->
    case (I >= N) of
        true -> [true, ExpCalls, ExpReqs, HasExp];
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_pwf_op(Ins),
            Args = xa_air_inst_args(Ins),
            case al_truthy(xa_air_pwf_safe_inst_p(Ins)) of
                true -> xa_air_opt_loop_wf_scan_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    ColdP,
                    Uses,
                    Valtbl,
                    ExpCalls,
                    ExpReqs,
                    HasExp
                );
                false -> case ((Op =:= "call.rt") andalso
                    (al_truthy(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(Args))) orelse
                        al_truthy(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(Args))))) of
                    true -> xa_air_opt_loop_wf_scan_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        ColdP,
                        Uses,
                        Valtbl,
                        ExpCalls,
                        ExpReqs,
                        HasExp
                    );
                    false -> case al_truthy(ColdP) of
                        true -> Fb = xa_air_ptw_match_fbox_at(Insts, I, N, Uses),
                        case ((not (Fb =:= nil orelse Fb =:= [])) andalso (not al_null(xa_air_pwf_var(al_nth(1, Fb))))) of
                            true ->
                                xa_air_opt_loop_wf_scan_insts(
                                    Insts,
                                    al_wrap((I + 4)),
                                    N,
                                    ColdP,
                                    Uses,
                                    Valtbl,
                                    al_put(ExpCalls, al_nth(4, Fb), al_nth(1, Fb)),
                                    al_cons(al_cons(xa_air_pwf_var(al_nth(1, Fb)), al_nth(0, Fb)), ExpReqs),
                                    true
                                );
                            false ->
                                F1 = xa_air_ptw_match_fbip1_at(Insts, I, Valtbl),
                                case ((not (F1 =:= nil orelse F1 =:= [])) andalso (not al_null(xa_air_pwf_var(al_nth(2, F1))))) of
                                    true ->
                                        xa_air_opt_loop_wf_scan_insts(
                                            Insts,
                                            al_wrap((I + 1)),
                                            N,
                                            ColdP,
                                            Uses,
                                            Valtbl,
                                            al_put(ExpCalls, al_nth(5, F1), al_nth(2, F1)),
                                            al_cons(al_cons(xa_air_pwf_var(al_nth(2, F1)), al_nth(1, F1)), ExpReqs),
                                            true
                                        );
                                    false -> no
                                end
                        end;
                        false -> no
                    end
                end
            end
    end.

%% True when terminator `term` is safe inside a writable-versioned loop body.
% local
xa_air_opt_loop_wf_term_ok_p(Term) ->
    Top = case (Term =:= nil orelse Term =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Term))
    end,
    ((Top =:= "jump") orelse
        (Top =:= "br") orelse
        (Top =:= "switch") orelse
        (Top =:= "ret") orelse
        (Top =:= "trap") orelse
        (Top =:= "unreachable") orelse
        (Top =:= "tailcall")).

%% Scan all reachable body blocks `ids` for `lv-wdisp` safety + expandable cold FBIP blocks; returns `(exp-blks exp-calls exp-reqs)` or `'no`.
xa_air_opt_loop_wf_scan_rs(Ids, Blocks, Uses, Valtbl, ExpBlks, ExpCalls, ExpReqs) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> [ExpBlks, ExpCalls, ExpReqs];
        false ->
            B = al_car(Ids),
            Blk = al_at(Blocks, B),
            At = xa_air_blk_attrs(Blk),
            ColdP = case al_truthy(xa_air_v_has_attr_p(At, "cold")) of
                true ->
                    al_null(xa_air_blk_params(Blk));
                false -> nil
            end,
            case (al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                (not al_truthy(xa_air_opt_loop_wf_term_ok_p(xa_air_blk_term(Blk))))) of
                true -> no;
                false ->
                    Insts = xa_air_blk_insts(Blk),
                    R = xa_air_opt_loop_wf_scan_insts(Insts, 0, al_len(Insts), ColdP, Uses, Valtbl, ExpCalls, ExpReqs, nil),
                    case (R =:= no) of
                        true -> no;
                        false ->
                            xa_air_opt_loop_wf_scan_rs(
                                al_cdr(Ids),
                                Blocks,
                                Uses,
                                Valtbl,
                                case al_truthy(al_nth(3, R)) of
                                    true -> al_put(ExpBlks, B, true);
                                    false -> ExpBlks
                                end,
                                al_nth(1, R),
                                al_nth(2, R)
                            )
                    end
            end
    end.

%% O(N) memoized identity worklist resolving `ws` to one common length-stable header param `hp`, stepping through `exp-calls`.
% local
% -spec xa_air_opt_loop_ident_ex_wl(any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_loop_ident_ex_wl(Ws, Lp, Fx, Rs, ExpCalls, Seen, Hp, N) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Hp;
        false -> case ((N > 256) orelse (not al_truthy(xa_air_opt_licm_var_p(al_car(Ws))))) of
            true -> nil;
            false -> Vn = al_nth(1, al_car(Ws)),
            case maps:is_key(Vn, Seen) of
                true -> xa_air_opt_loop_ident_ex_wl(al_cdr(Ws), Lp, Fx, Rs, ExpCalls, Seen, Hp, N);
                false ->
                    Site = xa_air_opt_licm_site(Vn, al_at(Fx, 2), al_at(Fx, 0)),
                    B = case (is_list(Site) andalso Site =/= []) of
                        true -> al_nth(0, Site);
                        false -> nil
                    end,
                    Ins = case (is_list(Site) andalso Site =/= []) of
                        true -> al_nth(1, Site);
                        false -> nil
                    end,
                    case (B =:= nil orelse B =:= []) of
                        true -> nil;
                        false -> case (not (Ins =:= nil orelse Ins =:= [])) of
                            true -> Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
                            Args = xa_air_inst_args(Ins),
                            Ec = maps:get(Vn, ExpCalls, nil),
                            case (not (Ec =:= nil orelse Ec =:= [])) of
                                true -> xa_air_opt_loop_ident_ex_wl(
                                    al_cons(Ec, al_cdr(Ws)),
                                    Lp,
                                    Fx,
                                    Rs,
                                    ExpCalls,
                                    al_put(Seen, Vn, true),
                                    Hp,
                                    al_wrap((N + 1))
                                );
                                false -> case (((Op =:= "l.copy") orelse (Op =:= "h.refine")) andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> xa_air_opt_loop_ident_ex_wl(
                                        al_cons(al_car(Args), al_cdr(Ws)),
                                        Lp,
                                        Fx,
                                        Rs,
                                        ExpCalls,
                                        al_put(Seen, Vn, true),
                                        Hp,
                                        al_wrap((N + 1))
                                    );
                                    false -> case ((Op =:= "l.select") andalso (xa_list_len(Args) =:= 3)) of
                                        true -> xa_air_opt_loop_ident_ex_wl(
                                            [al_nth(1, Args) | al_cons(al_nth(2, Args), al_cdr(Ws))],
                                            Lp,
                                            Fx,
                                            Rs,
                                            ExpCalls,
                                            al_put(Seen, Vn, true),
                                            Hp,
                                            al_wrap((N + 1))
                                        );
                                        false -> nil
                                    end
                                end
                            end;
                            false -> case (B =:= al_at(Lp, 0)) of
                                true -> case (not (Hp =:= nil orelse Hp =:= [])) of
                                    true -> case (Hp =:= Vn) of
                                        true -> xa_air_opt_loop_ident_ex_wl(al_cdr(Ws), Lp, Fx, Rs, ExpCalls, Seen, Hp, N);
                                        false -> nil
                                    end;
                                    false -> case al_truthy(xa_air_opt_loop_lenstable_p(Vn, Lp, Fx)) of
                                        true -> xa_air_opt_loop_ident_ex_wl(al_cdr(Ws), Lp, Fx, Rs, ExpCalls, Seen, Vn, N);
                                        false -> nil
                                    end
                                end;
                                false -> case (not maps:is_key(B, al_at(Lp, 1))) of
                                    true -> nil;
                                    false -> Blk = al_at(al_at(Fx, 0), B),
                                    As = xa_air_opt_loop_in_args(
                                        xa_air_opt_loop_param_idx(xa_air_blk_params(Blk), Vn, 0),
                                        xa_air_opt_licm_body_order(maps:get(B, al_at(Fx, 3), nil), Rs, nil),
                                        al_at(Fx, 0),
                                        xa_air_blk_name(Blk),
                                        nil
                                    ),
                                    case ((As =:= no) orelse (As =:= nil orelse As =:= [])) of
                                        true -> nil;
                                        false ->
                                            xa_air_opt_loop_ident_ex_wl(
                                                xa_append_fast(As, al_cdr(Ws)),
                                                Lp,
                                                Fx,
                                                Rs,
                                                ExpCalls,
                                                al_put(Seen, Vn, true),
                                                Hp,
                                                al_wrap((N + 1))
                                            )
                                    end
                                end
                            end
                        end
                    end
            end
        end
    end.

%% Resolve every `(vnm . rk)` in `reqs` (setter sites + cold FBIP blocks) to length-stable `hps` (<= 4) with exact kind facts.
xa_air_opt_loop_wf_hps_ex(Reqs, Lp, Fx, Rs, ExpCalls, Acc, Kmap) ->
    case (Reqs =:= nil orelse Reqs =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> no;
                false -> al_cons(Acc, Kmap)
            end;
        false ->
            Req = al_car(Reqs),
            Vnm = al_car(Req),
            Rk = al_cdr(Req),
            Kstr = xa_air_ptw_kind_str(Rk),
            Hp = case (Kstr =:= nil orelse Kstr =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_ident_ex_wl([[var, Vnm]], Lp, Fx, Rs, ExpCalls, #{}, nil, 0)
            end,
            K = case (Hp =:= nil orelse Hp =:= []) of
                true -> -1;
                false -> xa_air_opt_loop_param_idx(xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))), Hp, 0)
            end,
            La = case (K < 0) of
                true -> nil;
                false -> al_nth(K, al_at(Lp, 6))
            end,
            LaOk = case (not (Hp =:= nil orelse Hp =:= [])) of
                true ->
                    case al_truthy(xa_air_opt_licm_var_p(La)) of
                        true ->
                            (case (al_nth(1, La) =:= Hp) of
    true -> Hp;
    false -> xa_air_opt_loop_ident_ex_wl([La], Lp, Fx, Rs, ExpCalls, #{}, nil, 0)
end =:= Hp);
                        false -> nil
                    end;
                false -> nil
            end,
            KindOk = case al_truthy(LaOk) of
                true ->
                    xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(Hp, al_at(Fx, 2)), Kstr);
                false -> nil
            end,
            OldK = case al_truthy(KindOk) of
                true -> maps:get(Hp, Kmap, nil);
                false -> nil
            end,
            case ((not al_truthy(KindOk)) orelse
                ((not (OldK =:= nil orelse OldK =:= [])) andalso (not (OldK =:= Rk)))) of
                true -> no;
                false -> case (not (OldK =:= nil orelse OldK =:= [])) of
                    true -> xa_air_opt_loop_wf_hps_ex(al_cdr(Reqs), Lp, Fx, Rs, ExpCalls, Acc, Kmap);
                    false -> case (al_len(Kmap) >= 4) of
                        true -> no;
                        false -> xa_air_opt_loop_wf_hps_ex(
                            al_cdr(Reqs),
                            Lp,
                            Fx,
                            Rs,
                            ExpCalls,
                            al_cons(Hp, Acc),
                            al_put(Kmap, Hp, Rk)
                        )
                    end
                end
            end
    end.

%% Collect `(v . kind)` requirements from setter sites `sites` onto `acc`.
xa_air_opt_loop_wf_site_reqs(Sites, Acc) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> Acc;
        false ->
            xa_air_opt_loop_wf_site_reqs(
                al_cdr(Sites),
                al_cons(al_cons(al_nth(4, al_car(Sites)), al_nth(5, al_car(Sites))), Acc)
            )
    end.

%% True when no key in map `m` starts with `pfx`.
% local
xa_air_opt_loop_pfx_free_m(M, Pfx) ->
    xa_air_opt_bw_pfx_free_m(M, Pfx).

%% Pick a fresh `"lvw<k>_"` prefix absent from `blkidx`, `valtbl`, and `taken`.
% local
% -spec xa_air_opt_loop_lvw_pfx(integer(), any(), any(), any()) -> any().
xa_air_opt_loop_lvw_pfx(K, Blkidx, Valtbl, Taken) ->
    P = ("lvw" ++ (al_str(K) ++ "_")),
    case (al_truthy(xa_air_opt_loop_pfx_free_m(Blkidx, P)) andalso
        al_truthy(xa_air_opt_loop_pfx_free_m(Valtbl, P)) andalso
        al_truthy(xa_air_opt_loop_pfx_free_m(Taken, P))) of
        true -> P;
        false -> xa_air_opt_loop_lvw_pfx(al_wrap((K + 1)), Blkidx, Valtbl, Taken)
    end.

%% Build cloned `c-bst` (`cloned_v -> (rk . hp)`) from `exp-reqs`, `vmap`, and `kmap`.
% local
xa_air_opt_loop_wf_clone_st(ExpReqs, Vmap, Lp, Fx, Rs, ExpCalls, Kmap, Acc) ->
    case (ExpReqs =:= nil orelse ExpReqs =:= []) of
        true -> Acc;
        false ->
            Req = al_car(ExpReqs),
            Ov = al_car(Req),
            Rk = al_cdr(Req),
            Hp = xa_air_opt_loop_ident_ex_wl([[var, Ov]], Lp, Fx, Rs, ExpCalls, #{}, nil, 0),
            Cv0 = maps:get(Ov, Vmap, nil),
            Cv = case (Cv0 =:= nil orelse Cv0 =:= []) of
                true -> Ov;
                false -> xa_air_pwf_var(Cv0)
            end,
            xa_air_opt_loop_wf_clone_st(
                al_cdr(ExpReqs),
                Vmap,
                Lp,
                Fx,
                Rs,
                ExpCalls,
                Kmap,
                case (is_list(Cv) andalso
                    (not (Hp =:= nil orelse Hp =:= [])) andalso
                    (maps:get(Hp, Kmap, nil) =:= Rk)) of
                    true -> al_put(Acc, Cv, al_cons(Rk, Hp));
                    false -> Acc
                end
            )
    end.

%% Copy `"fix"` facts across `vmap` into cloned `valtbl` so `rt_fbip_i64_vec_set` expansion sees cloned `fix` vars.
% local
xa_air_opt_loop_wf_clone_vt(Ks, Vmap, Vt0, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Ov = al_car(Ks),
            Cv0 = maps:get(Ov, Vmap, nil),
            Cv = case (Cv0 =:= nil orelse Cv0 =:= []) of
                true -> nil;
                false -> xa_air_pwf_var(Cv0)
            end,
            Ent = maps:get(Ov, Vt0, nil),
            xa_air_opt_loop_wf_clone_vt(
                al_cdr(Ks),
                Vmap,
                Vt0,
                case (is_list(Cv) andalso (is_list(Ent) andalso Ent =/= [])) of
                    true -> al_put(Acc, Cv, Ent);
                    false -> Acc
                end
            )
    end.

%% True when any instruction in `blks` still calls an `rt_fbip_*_vec_set` routine (fail-closed expansion check).
% local
xa_air_opt_loop_has_fbip_blks_p(Blks) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> nil;
        false ->
            Ins = xa_air_blk_insts(al_car(Blks)),
            N = al_len(Ins),
            case al_truthy(xa_air_opt_loop_has_fbip_insts_p(Ins, 0, N)) of
                true -> true;
                false -> xa_air_opt_loop_has_fbip_blks_p(al_cdr(Blks))
            end
    end.

%% True when any instruction in `ins[i..n)` calls an `rt_fbip_*_vec_set` runtime routine.
% local
% -spec xa_air_opt_loop_has_fbip_insts_p(any(), integer(), integer()) -> any().
xa_air_opt_loop_has_fbip_insts_p(Ins, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            In0 = al_at(Ins, I),
            case ((xa_air_pwf_op(In0) =:= "call.rt") andalso
                al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(xa_air_inst_args(In0))))) of
                true -> true;
                false -> xa_air_opt_loop_has_fbip_insts_p(Ins, al_wrap((I + 1)), N)
            end
    end.

%% Walk cloned blocks `cblks`, expanding every block in `cm` via `xa-air-ptw-split-cold-blk` (fails closed -> `'fail`).
% local
% -spec xa_air_opt_loop_wf_exp_walk(any(), any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_opt_loop_wf_exp_walk(Cblks, Cm, CBst, Uses, Vt, Pfx, Bid, Acc, Extra) ->
    case (Cblks =:= nil orelse Cblks =:= []) of
        true -> xa_append_fast(lists:reverse(Acc), Extra);
        false ->
            Blk = al_car(Cblks),
            Bn = xa_air_blk_name(Blk),
            case (not maps:is_key(Bn, Cm)) of
                true ->
                    xa_air_opt_loop_wf_exp_walk(
                        al_cdr(Cblks),
                        Cm,
                        CBst,
                        Uses,
                        Vt,
                        Pfx,
                        al_wrap((Bid + 1)),
                        al_cons(Blk, Acc),
                        Extra
                    );
                false ->
                    Er = xa_air_ptw_split_cold_blk(Blk, Bid, CBst, Uses, Vt, Pfx, 0),
                    case ((Er =:= nil orelse Er =:= []) orelse
                        al_truthy(xa_air_opt_loop_has_fbip_blks_p(al_cons(al_car(Er), al_cdr(Er))))) of
                        true -> fail;
                        false ->
                            xa_air_opt_loop_wf_exp_walk(
                                al_cdr(Cblks),
                                Cm,
                                CBst,
                                Uses,
                                Vt,
                                Pfx,
                                al_wrap((Bid + 1)),
                                al_cons(al_car(Er), Acc),
                                xa_append_fast(Extra, al_cdr(Er))
                            )
                    end
            end
    end.

%% Map original block ids `ids` through `blocks` and `bmap` into a set of cloned block names.
% local
xa_air_opt_loop_wf_clone_bset(Ids, Blocks, Bmap, Acc) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> Acc;
        false ->
            Cn = maps:get(xa_air_blk_name(al_at(Blocks, al_car(Ids))), Bmap, nil),
            xa_air_opt_loop_wf_clone_bset(
                al_cdr(Ids),
                Blocks,
                Bmap,
                case (Cn =:= nil orelse Cn =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Cn, true)
                end
            )
    end.

%% Expand reachable cold FBIP blocks in fast-clone `cblks` under writable plan `wf`; returns expanded `cblks` or `'fail`.
xa_air_opt_loop_wf_expand_clone(Cblks, Wf, Lp, Fx, Blocks, Bmap, Vmap, Taken) ->
    ExpBlks = al_nth(4, Wf),
    case ((ExpBlks =:= nil orelse ExpBlks =:= []) orelse (al_len(ExpBlks) =:= 0)) of
        true -> Cblks;
        false ->
            Cv = xa_air_list_to_vec(Cblks),
            Uses = xa_air_pwf_uses(Cv, 0, al_len(Cv), #{}),
            Vt = xa_air_opt_loop_wf_clone_vt(maps:keys(Vmap), Vmap, al_at(Fx, 2), al_at(Fx, 2)),
            CBst = xa_air_opt_loop_wf_clone_st(
                al_nth(7, Wf),
                Vmap,
                Lp,
                Fx,
                al_nth(8, Wf),
                al_nth(5, Wf),
                al_nth(6, Wf),
                #{}
            ),
            Cm = xa_air_opt_loop_wf_clone_bset(maps:keys(ExpBlks), Blocks, Bmap, #{}),
            Pfx = xa_air_opt_loop_lvw_pfx(0, al_at(Fx, 1), al_at(Fx, 2), Taken),
            xa_air_opt_loop_wf_exp_walk(Cblks, Cm, CBst, Uses, Vt, Pfx, 0, nil, nil)
    end.

%% True when `fn` is already a whole-function zero-alloc leaf PTW candidate (PTW hoists writability at function entry
%% without duplicating the loop inside the wrapper or blocking `uiv_` induction-variable descaling).
% local
% -spec xa_air_opt_loop_wbce_ptw_insts_p(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_loop_wbce_ptw_insts_p(Insts, I, N, ColdP, Uses) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_pwf_op(Ins),
            Args = xa_air_inst_args(Ins),
            case (al_truthy(xa_air_pwf_safe_inst_p(Ins)) orelse al_truthy(xa_air_ptw_ovf_alu_p(Op))) of
                true -> xa_air_opt_loop_wbce_ptw_insts_p(Insts, al_wrap((I + 1)), N, ColdP, Uses);
                false -> case ((Op =:= "call.rt") andalso
                    al_truthy(begin
                        Rtn = xa_air_v_callee_name(Args),
                        case xa_air_ptw_trap_rt_p(Rtn) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case xa_air_ptw_fbip_rt_p(Rtn) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        xa_air_ptw_ro_rt_p(Rtn)
                                end
                        end
                    end)) of
                    true -> xa_air_opt_loop_wbce_ptw_insts_p(Insts, al_wrap((I + 1)), N, ColdP, Uses);
                    false -> case (al_truthy(ColdP) andalso (not al_null(xa_air_ptw_match_fbox_at(Insts, I, N, Uses)))) of
                        true -> xa_air_opt_loop_wbce_ptw_insts_p(Insts, al_wrap((I + 4)), N, ColdP, Uses);
                        false -> nil
                    end
                end
            end
    end.

%% True when every block in `blocks[b..nb)` is a safe zero-alloc leaf block for whole-function PTW hoisting.
% local
% -spec xa_air_opt_loop_wbce_ptw_blks_p(any(), integer(), integer(), any()) -> any().
xa_air_opt_loop_wbce_ptw_blks_p(Blocks, B, Nb, Uses) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blocks, B),
            At = xa_air_blk_attrs(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            ColdP = case al_truthy(xa_air_v_has_attr_p(At, "cold")) of
                true ->
                    al_null(xa_air_blk_params(Blk));
                false -> nil
            end,
            case (al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                (not ((Top =:= "jump") orelse
                    (Top =:= "br") orelse
                    (Top =:= "switch") orelse
                    (Top =:= "ret") orelse
                    (Top =:= "trap") orelse
                    (Top =:= "unreachable")))) of
                true -> nil;
                false ->
                    Ins = xa_air_blk_insts(Blk),
                    case al_truthy(xa_air_opt_loop_wbce_ptw_insts_p(Ins, 0, al_len(Ins), ColdP, Uses)) of
                        true -> xa_air_opt_loop_wbce_ptw_blks_p(Blocks, al_wrap((B + 1)), Nb, Uses);
                        false -> nil
                    end
            end
    end.

%% Skip pre-PTW `'wbce` loop duplication when `fn` is already a self-contained zero-alloc leaf PTW candidate.
xa_air_opt_loop_wbce_skip_ptw_p(Fn) ->
    Nm = xa_air_fn_name(Fn),
    Nl = al_len(Nm),
    At = xa_air_fn_attrs(Fn),
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case (Nb >= 2) of
        true ->
            case al_truthy(xa_air_v_has_attr_p(At, "loop-opt")) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(At, "entry"))) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(At, "acr-preempt"))) of
                                true ->
                                    case (not al_truthy(xa_air_v_has_attr_p(At, "wproof-calls"))) of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) of
                                                true ->
                                                    case (not al_truthy(xa_air_ptw_forbid_attr_p(Fn))) of
                                                        true ->
                                                            case (not ((Nl >= 5) andalso al_truthy(string_eq_at(Nm, al_wrap((Nl - 5)), "__pwf")))) of
                                                                true ->
                                                                    case (not al_truthy(xa_air_ptw_has_pfx_p(maps:keys(xa_air_fn_blkidx(Fn))))) of
                                                                        true ->
                                                                            case (not al_truthy(xa_air_ptw_has_pfx_p(maps:keys(xa_air_fn_valtbl(Fn))))) of
                                                                                true ->
                                                                                    case (not al_null(xa_air_ptw_pick_params(xa_air_blk_params(al_at(Blocks, 0)), 0, 8, nil))) of
                                                                                        true ->
                                                                                            xa_air_opt_loop_wbce_ptw_blks_p(Blocks, 0, Nb, xa_air_pwf_uses(Blocks, 0, Nb, #{}));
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
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% IV-free writable-only loop versioning (`'wbce`) for non-counted/indirect loops: hoists `sandbox != 2`,
%% `rt_w1d_vec_writable`, and pairwise disjointness into one `lv-wdisp` block and expands cold FBIP blocks in the clone.
xa_air_opt_loop_wbce(Fn, Fx, Lp) ->
    Wf = xa_air_opt_loop_wf_plan(Fx, Lp, nil, nil, nil),
    case (Wf =:= nil orelse Wf =:= []) of
        true -> nil;
        false ->
            Blocks = al_at(Fx, 0),
            Rg = xa_air_opt_loop_region(Lp, Fx),
            Defs = xa_air_opt_loop_defs(al_cdr(Rg), Blocks, #{}),
            Us = maps:keys(xa_air_opt_loop_out_uses(Blocks, 0, al_len(Blocks), al_car(Rg), Defs, #{})),
            Lc = case (Us =:= nil orelse Us =:= []) of
                true -> al_cons(#{}, #{});
                false -> xa_air_opt_loop_lcssa_multi(Lp, Fx, Rg, Defs, #{})
            end,
            case (Lc =:= no) of
                true -> nil;
                false ->
                    Dk = xa_air_opt_loop_disp(Lp, Fx, al_cdr(Lc)),
                    Wc = xa_air_opt_loop_wf_conds(Wf, al_at(Dk, 2), xa_air_opt_loop_ms(al_at(Dk, 3)), nil, Fx),
                    Ok = case (Wc =:= nil orelse Wc =:= []) of
                        true -> nil;
                        false -> xa_air_opt_loop_all(al_car(Wc), al_cdr(Wc), Fx)
                    end,
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> nil;
                        false ->
                            Ms = al_cdr(Ok),
                            Cl = xa_air_opt_loop_clone(
                                xa_air_opt_loop_cur_blks(al_cdr(Rg), al_car(Lc), Blocks, nil),
                                Fx,
                                "_lf",
                                al_at(Ms, 1)
                            ),
                            Bmap = al_at(Cl, 1),
                            Hn = al_at(Lp, 5),
                            Fh = maps:get(Hn, Bmap, nil),
                            Cb1 = xa_air_opt_loop_wf_force(al_nth(0, Wf), al_at(Cl, 0), Blocks, Bmap, al_nth(3, Wf)),
                            Cb2 = xa_air_opt_loop_wf_expand_clone(Cb1, Wf, Lp, Fx, Blocks, Bmap, al_at(Cl, 2), al_at(Cl, 3)),
                            case (Cb2 =:= fail) of
                                true -> nil;
                                false ->
                                    Cb3 = xa_air_opt_loop_mark_fh(Cb2, Fh),
                                    Dps = xa_air_sroa_param_vars(al_at(Dk, 1), nil),
                                    D1 = xa_air_mk_blk(
                                        -1,
                                        al_at(Dk, 0),
                                        al_at(Dk, 1),
                                        xa_air_list_to_vec(lists:reverse(al_at(Ms, 0))),
                                        xa_air_mk_term("br", [al_car(Ok), ['blk-ref', Fh, Dps], ['blk-ref', Hn, Dps]], nil, nil),
                                        ["lv-wdisp"]
                                    ),
                                    [xa_air_opt_loop_assemble(Fn, Fx, Lp, al_car(Lc), al_cons(D1, Cb3), al_at(Dk, 0)) | [Hn, Fh]]
                            end
                    end
            end
    end.

%% True when any block in `blocks[b..nb)` has a `"handler"` attribute.
% local
% -spec xa_air_ptw_root_has_handler_p(any(), integer(), integer()) -> any().
xa_air_ptw_root_has_handler_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, B)), "handler")) of
            true -> true;
            false -> xa_air_ptw_root_has_handler_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% True when any instruction or tailcall in `blocks[b..nb)` directly calls a function in `twins`.
% local
% -spec xa_air_ptw_root_has_twin_call_p(any(), integer(), integer(), any()) -> any().
xa_air_ptw_root_has_twin_call_p(Blocks, B, Nb, Twins) ->
    case ((B >= Nb) orelse (al_len(Twins) =:= 0)) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Ins = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Ta = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            TcHit = ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "tailcall") andalso
                (is_list(Ta) andalso Ta =/= []) andalso
                (xa_air_v_op_tag(al_car(Ta)) =:= 'imm-sym') andalso
                maps:is_key(al_str(xa_air_v_op_arg1(al_car(Ta))), Twins)),
            case (al_truthy(TcHit) orelse
                al_truthy(xa_air_ptw_root_insts_twin_p(Ins, 0, xa_air_v_ninsts(Ins), Twins))) of
                true -> true;
                false -> xa_air_ptw_root_has_twin_call_p(Blocks, al_wrap((B + 1)), Nb, Twins)
            end
    end.

%% True when any direct `call` in `insts[i..n)` targets a function present in `twins`.
% local
% -spec xa_air_ptw_root_insts_twin_p(any(), integer(), integer(), any()) -> any().
xa_air_ptw_root_insts_twin_p(Insts, I, N, Twins) ->
    case (I >= N) of
        true -> nil;
        false ->
            In0 = xa_air_v_inst_at(Insts, I),
            As = xa_air_inst_args(In0),
            case ((xa_air_pwf_op(In0) =:= "call") andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                maps:is_key(al_str(xa_air_v_op_arg1(al_car(As))), Twins)) of
                true -> true;
                false -> xa_air_ptw_root_insts_twin_p(Insts, al_wrap((I + 1)), N, Twins)
            end
    end.

%% Discovery-only kill-on-unsafe transfer for root PTW candidates (`env = (twins ro-fns retp ext-tc)`).
% local
% -spec xa_air_ptw_root_prov_insts(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_ptw_root_prov_insts(Insts, I, N, ColdOk, St, Env, Uses, Valtbl) ->
    case ((I >= N) orelse (al_len(St) =:= 0)) of
        true -> St;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_pwf_op(Ins),
            Args = xa_air_inst_args(Ins),
            Dst = xa_air_pwf_dst(Ins),
            Twins = al_nth(0, Env),
            RoFns = al_nth(1, Env),
            Retp = al_nth(2, Env),
            ExtTc = al_nth(3, Env),
            Fb = case (al_truthy(ColdOk) andalso (I < 64)) of
                true -> xa_air_ptw_match_fbox_at(Insts, I, N, Uses);
                false -> nil
            end,
            case (not (Fb =:= nil orelse Fb =:= [])) of
                true -> V = xa_air_pwf_var(al_nth(1, Fb)),
                Ve = case (V =:= nil orelse V =:= []) of
                    true -> nil;
                    false -> maps:get(V, St, nil)
                end,
                case (not (Ve =:= nil orelse Ve =:= [])) of
                    true ->
                        xa_air_ptw_root_prov_insts(
                            Insts,
                            al_wrap((I + 4)),
                            N,
                            ColdOk,
                            al_put(St, al_nth(4, Fb), Ve),
                            Env,
                            Uses,
                            Valtbl
                        );
                    false -> #{}
                end;
                false -> case ((Op =:= "l.copy") orelse (Op =:= "h.refine")) of
                    true -> V_1 = case (is_list(Args) andalso Args =/= []) of
                        true -> xa_air_pwf_var(al_car(Args));
                        false -> nil
                    end,
                    Vk = case (V_1 =:= nil orelse V_1 =:= []) of
                        true -> nil;
                        false -> maps:get(V_1, St, nil)
                    end,
                    xa_air_ptw_root_prov_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        ColdOk,
                        case (Dst =:= nil orelse Dst =:= []) of
                            true -> St;
                            false -> case (Vk =:= nil orelse Vk =:= []) of
                                true -> xa_air_pwf_kill(St, Dst);
                                false -> al_put(St, Dst, Vk)
                            end
                        end,
                        Env,
                        Uses,
                        Valtbl
                    );
                    false -> case ((Op =:= "l.select") andalso
                        (xa_list_len(Args) =:= 3) andalso
                        (not (Dst =:= nil orelse Dst =:= []))) of
                        true -> Va = xa_air_pwf_var(al_nth(1, Args)),
                        Vb = xa_air_pwf_var(al_nth(2, Args)),
                        Mv = case ((Va =:= nil orelse Va =:= []) orelse (Vb =:= nil orelse Vb =:= [])) of
                            true -> nil;
                            false -> xa_air_ptw_meet_val(maps:get(Va, St, nil), maps:get(Vb, St, nil))
                        end,
                        xa_air_ptw_root_prov_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            ColdOk,
                            case (Mv =:= nil orelse Mv =:= []) of
                                true -> xa_air_pwf_kill(St, Dst);
                                false -> al_put(St, Dst, Mv)
                            end,
                            Env,
                            Uses,
                            Valtbl
                        );
                        false -> case ((Op =:= "call.rt") andalso al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(Args)))) of
                            true -> V_2 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                true -> xa_air_pwf_var(al_nth(1, Args));
                                false -> nil
                            end,
                            Ve_1 = case (V_2 =:= nil orelse V_2 =:= []) of
                                true -> nil;
                                false -> maps:get(V_2, St, nil)
                            end,
                            ExpOk = case al_truthy(ColdOk) of
                                true ->
                                    (not al_null(xa_air_ptw_match_fbip1_at(Insts, I, Valtbl)));
                                false -> nil
                            end,
                            case (Ve_1 =:= nil orelse Ve_1 =:= []) of
                                true -> #{};
                                false ->
                                    xa_air_ptw_root_prov_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        ExpOk,
                                        case (Dst =:= nil orelse Dst =:= []) of
                                            true -> St;
                                            false -> al_put(St, Dst, Ve_1)
                                        end,
                                        Env,
                                        Uses,
                                        Valtbl
                                    )
                            end;
                            false -> case (al_truthy(xa_air_pwf_safe_inst_p(Ins)) orelse
                                al_truthy(xa_air_ptw_ovf_alu_p(Op)) orelse
                                ((Op =:= "call.rt") andalso
                                    (al_truthy(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(Args))) orelse
                                        al_truthy(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(Args)))))) of
                                true -> xa_air_ptw_root_prov_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    ColdOk,
                                    xa_air_ptw_kill_dsts(xa_air_inst_dsts(Ins), St),
                                    Env,
                                    Uses,
                                    Valtbl
                                );
                                false -> case ((Op =:= "call") andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                                    (not al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(Ins), "wproof")))) of
                                    true -> Cn = al_str(xa_air_v_op_arg1(al_car(Args))),
                                    Cr = maps:get(Cn, Twins, nil),
                                    case ((not (Cr =:= nil orelse Cr =:= [])) andalso maps:is_key(Cn, ExtTc)) of
                                        true -> #{};
                                        false -> case (not (Cr =:= nil orelse Cr =:= [])) of
                                            true -> Rk = maps:get(Cn, Retp, nil),
                                            Cpl = al_at(Cr, 1),
                                            C0 = case ((not (Rk =:= nil orelse Rk =:= [])) andalso
                                                (is_list(Cpl) andalso Cpl =/= []) andalso
                                                al_null(al_cdr(Cpl))) of
                                                true -> al_nth(al_car(al_car(Cpl)), al_cdr(Args));
                                                false -> nil
                                            end,
                                            Cv = case (C0 =:= nil orelse C0 =:= []) of
                                                true -> nil;
                                                false -> xa_air_pwf_var(C0)
                                            end,
                                            Ve_2 = case (Cv =:= nil orelse Cv =:= []) of
                                                true -> nil;
                                                false -> maps:get(Cv, St, nil)
                                            end,
                                            St1 = case (Dst =:= nil orelse Dst =:= []) of
                                                true -> St;
                                                false -> case (not (Ve_2 =:= nil orelse Ve_2 =:= [])) of
                                                    true -> al_put(St, Dst, Ve_2);
                                                    false -> xa_air_pwf_kill(St, Dst)
                                                end
                                            end,
                                            xa_air_ptw_root_prov_insts(Insts, al_wrap((I + 1)), N, nil, St1, Env, Uses, Valtbl);
                                            false -> case maps:is_key(Cn, RoFns) of
                                                true -> xa_air_ptw_root_prov_insts(
                                                    Insts,
                                                    al_wrap((I + 1)),
                                                    N,
                                                    nil,
                                                    xa_air_ptw_kill_dsts(xa_air_inst_dsts(Ins), St),
                                                    Env,
                                                    Uses,
                                                    Valtbl
                                                );
                                                false -> #{}
                                            end
                                        end
                                    end;
                                    false -> #{}
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Single RPO provenance discovery pass for root PTW candidates.
% local
xa_air_ptw_root_prov_pass(Rpo, Blocks, Preds, Exits, Est, Env, Uses, Valtbl) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Exits;
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Es = maps:get(B, Preds, nil),
            Bps = xa_air_blk_params(Blk),
            ColdP = case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold")) of
                true ->
                    (Bps =:= nil orelse Bps =:= []);
                false -> nil
            end,
            St0 = case ((B =:= 0) andalso (Es =:= nil orelse Es =:= [])) of
                true -> Est;
                false -> case (B =:= 0) of
                    true -> al_cdr(xa_air_ptw_join_edges(Es, Exits, Bps, Est, #{}, nil, nil, #{}));
                    false -> Jr = xa_air_ptw_join_edges(Es, Exits, Bps, #{}, #{}, true, nil, #{}),
                    xa_air_r2m_merge_map(maps:keys(al_cdr(Jr)), al_cdr(Jr), xa_air_ptw_kill_params(Bps, al_car(Jr)))
                end
            end,
            Insts = xa_air_blk_insts(Blk),
            St1 = xa_air_ptw_root_prov_insts(Insts, 0, xa_air_v_ninsts(Insts), ColdP, St0, Env, Uses, Valtbl),
            xa_air_ptw_root_prov_pass(al_cdr(Rpo), Blocks, Preds, al_put(Exits, B, St1), Est, Env, Uses, Valtbl)
    end.

%% Collect `kmap` demands from direct twin calls/tailcalls across `blocks[b..nb)` using flattened `prov-m`.
% local
% -spec xa_air_ptw_root_call_kmap(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ptw_root_call_kmap(Blocks, B, Nb, Twins, ProvM, Kmap) ->
    case ((B >= Nb) orelse (Kmap =:= conflict)) of
        true -> Kmap;
        false ->
            Blk = al_at(Blocks, B),
            Ins = xa_air_blk_insts(Blk),
            Km1 = xa_air_ptw_root_inst_kmap(Ins, 0, xa_air_v_ninsts(Ins), Twins, ProvM, Kmap),
            Tm = xa_air_blk_term(Blk),
            Ta = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Km2 = case ((not (Km1 =:= conflict)) andalso
                (not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "tailcall") andalso
                (is_list(Ta) andalso Ta =/= []) andalso
                (xa_air_v_op_tag(al_car(Ta)) =:= 'imm-sym') andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_term_attrs(Tm), "wproof")))) of
                true ->
                    Cr = maps:get(al_str(xa_air_v_op_arg1(al_car(Ta))), Twins, nil),
                    case (Cr =:= nil orelse Cr =:= []) of
                        true -> Km1;
                        false -> xa_air_ptw_prop_merge_args(al_at(Cr, 1), al_cdr(Ta), al_at(Cr, 3), ProvM, Km1)
                    end;
                false -> Km1
            end,
            xa_air_ptw_root_call_kmap(Blocks, al_wrap((B + 1)), Nb, Twins, ProvM, Km2)
    end.

%% Accumulate `kmap` demands from direct `twins` calls across `insts[i..n)`.
% local
% -spec xa_air_ptw_root_inst_kmap(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ptw_root_inst_kmap(Insts, I, N, Twins, ProvM, Kmap) ->
    case ((I >= N) orelse (Kmap =:= conflict)) of
        true -> Kmap;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            Cr = case ((xa_air_pwf_op(Ins) =:= "call") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(Ins), "wproof")))) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_car(Args))), Twins, nil);
                false -> nil
            end,
            Km1 = case (Cr =:= nil orelse Cr =:= []) of
                true -> Kmap;
                false -> xa_air_ptw_prop_merge_args(al_at(Cr, 1), al_cdr(Args), al_at(Cr, 3), ProvM, Kmap)
            end,
            xa_air_ptw_root_inst_kmap(Insts, al_wrap((I + 1)), N, Twins, ProvM, Km1)
    end.

%% Strict kill-on-unsafe instruction transfer for root PTW verification and call-site retargeting.
%% `cold-ok` stays true only while every earlier op in the cold block is accepted by `xa-air-ptw-cold-step-st`/expander;
%% non-tail calls to `ext-tc` twins retarget the call itself but kill `st1` to `(map)` on return.
% local
% -spec xa_air_ptw_root_xfer(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ptw_root_xfer(Insts, I, N, ColdOk, St, Env, Uses, Valtbl, RwP, Nrt, Acc) ->
    case (I >= N) of
        true -> [St | al_cons(Nrt, Acc)];
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_pwf_op(Ins),
            Args = xa_air_inst_args(Ins),
            Dst = xa_air_pwf_dst(Ins),
            Twins = al_nth(0, Env),
            RoFns = al_nth(1, Env),
            Retp = al_nth(2, Env),
            ExtTc = al_nth(3, Env),
            Fb = case (al_truthy(ColdOk) andalso (I < 64) andalso (al_len(St) > 0)) of
                true -> xa_air_ptw_match_fbox_at(Insts, I, N, Uses);
                false -> nil
            end,
            case ((not (Fb =:= nil orelse Fb =:= [])) andalso
                al_truthy(begin
                    V = xa_air_pwf_var(al_nth(1, Fb)),
                    ((not (V =:= nil orelse V =:= [])) andalso
                        (xa_air_ptw_vk(maps:get(V, St, nil)) =:= al_nth(0, Fb)))
                end)) of
                true -> V_1 = xa_air_pwf_var(al_nth(1, Fb)),
                Ve = maps:get(V_1, St, nil),
                Acc1 = case al_truthy(RwP) of
                    true -> [xa_air_v_inst_at(Insts, al_wrap((I + 3))) | [xa_air_v_inst_at(Insts, al_wrap((I + 2))) | [xa_air_v_inst_at(Insts, al_wrap((I + 1))) | al_cons(Ins, Acc)]]];
                    false -> Acc
                end,
                xa_air_ptw_root_xfer(
                    Insts,
                    al_wrap((I + 4)),
                    N,
                    ColdOk,
                    al_put(St, al_nth(4, Fb), Ve),
                    Env,
                    Uses,
                    Valtbl,
                    RwP,
                    Nrt,
                    Acc1
                );
                false -> case ((Op =:= "l.copy") orelse (Op =:= "h.refine")) of
                    true -> V_2 = case (is_list(Args) andalso Args =/= []) of
                        true -> xa_air_pwf_var(al_car(Args));
                        false -> nil
                    end,
                    Vk = case (V_2 =:= nil orelse V_2 =:= []) of
                        true -> nil;
                        false -> maps:get(V_2, St, nil)
                    end,
                    St1 = case (Dst =:= nil orelse Dst =:= []) of
                        true -> St;
                        false -> case (Vk =:= nil orelse Vk =:= []) of
                            true -> xa_air_pwf_kill(St, Dst);
                            false -> al_put(St, Dst, Vk)
                        end
                    end,
                    xa_air_ptw_root_xfer(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        ColdOk,
                        St1,
                        Env,
                        Uses,
                        Valtbl,
                        RwP,
                        Nrt,
                        case al_truthy(RwP) of
                            true -> al_cons(Ins, Acc);
                            false -> Acc
                        end
                    );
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
                        xa_air_ptw_root_xfer(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            ColdOk,
                            St1_1,
                            Env,
                            Uses,
                            Valtbl,
                            RwP,
                            Nrt,
                            case al_truthy(RwP) of
                                true -> al_cons(Ins, Acc);
                                false -> Acc
                            end
                        );
                        false -> case ((Op =:= "call.rt") andalso al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(Args)))) of
                            true -> Fk = xa_air_pwf_rt_kind(xa_air_v_callee_name(Args)),
                            V_3 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                true -> xa_air_pwf_var(al_nth(1, Args));
                                false -> nil
                            end,
                            Ve_1 = case (V_3 =:= nil orelse V_3 =:= []) of
                                true -> nil;
                                false -> maps:get(V_3, St, nil)
                            end,
                            Ok = ((not (V_3 =:= nil orelse V_3 =:= [])) andalso (xa_air_ptw_vk(Ve_1) =:= Fk)),
                            ExpOk = case al_truthy(ColdOk) of
                                true ->
                                    case al_truthy(Ok) of
                                        true ->
                                            (not al_null(xa_air_ptw_match_fbip1_at(Insts, I, Valtbl)));
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            St1_2 = case al_truthy(Ok) of
                                true ->
                                    case (Dst =:= nil orelse Dst =:= []) of
                                        true -> St;
                                        false -> al_put(St, Dst, Ve_1)
                                    end;
                                false -> #{}
                            end,
                            xa_air_ptw_root_xfer(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                ExpOk,
                                St1_2,
                                Env,
                                Uses,
                                Valtbl,
                                RwP,
                                Nrt,
                                case al_truthy(RwP) of
                                    true -> al_cons(Ins, Acc);
                                    false -> Acc
                                end
                            );
                            false -> case (al_truthy(xa_air_pwf_safe_inst_p(Ins)) orelse
                                al_truthy(xa_air_ptw_ovf_alu_p(Op)) orelse
                                ((Op =:= "call.rt") andalso
                                    (al_truthy(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(Args))) orelse
                                        al_truthy(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(Args)))))) of
                                true -> xa_air_ptw_root_xfer(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    ColdOk,
                                    xa_air_ptw_kill_dsts(xa_air_inst_dsts(Ins), St),
                                    Env,
                                    Uses,
                                    Valtbl,
                                    RwP,
                                    Nrt,
                                    case al_truthy(RwP) of
                                        true -> al_cons(Ins, Acc);
                                        false -> Acc
                                    end
                                );
                                false -> case ((Op =:= "call") andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                                    (not al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(Ins), "wproof")))) of
                                    true -> Cn = al_str(xa_air_v_op_arg1(al_car(Args))),
                                    Cr = maps:get(Cn, Twins, nil),
                                    Ok_1 = case (not (Cr =:= nil orelse Cr =:= [])) of
                                        true ->
                                            xa_air_ptw_call_args_ok_p(al_at(Cr, 1), al_cdr(Args), St, al_at(Cr, 3));
                                        false -> nil
                                    end,
                                    case al_truthy(Ok_1) of
                                        true -> Rk = maps:get(Cn, Retp, nil),
                                        St1_3 = case maps:is_key(Cn, ExtTc) of
                                            true -> #{};
                                            false -> case (Dst =:= nil orelse Dst =:= []) of
                                                true -> St;
                                                false -> case (Rk =:= nil orelse Rk =:= []) of
                                                    true -> xa_air_pwf_kill(St, Dst);
                                                    false -> al_put(St, Dst, [Rk])
                                                end
                                            end
                                        end,
                                        Nins = case al_truthy(RwP) of
                                            true ->
                                                xa_air_mk_inst(
                                                    xa_air_inst_dsts(Ins),
                                                    xa_air_inst_op(Ins),
                                                    al_cons(['imm-sym', (Cn ++ "__pwf")], al_cdr(Args)),
                                                    xa_air_inst_facts(Ins),
                                                    xa_air_inst_src(Ins),
                                                    xa_air_inst_attrs(Ins)
                                                );
                                            false -> Ins
                                        end,
                                        xa_air_ptw_root_xfer(
                                            Insts,
                                            al_wrap((I + 1)),
                                            N,
                                            nil,
                                            St1_3,
                                            Env,
                                            Uses,
                                            Valtbl,
                                            RwP,
                                            al_wrap((Nrt + 1)),
                                            case al_truthy(RwP) of
                                                true -> al_cons(Nins, Acc);
                                                false -> Acc
                                            end
                                        );
                                        false -> case maps:is_key(Cn, RoFns) of
                                            true -> xa_air_ptw_root_xfer(
                                                Insts,
                                                al_wrap((I + 1)),
                                                N,
                                                nil,
                                                xa_air_ptw_kill_dsts(xa_air_inst_dsts(Ins), St),
                                                Env,
                                                Uses,
                                                Valtbl,
                                                RwP,
                                                Nrt,
                                                case al_truthy(RwP) of
                                                    true -> al_cons(Ins, Acc);
                                                    false -> Acc
                                                end
                                            );
                                            false -> xa_air_ptw_root_xfer(
                                                Insts,
                                                al_wrap((I + 1)),
                                                N,
                                                nil,
                                                #{},
                                                Env,
                                                Uses,
                                                Valtbl,
                                                RwP,
                                                Nrt,
                                                case al_truthy(RwP) of
                                                    true -> al_cons(Ins, Acc);
                                                    false -> Acc
                                                end
                                            )
                                        end
                                    end;
                                    false -> xa_air_ptw_root_xfer(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        nil,
                                        #{},
                                        Env,
                                        Uses,
                                        Valtbl,
                                        RwP,
                                        Nrt,
                                        case al_truthy(RwP) of
                                            true -> al_cons(Ins, Acc);
                                            false -> Acc
                                        end
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Single RPO pass for strict kill-on-unsafe root PTW verification; returns `(exits . n-retargeted)`.
% local
% -spec xa_air_ptw_root_vpass(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ptw_root_vpass(Rpo, Blocks, Preds, Exits, Est, StrictP, Env, Uses, Valtbl, Nrt) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> al_cons(Exits, Nrt);
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Es = maps:get(B, Preds, nil),
            Bps = xa_air_blk_params(Blk),
            ColdP = case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold")) of
                true ->
                    (Bps =:= nil orelse Bps =:= []);
                false -> nil
            end,
            St0 = case ((B =:= 0) andalso (Es =:= nil orelse Es =:= [])) of
                true -> Est;
                false -> case (B =:= 0) of
                    true -> al_cdr(xa_air_ptw_join_edges(Es, Exits, Bps, Est, #{}, nil, StrictP, #{}));
                    false -> Jr = xa_air_ptw_join_edges(Es, Exits, Bps, #{}, #{}, true, StrictP, #{}),
                    xa_air_r2m_merge_map(maps:keys(al_cdr(Jr)), al_cdr(Jr), xa_air_ptw_kill_params(Bps, al_car(Jr)))
                end
            end,
            Insts = xa_air_blk_insts(Blk),
            Xr = xa_air_ptw_root_xfer(Insts, 0, xa_air_v_ninsts(Insts), ColdP, St0, Env, Uses, Valtbl, nil, 0, nil),
            St1 = al_car(Xr),
            Nrt1 = al_wrap((Nrt + al_car(al_cdr(Xr)))),
            Twins = al_nth(0, Env),
            Tm = xa_air_blk_term(Blk),
            Ta = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            TcOk = case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    case (al_str(xa_air_term_op(Tm)) =:= "tailcall") of
                        true ->
                            case (is_list(Ta) andalso Ta =/= []) of
                                true ->
                                    case (xa_air_v_op_tag(al_car(Ta)) =:= 'imm-sym') of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_attr_p(xa_air_term_attrs(Tm), "wproof"))) of
                                                true ->
                                                    begin
                                                        Cr = maps:get(al_str(xa_air_v_op_arg1(al_car(Ta))), Twins, nil),
                                                        case (not (Cr =:= nil orelse Cr =:= [])) of
                                                            true ->
                                                                xa_air_ptw_call_args_ok_p(al_at(Cr, 1), al_cdr(Ta), St1, al_at(Cr, 3));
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
            end,
            xa_air_ptw_root_vpass(
                al_cdr(Rpo),
                Blocks,
                Preds,
                al_put(Exits, B, St1),
                Est,
                StrictP,
                Env,
                Uses,
                Valtbl,
                case al_truthy(TcOk) of
                    true -> al_wrap((Nrt1 + 1));
                    false -> Nrt1
                end
            )
    end.

%% Bounded fixpoint for strict kill-on-unsafe root PTW verification; returns `(exits . n-retargeted)` or nil.
% local
% -spec xa_air_ptw_root_vfp(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ptw_root_vfp(Rpo, Blocks, Preds, Est, Exits, Prev, Env, Uses, Valtbl, Rounds) ->
    case (Rounds =< 0) of
        true -> nil;
        false ->
            Pr = xa_air_ptw_root_vpass(
                Rpo,
                Blocks,
                Preds,
                Exits,
                Est,
                (not (Prev =:= nil orelse Prev =:= [])),
                Env,
                Uses,
                Valtbl,
                0
            ),
            Nex = al_car(Pr),
            case ((not (Prev =:= nil orelse Prev =:= [])) andalso (Nex =:= Prev)) of
                true -> Pr;
                false -> xa_air_ptw_root_vfp(Rpo, Blocks, Preds, Est, Nex, Nex, Env, Uses, Valtbl, al_wrap((Rounds - 1)))
            end
    end.

%% Filter `sites` down to only those proven writable of their required kind at block `h` in `exits`.
% local
xa_air_ptw_root_proven_sites(Sites, Exits, Acc) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Sites),
            St = maps:get(al_nth(0, S), Exits, nil),
            xa_air_ptw_root_proven_sites(
                al_cdr(Sites),
                Exits,
                case ((not (St =:= nil orelse St =:= [])) andalso
                    (xa_air_ptw_vk(maps:get(al_nth(4, S), St, nil)) =:= al_nth(5, S))) of
                    true -> al_cons(S, Acc);
                    false -> Acc
                end
            )
    end.

%% Retarget only verified `call`/`tailcall` sites to `twins` in `blocks[b..nb)` using `name-entries` + forward transfer.
% local
% -spec xa_air_ptw_root_retarget_blks(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_ptw_root_retarget_blks(Blocks, B, Nb, Nent, Env, Uses, Valtbl, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            St0 = maps:get(xa_air_blk_name(Blk), Nent, nil),
            case ((St0 =:= nil orelse St0 =:= []) orelse (al_len(St0) =:= 0)) of
                true ->
                    xa_air_ptw_root_retarget_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Nent,
                        Env,
                        Uses,
                        Valtbl,
                        al_cons(Blk, Acc)
                    );
                false ->
                    Insts = xa_air_blk_insts(Blk),
                    Bps = xa_air_blk_params(Blk),
                    ColdP = case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold")) of
                        true ->
                            (Bps =:= nil orelse Bps =:= []);
                        false -> nil
                    end,
                    Xr = xa_air_ptw_root_xfer(Insts, 0, xa_air_v_ninsts(Insts), ColdP, St0, Env, Uses, Valtbl, true, 0, nil),
                    St1 = al_car(Xr),
                    Nins = xa_air_list_to_vec(lists:reverse(al_cdr(al_cdr(Xr)))),
                    Twins = al_nth(0, Env),
                    Tm = xa_air_blk_term(Blk),
                    Ta = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    Ntm = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                        (al_str(xa_air_term_op(Tm)) =:= "tailcall") andalso
                        (is_list(Ta) andalso Ta =/= []) andalso
                        (xa_air_v_op_tag(al_car(Ta)) =:= 'imm-sym') andalso
                        (not al_truthy(xa_air_v_has_attr_p(xa_air_term_attrs(Tm), "wproof")))) of
                        true ->
                            Cn = al_str(xa_air_v_op_arg1(al_car(Ta))),
                            Cr = maps:get(Cn, Twins, nil),
                            case ((not (Cr =:= nil orelse Cr =:= [])) andalso
                                al_truthy(xa_air_ptw_call_args_ok_p(al_at(Cr, 1), al_cdr(Ta), St1, al_at(Cr, 3)))) of
                                true ->
                                    xa_air_mk_term(
                                        "tailcall",
                                        al_cons(['imm-sym', (Cn ++ "__pwf")], al_cdr(Ta)),
                                        xa_air_term_src(Tm),
                                        xa_air_term_attrs(Tm)
                                    );
                                false -> Tm
                            end;
                        false -> Tm
                    end,
                    Nblk = xa_air_mk_blk(xa_air_blk_id(Blk), xa_air_blk_name(Blk), Bps, Nins, Ntm, xa_air_blk_attrs(Blk)),
                    xa_air_ptw_root_retarget_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Nent,
                        Env,
                        Uses,
                        Valtbl,
                        al_cons(Nblk, Acc)
                    )
            end
    end.

%% Fail-closed check: true when any proven cold block in `blocks[b..nb)` still holds an unexpanded matched `fbox`.
% local
% -spec xa_air_ptw_root_unexp_fbox_p(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ptw_root_unexp_fbox_p(Blocks, B, Nb, Nent, Uses, Valtbl) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            St = maps:get(xa_air_blk_name(Blk), Nent, nil),
            Hit = case ((not (St =:= nil orelse St =:= [])) andalso
                (al_len(St) > 0) andalso
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold")) andalso
                al_null(xa_air_blk_params(Blk))) of
                true ->
                    Ins = xa_air_blk_insts(Blk),
                    xa_air_ptw_find_cold_split(Ins, 0, xa_air_v_ninsts(Ins), St, Uses, Valtbl);
                false -> nil
            end,
            case ((not (Hit =:= nil orelse Hit =:= [])) andalso (al_nth(0, al_nth(1, Hit)) =:= fbox)) of
                true -> true;
                false -> xa_air_ptw_root_unexp_fbox_p(Blocks, al_wrap((B + 1)), Nb, Nent, Uses, Valtbl)
            end
    end.

%% Analyze one non-`twins` function as a root (exit-allocating) PTW candidate; returns `(rec psites exits nent)` or nil.
% local
xa_air_ptw_root_analyze(Fn, AllNames, Env) ->
    Twins = al_nth(0, Env),
    Nm = xa_air_fn_name(Fn),
    Nl = al_len(Nm),
    At = xa_air_fn_attrs(Fn),
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    Elig = case (Nb >= 2) of
        true ->
            case al_truthy(xa_air_v_has_attr_p(At, "loop-opt")) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(At, "opt-size"))) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(At, "wasm-compact"))) of
                                true ->
                                    case (not al_truthy(xa_air_v_has_attr_p(At, "entry"))) of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_attr_p(At, "acr-preempt"))) of
                                                true ->
                                                    case (not al_truthy(xa_air_v_has_attr_p(At, "wproof-calls"))) of
                                                        true ->
                                                            case (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) of
                                                                true ->
                                                                    case (not al_truthy(xa_air_ptw_forbid_attr_p(Fn))) of
                                                                        true ->
                                                                            case (not ((Nl >= 5) andalso al_truthy(string_eq_at(Nm, al_wrap((Nl - 5)), "__pwf")))) of
                                                                                true ->
                                                                                    case (not maps:is_key((Nm ++ "__pwf"), AllNames)) of
                                                                                        true ->
                                                                                            case (not al_truthy(xa_air_ptw_has_pfx_p(maps:keys(xa_air_fn_blkidx(Fn))))) of
                                                                                                true ->
                                                                                                    case (not al_truthy(xa_air_ptw_has_pfx_p(maps:keys(xa_air_fn_valtbl(Fn))))) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_air_ptw_has_loop_p(Blocks, 0, Nb)) of
                                                                                                                true ->
                                                                                                                    case (not al_truthy(xa_air_ptw_root_has_handler_p(Blocks, 0, Nb))) of
                                                                                                                        true ->
                                                                                                                            case xa_air_pwf_any_probe_p(Blocks, 0, Nb) of
                                                                                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                                                                _ ->
                                                                                                                                    xa_air_ptw_root_has_twin_call_p(Blocks, 0, Nb, Twins)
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
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case (not al_truthy(Elig)) of
        true -> nil;
        false ->
            Vps = xa_air_ptw_pick_params(xa_air_blk_params(al_at(Blocks, 0)), 0, 8, nil),
            case (Vps =:= nil orelse Vps =:= []) of
                true -> nil;
                false ->
                    Blkidx = xa_air_fn_blkidx(Fn),
                    Preds = al_car(xa_air_pwf_cfg(Blocks, 0, Nb, Blkidx, #{}, #{})),
                    Defs = xa_air_pwf_defs(Blocks, 0, Nb, nil, 0, #{}),
                    Uses = xa_air_pwf_uses(Blocks, 0, Nb, #{}),
                    Sites = xa_air_pwf_sites(Blocks, 0, Nb, Preds, Defs, Uses, Blkidx, nil),
                    case ((not al_truthy(xa_air_ptw_sites_kind_ok_p(Sites))) orelse
                        ((xa_list_len(Sites) < 2) andalso
                            (not al_truthy(xa_air_ptw_root_has_twin_call_p(Blocks, 0, Nb, Twins))))) of
                        true -> nil;
                        false ->
                            Rr = xa_air_opt_blks_rpo(Blocks, Blkidx),
                            Rpo = al_car(Rr),
                            Vt = xa_air_ptw_fixword_vt(Blocks, 0, Nb, xa_air_fn_valtbl(Fn)),
                            Pest = xa_air_ptw_seed_prov(Vps, #{}),
                            Ex1 = xa_air_ptw_root_prov_pass(Rpo, Blocks, Preds, #{}, Pest, Env, Uses, Vt),
                            Pm = xa_air_ptw_flat_exits(maps:keys(Ex1), Ex1, xa_air_ptw_flat_st(maps:keys(Pest), Pest, #{})),
                            Kr = case (Sites =:= nil orelse Sites =:= []) of
                                true -> [#{}];
                                false -> xa_air_ptw_sites_kmap(Sites, Ex1, #{}, nil)
                            end,
                            Km0 = case (Kr =:= conflict) of
                                true -> conflict;
                                false -> xa_air_ptw_root_call_kmap(Blocks, 0, Nb, Twins, Pm, al_car(Kr))
                            end,
                            case ((Km0 =:= conflict) orelse (al_len(Km0) =:= 0)) of
                                true -> nil;
                                false ->
                                    Pl = xa_air_ptw_filter_vps(Vps, Km0, nil),
                                    Est = case ((not (Pl =:= nil orelse Pl =:= [])) andalso (xa_list_len(Pl) =< 4)) of
                                        true -> xa_air_ptw_seed_est(Pl, Km0, #{});
                                        false -> nil
                                    end,
                                    Vp = case (Est =:= nil orelse Est =:= []) of
                                        true -> nil;
                                        false -> xa_air_ptw_root_vfp(Rpo, Blocks, Preds, Est, #{}, nil, Env, Uses, Vt, 16)
                                    end,
                                    case (Vp =:= nil orelse Vp =:= []) of
                                        true -> nil;
                                        false ->
                                            Psites = xa_air_ptw_root_proven_sites(Sites, al_car(Vp), nil),
                                            case ((xa_list_len(Psites) < 2) andalso (al_cdr(Vp) < 1)) of
                                                true -> nil;
                                                false ->
                                                    Nent = xa_air_ptw_name_entries(Blocks, 0, Nb, Preds, al_car(Vp), Est, #{}, #{}),
                                                    Rec = al_vec([Fn, Pl, Vps, Km0, Psites, nil, Blkidx, Rr, Preds, #{}, Pm]),
                                                    [Rec, Psites, al_car(Vp), Nent]
                                            end
                                    end
                            end
                    end
            end
    end.

%% Build a root (exit-allocating) `<fn>__pwf` twin from verified `rinfo`, returning nil fail-closed if any proven `fbox` stays unexpanded.
% local
xa_air_ptw_build_root_twin(Rinfo, Env) ->
    Rec = al_nth(0, Rinfo),
    Psites = al_nth(1, Rinfo),
    Exits = al_nth(2, Rinfo),
    Nent = al_nth(3, Rinfo),
    Fn = al_at(Rec, 0),
    Sk = al_at(Rec, 3),
    Blocks0 = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks0),
    Uses0 = xa_air_pwf_uses(Blocks0, 0, Nb, #{}),
    Bv1 = case (Psites =:= nil orelse Psites =:= []) of
        true -> Blocks0;
        false ->
            Decs = xa_air_ptw_all_decs(Psites, nil),
            Sr = xa_air_pwf_rw_sites(
                Decs,
                Blocks0,
                Uses0,
                [0, nil, xa_air_fn_valtbl(Fn), xa_air_fn_blkidx(Fn), #{}],
                #{},
                nil,
                Nb
            ),
            xa_air_pwf_assemble(Blocks0, 0, Nb, al_nth(1, Sr), al_nth(2, Sr), nil)
    end,
    Uses1 = xa_air_pwf_uses(Bv1, 0, al_len(Bv1), #{}),
    Vt1 = xa_air_ptw_fixword_vt(Bv1, 0, al_len(Bv1), xa_air_fn_valtbl(Fn)),
    Bv2 = xa_air_ptw_root_retarget_blks(Bv1, 0, al_len(Bv1), Nent, Env, Uses1, Vt1, nil),
    Tr = xa_air_ptw_tag_plist(al_at(Rec, 1), Rec, Exits, Sk, Bv2, xa_air_fn_params(Fn)),
    Bv3 = al_car(Tr),
    Nparams = al_cdr(Tr),
    Tfn0 = xa_air_mk_fn(
        (xa_air_fn_name(Fn) ++ "__pwf"),
        Nparams,
        xa_air_fn_rets(Fn),
        xa_air_fn_effects(Fn),
        xa_air_fn_caps(Fn),
        Bv3,
        #{},
        nil,
        #{},
        xa_air_ptw_twin_attrs(xa_air_fn_attrs(Fn), nil)
    ),
    Tfn1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Tfn0, Bv3)),
    B1 = xa_air_fn_blocks(Tfn1),
    B1b = xa_air_ptw_elide_lv_wdisp(B1, 0, al_len(B1), Nent, nil),
    Uses2 = xa_air_pwf_uses(B1b, 0, al_len(B1b), #{}),
    Vt2 = xa_air_ptw_fixword_vt(B1b, 0, al_len(B1b), xa_air_fn_valtbl(Tfn1)),
    B2 = xa_air_ptw_inline_cold_blks_ex(B1b, 0, al_len(B1b), Nent, Uses2, Vt2, "ptw_", nil, nil),
    Uses3 = xa_air_pwf_uses(B2, 0, al_len(B2), #{}),
    case al_truthy(xa_air_ptw_root_unexp_fbox_p(B2, 0, al_len(B2), Nent, Uses3, Vt2)) of
        true -> nil;
        false ->
            Tfn2 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Tfn1, B2)),
            xa_air_opt_l_cfg_dce(xa_air_opt_bw_fn(xa_air_opt_licm_fn(xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(Tfn2)))))
    end.

%% Collect root (exit-allocating) PTW candidates across `fns` not already in `twins` (`env = (twins ro-fns retp ext-tc)`).
xa_air_ptw_root_collect(Fns, AllNames, Env, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            Ri = case maps:is_key(Nm, al_nth(0, Env)) of
                true -> nil;
                false -> xa_air_ptw_root_analyze(Fn, AllNames, Env)
            end,
            xa_air_ptw_root_collect(
                al_cdr(Fns),
                AllNames,
                Env,
                case (Ri =:= nil orelse Ri =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Nm, Ri)
                end
            )
    end.

%% Apply root PTW wrappers + twins across `fns`, appending newly built root twins onto `extra` (fail-closed if twin returns nil).
xa_air_ptw_root_apply(Fns, Roots, Env, Acc, Extra) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> xa_append_fast(lists:reverse(Acc), lists:reverse(Extra));
        false ->
            Fn = al_car(Fns),
            Ri = maps:get(xa_air_fn_name(Fn), Roots, nil),
            Tw = case (Ri =:= nil orelse Ri =:= []) of
                true -> nil;
                false -> xa_air_ptw_build_root_twin(Ri, Env)
            end,
            case (Tw =:= nil orelse Tw =:= []) of
                true -> xa_air_ptw_root_apply(al_cdr(Fns), Roots, Env, al_cons(Fn, Acc), Extra);
                false ->
                    xa_air_ptw_root_apply(
                        al_cdr(Fns),
                        Roots,
                        Env,
                        al_cons(xa_air_ptw_wrap_orig(al_nth(0, Ri)), Acc),
                        al_cons(Tw, Extra)
                    )
            end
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

