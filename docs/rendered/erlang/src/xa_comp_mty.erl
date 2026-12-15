% [Alien pure view (erlang) | 158 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_mty_spec_p/1, xa_mty_marker_spec/1, xa_mty_legacy_inner_p/1, xa_mty_members_loop/3, xa_mty_members/2, xa_mty_nom/1, xa_mty_var_classes/2, xa_mty_nom_classes/2, xa_mty_base_classes/2, xa_mty_nt_classes/2, xa_mty_nt_cls_loop/3, xa_mty_nt_base_str/1, xa_mty_nt_may_p/4, xa_mty_nt_test_all_p/1, xa_mty_nt_rt_member/2, xa_mty_rt_nom_p/3, xa_mty_rt_nom_loop/2, xa_mty_nt_member_p/2, xa_mty_classes/2, xa_mty_atoms/4, xa_mty_has_any_p/1, xa_mty_pfx_p/2, xa_mty_has_inline_ref_p/1, xa_mty_strip_iref_eval/2, xa_mty_strip_iref_cont/2, xa_mty_ty_term/2, xa_mty_sub_p/3, xa_mty_holes_p/3, xa_mty_claim_p/2, xa_mty_exact_loop/2, xa_mty_field_types/2, xa_mty_exact_p/3, xa_mty_vecp_cls_p/1, xa_mty_vec_sym_p/3, xa_mty_hdr_mems_p/3, xa_mty_hdr_cls_p/2, xa_mty_hdr_kind/2, xa_mty_nom_may_p/4, xa_mty_str_may_p/4, xa_mty_recs_disjoint_p/3, xa_mty_lacks_req_p/2, xa_mty_sing_clash_p/3, xa_mty_tm_may_p/4, xa_mty_tm_covers_p/5, xa_mty_tms_may_p/4, xa_mty_tms_covers_p/5, xa_mty_ty_info/2, xa_mty_pat_rec_disjoint_p/4, xa_mty_omits_req_p/2, xa_mty_pat_key_clash_p/3, xa_mty_err/2, xa_mty_raw_disp/1, xa_mty_fmt/2, xa_mty_lit_may_p/2, xa_mty_sums_may_p/4, xa_mty_sum_may_p/4, xa_mty_sums_covers_p/4, xa_mty_sum_covers_p/4, xa_mty_sub_ok_p/3, xa_mty_ty_covers_all_p/3, xa_mty_covers_atoms_p/5, xa_mty_rec_fields_ok_p/3, xa_mty_all_listed_p/2, xa_mty_rec_covers_p/5, xa_mty_uncovered/5, xa_mty_any_may_p/4, xa_mty_atom_disp/3, xa_mty_chk_admissible/5, xa_mty_adm_loop/8, xa_mty_adm_bad_p/6, xa_mty_tms_forge_p/4, xa_mty_tm_forge_p/4, xa_mty_rec_fld_bad_p/3, xa_mty_rec_fld_loop/3, xa_mty_key_type/3, xa_mty_type_adm_bad_p/3, xa_mty_atoms_adm_bad_p/6, xa_mty_adm_hint/3, xa_mty_nt_tms_may_p/4, xa_mty_chk_nom_adm/6, xa_mty_nom_nt_hit/4, xa_mty_rec_nt_atom/4, xa_mty_nom_nt_atom/4, xa_mty_nom_forge_p/4, xa_mty_forge_p/5, xa_mty_payload_p/3, xa_mty_vars_payload_p/2, xa_mty_raw_struct_p/2, xa_mty_rigid_p/1, xa_mty_vec_forge_bad_p/4, xa_mty_vars_bad_p/6, xa_mty_flds_bad_p/4, xa_mty_vec_slots/3, xa_mty_rep_n/3, xa_mty_het_slots/4, xa_mty_slots_ok_p/3, xa_mty_slot_ok_p/3, xa_mty_rec_members/2, xa_mty_chk_rec_single/3, xa_mty_chk_rec_arm/7, xa_mty_chk_rec_opt_only/3, xa_mty_chk_reach/8, xa_mty_info_missing/2, xa_mty_gradual_any_p/2, xa_mty_chk_exhaust/6, xa_mty_chk_rec_arms/7, xa_mty_arm_loop/8, xa_mty_analyze/4, xa_mty_nt_over_nom/3, xa_mty_nt_over_loop/3, xa_mty_chk_nom_member/3, xa_mty_tag_var_info/2, xa_mty_chk_legacy_unk_nom/6, xa_mty_chk_legacy_and/4, xa_mty_chk_legacy_case_arms/5, xa_mty_chk_legacy_case/5, xa_mty_cx/2, xa_mty_res_idx/5, xa_mty_join_all/3, xa_mty_join_raw/3, xa_mty_join_fold/3, xa_mty_join_lossy_p/3, xa_mty_all_same_p/3, xa_mty_loose_p/2, xa_mty_open_or_inf_p/3, xa_mty_clip/5, xa_mty_clip_unk_eval/3, xa_mty_clip_unk_cont/3, xa_mty_chk_widen/3, xa_mty_same_adt_p/3, xa_mty_residual/3, xa_mty_chk_adm_at/3, xa_mty_chk_var_at/3, xa_mty_binder_type/4, xa_mty_open_adt/2, xa_mty_no_eff_params_p/1, xa_mty_nils/2, xa_mty_member_field/4, xa_mty_open_field/3, xa_mty_may_map_p/2, xa_mty_cls_map_p/1, xa_mty_unk_field/2, xa_mty_tp_field/3, xa_mty_nt_field/2, xa_mty_field_cands/7, xa_mty_filter_rec/5, xa_mty_field_type/6, xa_mty_nonnil/2, xa_mty_sync/4, xa_mty_msrc/5, xa_mty_eval_dflt/5, xa_mty_mor_slots/4, xa_mty_mor_add_cols/3, xa_mty_mor_fail_p/2, xa_mty_mor_loop/7, xa_mty_mor_join_cols/3, xa_mty_eval_mor/5, xa_mty_eval/6]).

%% Marker spec heads the checker types itself.
xa_mty_spec_p(Q) ->
    case (is_list(Q) andalso Q =/= []) of
        true ->
            case is_atom(al_car(Q)) of
                true ->
                    case (not al_null(al_car(Q))) of
                        true ->
                            xa_str_in(
                                al_str(al_car(Q)),
                                "__xa_many",
                                "__xa_mty",
                                "__xa_msrc",
                                "__xa_mexh",
                                "__xa_nn",
                                "__xa_mdflt",
                                "__xa_mfld",
                                "__xa_mchk",
                                "__xa_mor"
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Spec of a Wave-T18 marker `(__xa_uniq nil e nil (quote spec))` given its argument list, else nil.
xa_mty_marker_spec(Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_null(al_car(Args)) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args))) andalso
        al_null(al_nth(2, Args)) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Args)))) andalso
        al_null(al_cdr(al_cdr(al_cdr(al_cdr(Args)))))) of
        true ->
            Q = al_nth(3, Args),
            case ((is_list(Q) andalso Q =/= []) andalso
                (al_car(Q) =:= quote) andalso
                al_pairp(al_cdr(Q)) andalso
                al_truthy(xa_mty_spec_p(al_nth(1, Q)))) of
                true -> al_nth(1, Q);
                false -> nil
            end;
        false -> nil
    end.

%% True for a marker whose wrapped code the legacy mono pass types as written (a typed match chain, a field
%% default, or an or-pattern binder cascade); the other markers wrap compiler reads the legacy pass leaves unknown.
xa_mty_legacy_inner_p(Args) ->
    Spec = xa_mty_marker_spec(Args),
    case (is_list(Spec) andalso Spec =/= []) of
        true ->
            xa_str_in(al_str(al_car(Spec)), "__xa_mexh", "__xa_mdflt", "__xa_mor");
        false -> nil
    end.

%% Explicit-stack flattening of a type into its members: `or`, `?` and the two-sided fold union `("u" init ret)` (whose
%% value is either side) are spread, `?` adds `"nil"`; `any` is nil.
xa_mty_members_loop(Stk, Subst, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "?")) of
                true -> xa_mty_members_loop([al_nth(1, D) | al_cons("nil", Rem)], Subst, Acc);
                false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "or") andalso al_pairp(al_nth(1, D))) of
                    true -> xa_mty_members_loop(xa_append_fast(al_nth(1, D), Rem), Subst, Acc);
                    false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "u")) of
                        true -> xa_mty_members_loop([al_nth(1, D) | al_cons(al_nth(2, D), Rem)], Subst, Acc);
                        false -> case al_truthy(xa_air_h2l_bce_mem_p(D, Acc)) of
                            true -> xa_mty_members_loop(Rem, Subst, Acc);
                            false -> xa_mty_members_loop(Rem, Subst, al_cons(D, Acc))
                        end
                    end
                end
            end
    end.

%% Members of type `t0`.
xa_mty_members(T0, Subst) ->
    xa_mty_members_loop([T0], Subst, nil).

%% Nominal (struct or ADT) name a member denotes, else nil.
xa_mty_nom(M) ->
    case (is_list(M) andalso al_truthy(xa_typ_is_struct_p(M))) of
        true -> al_sub(M, 7, al_len(M));
        false -> case ((is_list(M) andalso M =/= []) andalso
            (al_car(M) =:= "g") andalso
            is_list(al_nth(1, M)) andalso
            al_null(xa_gtrec_name_p(al_nth(1, M))) andalso
            al_null(xa_str_in(al_nth(1, M), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future"))) of
            true -> al_nth(1, M);
            false -> nil
        end
    end.

%% Variant classes `"D:<variant>"` of an ADT's raw variant list.
xa_mty_var_classes(Rawvars, Acc) ->
    case (Rawvars =:= nil orelse Rawvars =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Rawvars),
            xa_mty_var_classes(
                al_cdr(Rawvars),
                al_cons(("D:" ++ string:lowercase(al_str(case (is_list(V) andalso V =/= []) of
                    true -> al_car(V);
                    false -> V
                end))), Acc)
            )
    end.

%% Classes of a nominal: one per variant for an ADT, `"S"` for a struct.
xa_mty_nom_classes(Nm, St0) ->
    Tm = xa_sb_get_val((" ?typmeta:" ++ Nm), St0),
    case ((is_list(Tm) andalso Tm =/= []) andalso al_truthy(al_nth(3, Tm))) of
        true -> xa_mty_var_classes(al_nth(2, Tm), nil);
        false -> ["S"]
    end.

%% Classes a base-type string occupies (`"__unk__"` is an opaque unknown value of any runtime class).
xa_mty_base_classes(M, St0) ->
    case (M =:= "__unk__") of
        true -> ["ANY"];
        false -> case al_truthy(xa_nt_code_p(M)) of
            true -> xa_mty_nt_classes(xa_nt_code_name(M), St0);
            false -> case al_truthy(xa_str_in(M, "i64", "fixnum")) of
                true -> ["FIX"];
                false -> case al_truthy(xa_str_in(M, "int", "integer")) of
                    true -> ["FIX", "BIG"];
                    false -> case al_truthy(xa_str_in(M, "num", "number")) of
                        true -> ["FIX", "BIG", "F64"];
                        false -> case (M =:= "f64") of
                            true -> ["F64"];
                            false -> case (M =:= "str") of
                                true -> ["STR"];
                                false -> case (M =:= "sym") of
                                    true -> ["SYM", "T"];
                                    false -> case al_truthy(xa_sym_lit_p(M)) of
                                        true -> [("SYM:" ++ xa_sym_lit_name(M))];
                                        false -> case (M =:= "bool") of
                                            true -> ["T", "NIL"];
                                            false -> case (M =:= "nil") of
                                                true -> ["NIL"];
                                                false -> case (M =:= "list") of
                                                    true -> ["NIL", "PAIR"];
                                                    false -> case (M =:= "pair") of
                                                        true -> ["PAIR"];
                                                        false -> case al_truthy(xa_str_in(M, "vec", "tuple")) of
                                                            true -> ["VEC"];
                                                            false -> case (M =:= "pvec") of
                                                                true -> ["PVEC"];
                                                                false -> case (M =:= "map") of
                                                                    true -> ["MAP"];
                                                                    false -> case al_truthy(xa_typ_is_struct_p(M)) of
                                                                        true -> xa_mty_nom_classes(al_sub(M, 7, al_len(M)), St0);
                                                                        false -> [("K:" ++ M)]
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

%% Classes of a newtype member: those of its erased base (a newtype has no runtime identity of its own), member by
%% member (`xa-nt-members` spreads a nullable or union base), so a newtype over a record is a map.
xa_mty_nt_classes(N, St0) ->
    xa_mty_nt_cls_loop(xa_nt_members(xa_nte_name_code(N, St0)), St0, nil).

%% Classes of erased base member codes `cs`; an unknown, parametric or compound member is `"ANY"`.
xa_mty_nt_cls_loop(Cs, St0, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false ->
            S = xa_mty_nt_base_str(al_car(Cs)),
            xa_mty_nt_cls_loop(
                al_cdr(Cs),
                St0,
                case (S =:= nil orelse S =:= []) of
                    true -> al_cons("ANY", Acc);
                    false -> xa_append_fast(xa_mty_base_classes(S, St0), Acc)
                end
            )
    end.

%% Base-type string the class and kind tables read for one erased newtype base member (a mono code): `i64` for the
%% fixnum code, `map` for a record, `tuple` for a tuple, the kind of a length-indexed vector; nil when unknown,
%% parametric, nullable or compound.
xa_mty_nt_base_str(C) ->
    case (C =:= 1) of
        true -> "i64";
        false -> case al_null(is_list(C)) of
            true -> nil;
            false -> case al_truthy(xa_typ_rec_code_p(C)) of
                true -> "map";
                false -> case al_truthy(xa_typ_is_tup_p(C)) of
                    true -> "tuple";
                    false -> case al_truthy(xa_typ_is_vecn_p(C)) of
                        true -> xa_typ_vecn_kind(C);
                        false -> case al_truthy(xa_typ_is_opt_p(C)) of
                            true -> nil;
                            false -> C
                        end
                    end
                end
            end
        end
    end.

%% Whether newtype pattern member `n` may accept class `cls`: exactly when its erased base's test does. The base test
%% sees the member's runtime value, so a newtype member is read through its own erased base; a base the runtime test
%% cannot check (`xa-mty-nt-test-all-p`) passes every value.
xa_mty_nt_may_p(N, M, Cls, Cx) ->
    C = xa_nte_name_code(N, al_nth(1, Cx)),
    Rm = xa_mty_nt_rt_member(M, al_nth(1, Cx)),
    case al_truthy(xa_mty_nt_test_all_p(C)) of
        true -> true;
        false -> case (C =:= 1) of
            true -> xa_mty_str_may_p("i64", Rm, Cls, Cx);
            false -> xa_mty_str_may_p(C, Rm, Cls, Cx)
        end
    end.

%% True when the runtime test of a newtype over erased base code `c` (`xa-nt-rep-test`) is `t`: the base has no
%% primitive guard and is no struct or ADT (a record, tuple, `bool`, nullable, union or parametric base).
xa_mty_nt_test_all_p(C) ->
    case (C =:= 1) of
        true -> nil;
        false -> case is_list(C) of
            true -> (al_null(xa_air_l_cmod_prim_guard_expr(v, C)) andalso al_null(xa_typ_is_struct_p(C)));
            false -> true
        end
    end.

%% Runtime view of a member for a base test: a newtype member (nominal code or generic term) carries no identity of
%% its own, so it reads as its erased base code (`P2` over struct `Pt` reads as `struct:pt`); other members are kept.
xa_mty_nt_rt_member(M, St0) ->
    case al_truthy(xa_mty_nt_member_p(M, St0)) of
        true ->
            xa_nte_name_code(
                case is_list(M) of
                    true -> xa_nt_code_name(M);
                    false -> al_nth(1, M)
                end,
                St0
            );
        false -> M
    end.

%% True when a value of member `m` may carry the runtime identity of struct or ADT `nm`, the member read through its
%% runtime view (`xa-mty-nt-rt-member`) with every nullable or union member of it spread (`xa-nt-members`), so a
%% newtype over `(? Pt)` or `(or Pt str)` carries `Pt` exactly as one over `Pt` does; an unknown base (`0`, a
%% parametric one included) may carry any.
xa_mty_rt_nom_p(M, Nm, St0) ->
    xa_mty_rt_nom_loop(xa_nt_members(xa_mty_nt_rt_member(M, St0)), Nm).

%% True when some member code of `cs` denotes the struct or ADT `nm` or is unknown.
xa_mty_rt_nom_loop(Cs, Nm) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false -> case ((al_car(Cs) =:= 0) orelse (xa_mty_nom(al_car(Cs)) =:= Nm)) of
            true -> true;
            false -> xa_mty_rt_nom_loop(al_cdr(Cs), Nm)
        end
    end.

%% True for a newtype member, a nominal code or a generic newtype term: it is erased to its base, so every test of
%% that base (a type, struct or variant pattern, a predicate) passes its values as it passes the base's own.
xa_mty_nt_member_p(M, St0) ->
    case xa_nt_code_p(M) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((is_list(M) andalso M =/= []) andalso
                (al_car(M) =:= "g") andalso
                is_list(al_nth(1, M)) andalso
                (not al_null(xa_nt_rep(al_nth(1, M), St0))))
    end.

%% Runtime classes of one member; unknown and parametric members are `"ANY"`.
xa_mty_classes(M, St0) ->
    case (M =:= nil orelse M =:= []) of
        true -> ["ANY"];
        false -> case is_list(M) of
            true -> xa_mty_base_classes(M, St0);
            false -> case ((is_list(M) andalso M =/= []) andalso ((al_car(M) =:= "g") orelse (al_car(M) =:= "m"))) of
                true -> Nm = al_nth(1, M),
                case (not al_null(xa_nt_rep(Nm, St0))) of
                    true -> xa_mty_nt_classes(Nm, St0);
                    false -> case al_truthy(xa_gtrec_name_p(Nm)) of
                        true -> ["R"];
                        false -> case (Nm =:= "list") of
                            true -> ["NIL", "PAIR"];
                            false -> case (Nm =:= "pair") of
                                true -> ["PAIR"];
                                false -> case al_truthy(xa_str_in(Nm, "vec", "tuple")) of
                                    true -> ["VEC"];
                                    false -> case (Nm =:= "pvec") of
                                        true -> ["PVEC"];
                                        false -> case (Nm =:= "map") of
                                            true -> ["MAP"];
                                            false -> case al_truthy(xa_str_in(Nm, "pid", "future")) of
                                                true -> [("K:" ++ Nm)];
                                                false -> xa_mty_nom_classes(Nm, St0)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "h")) of
                    true -> case (al_nth(1, M) =:= "vec") of
                        true -> ["VEC"];
                        false -> ["NIL", "PAIR"]
                    end;
                    false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "vn")) of
                        true -> case (al_nth(1, M) =:= "vec") of
                            true -> ["VEC"];
                            false -> [("K:" ++ al_nth(1, M))]
                        end;
                        false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "fn")) of
                            true -> ["K:fn"];
                            false -> ["ANY"]
                        end
                    end
                end
            end
        end
    end.

%% Atoms `(index . class)` of members `ms`.
xa_mty_atoms(Ms, I, St0, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mty_atoms(
                al_cdr(Ms),
                (I + 1),
                St0,
                xa_air_rt_qval_push_elems(xa_mty_classes(al_car(Ms), St0), I, Acc)
            )
    end.

%% True when an atom list holds an `"ANY"` atom.
xa_mty_has_any_p(Atoms) ->
    case (Atoms =:= nil orelse Atoms =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(Atoms)) =:= "ANY") of
            true -> true;
            false -> xa_mty_has_any_p(al_cdr(Atoms))
        end
    end.

%% True when string `s` starts with `pfx`.
xa_mty_pfx_p(S, Pfx) ->
    case is_list(S) of
        true ->
            case (al_len(S) >= al_len(Pfx)) of true -> string_eq_at(S, 0, Pfx); false -> nil end;
        false -> nil
    end.

%% True when any raw type on worklist `stk` (outside quotes) contains an inline refinement spec `(Base binder pred ...)`.
xa_mty_has_inline_ref_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xa_mty_has_inline_ref_p(al_cdr(Stk));
            false -> case (xa_mpat_hn(al_car(Stk)) =:= "quote") of
                true -> xa_mty_has_inline_ref_p(al_cdr(Stk));
                false -> case al_truthy(xa_mpat_refine_form_p(al_car(Stk))) of
                    true -> true;
                    false -> case al_truthy(xa_asm_proper_list_p(al_car(Stk))) of
                        true -> xa_mty_has_inline_ref_p(xa_append_fast(al_cdr(al_car(Stk)), al_cdr(Stk)));
                        false -> xa_mty_has_inline_ref_p(al_cdr(Stk))
                    end
                end
            end
        end
    end.

%% Explicit-stack stripper replacing inline refinement specs `(Base binder pred ...)` with `Base` (outside quotes).
xa_mty_strip_iref_eval(Rt, Kstk) ->
    case al_null((is_list(Rt) andalso Rt =/= [])) of
        true -> xa_mty_strip_iref_cont(Rt, Kstk);
        false -> case (xa_mpat_hn(Rt) =:= "quote") of
            true -> xa_mty_strip_iref_cont(Rt, Kstk);
            false -> case al_truthy(xa_mpat_refine_form_p(Rt)) of
                true -> xa_mty_strip_iref_cont(al_car(Rt), Kstk);
                false -> case (al_truthy(xa_asm_proper_list_p(Rt)) andalso al_pairp(al_cdr(Rt))) of
                    true -> xa_mty_strip_iref_eval(al_nth(1, Rt), al_cons([[al_car(Rt)], al_cdr(al_cdr(Rt))], Kstk));
                    false -> xa_mty_strip_iref_cont(Rt, Kstk)
                end
            end
        end
    end.

%% Continuation step of `xa-mty-strip-iref-eval` rebuilding stripped compound raw types.
xa_mty_strip_iref_cont(Val, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Ndone = al_cons(Val, al_nth(0, Fr)),
            Todo = al_nth(1, Fr),
            case (is_list(Todo) andalso Todo =/= []) of
                true -> xa_mty_strip_iref_eval(al_car(Todo), al_cons([Ndone, al_cdr(Todo)], al_cdr(Kstk)));
                false -> xa_mty_strip_iref_cont(lists:reverse(Ndone), al_cdr(Kstk))
            end
    end.

%% Evaluates a raw pattern type into `(term . refined-p)`; the expander wraps types naming a refined alias in
%% `(__xa_refined T)`, and inline refinement specs `(Base binder pred ...)` strip to `Base` while marking `refined-p`.
xa_mty_ty_term(Rawt, Cx) ->
    case (xa_mpat_hn(Rawt) =:= "__xa_refined") of
        true -> al_cons(xa_gtyp_deref(xa_gtyp_raw_eval(al_nth(1, Rawt), al_nth(2, Cx), al_nth(1, Cx), nil), nil), true);
        false -> case al_truthy(xa_mty_has_inline_ref_p([Rawt])) of
            true -> al_cons(xa_gtyp_deref(
    xa_gtyp_raw_eval(xa_mty_strip_iref_eval(Rawt, nil), al_nth(2, Cx), al_nth(1, Cx), nil),
    nil
), true);
            false -> [xa_gtyp_deref(xa_gtyp_raw_eval(Rawt, al_nth(2, Cx), al_nth(1, Cx), nil), nil)]
        end
    end.

%% True when member `m` is statically a subtype of `tm`. `any` is never a subtype of a narrower type, and neither is a
%% member with an `any` hole (`(vec any)`, `(fn (any) i64)`) unless it equals `tm`: gradual unification would accept
%% it, but the runtime test checks no element, so the pattern would launder `any` into the narrower type.
xa_mty_sub_p(M, Tm, Cx) ->
    case ((Tm =:= nil orelse Tm =:= []) orelse al_truthy(xa_gtyp_ea_p(Tm))) of
        true -> true;
        false -> case ((M =:= nil orelse M =:= []) orelse al_truthy(xa_gtyp_ea_p(M)) orelse (M =:= "__unk__")) of
            true -> nil;
            false -> case (M =:= Tm) of
                true -> true;
                false -> case al_truthy(xa_mty_holes_p([M], al_nth(0, Cx), 0)) of
                    true -> nil;
                    false -> (not al_null(al_car(xa_gtyp_unify_one(M, Tm, al_nth(3, Cx)))))
                end
            end
        end
    end.

%% True when a type term holds an `any` (nil), heterogeneous (`"__het__"`) or unresolved variable slot below its top
%% level (a length-indexed vector's element included), or is a bare container (`vec`, `list`, `map`, `fn`, ...)
%% whose elements are unknown.
xa_mty_holes_p(Stk, Subst, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 4096)) of
        true -> nil;
        false ->
            D = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case ((N > 0) andalso (D =:= nil orelse D =:= [])) of
                true -> true;
                false -> case ((is_list(D) andalso D =/= []) andalso
                    al_truthy(xa_str_in(al_car(D), "g", "h", "m")) andalso
                    al_pairp(al_cdr(D)) andalso
                    al_pairp(al_cdr(al_cdr(D)))) of
                    true -> case (al_truthy(xa_air_dual_str_mem_p(nil, al_nth(2, D))) orelse
                        al_truthy(xa_air_dual_str_mem_p("__het__", al_nth(2, D)))) of
                        true -> true;
                        false -> xa_mty_holes_p(xa_append_fast(al_nth(2, D), Rem), Subst, (N + 1))
                    end;
                    false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "fn")) of
                        true -> case (al_truthy(xa_air_dual_str_mem_p(nil, al_nth(1, D))) orelse al_null(al_nth(2, D))) of
                            true -> true;
                            false -> xa_mty_holes_p(al_cons(al_nth(2, D), xa_append_fast(al_nth(1, D), Rem)), Subst, (N + 1))
                        end;
                        false -> case al_truthy(xa_gtyp_vn_p(D)) of
                            true -> case (al_null(xa_gtyp_deref(al_nth(2, D), Subst)) orelse (al_nth(2, D) =:= "__het__")) of
                                true -> true;
                                false -> xa_mty_holes_p(al_cons(al_nth(2, D), Rem), Subst, (N + 1))
                            end;
                            false -> case ((is_list(D) andalso D =/= []) andalso al_truthy(xa_str_in(al_car(D), "?", "or", "u"))) of
                                true -> xa_mty_holes_p(xa_append_fast(xa_mty_members(D, Subst), Rem), Subst, (N + 1));
                                false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "uv")) of
                                    true -> true;
                                    false -> case (is_list(D) andalso
                                        al_truthy(xa_str_in(D, "vec", "list", "map", "pvec", "pair", "tuple", "fn", "pid", "future"))) of
                                        true -> true;
                                        false -> xa_mty_holes_p(Rem, Subst, (N + 1))
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when a type carries an effect claim of either polarity (what a runtime test cannot check).
xa_mty_claim_p(T0, Subst) ->
    case xa_gtyp_eff_claim_pol_p([al_cons(T0, true)], Subst, 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_gtyp_eff_claim_pol_p([[T0]], Subst, 0)
    end.

%% Explicit-stack exactness: passing the emitted test implies membership. Scalars, strict `bool`, singletons,
%% `any`, bare containers and monomorphic nominals are exact; records are exact when closed or anonymously open
%% with exact fields; parameterized types and row-variable records are not. A nominal's header test still passes a
%% plain vector or tuple forging its header, judged member by member (`xa-mty-forge-p`).
xa_mty_exact_loop(Stk, Cx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            D = xa_gtyp_deref(al_car(Stk), al_nth(0, Cx)),
            Rem = al_cdr(Stk),
            case (D =:= nil orelse D =:= []) of
                true -> xa_mty_exact_loop(Rem, Cx);
                false -> case ((is_list(D) andalso D =/= []) andalso al_truthy(xa_str_in(al_car(D), "?", "or", "u"))) of
                    true -> xa_mty_exact_loop(xa_append_fast(xa_mty_members(D, al_nth(0, Cx)), Rem), Cx);
                    false -> case al_truthy(xa_nt_code_p(D)) of
                        true -> nil;
                        false -> case ((is_list(D) andalso D =/= []) andalso
                            (al_car(D) =:= "g") andalso
                            (not al_null(xa_nt_rep(al_nth(1, D), al_nth(1, Cx))))) of
                            true -> nil;
                            false -> case is_list(D) of
                                true -> case al_truthy(xa_typ_is_struct_p(D)) of
                                    true ->
                                        Tm = xa_sb_get_val((" ?typmeta:" ++ al_sub(D, 7, al_len(D))), al_nth(1, Cx)),
                                        case ((Tm =:= nil orelse Tm =:= []) orelse (al_nth(0, Tm) =:= 0)) of
                                            true -> xa_mty_exact_loop(Rem, Cx);
                                            false -> nil
                                        end;
                                    false -> xa_mty_exact_loop(Rem, Cx)
                                end;
                                false -> case ((is_list(D) andalso D =/= []) andalso
                                    (al_car(D) =:= "g") andalso
                                    al_truthy(xa_gtrec_name_p(al_nth(1, D)))) of
                                    true -> Fv = xa_gtrec_flat(D, al_nth(0, Cx)),
                                    case al_null(xa_gtrec_f_row(Fv)) of
                                        true -> xa_mty_exact_loop(xa_mty_field_types(xa_gtrec_f_fields(Fv), Rem), Cx);
                                        false -> nil
                                    end;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Pushes the types of record fields onto a worklist.
xa_mty_field_types(Fs, Rem) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Rem;
        false -> xa_mty_field_types(al_cdr(Fs), al_cons(al_nth(2, al_car(Fs)), Rem))
    end.

%% Exactness of a pattern type term (claims make any type inexact).
xa_mty_exact_p(Tm, Refined, Cx) ->
    case (Refined =:= nil orelse Refined =:= []) of
        true ->
            case al_null(xa_mty_claim_p(Tm, al_nth(0, Cx))) of
                true ->
                    xa_mty_exact_loop([Tm], Cx);
                false -> nil
            end;
        false -> nil
    end.

%% Classes the plain-vector predicate `vecp` passes.
xa_mty_vecp_cls_p(Cls) ->
    case (Cls =:= "VEC") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Cls =:= "S") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Cls =:= "PVEC") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_mty_pfx_p(Cls, "D:")
                    end
            end
    end.

%% True when a vector member's slot 0 may hold the header of a nominal of header kind `hk` (`xa-mty-hdr-kind`), so a
%% forged value of it may hide in it: some member of the slot's type has a runtime class such a header may occupy
%% (`xa-mty-hdr-cls-p`), an erased newtype (`Tag0` over `i64`, `(Wrap i64)`, one over `(? i64)`) read through its base
%% as `xa-mty-classes` reads it, since its values are the base's own. A newtype member over a vector carries type
%% arguments, not slots, so it may hold one.
xa_mty_vec_sym_p(M, Hk, Cx) ->
    case ((is_list(M) andalso M =/= []) andalso
        (al_car(M) =:= "g") andalso
        al_pairp(al_nth(2, M)) andalso
        al_null(xa_mty_nt_member_p(M, al_nth(1, Cx)))) of
        true -> xa_mty_hdr_mems_p(xa_mty_members(al_car(al_nth(2, M)), al_nth(0, Cx)), Hk, al_nth(1, Cx));
        false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "vn") andalso (al_nth(1, M) =:= "vec")) of
            true -> xa_mty_hdr_mems_p(xa_mty_members(al_nth(2, M), al_nth(0, Cx)), Hk, al_nth(1, Cx));
            false -> true
        end
    end.

%% True when some member of `ms` may hold a header of kind `hk`: a heterogeneous slot, or one whose runtime classes may.
xa_mty_hdr_mems_p(Ms, Hk, St0) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case ((al_car(Ms) =:= "__het__") orelse
            al_truthy(xa_mty_hdr_cls_p(xa_mty_classes(al_car(Ms), St0), Hk))) of
            true -> true;
            false -> xa_mty_hdr_mems_p(al_cdr(Ms), Hk, St0)
        end
    end.

%% True when class list `cs` holds a class a header of kind `hk` may occupy: an unknown value, a symbol (`t` and
%% singletons included) for a struct's tag (`"S"`), an integer for an ADT's variant tag (`"D"`), either for `"B"`.
xa_mty_hdr_cls_p(Cs, Hk) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false -> case ((al_car(Cs) =:= "ANY") orelse
            ((not (Hk =:= "D")) andalso
                (al_truthy(xa_str_in(al_car(Cs), "SYM", "T")) orelse
                    al_truthy(xa_mty_pfx_p(al_car(Cs), "SYM:")))) orelse
            ((not (Hk =:= "S")) andalso al_truthy(xa_str_in(al_car(Cs), "FIX", "BIG")))) of
            true -> true;
            false -> xa_mty_hdr_cls_p(al_cdr(Cs), Hk)
        end
    end.

%% Header kind of nominal `nm`, as its emitted tests compare slot 0 with `eq`: `"S"` for a struct (its tag symbol),
%% `"D"` for an ADT (an integer variant tag), `"B"` (both) when the nominal is unknown.
xa_mty_hdr_kind(Nm, Cx) ->
    Tm = xa_sb_get_val((" ?typmeta:" ++ Nm), al_nth(1, Cx)),
    case al_null((is_list(Tm) andalso Tm =/= [])) of
        true -> "B";
        false -> case al_truthy(al_nth(3, Tm)) of
            true -> "D";
            false -> "S"
        end
    end.

%% Nominal predicate inclusion: the nominal's own atoms (a newtype member read through its erased base, as the
%% runtime test sees it), plus plain vectors that may hold its header (forgeries).
xa_mty_nom_may_p(Nm, M, Cls, Cx) ->
    case case (Cls =:= "VEC") of
        true ->
            xa_mty_vec_sym_p(M, xa_mty_hdr_kind(Nm, Cx), Cx);
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_mty_rt_nom_p(M, Nm, al_nth(1, Cx))) of
                true ->
                    case (Cls =:= "S") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_mty_pfx_p(Cls, "D:")
                    end;
                false -> nil
            end
    end.

%% Predicate inclusion for a base-type string member `tm` of a pattern type.
xa_mty_str_may_p(Tm, M, Cls, Cx) ->
    case al_truthy(xa_nt_code_p(Tm)) of
        true -> xa_mty_nt_may_p(xa_nt_code_name(Tm), M, Cls, Cx);
        false -> case al_truthy(xa_str_in(Tm, "i64", "fixnum")) of
            true -> (Cls =:= "FIX");
            false -> case al_truthy(xa_str_in(Tm, "int", "integer")) of
                true -> xa_str_in(Cls, "FIX", "BIG");
                false -> case al_truthy(xa_str_in(Tm, "num", "number")) of
                    true -> xa_str_in(Cls, "FIX", "BIG", "F64");
                    false -> case (Tm =:= "f64") of
                        true -> (Cls =:= "F64");
                        false -> case (Tm =:= "str") of
                            true -> (Cls =:= "STR");
                            false -> case (Tm =:= "sym") of
                                true -> case (Cls =:= "SYM") of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case (Cls =:= "T") of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                xa_mty_pfx_p(Cls, "SYM:")
                                        end
                                end;
                                false -> case al_truthy(xa_sym_lit_p(Tm)) of
                                    true -> ((Cls =:= "SYM") orelse (Cls =:= ("SYM:" ++ xa_sym_lit_name(Tm))));
                                    false -> case (Tm =:= "bool") of
                                        true -> xa_str_in(Cls, "T", "NIL");
                                        false -> case (Tm =:= "nil") of
                                            true -> (Cls =:= "NIL");
                                            false -> case (Tm =:= "list") of
                                                true -> xa_str_in(Cls, "NIL", "PAIR");
                                                false -> case (Tm =:= "pair") of
                                                    true -> (Cls =:= "PAIR");
                                                    false -> case al_truthy(xa_str_in(Tm, "vec", "tuple")) of
                                                        true -> xa_mty_vecp_cls_p(Cls);
                                                        false -> case (Tm =:= "pvec") of
                                                            true -> (Cls =:= "PVEC");
                                                            false -> case (Tm =:= "map") of
                                                                true -> xa_str_in(Cls, "MAP", "R");
                                                                false -> case al_truthy(xa_typ_is_struct_p(Tm)) of
                                                                    true -> xa_mty_nom_may_p(al_sub(Tm, 7, al_len(Tm)), M, Cls, Cx);
                                                                    false -> (Cls =:= ("K:" ++ Tm))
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

%% True when a record type member `tm` and a record member `m` are provably disjoint: a closed side lacks a key the
%% other requires, or a shared key carries two different singleton symbol types.
xa_mty_recs_disjoint_p(Tm, M, Cx) ->
    A = xa_gtrec_flat(Tm, al_nth(0, Cx)),
    B = xa_gtrec_flat(M, al_nth(0, Cx)),
    case xa_mty_lacks_req_p(xa_gtrec_f_fields(A), B) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_mty_lacks_req_p(xa_gtrec_f_fields(B), A) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_mty_sing_clash_p(xa_gtrec_f_fields(A), xa_gtrec_f_fields(B), al_nth(0, Cx))
            end
    end.

%% True when closed record view `fv` lacks a key that field list `fs` requires.
xa_mty_lacks_req_p(Fs, Fv) ->
    case al_truthy(xa_gtrec_f_open(Fv)) of
        true -> nil;
        false -> case (Fs =:= nil orelse Fs =:= []) of
            true -> nil;
            false -> case (al_truthy(al_nth(1, al_car(Fs))) andalso
                al_null(xa_air_opt_bw_head_group(xa_gtrec_f_fields(Fv), al_car(al_car(Fs))))) of
                true -> true;
                false -> xa_mty_lacks_req_p(al_cdr(Fs), Fv)
            end
        end
    end.

%% True when some key of `as` and `bs` has two different singleton symbol types.
xa_mty_sing_clash_p(As, Bs, Subst) ->
    case (As =:= nil orelse As =:= []) of
        true -> nil;
        false ->
            F = al_car(As),
            G = xa_air_opt_bw_head_group(Bs, al_car(F)),
            X = xa_gtyp_deref(al_nth(2, F), Subst),
            Y = case (G =:= nil orelse G =:= []) of
                true -> nil;
                false -> xa_gtyp_deref(al_nth(2, G), Subst)
            end,
            case (al_truthy(xa_sym_lit_p(X)) andalso al_truthy(xa_sym_lit_p(Y)) andalso (not (X =:= Y))) of
                true -> true;
                false -> xa_mty_sing_clash_p(al_cdr(As), Bs, Subst)
            end
    end.

%% Predicate inclusion for one member `tm` of a pattern type against atom `(m . cls)`.
xa_mty_tm_may_p(Tm, M, Cls, Cx) ->
    case al_truthy(xa_trdyn_mty_opaque_p(Tm, M)) of
        true -> xa_mty_err(Cx, ("dyn values are opaque; call a trait method of " ++ xa_trdyn_mty_trait(M)));
        false -> case (Tm =:= nil orelse Tm =:= []) of
            true -> true;
            false -> case (Cls =:= "ANY") of
                true -> true;
                false -> case is_list(Tm) of
                    true -> xa_mty_str_may_p(Tm, M, Cls, Cx);
                    false -> case ((is_list(Tm) andalso Tm =/= []) andalso (al_car(Tm) =:= "g")) of
                        true -> Nm = al_nth(1, Tm),
                        case al_truthy(xa_gtrec_name_p(Nm)) of
                            true -> ((Cls =:= "MAP") orelse ((Cls =:= "R") andalso al_null(xa_mty_recs_disjoint_p(Tm, M, Cx))));
                            false -> case (Nm =:= "list") of
                                true -> xa_str_in(Cls, "NIL", "PAIR");
                                false -> case (Nm =:= "pair") of
                                    true -> (Cls =:= "PAIR");
                                    false -> case al_truthy(xa_str_in(Nm, "vec", "tuple")) of
                                        true -> xa_mty_vecp_cls_p(Cls);
                                        false -> case (Nm =:= "pvec") of
                                            true -> (Cls =:= "PVEC");
                                            false -> case (Nm =:= "map") of
                                                true -> xa_str_in(Cls, "MAP", "R");
                                                false -> case al_truthy(xa_str_in(Nm, "pid", "future")) of
                                                    true -> (Cls =:= ("K:" ++ Nm));
                                                    false -> case (not al_null(xa_nt_rep(Nm, al_nth(1, Cx)))) of
                                                        true -> xa_mty_nt_may_p(Nm, M, Cls, Cx);
                                                        false -> xa_mty_nom_may_p(Nm, M, Cls, Cx)
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end;
                        false -> case ((is_list(Tm) andalso Tm =/= []) andalso (al_car(Tm) =:= "vn")) of
                            true -> case (al_nth(1, Tm) =:= "vec") of
                                true -> xa_mty_vecp_cls_p(Cls);
                                false -> (Cls =:= ("K:" ++ al_nth(1, Tm)))
                            end;
                            false -> case ((is_list(Tm) andalso Tm =/= []) andalso (al_car(Tm) =:= "fn")) of
                                true -> (Cls =:= "K:fn");
                                false -> true
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when every value of atom `(m . cls)` passes member `tm`'s test and is a value of `tm` (`ex`: `t` exact,
%% `nil` non-refined inexact, `'ref` refined alias or inline refinement). Exactness never covers a newtype member,
%% and a refined pattern whose predicate was erased never covers any atom.
xa_mty_tm_covers_p(Tm, M, Cls, Ex, Cx) ->
    case (Ex =:= ref) of
        true -> nil;
        false -> case (Tm =:= nil orelse Tm =:= []) of
            true -> true;
            false -> case (Cls =:= "ANY") of
                true -> nil;
                false -> case al_null(xa_mty_tm_may_p(Tm, M, Cls, Cx)) of
                    true -> nil;
                    false -> case (Cls =:= "R") of
                        true -> xa_mty_sub_p(M, Tm, Cx);
                        false -> case ((Cls =:= "SYM") andalso al_truthy(xa_sym_lit_p(Tm))) of
                            true -> nil;
                            false -> case ((Cls =:= "VEC") andalso (not al_null(xa_mty_nom(Tm)))) of
                                true -> nil;
                                false -> case ((Cls =:= "MAP") andalso
                                    (is_list(Tm) andalso Tm =/= []) andalso
                                    (al_car(Tm) =:= "g") andalso
                                    al_truthy(xa_gtrec_name_p(al_nth(1, Tm)))) of
                                    true -> nil;
                                    false -> case ((Ex =:= true) andalso al_null(xa_mty_nt_member_p(M, al_nth(1, Cx)))) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xa_mty_sub_p(M, Tm, Cx)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when some member of `tms` satisfies `xa-mty-tm-may-p`.
xa_mty_tms_may_p(Tms, M, Cls, Cx) ->
    case (Tms =:= nil orelse Tms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_mty_tm_may_p(al_car(Tms), M, Cls, Cx)) of
            true -> true;
            false -> xa_mty_tms_may_p(al_cdr(Tms), M, Cls, Cx)
        end
    end.

%% True when some member of `tms` covers the atom.
xa_mty_tms_covers_p(Tms, M, Cls, Ex, Cx) ->
    case (Tms =:= nil orelse Tms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_mty_tm_covers_p(al_car(Tms), M, Cls, Ex, Cx)) of
            true -> true;
            false -> xa_mty_tms_covers_p(al_cdr(Tms), M, Cls, Ex, Cx)
        end
    end.

%% `(members . exactness)` of a raw pattern type (`'ref` when refined, else `t`/`nil`).
xa_mty_ty_info(Rawt, Cx) ->
    Tr = xa_mty_ty_term(Rawt, Cx),
    al_cons(xa_mty_members(al_car(Tr), al_nth(0, Cx)), case al_truthy(al_cdr(Tr)) of
    true -> ref;
    false -> xa_mty_exact_p(al_car(Tr), nil, Cx)
end).

%% True when a record pattern summary (fields `fs`, closed flag) can never match record member `m`.
xa_mty_pat_rec_disjoint_p(Closed, Fs, M, Cx) ->
    Fv = xa_gtrec_flat(M, al_nth(0, Cx)),
    case case al_truthy(Closed) of
        true ->
            xa_mty_omits_req_p(xa_gtrec_f_fields(Fv), Fs);
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_mty_pat_key_clash_p(Fs, Fv, Cx)
    end.

%% True when a closed pattern's field summaries `fs` omit a required key of record fields `rfs`.
xa_mty_omits_req_p(Rfs, Fs) ->
    case (Rfs =:= nil orelse Rfs =:= []) of
        true -> nil;
        false -> case (al_truthy(al_nth(1, al_car(Rfs))) andalso al_null(assoc(al_car(al_car(Rfs)), Fs))) of
            true -> true;
            false -> xa_mty_omits_req_p(al_cdr(Rfs), Fs)
        end
    end.

%% True when a required pattern key is missing from a closed record, or a singleton literal sub-pattern meets a
%% different singleton field type.
xa_mty_pat_key_clash_p(Fs, Fv, Cx) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false ->
            Pf = al_car(Fs),
            Rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(Fv), al_car(Pf)),
            Sub = al_nth(2, Pf),
            Ft = case (Rf =:= nil orelse Rf =:= []) of
                true -> nil;
                false -> xa_gtyp_deref(al_nth(2, Rf), al_nth(0, Cx))
            end,
            case ((Rf =:= nil orelse Rf =:= []) andalso
                al_null(xa_gtrec_f_open(Fv)) andalso
                (al_nth(1, Pf) =:= "req")) of
                true -> true;
                false -> case ((al_car(Sub) =:= "sym") andalso
                    al_truthy(xa_sym_lit_p(Ft)) andalso
                    (not (Ft =:= ("sym:" ++ al_nth(1, Sub))))) of
                    true -> true;
                    false -> xa_mty_pat_key_clash_p(al_cdr(Fs), Fv, Cx)
                end
            end
    end.

%% Raises a checker diagnostic in the current function.
xa_mty_err(Cx, Msg) ->
    error(("Type error in " ++ (al_nth(4, Cx) ++ (": " ++ Msg)))).

%% Display of a raw pattern type (a refined alias shows its own name).
xa_mty_raw_disp(Rawt) ->
    case ((xa_mpat_hn(Rawt) =:= "__xa_refined") andalso
        al_pairp(al_cdr(al_cdr(Rawt))) andalso
        is_list(al_nth(2, Rawt))) of
        true -> al_nth(2, Rawt);
        false -> format_sexp(Rawt)
    end.

%% Display of a checker type term.
xa_mty_fmt(T0, Cx) ->
    case (T0 =:= nil orelse T0 =:= []) of
        true -> "any";
        false -> xa_gtyp_fmt_eval(T0, al_nth(0, Cx), nil)
    end.

%% Predicate inclusion for a literal pattern of kind `k`.
xa_mty_lit_may_p(K, Cls) ->
    case (K =:= "str") of
        true -> (Cls =:= "STR");
        false -> case (K =:= "fix") of
            true -> (Cls =:= "FIX");
            false -> case (K =:= "big") of
                true -> (Cls =:= "BIG");
                false -> case (K =:= "f64") of
                    true -> (Cls =:= "F64");
                    false -> case (K =:= "vec") of
                        true -> xa_mty_vecp_cls_p(Cls);
                        false -> true
                    end
                end
            end
        end
    end.

%% True when some summary of `ss` may match the atom.
xa_mty_sums_may_p(Ss, M, Cls, Cx) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> nil;
        false -> case al_truthy(xa_mty_sum_may_p(al_car(Ss), M, Cls, Cx)) of
            true -> true;
            false -> xa_mty_sums_may_p(al_cdr(Ss), M, Cls, Cx)
        end
    end.

%% True when a value of atom `(m . cls)` may match an arm with summary `s`.
xa_mty_sum_may_p(S, M, Cls, Cx) ->
    K = al_car(S),
    case (K =:= "or") of
        true -> xa_mty_sums_may_p(al_nth(1, S), M, Cls, Cx);
        false -> case (K =:= "w") of
            true -> true;
            false -> case (Cls =:= "ANY") of
                true -> true;
                false -> case (K =:= "nil") of
                    true -> (Cls =:= "NIL");
                    false -> case (K =:= "t") of
                        true -> (Cls =:= "T");
                        false -> case (K =:= "sym") of
                            true -> ((Cls =:= "SYM") orelse (Cls =:= ("SYM:" ++ al_nth(1, S))));
                            false -> case (K =:= "lit") of
                                true -> xa_mty_lit_may_p(al_nth(1, S), Cls);
                                false -> case (K =:= "pair") of
                                    true -> (Cls =:= "PAIR");
                                    false -> case (K =:= "vec") of
                                        true -> xa_mty_vecp_cls_p(Cls);
                                        false -> case (K =:= "ty") of
                                            true -> xa_mty_tms_may_p(al_car(xa_mty_ty_info(al_nth(1, S), Cx)), M, Cls, Cx);
                                            false -> case (K =:= "rec") of
                                                true -> ((Cls =:= "MAP") orelse
                                                    ((Cls =:= "R") andalso al_null(xa_mty_pat_rec_disjoint_p(al_nth(1, S), al_nth(2, S), M, Cx))));
                                                false -> case (K =:= "var") of
                                                    true -> case case (Cls =:= "VEC") of true -> xa_mty_vec_sym_p(M, "D", Cx); false -> nil end of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            case (Cls =:= ("D:" ++ al_nth(2, S))) of
                                                                true ->
                                                                    xa_mty_rt_nom_p(M, al_nth(1, S), al_nth(1, Cx));
                                                                false -> nil
                                                            end
                                                    end;
                                                    false -> case (K =:= "struct") of
                                                        true -> case case (Cls =:= "VEC") of true -> xa_mty_vec_sym_p(M, "S", Cx); false -> nil end of
                                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                            _ ->
                                                                case (Cls =:= "S") of true -> xa_mty_rt_nom_p(M, al_nth(1, S), al_nth(1, Cx)); false -> nil end
                                                        end;
                                                        false -> true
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

%% True when some summary of `ss` covers the atom.
xa_mty_sums_covers_p(Ss, M, Cls, Cx) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> nil;
        false -> case al_truthy(xa_mty_sum_covers_p(al_car(Ss), M, Cls, Cx)) of
            true -> true;
            false -> xa_mty_sums_covers_p(al_cdr(Ss), M, Cls, Cx)
        end
    end.

%% True when every value of atom `(m . cls)` matches an (unguarded) arm with summary `s`.
xa_mty_sum_covers_p(S, M, Cls, Cx) ->
    K = al_car(S),
    case (K =:= "or") of
        true -> xa_mty_sums_covers_p(al_nth(1, S), M, Cls, Cx);
        false -> case (K =:= "w") of
            true -> true;
            false -> case (K =:= "nil") of
                true -> (Cls =:= "NIL");
                false -> case (K =:= "t") of
                    true -> (Cls =:= "T");
                    false -> case (K =:= "sym") of
                        true -> (Cls =:= ("SYM:" ++ al_nth(1, S)));
                        false -> case (K =:= "pair") of
                            true -> case al_truthy(al_nth(1, S)) of true -> (Cls =:= "PAIR"); false -> nil end;
                            false -> case (K =:= "ty") of
                                true -> case al_truthy(al_nth(2, S)) of
                                    true ->
                                        begin
                                            Ti = xa_mty_ty_info(al_nth(1, S), Cx),
                                            xa_mty_tms_covers_p(al_car(Ti), M, Cls, al_cdr(Ti), Cx)
                                        end;
                                    false -> nil
                                end;
                                false -> case (K =:= "rec") of
                                    true -> xa_mty_rec_covers_p(al_nth(1, S), al_nth(2, S), M, Cls, Cx);
                                    false -> case (K =:= "var") of
                                        true -> case al_truthy(al_nth(3, S)) of
                                            true ->
                                                ((Cls =:= ("D:" ++ al_nth(2, S))) andalso (xa_mty_nom(M) =:= al_nth(1, S)));
                                            false -> nil
                                        end;
                                        false -> case (K =:= "struct") of
                                            true -> case al_truthy(al_nth(2, S)) of
                                                true ->
                                                    ((Cls =:= "S") andalso (xa_mty_nom(M) =:= al_nth(1, S)));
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
    end.

%% True when a record field sub-pattern summary accepts every value of field type `ft`.
xa_mty_sub_ok_p(Sub, Ft, Cx) ->
    D = xa_gtyp_deref(Ft, al_nth(0, Cx)),
    case (al_car(Sub) =:= "w") of
        true -> true;
        false -> case (al_car(Sub) =:= "sym") of
            true -> (D =:= ("sym:" ++ al_nth(1, Sub)));
            false -> case (al_car(Sub) =:= "nil") of
                true -> (D =:= "nil");
                false -> case (al_car(Sub) =:= "rec") of
                    true -> case al_truthy(xa_gtrec_term_p(D)) of
                        true ->
                            xa_mty_rec_covers_p(al_nth(1, Sub), al_nth(2, Sub), D, "R", Cx);
                        false -> nil
                    end;
                    false -> case (al_car(Sub) =:= "ty") of
                        true -> case al_truthy(al_nth(2, Sub)) of
                            true ->
                                xa_mty_ty_covers_all_p(al_nth(1, Sub), D, Cx);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when type pattern `rawt` covers every atom of type `d` (a nested type pattern on a record field).
xa_mty_ty_covers_all_p(Rawt, D, Cx) ->
    Ti = xa_mty_ty_info(Rawt, Cx),
    Ms = xa_mty_members(D, al_nth(0, Cx)),
    xa_mty_covers_atoms_p(xa_mty_atoms(Ms, 0, al_nth(1, Cx), nil), Ms, al_car(Ti), al_cdr(Ti), Cx).

%% True when every atom is covered by some member of `tms`.
xa_mty_covers_atoms_p(Atoms, Ms, Tms, Ex, Cx) ->
    case (Atoms =:= nil orelse Atoms =:= []) of
        true -> true;
        false -> case al_truthy(xa_mty_tms_covers_p(Tms, al_nth(al_car(al_car(Atoms)), Ms), al_cdr(al_car(Atoms)), Ex, Cx)) of
            true -> xa_mty_covers_atoms_p(al_cdr(Atoms), Ms, Tms, Ex, Cx);
            false -> nil
        end
    end.

%% True when every pattern field summary matches every value of record view `fv`.
xa_mty_rec_fields_ok_p(Fs, Fv, Cx) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false ->
            Pf = al_car(Fs),
            Mode = al_nth(1, Pf),
            Rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(Fv), al_car(Pf)),
            Ok = case (Rf =:= nil orelse Rf =:= []) of
                true -> ((Mode =:= "dflt") orelse
                    ((Mode =:= "opt") andalso
                        ((al_car(al_nth(2, Pf)) =:= "w") orelse
                            ((al_car(al_nth(2, Pf)) =:= "nil") andalso al_null(xa_gtrec_f_open(Fv))))));
                false -> case al_truthy(al_nth(1, Rf)) of
                    true -> xa_mty_sub_ok_p(al_nth(2, Pf), al_nth(2, Rf), Cx);
                    false -> case (Mode =:= "req") of
                        true -> nil;
                        false -> case (Mode =:= "dflt") of
                            true -> true;
                            false -> ((al_car(al_nth(2, Pf)) =:= "w") andalso true)
                        end
                    end
                end
            end,
            case al_truthy(Ok) of true -> xa_mty_rec_fields_ok_p(al_cdr(Fs), Fv, Cx); false -> nil end
    end.

%% True when every key of record fields `rfs` is listed in pattern fields `fs`.
xa_mty_all_listed_p(Rfs, Fs) ->
    case (Rfs =:= nil orelse Rfs =:= []) of
        true -> true;
        false -> case al_null(assoc(al_car(al_car(Rfs)), Fs)) of
            true -> nil;
            false -> xa_mty_all_listed_p(al_cdr(Rfs), Fs)
        end
    end.

%% Record pattern coverage: a closed pattern listing every key of a closed record, or an open pattern listing only
%% keys the record declares, with irrefutable (or the field's singleton) sub-patterns; `(record &open)` covers maps.
xa_mty_rec_covers_p(Closed, Fs, M, Cls, Cx) ->
    case (Cls =:= "MAP") of
        true -> ((not al_truthy(Closed)) andalso (Fs =:= nil orelse Fs =:= []));
        false -> case (Cls =:= "R") of
            true -> Fv = xa_gtrec_flat(M, al_nth(0, Cx)),
            case ((not al_truthy(Closed)) orelse
                (al_null(xa_gtrec_f_open(Fv)) andalso al_truthy(xa_mty_all_listed_p(xa_gtrec_f_fields(Fv), Fs)))) of
                true ->
                    xa_mty_rec_fields_ok_p(Fs, Fv, Cx);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Atoms of `atoms` not covered by any summary of `sums`.
xa_mty_uncovered(Atoms, Sums, Ms, Cx, Acc) ->
    case (Atoms =:= nil orelse Atoms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Atoms),
            xa_mty_uncovered(
                al_cdr(Atoms),
                Sums,
                Ms,
                Cx,
                case al_truthy(xa_mty_sums_covers_p(Sums, al_nth(al_car(A), Ms), al_cdr(A), Cx)) of
                    true -> Acc;
                    false -> al_cons(A, Acc)
                end
            )
    end.

%% True when summary `s` may match some atom of `atoms`.
xa_mty_any_may_p(S, Atoms, Ms, Cx) ->
    case (Atoms =:= nil orelse Atoms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_mty_sum_may_p(S, al_nth(al_car(al_car(Atoms)), Ms), al_cdr(al_car(Atoms)), Cx)) of
            true -> true;
            false -> xa_mty_any_may_p(S, al_cdr(Atoms), Ms, Cx)
        end
    end.

%% Display of an atom for the exhaustiveness diagnostic.
xa_mty_atom_disp(A, Ms, Cx) ->
    Cls = al_cdr(A),
    M = al_nth(al_car(A), Ms),
    case (Cls =:= "FIX") of
        true -> "i64";
        false -> case (Cls =:= "BIG") of
            true -> "int outside i64";
            false -> case (Cls =:= "F64") of
                true -> "f64";
                false -> case (Cls =:= "STR") of
                    true -> "str";
                    false -> case (Cls =:= "SYM") of
                        true -> "sym";
                        false -> case (Cls =:= "T") of
                            true -> "t";
                            false -> case (Cls =:= "NIL") of
                                true -> "nil";
                                false -> case (Cls =:= "PAIR") of
                                    true -> "non-empty list";
                                    false -> case al_truthy(xa_mty_pfx_p(Cls, "SYM:")) of
                                        true -> ("'" ++ al_sub(Cls, 4, al_len(Cls)));
                                        false -> case al_truthy(xa_mty_pfx_p(Cls, "D:")) of
                                            true -> ("variant " ++ (al_sub(Cls, 2, al_len(Cls)) ++ (" of " ++ xa_mty_fmt(M, Cx))));
                                            false -> xa_mty_fmt(M, Cx)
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

%% Admissibility (rule 2) of a top-level type pattern against the residual atoms.
xa_mty_chk_admissible(S, Res, Ms, St, Cx) ->
    Tr = xa_mty_ty_term(al_nth(1, S), Cx),
    Tms = xa_mty_members(al_car(Tr), al_nth(0, Cx)),
    Ex = case al_truthy(al_cdr(Tr)) of
        true -> ref;
        false -> xa_mty_exact_p(al_car(Tr), nil, Cx)
    end,
    xa_mty_adm_loop(Res, Tms, al_car(Tr), Ex, al_nth(1, S), Ms, St, Cx).

%% Walks the residual atoms for `xa-mty-chk-admissible`; an exact pattern decides every member but a newtype one,
%% whose erased values pass the test without being values of the pattern type, and a forgery of a nominal member of
%% the pattern (`xa-mty-tms-forge-p`).
xa_mty_adm_loop(Res, Tms, Term, Ex, Rawt, Ms, St, Cx) ->
    case (Res =:= nil orelse Res =:= []) of
        true -> true;
        false ->
            A = al_car(Res),
            M = al_nth(al_car(A), Ms),
            Cls = al_cdr(A),
            case al_truthy(xa_mty_adm_bad_p(M, Cls, Tms, Term, Ex, Cx)) of
                true ->
                    xa_mty_err(
                        Cx,
                        ("type pattern " ++ (xa_mty_raw_disp(Rawt) ++ (" cannot be decided against " ++ (xa_mty_fmt(St, Cx) ++ (": " ++ (xa_mty_fmt(M, Cx) ++ (" passes the same runtime test" ++ xa_mty_adm_hint(
                            M,
                            case xa_mty_nt_member_p(M, al_nth(1, Cx)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_mty_nt_tms_may_p(Tms, M, Cls, Cx)
                            end,
                            Cx
                        ))))))))
                    );
                false -> xa_mty_adm_loop(al_cdr(Res), Tms, Term, Ex, Rawt, Ms, St, Cx)
            end
    end.

%% True when atom `(m . cls)` passes the test of pattern members `tms` (of type `term`, exact when `ex` is `t`,
%% refined when `ex` is `'ref`) without being a value of it: an erased refined pattern never decides any passing atom.
xa_mty_adm_bad_p(M, Cls, Tms, Term, Ex, Cx) ->
    case al_truthy(xa_mty_tms_may_p(Tms, M, Cls, Cx)) of
        true ->
            case ((Ex =:= ref) orelse (Cls =:= "ANY") orelse al_null(xa_mty_sub_p(M, Term, Cx))) of
                true ->
                    case (not (Ex =:= true)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xa_mty_nt_member_p(M, al_nth(1, Cx)) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_mty_tms_forge_p(Tms, M, Cls, Cx)
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when atom `(m . cls)` passes the test of a struct or ADT member of pattern members `tms` as a forgery of it
%% (`xa-mty-forge-p`, every variant of an ADT considered), which no exactness of the pattern decides, or the test of a
%% record member holding such a field (`xa-mty-rec-fld-bad-p`).
xa_mty_tms_forge_p(Tms, M, Cls, Cx) ->
    case (Tms =:= nil orelse Tms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_mty_tm_forge_p(al_car(Tms), M, Cls, Cx)) of
            true -> true;
            false -> xa_mty_tms_forge_p(al_cdr(Tms), M, Cls, Cx)
        end
    end.

%% `xa-mty-tms-forge-p` for one pattern member `tm` whose test the atom may pass: a nominal (no newtype), or a record.
xa_mty_tm_forge_p(Tm, M, Cls, Cx) ->
    Nm = xa_mty_nom(Tm),
    case al_truthy(xa_mty_nt_member_p(Tm, al_nth(1, Cx))) of
        true -> nil;
        false -> case al_null(xa_mty_tm_may_p(Tm, M, Cls, Cx)) of
            true -> nil;
            false -> case (not (Nm =:= nil orelse Nm =:= [])) of
                true -> xa_mty_forge_p(Nm, nil, M, Cls, Cx);
                false -> case ((is_list(Tm) andalso Tm =/= []) andalso
                    (al_car(Tm) =:= "g") andalso
                    al_truthy(xa_gtrec_name_p(al_nth(1, Tm)))) of
                    true -> xa_mty_rec_fld_bad_p(Tm, M, Cx);
                    false -> nil
                end
            end
        end
    end.

%% True when the record type pattern member `tm` (exact, so every field type is) would read a field of member `m` its
%% test does not decide: the field's type is not admissible (`xa-mty-adm-bad-p`) against the type `m` gives the key
%% (`xa-mty-key-type`), so `(: r (record (:d DO)))` cannot read a forging `(tuple i64 UserId)`, a type parameter or a
%% newtype over `DO` under `:d` as a `DO`, exactly as `(record (:d (: d DO)))` cannot.
xa_mty_rec_fld_bad_p(Tm, M, Cx) ->
    xa_mty_rec_fld_loop(xa_gtrec_f_fields(xa_gtrec_flat(Tm, al_nth(0, Cx))), M, Cx).

%% Worker of `xa-mty-rec-fld-bad-p` over the pattern's fields `(key required type)`.
xa_mty_rec_fld_loop(Fs, M, Cx) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Kt = xa_mty_key_type(M, al_car(al_car(Fs)), Cx),
            case (not (Kt =:= none)) of
                true ->
                    xa_mty_type_adm_bad_p(al_nth(2, al_car(Fs)), Kt, Cx);
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_mty_rec_fld_loop(al_cdr(Fs), M, Cx)
        end
    end.

%% Value type member `m` gives key `k` under a record test: a record's declared field type (`'none` when a closed one
%% lacks the key or `m` is a length-indexed vector, never a map), a typed map's value type, a rigid member itself, and
%% for a key an open record does not declare a rigid unknown (its value may be anything, as `xa-mty-open-field` has
%% it, never a gradual `any`), else `any`.
xa_mty_key_type(M, K, Cx) ->
    case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> case ((is_list(M) andalso M =/= []) andalso
            (al_car(M) =:= "g") andalso
            al_truthy(xa_gtrec_name_p(al_nth(1, M)))) of
            true -> Fv = xa_gtrec_flat(M, al_nth(0, Cx)),
            Rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(Fv), K),
            case (not (Rf =:= nil orelse Rf =:= [])) of
                true -> al_nth(2, Rf);
                false -> case al_truthy(xa_gtrec_f_open(Fv)) of
                    true -> ["tp", "__xa_open_key"];
                    false -> none
                end
            end;
            false -> case ((is_list(M) andalso M =/= []) andalso
                al_truthy(xa_str_in(al_car(M), "g", "m")) andalso
                (al_nth(1, M) =:= "map") andalso
                al_pairp(al_cdr(al_nth(2, M)))) of
                true -> case (xa_gtyp_deref(al_nth(1, al_nth(2, M)), al_nth(0, Cx)) =:= "__het__") of
                    true -> nil;
                    false -> al_nth(1, al_nth(2, M))
                end;
                false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "vn")) of
                    true -> none;
                    false -> case al_truthy(xa_mty_rigid_p(M)) of
                        true -> M;
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when pattern type `tk` is not admissible against some atom of type `kt` (`xa-mty-adm-bad-p`).
xa_mty_type_adm_bad_p(Tk, Kt, Cx) ->
    Ms = xa_mty_members(Kt, al_nth(0, Cx)),
    xa_mty_atoms_adm_bad_p(
        xa_mty_atoms(Ms, 0, al_nth(1, Cx), nil),
        Ms,
        xa_mty_members(Tk, al_nth(0, Cx)),
        Tk,
        xa_mty_exact_p(Tk, nil, Cx),
        Cx
    ).

%% Worker of `xa-mty-type-adm-bad-p` over the atoms of `ms`.
xa_mty_atoms_adm_bad_p(Atoms, Ms, Tms, Tk, Ex, Cx) ->
    case (Atoms =:= nil orelse Atoms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_mty_adm_bad_p(al_nth(al_car(al_car(Atoms)), Ms), al_cdr(al_car(Atoms)), Tms, Tk, Ex, Cx)) of
            true -> true;
            false -> xa_mty_atoms_adm_bad_p(al_cdr(Atoms), Ms, Tms, Tk, Ex, Cx)
        end
    end.

%% Advice closing an admissibility diagnostic for member `m`: a newtype on either side (`nt`) shares its base's
%% representation, so no runtime test separates them; a type parameter or a length-indexed vector may hold any
%% representation (`xa-mty-rigid-p`); an `any` value may be a vector forging the header; otherwise an earlier arm or an
%% element test does.
xa_mty_adm_hint(M, Nt, Cx) ->
    case al_truthy(Nt) of
        true -> " (a newtype is erased to its base representation, so no runtime test tells them apart)";
        false -> case al_truthy(xa_mty_rigid_p(M)) of
            true -> " (its values may have any representation, so no runtime test tells them apart)";
            false -> case ((M =:= nil orelse M =:= []) orelse (M =:= "__unk__")) of
                true -> " (an any value may be a vector forging its header, so no runtime test decides it; give the value a precise type)";
                false -> (" (match " ++ (xa_mty_fmt(M, Cx) ++ " first or test the elements)"))
            end
        end
    end.

%% True when a newtype member of pattern members `tms` may accept atom `(m . cls)`.
xa_mty_nt_tms_may_p(Tms, M, Cls, Cx) ->
    case (Tms =:= nil orelse Tms =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_mty_nt_member_p(al_car(Tms), al_nth(1, Cx))) andalso
            al_truthy(xa_mty_tm_may_p(al_car(Tms), M, Cls, Cx))) of
            true -> true;
            false -> xa_mty_nt_tms_may_p(al_cdr(Tms), M, Cls, Cx)
        end
    end.

%% Admissibility of a struct, variant or record arm (summary `s`, an `or` of them included) against the residual atoms
%% `res`: a newtype member over that nominal (`(or P2 Pt)` for `(Pt a b)`, `(or Sh Shape)` for `(Circle r)`), or over a
%% map, record or unknown base for a record arm (`(or FakeRec (record (:f Port)))`), passes the arm's test exactly as
%% the base's own values do, so the arm could neither tell them apart nor keep its identity; a plain vector or an
%% unknown value forging the nominal's header is refused as a type pattern of that nominal is (`xa-mty-nom-forge-p`).
xa_mty_chk_nom_adm(S, Pat, Res, Ms, St, Cx) ->
    A = xa_mty_nom_nt_hit([S], Res, Ms, Cx),
    case (A =:= nil orelse A =:= []) of
        true -> true;
        false ->
            M = al_nth(al_car(A), Ms),
            xa_mty_err(
                Cx,
                ("pattern " ++ (format_sexp(Pat) ++ (" cannot be decided against " ++ (xa_mty_fmt(St, Cx) ++ (": " ++ (xa_mty_fmt(M, Cx) ++ (" passes the same runtime test" ++ xa_mty_adm_hint(M, xa_mty_nt_member_p(M, al_nth(1, Cx)), Cx))))))))
            )
    end.

%% First residual atom a struct, variant or record summary on the worklist `stk` (an `or` spread) cannot decide (a
%% newtype member matching through its erased base, or a forgery), else nil; an atom, so an `any` member is a hit too.
xa_mty_nom_nt_hit(Stk, Res, Ms, Cx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Stk)) =:= "or") andalso al_pairp(al_nth(1, al_car(Stk)))) of
            true -> xa_mty_nom_nt_hit(xa_append_fast(al_nth(1, al_car(Stk)), al_cdr(Stk)), Res, Ms, Cx);
            false -> case al_truthy(xa_str_in(al_car(al_car(Stk)), "struct", "var", "rec")) of
                true -> A = case (al_car(al_car(Stk)) =:= "rec") of
                    true -> xa_mty_rec_nt_atom(al_car(Stk), Res, Ms, Cx);
                    false -> xa_mty_nom_nt_atom(al_car(Stk), Res, Ms, Cx)
                end,
                case (A =:= nil orelse A =:= []) of
                    true -> xa_mty_nom_nt_hit(al_cdr(Stk), Res, Ms, Cx);
                    false -> A
                end;
                false -> xa_mty_nom_nt_hit(al_cdr(Stk), Res, Ms, Cx)
            end
        end
    end.

%% First atom of `res` with a newtype member that record summary `s` may match (its erased base is a map, a record or
%% unknown, `xa-mty-nt-classes`), else nil.
xa_mty_rec_nt_atom(S, Res, Ms, Cx) ->
    case (Res =:= nil orelse Res =:= []) of
        true -> nil;
        false ->
            M = al_nth(al_car(al_car(Res)), Ms),
            case (al_truthy(xa_mty_nt_member_p(M, al_nth(1, Cx))) andalso
                al_truthy(xa_mty_sum_may_p(S, M, al_cdr(al_car(Res)), Cx))) of
                true -> al_car(Res);
                false -> xa_mty_rec_nt_atom(S, al_cdr(Res), Ms, Cx)
            end
    end.

%% First atom of `res` that struct or variant summary `s` cannot decide: a newtype member whose erased base is the
%% nominal of `s` at the atom class `s` tests (`"S"`, or `"D:<variant>"`) or is unknown (an `"ANY"` atom: a parametric
%% base, a generic newtype over `(? (D a))` included), or a forgery of the nominal (`xa-mty-nom-forge-p`), else nil.
xa_mty_nom_nt_atom(S, Res, Ms, Cx) ->
    case (Res =:= nil orelse Res =:= []) of
        true -> nil;
        false ->
            M = al_nth(al_car(al_car(Res)), Ms),
            Cls = al_cdr(al_car(Res)),
            case ((al_truthy(xa_mty_nt_member_p(M, al_nth(1, Cx))) andalso
                    ((Cls =:= "ANY") orelse
                        (al_truthy(xa_mty_rt_nom_p(M, al_nth(1, S), al_nth(1, Cx))) andalso
                            al_truthy(case (al_car(S) =:= "var") of
                                true -> (Cls =:= ("D:" ++ al_nth(2, S)));
                                false -> (Cls =:= "S")
                            end)))) orelse
                al_truthy(xa_mty_nom_forge_p(S, M, Cls, Cx))) of
                true -> al_car(Res);
                false -> xa_mty_nom_nt_atom(S, al_cdr(Res), Ms, Cx)
            end
    end.

%% True when atom `(m . cls)` may forge the nominal of struct or variant summary `s` (`xa-mty-forge-p`, for the
%% summary's own variant).
xa_mty_nom_forge_p(S, M, Cls, Cx) ->
    xa_mty_forge_p(
        al_nth(1, S),
        case (al_car(S) =:= "var") of
            true -> al_nth(2, S);
            false -> nil
        end,
        M,
        Cls,
        Cx
    ).

%% True when atom `(m . cls)` may pass the header test of struct or ADT `nm` (of its variant `v`, of any variant when
%% `v` is nil) without being a value of it, so a pattern of `nm` would type what it reads as the declared fields: a
%% plain vector that may hold the header (`xa-mty-vec-sym-p`) when `nm` is inexact (parameterized, or holding a refined
%% newtype or an effect claim) or its slots do not soundly fill the fields (`xa-mty-vec-forge-bad-p`; the header test
%% checks the tag and the length, never a field, while no plain vector passes the test of a raw unboxed struct,
%% `xa-mty-raw-struct-p`), a value of a known type whose classes are unknown (`xa-mty-rigid-p`), or an `any` / `"__unk__"`
%% value when no unknown value may be cast to `nm` (`xa-gtyp-eff-cast-bad-p`), when `m` is `"__unk__"` on a boxed nominal,
%% or under `--strict-types` when a boxed nominal pattern would type a declared field (`xa-mty-payload-p`). Unboxed raw
%% structs are exempt for both `any` and `"__unk__"` because their module-qualified raw tag cannot be forged by a vector.
xa_mty_forge_p(Nm, V, M, Cls, Cx) ->
    Nt = xa_mty_open_adt(("struct:" ++ Nm), Cx),
    case (Cls =:= "VEC") of
        true -> case al_truthy(xa_mty_vec_sym_p(M, xa_mty_hdr_kind(Nm, Cx), Cx)) of
            true ->
                case al_null(xa_mty_exact_p(Nt, nil, Cx)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case al_null(xa_mty_raw_struct_p(Nm, Cx)) of
                            true ->
                                xa_mty_vec_forge_bad_p(Nm, V, M, Cx);
                            false -> nil
                        end
                end;
            false -> nil
        end;
        false -> case (Cls =:= "ANY") of
            true -> case xa_mty_rigid_p(M) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case ((M =:= "__unk__") andalso al_null(xa_mty_raw_struct_p(Nm, Cx))) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_gtyp_eff_cast_bad_p(Nt, al_nth(0, Cx)) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (M =:= nil orelse M =:= []) of
                                        true ->
                                            case al_null(xa_mty_raw_struct_p(Nm, Cx)) of
                                                true ->
                                                    case al_truthy(xa_gtyp_subst_strict_p(al_nth(0, Cx))) of
                                                        true ->
                                                            xa_mty_payload_p(Nm, V, Cx);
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
    end.

%% True when a pattern of nominal `nm` types a declared field: its variant `v` has one (an unknown variant fails
%% closed), some variant has one when `v` is nil, the struct has one; an unknown nominal fails closed.
xa_mty_payload_p(Nm, V, Cx) ->
    Tm = xa_sb_get_val((" ?typmeta:" ++ Nm), al_nth(1, Cx)),
    case al_null((is_list(Tm) andalso Tm =/= [])) of
        true -> true;
        false -> case al_truthy(al_nth(3, Tm)) of
            true -> xa_mty_vars_payload_p(al_nth(2, Tm), V);
            false -> al_pairp(al_nth(2, Tm))
        end
    end.

%% Worker of `xa-mty-payload-p` over an ADT's raw variants `(name T ...)` (a nullary one lists no type).
xa_mty_vars_payload_p(Vs, V) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> (not (V =:= nil orelse V =:= []));
        false -> case ((not (V =:= nil orelse V =:= [])) andalso
            (not (string:lowercase(al_str(case al_pairp(al_car(Vs)) of
                true -> al_car(al_car(Vs));
                false -> al_car(Vs)
            end)) =:= V))) of
            true -> xa_mty_vars_payload_p(al_cdr(Vs), V);
            false -> case (al_pairp(al_car(Vs)) andalso al_pairp(al_cdr(al_car(Vs)))) of
                true -> true;
                false -> case (V =:= nil orelse V =:= []) of
                    true -> xa_mty_vars_payload_p(al_cdr(Vs), V);
                    false -> nil
                end
            end
        end
    end.

%% True when struct `nm` has the unboxed raw `f64` or `i64` representation codegen picks (a monomorphic struct of one to
%% six such fields, `xa-typ-all-f64-fields-p`, `xa-typ-all-i64-fields-p`), whose header test no plain vector passes.
xa_mty_raw_struct_p(Nm, Cx) ->
    Rec = xa_sb_get_val(("struct:" ++ Nm), al_nth(1, Cx)),
    case (is_list(Rec) andalso Rec =/= []) of
        true ->
            case is_number(al_car(Rec)) of
                true ->
                    case (al_car(Rec) >= 0) of
                        true ->
                            case al_null(xa_typ_stypes_generic_p(("struct:" ++ Nm), al_nth(1, Cx))) of
                                true ->
                                    case xa_typ_all_f64_fields_p(al_cdr(Rec)) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xa_typ_all_i64_fields_p(al_cdr(Rec))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True for a member of a known type whose runtime classes are unknown (a rigid type parameter `("tp" a)`, a
%% length-indexed vector): unlike `any`, which casts gradually, its values are never values of a nominal, yet any of
%% them may pass the nominal's test (a type parameter may stand for a forging tuple, or for the nominal at other type
%% arguments). An unbound inference variable is gradual; applications, heterogeneous vectors and functions have
%% classes of their own (`xa-mty-classes`).
xa_mty_rigid_p(M) ->
    ((is_list(M) andalso M =/= []) andalso
        (not al_truthy(xa_str_in(al_car(M), "uv", "g", "m", "h", "fn", "vn")))).

%% True when vector member `m` may pass the header test of a variant `v` of the claim-free monomorphic nominal `nm` (of
%% every variant when `v` is nil, of the struct itself) holding slots that do not soundly fill the variant's declared
%% fields (`xa-mty-slots-ok-p`), which a pattern of it would read at their declared types; an unknown nominal fails
%% closed.
xa_mty_vec_forge_bad_p(Nm, V, M, Cx) ->
    Tm = xa_sb_get_val((" ?typmeta:" ++ Nm), al_nth(1, Cx)),
    case al_null((is_list(Tm) andalso Tm =/= [])) of
        true -> true;
        false -> case al_truthy(al_nth(3, Tm)) of
            true -> xa_mty_vars_bad_p(al_nth(2, Tm), V, al_nth(1, Tm), M, Cx, nil);
            false -> xa_mty_flds_bad_p(al_nth(2, Tm), al_nth(1, Tm), M, Cx)
        end
    end.

%% Worker of `xa-mty-vec-forge-bad-p` over an ADT's raw variants `(name T ...)` (a nullary one lists no type); `hit`
%% records that variant `v` was met, so a variant missing from the declaration fails closed.
xa_mty_vars_bad_p(Vs, V, Tps, M, Cx, Hit) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> ((not (V =:= nil orelse V =:= [])) andalso (Hit =:= nil orelse Hit =:= []));
        false -> case (al_pairp(al_car(Vs)) andalso
            ((V =:= nil orelse V =:= []) orelse (string:lowercase(al_str(al_car(al_car(Vs)))) =:= V))) of
            true -> case al_truthy(xa_mty_flds_bad_p(al_cdr(al_car(Vs)), Tps, M, Cx)) of
                true -> true;
                false -> xa_mty_vars_bad_p(al_cdr(Vs), V, Tps, M, Cx, true)
            end;
            false -> xa_mty_vars_bad_p(al_cdr(Vs), V, Tps, M, Cx, Hit)
        end
    end.

%% True when vector member `m` may hold `n + 1` slots for the `n` raw field types `raws` (declared under parameters
%% `tps`, read as the claim tables read declarations) and its slots do not soundly fill them.
xa_mty_flds_bad_p(Raws, Tps, M, Cx) ->
    Ss = xa_mty_vec_slots(M, xa_list_len(Raws), Cx),
    case (Ss =:= none) of
        true -> nil;
        false -> case (Ss =:= bad) of
            true -> true;
            false -> al_null(xa_mty_slots_ok_p(Ss, xa_gtyp_raw_list(Raws, xa_gtyp_claim_tmap(Tps, nil), al_nth(1, Cx), nil), Cx))
        end
    end.

%% Types of slots 1..`n` of a value of vector member `m` with the `n + 1` slots a header test for `n` fields requires:
%% a `(vec T)` repeats `T`, a tuple or a heterogeneous vector gives its own slots (an unknown one, and every slot of a
%% bare vector, is `any`); `'none` when no value of `m` has that length (a tuple of another arity), `'bad` for an erased
%% newtype, whose base slots are not read here.
xa_mty_vec_slots(M, N, Cx) ->
    case al_truthy(xa_mty_nt_member_p(M, al_nth(1, Cx))) of
        true -> bad;
        false -> case ((is_list(M) andalso M =/= []) andalso
            al_truthy(xa_str_in(al_car(M), "g", "m")) andalso
            (al_nth(1, M) =:= "vec") andalso
            al_pairp(al_nth(2, M))) of
            true -> xa_mty_rep_n(al_car(al_nth(2, M)), N, nil);
            false -> case ((is_list(M) andalso M =/= []) andalso
                al_truthy(xa_str_in(al_car(M), "g", "m")) andalso
                (al_nth(1, M) =:= "tuple") andalso
                al_pairp(al_nth(2, M))) of
                true -> case (xa_list_len(al_nth(2, M)) =:= (N + 1)) of
                    true -> al_cdr(al_nth(2, M));
                    false -> none
                end;
                false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "vn") andalso (al_nth(1, M) =:= "vec")) of
                    true -> Ln = xa_vlu_deref_len(al_nth(3, M), al_nth(0, Cx)),
                    case (is_number(Ln) andalso (not (Ln =:= (N + 1)))) of
                        true -> none;
                        false -> xa_mty_rep_n(al_nth(2, M), N, nil)
                    end;
                    false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "h")) of
                        true -> xa_mty_het_slots(
                            case al_pairp(al_cdr(al_cdr(M))) of
                                true -> al_nth(2, M);
                                false -> nil
                            end,
                            1,
                            N,
                            nil
                        );
                        false -> xa_mty_rep_n(nil, N, nil)
                    end
                end
            end
        end
    end.

%% A list of `n` copies of `x`.
xa_mty_rep_n(X, N, Acc) ->
    case (N > 0) of
        true -> xa_mty_rep_n(X, (N - 1), al_cons(X, Acc));
        false -> Acc
    end.

%% Slots `i`..`n` of heterogeneous slot types `ds` (`any` past its end).
xa_mty_het_slots(Ds, I, N, Acc) ->
    case (I > N) of
        true -> lists:reverse(Acc);
        false -> xa_mty_het_slots(Ds, (I + 1), N, al_cons(xa_nth_safe(I, Ds), Acc))
    end.

%% True when slot types `ss` soundly fill field types `fs`, position by position (`xa-mty-slot-ok-p`).
xa_mty_slots_ok_p(Ss, Fs, Cx) ->
    case ((Ss =:= nil orelse Ss =:= []) orelse (Fs =:= nil orelse Fs =:= [])) of
        true -> true;
        false -> case al_truthy(xa_mty_slot_ok_p(al_car(Ss), al_car(Fs), Cx)) of
            true -> xa_mty_slots_ok_p(al_cdr(Ss), al_cdr(Fs), Cx);
            false -> nil
        end
    end.

%% True when every value of slot type `s` is a value of field type `f` (`xa-mty-sub-p`), or, outside `--strict-types`,
%% `s` is unknown or holds an `any` hole and unifies with `f` gradually (refused for a field making a claim, as an `any`
%% value cast to the nominal itself is).
xa_mty_slot_ok_p(S, F, Cx) ->
    case xa_mty_sub_p(S, F, Cx) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_null(xa_gtyp_subst_strict_p(al_nth(0, Cx))) of
                true ->
                    case (al_null(xa_gtyp_deref(S, al_nth(0, Cx))) orelse
                        al_truthy(xa_mty_holes_p([S], al_nth(0, Cx), 0))) of
                        true ->
                            (not al_null(al_car(xa_gtyp_unify_one(S, F, al_nth(3, Cx)))));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Record members of `ms`.
xa_mty_rec_members(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Ms)) andalso
            (al_car(al_car(Ms)) =:= "g") andalso
            al_truthy(xa_gtrec_name_p(al_nth(1, al_car(Ms))))) of
            true -> xa_mty_rec_members(al_cdr(Ms), al_cons(al_car(Ms), Acc));
            false -> xa_mty_rec_members(al_cdr(Ms), Acc)
        end
    end.

%% Record pattern rules (rule 5) against a scrutinee with exactly one record member `r`: unknown keys and
%% `:opt` on a required key.
xa_mty_chk_rec_single(Fs, R, Cx) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false ->
            Pf = al_car(Fs),
            Fv = xa_gtrec_flat(R, al_nth(0, Cx)),
            Rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(Fv), al_car(Pf)),
            case ((Rf =:= nil orelse Rf =:= []) andalso al_null(xa_gtrec_f_open(Fv))) of
                true -> xa_mty_err(
                    Cx,
                    ("record pattern key " ++ (al_car(Pf) ++ (" is not a key of " ++ xa_mty_fmt(R, Cx))))
                );
                false -> case ((not (Rf =:= nil orelse Rf =:= [])) andalso
                    al_truthy(al_nth(1, Rf)) andalso
                    (not (al_nth(1, Pf) =:= "req"))) of
                    true -> xa_mty_err(
                        Cx,
                        ("key " ++ (al_car(Pf) ++ (" is required in " ++ (xa_mty_fmt(R, Cx) ++ "; drop :opt"))))
                    );
                    false -> xa_mty_chk_rec_single(al_cdr(Fs), R, Cx)
                end
            end
    end.

%% Rule 5 for a top-level record arm `i`.
xa_mty_chk_rec_arm(S, Pat, I, Atoms, Ms, St, Cx) ->
    Rms = xa_mty_rec_members(Ms, nil),
    case ((is_list(Rms) andalso Rms =/= []) andalso
        al_null(al_cdr(Rms)) andalso
        al_null(xa_mty_has_any_p(Atoms)) andalso
        (xa_list_len(Ms) =:= 1)) of
        true -> xa_mty_chk_rec_single(al_nth(2, S), al_car(Rms), Cx);
        false -> case ((is_list(Rms) andalso Rms =/= []) andalso al_null(al_cdr(Rms))) of
            true -> xa_mty_chk_rec_opt_only(al_nth(2, S), al_car(Rms), Cx);
            false -> true
        end
    end.

%% `:opt` on a key the single record member requires.
xa_mty_chk_rec_opt_only(Fs, R, Cx) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false ->
            Pf = al_car(Fs),
            Rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(xa_gtrec_flat(R, al_nth(0, Cx))), al_car(Pf)),
            case ((not (Rf =:= nil orelse Rf =:= [])) andalso
                al_truthy(al_nth(1, Rf)) andalso
                (not (al_nth(1, Pf) =:= "req"))) of
                true ->
                    xa_mty_err(
                        Cx,
                        ("key " ++ (al_car(Pf) ++ (" is required in " ++ (xa_mty_fmt(R, Cx) ++ "; drop :opt"))))
                    );
                false -> xa_mty_chk_rec_opt_only(al_cdr(Fs), R, Cx)
            end
    end.

%% Reachability (rule 8) and the never-matching arm diagnostic (rule 5).
xa_mty_chk_reach(S, Pat, I, Res, Atoms, Ms, St, Cx) ->
    case al_truthy(xa_mty_any_may_p(S, Res, Ms, Cx)) of
        true -> true;
        false -> case al_null(xa_mty_any_may_p(S, Atoms, Ms, Cx)) of
            true -> xa_mty_err(
                Cx,
                ("match arm " ++ (al_str(I) ++ (" (" ++ (format_sexp(Pat) ++ (") can never match " ++ xa_mty_fmt(St, Cx))))))
            );
            false -> xa_mty_err(
                Cx,
                ("unreachable match arm " ++ (al_str(I) ++ (" (" ++ (format_sexp(Pat) ++ "): every value it matches is matched by an earlier arm"))))
            )
        end
    end.

%% Missing variants recorded by the expander's matrix for data type `d`, or `'all` when `d` has no entry.
xa_mty_info_missing(D, Info) ->
    case (Info =:= nil orelse Info =:= []) of
        true -> all;
        false -> case (al_car(al_car(Info)) =:= D) of
            true -> al_nth(2, al_car(Info));
            false -> xa_mty_info_missing(D, al_cdr(Info))
        end
    end.

%% True when an atom list holds a gradual `any` member (plain `any`, explicit `("ea")`, or an unbound inference
%% variable) rather than a rigid type parameter `("tp" ...)` or opaque `"__unk__"`.
xa_mty_gradual_any_p(Atoms, Ms) ->
    case (Atoms =:= nil orelse Atoms =:= []) of
        true -> nil;
        false -> case ((al_cdr(al_car(Atoms)) =:= "ANY") andalso
            al_truthy(begin
                M = al_nth(al_car(al_car(Atoms)), Ms),
                case (M =:= nil orelse M =:= []) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xa_gtyp_ea_p(M) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "uv"))
                        end
                end
            end)) of
            true -> true;
            false -> xa_mty_gradual_any_p(al_cdr(Atoms), Ms)
        end
    end.

%% Exhaustiveness (rule 7): every residual atom must be covered by the variant matrix, unless a gradual `any` atom
%% exists outside `--strict-types` (rigid type parameters `("tp" ...)` and opaque `"__unk__"` always require coverage).
xa_mty_chk_exhaust(Res, Atoms, Ms, St, Info, Cx) ->
    case (al_null(xa_gtyp_subst_strict_p(al_nth(0, Cx))) andalso
        al_truthy(xa_mty_gradual_any_p(Atoms, Ms))) of
        true -> true;
        false -> case (Res =:= nil orelse Res =:= []) of
            true -> true;
            false -> A = al_car(Res),
            Cls = al_cdr(A),
            Miss = case al_truthy(xa_mty_pfx_p(Cls, "D:")) of
                true -> xa_mty_info_missing(xa_mty_nom(al_nth(al_car(A), Ms)), Info);
                false -> all
            end,
            case ((not (Miss =:= all)) andalso al_null(xa_air_dual_str_mem_p(al_sub(Cls, 2, al_len(Cls)), Miss))) of
                true -> xa_mty_chk_exhaust(al_cdr(Res), Atoms, Ms, St, Info, Cx);
                false ->
                    xa_mty_err(
                        Cx,
                        ("non-exhaustive match on " ++ (xa_mty_fmt(St, Cx) ++ (": missing " ++ xa_mty_atom_disp(A, Ms, Cx))))
                    )
            end
        end
    end.

%% Applies rule 5 (`xa-mty-chk-rec-arm`) to a top-level record summary and every record leaf inside a top-level `or`.
xa_mty_chk_rec_arms(Stk, Pat, I, Atoms, Ms, St, Cx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case ((al_car(al_car(Stk)) =:= "or") andalso al_pairp(al_nth(1, al_car(Stk)))) of
            true -> xa_mty_chk_rec_arms(xa_append_fast(al_nth(1, al_car(Stk)), al_cdr(Stk)), Pat, I, Atoms, Ms, St, Cx);
            false -> case (al_car(al_car(Stk)) =:= "rec") of
                true -> _Ok = xa_mty_chk_rec_arm(al_car(Stk), Pat, I, Atoms, Ms, St, Cx),
                xa_mty_chk_rec_arms(al_cdr(Stk), Pat, I, Atoms, Ms, St, Cx);
                false -> xa_mty_chk_rec_arms(al_cdr(Stk), Pat, I, Atoms, Ms, St, Cx)
            end
        end
    end.

%% Walks the arms of a typed match: admissibility, record rules, reachability, then exhaustiveness.
xa_mty_arm_loop(Arms, I, Res, Atoms, Ms, St, Info, Cx) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> xa_mty_chk_exhaust(Res, Atoms, Ms, St, Info, Cx);
        false ->
            A = al_car(Arms),
            Pat = al_nth(0, A),
            S = al_nth(1, A),
            _Adm = case (al_car(S) =:= "ty") of
                true -> xa_mty_chk_admissible(S, Res, Ms, St, Cx);
                false -> true
            end,
            _Nom = case al_truthy(xa_str_in(al_car(S), "struct", "var", "or", "rec")) of
                true -> xa_mty_chk_nom_adm(S, Pat, Res, Ms, St, Cx);
                false -> true
            end,
            _Rec = case al_truthy(xa_str_in(al_car(S), "rec", "or")) of
                true -> xa_mty_chk_rec_arms([S], Pat, I, Atoms, Ms, St, Cx);
                false -> true
            end,
            _Reach = case al_truthy(al_nth(3, A)) of
                true -> true;
                false -> xa_mty_chk_reach(S, Pat, I, Res, Atoms, Ms, St, Cx)
            end,
            Nres = case al_truthy(al_nth(2, A)) of
                true -> Res;
                false -> xa_mty_uncovered(Res, [S], Ms, Cx, nil)
            end,
            xa_mty_arm_loop(al_cdr(Arms), (I + 1), Nres, Atoms, Ms, St, Info, Cx)
    end.

%% Analysis of a typed match over scrutinee type `st`.
xa_mty_analyze(St, Arms, Info, Cx) ->
    Ms = xa_mty_members(St, al_nth(0, Cx)),
    Atoms = xa_mty_atoms(Ms, 0, al_nth(1, Cx), nil),
    xa_mty_arm_loop(Arms, 1, Atoms, Atoms, Ms, St, Info, Cx).

%% First newtype member of type `t0` erased to the struct or ADT named `nm` (its values pass every pattern of `nm`),
%% else nil.
xa_mty_nt_over_nom(T0, Nm, Cx) ->
    xa_mty_nt_over_loop(xa_mty_members(T0, al_nth(0, Cx)), Nm, Cx).

%% Worker of `xa-mty-nt-over-nom` over the members `ms`.
xa_mty_nt_over_loop(Ms, Nm, Cx) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_mty_nt_member_p(al_car(Ms), al_nth(1, Cx))) andalso
            al_truthy(xa_mty_rt_nom_p(al_car(Ms), Nm, al_nth(1, Cx)))) of
            true -> al_car(Ms);
            false -> xa_mty_nt_over_loop(al_cdr(Ms), Nm, Cx)
        end
    end.

%% Admissibility of a plain variant `match` arm of data type `nm` over a value of static type `t0` (the legacy match a
%% typed one is not, read at its field binders): a newtype over `nm` among the members passes the arm's test like the
%% base's own values, so the arm is refused as `xa-mty-chk-nom-adm` refuses one in a typed match.
xa_mty_chk_nom_member(T0, Nm, Cx) ->
    M = xa_mty_nt_over_nom(T0, Nm, Cx),
    case (M =:= nil orelse M =:= []) of
        true -> true;
        false ->
            xa_mty_err(
                Cx,
                ("a " ++ (Nm ++ (" variant pattern cannot be decided against " ++ (xa_mty_fmt(T0, Cx) ++ (": " ++ (xa_mty_fmt(M, Cx) ++ (" passes the same runtime test" ++ xa_mty_adm_hint(M, true, Cx))))))))
            )
    end.

%% Resolves an ADT discriminant integer `tagk` to `(adt-name . variant-name)` via `st0`, or nil when unknown.
xa_mty_tag_var_info(Tagk, St0) ->
    Dt = xa_sb_get_val(("datatag:" ++ al_str(Tagk)), St0),
    case (is_list(Dt) andalso al_truthy(xa_typ_is_struct_p(Dt))) of
        true ->
            Adt = al_sub(Dt, 7, al_len(Dt)),
            Dhit = xa_sb_get_val(("data:" ++ Adt), St0),
            Tm = xa_sb_get_val((" ?typmeta:" ++ Adt), St0),
            case ((is_list(Dhit) andalso Dhit =/= []) andalso
                is_number(al_car(Dhit)) andalso
                (is_list(Tm) andalso Tm =/= []) andalso
                al_pairp(al_nth(2, Tm))) of
                true ->
                    Idx = (Tagk - al_car(Dhit)),
                    Rvs = al_nth(2, Tm),
                    case ((Idx >= 0) andalso (Idx < xa_list_len(Rvs))) of
                        true ->
                            V = al_nth(Idx, Rvs),
                            al_cons(Adt, string:lowercase(al_str(case (is_list(V) andalso V =/= []) of
    true -> al_car(V);
    false -> V
end)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Runs `xa-mty-chk-nom-adm` for a legacy struct/variant pattern when local `vnm` contains opaque `"__unk__"`.
xa_mty_chk_legacy_unk_nom(Vnm, Sum, Pat, Env, State, Dyn) ->
    Hit = xa_avl_get(Vnm, al_car(Env)),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> true;
        false ->
            St = xa_gtyp_deref(al_cdr(Hit), al_car(Dyn)),
            Ms = xa_mty_members(St, al_car(Dyn)),
            case al_null(xa_air_dual_str_mem_p("__unk__", Ms)) of
                true -> true;
                false ->
                    Cx = xa_mty_cx(State, Dyn),
                    Atoms = xa_mty_atoms(Ms, 0, al_nth(1, Cx), nil),
                    xa_mty_chk_nom_adm(Sum, Pat, Atoms, Ms, St, Cx)
            end
    end.

%% Admissibility check for a legacy `match` boxed-struct or ADT-variant header `and`-test against `"__unk__"`,
%% emitting the clean typed-match diagnostic before the lowered `vec-len`/`vec-ref` checks run.
xa_mty_chk_legacy_and(Expr, Env, State, Dyn) ->
    Spr = xa_struct_match_test_pair(Expr),
    case (not (Spr =:= nil orelse Spr =:= [])) of
        true -> xa_mty_chk_legacy_unk_nom(
            al_car(Spr),
            ["struct", al_cdr(Spr), true],
            al_sym(al_cdr(Spr)),
            Env,
            State,
            Dyn
        );
        false -> case ((xa_list_len(al_cdr(Expr)) =:= 2) andalso
            al_pairp(al_nth(1, Expr)) andalso
            (xa_list_len(al_cdr(al_nth(1, Expr))) =:= 1) andalso
            is_atom(al_nth(1, al_nth(1, Expr))) andalso
            al_pairp(al_nth(2, Expr)) andalso
            is_atom(al_car(al_nth(2, Expr))) andalso
            (al_str(al_car(al_nth(2, Expr))) =:= "and") andalso
            (xa_list_len(al_cdr(al_nth(2, Expr))) =:= 2)) of
            true -> P2b = al_nth(2, al_nth(2, Expr)),
            case ((is_list(P2b) andalso P2b =/= []) andalso
                is_atom(al_car(P2b)) andalso
                (al_str(al_car(P2b)) =:= "__xa_b_eq") andalso
                (xa_list_len(al_cdr(P2b)) =:= 2) andalso
                is_number(al_nth(2, P2b))) of
                true ->
                    Vi = xa_mty_tag_var_info(al_nth(2, P2b), al_at(State, 3)),
                    case (Vi =:= nil orelse Vi =:= []) of
                        true -> true;
                        false ->
                            xa_mty_chk_legacy_unk_nom(
                                al_str(al_nth(1, al_nth(1, Expr))),
                                ["var", al_car(Vi), al_cdr(Vi), true],
                                al_sym(al_cdr(Vi)),
                                Env,
                                State,
                                Dyn
                            )
                    end;
                false -> true
            end;
            false -> true
        end
    end.

%% Tail-recursive arm loop for `xa-mty-chk-legacy-case` checking each numeric ADT tag clause against `"__unk__"`.
xa_mty_chk_legacy_case_arms(Cls, Atoms, Ms, St, Cx) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            Ks = case (is_list(Cl) andalso Cl =/= []) of
                true -> al_car(Cl);
                false -> nil
            end,
            case ((is_list(Ks) andalso Ks =/= []) andalso al_null(al_cdr(Ks)) andalso is_number(al_car(Ks))) of
                true ->
                    Vi = xa_mty_tag_var_info(al_car(Ks), al_nth(1, Cx)),
                    _C = case (Vi =:= nil orelse Vi =:= []) of
                        true -> true;
                        false -> xa_mty_chk_nom_adm(["var", al_car(Vi), al_cdr(Vi), true], al_sym(al_cdr(Vi)), Atoms, Ms, St, Cx)
                    end,
                    xa_mty_chk_legacy_case_arms(al_cdr(Cls), Atoms, Ms, St, Cx);
                false -> xa_mty_chk_legacy_case_arms(al_cdr(Cls), Atoms, Ms, St, Cx)
            end
    end.

%% Admissibility check for a legacy `match` ADT jump-table `case` against `"__unk__"`, emitting the clean typed-match
%% diagnostic before the lowered `vec-len`/`vec-ref` tag probe runs.
xa_mty_chk_legacy_case(Scrut, Cls, Env, State, Dyn) ->
    case ((is_list(Scrut) andalso Scrut =/= []) andalso
        (al_car(Scrut) =:= 'if') andalso
        (xa_list_len(al_cdr(Scrut)) =:= 3) andalso
        (al_nth(3, Scrut) =:= -1)) of
        true ->
            Vref = al_nth(2, Scrut),
            case ((is_list(Vref) andalso Vref =/= []) andalso
                is_atom(al_car(Vref)) andalso
                (al_str(al_car(Vref)) =:= "__xa_b_vec-ref") andalso
                (xa_list_len(al_cdr(Vref)) =:= 2) andalso
                is_atom(al_nth(1, Vref)) andalso
                (al_nth(2, Vref) =:= 0)) of
                true ->
                    Hit = xa_avl_get(al_str(al_nth(1, Vref)), al_car(Env)),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> true;
                        false ->
                            St = xa_gtyp_deref(al_cdr(Hit), al_car(Dyn)),
                            Ms = xa_mty_members(St, al_car(Dyn)),
                            case al_null(xa_air_dual_str_mem_p("__unk__", Ms)) of
                                true -> true;
                                false ->
                                    Cx = xa_mty_cx(State, Dyn),
                                    Atoms = xa_mty_atoms(Ms, 0, al_nth(1, Cx), nil),
                                    xa_mty_chk_legacy_case_arms(Cls, Atoms, Ms, St, Cx)
                            end
                    end;
                false -> true
            end;
        false -> true
    end.

%% Analysis context from the checker state and the current `dyn`.
xa_mty_cx(State, Dyn) ->
    [al_car(Dyn), al_at(State, 3), al_at(State, 7), Dyn, al_at(State, 0)].

%% Distinct member indices of `atoms` whose atom passes `pred` over `(m cls)` (`kind` selects the predicate).
xa_mty_res_idx(Atoms, Ms, Tms, Cx, Acc) ->
    case (Atoms =:= nil orelse Atoms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Atoms),
            xa_mty_res_idx(
                al_cdr(Atoms),
                Ms,
                Tms,
                Cx,
                case (al_null(xa_air_dual_str_mem_p(al_car(A), Acc)) andalso
                    al_truthy(xa_mty_tms_may_p(Tms, al_nth(al_car(A), Ms), al_cdr(A), Cx))) of
                    true -> al_cons(al_car(A), Acc);
                    false -> Acc
                end
            )
    end.

%% Join of candidate types; a `nil` candidate makes the join of the others optional (`str` + `nil` = `(? str)`)
%% rather than leaving it to the gradual join.
xa_mty_join_all(Ts, Dflt, Dyn) ->
    case al_truthy(xa_air_dual_str_mem_p("nil", Ts)) of
        true ->
            R = xa_mty_join_raw(xa_gtyp_drop_nil_loop(Ts, nil), "nil", Dyn),
            al_cons(case (al_car(R) =:= "nil") of
    true -> "nil";
    false -> xa_gtyp_mk_opt(al_car(R))
end, al_cdr(R));
        false -> xa_mty_join_raw(Ts, Dflt, Dyn)
    end.

%% Joins a list of types into one `(type . dyn)`; an empty list yields `dflt`. The gradual join stands only when it
%% keeps every candidate's precision; a lossy one (`xa-mty-join-lossy-p`) gives way to the closed union of the
%% candidates, so a later pattern, field read or call still sees each member (a tuple forging a nominal, a type
%% parameter, an erased newtype, a field type) instead of an `any` it would admit. When some candidate is already `any`,
%% the full gradual fold runs without early bailout so a negative-obligation candidate still keeps its obligation.
xa_mty_join_raw(Ts, Dflt, Dyn) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(Dflt, Dyn);
        false -> case al_null(al_cdr(Ts)) of
            true -> al_cons(al_car(Ts), Dyn);
            false -> case al_truthy(xa_gtyp_any_nil_p(Ts, al_car(Dyn))) of
                true -> xa_mty_join_fold(Ts, Dyn, nil);
                false -> R = xa_mty_join_fold(Ts, Dyn, true),
                case al_truthy(xa_mty_join_lossy_p(al_car(R), Ts, al_car(al_cdr(R)))) of
                    true -> al_cons(xa_gtyp_mk_or(Ts), Dyn);
                    false -> R
                end
            end
        end
    end.

%% Gradual join (`xa-gtyp-join2`) of two or more candidates, left to right; returns `(type . dyn)`. When `bail-p` holds
%% (no input candidate is `any`), an `any` or loose partial join (`xa-mty-loose-p`) with candidates left gives `any`, so
%% the caller keeps their closed union: a later step can drop the loose mark (an inferred `(vec T 2)` joined with
%% `(vec T 3)` or `(vec T)` is a plain `(vec T)`) or wash `any` into a negative-obligation candidate
%% (`xa-gtyp-join-any-claim`).
xa_mty_join_fold(Ts, Dyn, BailP) ->
    case al_null(al_cdr(Ts)) of
        true -> al_cons(al_car(Ts), Dyn);
        false ->
            R = xa_gtyp_join2(al_car(Ts), al_nth(1, Ts), Dyn),
            case (al_truthy(BailP) andalso
                al_pairp(al_cdr(al_cdr(Ts))) andalso
                (al_null(xa_gtyp_deref(al_car(R), al_car(al_cdr(R)))) orelse
                    al_truthy(xa_mty_loose_p(al_car(R), al_car(al_cdr(R)))))) of
                true -> al_cons(nil, al_cdr(R));
                false -> xa_mty_join_fold(al_cons(al_car(R), al_cdr(al_cdr(Ts))), al_cdr(R), BailP)
            end
    end.

%% True when the gradual join `r` of candidates `ts`, none of them `any`, loses precision: `r` is `any`, or is loose
%% (`xa-mty-loose-p`: an `any` slot or field, a bare container, an open record tail, an inferred vector index) while
%% some candidate is not that same type (`(tuple i64 UserId)` with `DO` is `any`, `(record (:d UserId))` with
%% `(record (:d i64))` is `(record (:d any))`, `(vec i64)` with a bare `vec` is `any`, `(vec OrderId 2)` with a bare
%% `vec` is the inferred `(vec OrderId 2)` the bare member never promised).
xa_mty_join_lossy_p(R, Ts, Subst) ->
    case al_truthy(xa_gtyp_any_nil_p(Ts, Subst)) of
        true -> nil;
        false -> case al_null(xa_gtyp_deref(R, Subst)) of
            true -> true;
            false -> case al_null(xa_mty_loose_p(R, Subst)) of
                true -> nil;
                false -> (not al_truthy(xa_mty_all_same_p(Ts, xa_gtyp_resolve_eval(R, Subst, nil), Subst)))
            end
        end
    end.

%% True when every candidate of `ts` resolves to the resolved type `rr`.
xa_mty_all_same_p(Ts, Rr, Subst) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case (xa_gtyp_resolve_eval(al_car(Ts), Subst, nil) =:= Rr) of
            true -> xa_mty_all_same_p(al_cdr(Ts), Rr, Subst);
            false -> nil
        end
    end.

%% True when type `t0` is loose: it holds a hole (`xa-mty-holes-p`), an open record or an inferred vector index at any
%% depth (`xa-mty-open-or-inf-p`).
xa_mty_loose_p(T0, Subst) ->
    case xa_mty_holes_p([T0], Subst, 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_mty_open_or_inf_p([T0], Subst, 0)
    end.

%% True when a type term holds an open record (an anonymous tail or a row variable) or an inferred length-indexed
%% vector (`("vn" kind elem len 'inf)`): a record join with an open side drops into the tail every key one side alone
%% declares (`xa-gtrec-join-common`), and a later pattern reads it untyped; a join of `(vec T N)` with its bare kind
%% gives the bare side `T` and `N` (`xa-gtyp-join-vn-one`), which no runtime test checks for an erased `T`.
xa_mty_open_or_inf_p(Stk, Subst, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 4096)) of
        true -> nil;
        false ->
            D = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case (al_truthy(xa_gtrec_term_p(D)) andalso al_truthy(xa_gtrec_f_open(xa_gtrec_flat(D, Subst)))) of
                true -> true;
                false -> case al_truthy(xa_gtyp_vn_p(D)) of
                    true -> case al_truthy(xa_gtyp_vn_inferred_p(D)) of
                        true -> true;
                        false -> xa_mty_open_or_inf_p(al_cons(al_nth(2, D), Rem), Subst, (N + 1))
                    end;
                    false -> case ((is_list(D) andalso D =/= []) andalso
                        al_truthy(xa_str_in(al_car(D), "g", "h", "m")) andalso
                        al_pairp(al_cdr(D)) andalso
                        al_pairp(al_cdr(al_cdr(D))) andalso
                        al_pairp(al_nth(2, D))) of
                        true -> xa_mty_open_or_inf_p(xa_append_fast(al_nth(2, D), Rem), Subst, (N + 1));
                        false -> case ((is_list(D) andalso D =/= []) andalso
                            (al_car(D) =:= "fn") andalso
                            al_pairp(al_cdr(D)) andalso
                            al_pairp(al_cdr(al_cdr(D)))) of
                            true -> xa_mty_open_or_inf_p(al_cons(al_nth(2, D), xa_append_fast(al_nth(1, D), Rem)), Subst, (N + 1));
                            false -> case ((is_list(D) andalso D =/= []) andalso al_truthy(xa_str_in(al_car(D), "?", "or", "u"))) of
                                true -> xa_mty_open_or_inf_p(xa_append_fast(xa_mty_members(D, Subst), Rem), Subst, (N + 1));
                                false -> xa_mty_open_or_inf_p(Rem, Subst, (N + 1))
                            end
                        end
                    end
                end
            end
    end.

%% Clips each candidate member to the pattern type: a member already a subtype keeps its type, an opaque `"__unk__"`
%% keeps unknown payloads on bare containers/callables/pids, else the type must keep every obligation the member owes.
xa_mty_clip(Idxs, Ms, Term, Cx, Acc) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = al_nth(al_car(Idxs), Ms),
            xa_mty_clip(
                al_cdr(Idxs),
                Ms,
                Term,
                Cx,
                al_cons(case (al_truthy(xa_mty_sub_p(M, Term, Cx)) orelse al_truthy(xa_mty_same_adt_p(M, Term, Cx))) of
                    true -> M;
                    false -> case (M =:= "__unk__") of
                        true -> xa_mty_clip_unk_eval(Term, al_nth(0, Cx), nil);
                        false -> xa_mty_chk_widen(M, Term, Cx)
                    end
                end, Acc)
            )
    end.

%% Explicit-stack specialization of pattern type `t0` when clipping opaque `"__unk__"`: preserves `"__unk__"` inside
%% bare containers (`vec`/`tuple`/`pair`/`list`/`map`/`pvec`/`future`), record `any` fields, `fn`, and `pid`.
xa_mty_clip_unk_eval(T0, Subst, Kstk) ->
    D = xa_gtyp_deref(T0, Subst),
    case (D =:= nil orelse D =:= []) of
        true -> xa_mty_clip_unk_cont("__unk__", Subst, Kstk);
        false -> case al_truthy(xa_str_in(D, "vec", "tuple")) of
            true -> xa_mty_clip_unk_cont(["g", "vec", ["__unk__"]], Subst, Kstk);
            false -> case (D =:= "pair") of
                true -> xa_mty_clip_unk_cont(["g", "pair", ["__unk__", "__unk__"]], Subst, Kstk);
                false -> case (D =:= "list") of
                    true -> xa_mty_clip_unk_cont(["g", "list", ["__unk__"]], Subst, Kstk);
                    false -> case (D =:= "map") of
                        true -> xa_mty_clip_unk_cont(["g", "map", ["__unk__", "__unk__"]], Subst, Kstk);
                        false -> case (D =:= "pvec") of
                            true -> xa_mty_clip_unk_cont(["g", "pvec", ["__unk__"]], Subst, Kstk);
                            false -> case (D =:= "future") of
                                true -> xa_mty_clip_unk_cont(["g", "future", ["__unk__"]], Subst, Kstk);
                                false -> case al_truthy(xa_str_in(D, "fn", "pid")) of
                                    true -> xa_mty_clip_unk_cont("__unk__", Subst, Kstk);
                                    false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "?") andalso al_pairp(al_cdr(D))) of
                                        true -> xa_mty_clip_unk_eval(al_nth(1, D), Subst, al_cons([opt], Kstk));
                                        false -> case ((is_list(D) andalso D =/= []) andalso
                                            (al_car(D) =:= "or") andalso
                                            al_pairp(al_cdr(D)) andalso
                                            al_pairp(al_nth(1, D))) of
                                            true -> Ms = al_nth(1, D),
                                            xa_mty_clip_unk_eval(al_car(Ms), Subst, al_cons(['or', nil, al_cdr(Ms)], Kstk));
                                            false -> case al_truthy(xa_gtrec_term_p(D)) of
                                                true -> Fv = xa_gtrec_flat(D, Subst),
                                                Fs = xa_gtrec_f_fields(Fv),
                                                case (Fs =:= nil orelse Fs =:= []) of
                                                    true -> xa_mty_clip_unk_cont(D, Subst, Kstk);
                                                    false ->
                                                        xa_mty_clip_unk_eval(
                                                            al_nth(2, al_car(Fs)),
                                                            Subst,
                                                            al_cons([rec, al_car(Fs), nil, al_cdr(Fs), Fv], Kstk)
                                                        )
                                                end;
                                                false -> xa_mty_clip_unk_cont(D, Subst, Kstk)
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

%% Continuation for `xa-mty-clip-unk-eval` rebuilding optional, union, and record pattern types over `"__unk__"`.
xa_mty_clip_unk_cont(Val, Subst, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= opt) of
                true -> xa_mty_clip_unk_cont(xa_gtyp_mk_opt(Val), Subst, Rem);
                false -> case (Kind =:= 'or') of
                    true -> Ndone = al_cons(Val, al_nth(1, Fr)),
                    Todo = al_nth(2, Fr),
                    case (Todo =:= nil orelse Todo =:= []) of
                        true -> xa_mty_clip_unk_cont(xa_gtyp_mk_or(lists:reverse(Ndone)), Subst, Rem);
                        false -> xa_mty_clip_unk_eval(al_car(Todo), Subst, al_cons(['or', Ndone, al_cdr(Todo)], Rem))
                    end;
                    false -> F0 = al_nth(1, Fr),
                    Nf = [al_nth(0, F0), al_nth(1, F0), Val],
                    Ndone_1 = al_cons(Nf, al_nth(2, Fr)),
                    Todo_1 = al_nth(3, Fr),
                    Fv = al_nth(4, Fr),
                    case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                        true ->
                            xa_mty_clip_unk_cont(
                                xa_gtrec_mk(lists:reverse(Ndone_1), al_nth(1, Fv), al_nth(2, Fv), al_nth(3, Fv)),
                                Subst,
                                Rem
                            );
                        false ->
                            xa_mty_clip_unk_eval(
                                al_nth(2, al_car(Todo_1)),
                                Subst,
                                al_cons([rec, al_car(Todo_1), Ndone_1, al_cdr(Todo_1), Fv], Rem)
                            )
                    end
                end
            end
    end.

%% Pattern type `term` bound for a known member `m` it does not contain. An exact pattern (`fn`, `vec`, `list`, `map`,
%% `(record (:f any))`, ...) widens `m`, so a function inside `m` expecting a refined newtype would then take any value
%% (message 18) and a value owing a negative effect obligation would lose it; both are refused.
xa_mty_chk_widen(M, Term, Cx) ->
    case ((M =:= nil orelse M =:= []) orelse al_truthy(xa_gtyp_ea_p(M))) of
        true -> Term;
        false ->
            _Nt = xa_nt_gchk_refined_in(M, Term, al_nth(1, Cx), al_nth(0, Cx)),
            case (al_truthy(xa_gtyp_eff_claim_neg_p(M, al_nth(0, Cx))) andalso
                al_null(xa_gtyp_eff_claim_neg_p(Term, al_nth(0, Cx)))) of
                true ->
                    xa_mty_err(
                        Cx,
                        ("type pattern " ++ (xa_mty_fmt(Term, Cx) ++ (" would widen " ++ (xa_mty_fmt(M, Cx) ++ ", dropping the effect obligation it owes (match it at its own type)"))))
                    );
                false -> Term
            end
    end.

%% True when member `m` applies the parameterized nominal that a bare `"struct:<n>"` pattern type names (the variant
%% arm of a `(D T)` member): the bare name unifies with no instance, so the member keeps its own type arguments.
xa_mty_same_adt_p(M, Term, Cx) ->
    D = xa_gtyp_deref(M, al_nth(0, Cx)),
    (is_list(Term) andalso
        (is_list(D) andalso D =/= []) andalso
        (al_car(D) =:= "g") andalso
        al_pairp(al_cdr(D)) andalso
        is_list(al_nth(1, D)) andalso
        (Term =:= ("struct:" ++ al_nth(1, D)))).

%% Residual atoms of type `st` after the prior unguarded arm summaries `pri`, with its members: `(atoms . ms)`.
xa_mty_residual(St, Pri, Cx) ->
    Ms = xa_mty_members(St, al_nth(0, Cx)),
    Atoms = xa_mty_atoms(Ms, 0, al_nth(1, Cx), nil),
    al_cons(case (Pri =:= nil orelse Pri =:= []) of
    true -> Atoms;
    false -> xa_mty_uncovered(Atoms, Pri, Ms, Cx, nil)
end, Ms).

%% Admissibility (rule 2) of a type-pattern marker over the static type `st` of the value it reads (the residual
%% after `priors` at the top of an arm, the projection's type when nested); variant narrowing markers carry a fourth
%% element and are exempt, since their arm's header test decides them.
xa_mty_chk_adm_at(St, Spec, Cx) ->
    Rs = xa_mty_residual(St, al_nth(2, Spec), Cx),
    xa_mty_chk_admissible(["ty", al_nth(1, Spec), true], al_car(Rs), al_cdr(Rs), St, Cx).

%% Admissibility of a variant or struct pattern inside another pattern, read through the marker `(__xa_mty D nil variant
%% V priors)` (`(__xa_mty S nil struct S priors)` for a struct) over the static type `st` of the value it matches: a
%% typed match's variant or struct arm rule (`xa-mty-chk-nom-adm`) against the residual after `priors`, which only a
%% top-level position carries.
xa_mty_chk_var_at(St, Spec, Cx) ->
    Rs = xa_mty_residual(St, xa_nth_safe(5, Spec), Cx),
    S = case (al_str(al_nth(3, Spec)) =:= "struct") of
        true -> ["struct", al_str(al_nth(1, Spec)), true];
        false -> ["var", al_str(al_nth(1, Spec)), al_str(al_nth(4, Spec)), true]
    end,
    xa_mty_chk_nom_adm(S, al_nth(4, Spec), al_car(Rs), al_cdr(Rs), St, Cx).

%% Rule 4 binder type under `(: x T)`: the join of the residual members whose atoms may pass `T`, each clipped to
%% `T`; returns `(type . dyn)`.
xa_mty_binder_type(St, Rawt, Pri, Cx) ->
    Tr = xa_mty_ty_term(Rawt, Cx),
    Term = xa_mty_open_adt(al_car(Tr), Cx),
    Rs = xa_mty_residual(St, Pri, Cx),
    Tms = xa_mty_members(Term, al_nth(0, Cx)),
    Idxs = xa_mty_res_idx(al_car(Rs), al_cdr(Rs), Tms, Cx, nil),
    xa_mty_join_all(xa_mty_clip(Idxs, al_cdr(Rs), Term, Cx, nil), Term, al_nth(3, Cx)).

%% A bare `"struct:<n>"` naming a parameterized ADT with no effect parameter becomes `(n ? ...)`, so an `any` member
%% clipped to a variant arm's type still reaches that ADT's accessors; any other type is returned unchanged.
xa_mty_open_adt(Term, Cx) ->
    N = case (is_list(Term) andalso (al_len(Term) > 7) andalso (al_sub(Term, 0, 7) =:= "struct:")) of
        true -> al_sub(Term, 7, al_len(Term));
        false -> ""
    end,
    Tm = case (N =:= "") of
        true -> nil;
        false -> xa_sb_get_val((" ?typmeta:" ++ N), al_nth(1, Cx))
    end,
    case ((is_list(Tm) andalso Tm =/= []) andalso
        (al_nth(0, Tm) > 0) andalso
        al_truthy(xa_mty_no_eff_params_p(al_nth(1, Tm)))) of
        true -> ["g", N, xa_mty_nils(al_nth(0, Tm), nil)];
        false -> Term
    end.

%% True when no declared parameter name carries the effect `!` prefix.
xa_mty_no_eff_params_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (is_list(al_car(Ps)) andalso (al_len(al_car(Ps)) > 0) andalso (al_at(al_car(Ps), 0) =:= 33)) of
            true -> nil;
            false -> xa_mty_no_eff_params_p(al_cdr(Ps))
        end
    end.

%% A list of `n` gradual (`nil`) type arguments.
xa_mty_nils(N, Acc) ->
    case (N > 0) of
        true -> xa_mty_nils((N - 1), al_cons(nil, Acc));
        false -> Acc
    end.

%% Field type of key `k` (mode `req`, `opt`, `dflt`) contributed by one member, or `'none` when no value of it reaches
%% the read (a closed record lacking the key under `req`/`dflt`, a member never a map); under `opt` such a record adds
%% `nil`, and an open record lacking the key is refused (`xa-mty-open-field`). A typed or inferred map gives its value
%% type; a member a map may hide in without one is `any` or refused.
xa_mty_member_field(M, K, Mode, Cx) ->
    case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> case (M =:= "__unk__") of
            true -> case (Mode =:= "opt") of
                true -> xa_gtyp_mk_opt("__unk__");
                false -> "__unk__"
            end;
            false -> case ((is_list(M) andalso M =/= []) andalso
                (al_car(M) =:= "g") andalso
                al_truthy(xa_gtrec_name_p(al_nth(1, M)))) of
                true -> Fv = xa_gtrec_flat(M, al_nth(0, Cx)),
                Rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(Fv), K),
                case (Rf =:= nil orelse Rf =:= []) of
                    true -> case al_truthy(xa_gtrec_f_open(Fv)) of
                        true -> xa_mty_open_field(M, K, Cx);
                        false -> case (Mode =:= "opt") of
                            true -> "nil";
                            false -> none
                        end
                    end;
                    false -> case ((Mode =:= "opt") andalso al_null(al_nth(1, Rf))) of
                        true -> xa_gtyp_mk_opt(al_nth(2, Rf));
                        false -> al_nth(2, Rf)
                    end
                end;
                false -> case ((is_list(M) andalso M =/= []) andalso
                    al_truthy(xa_str_in(al_car(M), "g", "m")) andalso
                    (al_nth(1, M) =:= "map") andalso
                    al_pairp(al_cdr(al_nth(2, M)))) of
                    true -> V = al_nth(1, al_nth(2, M)),
                    case (xa_gtyp_deref(V, al_nth(0, Cx)) =:= "__het__") of
                        true -> xa_mty_unk_field(M, Cx);
                        false -> case (Mode =:= "opt") of
                            true -> xa_gtyp_mk_opt(V);
                            false -> V
                        end
                    end;
                    false -> case (M =:= "map") of
                        true -> nil;
                        false -> case al_truthy(xa_mty_nt_member_p(M, al_nth(1, Cx))) of
                            true -> xa_mty_nt_field(M, Cx);
                            false -> case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "tp")) of
                                true -> xa_mty_tp_field(M, Mode, Cx);
                                false -> case al_truthy(xa_mty_may_map_p(M, Cx)) of
                                    true -> xa_mty_unk_field(M, Cx);
                                    false -> none
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% An open record (an anonymous tail or a row variable) gives no type to a key it does not declare, while its values may
%% hold that key with any value, so a record pattern reading it is refused, in every mode, as `get` refuses it.
xa_mty_open_field(M, K, Cx) ->
    xa_mty_err(
        Cx,
        ("record pattern key " ++ (K ++ (" is not a key of " ++ (xa_mty_fmt(M, Cx) ++ " (an open record leaves its other keys untyped; declare the key, with :opt when it may be absent)"))))
    ).

%% True when a value of member `m` may pass a record pattern's `mapp` test: a runtime class of it is a map, a record
%% or unknown (a length-indexed vector, which `xa-mty-classes` leaves unknown, is always a vector).
xa_mty_may_map_p(M, Cx) ->
    case al_null(((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "vn"))) of
        true ->
            xa_mty_cls_map_p(xa_mty_classes(M, al_nth(1, Cx)));
        false -> nil
    end.

%% True when class list `cs` holds a map, record or unknown class.
xa_mty_cls_map_p(Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_str_in(al_car(Cs), "MAP", "R", "ANY")) of
            true -> true;
            false -> xa_mty_cls_map_p(al_cdr(Cs))
        end
    end.

%% Field type `any` of member `m`, a map whose value type is unknown (a `"__het__"` slot, a type parameter, an unknown
%% member); refused when `m` owes a negative effect obligation, as `xa-gtyp-vecref-neg-chk` refuses an `any` element.
xa_mty_unk_field(M, Cx) ->
    case al_truthy(xa_gtyp_eff_claim_neg_p(M, al_nth(0, Cx))) of
        true ->
            xa_mty_err(
                Cx,
                ("record pattern cannot type a field of " ++ (xa_mty_fmt(M, Cx) ++ ", which holds a value owing an effect obligation (give it a precise record or map type)"))
            );
        false -> nil
    end.

%% Field type a type parameter contributes: none once a predicate refined it to a kind never a map; under
%% `--strict-types` the opaque element `get` reads (`<a#v>`, nullable under `opt`); else `any` (`xa-mty-unk-field`).
xa_mty_tp_field(M, Mode, Cx) ->
    Rk = xa_gtyp_tp_ref_kind(M),
    case (is_list(Rk) andalso (not (Rk =:= "map"))) of
        true -> none;
        false -> case al_truthy(xa_gtyp_subst_strict_p(al_nth(0, Cx))) of
            true -> E = xa_gtyp_tp_elem(M, "#v"),
            case (Mode =:= "opt") of
                true -> xa_gtyp_mk_opt(E);
                false -> E
            end;
            false -> xa_mty_unk_field(M, Cx)
        end
    end.

%% A newtype member a record pattern may match (its erased base is a map, a record or unknown) is refused: the pattern
%% would read its representation without its accessor, stripping its identity; one never a map contributes nothing.
xa_mty_nt_field(M, Cx) ->
    case al_truthy(xa_mty_may_map_p(M, Cx)) of
        true ->
            xa_mty_err(
                Cx,
                ("record pattern cannot read a field of " ++ (xa_mty_fmt(M, Cx) ++ " (a newtype is erased to its base representation; unwrap it with its accessor first)"))
            );
        false -> none
    end.

%% Field types of the residual members (distinct indices) of a record position.
xa_mty_field_cands(Atoms, Ms, K, Mode, Cx, Seen, Acc) ->
    case (Atoms =:= nil orelse Atoms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            I = al_car(al_car(Atoms)),
            case al_truthy(xa_air_dual_str_mem_p(I, Seen)) of
                true -> xa_mty_field_cands(al_cdr(Atoms), Ms, K, Mode, Cx, Seen, Acc);
                false ->
                    Ft = xa_mty_member_field(al_nth(I, Ms), K, Mode, Cx),
                    xa_mty_field_cands(
                        al_cdr(Atoms),
                        Ms,
                        K,
                        Mode,
                        Cx,
                        al_cons(I, Seen),
                        case (Ft =:= none) of
                            true -> Acc;
                            false -> al_cons(Ft, Acc)
                        end
                    )
            end
    end.

%% Residual atoms of `atoms` that may match the enclosing record pattern summary `rsum`.
xa_mty_filter_rec(Atoms, Ms, Rsum, Cx, Acc) ->
    case (Atoms =:= nil orelse Atoms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Atoms),
            xa_mty_filter_rec(
                al_cdr(Atoms),
                Ms,
                Rsum,
                Cx,
                case al_truthy(xa_mty_sum_may_p(Rsum, al_nth(al_car(A), Ms), al_cdr(A), Cx)) of
                    true -> al_cons(A, Acc);
                    false -> Acc
                end
            )
    end.

%% Rule 4 field type over every matching record, map and `any` member the position may hold; returns `(type . dyn)`.
xa_mty_field_type(St, K, Mode, Pri, Rsum, Cx) ->
    Rs = xa_mty_residual(St, Pri, Cx),
    Atoms = case (Rsum =:= nil orelse Rsum =:= []) of
        true -> al_car(Rs);
        false -> xa_mty_filter_rec(al_car(Rs), al_cdr(Rs), Rsum, Cx, nil)
    end,
    xa_mty_join_all(
        xa_mty_field_cands(Atoms, al_cdr(Rs), al_str(K), string:lowercase(al_str(Mode)), Cx, nil, nil),
        nil,
        al_nth(3, Cx)
    ).

%% Non-`nil` part of a type (for `__xa_nn`).
xa_mty_nonnil(T0, Subst) ->
    D = xa_gtyp_deref(T0, Subst),
    case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "?")) of
        true -> al_nth(1, D);
        false -> D
    end.

%% Synchronously types expression `e` in `env`; returns `(type . dyn)`.
xa_mty_sync(E, Env, State, Dyn) ->
    xa_gtyp_eval(E, Env, nil, State, Dyn).

%% Joins the types of several static descriptors (one per `or` alternative); returns `(type . dyn)`.
xa_mty_msrc(Sdxs, Env, State, Dyn, Acc) ->
    case (Sdxs =:= nil orelse Sdxs =:= []) of
        true -> xa_mty_join_all(lists:reverse(Acc), nil, Dyn);
        false ->
            R = xa_mty_sync(al_car(Sdxs), Env, State, Dyn),
            xa_mty_msrc(al_cdr(Sdxs), Env, State, al_cdr(R), al_cons(al_car(R), Acc))
    end.

%% Types a defaulted field's default against the field type (rule 5 default diagnostic, unguarded record-cast ban,
%% and message 18: an `any` default never binds as a refined newtype); returns `(type . dyn)`.
xa_mty_eval_dflt(Spec, E, Env, State, Dyn) ->
    Mr = xa_mty_sync(al_nth(1, Spec), Env, State, Dyn),
    Fr = xa_mty_field_type(
        al_car(Mr),
        al_nth(2, Spec),
        dflt,
        al_nth(3, Spec),
        xa_nth_safe(4, Spec),
        xa_mty_cx(State, al_cdr(Mr))
    ),
    Exp = al_car(Fr),
    Dr = xa_mty_sync(E, Env, State, al_cdr(Fr)),
    _Bc = case ((Exp =:= nil orelse Exp =:= []) orelse (al_car(Dr) =:= "__err__")) of
        true -> true;
        false -> xa_gtrec_chk_binder_cast(al_car(Dr), Exp, al_car(al_cdr(Dr)), "record pattern default")
    end,
    _Nt = case (Exp =:= nil orelse Exp =:= []) of
        true -> true;
        false -> xa_nt_gchk_refined(al_car(Dr), Exp, State, al_cdr(Dr))
    end,
    case (Exp =:= nil orelse Exp =:= []) of
        true -> Dr;
        false -> case al_truthy(al_car(xa_gtyp_unify_one(al_car(Dr), Exp, al_cdr(Dr)))) of
            true -> al_cons(Exp, al_cdr(Dr));
            false -> xa_mty_err(
                xa_mty_cx(State, al_cdr(Dr)),
                ("record pattern default for " ++ (al_str(al_nth(2, Spec)) ++ (" expected " ++ (xa_mty_fmt(Exp, xa_mty_cx(State, al_cdr(Dr))) ++ (", got " ++ xa_mty_fmt(al_car(Dr), xa_mty_cx(State, al_cdr(Dr))))))))
            )
        end
    end.

%% Extracts the `nv` binder slot types from one `or`-pattern disjunct result (`'mv` or `'vec`), or `'skip` on bottom.
xa_mty_mor_slots(Atyp, Mode, Nv, Subst) ->
    D = xa_gtyp_deref_raw(Atyp, Subst),
    case (D =:= "__err__") of
        true -> skip;
        false -> case (Mode =:= mv) of
            true -> case ((is_list(D) andalso D =/= []) andalso
                (al_car(D) =:= "values") andalso
                al_pairp(al_nth(1, D)) andalso
                (xa_list_len(al_cdr(al_nth(1, D))) =:= Nv)) of
                true -> al_cdr(al_nth(1, D));
                false -> xa_mty_nils(Nv, nil)
            end;
            false -> case ((is_list(D) andalso D =/= []) andalso
                (al_car(D) =:= "h") andalso
                (al_nth(1, D) =:= "vec") andalso
                al_pairp(al_nth(2, D)) andalso
                (xa_list_len(al_cdr(al_nth(2, D))) =:= Nv)) of
                true -> al_cdr(al_nth(2, D));
                false -> case ((is_list(D) andalso D =/= []) andalso
                    (al_car(D) =:= "g") andalso
                    (al_nth(1, D) =:= "vec") andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(D)))) andalso
                    al_pairp(al_nth(3, D)) andalso
                    (xa_list_len(al_cdr(al_nth(3, D))) =:= Nv)) of
                    true -> al_cdr(al_nth(3, D));
                    false -> xa_mty_nils(Nv, nil)
                end
            end
        end
    end.

%% Prepends each reachable (non-`"__err__"`) binder slot type onto its per-binder candidate list.
xa_mty_mor_add_cols(Slots, Cols, Acc) ->
    case (Slots =:= skip) of
        true -> Cols;
        false -> case (Cols =:= nil orelse Cols =:= []) of
            true -> lists:reverse(Acc);
            false -> S = al_car(Slots),
            C = al_car(Cols),
            xa_mty_mor_add_cols(
                al_cdr(Slots),
                al_cdr(Cols),
                al_cons(case (S =:= "__err__") of
                    true -> C;
                    false -> al_cons(S, C)
                end, Acc)
            )
        end
    end.

%% True when `cur` is the unmatched failure fallback emitted by `xa-mac-or-bind-once`.
xa_mty_mor_fail_p(Cur, Mode) ->
    case (Mode =:= vec) of
        true -> (Cur =:= nil orelse Cur =:= []);
        false ->
            ((is_list(Cur) andalso Cur =/= []) andalso
                is_atom(al_car(Cur)) andalso
                (al_str(al_car(Cur)) =:= "values") andalso
                al_pairp(al_cdr(Cur)) andalso
                al_null(al_nth(1, Cur)))
    end.

%% Walks the `if`-cascade of an `or`-pattern binder producer, collecting per-binder types from each reachable disjunct.
xa_mty_mor_loop(Cur, Mode, Nv, Env, State, Dyn, Cols) ->
    case ((is_list(Cur) andalso Cur =/= []) andalso
        is_atom(al_car(Cur)) andalso
        (al_str(al_car(Cur)) =:= "if") andalso
        al_pairp(al_cdr(Cur)) andalso
        al_pairp(al_cdr(al_cdr(Cur))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Cur))))) of
        true -> Tst = al_nth(1, Cur),
        Arm = al_nth(2, Cur),
        Rest = al_nth(3, Cur),
        Dyn1 = al_cdr(xa_mty_sync(Tst, Env, State, Dyn)),
        Yes = xa_gtyp_f64_test_env(Tst, true, Env, State, al_car(Dyn1)),
        No = xa_gtyp_f64_test_env(Tst, nil, Env, State, al_car(Dyn1)),
        Tenv = case al_truthy(Yes) of
            true -> xa_gtyp_if_then_env(Tst, al_cdr(Yes), State, Dyn1);
            false -> nil
        end,
        Eenv = case al_truthy(No) of
            true -> xa_gtyp_if_else_env(Tst, al_cdr(No), State, Dyn1);
            false -> nil
        end,
        Ar = case al_truthy(Yes) of
            true -> xa_mty_sync(Arm, Tenv, State, Dyn1);
            false -> nil
        end,
        Dyn2 = case al_truthy(Yes) of
            true -> al_cdr(Ar);
            false -> Dyn1
        end,
        Cols1 = case al_truthy(Yes) of
            true -> xa_mty_mor_add_cols(xa_mty_mor_slots(al_car(Ar), Mode, Nv, al_car(Dyn2)), Cols, nil);
            false -> Cols
        end,
        case al_truthy(No) of
            true -> xa_mty_mor_loop(Rest, Mode, Nv, Eenv, State, Dyn2, Cols1);
            false -> al_cons(Cols1, Dyn2)
        end;
        false -> case al_truthy(xa_mty_mor_fail_p(Cur, Mode)) of
            true -> al_cons(Cols, Dyn);
            false -> Ar_1 = xa_mty_sync(Cur, Env, State, Dyn),
            Cols1_1 = xa_mty_mor_add_cols(xa_mty_mor_slots(al_car(Ar_1), Mode, Nv, al_car(al_cdr(Ar_1))), Cols, nil),
            al_cons(Cols1_1, al_cdr(Ar_1))
        end
    end.

%% Joins per-binder candidate lists with exact closed-union fallback (`xa-mty-join-all`) so incompatible alternatives never wash to `any`.
xa_mty_mor_join_cols(Cols, Dyn, Acc) ->
    case (Cols =:= nil orelse Cols =:= []) of
        true -> al_cons(lists:reverse(Acc), Dyn);
        false ->
            Col = al_car(Cols),
            case (Col =:= nil orelse Col =:= []) of
                true -> xa_mty_mor_join_cols(al_cdr(Cols), Dyn, al_cons("__err__", Acc));
                false ->
                    Jr = xa_mty_join_all(lists:reverse(Col), nil, Dyn),
                    xa_mty_mor_join_cols(al_cdr(Cols), al_cdr(Jr), al_cons(al_car(Jr), Acc))
            end
    end.

%% Types an `(__xa_mor mode nv)` `or`-pattern binder cascade without `nil`-fallback poisoning or `any` erasure.
xa_mty_eval_mor(Spec, E, Env, State, Dyn) ->
    Mode = al_nth(1, Spec),
    Nv = al_nth(2, Spec),
    Cr = xa_mty_mor_loop(E, Mode, Nv, Env, State, Dyn, xa_mty_nils(Nv, nil)),
    Jr = xa_mty_mor_join_cols(al_car(Cr), al_cdr(Cr), nil),
    Res = case (Mode =:= mv) of
        true -> ["values", al_cons("bool", al_car(Jr))];
        false -> ["?", ["g", "tuple", al_cons("bool", al_car(Jr))]]
    end,
    al_cons(Res, al_cdr(Jr)).

%% Evaluates a Wave-T18 marker for the generic checker (dispatched from `xa-gtyp-eval-uniq` before any ADT field
%% marker): binder types come from the spec, never from the wrapped probe read.
xa_mty_eval(Spec, Args, Env, Kstk, State, Dyn) ->
    Hd = al_str(al_car(Spec)),
    E = al_nth(1, Args),
    case (Hd =:= "__xa_many") of
        true -> xa_gtyp_cont(nil, Env, Kstk, State, Dyn);
        false -> case (Hd =:= "__xa_nn") of
            true -> R = xa_mty_sync(E, Env, State, Dyn),
            xa_gtyp_cont(xa_mty_nonnil(al_car(R), al_car(al_cdr(R))), Env, Kstk, State, al_cdr(R));
            false -> case (Hd =:= "__xa_mty") of
                true -> R_1 = xa_mty_sync(E, Env, State, Dyn),
                Cx = xa_mty_cx(State, al_cdr(R_1)),
                _Adm = case al_null(al_pairp(al_cdr(al_cdr(al_cdr(Spec))))) of
                    true -> xa_mty_chk_adm_at(al_car(R_1), Spec, Cx);
                    false -> case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Spec))))) of
                        true -> xa_mty_chk_var_at(al_car(R_1), Spec, Cx);
                        false -> true
                    end
                end,
                Bt = xa_mty_binder_type(al_car(R_1), al_nth(1, Spec), al_nth(2, Spec), Cx),
                xa_gtyp_cont(al_car(Bt), Env, Kstk, State, al_cdr(Bt));
                false -> case (Hd =:= "__xa_msrc") of
                    true -> R_2 = xa_mty_msrc(al_cdr(Spec), Env, State, Dyn, nil),
                    xa_gtyp_cont(al_car(R_2), Env, Kstk, State, al_cdr(R_2));
                    false -> case (Hd =:= "__xa_mor") of
                        true -> R_3 = xa_mty_eval_mor(Spec, E, Env, State, Dyn),
                        xa_gtyp_cont(al_car(R_3), Env, Kstk, State, al_cdr(R_3));
                        false -> case (Hd =:= "__xa_mfld") of
                            true -> R_4 = xa_mty_sync(al_nth(1, Spec), Env, State, Dyn),
                            Ft = xa_mty_field_type(
                                al_car(R_4),
                                al_nth(2, Spec),
                                al_nth(3, Spec),
                                al_nth(4, Spec),
                                xa_nth_safe(5, Spec),
                                xa_mty_cx(State, al_cdr(R_4))
                            ),
                            xa_gtyp_cont(al_car(Ft), Env, Kstk, State, al_cdr(Ft));
                            false -> case (Hd =:= "__xa_mdflt") of
                                true -> R_5 = xa_mty_eval_dflt(Spec, E, Env, State, Dyn),
                                xa_gtyp_cont(al_car(R_5), Env, Kstk, State, al_cdr(R_5));
                                false -> case (Hd =:= "__xa_mchk") of
                                    true -> R_6 = xa_mty_sync(al_nth(1, Spec), Env, State, Dyn),
                                    xa_gtyp_cont("bool", Env, Kstk, State, al_cdr(R_6));
                                    false -> R_7 = xa_mty_sync(al_nth(1, Spec), Env, State, Dyn),
                                    _A = xa_mty_analyze(al_car(R_7), al_nth(2, Spec), al_nth(3, Spec), xa_mty_cx(State, al_cdr(R_7))),
                                    xa_gtyp_eval(E, Env, Kstk, State, al_cdr(R_7))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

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

