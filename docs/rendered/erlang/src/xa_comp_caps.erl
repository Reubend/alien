% [Alien pure view (erlang) | 176 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_cap_one_mask/1, xa_caps_to_mask_loop/2, xa_caps_to_mask/1, xa_mask_to_caps/1, xa_fncap_add_cap/2, xa_fncap_cap_member_p/2, xa_fncap_union_caps/2, xa_fncap_split_dyn/3, xa_fncap_ext_lookup/2, xa_fncap_push_cond/3, xa_fncap_push_case/3, xa_fncap_push_let_rhss/3, xa_fncap_push_letstar/3, xa_fncap_st_new/1, xa_fncap_st_cap/2, xa_fncap_st_mask/2, xa_fncap_st_evars/2, xa_fncap_st_targ/2, xa_fncap_st_callee/2, xa_fncap_st_ind/1, xa_fncap_st_ind_tracked/1, xa_fncap_ind_join/2, xa_fncap_st_escbi/3, xa_fncap_st_escpv/3, xa_fncap_st_escfn/2, xa_fncap_st_esclam/3, xa_fncap_st_pmapfn/2, xa_fncap_st_pmaplam/3, xa_fncap_st_uniq_bit/2, xa_fncap_st_uniq/1, xa_fncap_rawt_fn_eff/1, xa_fncap_rawt_may_be_fn_p/1, xa_fncap_rawt_or_fn_eff_loop/4, xa_fncap_rawt_or_fn_eff/1, xa_fncap_put_bnd/3, xa_fncap_init_bnd/3, xa_fncap_rawt_cont_eff/1, xa_fncap_bind_lam_params/2, xa_fncap_stub_params_ok_p/1, xa_fncap_pure_err_lam_p/3, xa_fncap_let_bnd_peff/4, xa_fncap_bind_let_bnds/3, xa_fncap_push_letstar_eff/4, xa_fncap_rawt_arg_eff/1, xa_fncap_rawt_arg_eff_list/2, xa_fncap_param_eff/2, xa_fncap_evars_all_in_p/2, xa_fncap_eff_params_loop/4, xa_fncap_callee_eff_params/2, xa_fncap_eff_param_at/2, xa_fncap_bnd_peff/2, xa_fncap_bnd_peff_any/2, xa_fncap_proj_bi_p/1, xa_fncap_fn_ret_evars_p/2, xa_fncap_rawt_calls_eff_p/1, xa_fncap_rawt_scalar_p/1, xa_fncap_rawt_nom_evars/2, xa_fncap_fn_nom_evars_p/2, xa_fncap_eff_tracked_p/4, xa_fncap_noret/2, xa_fncap_ret_ctor_p/2, xa_fncap_eff_tracked_ctx_p/3, xa_fncap_let_bnd_val/5, xa_fncap_chk_evars_decl/4, xa_fncap_fmt_mask_loop/2, xa_fncap_fmt_mask/1, xa_fncap_any_in_list_p/2, xa_fncap_ho_kind/1, xa_fncap_ho_req/1, xa_fncap_is_inline_lam_p/1, xa_fncap_pure_worker_kind_p/1, xa_fncap_scan_pure_arg/7, xa_fncap_scan_par_vec/7, xa_fncap_scan_ho/7, xa_fncap_scan_eff_args/10, xa_fncap_expand_eff_args/7, xa_fncap_scan_eff_args_loop/10, xa_fncap_cont_kind/2, xa_fncap_container_ctor_p/2, xa_fncap_cont_items/2, xa_fncap_cont_split_loop/5, xa_fncap_cont_split/2, xa_fncap_all_eff_eps/4, xa_fncap_cb_target/4, xa_fncap_dyn_eff_params/4, xa_fncap_scan_ho_cb/8, xa_fncap_push_exprs/3, xa_fncap_mark_uq_name/3, xa_fncap_names_in_up_p/2, xa_fncap_targs_in_up_p/2, xa_fncap_build_upstr_loop/4, xa_fncap_build_upstr/1, xa_fncap_rec_needs_uq_p/2, xa_fncap_scan_call/7, xa_fncap_sym_in_list_p/2, xa_fncap_dup_bnd_p/3, xa_fncap_lam_has_eff_param_p/1, xa_fncap_direct_push_let_rhss/3, xa_fncap_direct_let_shadows_p/2, xa_fncap_direct_push_letstar/5, xa_fncap_direct_push_cond/3, xa_fncap_direct_push_case/3, xa_fncap_var_direct_loop/2, xa_fncap_scan_let_bnds/9, xa_fncap_scan_letstar_bnds/7, xa_fncap_push_seq/4, xa_fncap_push_cond_ret/4, xa_fncap_push_case_ret/4, xa_fncap_push_if_ret/4, xa_fncap_values_comps/1, xa_fncap_push_values_loop/6, xa_fncap_push_values/4, xa_fncap_scan_loop/4, xa_fncap_targs_lams/2, xa_fncap_escbis_mask/3, xa_fncap_analyze_lam_work/15, xa_fncap_analyze_targs_loop/12, xa_fncap_analyze_lams/12, xa_fncap_has_unknown_ext_p/3, xa_fncap_collect_plams_loop/8, xa_fncap_push_body_loop/4, xa_fncap_push_body/3, xa_fncap_scan_exprs/5, xa_fncap_rawt_evars/2, xa_fncap_rawt_has_evar_p/1, xa_fncap_rawps_has_pair_p/1, xa_fncap_index_stypes/5, xa_fncap_build_epm/4, xa_fncap_build_idx/2, xa_fncap_init_one/7, xa_fncap_rec_needs_la_p/2, xa_fncap_init_info_seq/13, xa_fncap_init_chunk_loop/8, xa_fncap_init_chunk_worker/1, xa_fncap_mk_init_tasks/8, xa_fncap_merge_init_items/13, xa_fncap_merge_init_vec/15, xa_fncap_init_info_par/8, xa_fncap_init_info/9, xa_fncap_merge_deps/4, xa_fncap_targ_mask_work/5, xa_fncap_targs_has_dyn_p/1, xa_fncap_targs_has_poly_or_ind_p/5, xa_fncap_merge_targs/6, xa_fncap_check_targs_loop/8, xa_fncap_targs_dyn_ee_p/6, xa_fncap_targs_cont_ee_p/6, xa_fncap_targ_repub_p/6, xa_fncap_ret_pubs_evars_p/3, xa_fncap_any_cont_ee_p/5, xa_fncap_fp_step/6, xa_fncap_fp_loop/5, xa_fncap_chk_decl_allowed/3, xa_fncap_chk_inf_caps/5, xa_fncap_fn_mask/3, xa_fncap_unknown_ext_p/4, xa_fncap_fn_hasdyn_p/4, xa_fncap_check_pmapfns/5, xa_fncap_any_dep_eff_p/6, xa_fncap_targs_has_poly_or_unk_p/4, xa_fncap_lam_eff_p/6, xa_fncap_check_pelams/7, xa_fncap_esc_what/1, xa_fncap_check_escbis/5, xa_fncap_check_escfns/8, xa_fncap_check_elams/10, xa_fncap_deps_ext_dyneff_p/3, xa_fncap_pass1_loop/10, xa_fncap_pelams_ind_p/3, xa_fncap_deps_poly_or_ind_p/3, xa_fncap_dep_poly_or_ind_p/3, xa_fncap_pmapfns_ind_p/3, xa_fncap_check_pmap_ind/7, xa_fncap_param_idx_map/3, xa_fncap_int_in_list_p/2, xa_fncap_param_ind_loop/8]).

%% Maps one capability name to its bitmask (`io`=1, `fs-ro`=2, `fs-rw`=4, `fs`=6, `net`=8, `exec`=16,
%% `actors`=32, `jit`=64, `try`=128, `dyn`=256, `ffi`=512; composites `io+ffi`, `io+fs-ro`, `io+fs-rw` OR theirs).
xa_cap_one_mask(C) ->
    xa_str_case(
        C,
        ("io")(1),
        ("fs-ro")(2),
        ("fs-rw")(4),
        ("fs")(6),
        ("net")(8),
        ("exec")(16),
        ("actors")(32),
        ("jit")(64),
        ("try")(128),
        ("dyn")(256),
        ("ffi")(512),
        ("io+ffi")(513),
        ("io+fs-ro")(3),
        ("io+fs-rw")(5),
        t(0)
    ).

%% Folds a list of capability names into a combined capability bitmask.
xa_caps_to_mask_loop(Caps, Acc) ->
    case (Caps =:= nil orelse Caps =:= []) of
        true -> Acc;
        false -> xa_caps_to_mask_loop(al_cdr(Caps), (Acc bor xa_cap_one_mask(al_car(Caps))))
    end.

%% Converts a list of capability name strings into a single integer bitmask.
xa_caps_to_mask(Caps) ->
    xa_caps_to_mask_loop(Caps, 0).

%% Decodes a capability bitmask back into its ordered list of capability name strings.
xa_mask_to_caps(Mask) ->
    C9 = case (not ((Mask band 512) =:= 0)) of
        true -> ["ffi"];
        false -> nil
    end,
    C8 = case (not ((Mask band 256) =:= 0)) of
        true -> al_cons("dyn", C9);
        false -> C9
    end,
    C7 = case (not ((Mask band 128) =:= 0)) of
        true -> al_cons("try", C8);
        false -> C8
    end,
    C6 = case (not ((Mask band 64) =:= 0)) of
        true -> al_cons("jit", C7);
        false -> C7
    end,
    C5 = case (not ((Mask band 32) =:= 0)) of
        true -> al_cons("actors", C6);
        false -> C6
    end,
    C4 = case (not ((Mask band 16) =:= 0)) of
        true -> al_cons("exec", C5);
        false -> C5
    end,
    C3 = case (not ((Mask band 8) =:= 0)) of
        true -> al_cons("net", C4);
        false -> C4
    end,
    C2 = case (not ((Mask band 4) =:= 0)) of
        true -> al_cons("fs-rw", C3);
        false -> C3
    end,
    C1 = case (not ((Mask band 2) =:= 0)) of
        true -> al_cons("fs-ro", C2);
        false -> C2
    end,
    case (not ((Mask band 1) =:= 0)) of
        true -> al_cons("io", C1);
        false -> C1
    end.

%% Inserts a non-nil string into a small deduplicated capability/callee list.
xa_fncap_add_cap(C, Acc) ->
    case (C =:= nil orelse C =:= []) of
        true -> Acc;
        false -> case is_list(C) of
            true -> case al_truthy(xa_str_in_list_p(C, Acc)) of
                true -> Acc;
                false -> al_cons(C, Acc)
            end;
            false -> case al_truthy(xa_fncap_cap_member_p(C, Acc)) of
                true -> Acc;
                false -> al_cons(C, Acc)
            end
        end
    end.

%% Structural membership test for a non-string capability item, so an instantiated call-site effect
%% variable `("euv" e)` merges into an effect union without tripping the string-only fast path.
xa_fncap_cap_member_p(C, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= C) of
            true -> true;
            false -> xa_fncap_cap_member_p(C, al_cdr(Xs))
        end
    end.

%% Unions two deduplicated string lists used during per-function capability and escape scanning.
xa_fncap_union_caps(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false -> xa_fncap_union_caps(al_cdr(Cs), xa_fncap_add_cap(al_car(Cs), Acc))
    end.

%% Separates `"dyn"` from concrete capability names in a function's declared capability list.
xa_fncap_split_dyn(Cs, Hasdyn, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> al_cons(Hasdyn, lists:reverse(Acc));
        false -> case (al_car(Cs) =:= "dyn") of
            true -> xa_fncap_split_dyn(al_cdr(Cs), true, Acc);
            false -> xa_fncap_split_dyn(al_cdr(Cs), Hasdyn, al_cons(al_car(Cs), Acc))
        end
    end.

%% Looks up an external `.xao2` function's recorded capability bitmask under `" ?xc <name>"` in `globs`.
xa_fncap_ext_lookup(Nm, Globs) ->
    case (Globs =:= nil orelse Globs =:= []) of
        true -> nil;
        false ->
            H1 = xa_sb_get((" ?xc " ++ string:lowercase(Nm)), Globs),
            case al_null((H1 =:= nil orelse H1 =:= [])) of
                true -> H1;
                false -> xa_sb_get((" ?xc " ++ Nm), Globs)
            end
    end.

%% Pushes all test and body expressions of `cond` clauses onto the per-function capability scan stack.
xa_fncap_push_cond(Cls, Bnd, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            S1 = case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_push_exprs_with(Bnd, Stk, Cl);
                false -> Stk
            end,
            xa_fncap_push_cond(al_cdr(Cls), Bnd, S1)
    end.

%% Pushes all `case` clause bodies onto the per-function capability scan stack.
xa_fncap_push_case(Cls, Bnd, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            S1 = case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_push_exprs_with(Bnd, Stk, al_cdr(Cl));
                false -> Stk
            end,
            xa_fncap_push_case(al_cdr(Cls), Bnd, S1)
    end.

%% Pushes `let` initializer RHS expressions onto the per-function capability scan stack.
xa_fncap_push_let_rhss(Bnds, Bnd, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Stk;
        false ->
            B = al_car(Bnds),
            S1 = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_cons(al_cons(al_nth(1, B), Bnd), Stk);
                false -> Stk
            end,
            xa_fncap_push_let_rhss(al_cdr(Bnds), Bnd, S1)
    end.

%% Sequentially pushes `let*` initializer RHSs while extending lexical shadowing `bnd` for capability scanning.
xa_fncap_push_letstar(Bnds, Bnd, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(Bnd, Stk);
        false ->
            B = al_car(Bnds),
            case (al_null((is_list(B) andalso B =/= [])) orelse al_null(al_pairp(al_cdr(B)))) of
                true -> xa_fncap_push_letstar(al_cdr(Bnds), Bnd, Stk);
                false ->
                    S1 = al_cons(al_cons(al_nth(1, B), Bnd), Stk),
                    Nm = al_str(xa_mac_bnd_var(B)),
                    xa_fncap_push_letstar(al_cdr(Bnds), xa_avl_put(Nm, true, Bnd), S1)
            end
    end.

%% Scan state: (caps_mask calset callist ind effesc escfns esclams pmapfns pmaplams escbis hasu targs evars)
%% Allocates an empty 13-slot capability scan state seeded with initial capability mask `caps0`.
xa_fncap_st_new(Caps0) ->
    [Caps0, nil, nil, nil, nil, nil, nil, nil, nil, nil, 0, nil, nil].

%% Sets a required capability's bit in slot 0 of the capability scan state.
xa_fncap_st_cap(St, Rc) ->
    case (Rc =:= nil orelse Rc =:= []) of
        true -> St;
        false ->
            Cm = xa_cap_one_mask(Rc),
            Oldm = al_nth(0, St),
            case ((Oldm band Cm) =:= Cm) of
                true -> St;
                false ->
                    [
                        (Oldm bor Cm),
                        al_nth(1, St),
                        al_nth(2, St),
                        al_nth(3, St),
                        al_nth(4, St),
                        al_nth(5, St),
                        al_nth(6, St),
                        al_nth(7, St),
                        al_nth(8, St),
                        al_nth(9, St),
                        al_nth(10, St),
                        al_nth(11, St),
                        al_nth(12, St)
                    ]
            end
    end.

%% Bitwise-ORs a capability bitmask directly into slot 0 of the capability scan state.
xa_fncap_st_mask(St, Mask) ->
    Oldm = al_nth(0, St),
    case ((Oldm band Mask) =:= Mask) of
        true -> St;
        false ->
            [
                (Oldm bor Mask),
                al_nth(1, St),
                al_nth(2, St),
                al_nth(3, St),
                al_nth(4, St),
                al_nth(5, St),
                al_nth(6, St),
                al_nth(7, St),
                al_nth(8, St),
                al_nth(9, St),
                al_nth(10, St),
                al_nth(11, St),
                al_nth(12, St)
            ]
    end.

%% Unions invoked polymorphic effect variable names `evs` into slot 12 (`evars`) of the capability scan state.
xa_fncap_st_evars(St, Evs) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> St;
        false ->
            [
                al_nth(0, St),
                al_nth(1, St),
                al_nth(2, St),
                al_nth(3, St),
                al_nth(4, St),
                al_nth(5, St),
                al_nth(6, St),
                al_nth(7, St),
                al_nth(8, St),
                al_nth(9, St),
                al_nth(10, St),
                al_nth(11, St),
                xa_fncap_union_caps(Evs, al_nth(12, St))
            ]
    end.

%% Records a typed-effect call-site argument entry in slot 11 (`targs`) of the capability scan state.
xa_fncap_st_targ(St, Item) ->
    [
        al_nth(0, St),
        al_nth(1, St),
        al_nth(2, St),
        al_nth(3, St),
        al_nth(4, St),
        al_nth(5, St),
        al_nth(6, St),
        al_nth(7, St),
        al_nth(8, St),
        al_nth(9, St),
        al_nth(10, St),
        al_cons(Item, al_nth(11, St)),
        al_nth(12, St)
    ].

%% Records a direct user-function call dependency in slots 1–2 of the capability scan state.
xa_fncap_st_callee(St, Hn) ->
    case (not al_null(xa_sb_has_p(Hn, al_nth(1, St)))) of
        true -> St;
        false ->
            [
                al_nth(0, St),
                xa_avl_put(Hn, true, al_nth(1, St)),
                al_cons(Hn, al_nth(2, St)),
                al_nth(3, St),
                al_nth(4, St),
                al_nth(5, St),
                al_nth(6, St),
                al_nth(7, St),
                al_nth(8, St),
                al_nth(9, St),
                al_nth(10, St),
                al_nth(11, St),
                al_nth(12, St)
            ]
    end.

%% Marks slot 3 (`ind`) when a function performs an indirect/dynamic closure call whose target carries no
%% tracked effect; `t` always wins over an earlier effect-tracked `'tracked` marker.
xa_fncap_st_ind(St) ->
    case (al_nth(3, St) =:= true) of
        true -> St;
        false ->
            [
                al_nth(0, St),
                al_nth(1, St),
                al_nth(2, St),
                true,
                al_nth(4, St),
                al_nth(5, St),
                al_nth(6, St),
                al_nth(7, St),
                al_nth(8, St),
                al_nth(9, St),
                al_nth(10, St),
                al_nth(11, St),
                al_nth(12, St)
            ]
    end.

%% Marks slot 3 (`ind`) as an EFFECT-TRACKED dynamic closure call: the target's effect is published by a
%% type the effect checker already charges the caller for (a callback read out of an `(Router !e)` field,
%% say), so `!dyn` isolation does not have to cover it even when the module has escaping effectful closures.
xa_fncap_st_ind_tracked(St) ->
    case al_null(al_nth(3, St)) of
        true ->
            [
                al_nth(0, St),
                al_nth(1, St),
                al_nth(2, St),
                tracked,
                al_nth(4, St),
                al_nth(5, St),
                al_nth(6, St),
                al_nth(7, St),
                al_nth(8, St),
                al_nth(9, St),
                al_nth(10, St),
                al_nth(11, St),
                al_nth(12, St)
            ];
        false -> St
    end.

%% Joins two indirection markers: an untracked call (`t`) wins over an effect-tracked one (`'tracked`),
%% which wins over no indirection at all.
xa_fncap_ind_join(A, B) ->
    case ((A =:= true) orelse (B =:= true)) of
        true -> true;
        false -> case ((A =:= nil orelse A =:= []) andalso (B =:= nil orelse B =:= [])) of
            true -> nil;
            false -> case (((A =:= nil orelse A =:= []) orelse (A =:= tracked)) andalso
                ((B =:= nil orelse B =:= []) orelse (B =:= tracked))) of
                true -> tracked;
                false -> true
            end
        end
    end.

%% Records an effectful builtin escaping as a first-class value (setting `effesc`, `caps_mask`, and `escbis`).
xa_fncap_st_escbi(St, Nm, Rc) ->
    Nc = (al_nth(0, St) bor xa_cap_one_mask(Rc)),
    Nb = xa_fncap_add_cap(Nm, al_nth(9, St)),
    [
        Nc,
        al_nth(1, St),
        al_nth(2, St),
        al_nth(3, St),
        true,
        al_nth(5, St),
        al_nth(6, St),
        al_nth(7, St),
        al_nth(8, St),
        Nb,
        al_nth(10, St),
        al_nth(11, St),
        al_nth(12, St)
    ].

%% Records an effect-carrying parameter or binding escaping as a first-class value: same bookkeeping as
%% `xa-fncap-st-escbi`, but tagged so the `!dyn` diagnostic does not call it an effectful builtin.
xa_fncap_st_escpv(St, Nm, Rc) ->
    xa_fncap_st_escbi(St, (" ?pv " ++ Nm), Rc).

%% Records a user function escaping as a first-class value in `escfns` (slot 5) for post-fixpoint effect checks.
xa_fncap_st_escfn(St, Nm) ->
    Nf = xa_fncap_add_cap(Nm, al_nth(5, St)),
    [
        al_nth(0, St),
        al_nth(1, St),
        al_nth(2, St),
        al_nth(3, St),
        al_nth(4, St),
        Nf,
        al_nth(6, St),
        al_nth(7, St),
        al_nth(8, St),
        al_nth(9, St),
        al_nth(10, St),
        al_nth(11, St),
        al_nth(12, St)
    ].

%% Records an escaping `lambda` `(bnd body)` in `esclams` (slot 6) for deferred nested effect analysis.
xa_fncap_st_esclam(St, Nbnd, Lbody) ->
    [
        al_nth(0, St),
        al_nth(1, St),
        al_nth(2, St),
        al_nth(3, St),
        al_nth(4, St),
        al_nth(5, St),
        al_cons([Nbnd, Lbody], al_nth(6, St)),
        al_nth(7, St),
        al_nth(8, St),
        al_nth(9, St),
        al_nth(10, St),
        al_nth(11, St),
        al_nth(12, St)
    ].

%% Records a user function passed as a parallel worker (`pmap`/`pmap-vec`/`pfold`/`par-let`/`future`) for
%% purity verification.
xa_fncap_st_pmapfn(St, Nm) ->
    Np = xa_fncap_add_cap(Nm, al_nth(7, St)),
    [
        al_nth(0, St),
        al_nth(1, St),
        al_nth(2, St),
        al_nth(3, St),
        al_nth(4, St),
        al_nth(5, St),
        al_nth(6, St),
        Np,
        al_nth(8, St),
        al_nth(9, St),
        al_nth(10, St),
        al_nth(11, St),
        al_nth(12, St)
    ].

%% Records an inline lambda passed as a parallel worker in `pmaplams` (slot 8) for worker-purity verification.
xa_fncap_st_pmaplam(St, Nbnd, Lbody) ->
    [
        al_nth(0, St),
        al_nth(1, St),
        al_nth(2, St),
        al_nth(3, St),
        al_nth(4, St),
        al_nth(5, St),
        al_nth(6, St),
        al_nth(7, St),
        al_cons([Nbnd, Lbody], al_nth(8, St)),
        al_nth(9, St),
        al_nth(10, St),
        al_nth(11, St),
        al_nth(12, St)
    ].

%% Sets bitmask flags in `hasu` (slot 10): bit 1 marks real uniqueness/arena use, bit 2 marks a typed
%% `let`/`let*`/`lambda`/`bind` annotation wrapper requiring `xa-gtyp-check-mod-lim` and post-typecheck stripping.
xa_fncap_st_uniq_bit(St, Bit) ->
    Old = al_nth(10, St),
    case ((Old band Bit) =:= Bit) of
        true -> St;
        false ->
            [
                al_nth(0, St),
                al_nth(1, St),
                al_nth(2, St),
                al_nth(3, St),
                al_nth(4, St),
                al_nth(5, St),
                al_nth(6, St),
                al_nth(7, St),
                al_nth(8, St),
                al_nth(9, St),
                (Old bor Bit),
                al_nth(11, St),
                al_nth(12, St)
            ]
    end.

%% Sets bit 1 of `hasu` (slot 10) when `__xa_uniq`, `with-arena`, or a `!T` lambda param is encountered to
%% trigger uniqueness checking.
xa_fncap_st_uniq(St) ->
    xa_fncap_st_uniq_bit(St, 1).

%% Parses a raw parameter type as an explicit effect-annotated `(fn (A ...) R eff)` (unwrapping `(? ...)`), returning `("eff" mask evars)` or `nil`.
xa_fncap_rawt_fn_eff(Rawt) ->
    case ((is_list(Rawt) andalso Rawt =/= []) andalso
        al_truthy(xa_proper_list_p(Rawt)) andalso
        is_atom(al_car(Rawt)) andalso
        (string:lowercase(al_str(al_car(Rawt))) =:= "?") andalso
        (xa_list_len(al_cdr(Rawt)) =:= 1)) of
        true -> xa_fncap_rawt_fn_eff(al_nth(1, Rawt));
        false -> case ((is_list(Rawt) andalso Rawt =/= []) andalso
            al_truthy(xa_proper_list_p(Rawt)) andalso
            is_atom(al_car(Rawt)) andalso
            (string:lowercase(al_str(al_car(Rawt))) =:= "or")) of
            true -> xa_fncap_rawt_or_fn_eff(al_cdr(Rawt));
            false -> case ((is_list(Rawt) andalso Rawt =/= []) andalso
                al_truthy(xa_proper_list_p(Rawt)) andalso
                is_atom(al_car(Rawt)) andalso
                (string:lowercase(al_str(al_car(Rawt))) =:= "fn") andalso
                (xa_list_len(al_cdr(Rawt)) =:= 3)) of
                true -> xa_parse_fn_type_eff(al_nth(3, Rawt), nil, nil);
                false -> nil
            end
        end
    end.

%% True when a raw union member without an explicit `(fn ... eff)` annotation may still hold an unannotated callable
%% (`any`, bare `fn`/`function`, effect-less `(fn ...)`/`(function ...)`, or a nullable wrapper around one).
xa_fncap_rawt_may_be_fn_p(Rawt) ->
    case (Rawt =:= nil orelse Rawt =:= []) of
        true -> nil;
        false -> case is_atom(Rawt) of
            true -> xa_str_in(string:lowercase(al_str(Rawt)), "any", "fn", "function");
            false -> case ((is_list(Rawt) andalso Rawt =/= []) andalso
                al_truthy(xa_proper_list_p(Rawt)) andalso
                is_atom(al_car(Rawt))) of
                true -> Hs = string:lowercase(al_str(al_car(Rawt))),
                case al_truthy(xa_str_in(Hs, "fn", "function")) of
                    true -> true;
                    false -> case ((Hs =:= "?") andalso (xa_list_len(al_cdr(Rawt)) =:= 1)) of
                        true -> xa_fncap_rawt_may_be_fn_p(al_nth(1, Rawt));
                        false -> nil
                    end
                end;
                false -> nil
            end
        end
    end.

%% Worker of `xa-fncap-rawt-or-fn-eff` joining the effects of every effect-annotated callable member in a union,
%% returning `nil` (opaque callable) if any member may hold an unannotated callable or if no member carries an effect.
xa_fncap_rawt_or_fn_eff_loop(Ms, Found, Mask, Evs) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true ->
            case al_truthy(Found) of
                true -> ["eff", Mask, Evs];
                false -> nil
            end;
        false ->
            M = al_car(Ms),
            Pe = xa_fncap_rawt_fn_eff(M),
            case (not (Pe =:= nil orelse Pe =:= [])) of
                true -> xa_fncap_rawt_or_fn_eff_loop(
                    al_cdr(Ms),
                    true,
                    (Mask bor al_nth(1, Pe)),
                    xa_fncap_union_caps(al_nth(2, Pe), Evs)
                );
                false -> case al_truthy(xa_fncap_rawt_may_be_fn_p(M)) of
                    true -> nil;
                    false -> xa_fncap_rawt_or_fn_eff_loop(al_cdr(Ms), Found, Mask, Evs)
                end
            end
    end.

%% Returns the joined effect spec of all effect-annotated `(fn ...)` members of a union annotation, or `nil` when any
%% member is an unannotated callable (`any`/`fn`/effect-less `(fn ...)`) so impure union arms cannot masquerade as pure.
xa_fncap_rawt_or_fn_eff(Ms) ->
    xa_fncap_rawt_or_fn_eff_loop(Ms, nil, 0, nil).

%% Builds initial lexical binding map `bnd0` mapping each parameter to `("eff" mask evars)` if effect-annotated,
%% to `("eff" mask evars "cont")` if it is a CONTAINER of effect-polymorphic callbacks, else `t`. A `"cont"`
%% entry is read only by the effect-tracking test (`xa-fncap-eff-tracked-p`): every escape rule keeps
%% ignoring it, because merely projecting a callback out of such a parameter is not an escape.
%% Binds `nm` to `val` in `bnd`, recording `" ?has_eff_bnd"` whenever `val` carries an effect or tracked status.
xa_fncap_put_bnd(Nm, Val, Bnd) ->
    case (Val =:= true) of
        true -> xa_avl_put(Nm, true, Bnd);
        false -> xa_avl_put(" ?has_eff_bnd", true, xa_avl_put(Nm, Val, Bnd))
    end.

%% Seeds the capability scanner's lexical binding map `bnd` from function parameters with effect-annotated entries marked.
xa_fncap_init_bnd(Params, Rawps, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Nm = al_str(al_car(Params)),
            Rt = case (is_list(Rawps) andalso Rawps =/= []) of
                true -> al_car(Rawps);
                false -> nil
            end,
            Pe = xa_fncap_rawt_fn_eff(Rt),
            Ce = case (Pe =:= nil orelse Pe =:= []) of
                true -> xa_fncap_rawt_cont_eff(Rt);
                false -> nil
            end,
            Rnext = case (is_list(Rawps) andalso Rawps =/= []) of
                true -> al_cdr(Rawps);
                false -> nil
            end,
            xa_fncap_init_bnd(
                al_cdr(Params),
                Rnext,
                xa_fncap_put_bnd(
                    Nm,
                    case (not (Pe =:= nil orelse Pe =:= [])) of
                        true -> Pe;
                        false -> case (not (Ce =:= nil orelse Ce =:= [])) of
                            true -> Ce;
                            false -> true
                        end
                    end,
                    Acc
                )
            )
    end.

%% Effect spec of a parameter whose effect-polymorphic callbacks sit inside a container type
%% (`(list (fn (A) R !e))`, `(map K (fn (A) R !e))`), tagged `"cont"`, or `nil` when it carries none or when any
%% other slot of it could hold an unannotated callable (`xa-fncap-rawt-calls-eff-p`), which a projection could read.
xa_fncap_rawt_cont_eff(Rawt) ->
    Pe = xa_fncap_rawt_arg_eff(Rawt),
    case ((is_list(Pe) andalso Pe =/= []) andalso
        (not al_null(al_nth(2, Pe))) andalso
        al_truthy(xa_fncap_rawt_calls_eff_p([Rawt]))) of
        true -> ["eff", al_nth(1, Pe), al_nth(2, Pe), "cont"];
        false -> nil
    end.

%% Extends `bnd` with lambda parameters from `rawps` as plain opaque bindings, never trusting a `(fn ... eff)`
%% annotation on them: nothing verifies what a caller passes to a lambda, so calling one must stay an `ind`/`!dyn` call.
xa_fncap_bind_lam_params(Rawps, Bnd) ->
    case (Rawps =:= nil orelse Rawps =:= []) of
        true -> Bnd;
        false ->
            P = al_car(Rawps),
            case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso al_pairp(al_cdr(P))) of
                true -> xa_fncap_bind_lam_params(al_cdr(Rawps), xa_avl_put(al_str(al_car(P)), true, Bnd));
                false -> case is_atom(P) of
                    true -> xa_fncap_bind_lam_params(al_cdr(Rawps), xa_avl_put(al_str(P), true, Bnd));
                    false -> xa_fncap_bind_lam_params(al_cdr(Rawps), Bnd)
                end
            end
    end.

%% True when `ps` is a proper list of plain 2-element `(param type)` pairs with no `&rest`, refinements, or
%% `error` parameter shadowing the builtin `error`.
xa_fncap_stub_params_ok_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xa_proper_list_p(P)) andalso
                (xa_list_len(P) =:= 2) andalso
                is_atom(al_car(P)) andalso
                (not (string:lowercase(al_str(al_car(P))) =:= "error")) andalso
                (not (string:lowercase(al_str(al_car(P))) =:= "&rest"))) of
                true -> xa_fncap_stub_params_ok_p(al_cdr(Ps));
                false -> nil
            end
        end
    end.

%% True when `val` is a literal 5-element `(lambda ((p0 T0) ...) -> R (error "<msg>"))` stub with no header
%% contracts/refinements and unshadowed builtin `error` (not in `bnd`, `funs`, or its own parameters), so its
%% declared effect annotation stays sound even under `--no-typecheck`.
xa_fncap_pure_err_lam_p(Val, Bnd, Funs) ->
    case (is_list(Val) andalso Val =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(Val)) of
                true ->
                    case (xa_list_len(Val) =:= 5) of
                        true ->
                            case is_atom(al_car(Val)) of
                                true ->
                                    case (string:lowercase(al_str(al_car(Val))) =:= "lambda") of
                                        true ->
                                            case al_truthy(xa_fncap_stub_params_ok_p(al_nth(1, Val))) of
                                                true ->
                                                    case is_atom(al_nth(2, Val)) of
                                                        true ->
                                                            case (al_str(al_nth(2, Val)) =:= "->") of
                                                                true ->
                                                                    case al_null(xa_sb_has_p("error", Bnd)) of
                                                                        true ->
                                                                            case al_null(xa_sb_has_p("error", Funs)) of
                                                                                true ->
                                                                                    begin
                                                                                        Body = al_nth(4, Val),
                                                                                        case (is_list(Body) andalso Body =/= []) of
                                                                                            true ->
                                                                                                case al_truthy(xa_proper_list_p(Body)) of
                                                                                                    true ->
                                                                                                        ((xa_list_len(Body) =:= 2) andalso
                                                                                                            is_atom(al_car(Body)) andalso
                                                                                                            (al_str(al_car(Body)) =:= "error") andalso
                                                                                                            is_list(al_nth(1, Body)));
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

%% Extracts an explicit `(fn ... eff)` effect annotation from a typed `let` binding's 3-arg `(__xa_uniq _ rhs (quote T))`
%% RHS, trusting it only for a literal lambda whose body the checker itself walks (or an unshadowed pure
%% `(error "<msg>")` stub when `--no-typecheck` is set), never for an opaque value.
xa_fncap_let_bnd_peff(B, Notc, Bnd, Funs) ->
    case (al_null((is_list(B) andalso B =/= [])) orelse al_null(al_pairp(al_cdr(B)))) of
        true -> nil;
        false ->
            Rhs = al_nth(1, B),
            case ((is_list(Rhs) andalso Rhs =/= []) andalso
                is_atom(al_car(Rhs)) andalso
                (al_str(al_car(Rhs)) =:= "__xa_uniq") andalso
                al_pairp(al_cdr(Rhs)) andalso
                al_pairp(al_cdr(al_cdr(Rhs))) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(Rhs)))) andalso
                al_pairp(al_nth(3, Rhs)) andalso
                (al_car(al_nth(3, Rhs)) =:= quote) andalso
                al_pairp(al_cdr(al_nth(3, Rhs)))) of
                true ->
                    Pe = xa_fncap_rawt_fn_eff(al_nth(1, al_nth(3, Rhs))),
                    Val = al_nth(2, Rhs),
                    case ((is_list(Val) andalso Val =/= []) andalso
                        is_atom(al_car(Val)) andalso
                        (string:lowercase(al_str(al_car(Val))) =:= "lambda") andalso
                        ((Notc =:= nil orelse Notc =:= []) orelse
                            ((not (Funs =:= 'no-funs')) andalso al_truthy(xa_fncap_pure_err_lam_p(Val, Bnd, Funs))))) of
                        true -> Pe;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Extends `bnd` with parallel `let` bindings, preserving typed `(fn ... eff)` annotations when typechecking is enabled.
xa_fncap_bind_let_bnds(Bnds, Bnd, Notc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Bnd;
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true ->
                    Nm = al_str(xa_mac_bnd_var(B)),
                    Pe = xa_fncap_let_bnd_peff(B, Notc, Bnd, 'no-funs'),
                    xa_fncap_bind_let_bnds(
                        al_cdr(Bnds),
                        xa_fncap_put_bnd(
                            Nm,
                            case (Pe =:= nil orelse Pe =:= []) of
                                true -> true;
                                false -> Pe
                            end,
                            Bnd
                        ),
                        Notc
                    );
                false -> xa_fncap_bind_let_bnds(al_cdr(Bnds), Bnd, Notc)
            end
    end.

%% Sequentially pushes `let*` initializer RHSs while extending `bnd` with explicit `(fn ... eff)` annotations when typechecking is enabled.
xa_fncap_push_letstar_eff(Bnds, Bnd, Stk, Notc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(Bnd, Stk);
        false ->
            B = al_car(Bnds),
            case (al_null((is_list(B) andalso B =/= [])) orelse al_null(al_pairp(al_cdr(B)))) of
                true -> xa_fncap_push_letstar_eff(al_cdr(Bnds), Bnd, Stk, Notc);
                false ->
                    S1 = al_cons(al_cons(al_nth(1, B), Bnd), Stk),
                    Nm = al_str(xa_mac_bnd_var(B)),
                    Pe = xa_fncap_let_bnd_peff(B, Notc, Bnd, 'no-funs'),
                    xa_fncap_push_letstar_eff(
                        al_cdr(Bnds),
                        xa_fncap_put_bnd(
                            Nm,
                            case (Pe =:= nil orelse Pe =:= []) of
                                true -> true;
                                false -> Pe
                            end,
                            Bnd
                        ),
                        S1,
                        Notc
                    )
            end
    end.

%% Effect carried by a parameter whose EFFECT-POLYMORPHIC callbacks sit INSIDE a container
%% (`(list (fn (A) R !e))`, `(map K (fn (A) R !e))`, `(tuple i64 (fn (A) R !e))`), so an effectful function
%% may be built into such an argument exactly as it may be passed directly, bounded by the effect the call
%% site instantiates. Only the argument-checking path uses this wider search; a parameter's own binding
%% keeps the narrow `xa-fncap-rawt-fn-eff` reading, and a nominal effect argument such as `(Router !e)` is
%% left to the precise generic checker.
xa_fncap_rawt_arg_eff(Rawt) ->
    Direct = xa_fncap_rawt_fn_eff(Rawt),
    case (not (Direct =:= nil orelse Direct =:= [])) of
        true -> Direct;
        false -> case (al_null((is_list(Rawt) andalso Rawt =/= [])) orelse
            al_null(xa_proper_list_p(Rawt)) orelse
            al_null(is_atom(al_car(Rawt)))) of
            true -> nil;
            false -> Hs = string:lowercase(al_str(al_car(Rawt))),
            case (Hs =:= "fn") of
                true -> nil;
                false -> xa_fncap_rawt_arg_eff_list(al_cdr(Rawt), nil)
            end
        end
    end.

%% Returns the single EFFECT-POLYMORPHIC callback effect a container type's arguments agree on, `nil` when
%% there is none, or `'multi` when two different ones appear (which no single positional effect can
%% describe). Only an effect variable widens the escape rule: a container of concretely effectful callbacks
%% keeps the historical "cannot escape as first-class value without !dyn" treatment.
xa_fncap_rawt_arg_eff_list(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false ->
            Pe = xa_fncap_rawt_arg_eff(al_car(Xs)),
            case (Pe =:= multi) of
                true -> multi;
                false -> case ((Pe =:= nil orelse Pe =:= []) orelse al_null(al_nth(2, Pe))) of
                    true -> xa_fncap_rawt_arg_eff_list(al_cdr(Xs), Acc);
                    false -> case (Acc =:= nil orelse Acc =:= []) of
                        true -> xa_fncap_rawt_arg_eff_list(al_cdr(Xs), Pe);
                        false -> case (Acc =:= Pe) of
                            true -> xa_fncap_rawt_arg_eff_list(al_cdr(Xs), Acc);
                            false -> multi
                        end
                    end
                end
            end
    end.

%% Collects `(idx . ("eff" mask evars))` entries for all effect-carrying parameters of `rawps`.
%% Effect an argument at this parameter must satisfy. A direct `(fn ... eff)` annotation always counts; a
%% container's element effect counts only when the callee itself declares every effect variable it names,
%% because only then can the callee propagate that effect to its own caller.
xa_fncap_param_eff(Rawt, Decl) ->
    Direct = xa_fncap_rawt_fn_eff(Rawt),
    case (not (Direct =:= nil orelse Direct =:= [])) of
        true -> Direct;
        false ->
            Pe = xa_fncap_rawt_arg_eff(Rawt),
            case ((is_list(Pe) andalso Pe =/= []) andalso
                al_truthy(xa_fncap_evars_all_in_p(al_nth(2, Pe), Decl))) of
                true -> Pe;
                false -> nil
            end
    end.

%% Tests whether every effect variable name in `evs` is declared in `target`.
xa_fncap_evars_all_in_p(Evs, Target) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> true;
        false -> case (is_list(al_car(Evs)) andalso al_truthy(xa_str_in_list_p(al_car(Evs), Target))) of
            true -> xa_fncap_evars_all_in_p(al_cdr(Evs), Target);
            false -> nil
        end
    end.

%% Collect declared effect-parameter indices for a generic function signature.
xa_fncap_eff_params_loop(Rawps, Idx, Decl, Acc) ->
    case (Rawps =:= nil orelse Rawps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pe = xa_fncap_param_eff(al_car(Rawps), Decl),
            xa_fncap_eff_params_loop(
                al_cdr(Rawps),
                (Idx + 1),
                Decl,
                case (Pe =:= nil orelse Pe =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(Idx, Pe), Acc)
                end
            )
    end.

%% Looks up the list of effect-annotated `(idx . eff)` parameters for `callee` from `stypes` (`nil` if none).
xa_fncap_callee_eff_params(Callee, Stypes) ->
    case (Stypes =:= nil orelse Stypes =:= []) of
        true -> nil;
        false ->
            Ghit = xa_sb_get_val((" ?gfn:" ++ Callee), Stypes),
            case (Ghit =:= nil orelse Ghit =:= []) of
                true -> nil;
                false -> xa_fncap_eff_params_loop(al_car(Ghit), 0, xa_sb_get_val((" ?fneffdecl:" ++ Callee), Stypes), nil)
            end
    end.

%% Returns the `("eff" mask evars)` spec for positional index `idx` from an `eps` alist, or `nil`.
xa_fncap_eff_param_at(Idx, Eps) ->
    case (Eps =:= nil orelse Eps =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Eps)) =:= Idx) of
            true -> al_cdr(al_car(Eps));
            false -> xa_fncap_eff_param_at(Idx, al_cdr(Eps))
        end
    end.

%% Checks whether `bnd` binds `nm` to an unshadowed effect-annotated parameter `("eff" mask evars)`, returning it or `nil`.
%% A `"cont"` container binding is deliberately NOT returned here: projecting a callback out of a container
%% is not a call of it and not an escape of it, so every caller of this lookup keeps its previous behavior.
xa_fncap_bnd_peff(Nm, Bnd) ->
    Pe = xa_fncap_bnd_peff_any(Nm, Bnd),
    case ((not (Pe =:= nil orelse Pe =:= [])) andalso al_null(xa_nth_safe(3, Pe))) of
        true -> Pe;
        false -> nil
    end.

%% Same lookup as `xa-fncap-bnd-peff`, but container (`"cont"`) bindings count too: used only to decide
%% whether a dynamic call target is effect-tracked.
xa_fncap_bnd_peff_any(Nm, Bnd) ->
    Bh = xa_avl_get(Nm, Bnd),
    case ((not (Bh =:= nil orelse Bh =:= [])) andalso
        al_pairp(al_cdr(Bh)) andalso
        (al_car(al_cdr(Bh)) =:= "eff")) of
        true -> al_cdr(Bh);
        false -> nil
    end.

%% Builtins that read a callback back out of a container: the effect an effect-tracked container publishes
%% travels with the element, so calling that element is still an accounted dynamic call.
xa_fncap_proj_bi_p(Bn) ->
    xa_str_in(
        Bn,
        "car",
        "cdr",
        "at",
        "vec-ref",
        "pvec-get",
        "get",
        "get-or",
        "map-get",
        "map-get-or",
        "vec-get-or",
        "pvec-get-or",
        "list-head-or",
        "first",
        "second",
        "third",
        "last",
        "rest"
    ).

%% True when module function `fn` publishes an effect variable in its declared return type, EVERY such variable
%% also occurs in one of its parameter types, and every callable slot of that return type is an effect-annotated
%% function type (`xa-fncap-rawt-calls-eff-p`), so whatever a projection reads out of the result carries an effect
%% the call site binds from an argument (a generated `Router-routes` field accessor, say). A return effect variable
%% no parameter mentions is bound by nothing at a call site (`(def (get-h !e) ((r any)) -> (fn (map) map !e) ...)`),
%% and an `any` or effect-less slot (`(pair (fn (i64) i64 !e) any)`) charges no effect, so neither makes a dynamic
%% call through the result effect-tracked.
xa_fncap_fn_ret_evars_p(Fn, Stypes) ->
    Ghit = case (Stypes =:= nil orelse Stypes =:= []) of
        true -> nil;
        false -> xa_sb_get_val((" ?gfn:" ++ Fn), Stypes)
    end,
    case (Ghit =:= nil orelse Ghit =:= []) of
        true -> nil;
        false ->
            Revs = xa_fncap_rawt_evars([al_cdr(Ghit)], nil),
            case (not (Revs =:= nil orelse Revs =:= [])) of
                true ->
                    case al_truthy(xa_fncap_evars_all_in_p(Revs, xa_fncap_rawt_evars(al_car(Ghit), nil))) of
                        true ->
                            xa_fncap_rawt_calls_eff_p([al_cdr(Ghit)]);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when every component of the raw types in worklist `stk` that can hold a callable is a function type with an
%% explicit effect annotation. Scalars qualify; `any`, a bare `fn`, an effect-less `(fn (A) R)`, a bare container
%% name, a type parameter and a nominal type do not, since a call through such a slot charges no known effect.
xa_fncap_rawt_calls_eff_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_number(X) of
                true -> xa_fncap_rawt_calls_eff_p(Rem);
                false -> case is_atom(X) of
                    true -> case al_truthy(xa_fncap_rawt_scalar_p(string:lowercase(al_str(X)))) of
                        true -> xa_fncap_rawt_calls_eff_p(Rem);
                        false -> nil
                    end;
                    false -> case (al_null((is_list(X) andalso X =/= [])) orelse
                        al_null(xa_proper_list_p(X)) orelse
                        al_null(is_atom(al_car(X)))) of
                        true -> nil;
                        false -> Hs = string:lowercase(al_str(al_car(X))),
                        case (Hs =:= "fn") of
                            true -> case al_null(xa_fncap_rawt_fn_eff(X)) of
                                true -> nil;
                                false -> xa_fncap_rawt_calls_eff_p(Rem)
                            end;
                            false -> case al_truthy(xa_str_in(Hs, "list", "vec", "pvec", "pair", "tuple", "?", "or", "values", "map", "future")) of
                                true -> xa_fncap_rawt_calls_eff_p(xa_rev_prepend(al_cdr(X), Rem));
                                false -> case al_truthy(xa_fncap_rawt_scalar_p(Hs)) of
                                    true -> xa_fncap_rawt_calls_eff_p(Rem);
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Base type names whose values are never callable (numbers, strings, symbols, actor handles, strbuf, packed vectors).
xa_fncap_rawt_scalar_p(S) ->
    case xa_str_in(
        S,
        "i64",
        "f64",
        "f32",
        "i32",
        "u8",
        "bool",
        "str",
        "sym",
        "nil",
        "slice",
        "strbuf",
        "ext-bytes",
        "mut-bytes",
        "pid"
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_str_in(S, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec")
    end.

%% Collects the effect variables a worklist of raw types passes as NOMINAL effect arguments (the `!e` of
%% `(r (Router !e))` or `(r (Router (!e !io)))`). A function type's own effect slot is skipped: the typed-effect
%% argument checks already cover a callback passed there, while nothing outside the type checker sees a nominal arg.
xa_fncap_rawt_nom_evars(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> Ev = xa_eff_token_name(X),
                xa_fncap_rawt_nom_evars(
                    Rem,
                    case is_list(Ev) of
                        true -> xa_fncap_add_cap(Ev, Acc);
                        false -> Acc
                    end
                );
                false -> case (al_null((is_list(X) andalso X =/= [])) orelse al_null(xa_proper_list_p(X))) of
                    true -> xa_fncap_rawt_nom_evars(Rem, Acc);
                    false -> case (is_atom(al_car(X)) andalso (string:lowercase(al_str(al_car(X))) =:= "fn")) of
                        true -> Ps = xa_nth_safe(1, X),
                        R1 = al_cons(xa_nth_safe(2, X), Rem),
                        xa_fncap_rawt_nom_evars(
                            case al_truthy(xa_proper_list_p(Ps)) of
                                true -> xa_rev_prepend(Ps, R1);
                                false -> R1
                            end,
                            Acc
                        );
                        false -> case al_truthy(xa_eff_list_targ_p(X)) of
                            true -> xa_fncap_rawt_nom_evars(xa_rev_prepend(X, Rem), Acc);
                            false -> xa_fncap_rawt_nom_evars(xa_rev_prepend(al_cdr(X), Rem), Acc)
                        end
                    end
                end
            end
    end.

%% True when module function `fn` declares an effect variable that one of its parameters takes as a nominal
%% effect argument (`(r (Router !e))`). Only a DIRECT call lets the type checker instantiate that variable from
%% the argument and charge the caller for it, so a `funcall`/`apply`/`spawn` naming `fn` is an unaccounted
%% dynamic call (`(funcall dispatch io-router req)` would otherwise run the `!io` handler uncharged).
xa_fncap_fn_nom_evars_p(Fn, Stypes) ->
    Ghit = case (Stypes =:= nil orelse Stypes =:= []) of
        true -> nil;
        false -> xa_sb_get_val((" ?gfn:" ++ Fn), Stypes)
    end,
    ((not (Ghit =:= nil orelse Ghit =:= [])) andalso
        (not al_null(xa_sb_get_val((" ?fneffdecl:" ++ Fn), Stypes))) andalso
        (not al_null(xa_fncap_rawt_nom_evars(al_car(Ghit), nil)))).

%% Tests whether a dynamic call target expression is EFFECT-TRACKED: an effect-annotated binding, a
%% projection out of one (seen through a `__xa_uniq` binder tag), an ADT `match` field read whose accessor would be
%% tracked (the checker types the binder as that accessor call), or a call to a function whose declared return type
%% publishes an effect variable.
%% The effect checker already charges the caller for such a call, so it is not the unaccounted `any`-typed
%% dynamic call that `!dyn` isolation exists to catch; `xa-fncap-pass2-loop` exempts it.
xa_fncap_eff_tracked_p(E, Bnd, Stypes, Depth) ->
    case (Depth > 8) of
        true -> nil;
        false -> case is_atom(E) of
            true -> Bh = xa_avl_get(al_str(E), Bnd),
            ((not (Bh =:= nil orelse Bh =:= [])) andalso
                ((al_cdr(Bh) =:= 'tracked-val') orelse (not al_null(xa_fncap_bnd_peff_any(al_str(E), Bnd)))));
            false -> case (al_null((is_list(E) andalso E =/= [])) orelse
                al_null(xa_proper_list_p(E)) orelse
                al_null(is_atom(al_car(E))) orelse
                al_null(al_pairp(al_cdr(E)))) of
                true -> nil;
                false -> case (not al_null(xa_sb_has_p(al_str(al_car(E)), Bnd))) of
                    true -> nil;
                    false -> case al_truthy(xa_trdyn_dynm_callee_p(E)) of
                        true -> true;
                        false -> case ((al_str(al_car(E)) =:= "__xa_uniq") andalso al_pairp(al_cdr(al_cdr(E)))) of
                            true -> Spec = xa_gtyp_mfld_spec(al_cdr(E)),
                            case case (not (Spec =:= nil orelse Spec =:= [])) of
                                true ->
                                    xa_fncap_fn_ret_evars_p(al_str(al_car(Spec)), Stypes);
                                false -> nil
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_fncap_eff_tracked_p(al_nth(2, E), Bnd, Stypes, (Depth + 1))
                            end;
                            false -> Hn = string:lowercase(al_str(al_car(E))),
                            case al_truthy(xa_fncap_fn_ret_evars_p(Hn, Stypes)) of
                                true -> true;
                                false -> case (xa_bi_name(Hn) =:= "nth") of
                                    true -> xa_fncap_eff_tracked_p(xa_nth_safe(2, E), Bnd, Stypes, (Depth + 1));
                                    false -> case al_truthy(xa_fncap_proj_bi_p(xa_bi_name(Hn))) of
                                        true -> xa_fncap_eff_tracked_p(al_nth(1, E), Bnd, Stypes, (Depth + 1));
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Marks `bnd` as being OUTSIDE the enclosing function's return position, so an effect-polymorphic value
%% escaping here is not covered by the declared return type's effect variables. Only a function whose return
%% type publishes an effect variable pays for the marker, so the common path allocates nothing.
xa_fncap_noret(Bnd, Effctx) ->
    case (al_null(xa_nth_safe(4, Effctx)) orelse (not al_null(xa_sb_has_p(" ?noret", Bnd)))) of
        true -> Bnd;
        false -> xa_avl_put(" ?noret", true, Bnd)
    end.

%% Pure constructors that build the returned value itself (including the in-place field update a generated
%% struct updater emits): return-position status propagates into their arguments and into nothing else, so a
%% callback reaching the return value through one of them is still published by the declared return type.
%% `values` is excluded on purpose: nothing here says WHICH component a callback lands in, and C2's
%% `(values (NoBox 0) (vec-set slot 0 f))` hides `f` in the component that publishes no effect.
xa_fncap_ret_ctor_p(Hn, Bnd) ->
    case al_null(xa_sb_has_p(Hn, Bnd)) of
        true ->
            xa_str_in(
                xa_bi_name(Hn),
                "list",
                "vec",
                "__xa_vec_lit",
                "cons",
                "tuple",
                "pair",
                "vec-set",
                "put",
                "map-put",
                "__xa_raw_i64_struct",
                "__xa_raw_f64_struct"
            );
        false -> nil
    end.

%% Fast-guarded wrapper around `xa-fncap-eff-tracked-p` skipping the walk when neither `bnd` has effect-tracked
%% bindings nor the module declares any return-effect-polymorphic functions.
xa_fncap_eff_tracked_ctx_p(Rhs, Bnd, Effctx) ->
    Idx = xa_nth_safe(6, Effctx),
    case ((not (Idx =:= nil orelse Idx =:= [])) andalso
        al_null(al_at(Idx, 3)) andalso
        al_null(xa_sb_has_p(" ?has_eff_bnd", Bnd))) of
        true -> xa_trdyn_dynm_callee_p(Rhs);
        false -> xa_fncap_eff_tracked_p(Rhs, Bnd, al_nth(0, Effctx), 0)
    end.

%% Binding value a `let`/`let*` name takes in the capability scanner: a trusted explicit `(fn ... eff)`
%% annotation when there is one, `'tracked-val` when the initializer is an effect-tracked projection (so
%% calling the name later stays an accounted dynamic call), else an opaque `t`.
xa_fncap_let_bnd_val(B, Rhs, Bnd, Funs, Effctx) ->
    Pe = xa_fncap_let_bnd_peff(B, xa_nth_safe(3, Effctx), Bnd, Funs),
    case (not (Pe =:= nil orelse Pe =:= [])) of
        true -> Pe;
        false -> case al_truthy(xa_fncap_eff_tracked_ctx_p(Rhs, Bnd, Effctx)) of
            true -> 'tracked-val';
            false -> true
        end
    end.

%% Verifies every effect variable in `evars` is declared in `effdecl-set` on `curfn`, raising a capability error if missing.
xa_fncap_chk_evars_decl(Evars, EffdeclSet, Curfn, What) ->
    case (Evars =:= nil orelse Evars =:= []) of
        true -> true;
        false -> case ((not (EffdeclSet =:= nil orelse EffdeclSet =:= [])) andalso
            al_truthy(xa_sb_has_p(al_car(Evars), EffdeclSet))) of
            true -> xa_fncap_chk_evars_decl(al_cdr(Evars), EffdeclSet, Curfn, What);
            false -> error(("Capability error in " ++ (Curfn ++ (": " ++ (What ++ (" requires effect !" ++ (al_car(Evars) ++ (" not declared on " ++ Curfn))))))))
        end
    end.

%% Formats a capability bitmask as `()`, `!cap`, or `(!c1 !c2 ...)` for effect error diagnostics.
xa_fncap_fmt_mask_loop(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> (Acc ++ ")");
        false ->
            Sep = case (al_len(Acc) =:= 1) of
                true -> "";
                false -> " "
            end,
            xa_fncap_fmt_mask_loop(al_cdr(Cs), (Acc ++ (Sep ++ ("!" ++ al_car(Cs)))))
    end.

%% Formats a capability bitmask into readable surface syntax (`()`, `!io`, `(!io !fs)`).
xa_fncap_fmt_mask(Mask) ->
    case (Mask =:= 0) of
        true -> "()";
        false ->
            Cs = xa_mask_to_caps(Mask),
            case al_null(al_cdr(Cs)) of
                true -> ("!" ++ al_car(Cs));
                false -> xa_fncap_fmt_mask_loop(Cs, "(")
            end
    end.

%% Tests whether any effect variable in `evs` appears in `target-list`.
xa_fncap_any_in_list_p(Evs, TargetList) ->
    case ((Evs =:= nil orelse Evs =:= []) orelse (TargetList =:= nil orelse TargetList =:= [])) of
        true -> nil;
        false -> case al_truthy(xa_str_in_list_p(al_car(Evs), TargetList)) of
            true -> true;
            false -> xa_fncap_any_in_list_p(al_cdr(Evs), TargetList)
        end
    end.

%% Classifies higher-order builtins (`spawn`=0, `xa-try`=1, `pmap`=2, `funcall`/`apply`=3, `pmap-vec`=4,
%% `pfold`=5, `__xa_future`=6, `__xa_par_run`=7), stripping `__xa_b_` builtin aliases.
xa_fncap_ho_kind(Hn0) ->
    Hn = xa_bi_name(Hn0),
    case (al_len(Hn) < 4) of
        true -> nil;
        false ->
            case al_at(Hn, 0) of
                95 -> case (Hn =:= "__xa_future") of
                    true -> 6;
                    false -> case (Hn =:= "__xa_par_run") of
                        true -> 7;
                        false -> nil
                    end
                end;
                97 -> case (Hn =:= "apply") of
                    true -> 3;
                    false -> nil
                end;
                102 -> case (Hn =:= "funcall") of
                    true -> 3;
                    false -> nil
                end;
                109 -> case (Hn =:= "map-fold") of
                    true -> 3;
                    false -> nil
                end;
                112 -> case (Hn =:= "pmap") of
                    true -> 2;
                    false -> case (Hn =:= "pmap-vec") of
                        true -> 4;
                        false -> case (Hn =:= "pfold") of
                            true -> 5;
                            false -> nil
                        end
                    end
                end;
                115 -> case (Hn =:= "spawn") of
                    true -> 0;
                    false -> nil
                end;
                120 -> case (Hn =:= "xa-try") of
                    true -> 1;
                    false -> nil
                end;
                _ -> nil
            end
    end.

%% Returns the capability required directly by a higher-order op (`"actors"` for `spawn`/`pmap`, `"try"` for `xa-try`).
xa_fncap_ho_req(Kind) ->
    case ((Kind =:= 0) orelse (Kind =:= 2)) of
        true -> "actors";
        false -> case (Kind =:= 1) of
            true -> "try";
            false -> nil
        end
    end.

%% Recognizes an inline `(lambda ...)` argument so higher-order calls can analyze its body directly.
xa_fncap_is_inline_lam_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        is_atom(al_car(X)) andalso
        (al_str(al_car(X)) =:= "lambda") andalso
        al_pairp(al_cdr(X))).

%% Identifies parallel worker forms (`pmap`, `pmap-vec`, `pfold`, `__xa_future`, `__xa_par_run`) whose
%% worker must be pure.
xa_fncap_pure_worker_kind_p(Kind) ->
    ((Kind =:= 2) orelse (Kind =:= 4) orelse (Kind =:= 5) orelse (Kind =:= 6) orelse (Kind =:= 7)).

%% Validates a worker argument passed to a parallel form, rejecting effectful builtins and `extern-c` foreign
%% functions (`stypes`) and recording user fns/lambdas for purity checks.
xa_fncap_scan_pure_arg(Targ, Kind, Bnd, Funs, Stypes, St, Sr) ->
    case (is_atom(Targ) andalso al_null(xa_sb_has_p(al_str(Targ), Bnd))) of
        true -> Tn = al_str(Targ),
        case al_truthy(xa_sb_has_p(Tn, Funs)) of
            true -> al_cons(xa_fncap_st_pmapfn(St, Tn), Sr);
            false ->
                ExtP = xa_extern_c_p(Tn, Stypes),
                Rc = case al_truthy(ExtP) of
                    true -> "ffi";
                    false -> xa_op_required_cap(Tn)
                end,
                Thk = case al_truthy(ExtP) of
                    true -> nil;
                    false -> xa_fncap_ho_kind(Tn)
                end,
                case (not (Rc =:= nil orelse Rc =:= [])) of
                    true -> error(case (Kind =:= 2) of
    true -> "Capability error: pmap worker function must be pure";
    false -> "Capability error: worker function must be pure"
end);
                    false -> case ((Thk =:= 4) orelse (Thk =:= 5) orelse (Thk =:= 6) orelse (Thk =:= 7)) of
                        true -> error(("Capability error: " ++ (Tn ++ " cannot be used as first-class value (worker purity requires direct call)")));
                        false -> case (Thk =:= 2) of
                            true -> error("Capability error: indirect pmap call cannot verify worker purity");
                            false -> case ((not (Thk =:= nil orelse Thk =:= [])) orelse al_null(xa_builtin_info(Tn))) of
                                true -> al_cons(xa_fncap_st_pmaplam(St, Bnd, [[funcall, nil]]), Sr);
                                false -> al_cons(St, Sr)
                            end
                        end
                    end
                end
        end;
        false -> case (is_atom(Targ) andalso (not al_null(xa_fncap_bnd_peff(al_str(Targ), Bnd)))) of
            true -> Pe = xa_fncap_bnd_peff(al_str(Targ), Bnd),
            case ((al_nth(1, Pe) =:= 0) andalso al_null(al_nth(2, Pe))) of
                true -> al_cons(St, Sr);
                false ->
                    error(case (Kind =:= 2) of
    true -> "Capability error: pmap worker function must be pure";
    false -> "Capability error: worker function must be pure"
end)
            end;
            false -> case al_truthy(xa_fncap_is_inline_lam_p(Targ)) of
                true -> Lh = xa_parse_lambda_hdr(al_cdr(Targ)),
                _Lhok = xa_chk_lam_hdr_types(Lh),
                Nbnd = xa_sym_set_add_list(al_nth(1, Lh), Bnd),
                Lbody = al_nth(4, Lh),
                St1 = case al_truthy(xa_uq_ps_has_uniq_p(al_nth(0, Lh))) of
                    true -> xa_fncap_st_uniq(St);
                    false -> St
                end,
                St2 = case (al_truthy(xa_pure_typed_binder_p(al_nth(0, Lh))) orelse al_truthy(al_nth(2, Lh))) of
                    true -> xa_fncap_st_uniq_bit(St1, 2);
                    false -> St1
                end,
                al_cons(xa_fncap_st_pmaplam(St2, Nbnd, Lbody), Sr);
                false -> [xa_fncap_st_pmaplam(St, Bnd, [[funcall, nil]]) | al_cons(al_cons(Targ, Bnd), Sr)]
            end
        end
    end.

%% Scans every thunk inside `(__xa_par_vec ...)` for `par-let` worker purity.
xa_fncap_scan_par_vec(Elems, Kind, Bnd, Funs, Stypes, St, Sr) ->
    case (Elems =:= nil orelse Elems =:= []) of
        true -> al_cons(St, Sr);
        false ->
            Res = xa_fncap_scan_pure_arg(al_car(Elems), Kind, Bnd, Funs, Stypes, St, Sr),
            xa_fncap_scan_par_vec(al_cdr(Elems), Kind, Bnd, Funs, Stypes, al_car(Res), al_cdr(Res))
    end.

%% Analyzes higher-order calls (`spawn`, `xa-try`, `funcall`/`apply`, `pmap*`, `pfold`, `par-let`, `future`)
%% for caps, indirection, and worker purity.
xa_fncap_scan_ho(Kind, Args, Bnd, Rem, Funs, St, Effctx) ->
    St0 = xa_fncap_st_cap(St, xa_fncap_ho_req(Kind)),
    Nbd = xa_fncap_noret(Bnd, Effctx),
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> case (Kind =:= 7) of
            true -> xa_fncap_scan_loop(Rem, Funs, xa_fncap_st_pmaplam(St0, Bnd, [[funcall, nil]]), Effctx);
            false -> xa_fncap_scan_loop(Rem, Funs, St0, Effctx)
        end;
        false -> case (Kind =:= 7) of
            true -> A0 = al_car(Args),
            case (al_null(al_cdr(Args)) andalso
                (is_list(A0) andalso A0 =/= []) andalso
                is_atom(al_car(A0)) andalso
                (al_str(al_car(A0)) =:= "__xa_par_vec")) of
                true ->
                    Pr = xa_fncap_scan_par_vec(al_cdr(A0), Kind, Bnd, Funs, al_nth(0, Effctx), St0, Rem),
                    xa_fncap_scan_loop(al_cdr(Pr), Funs, al_car(Pr), Effctx);
                false ->
                    xa_fncap_scan_loop(
                        xa_push_exprs_with(Nbd, Rem, Args),
                        Funs,
                        xa_fncap_st_pmaplam(St0, Bnd, [[funcall, nil]]),
                        Effctx
                    )
            end;
            false -> case (Kind =:= 5) of
                true -> Rest1 = al_cdr(Args),
                case (is_list(Rest1) andalso Rest1 =/= []) of
                    true ->
                        Sr0 = xa_push_exprs_with(Nbd, Rem, al_cdr(Rest1)),
                        P0 = xa_fncap_scan_pure_arg(al_car(Args), Kind, Bnd, Funs, al_nth(0, Effctx), St0, Sr0),
                        P1 = xa_fncap_scan_pure_arg(al_car(Rest1), Kind, Bnd, Funs, al_nth(0, Effctx), al_car(P0), al_cdr(P0)),
                        xa_fncap_scan_loop(al_cdr(P1), Funs, al_car(P1), Effctx);
                    false ->
                        P0_1 = xa_fncap_scan_pure_arg(al_car(Args), Kind, Bnd, Funs, al_nth(0, Effctx), St0, Rem),
                        xa_fncap_scan_loop(al_cdr(P0_1), Funs, al_car(P0_1), Effctx)
                end;
                false -> case al_truthy(xa_fncap_pure_worker_kind_p(Kind)) of
                    true -> Sr0_1 = xa_push_exprs_with(Nbd, Rem, al_cdr(Args)),
                    P0_2 = xa_fncap_scan_pure_arg(al_car(Args), Kind, Bnd, Funs, al_nth(0, Effctx), St0, Sr0_1),
                    xa_fncap_scan_loop(al_cdr(P0_2), Funs, al_car(P0_2), Effctx);
                    false -> Targ = al_car(Args),
                    Sr = xa_push_exprs_with(Nbd, Rem, al_cdr(Args)),
                    case (is_atom(Targ) andalso (not al_null(xa_fncap_bnd_peff(al_str(Targ), Bnd)))) of
                        true -> Pe = xa_fncap_bnd_peff(al_str(Targ), Bnd),
                        _Evok = xa_fncap_chk_evars_decl(
                            al_nth(2, Pe),
                            al_nth(2, Effctx),
                            al_nth(1, Effctx),
                            ("calling " ++ al_str(Targ))
                        ),
                        xa_fncap_scan_loop(
                            Sr,
                            Funs,
                            xa_fncap_st_evars(xa_fncap_st_mask(St0, al_nth(1, Pe)), al_nth(2, Pe)),
                            Effctx
                        );
                        false -> case (is_atom(Targ) andalso al_null(xa_sb_has_p(al_str(Targ), Bnd))) of
                            true -> Tn = al_str(Targ),
                            case al_truthy(xa_sb_has_p(Tn, Funs)) of
                                true ->
                                    xa_fncap_scan_loop(
                                        Sr,
                                        Funs,
                                        xa_fncap_st_callee(
                                            case al_truthy(xa_fncap_fn_nom_evars_p(Tn, al_nth(0, Effctx))) of
                                                true -> xa_fncap_st_ind(St0);
                                                false -> St0
                                            end,
                                            Tn
                                        ),
                                        Effctx
                                    );
                                false ->
                                    ExtP = xa_extern_c_p(Tn, al_nth(0, Effctx)),
                                    Rc = case al_truthy(ExtP) of
                                        true -> "ffi";
                                        false -> xa_op_required_cap(Tn)
                                    end,
                                    Thk = case al_truthy(ExtP) of
                                        true -> nil;
                                        false -> xa_fncap_ho_kind(Tn)
                                    end,
                                    case (not (Rc =:= nil orelse Rc =:= [])) of
                                        true -> case (Thk =:= 2) of
                                            true -> error("Capability error: indirect pmap call cannot verify worker purity");
                                            false ->
                                                St1 = xa_fncap_st_cap(St0, Rc),
                                                St2 = case (al_truthy(ExtP) orelse (not (Thk =:= nil orelse Thk =:= []))) of
                                                    true -> xa_fncap_st_ind(St1);
                                                    false -> St1
                                                end,
                                                xa_fncap_scan_loop(Sr, Funs, St2, Effctx)
                                        end;
                                        false -> case ((Thk =:= 4) orelse (Thk =:= 5) orelse (Thk =:= 6) orelse (Thk =:= 7)) of
                                            true -> error(("Capability error: " ++ (Tn ++ " cannot be used as first-class value (worker purity requires direct call)")));
                                            false -> case ((not (Thk =:= nil orelse Thk =:= [])) orelse al_null(xa_builtin_info(Tn))) of
                                                true -> xa_fncap_scan_loop(Sr, Funs, xa_fncap_st_ind(St0), Effctx);
                                                false -> xa_fncap_scan_loop(Sr, Funs, St0, Effctx)
                                            end
                                        end
                                    end
                            end;
                            false -> case al_truthy(xa_fncap_is_inline_lam_p(Targ)) of
                                true -> Lh = xa_parse_lambda_hdr(al_cdr(Targ)),
                                _Lhok = xa_chk_lam_hdr_types(Lh),
                                Nbnd = xa_sym_set_add_list(al_nth(1, Lh), Bnd),
                                Lbody = al_nth(4, Lh),
                                St1_1 = case al_truthy(xa_uq_ps_has_uniq_p(al_nth(0, Lh))) of
                                    true -> xa_fncap_st_uniq(St0);
                                    false -> St0
                                end,
                                St2_1 = xa_fncap_st_uniq_bit(
                                    St1_1,
                                    case (al_truthy(xa_pure_typed_binder_p(al_nth(0, Lh))) orelse al_truthy(al_nth(2, Lh))) of
                                        true -> 10;
                                        false -> 8
                                    end
                                ),
                                xa_fncap_scan_loop(xa_push_exprs_with(Nbnd, Sr, Lbody), Funs, St2_1, Effctx);
                                false -> xa_fncap_scan_loop(
                                    al_cons(al_cons(Targ, Nbd), Sr),
                                    Funs,
                                    case ((Kind =:= 3) andalso
                                        al_null(xa_nth_safe(3, Effctx)) andalso
                                        al_truthy(xa_fncap_eff_tracked_ctx_p(Targ, Bnd, Effctx))) of
                                        true -> xa_fncap_st_ind_tracked(St0);
                                        false -> xa_fncap_st_ind(St0)
                                    end,
                                    Effctx
                                )
                            end
                        end
                    end
                end
            end
        end
    end.

%% Checks direct call arguments against a callee's effect-annotated parameters, expanding an inline
%% container constructor in an effect-checked position first so its elements are checked one by one.
xa_fncap_scan_eff_args(Callee, Args, Idx, Eps, Bnd, Funs, Stypes, Notc, St, Sr) ->
    Ex = xa_fncap_expand_eff_args(Args, Idx, Eps, Bnd, nil, nil, Idx),
    xa_fncap_scan_eff_args_loop(Callee, al_car(Ex), Idx, al_cdr(Ex), Bnd, Funs, Stypes, Notc, St, Sr).

%% Expands an inline container constructor sitting in an effect-checked argument position into its own
%% elements (each inheriting the container's element effect), returning `(args . eps)` for one flat
%% tail-recursive scan. The non-element parts of the constructor (a `put` receiver and key) follow the
%% elements with no effect entry, so they are still scanned as ordinary arguments. Everything else is
%% passed through unchanged.
xa_fncap_expand_eff_args(Args, Idx, Eps, Bnd, Aacc, Eacc, Nidx) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(lists:reverse(Aacc), Eacc);
        false ->
            A = al_car(Args),
            Pe = xa_fncap_eff_param_at(Idx, Eps),
            Sp = case (Pe =:= nil orelse Pe =:= []) of
                true -> nil;
                false -> xa_fncap_cont_split(A, Bnd)
            end,
            case (not (Sp =:= nil orelse Sp =:= [])) of
                true ->
                    Es = al_car(Sp),
                    Os = al_cdr(Sp),
                    Ne = xa_list_len(Es),
                    xa_fncap_expand_eff_args(
                        al_cdr(Args),
                        (Idx + 1),
                        Eps,
                        Bnd,
                        xa_rev_prepend(Os, xa_rev_prepend(Es, Aacc)),
                        xa_fncap_all_eff_eps(Es, Nidx, Pe, Eacc),
                        (Nidx + (Ne + xa_list_len(Os)))
                    );
                false ->
                    xa_fncap_expand_eff_args(
                        al_cdr(Args),
                        (Idx + 1),
                        Eps,
                        Bnd,
                        al_cons(A, Aacc),
                        case (Pe =:= nil orelse Pe =:= []) of
                            true -> Eacc;
                            false -> al_cons(al_cons(Nidx, Pe), Eacc)
                        end,
                        (Nidx + 1)
                    )
            end
    end.

%% Worker of `xa-fncap-scan-eff-args` partitioning already-expanded call arguments into `targs` vs normal
xa_fncap_scan_eff_args_loop(Callee, Args, Idx, Eps, Bnd, Funs, Stypes, Notc, St, Sr) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(St, Sr);
        false ->
            A = al_car(Args),
            Pe = xa_fncap_eff_param_at(Idx, Eps),
            case (Pe =:= nil orelse Pe =:= []) of
                true ->
                    xa_fncap_scan_eff_args_loop(
                        Callee,
                        al_cdr(Args),
                        (Idx + 1),
                        Eps,
                        Bnd,
                        Funs,
                        Stypes,
                        Notc,
                        St,
                        al_cons(al_cons(A, Bnd), Sr)
                    );
                false ->
                    Emask = al_nth(1, Pe),
                    Eevars = al_nth(2, Pe),
                    Ecnt = xa_nth_safe(3, Pe),
                    case ((A =:= nil orelse A =:= []) orelse is_number(A) orelse is_list(A)) of
                        true -> xa_fncap_scan_eff_args_loop(Callee, al_cdr(Args), (Idx + 1), Eps, Bnd, Funs, Stypes, Notc, St, Sr);
                        false -> case al_truthy(xa_fncap_is_inline_lam_p(A)) of
                            true -> Lh = xa_parse_lambda_hdr(al_cdr(A)),
                            _Lhok = xa_chk_lam_hdr_types(Lh),
                            Nbnd = xa_sym_set_add_list(al_nth(1, Lh), Bnd),
                            St1 = case al_truthy(xa_uq_ps_has_uniq_p(al_nth(0, Lh))) of
                                true -> xa_fncap_st_uniq(St);
                                false -> St
                            end,
                            St2 = case (al_truthy(xa_pure_typed_binder_p(al_nth(0, Lh))) orelse al_truthy(al_nth(2, Lh))) of
                                true -> xa_fncap_st_uniq_bit(St1, 2);
                                false -> St1
                            end,
                            St3 = xa_fncap_st_targ(St2, [Callee, Emask, Eevars, lam, [Nbnd, al_nth(4, Lh)], Ecnt]),
                            xa_fncap_scan_eff_args_loop(Callee, al_cdr(Args), (Idx + 1), Eps, Bnd, Funs, Stypes, Notc, St3, Sr);
                            false -> case (is_atom(A) andalso (not al_null(xa_fncap_bnd_peff(al_str(A), Bnd)))) of
                                true -> St1_1 = xa_fncap_st_targ(St, [Callee, Emask, Eevars, peff, xa_fncap_bnd_peff(al_str(A), Bnd), Ecnt]),
                                xa_fncap_scan_eff_args_loop(
                                    Callee,
                                    al_cdr(Args),
                                    (Idx + 1),
                                    Eps,
                                    Bnd,
                                    Funs,
                                    Stypes,
                                    Notc,
                                    St1_1,
                                    Sr
                                );
                                false -> case (is_atom(A) andalso al_null(xa_sb_has_p(al_str(A), Bnd))) of
                                    true -> Sn = al_str(A),
                                    case al_truthy(xa_sb_has_p(Sn, Funs)) of
                                        true -> xa_fncap_scan_eff_args_loop(
                                            Callee,
                                            al_cdr(Args),
                                            (Idx + 1),
                                            Eps,
                                            Bnd,
                                            Funs,
                                            Stypes,
                                            Notc,
                                            case (not al_null(xa_fncap_callee_eff_params(Sn, Stypes))) of
                                                true -> xa_fncap_st_targ(
                                                    xa_fncap_st_callee(xa_fncap_st_ind(St), Sn),
                                                    [Callee, Emask, Eevars, dyn, nil, Ecnt]
                                                );
                                                false -> case ((not (Stypes =:= nil orelse Stypes =:= [])) andalso
                                                    (not al_null(xa_sb_get_val((" ?fneffdecl:" ++ Sn), Stypes)))) of
                                                    true -> xa_fncap_st_targ(xa_fncap_st_ind(St), [Callee, Emask, Eevars, dyn, nil, Ecnt]);
                                                    false -> xa_fncap_st_targ(St, [Callee, Emask, Eevars, fn, Sn, Ecnt])
                                                end
                                            end,
                                            Sr
                                        );
                                        false -> case (not al_null(xa_builtin_info(xa_bi_name(Sn)))) of
                                            true -> ExtP = xa_extern_c_p(Sn, Stypes),
                                            Rc = case al_truthy(ExtP) of
                                                true -> "ffi";
                                                false -> xa_op_required_cap(Sn)
                                            end,
                                            Thk = case al_truthy(ExtP) of
                                                true -> nil;
                                                false -> xa_fncap_ho_kind(Sn)
                                            end,
                                            Bm = case (Rc =:= nil orelse Rc =:= []) of
                                                true -> 0;
                                                false -> xa_cap_one_mask(Rc)
                                            end,
                                            case ((Thk =:= 2) orelse (Thk =:= 4) orelse (Thk =:= 5) orelse (Thk =:= 6) orelse (Thk =:= 7)) of
                                                true -> error(("Capability error: " ++ (Sn ++ " cannot be used as first-class value (worker purity requires direct call)")));
                                                false -> case (not (Thk =:= nil orelse Thk =:= [])) of
                                                    true -> xa_fncap_scan_eff_args_loop(
                                                        Callee,
                                                        al_cdr(Args),
                                                        (Idx + 1),
                                                        Eps,
                                                        Bnd,
                                                        Funs,
                                                        Stypes,
                                                        Notc,
                                                        xa_fncap_st_targ(xa_fncap_st_mask(xa_fncap_st_ind(St), Bm), [Callee, Emask, Eevars, dyn, nil, Ecnt]),
                                                        Sr
                                                    );
                                                    false -> xa_fncap_scan_eff_args_loop(
                                                        Callee,
                                                        al_cdr(Args),
                                                        (Idx + 1),
                                                        Eps,
                                                        Bnd,
                                                        Funs,
                                                        Stypes,
                                                        Notc,
                                                        xa_fncap_st_targ(St, [Callee, Emask, Eevars, bi, al_cons(Sn, Bm), Ecnt]),
                                                        Sr
                                                    )
                                                end
                                            end;
                                            false -> xa_fncap_scan_eff_args_loop(
                                                Callee,
                                                al_cdr(Args),
                                                (Idx + 1),
                                                Eps,
                                                Bnd,
                                                Funs,
                                                Stypes,
                                                Notc,
                                                xa_fncap_st_targ(xa_fncap_st_ind(St), [Callee, Emask, Eevars, dyn, nil, Ecnt]),
                                                al_cons(al_cons(A, Bnd), Sr)
                                            )
                                        end
                                    end;
                                    false -> xa_fncap_scan_eff_args_loop(
                                        Callee,
                                        al_cdr(Args),
                                        (Idx + 1),
                                        Eps,
                                        Bnd,
                                        Funs,
                                        Stypes,
                                        Notc,
                                        xa_fncap_st_targ(
                                            case ((Notc =:= nil orelse Notc =:= []) andalso al_truthy(xa_fncap_eff_tracked_p(A, Bnd, Stypes, 0))) of
                                                true -> xa_fncap_st_ind_tracked(St);
                                                false -> xa_fncap_st_ind(St)
                                            end,
                                            [Callee, Emask, Eevars, dyn, nil, Ecnt]
                                        ),
                                        al_cons(al_cons(A, Bnd), Sr)
                                    )
                                end
                            end
                        end
                    end
            end
    end.

%% Classifies an inline container constructor argument whose elements land in a parameter whose element
%% type carries the callee's effect: `1` for a `list`/`vec` literal (every argument is an element), `2` for
%% a `put`/`map-put` insertion (only the value is), `0` for anything else.
xa_fncap_cont_kind(A, Bnd) ->
    case (al_null((is_list(A) andalso A =/= [])) orelse
        al_null(is_atom(al_car(A))) orelse
        al_null(xa_proper_list_p(A)) orelse
        al_null(al_pairp(al_cdr(A))) orelse
        (not al_null(xa_sb_has_p(al_str(al_car(A)), Bnd)))) of
        true -> 0;
        false ->
            Bn = xa_bi_name(al_str(al_car(A))),
            case al_truthy(xa_str_in(Bn, "list", "vec", "__xa_vec_lit")) of
                true -> 1;
                false -> case (al_truthy(xa_str_in(Bn, "put", "map-put")) andalso (xa_list_len(al_cdr(A)) =:= 3)) of
                    true -> 2;
                    false -> 0
                end
            end
    end.

%% Recognizes an inline container constructor argument (`(list ...)`, `(vec ...)`, `#(...)`,
%% `(put m k v)`) whose elements land in a parameter whose element type carries the callee's effect, so
%% each element is checked against that effect instead of counting as an unconstrained escape.
xa_fncap_container_ctor_p(A, Bnd) ->
    (xa_fncap_cont_kind(A, Bnd) > 0).

%% Tags each argument of a `list`/`vec` literal as an element candidate for `xa-fncap-cont-split-loop`.
xa_fncap_cont_items(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_fncap_cont_items(al_cdr(Xs), al_cons(al_cons(al_car(Xs), true), Acc))
    end.

%% Worklist flattening nested container constructors into `(elems . others)`: an item marked an element
%% candidate becomes an element unless it is itself a container, in which case its own parts are queued.
%% `n` bounds the work so a pathological literal cannot blow up the scan; exceeding it gives up (`nil`),
%% which leaves the argument opaque exactly as before this expansion existed.
xa_fncap_cont_split_loop(Stk, Bnd, Elems, Others, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(lists:reverse(Elems), lists:reverse(Others));
        false -> case (N > 512) of
            true -> nil;
            false -> It = al_car(Stk),
            X = al_car(It),
            Rem = al_cdr(Stk),
            K = xa_fncap_cont_kind(X, Bnd),
            case (K =:= 1) of
                true -> xa_fncap_cont_split_loop(
                    xa_append_fast(xa_fncap_cont_items(al_cdr(X), nil), Rem),
                    Bnd,
                    Elems,
                    Others,
                    (N + 1)
                );
                false -> case (K =:= 2) of
                    true -> As = al_cdr(X),
                    xa_fncap_cont_split_loop(
                        [[al_nth(0, As)] | [[al_nth(1, As)] | al_cons(al_cons(al_nth(2, As), true), Rem)]],
                        Bnd,
                        Elems,
                        Others,
                        (N + 1)
                    );
                    false -> case al_null(al_cdr(It)) of
                        true -> xa_fncap_cont_split_loop(Rem, Bnd, Elems, al_cons(X, Others), (N + 1));
                        false -> xa_fncap_cont_split_loop(Rem, Bnd, al_cons(X, Elems), Others, (N + 1))
                    end
                end
            end
        end
    end.

%% Splits a container-constructor argument into the element expressions that inherit the parameter's
%% element effect and the remaining sub-expressions that stay ordinary arguments, flattening nested
%% containers so `(list (list io-fn))` and `(put (make-map) "k" io-fn)` are checked element by element.
%% Returns `(elems . others)`, or `nil` when the argument is not a container constructor.
xa_fncap_cont_split(A, Bnd) ->
    case al_null(xa_fncap_container_ctor_p(A, Bnd)) of
        true -> nil;
        false -> xa_fncap_cont_split_loop([al_cons(A, true)], Bnd, nil, nil, 0)
    end.

%% Prepends onto `acc` a positional effect entry for EVERY element of a container constructor, each
%% carrying the element effect `pe` of the parameter the container flows into, tagged `"cont"` so the
%% module-wide laundering check can tell a closure built into a container from one passed directly.
xa_fncap_all_eff_eps(Xs, Idx, Pe, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            xa_fncap_all_eff_eps(
                al_cdr(Xs),
                (Idx + 1),
                Pe,
                al_cons([Idx | ["eff", al_nth(1, Pe), al_nth(2, Pe), "cont"]], Acc)
            )
    end.

%% Returns `(name . eps)` when the target of a `funcall`/`apply`/`spawn` is an unshadowed user function with
%% effect-typed callback parameters (whose arguments must be checked like a direct call's), else `nil`.
xa_fncap_cb_target(Args, Bnd, Funs, Stypes) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        is_atom(al_car(Args)) andalso
        (not al_null(al_car(Args))) andalso
        al_null(xa_sb_has_p(al_str(al_car(Args)), Bnd))) of
        true ->
            Tn = al_str(al_car(Args)),
            case al_truthy(xa_sb_has_p(Tn, Funs)) of
                true ->
                    Eps = xa_fncap_callee_eff_params(Tn, Stypes),
                    case (Eps =:= nil orelse Eps =:= []) of
                        true -> nil;
                        false -> al_cons(Tn, Eps)
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Records an unchecked dynamic (`'dyn`, plus `ind`) argument for every effect-typed parameter at index >= `from`
%% (the ones an `apply`/`spawn` feeds from a runtime list).
xa_fncap_dyn_eff_params(Callee, Eps, From, St) ->
    case (Eps =:= nil orelse Eps =:= []) of
        true -> St;
        false -> case (al_car(al_car(Eps)) >= From) of
            true -> Pe = al_cdr(al_car(Eps)),
            xa_fncap_dyn_eff_params(
                Callee,
                al_cdr(Eps),
                From,
                xa_fncap_st_targ(xa_fncap_st_ind(St), [Callee, al_nth(1, Pe), al_nth(2, Pe), dyn, nil])
            );
            false -> xa_fncap_dyn_eff_params(Callee, al_cdr(Eps), From, St)
        end
    end.

%% Scans `(funcall F a ...)`, `(apply F a ... xs)` or `(spawn F xs)` for a user function F with effect-typed
%% callback parameters: positional arguments get the direct-call typed-effect checks, list-fed ones count as `'dyn`.
xa_fncap_scan_ho_cb(Bn, Cbt, Args, Bnd, Rem, Funs, St, Effctx) ->
    Tn = al_car(Cbt),
    Eps = al_cdr(Cbt),
    Rest = al_cdr(Args),
    Nrest = xa_list_len(Rest),
    Abnd = xa_fncap_noret(Bnd, Effctx),
    Npos = case (Bn =:= "funcall") of
        true -> Nrest;
        false -> case ((Bn =:= "apply") andalso (Nrest > 0)) of
            true -> (Nrest - 1);
            false -> 0
        end
    end,
    Td = xa_take_drop(Rest, Npos, nil),
    Pr = xa_fncap_scan_eff_args(
        Tn,
        al_car(Td),
        0,
        Eps,
        Abnd,
        Funs,
        al_nth(0, Effctx),
        xa_nth_safe(3, Effctx),
        xa_fncap_st_callee(St, Tn),
        xa_push_exprs_with(Abnd, Rem, al_cdr(Td))
    ),
    St1 = case (Bn =:= "funcall") of
        true -> al_car(Pr);
        false -> xa_fncap_dyn_eff_params(Tn, Eps, Npos, al_car(Pr))
    end,
    St2 = case al_truthy(xa_fncap_fn_nom_evars_p(Tn, al_nth(0, Effctx))) of
        true -> xa_fncap_st_ind(St1);
        false -> St1
    end,
    xa_fncap_scan_loop(al_cdr(Pr), Funs, St2, Effctx).

%% Pushes only compound expressions and symbols from `xs` paired with `bnd` onto the capability scan stack,
%% skipping inert literals (numbers, strings, `nil`, `t`, floats).
xa_fncap_push_exprs(Bnd, Acc, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            X = al_car(Xs),
            xa_fncap_push_exprs(
                Bnd,
                case ((is_list(X) andalso X =/= []) orelse is_atom(X)) of
                    true -> al_cons(al_cons(X, Bnd), Acc);
                    false -> Acc
                end,
                al_cdr(Xs)
            )
    end.

%% Sets `hasu` bit 16 on capability scan state `st` when `nm` names a function with `!unique` parameters in `fidx`.
xa_fncap_mark_uq_name(St, Nm, Effctx) ->
    Idx = xa_nth_safe(6, Effctx),
    case ((Idx =:= nil orelse Idx =:= []) orelse (al_len(Idx) < 5)) of
        true -> St;
        false ->
            Up = al_at(Idx, 4),
            case (Up =:= nil orelse Up =:= []) of
                true -> St;
                false -> case maps:is_key(Nm, al_car(Up)) of
                    true -> xa_fncap_st_uniq_bit(St, 16);
                    false -> case (al_truthy(xa_str_has_upper_p(Nm, 0, al_len(Nm))) andalso
                        maps:is_key(string:lowercase(Nm), al_cdr(Up))) of
                        true -> xa_fncap_st_uniq_bit(St, 16);
                        false -> St
                    end
                end
            end
    end.

%% True when any name in list `nms` matches an entry in string-keyed uniqueness table `up` `(exact-map . low-map)`.
xa_fncap_names_in_up_p(Nms, Up) ->
    case (Nms =:= nil orelse Nms =:= []) of
        true -> nil;
        false ->
            Nm = al_car(Nms),
            case (maps:is_key(Nm, al_car(Up)) orelse
                (al_truthy(xa_str_has_upper_p(Nm, 0, al_len(Nm))) andalso
                    maps:is_key(string:lowercase(Nm), al_cdr(Up)))) of
                true -> true;
                false -> xa_fncap_names_in_up_p(al_cdr(Nms), Up)
            end
    end.

%% True when any typed-effect argument in `targs` (recursing into `'lamrec`) references a `!unique`-param function in `up`.
xa_fncap_targs_in_up_p(Stk, Up) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Ta = al_car(Stk),
            Rem = al_cdr(Stk),
            Kind = al_nth(3, Ta),
            Aval = al_nth(4, Ta),
            case (Kind =:= fn) of
                true -> case (maps:is_key(Aval, al_car(Up)) orelse
                    (al_truthy(xa_str_has_upper_p(Aval, 0, al_len(Aval))) andalso
                        maps:is_key(string:lowercase(Aval), al_cdr(Up)))) of
                    true -> true;
                    false -> xa_fncap_targs_in_up_p(Rem, Up)
                end;
                false -> case (Kind =:= lamrec) of
                    true -> xa_fncap_targs_in_up_p(xa_append_fast(al_nth(9, Aval), Rem), Up);
                    false -> xa_fncap_targs_in_up_p(Rem, Up)
                end
            end
    end.

%% Builds a string-keyed `(exact-map . low-map)` of `!unique`-parameter function names from `utbl` for fused scanning.
xa_fncap_build_upstr_loop(Ks, Utbl, Em, Lm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true ->
            case (al_len(Em) =:= 0) of
                true -> nil;
                false -> al_cons(Em, Lm)
            end;
        false ->
            Fn = al_car(Ks),
            Uhit = xa_sb_get_val(Fn, Utbl),
            case ((is_list(Uhit) andalso Uhit =/= []) andalso (not al_null(al_car(Uhit)))) of
                true ->
                    xa_fncap_build_upstr_loop(
                        al_cdr(Ks),
                        Utbl,
                        al_put(Em, Fn, true),
                        al_put(Lm, string:lowercase(Fn), true)
                    );
                false -> xa_fncap_build_upstr_loop(al_cdr(Ks), Utbl, Em, Lm)
            end
    end.

%% Builds the string-keyed `!unique`-parameter set from `utbl`'s `" ?uq_pfns"` list (falling back to all `utbl` keys).
xa_fncap_build_upstr(Utbl) ->
    case (Utbl =:= nil orelse Utbl =:= []) of
        true -> nil;
        false ->
            Pfns = xa_sb_get_val(" ?uq_pfns", Utbl),
            case (not (Pfns =:= nil orelse Pfns =:= [])) of
                true -> xa_fncap_build_upstr_loop(Pfns, Utbl, #{}, #{});
                false -> xa_fncap_build_upstr_loop(maps:keys(Utbl), Utbl, #{}, #{})
            end
    end.

%% True when capability summary `rec1` needs uniqueness checking (uses `with-arena`/`__xa_uniq`/unique lambda or
%% references any `!unique`-parameter function via calls, escapes, parallel workers, or typed-effect args).
xa_fncap_rec_needs_uq_p(Rec1, Fidx) ->
    H = al_nth(9, Rec1),
    case (not ((H band 17) =:= 0)) of
        true -> true;
        false -> case ((Fidx =:= nil orelse Fidx =:= []) orelse (al_len(Fidx) < 5) orelse al_null(al_at(Fidx, 4))) of
            true -> nil;
            false -> Up = al_at(Fidx, 4),
            case xa_fncap_names_in_up_p(al_nth(2, Rec1), Up) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_fncap_names_in_up_p(al_nth(6, Rec1), Up) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (not al_null(al_nth(10, Rec1))) of
                                true ->
                                    xa_fncap_targs_in_up_p(al_nth(10, Rec1), Up);
                                false -> nil
                            end
                    end
            end
        end
    end.

%% Scans a non-special call form `(hn args...)`, validating `xa-try` thunk arity, higher-order calls,
%% `extern-c` calls, local effect variables, and callee typed-effect arguments.
xa_fncap_scan_call(Hn, Args, Bnd, Rem, Funs, St, Effctx) ->
    Abnd = case (al_null(xa_nth_safe(4, Effctx)) orelse al_truthy(xa_fncap_ret_ctor_p(Hn, Bnd))) of
        true -> Bnd;
        false -> xa_fncap_noret(Bnd, Effctx)
    end,
    S1 = xa_fncap_push_exprs(Abnd, Rem, Args),
    St0 = xa_fncap_mark_uq_name(St, Hn, Effctx),
    St_1 = case ((Hn =:= "vec-make") orelse (Hn =:= "__xa_b_vec-make")) of
        true -> xa_fncap_st_uniq_bit(St0, 16);
        false -> St0
    end,
    case (((Hn =:= "__xa_b_xa-try") orelse
            ((Hn =:= "xa-try") andalso
                al_null(xa_sb_has_p(Hn, Bnd)) andalso
                al_null(xa_sb_get_val(Hn, Funs)) andalso
                al_null(xa_extern_c_p(Hn, al_nth(0, Effctx))))) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_null(al_cdr(Args)) andalso
        al_truthy(xa_fncap_is_inline_lam_p(al_car(Args))) andalso
        al_pairp(al_car(al_cdr(al_car(Args))))) of
        true -> error(("Type error: xa-try expects a 0-argument thunk, got " ++ (al_str(xa_list_len(al_car(al_cdr(al_car(Args))))) ++ "-arg lambda")));
        false -> case ((Hn =:= "__xa_par_run") orelse (Hn =:= "__xa_future")) of
            true -> xa_fncap_scan_ho(xa_fncap_ho_kind(Hn), Args, Bnd, Rem, Funs, St_1, Effctx);
            false -> case ((Hn =:= "__xa_par_vec") orelse (Hn =:= "__xa_par_ref")) of
                true -> xa_fncap_scan_loop(S1, Funs, St_1, Effctx);
                false -> Bh = xa_avl_get(Hn, Bnd),
                case (not (Bh =:= nil orelse Bh =:= [])) of
                    true -> Bv = al_cdr(Bh),
                    case ((is_list(Bv) andalso Bv =/= []) andalso
                        (al_car(Bv) =:= "eff") andalso
                        al_null(xa_nth_safe(3, Bv))) of
                        true -> _Evok = xa_fncap_chk_evars_decl(al_nth(2, Bv), al_nth(2, Effctx), al_nth(1, Effctx), ("calling " ++ Hn)),
                        St1 = xa_fncap_st_evars(xa_fncap_st_mask(St_1, al_nth(1, Bv)), al_nth(2, Bv)),
                        xa_fncap_scan_loop(S1, Funs, St1, Effctx);
                        false -> case (Bv =:= 'local-lam') of
                            true -> xa_fncap_scan_loop(S1, Funs, St_1, Effctx);
                            false -> xa_fncap_scan_loop(S1, Funs, xa_fncap_st_ind(St_1), Effctx)
                        end
                    end;
                    false -> case al_truthy(xa_extern_c_p(Hn, al_nth(0, Effctx))) of
                        true -> xa_fncap_scan_loop(S1, Funs, xa_fncap_st_cap(St_1, "ffi"), Effctx);
                        false -> Frec = xa_sb_get_val(Hn, Funs),
                        case (not (Frec =:= nil orelse Frec =:= [])) of
                            true ->
                                case (xa_list_len(Args) =:= al_nth(1, Frec)) of
                                    true ->
                                        St1_1 = xa_fncap_st_callee(St_1, Hn),
                                        Idx = xa_nth_safe(6, Effctx),
                                        Eps = case (not (Idx =:= nil orelse Idx =:= [])) of
                                            true ->
                                                Epm = al_at(Idx, 2),
                                                case (Epm =:= nil orelse Epm =:= []) of
                                                    true -> nil;
                                                    false -> maps:get(Hn, Epm, nil)
                                                end;
                                            false -> xa_fncap_callee_eff_params(Hn, al_nth(0, Effctx))
                                        end,
                                        case (Eps =:= nil orelse Eps =:= []) of
                                            true -> xa_fncap_scan_loop(S1, Funs, St1_1, Effctx);
                                            false ->
                                                Pr = xa_fncap_scan_eff_args(
                                                    Hn,
                                                    Args,
                                                    0,
                                                    Eps,
                                                    Abnd,
                                                    Funs,
                                                    al_nth(0, Effctx),
                                                    xa_nth_safe(3, Effctx),
                                                    St1_1,
                                                    Rem
                                                ),
                                                xa_fncap_scan_loop(al_cdr(Pr), Funs, al_car(Pr), Effctx)
                                        end;
                                    false -> xa_fncap_scan_loop(S1, Funs, xa_fncap_st_ind(St_1), Effctx)
                                end;
                            false ->
                                Hk = xa_fncap_ho_kind(Hn),
                                Cbt = case ((Hk =:= 0) orelse (Hk =:= 3)) of
                                    true -> xa_fncap_cb_target(Args, Bnd, Funs, al_nth(0, Effctx));
                                    false -> nil
                                end,
                                case (not (Cbt =:= nil orelse Cbt =:= [])) of
                                    true -> xa_fncap_scan_ho_cb(
                                        xa_bi_name(Hn),
                                        Cbt,
                                        Args,
                                        Bnd,
                                        Rem,
                                        Funs,
                                        xa_fncap_st_cap(St_1, xa_fncap_ho_req(Hk)),
                                        Effctx
                                    );
                                    false -> case (not (Hk =:= nil orelse Hk =:= [])) of
                                        true -> xa_fncap_scan_ho(Hk, Args, Bnd, Rem, Funs, St_1, Effctx);
                                        false -> Bn = xa_bi_name(Hn),
                                        S2 = case (((Bn =:= "null") orelse (Bn =:= "not") orelse (Bn =:= "functionp")) andalso
                                            (is_list(Args) andalso Args =/= []) andalso
                                            al_null(al_cdr(Args)) andalso
                                            is_atom(al_car(Args)) andalso
                                            al_truthy(xa_sb_has_p(" ?has_eff_bnd", Bnd)) andalso
                                            (not al_null(xa_fncap_bnd_peff(al_str(al_car(Args)), Bnd)))) of
                                            true -> Rem;
                                            false -> S1
                                        end,
                                        xa_fncap_scan_loop(S2, Funs, xa_fncap_st_cap(St_1, xa_op_call_required_cap(Hn, Args)), Effctx)
                                    end
                                end
                        end
                    end
                end
            end
        end
    end.

%% Tests whether symbol name `nm` appears in a list of binding symbols `syms`.
xa_fncap_sym_in_list_p(Nm, Syms) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> nil;
        false -> case (is_atom(al_car(Syms)) andalso (al_str(al_car(Syms)) =:= Nm)) of
            true -> true;
            false -> xa_fncap_sym_in_list_p(Nm, al_cdr(Syms))
        end
    end.

%% Counts bindings in `bnds` whose bound variable name equals `nm` to detect duplicate parallel `let` binders.
xa_fncap_dup_bnd_p(Nm, Bnds, Cnt) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> (Cnt > 1);
        false -> case (al_pairp(al_car(Bnds)) andalso
            is_atom(xa_mac_bnd_var(al_car(Bnds))) andalso
            (al_str(xa_mac_bnd_var(al_car(Bnds))) =:= Nm)) of
            true -> xa_fncap_dup_bnd_p(Nm, al_cdr(Bnds), (Cnt + 1));
            false -> xa_fncap_dup_bnd_p(Nm, al_cdr(Bnds), Cnt)
        end
    end.

%% Tests whether any parameter spec in a lambda's `rawps` carries an explicit `(fn ... eff)` effect annotation.
xa_fncap_lam_has_eff_param_p(Rawps) ->
    case al_null((is_list(Rawps) andalso Rawps =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Rawps)) andalso
            al_pairp(al_cdr(al_car(Rawps))) andalso
            (not al_null(xa_fncap_rawt_fn_eff(al_nth(1, al_car(Rawps)))))) of
            true -> true;
            false -> xa_fncap_lam_has_eff_param_p(al_cdr(Rawps))
        end
    end.

%% Pushes every RHS of a `let` binding list onto the direct-call escape-check stack, returning `'bad` on malformed entries.
xa_fncap_direct_push_let_rhss(Bnds, InLam, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Stk;
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> bad;
            false -> B = al_car(Bnds),
            case (al_null((is_list(B) andalso B =/= [])) orelse al_null(al_pairp(al_cdr(B)))) of
                true -> bad;
                false -> xa_fncap_direct_push_let_rhss(al_cdr(Bnds), InLam, al_cons(al_cons(al_nth(1, B), InLam), Stk))
            end
        end
    end.

%% Checks whether any binding in a `let` binding list shadows `nm`, returning `'bad` on malformed binding lists.
xa_fncap_direct_let_shadows_p(Bnds, Nm) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> nil;
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> bad;
            false -> case (al_null(al_pairp(al_car(Bnds))) orelse al_null(is_atom(xa_mac_bnd_var(al_car(Bnds))))) of
                true -> bad;
                false -> case (al_str(xa_mac_bnd_var(al_car(Bnds))) =:= Nm) of
                    true -> true;
                    false -> xa_fncap_direct_let_shadows_p(al_cdr(Bnds), Nm)
                end
            end
        end
    end.

%% Sequentially pushes `let*` RHSs (and `body` if `nm` is never shadowed) onto the direct-call escape-check stack.
xa_fncap_direct_push_letstar(Bnds, Body, Nm, InLam, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_push_exprs_with(InLam, Stk, Body);
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> bad;
            false -> B = al_car(Bnds),
            case (al_null((is_list(B) andalso B =/= [])) orelse
                al_null(al_pairp(al_cdr(B))) orelse
                al_null(is_atom(xa_mac_bnd_var(B)))) of
                true -> bad;
                false ->
                    S1 = al_cons(al_cons(al_nth(1, B), InLam), Stk),
                    case (al_str(xa_mac_bnd_var(B)) =:= Nm) of
                        true -> S1;
                        false -> xa_fncap_direct_push_letstar(al_cdr(Bnds), Body, Nm, InLam, S1)
                    end
            end
        end
    end.

%% Pushes all `cond` clause expressions onto the direct-call escape-check stack, returning `'bad` on malformed clauses.
xa_fncap_direct_push_cond(Cls, InLam, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false -> case (al_null((is_list(Cls) andalso Cls =/= [])) orelse
            al_null(al_pairp(al_car(Cls))) orelse
            al_null(xa_proper_list_p(al_car(Cls)))) of
            true -> bad;
            false -> xa_fncap_direct_push_cond(al_cdr(Cls), InLam, xa_push_exprs_with(InLam, Stk, al_car(Cls)))
        end
    end.

%% Pushes all `case` clause bodies (skipping key datums) onto the direct-call escape-check stack, returning `'bad` on malformed clauses.
xa_fncap_direct_push_case(Cls, InLam, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false -> case (al_null((is_list(Cls) andalso Cls =/= [])) orelse
            al_null(al_pairp(al_car(Cls))) orelse
            al_null(xa_proper_list_p(al_car(Cls)))) of
            true -> bad;
            false -> xa_fncap_direct_push_case(al_cdr(Cls), InLam, xa_push_exprs_with(InLam, Stk, al_cdr(al_car(Cls))))
        end
    end.

%% Explicit-stack escape verifier proving local binding `nm` is never mutated, never captured by any nested `lambda`,
%% and never referenced outside direct same-level call head position `(nm arg ...)`.
xa_fncap_var_direct_loop(Stk, Nm) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(It),
            InLam = al_cdr(It),
            case is_atom(Expr) of
                true -> case (al_str(Expr) =:= Nm) of
                    true -> nil;
                    false -> xa_fncap_var_direct_loop(Rem, Nm)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_fncap_var_direct_loop(Rem, Nm);
                    false -> case al_null(xa_proper_list_p(Expr)) of
                        true -> nil;
                        false -> Hd = al_car(Expr),
                        Args = al_cdr(Expr),
                        case al_null(is_atom(Hd)) of
                            true -> xa_fncap_var_direct_loop(xa_push_exprs_with(InLam, Rem, Expr), Nm);
                            false ->
                                case Hd of
                                    quote -> xa_fncap_var_direct_loop(Rem, Nm);
                                    'let' -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                        true -> nil;
                                        false ->
                                            S1 = xa_fncap_direct_push_let_rhss(al_car(Args), InLam, Rem),
                                            Sh = xa_fncap_direct_let_shadows_p(al_car(Args), Nm),
                                            case ((S1 =:= bad) orelse (Sh =:= bad)) of
                                                true -> nil;
                                                false ->
                                                    xa_fncap_var_direct_loop(
                                                        case al_truthy(Sh) of
                                                            true -> S1;
                                                            false -> xa_push_exprs_with(InLam, S1, al_cdr(Args))
                                                        end,
                                                        Nm
                                                    )
                                            end
                                    end;
                                    'let*' -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                        true -> nil;
                                        false ->
                                            S1_1 = xa_fncap_direct_push_letstar(al_car(Args), al_cdr(Args), Nm, InLam, Rem),
                                            case (S1_1 =:= bad) of
                                                true -> nil;
                                                false -> xa_fncap_var_direct_loop(S1_1, Nm)
                                            end
                                    end;
                                    AlCase_1 when AlCase_1 =:= 'mv-let'; AlCase_1 =:= bind -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                        al_null(al_pairp(al_cdr(Args))) orelse
                                        al_null(al_pairp(al_cdr(al_cdr(Args)))) orelse
                                        al_null(xa_proper_list_p(al_car(Args)))) of
                                        true -> nil;
                                        false ->
                                            Sh_1 = xa_fncap_sym_in_list_p(Nm, xa_pure_param_names(al_car(Args), nil)),
                                            S1_2 = al_cons(al_cons(al_nth(1, Args), InLam), case al_truthy(Sh_1) of
    true -> Rem;
    false -> xa_push_exprs_with(InLam, Rem, al_cdr(al_cdr(Args)))
end),
                                            xa_fncap_var_direct_loop(S1_2, Nm)
                                    end;
                                    lambda -> case al_null((is_list(Args) andalso Args =/= [])) of
                                        true -> nil;
                                        false ->
                                            Lh = xa_parse_lambda_hdr(Args),
                                            case al_truthy(xa_fncap_sym_in_list_p(Nm, al_nth(1, Lh))) of
                                                true -> xa_fncap_var_direct_loop(Rem, Nm);
                                                false -> xa_fncap_var_direct_loop(xa_push_exprs_with(true, Rem, al_nth(4, Lh)), Nm)
                                            end
                                    end;
                                    'cond' -> S1_3 = xa_fncap_direct_push_cond(Args, InLam, Rem),
                                    case (S1_3 =:= bad) of
                                        true -> nil;
                                        false -> xa_fncap_var_direct_loop(S1_3, Nm)
                                    end;
                                    'case' -> case al_null((is_list(Args) andalso Args =/= [])) of
                                        true -> nil;
                                        false ->
                                            S1_4 = xa_fncap_direct_push_case(al_cdr(Args), InLam, al_cons(al_cons(al_car(Args), InLam), Rem)),
                                            case (S1_4 =:= bad) of
                                                true -> nil;
                                                false -> xa_fncap_var_direct_loop(S1_4, Nm)
                                            end
                                    end;
                                    AlCase_2 when AlCase_2 =:= 'if'; AlCase_2 =:= 'and'; AlCase_2 =:= 'or'; AlCase_2 =:= progn; AlCase_2 =:= 'catch-return'; AlCase_2 =:= 'return-val'; AlCase_2 =:= values; AlCase_2 =:= 'with-arena' -> xa_fncap_var_direct_loop(xa_push_exprs_with(InLam, Rem, Args), Nm);
                                    _ -> Hn = al_str(Hd),
                                    case (Hn =:= "__xa_vec_lit") of
                                        true -> xa_fncap_var_direct_loop(Rem, Nm);
                                        false -> case (Hn =:= "__xa_setq") of
                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                al_null(al_pairp(al_cdr(Args))) orelse
                                                al_null(is_atom(al_car(Args)))) of
                                                true -> nil;
                                                false -> case (al_str(al_car(Args)) =:= Nm) of
                                                    true -> nil;
                                                    false -> xa_fncap_var_direct_loop(al_cons(al_cons(al_nth(1, Args), InLam), Rem), Nm)
                                                end
                                            end;
                                            false -> case (Hn =:= "__xa_uniq") of
                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                    true -> nil;
                                                    false -> xa_fncap_var_direct_loop(al_cons(al_cons(al_nth(1, Args), InLam), Rem), Nm)
                                                end;
                                                false -> case (Hn =:= "__xa_while") of
                                                    true -> xa_fncap_var_direct_loop(xa_push_exprs_with(InLam, Rem, Args), Nm);
                                                    false -> case (Hn =:= Nm) of
                                                        true -> case al_truthy(InLam) of
                                                            true -> nil;
                                                            false -> xa_fncap_var_direct_loop(xa_push_exprs_with(InLam, Rem, Args), Nm)
                                                        end;
                                                        false -> xa_fncap_var_direct_loop(xa_push_exprs_with(InLam, Rem, Args), Nm)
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

%% Processes parallel `let` bindings for `xa-fncap-scan-loop`: inlines non-escaping local lambda bodies directly into
%% the enclosing scan state (binding `'local-lam` in `nbnd`) so direct calls require no `!dyn`. An initializer is
%% scanned outside return position, and a name bound to an effect-tracked projection keeps that status.
xa_fncap_scan_let_bnds(Bnds, Allb, Body, Obnd, Nbnd, Funs, St, Stk, Effctx) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> [Nbnd, St, Stk];
        false ->
            B = al_car(Bnds),
            case (al_null((is_list(B) andalso B =/= [])) orelse al_null(al_pairp(al_cdr(B)))) of
                true -> xa_fncap_scan_let_bnds(al_cdr(Bnds), Allb, Body, Obnd, Nbnd, Funs, St, Stk, Effctx);
                false ->
                    V0 = al_car(B),
                    Rhs = al_nth(1, B),
                    Nm = al_str(xa_mac_bnd_var(B)),
                    case (is_atom(V0) andalso
                        (not (V0 =:= nil orelse V0 =:= [])) andalso
                        al_null(al_cdr(al_cdr(B))) andalso
                        al_truthy(xa_fncap_is_inline_lam_p(Rhs)) andalso
                        al_null(xa_fncap_dup_bnd_p(Nm, Allb, 0)) andalso
                        al_truthy(begin
                            Lh = xa_parse_lambda_hdr(al_cdr(Rhs)),
                            case al_null(xa_fncap_lam_has_eff_param_p(al_nth(0, Lh))) of
                                true ->
                                    xa_fncap_var_direct_loop(xa_push_exprs_with(nil, nil, Body), Nm);
                                false -> nil
                            end
                        end)) of
                        true ->
                            Lh_1 = xa_parse_lambda_hdr(al_cdr(Rhs)),
                            Lbnd = xa_fncap_bind_lam_params(al_nth(0, Lh_1), xa_fncap_noret(Obnd, Effctx)),
                            St1 = case al_truthy(xa_uq_ps_has_uniq_p(al_nth(0, Lh_1))) of
                                true -> xa_fncap_st_uniq(St);
                                false -> St
                            end,
                            St2 = xa_fncap_st_uniq_bit(
                                St1,
                                case (al_truthy(xa_pure_typed_binder_p(al_nth(0, Lh_1))) orelse al_truthy(al_nth(2, Lh_1))) of
                                    true -> 10;
                                    false -> 8
                                end
                            ),
                            Stk1 = xa_push_exprs_with(Lbnd, Stk, al_nth(4, Lh_1)),
                            xa_fncap_scan_let_bnds(
                                al_cdr(Bnds),
                                Allb,
                                Body,
                                Obnd,
                                xa_avl_put(Nm, 'local-lam', Nbnd),
                                Funs,
                                St2,
                                Stk1,
                                Effctx
                            );
                        false ->
                            xa_fncap_scan_let_bnds(
                                al_cdr(Bnds),
                                Allb,
                                Body,
                                Obnd,
                                xa_fncap_put_bnd(Nm, xa_fncap_let_bnd_val(B, Rhs, Obnd, Funs, Effctx), Nbnd),
                                Funs,
                                St,
                                al_cons(al_cons(Rhs, xa_fncap_noret(Obnd, Effctx)), Stk),
                                Effctx
                            )
                    end
            end
    end.

%% Processes sequential `let*` bindings for `xa-fncap-scan-loop`, inlining non-escaping local lambda bodies directly
%% into the enclosing scan state (binding `'local-lam`) when remaining bindings and body only direct-call it.
xa_fncap_scan_letstar_bnds(Bnds, Body, Cbnd, Funs, St, Stk, Effctx) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> [Cbnd, St, Stk];
        false ->
            B = al_car(Bnds),
            case (al_null((is_list(B) andalso B =/= [])) orelse al_null(al_pairp(al_cdr(B)))) of
                true -> xa_fncap_scan_letstar_bnds(al_cdr(Bnds), Body, Cbnd, Funs, St, Stk, Effctx);
                false ->
                    V0 = al_car(B),
                    Rhs = al_nth(1, B),
                    Nm = al_str(xa_mac_bnd_var(B)),
                    Tail = al_cdr(Bnds),
                    case (is_atom(V0) andalso
                        (not (V0 =:= nil orelse V0 =:= [])) andalso
                        al_null(al_cdr(al_cdr(B))) andalso
                        al_truthy(xa_fncap_is_inline_lam_p(Rhs)) andalso
                        al_truthy(begin
                            Lh = xa_parse_lambda_hdr(al_cdr(Rhs)),
                            case al_null(xa_fncap_lam_has_eff_param_p(al_nth(0, Lh))) of
                                true ->
                                    begin
                                        S0 = xa_fncap_direct_push_letstar(Tail, Body, Nm, nil, nil),
                                        case (not (S0 =:= bad)) of true -> xa_fncap_var_direct_loop(S0, Nm); false -> nil end
                                    end;
                                false -> nil
                            end
                        end)) of
                        true ->
                            Lh_1 = xa_parse_lambda_hdr(al_cdr(Rhs)),
                            Lbnd = xa_fncap_bind_lam_params(al_nth(0, Lh_1), xa_fncap_noret(Cbnd, Effctx)),
                            St1 = case al_truthy(xa_uq_ps_has_uniq_p(al_nth(0, Lh_1))) of
                                true -> xa_fncap_st_uniq(St);
                                false -> St
                            end,
                            St2 = xa_fncap_st_uniq_bit(
                                St1,
                                case (al_truthy(xa_pure_typed_binder_p(al_nth(0, Lh_1))) orelse al_truthy(al_nth(2, Lh_1))) of
                                    true -> 10;
                                    false -> 8
                                end
                            ),
                            Stk1 = xa_push_exprs_with(Lbnd, Stk, al_nth(4, Lh_1)),
                            xa_fncap_scan_letstar_bnds(Tail, Body, xa_avl_put(Nm, 'local-lam', Cbnd), Funs, St2, Stk1, Effctx);
                        false ->
                            xa_fncap_scan_letstar_bnds(
                                Tail,
                                Body,
                                xa_fncap_put_bnd(Nm, xa_fncap_let_bnd_val(B, Rhs, Cbnd, Funs, Effctx), Cbnd),
                                Funs,
                                St,
                                al_cons(al_cons(Rhs, xa_fncap_noret(Cbnd, Effctx)), Stk),
                                Effctx
                            )
                    end
            end
    end.

%% Pushes a sequential expression list onto `stk`, marking every non-final expression outside return position (`?noret`).
xa_fncap_push_seq(Bnd, Stk, Exprs, Effctx) ->
    case (al_null(xa_nth_safe(4, Effctx)) orelse al_truthy(xa_sb_has_p(" ?noret", Bnd))) of
        true -> xa_push_exprs_with(Bnd, Stk, Exprs);
        false -> xa_fncap_push_body_loop(Bnd, xa_fncap_noret(Bnd, Effctx), Exprs, Stk)
    end.

%% Pushes `cond` clauses onto `stk`: a body-less clause `(test)` returns `test` (keeps `bnd`); otherwise `test` and
%% non-final body expressions are marked outside return position (`?noret`).
xa_fncap_push_cond_ret(Cls, Bnd, Stk, Effctx) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            S1 = case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    case al_null(al_cdr(Cl)) of
                        true -> al_cons(al_cons(al_car(Cl), Bnd), Stk);
                        false -> al_cons(al_cons(al_car(Cl), xa_fncap_noret(Bnd, Effctx)), xa_fncap_push_seq(Bnd, Stk, al_cdr(Cl), Effctx))
                    end;
                false -> Stk
            end,
            xa_fncap_push_cond_ret(al_cdr(Cls), Bnd, S1, Effctx)
    end.

%% Pushes `case` clause bodies onto `stk`, marking non-final body expressions outside return position (`?noret`).
xa_fncap_push_case_ret(Cls, Bnd, Stk, Effctx) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            S1 = case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_fncap_push_seq(Bnd, Stk, al_cdr(Cl), Effctx);
                false -> Stk
            end,
            xa_fncap_push_case_ret(al_cdr(Cls), Bnd, S1, Effctx)
    end.

%% Pushes an `if` form's test (outside return position, skipped when testing an effect-tracked param) and branches.
xa_fncap_push_if_ret(Args, Bnd, Stk, Effctx) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> Stk;
        false ->
            SkipTest = case is_atom(al_car(Args)) of
                true ->
                    case al_truthy(xa_sb_has_p(" ?has_eff_bnd", Bnd)) of
                        true ->
                            (not al_null(xa_fncap_bnd_peff(al_str(al_car(Args)), Bnd)));
                        false -> nil
                    end;
                false -> nil
            end,
            case al_truthy(SkipTest) of
                true -> xa_fncap_push_exprs(Bnd, Stk, al_cdr(Args));
                false -> al_cons(al_cons(al_car(Args), xa_fncap_noret(Bnd, Effctx)), xa_fncap_push_exprs(Bnd, Stk, al_cdr(Args)))
            end
    end.

%% Component types of a declared `(values T0 T1 ...)` return type, or `nil` for any other return type.
xa_fncap_values_comps(Rawret) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        al_truthy(xa_proper_list_p(Rawret)) andalso
        is_atom(al_car(Rawret)) andalso
        (string:lowercase(al_str(al_car(Rawret))) =:= "values")) of
        true -> al_cdr(Rawret);
        false -> nil
    end.

%% Pushes the operands of a `(values ...)`, keeping return-position status only on the components whose
%% declared return-type slot publishes an effect variable. C2 hid an effectful callback in the `(vec any)`
%% component of a `(values (Box !e) (vec any))` return, which publishes none and must not be covered.
xa_fncap_push_values_loop(Args, Idx, Comps, Bnd, Nbnd, Stk) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> Stk;
        false ->
            xa_fncap_push_values_loop(
                al_cdr(Args),
                (Idx + 1),
                Comps,
                Bnd,
                Nbnd,
                al_cons(al_cons(al_car(Args), case al_null(xa_fncap_rawt_evars([xa_nth_safe(Idx, Comps)], nil)) of
                    true -> Nbnd;
                    false -> Bnd
                end), Stk)
            )
    end.

%% Entry point of `xa-fncap-push-values-loop`, skipped when the function publishes no effect variable at all.
xa_fncap_push_values(Args, Bnd, Rem, Effctx) ->
    case al_null(xa_nth_safe(4, Effctx)) of
        true -> xa_push_exprs_with(Bnd, Rem, Args);
        false ->
            xa_fncap_push_values_loop(
                Args,
                0,
                xa_fncap_values_comps(xa_nth_safe(5, Effctx)),
                Bnd,
                xa_fncap_noret(Bnd, Effctx),
                Rem
            )
    end.

%% Explicit-stack per-function capability/effect scanner tracking caps, callees, escapes (escaping `!e` callbacks need
%% `!e` declared), parallel workers, typed-effect args, and `!T`/typed binders (alias-expanded `!` binders rejected).
xa_fncap_scan_loop(Stk, Funs, St, Effctx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> St;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(It),
            Bnd = al_cdr(It),
            case is_atom(Expr) of
                true -> Nm = al_str(Expr),
                Bh = xa_avl_get(Nm, Bnd),
                case (Bh =:= nil orelse Bh =:= []) of
                    true -> case (((al_len(Nm) > 0) andalso
                            (al_at(Nm, 0) =:= 95) andalso
                            ((Nm =:= "__xa_par_run") orelse (Nm =:= "__xa_future"))) orelse
                        (Expr =:= pmap) orelse
                        (Expr =:= 'pmap-vec') orelse
                        (Expr =:= pfold)) of
                        true -> error(("Capability error: " ++ (Nm ++ " cannot be used as first-class value (worker purity requires direct call)")));
                        false ->
                            St0 = xa_fncap_mark_uq_name(St, Nm, Effctx),
                            Rc = case al_truthy(xa_extern_c_p(Nm, al_nth(0, Effctx))) of
                                true -> "ffi";
                                false -> xa_op_required_cap(Nm)
                            end,
                            case (not (Rc =:= nil orelse Rc =:= [])) of
                                true -> xa_fncap_scan_loop(Rem, Funs, xa_fncap_st_escbi(St0, Nm, Rc), Effctx);
                                false -> case al_truthy(xa_sb_has_p(Nm, Funs)) of
                                    true -> xa_fncap_scan_loop(Rem, Funs, xa_fncap_st_escfn(St0, Nm), Effctx);
                                    false -> xa_fncap_scan_loop(Rem, Funs, St0, Effctx)
                                end
                            end
                    end;
                    false -> case al_null(xa_sb_has_p(" ?has_eff_bnd", Bnd)) of
                        true -> xa_fncap_scan_loop(Rem, Funs, St, Effctx);
                        false -> Bv = al_cdr(Bh),
                        case ((is_list(Bv) andalso Bv =/= []) andalso
                            (al_car(Bv) =:= "eff") andalso
                            al_null(xa_nth_safe(3, Bv)) andalso
                            ((not (al_nth(1, Bv) =:= 0)) orelse (not al_null(al_nth(2, Bv))))) of
                            true ->
                                _Evok = xa_fncap_chk_evars_decl(al_nth(2, Bv), al_nth(2, Effctx), al_nth(1, Effctx), ("escaping " ++ Nm)),
                                Retok = case al_null(xa_sb_has_p(" ?noret", Bnd)) of
                                    true ->
                                        xa_fncap_evars_all_in_p(al_nth(2, Bv), xa_nth_safe(4, Effctx));
                                    false -> nil
                                end,
                                St1 = xa_fncap_st_evars(xa_fncap_st_mask(St, al_nth(1, Bv)), al_nth(2, Bv)),
                                xa_fncap_scan_loop(
                                    Rem,
                                    Funs,
                                    case (not (al_nth(1, Bv) =:= 0)) of
                                        true -> xa_fncap_st_escpv(St1, Nm, al_car(xa_mask_to_caps(al_nth(1, Bv))));
                                        false -> case al_truthy(Retok) of
                                            true -> St1;
                                            false -> xa_fncap_st_escpv(St1, Nm, "dyn")
                                        end
                                    end,
                                    Effctx
                                );
                            false -> xa_fncap_scan_loop(Rem, Funs, St, Effctx)
                        end
                    end
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_fncap_scan_loop(Rem, Funs, St, Effctx);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_fncap_scan_loop(xa_push_exprs_with(Bnd, Rem, Expr), Funs, xa_fncap_st_ind(St), Effctx);
                        false ->
                            case Hd of
                                quote -> xa_fncap_scan_loop(Rem, Funs, St, Effctx);
                                'let' -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                    true -> xa_fncap_scan_loop(Rem, Funs, St, Effctx);
                                    false ->
                                        Bnds = al_car(Args),
                                        Body = al_cdr(Args),
                                        Lr = xa_fncap_scan_let_bnds(Bnds, Bnds, Body, Bnd, Bnd, Funs, St, Rem, Effctx),
                                        xa_fncap_scan_loop(
                                            xa_fncap_push_seq(al_nth(0, Lr), al_nth(2, Lr), Body, Effctx),
                                            Funs,
                                            al_nth(1, Lr),
                                            Effctx
                                        )
                                end;
                                'let*' -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                    true -> xa_fncap_scan_loop(Rem, Funs, St, Effctx);
                                    false ->
                                        Body_1 = al_cdr(Args),
                                        Lr_1 = xa_fncap_scan_letstar_bnds(al_car(Args), Body_1, Bnd, Funs, St, Rem, Effctx),
                                        xa_fncap_scan_loop(
                                            xa_fncap_push_seq(al_nth(0, Lr_1), al_nth(2, Lr_1), Body_1, Effctx),
                                            Funs,
                                            al_nth(1, Lr_1),
                                            Effctx
                                        )
                                end;
                                AlCase_1 when AlCase_1 =:= 'mv-let'; AlCase_1 =:= bind -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                    al_null(al_pairp(al_cdr(Args))) orelse
                                    al_null(al_pairp(al_cdr(al_cdr(Args))))) of
                                    true -> xa_fncap_scan_loop(Rem, Funs, St, Effctx);
                                    false ->
                                        _Uqok = xa_chk_binder_uniq_loop(al_car(Args)),
                                        _Nvok = xa_chk_binder_not_values_loop(al_car(Args)),
                                        Nbnd = xa_sym_set_add_list(xa_pure_param_names(al_car(Args), nil), Bnd),
                                        St1_1 = case al_truthy(xa_pure_typed_binder_p(al_car(Args))) of
                                            true -> xa_fncap_st_uniq_bit(St, 10);
                                            false -> St
                                        end,
                                        S1 = al_cons(al_cons(al_nth(1, Args), xa_fncap_noret(Bnd, Effctx)), xa_fncap_push_seq(Nbnd, Rem, al_cdr(al_cdr(Args)), Effctx)),
                                        xa_fncap_scan_loop(S1, Funs, St1_1, Effctx)
                                end;
                                lambda -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> xa_fncap_scan_loop(Rem, Funs, St, Effctx);
                                    false ->
                                        Lh = xa_parse_lambda_hdr(Args),
                                        _Rtok = case (al_truthy(al_nth(2, Lh)) andalso al_truthy(xa_lam_ret_has_uniq_p(al_nth(3, Lh)))) of
                                            true -> error("Type error: uniqueness annotation ! is not supported in lambda return type");
                                            false -> true
                                        end,
                                        _Lhok = xa_chk_lam_hdr_types(Lh),
                                        Nbnd_1 = xa_sym_set_add_list(al_nth(1, Lh), Bnd),
                                        St1_2 = case al_truthy(xa_uq_ps_has_uniq_p(al_nth(0, Lh))) of
                                            true -> xa_fncap_st_uniq(St);
                                            false -> St
                                        end,
                                        St2 = xa_fncap_st_uniq_bit(
                                            St1_2,
                                            case (al_truthy(xa_pure_typed_binder_p(al_nth(0, Lh))) orelse al_truthy(al_nth(2, Lh))) of
                                                true -> 10;
                                                false -> 8
                                            end
                                        ),
                                        xa_fncap_scan_loop(Rem, Funs, xa_fncap_st_esclam(St2, Nbnd_1, al_nth(4, Lh)), Effctx)
                                end;
                                'cond' -> xa_fncap_scan_loop(xa_fncap_push_cond_ret(Args, Bnd, Rem, Effctx), Funs, St, Effctx);
                                'case' -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> xa_fncap_scan_loop(Rem, Funs, St, Effctx);
                                    false ->
                                        S1_1 = al_cons(al_cons(al_car(Args), xa_fncap_noret(Bnd, Effctx)), Rem),
                                        xa_fncap_scan_loop(xa_fncap_push_case_ret(al_cdr(Args), Bnd, S1_1, Effctx), Funs, St, Effctx)
                                end;
                                'if' -> xa_fncap_scan_loop(xa_fncap_push_if_ret(Args, Bnd, Rem, Effctx), Funs, St, Effctx);
                                AlCase_2 when AlCase_2 =:= 'and'; AlCase_2 =:= progn; AlCase_2 =:= 'catch-return' -> xa_fncap_scan_loop(xa_fncap_push_seq(Bnd, Rem, Args, Effctx), Funs, St, Effctx);
                                'or' -> xa_fncap_scan_loop(xa_fncap_push_exprs(Bnd, Rem, Args), Funs, St, Effctx);
                                'return-val' -> xa_fncap_scan_loop(xa_fncap_push_exprs(xa_fncap_noret(Bnd, Effctx), Rem, Args), Funs, St, Effctx);
                                values -> xa_fncap_scan_loop(xa_fncap_push_values(Args, Bnd, Rem, Effctx), Funs, St, Effctx);
                                'with-arena' -> xa_fncap_scan_loop(xa_fncap_push_seq(Bnd, Rem, Args, Effctx), Funs, xa_fncap_st_uniq(St), Effctx);
                                _ -> Hn = al_str(Hd),
                                case ((al_len(Hn) > 0) andalso (al_at(Hn, 0) =:= 95)) of
                                    true ->
                                        case (Hn =:= "__xa_vec_lit") of
                                            true -> xa_fncap_scan_loop(Rem, Funs, St, Effctx);
                                            false -> case (Hn =:= "__xa_setq") of
                                                true -> S1_2 = case al_pairp(al_cdr(Args)) of
                                                    true -> al_cons(al_cons(al_nth(1, Args), xa_fncap_noret(Bnd, Effctx)), Rem);
                                                    false -> Rem
                                                end,
                                                xa_fncap_scan_loop(S1_2, Funs, xa_fncap_st_uniq_bit(St, 4), Effctx);
                                                false -> case (al_truthy(xa_nt_cast_head_p(Hn)) andalso al_pairp(al_cdr(Args))) of
                                                    true -> xa_fncap_scan_loop(al_cons(al_cons(al_nth(1, Args), Bnd), Rem), Funs, St, Effctx);
                                                    false -> case (Hn =:= "__xa_uniq") of
                                                        true -> S1_3 = case al_pairp(al_cdr(Args)) of
                                                            true -> al_cons(al_cons(al_nth(1, Args), Bnd), Rem);
                                                            false -> Rem
                                                        end,
                                                        B1 = case ((is_list(Args) andalso Args =/= []) andalso (not al_null(al_car(Args)))) of
                                                            true -> 1;
                                                            false -> 0
                                                        end,
                                                        B2 = case (al_pairp(al_cdr(Args)) andalso al_pairp(al_cdr(al_cdr(Args)))) of
                                                            true -> 2;
                                                            false -> 0
                                                        end,
                                                        Bits = (8 bor (B1 bor B2)),
                                                        St1_3 = xa_fncap_st_uniq_bit(St, Bits),
                                                        xa_fncap_scan_loop(S1_3, Funs, St1_3, Effctx);
                                                        false -> case (Hn =:= "__xa_while") of
                                                            true -> xa_fncap_scan_loop(xa_push_exprs_with(xa_fncap_noret(Bnd, Effctx), Rem, Args), Funs, St, Effctx);
                                                            false -> xa_fncap_scan_call(Hn, Args, Bnd, Rem, Funs, St, Effctx)
                                                        end
                                                    end
                                                end
                                            end
                                        end;
                                    false -> xa_fncap_scan_call(Hn, Args, Bnd, Rem, Funs, St, Effctx)
                                end
                            end
                    end
                end
            end
    end.

%% Extracts `'lam` payload `(nbnd lbody)` entries from `targs` onto `acc` for transitive worklist scanning.
xa_fncap_targs_lams(Targs, Acc) ->
    case (Targs =:= nil orelse Targs =:= []) of
        true -> Acc;
        false ->
            Ta = al_car(Targs),
            xa_fncap_targs_lams(
                al_cdr(Targs),
                case (al_nth(3, Ta) =:= lam) of
                    true -> al_cons(al_nth(4, Ta), Acc);
                    false -> Acc
                end
            )
    end.

%% Bitwise-ORs required capability masks of escaping effectful builtins from typed-effect callbacks into `mask`;
%% a name an `(extern-c ...)` of the module binds (`stypes`) is a foreign function, charged `!ffi`.
xa_fncap_escbis_mask(Escbis, Stypes, Mask) ->
    case (Escbis =:= nil orelse Escbis =:= []) of
        true -> Mask;
        false ->
            Rc = case al_truthy(xa_extern_c_p(al_car(Escbis), Stypes)) of
                true -> "ffi";
                false -> xa_op_required_cap(al_car(Escbis))
            end,
            xa_fncap_escbis_mask(
                al_cdr(Escbis),
                Stypes,
                case (Rc =:= nil orelse Rc =:= []) of
                    true -> Mask;
                    false -> (Mask bor xa_cap_one_mask(Rc))
                end
            )
    end.

%% Explicit-worklist analyzer computing transitive caps, indirection, escaping/worker refs, nested typed-effect
%% args, invoked effect variables, and nested escaping lambdas of an escaping or worker lambda.
xa_fncap_analyze_lam_work(Work, Funs, Caps, Ind, Effesc, Callist, Escfns, Pmapfns, Pmaplams, Escbis, Hasu, Targs, Evars, Esclams, Effctx) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> [Caps, Ind, Effesc, Callist, Escfns, Pmapfns, Pmaplams, Escbis, Hasu, Targs, Evars, Esclams];
        false ->
            Lam = al_car(Work),
            Nbnd = al_nth(0, Lam),
            Lbody = al_nth(1, Lam),
            Lst = xa_fncap_scan_loop(xa_push_exprs_with(Nbnd, nil, Lbody), Funs, xa_fncap_st_new(0), Effctx),
            Nwork0 = xa_append_fast(al_nth(6, Lst), al_cdr(Work)),
            Nwork = xa_fncap_targs_lams(al_nth(11, Lst), Nwork0),
            xa_fncap_analyze_lam_work(
                Nwork,
                Funs,
                (al_nth(0, Lst) bor Caps),
                case Ind of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(3, Lst) end,
                case Effesc of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> al_nth(4, Lst) end,
                xa_fncap_union_caps(al_nth(2, Lst), Callist),
                xa_fncap_union_caps(al_nth(5, Lst), Escfns),
                xa_fncap_union_caps(al_nth(7, Lst), Pmapfns),
                xa_append_fast(al_nth(8, Lst), Pmaplams),
                xa_fncap_union_caps(al_nth(9, Lst), Escbis),
                (Hasu bor al_nth(10, Lst)),
                xa_append_fast(al_nth(11, Lst), Targs),
                xa_fncap_union_caps(al_nth(12, Lst), Evars),
                xa_append_fast(al_nth(6, Lst), Esclams),
                Effctx
            )
    end.

%% Analyzes all typed-effect call-site arguments (`'lam` entries scanned into `'lamrec` records that keep slot 5, the
%% container-expansion flag `xa-fncap-targs-cont-ee-p` reads), propagating worker-purity targets, indirection, `hasu`,
%% and nested escaping closures/fns/builtins while keeping outer callbacks out of `esclams`.
xa_fncap_analyze_targs_loop(Todo, Funs, Effctx, Ind, Effesc, Escfns, Pmapfns, Pmaplams, Escbis, Hasu, Esclams, Acc) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> [Ind, Pmapfns, Pmaplams, Hasu, lists:reverse(Acc), Effesc, Escfns, Escbis, Esclams];
        false ->
            Ta = al_car(Todo),
            Kind = al_nth(3, Ta),
            case (Kind =:= lam) of
                true ->
                    Lr = xa_fncap_analyze_lam_work(
                        [al_nth(4, Ta)],
                        Funs,
                        0,
                        nil,
                        nil,
                        nil,
                        nil,
                        nil,
                        nil,
                        nil,
                        0,
                        nil,
                        nil,
                        nil,
                        Effctx
                    ),
                    Ntodo = xa_append_fast(al_nth(9, Lr), al_cdr(Todo)),
                    Nta = [al_nth(0, Ta), al_nth(1, Ta), al_nth(2, Ta), lamrec, Lr, xa_nth_safe(5, Ta)],
                    xa_fncap_analyze_targs_loop(
                        Ntodo,
                        Funs,
                        Effctx,
                        case Ind of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(1, Lr) end,
                        case Effesc of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> al_nth(2, Lr) end,
                        xa_fncap_union_caps(al_nth(4, Lr), Escfns),
                        xa_fncap_union_caps(al_nth(5, Lr), Pmapfns),
                        xa_append_fast(al_nth(6, Lr), Pmaplams),
                        xa_fncap_union_caps(al_nth(7, Lr), Escbis),
                        (Hasu bor al_nth(8, Lr)),
                        xa_append_fast(al_nth(11, Lr), Esclams),
                        al_cons(Nta, Acc)
                    );
                false ->
                    xa_fncap_analyze_targs_loop(
                        al_cdr(Todo),
                        Funs,
                        Effctx,
                        Ind,
                        Effesc,
                        Escfns,
                        Pmapfns,
                        Pmaplams,
                        Escbis,
                        Hasu,
                        Esclams,
                        al_cons(Ta, Acc)
                    )
            end
    end.

%% Analyzes a list of captured lambdas individually (including nested typed-effect call args) and aggregates
%% their combined capabilities, dependencies, uniqueness flags, and analyzed typed-effect arguments.
xa_fncap_analyze_lams(Lams, Funs, Caps, Ind, Callist, Escfns, Pmapfns, Pmaplams, Hasu, Targs, Effctx, Acc) ->
    case (Lams =:= nil orelse Lams =:= []) of
        true -> [Caps, Ind, Callist, Escfns, Pmapfns, Pmaplams, Hasu, lists:reverse(Acc), Targs];
        false ->
            R0 = xa_fncap_analyze_lam_work(
                [al_car(Lams)],
                Funs,
                0,
                nil,
                nil,
                nil,
                nil,
                nil,
                nil,
                nil,
                0,
                nil,
                nil,
                nil,
                Effctx
            ),
            Tr = case al_null(al_nth(9, R0)) of
                true -> [nil, nil, nil, 0, nil, nil, nil, nil, nil];
                false -> xa_fncap_analyze_targs_loop(al_nth(9, R0), Funs, Effctx, nil, nil, nil, nil, nil, nil, 0, nil, nil)
            end,
            Atargs = al_nth(4, Tr),
            R = [
                al_nth(0, R0),
                case al_nth(1, R0) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        al_nth(0, Tr)
                end,
                case al_nth(2, R0) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        al_nth(5, Tr)
                end,
                al_nth(3, R0),
                xa_fncap_union_caps(al_nth(6, Tr), al_nth(4, R0)),
                xa_fncap_union_caps(al_nth(1, Tr), al_nth(5, R0)),
                xa_append_fast(al_nth(2, Tr), al_nth(6, R0)),
                xa_fncap_union_caps(al_nth(7, Tr), al_nth(7, R0)),
                (al_nth(8, R0) bor al_nth(3, Tr)),
                Atargs,
                al_nth(10, R0)
            ],
            xa_fncap_analyze_lams(
                al_cdr(Lams),
                Funs,
                (al_nth(0, R) bor Caps),
                case Ind of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> al_nth(1, R) end,
                xa_fncap_union_caps(al_nth(3, R), Callist),
                xa_fncap_union_caps(al_nth(4, R), Escfns),
                xa_fncap_union_caps(al_nth(5, R), Pmapfns),
                xa_append_fast(al_nth(6, R), Pmaplams),
                (Hasu bor al_nth(8, R)),
                xa_append_fast(Atargs, Targs),
                Effctx,
                al_cons(R, Acc)
            )
    end.

%% Tests whether any callee dependency is an external declaration lacking `.xao2` capability metadata
%% (forcing conservative `ind`).
xa_fncap_has_unknown_ext_p(Deps, Funs, Globs) ->
    case (Deps =:= nil orelse Deps =:= []) of
        true -> nil;
        false ->
            D = al_car(Deps),
            Frec = xa_sb_get_val(D, Funs),
            case ((not (Frec =:= nil orelse Frec =:= [])) andalso
                al_null(al_nth(3, Frec)) andalso
                al_null(xa_fncap_ext_lookup(D, Globs))) of
                true -> true;
                false -> xa_fncap_has_unknown_ext_p(al_cdr(Deps), Funs, Globs)
            end
    end.

%% Transitively analyzes nested parallel-worker lambdas discovered inside outer parallel workers,
%% preserving all nested typed-effect arguments for capability propagation and checking.
xa_fncap_collect_plams_loop(Todo, Funs, Ind, Pmapfns, Pelams, Hasu, Ptargs, Effctx) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> [Ind, Pmapfns, Pelams, Hasu, Ptargs];
        false ->
            Pr = xa_fncap_analyze_lams(Todo, Funs, 0, nil, nil, nil, nil, nil, 0, nil, Effctx, nil),
            xa_fncap_collect_plams_loop(
                al_nth(5, Pr),
                Funs,
                case Ind of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(1, Pr) end,
                xa_fncap_union_caps(al_nth(4, Pr), Pmapfns),
                xa_append_fast(al_nth(7, Pr), Pelams),
                (Hasu bor al_nth(6, Pr)),
                xa_append_fast(al_nth(8, Pr), Ptargs),
                Effctx
            )
    end.

%% Pushes a function body onto the scan stack, marking every form but the last as outside return position:
%% only the value the function actually returns is published by its declared return type, so a callback
%% escaping into an earlier statement is not covered by the return type's effect variables.
xa_fncap_push_body_loop(Bnd, Nbnd, Exprs, Acc) ->
    case al_null((is_list(Exprs) andalso Exprs =/= [])) of
        true -> Acc;
        false -> case al_null(al_pairp(al_cdr(Exprs))) of
            true -> al_cons(al_cons(al_car(Exprs), Bnd), Acc);
            false -> xa_fncap_push_body_loop(Bnd, Nbnd, al_cdr(Exprs), al_cons(al_cons(al_car(Exprs), Nbnd), Acc))
        end
    end.

%% Entry point of `xa-fncap-push-body-loop`, skipped entirely when the function publishes no effect
%% variable in its return type (then no escape is ever covered and the marker would only cost work).
xa_fncap_push_body(Bnd, Exprs, Effctx) ->
    case al_null(xa_nth_safe(4, Effctx)) of
        true -> xa_push_exprs_with(Bnd, nil, Exprs);
        false -> xa_fncap_push_body_loop(Bnd, xa_fncap_noret(Bnd, Effctx), Exprs, nil)
    end.

%% Scans an expression list and all nested escaping/worker/typed-effect lambdas into an 11-slot function capability summary record.
xa_fncap_scan_exprs(Exprs, Bnd0, Funs, Globs, Effctx) ->
    St0 = xa_fncap_scan_loop(xa_fncap_push_body(Bnd0, Exprs, Effctx), Funs, xa_fncap_st_new(0), Effctx),
    case (al_null(al_nth(6, St0)) andalso al_null(al_nth(8, St0)) andalso al_null(al_nth(11, St0))) of
        true ->
            Prop0 = xa_fncap_union_caps(xa_trdyn_drop_thunks(al_nth(5, St0), nil), al_nth(2, St0)),
            OwnInd = xa_fncap_ind_join(
                al_nth(3, St0),
                case al_truthy(xa_fncap_has_unknown_ext_p(Prop0, Funs, Globs)) of
                    true -> true;
                    false -> nil
                end
            ),
            [
                al_nth(0, St0),
                OwnInd,
                Prop0,
                al_nth(4, St0),
                al_nth(5, St0),
                nil,
                al_nth(7, St0),
                nil,
                al_nth(9, St0),
                al_nth(10, St0),
                nil
            ];
        false ->
            Tr = xa_fncap_analyze_targs_loop(
                al_nth(11, St0),
                Funs,
                Effctx,
                nil,
                nil,
                nil,
                nil,
                nil,
                nil,
                0,
                nil,
                nil
            ),
            AllElamRaw = xa_append_fast(al_nth(8, Tr), al_nth(6, St0)),
            Er = xa_fncap_analyze_lams(AllElamRaw, Funs, 0, nil, nil, nil, nil, nil, 0, nil, Effctx, nil),
            AllPlams = xa_append_fast(al_nth(2, Tr), xa_append_fast(al_nth(8, St0), al_nth(5, Er))),
            Pr = xa_fncap_collect_plams_loop(AllPlams, Funs, nil, nil, nil, 0, nil, Effctx),
            AllTargs = xa_append_fast(al_nth(4, Tr), xa_append_fast(al_nth(8, Er), al_nth(4, Pr))),
            AllEffesc = case al_nth(4, St0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_nth(5, Tr)
            end,
            AllEscfns = xa_fncap_union_caps(al_nth(6, Tr), al_nth(5, St0)),
            AllEscbis = xa_fncap_union_caps(al_nth(7, Tr), al_nth(9, St0)),
            Prop0_1 = xa_fncap_union_caps(
                xa_trdyn_drop_thunks(al_nth(3, Er), nil),
                xa_fncap_union_caps(
                    al_nth(2, Er),
                    xa_fncap_union_caps(xa_trdyn_drop_thunks(AllEscfns, nil), al_nth(2, St0))
                )
            ),
            OwnInd_1 = xa_fncap_ind_join(
                al_nth(3, St0),
                xa_fncap_ind_join(
                    al_nth(1, Er),
                    xa_fncap_ind_join(
                        al_nth(0, Tr),
                        xa_fncap_ind_join(
                            al_nth(0, Pr),
                            case al_truthy(xa_fncap_has_unknown_ext_p(Prop0_1, Funs, Globs)) of
                                true -> true;
                                false -> nil
                            end
                        )
                    )
                )
            ),
            Caps0 = (xa_fncap_escbis_mask(al_nth(7, Tr), al_nth(0, Effctx), 0) bor (al_nth(0, Er) bor al_nth(0, St0))),
            AllPfns = xa_fncap_union_caps(
                al_nth(1, Tr),
                xa_fncap_union_caps(al_nth(1, Pr), xa_fncap_union_caps(al_nth(4, Er), al_nth(7, St0)))
            ),
            Hasu = (al_nth(10, St0) bor (al_nth(6, Er) bor (al_nth(3, Tr) bor al_nth(3, Pr)))),
            [
                Caps0,
                OwnInd_1,
                Prop0_1,
                AllEffesc,
                AllEscfns,
                al_nth(7, Er),
                AllPfns,
                al_nth(2, Pr),
                AllEscbis,
                Hasu,
                AllTargs
            ]
    end.

%% Collects every effect variable a raw type expression mentions, so an escaping effect-polymorphic value
%% is allowed exactly when the function's declared return type publishes that effect to its caller.
xa_fncap_rawt_evars(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> Ev = xa_eff_token_name(X),
                xa_fncap_rawt_evars(
                    Rem,
                    case is_list(Ev) of
                        true -> xa_fncap_add_cap(Ev, Acc);
                        false -> Acc
                    end
                );
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_fncap_rawt_evars([al_car(X) | al_cons(al_cdr(X), Rem)], Acc);
                    false -> xa_fncap_rawt_evars(Rem, Acc)
                end
            end
    end.

%% Early-out predicate testing whether a raw type expression tree contains any `!e` effect variable token.
xa_fncap_rawt_has_evar_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> case is_list(xa_eff_token_name(X)) of
                    true -> true;
                    false -> xa_fncap_rawt_has_evar_p(Rem)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_fncap_rawt_has_evar_p([al_car(X) | al_cons(al_cdr(X), Rem)]);
                    false -> xa_fncap_rawt_has_evar_p(Rem)
                end
            end
    end.

%% True when any element of a raw parameter type list is a compound list (only compound types can carry `(fn ... eff)`).
xa_fncap_rawps_has_pair_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Ps)) of
            true -> true;
            false -> xa_fncap_rawps_has_pair_p(al_cdr(Ps))
        end
    end.

%% Single pass over `stypes` keys indexing `" ?gfn:"` and `" ?fneffdecl:"` entries and detecting return-effect polymorphism.
xa_fncap_index_stypes(Ks, Stypes, Gfn, Fneff, Retp) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> [Gfn, Fneff, Retp];
        false ->
            K = al_car(Ks),
            N = al_len(K),
            case ((N >= 6) andalso al_truthy(string_eq_at(K, 0, " ?gfn:"))) of
                true -> Fn = al_sub(K, 6, N),
                G = maps:get(K, Stypes, nil),
                Nretp = case (al_truthy(Retp) orelse al_null(al_cdr(G))) of
                    true -> Retp;
                    false -> xa_fncap_rawt_has_evar_p([al_cdr(G)])
                end,
                xa_fncap_index_stypes(al_cdr(Ks), Stypes, al_put(Gfn, Fn, G), Fneff, Nretp);
                false -> case ((N >= 12) andalso al_truthy(string_eq_at(K, 0, " ?fneffdecl:"))) of
                    true -> xa_fncap_index_stypes(
                        al_cdr(Ks),
                        Stypes,
                        Gfn,
                        al_put(Fneff, al_sub(K, 12, N), maps:get(K, Stypes, nil)),
                        Retp
                    );
                    false -> xa_fncap_index_stypes(al_cdr(Ks), Stypes, Gfn, Fneff, Retp)
                end
            end
    end.

%% Precomputes effect-annotated parameter lists for every function in `gfn` that declares compound parameter types.
xa_fncap_build_epm(Ks, Gfn, Fneff, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Ks),
            Rawps = al_car(maps:get(Fn, Gfn, nil)),
            case al_truthy(xa_fncap_rawps_has_pair_p(Rawps)) of
                true ->
                    Eps = xa_fncap_eff_params_loop(
                        Rawps,
                        0,
                        case (Fneff =:= nil orelse Fneff =:= []) of
                            true -> nil;
                            false -> maps:get(Fn, Fneff, nil)
                        end,
                        nil
                    ),
                    xa_fncap_build_epm(
                        al_cdr(Ks),
                        Gfn,
                        Fneff,
                        case (Eps =:= nil orelse Eps =:= []) of
                            true -> Acc;
                            false -> al_put(Acc, Fn, Eps)
                        end
                    );
                false -> xa_fncap_build_epm(al_cdr(Ks), Gfn, Fneff, Acc)
            end
    end.

%% Builds compact lookup tables `#(gfn-idx fneff-idx eff-params-idx has-ret-evars-p upstr)` once per `xa-check-fn-caps-mod`.
xa_fncap_build_idx(Stypes, Upstr) ->
    case ((Stypes =:= nil orelse Stypes =:= []) orelse
        (al_null(xa_sb_has_p(" ?has_gen", Stypes)) andalso
            al_null(xa_sb_has_p(" ?has_fneffdecl", Stypes)))) of
        true -> al_vec([nil, nil, nil, nil, Upstr]);
        false ->
            Ir = xa_fncap_index_stypes(maps:keys(Stypes), Stypes, #{}, #{}, nil),
            Gfn0 = al_nth(0, Ir),
            Fneff0 = al_nth(1, Ir),
            Retp = al_nth(2, Ir),
            Gfn = case (al_len(Gfn0) =:= 0) of
                true -> nil;
                false -> Gfn0
            end,
            Fneff = case (al_len(Fneff0) =:= 0) of
                true -> nil;
                false -> Fneff0
            end,
            Epm0 = case (Gfn =:= nil orelse Gfn =:= []) of
                true -> nil;
                false -> xa_fncap_build_epm(maps:keys(Gfn), Gfn, Fneff, #{})
            end,
            Epm = case ((Epm0 =:= nil orelse Epm0 =:= []) orelse (al_len(Epm0) =:= 0)) of
                true -> nil;
                false -> Epm0
            end,
            al_vec([Gfn, Fneff, Epm, Retp, Upstr])
    end.

%% Scans one function into `(rec1 . has5-p)`, or `nil` for extern/bodyless declarations, using precomputed `fidx`.
xa_fncap_init_one(Fn, Fncaps, Funs, Globs, Stypes, Notc, Fidx) ->
    Frec = xa_sb_get_val(Fn, Funs),
    case ((Frec =:= nil orelse Frec =:= []) orelse al_null(al_nth(3, Frec))) of
        true -> nil;
        false ->
            Params = al_nth(2, Frec),
            Body = al_nth(3, Frec),
            Gfn = case (Fidx =:= nil orelse Fidx =:= []) of
                true -> nil;
                false -> al_at(Fidx, 0)
            end,
            Fneff = case (Fidx =:= nil orelse Fidx =:= []) of
                true -> nil;
                false -> al_at(Fidx, 1)
            end,
            Ghit = case (not (Fidx =:= nil orelse Fidx =:= [])) of
                true -> case (Gfn =:= nil orelse Gfn =:= []) of
                    true -> nil;
                    false -> maps:get(Fn, Gfn, nil)
                end;
                false -> case (Stypes =:= nil orelse Stypes =:= []) of
                    true -> nil;
                    false -> xa_sb_get_val((" ?gfn:" ++ Fn), Stypes)
                end
            end,
            Rawps = case (Ghit =:= nil orelse Ghit =:= []) of
                true -> nil;
                false -> al_car(Ghit)
            end,
            Bnd0 = xa_fncap_init_bnd(Params, Rawps, nil),
            Efdecl = case (not (Fidx =:= nil orelse Fidx =:= [])) of
                true -> case (Fneff =:= nil orelse Fneff =:= []) of
                    true -> nil;
                    false -> maps:get(Fn, Fneff, nil)
                end;
                false -> case ((Stypes =:= nil orelse Stypes =:= []) orelse al_null(xa_sb_has_p(" ?has_fneffdecl", Stypes))) of
                    true -> nil;
                    false -> xa_sb_get_val((" ?fneffdecl:" ++ Fn), Stypes)
                end
            end,
            Efset = case (Efdecl =:= nil orelse Efdecl =:= []) of
                true -> nil;
                false -> xa_str_list_to_avl(Efdecl, nil)
            end,
            Retefs = case ((Ghit =:= nil orelse Ghit =:= []) orelse
                al_null(al_cdr(Ghit)) orelse
                ((not (Fidx =:= nil orelse Fidx =:= [])) andalso al_null(al_at(Fidx, 3)))) of
                true -> nil;
                false -> xa_fncap_rawt_evars([al_cdr(Ghit)], nil)
            end,
            Effctx = [
                Stypes,
                Fn,
                Efset,
                Notc,
                Retefs,
                case (Ghit =:= nil orelse Ghit =:= []) of
                    true -> nil;
                    false -> al_cdr(Ghit)
                end,
                Fidx
            ],
            Rec = xa_fncap_scan_exprs(Body, Bnd0, Funs, Globs, Effctx),
            Chit = xa_sb_get(Fn, Fncaps),
            Cspec = case ((Chit =:= nil orelse Chit =:= []) orelse al_null(al_cdr(Chit))) of
                true -> nil;
                false -> al_cdr(Chit)
            end,
            Dcaps = case (Cspec =:= nil orelse Cspec =:= []) of
                true -> nil;
                false -> al_car(Cspec)
            end,
            Rec1 = case al_truthy(xa_str_in_list_p("dyn", Dcaps)) of
                true ->
                    C1 = (256 bor al_nth(0, Rec)),
                    [
                        C1,
                        al_nth(1, Rec),
                        al_nth(2, Rec),
                        al_nth(3, Rec),
                        al_nth(4, Rec),
                        al_nth(5, Rec),
                        al_nth(6, Rec),
                        al_nth(7, Rec),
                        al_nth(8, Rec),
                        al_nth(9, Rec),
                        al_nth(10, Rec)
                    ];
                false -> Rec
            end,
            al_cons(Rec1, (not al_null(al_cdr(al_cdr(al_cdr(al_cdr(Frec)))))))
    end.

%% True when a scanned function summary may need post-typecheck let/lambda annotation stripping.
xa_fncap_rec_needs_la_p(Rec1, Has5) ->
    case Has5 of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((not ((al_nth(9, Rec1) band 10) =:= 0)) orelse
                (not al_null(al_nth(5, Rec1))) orelse
                (not al_null(al_nth(7, Rec1))) orelse
                (not al_null(al_nth(10, Rec1))))
    end.

%% Sequential capability-summary scanner over `names`, collecting `tbl`, `depnames`, `hasu`, and per-feature function sets.
xa_fncap_init_info_seq(Names, Fncaps, Funs, Globs, Stypes, Notc, Fidx, Tbl, Depnames, Hasu, Uqfns, Lafns, Sqfns) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> [Tbl, lists:reverse(Depnames), Hasu, Uqfns, lists:reverse(Lafns), lists:reverse(Sqfns)];
        false ->
            Fn = al_car(Names),
            R = xa_fncap_init_one(Fn, Fncaps, Funs, Globs, Stypes, Notc, Fidx),
            case (R =:= nil orelse R =:= []) of
                true ->
                    xa_fncap_init_info_seq(
                        al_cdr(Names),
                        Fncaps,
                        Funs,
                        Globs,
                        Stypes,
                        Notc,
                        Fidx,
                        Tbl,
                        Depnames,
                        Hasu,
                        Uqfns,
                        Lafns,
                        Sqfns
                    );
                false ->
                    Rec1 = al_car(R),
                    Has5 = al_cdr(R),
                    H = al_nth(9, Rec1),
                    Ndep = case (al_null(al_nth(2, Rec1)) andalso al_null(al_nth(10, Rec1))) of
                        true -> Depnames;
                        false -> al_cons(Fn, Depnames)
                    end,
                    Nuq = case al_truthy(xa_fncap_rec_needs_uq_p(Rec1, Fidx)) of
                        true -> al_put(Uqfns, Fn, true);
                        false -> Uqfns
                    end,
                    Nla = case al_truthy(xa_fncap_rec_needs_la_p(Rec1, Has5)) of
                        true -> al_cons(Fn, Lafns);
                        false -> Lafns
                    end,
                    Nsq = case ((H band 4) =:= 0) of
                        true -> Sqfns;
                        false -> al_cons(Fn, Sqfns)
                    end,
                    xa_fncap_init_info_seq(
                        al_cdr(Names),
                        Fncaps,
                        Funs,
                        Globs,
                        Stypes,
                        Notc,
                        Fidx,
                        xa_sb_put(Fn, Rec1, Tbl),
                        Ndep,
                        (Hasu bor H),
                        Nuq,
                        Nla,
                        Nsq
                    )
            end
    end.

%% Worker loop scanning one slice of function names into IPC-safe `(fn rec1 has5)` or `('deep . fn)` entries.
xa_fncap_init_chunk_loop(Names, Fncaps, Funs, Globs, Stypes, Notc, Fidx, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Names),
            R = xa_fncap_init_one(Fn, Fncaps, Funs, Globs, Stypes, Notc, Fidx),
            case (R =:= nil orelse R =:= []) of
                true -> xa_fncap_init_chunk_loop(al_cdr(Names), Fncaps, Funs, Globs, Stypes, Notc, Fidx, Acc);
                false ->
                    Rec1 = al_car(R),
                    Has5 = al_cdr(R),
                    xa_fncap_init_chunk_loop(
                        al_cdr(Names),
                        Fncaps,
                        Funs,
                        Globs,
                        Stypes,
                        Notc,
                        Fidx,
                        al_cons(case al_truthy(xa_ast_exceeds_depth_p(Rec1, 200)) of
                            true -> al_cons(deep, Fn);
                            false -> [Fn, Rec1, Has5]
                        end, Acc)
                    )
            end
    end.

%% `pmap-vec` worker entry scanning one slice of functions for `xa-fncap-init-info-par`.
xa_fncap_init_chunk_worker(Task) ->
    xa_fncap_init_chunk_loop(
        al_at(Task, 0),
        al_at(Task, 1),
        al_at(Task, 2),
        al_at(Task, 3),
        al_at(Task, 4),
        al_at(Task, 5),
        al_at(Task, 6),
        nil
    ).

%% Builds the vector of chunk tasks for parallel `xa-fncap-init-info-par`.
xa_fncap_mk_init_tasks(Chunks, Fncaps, Funs, Globs, Stypes, Notc, Fidx, Acc) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_fncap_mk_init_tasks(
                al_cdr(Chunks),
                Fncaps,
                Funs,
                Globs,
                Stypes,
                Notc,
                Fidx,
                al_cons(al_vec([al_car(Chunks), Fncaps, Funs, Globs, Stypes, Notc, Fidx]), Acc)
            )
    end.

%% Merges one chunk's `(fn rec1 has5)` / `('deep . fn)` records into the capability summary tables in exact order.
xa_fncap_merge_init_items(Items, Tbl, Depnames, Hasu, Uqfns, Lafns, Sqfns, Fncaps, Funs, Globs, Stypes, Notc, Fidx) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> [Tbl, Depnames, Hasu, Uqfns, Lafns, Sqfns];
        false ->
            It = al_car(Items),
            case (al_car(It) =:= deep) of
                true ->
                    Fn = al_cdr(It),
                    R = xa_fncap_init_one(Fn, Fncaps, Funs, Globs, Stypes, Notc, Fidx),
                    Rec1 = al_car(R),
                    Has5 = al_cdr(R),
                    H = al_nth(9, Rec1),
                    Ndep = case (al_null(al_nth(2, Rec1)) andalso al_null(al_nth(10, Rec1))) of
                        true -> Depnames;
                        false -> al_cons(Fn, Depnames)
                    end,
                    Nuq = case al_truthy(xa_fncap_rec_needs_uq_p(Rec1, Fidx)) of
                        true -> al_put(Uqfns, Fn, true);
                        false -> Uqfns
                    end,
                    Nla = case al_truthy(xa_fncap_rec_needs_la_p(Rec1, Has5)) of
                        true -> al_cons(Fn, Lafns);
                        false -> Lafns
                    end,
                    Nsq = case ((H band 4) =:= 0) of
                        true -> Sqfns;
                        false -> al_cons(Fn, Sqfns)
                    end,
                    xa_fncap_merge_init_items(
                        al_cdr(Items),
                        xa_sb_put(Fn, Rec1, Tbl),
                        Ndep,
                        (Hasu bor H),
                        Nuq,
                        Nla,
                        Nsq,
                        Fncaps,
                        Funs,
                        Globs,
                        Stypes,
                        Notc,
                        Fidx
                    );
                false ->
                    Fn_1 = al_nth(0, It),
                    Rec1_1 = al_nth(1, It),
                    Has5_1 = al_nth(2, It),
                    H_1 = al_nth(9, Rec1_1),
                    Ndep_1 = case (al_null(al_nth(2, Rec1_1)) andalso al_null(al_nth(10, Rec1_1))) of
                        true -> Depnames;
                        false -> al_cons(Fn_1, Depnames)
                    end,
                    Nuq_1 = case al_truthy(xa_fncap_rec_needs_uq_p(Rec1_1, Fidx)) of
                        true -> al_put(Uqfns, Fn_1, true);
                        false -> Uqfns
                    end,
                    Nla_1 = case al_truthy(xa_fncap_rec_needs_la_p(Rec1_1, Has5_1)) of
                        true -> al_cons(Fn_1, Lafns);
                        false -> Lafns
                    end,
                    Nsq_1 = case ((H_1 band 4) =:= 0) of
                        true -> Sqfns;
                        false -> al_cons(Fn_1, Sqfns)
                    end,
                    xa_fncap_merge_init_items(
                        al_cdr(Items),
                        xa_sb_put(Fn_1, Rec1_1, Tbl),
                        Ndep_1,
                        (Hasu bor H_1),
                        Nuq_1,
                        Nla_1,
                        Nsq_1,
                        Fncaps,
                        Funs,
                        Globs,
                        Stypes,
                        Notc,
                        Fidx
                    )
            end
    end.

%% Merges all parallel chunk vectors from `xa-fncap-init-info-par` in exact chunk order.
xa_fncap_merge_init_vec(ResVec, Idx, N, Tbl, Depnames, Hasu, Uqfns, Lafns, Sqfns, Fncaps, Funs, Globs, Stypes, Notc, Fidx) ->
    case (Idx >= N) of
        true -> [Tbl, lists:reverse(Depnames), Hasu, Uqfns, lists:reverse(Lafns), lists:reverse(Sqfns)];
        false ->
            M = xa_fncap_merge_init_items(
                al_at(ResVec, Idx),
                Tbl,
                Depnames,
                Hasu,
                Uqfns,
                Lafns,
                Sqfns,
                Fncaps,
                Funs,
                Globs,
                Stypes,
                Notc,
                Fidx
            ),
            xa_fncap_merge_init_vec(
                ResVec,
                al_wrap((Idx + 1)),
                N,
                al_nth(0, M),
                al_nth(1, M),
                al_nth(2, M),
                al_nth(3, M),
                al_nth(4, M),
                al_nth(5, M),
                Fncaps,
                Funs,
                Globs,
                Stypes,
                Notc,
                Fidx
            )
    end.

%% Scans all module functions to build initial capability records using precomputed `fidx`, parallelizing via
%% `pmap-vec` only for large non-sandbox modules (>=1024 defs) so small/medium compiles stay single-threaded with no extra GC.
xa_fncap_init_info_par(Names, Fncaps, Funs, Globs, Stypes, Notc, Fidx, Sb) ->
    N = xa_list_len(Names),
    case ((Sb =:= nil orelse Sb =:= []) andalso (N >= 1024)) of
        true ->
            Nw = 8,
            Chunks = xa_o2_split_names_loop(Names, Nw, al_wrap(al_div(N, Nw)), al_mod(N, Nw), nil),
            Tasks = xa_fncap_mk_init_tasks(Chunks, Fncaps, Funs, Globs, Stypes, Notc, Fidx, nil),
            Rv = pmap_vec(fun xa_fncap_init_chunk_worker/1, Tasks),
            xa_fncap_merge_init_vec(
                Rv,
                0,
                al_len(Rv),
                #{},
                nil,
                0,
                #{},
                nil,
                nil,
                Fncaps,
                Funs,
                Globs,
                Stypes,
                Notc,
                Fidx
            );
        false -> xa_fncap_init_info_seq(Names, Fncaps, Funs, Globs, Stypes, Notc, Fidx, #{}, nil, 0, #{}, nil, nil)
    end.

%% Scans all module functions to build initial capability records (adding bit 256 for `!dyn`, seeding effect-annotated
%% params in `bnd0`) and tracks uniqueness/typed-binder usage.
xa_fncap_init_info(Names, Fncaps, Funs, Globs, Stypes, Tbl, Depnames, Hasu, Notc) ->
    Fidx = xa_fncap_build_idx(Stypes, nil),
    R = xa_fncap_init_info_seq(
        Names,
        Fncaps,
        Funs,
        Globs,
        Stypes,
        Notc,
        Fidx,
        case (Tbl =:= nil orelse Tbl =:= []) of
            true -> #{};
            false -> Tbl
        end,
        Depnames,
        Hasu,
        #{},
        nil,
        nil
    ),
    [al_nth(0, R), al_nth(1, R), al_nth(2, R)].

%% Bitwise-ORs inferred capability masks from all direct and external `.xao2` dependencies into `mask`.
xa_fncap_merge_deps(Deps, Info, Globs, Mask) ->
    case (Deps =:= nil orelse Deps =:= []) of
        true -> Mask;
        false ->
            D = al_car(Deps),
            Irec = xa_sb_get_val(D, Info),
            case (not (Irec =:= nil orelse Irec =:= [])) of
                true -> xa_fncap_merge_deps(al_cdr(Deps), Info, Globs, (al_nth(0, Irec) bor Mask));
                false ->
                    Xhit = xa_fncap_ext_lookup(D, Globs),
                    case (Xhit =:= nil orelse Xhit =:= []) of
                        true -> xa_fncap_merge_deps(al_cdr(Deps), Info, Globs, Mask);
                        false -> xa_fncap_merge_deps(al_cdr(Deps), Info, Globs, (al_cdr(Xhit) bor Mask))
                    end
            end
    end.

%% Explicit-worklist helper computing the transitive capability bitmask of analyzed typed-effect arguments.
xa_fncap_targ_mask_work(Stk, Info, Globs, Stypes, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Ta = al_car(Stk),
            Rem = al_cdr(Stk),
            Kind = al_nth(3, Ta),
            Aval = al_nth(4, Ta),
            case (Kind =:= fn) of
                true -> xa_fncap_targ_mask_work(Rem, Info, Globs, Stypes, (Acc bor xa_fncap_fn_mask(Aval, Info, Globs)));
                false -> case (Kind =:= bi) of
                    true -> xa_fncap_targ_mask_work(Rem, Info, Globs, Stypes, (Acc bor al_cdr(Aval)));
                    false -> case (Kind =:= peff) of
                        true -> xa_fncap_targ_mask_work(Rem, Info, Globs, Stypes, (Acc bor al_nth(1, Aval)));
                        false -> case (Kind =:= lamrec) of
                            true -> M1 = xa_fncap_merge_deps(al_nth(3, Aval), Info, Globs, al_nth(0, Aval)),
                            M2 = xa_fncap_merge_deps(xa_trdyn_drop_thunks(al_nth(4, Aval), nil), Info, Globs, M1),
                            Nrem = xa_append_fast(al_nth(9, Aval), Rem),
                            xa_fncap_targ_mask_work(Nrem, Info, Globs, Stypes, (Acc bor M2));
                            false -> xa_fncap_targ_mask_work(Rem, Info, Globs, Stypes, Acc)
                        end
                    end
                end
            end
    end.

%% Explicit-worklist predicate testing whether any typed-effect arg (including those nested in analyzed lambda
%% arguments) passes an unchecked dynamic value (`'dyn`).
xa_fncap_targs_has_dyn_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Ta = al_car(Stk),
            Kind = al_nth(3, Ta),
            case (Kind =:= dyn) of
                true -> true;
                false -> case (Kind =:= lamrec) of
                    true -> xa_fncap_targs_has_dyn_p(xa_append_fast(al_nth(9, al_nth(4, Ta)), al_cdr(Stk)));
                    false -> xa_fncap_targs_has_dyn_p(al_cdr(Stk))
                end
            end
    end.

%% Explicit-worklist predicate testing whether any typed-effect arg invokes a polymorphic effect var, effect-poly fn, or dynamic call (`ind`).
xa_fncap_targs_has_poly_or_ind_p(Stk, Funs, Info, Globs, Stypes) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Ta = al_car(Stk),
            Rem = al_cdr(Stk),
            Kind = al_nth(3, Ta),
            Aval = al_nth(4, Ta),
            case (Kind =:= dyn) of
                true -> true;
                false -> case ((Kind =:= peff) andalso (not al_null(al_nth(2, Aval)))) of
                    true -> true;
                    false -> case (Kind =:= fn) of
                        true -> Irec = xa_sb_get_val(Aval, Info),
                        case (((not (Stypes =:= nil orelse Stypes =:= [])) andalso
                                (not al_null(xa_sb_get_val((" ?fneffdecl:" ++ Aval), Stypes)))) orelse
                            al_truthy(xa_fncap_unknown_ext_p(Aval, Funs, Info, Globs)) orelse
                            ((not (Irec =:= nil orelse Irec =:= [])) andalso al_truthy(al_nth(1, Irec)))) of
                            true -> true;
                            false -> xa_fncap_targs_has_poly_or_ind_p(Rem, Funs, Info, Globs, Stypes)
                        end;
                        false -> case (Kind =:= lamrec) of
                            true -> case (al_truthy(al_nth(1, Aval)) orelse (not al_null(al_nth(10, Aval)))) of
                                true -> true;
                                false -> xa_fncap_targs_has_poly_or_ind_p(xa_append_fast(al_nth(9, Aval), Rem), Funs, Info, Globs, Stypes)
                            end;
                            false -> xa_fncap_targs_has_poly_or_ind_p(Rem, Funs, Info, Globs, Stypes)
                        end
                    end
                end
            end
    end.

%% Propagates polymorphic call-site argument capability masks into the caller's bitmask when `callee` declares `!e` or `!dyn`.
xa_fncap_merge_targs(Targs, Fncaps, Info, Globs, Stypes, Mask) ->
    case (Targs =:= nil orelse Targs =:= []) of
        true -> Mask;
        false ->
            Ta = al_car(Targs),
            Callee = al_nth(0, Ta),
            Eevars = al_nth(2, Ta),
            Cdecl = case ((Eevars =:= nil orelse Eevars =:= []) orelse (Stypes =:= nil orelse Stypes =:= [])) of
                true -> nil;
                false -> xa_sb_get_val((" ?fneffdecl:" ++ Callee), Stypes)
            end,
            Prop = case xa_fncap_any_in_list_p(Eevars, Cdecl) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not (Eevars =:= nil orelse Eevars =:= [])) of
                        true ->
                            xa_fncap_fn_hasdyn_p(Callee, Fncaps, Info, Globs);
                        false -> nil
                    end
            end,
            case al_truthy(Prop) of
                true ->
                    Am = xa_fncap_targ_mask_work([Ta], Info, Globs, Stypes, 0),
                    xa_fncap_merge_targs(al_cdr(Targs), Fncaps, Info, Globs, Stypes, (Mask bor Am));
                false -> xa_fncap_merge_targs(al_cdr(Targs), Fncaps, Info, Globs, Stypes, Mask)
            end
    end.

%% Enforces monomorphic and polymorphic capability bounds on all typed-effect call-site arguments in `targs`.
xa_fncap_check_targs_loop(Fn, EffdeclSet, Targs, Funs, Fncaps, Info, Globs, Stypes) ->
    case (Targs =:= nil orelse Targs =:= []) of
        true -> true;
        false ->
            Ta = al_car(Targs),
            Callee = al_nth(0, Ta),
            Emask = al_nth(1, Ta),
            Eevars = al_nth(2, Ta),
            Kind = al_nth(3, Ta),
            Aval = al_nth(4, Ta),
            Amask = xa_fncap_targ_mask_work([Ta], Info, Globs, Stypes, 0),
            case (Eevars =:= nil orelse Eevars =:= []) of
                true -> case (not ((Amask band Emask) =:= Amask)) of
                    true -> error(("Capability error in " ++ (Fn ++ (": argument to " ++ (Callee ++ (" has effect " ++ (xa_fncap_fmt_mask(Amask) ++ (" exceeding expected " ++ xa_fncap_fmt_mask(Emask)))))))));
                    false -> case al_truthy(xa_fncap_targs_has_poly_or_ind_p([Ta], Funs, Info, Globs, Stypes)) of
                        true -> error(("Capability error in " ++ (Fn ++ (": polymorphic or dynamic effect argument to " ++ (Callee ++ (" exceeds expected " ++ xa_fncap_fmt_mask(Emask)))))));
                        false -> xa_fncap_check_targs_loop(Fn, EffdeclSet, al_cdr(Targs), Funs, Fncaps, Info, Globs, Stypes)
                    end
                end;
                false -> Cdecl = case (Stypes =:= nil orelse Stypes =:= []) of
                    true -> nil;
                    false -> xa_sb_get_val((" ?fneffdecl:" ++ Callee), Stypes)
                end,
                Prop = case xa_fncap_any_in_list_p(Eevars, Cdecl) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_fncap_fn_hasdyn_p(Callee, Fncaps, Info, Globs)
                end,
                _Evok = case ((Kind =:= peff) andalso al_truthy(Prop)) of
                    true -> xa_fncap_chk_evars_decl(al_nth(2, Aval), EffdeclSet, Fn, ("call to " ++ Callee));
                    false -> case ((Kind =:= lamrec) andalso al_truthy(Prop) andalso (not al_null(al_nth(10, Aval)))) of
                        true -> xa_fncap_chk_evars_decl(al_nth(10, Aval), EffdeclSet, Fn, ("call to " ++ Callee));
                        false -> true
                    end
                end,
                xa_fncap_check_targs_loop(Fn, EffdeclSet, al_cdr(Targs), Funs, Fncaps, Info, Globs, Stypes)
            end
    end.

%% Tests whether any typed-effect call-site argument passes an effectful callable into a `!dyn` callee (escaping effects).
xa_fncap_targs_dyn_ee_p(Targs, Funs, Fncaps, Info, Globs, Stypes) ->
    case (Targs =:= nil orelse Targs =:= []) of
        true -> nil;
        false ->
            Ta = al_car(Targs),
            Callee = al_nth(0, Ta),
            Eevars = al_nth(2, Ta),
            case ((not (Eevars =:= nil orelse Eevars =:= [])) andalso
                al_truthy(xa_fncap_fn_hasdyn_p(Callee, Fncaps, Info, Globs)) andalso
                ((not (xa_fncap_targ_mask_work([Ta], Info, Globs, Stypes, 0) =:= 0)) orelse
                    al_truthy(xa_fncap_targs_has_poly_or_unk_p([Ta], Funs, Info, Globs)))) of
                true -> true;
                false -> xa_fncap_targs_dyn_ee_p(al_cdr(Targs), Funs, Fncaps, Info, Globs, Stypes)
            end
    end.

%% Tests whether any typed-effect call-site argument admitted an EFFECTFUL (or effect-unknown) callable where it
%% becomes a first-class value the callee hands back: a container expanded at an effect-checked parameter, or a
%% parameter whose effect variable the callee publishes in its declared return type, so the callable may come
%% back out through the return value (a generated constructor such as `make-Router` or `HBox` always does, and
%% so does `(def (wrap !e) ((f (fn (i64) i64 !e))) -> (fn (i64) i64 !e) !e f)`). Either way the closure can reach
%% an `any`-typed or otherwise untyped slot, where an unaccounted dynamic call invokes it with no effect charged.
%% Marking the module `has-ee` forces every such unaccounted dynamic call to declare `!dyn` (and every parallel
%% worker to stay free of dynamic calls), while an effect-tracked one stays legal. `encl` names the function whose
%% arguments `targs` are (nil at top level): a merely polymorphic argument it re-publishes is left to its callers.
xa_fncap_targs_cont_ee_p(Targs, Encl, Funs, Info, Globs, Stypes) ->
    case (Targs =:= nil orelse Targs =:= []) of
        true -> nil;
        false ->
            Ta = al_car(Targs),
            Cont = (not al_null(xa_nth_safe(5, Ta))),
            case ((al_truthy(Cont) orelse
                    al_truthy(xa_fncap_ret_pubs_evars_p(al_nth(0, Ta), al_nth(2, Ta), Stypes))) andalso
                ((not (xa_fncap_targ_mask_work([Ta], Info, Globs, Stypes, 0) =:= 0)) orelse
                    (al_truthy(xa_fncap_targs_has_poly_or_unk_p([Ta], Funs, Info, Globs)) andalso
                        (al_truthy(Cont) orelse al_null(xa_fncap_targ_repub_p(Ta, Encl, Funs, Info, Globs, Stypes)))))) of
                true -> true;
                false -> xa_fncap_targs_cont_ee_p(al_cdr(Targs), Encl, Funs, Info, Globs, Stypes)
            end
    end.

%% True when a polymorphic typed-effect argument `ta` carries only effect variables (a parameter's own `!e`, or
%% those a lambda calls through) that the enclosing function `encl` publishes in its declared return type, as
%% `(acr-child-spec id start)` does passing `start` on to `make-ChildSpec`. The callable then leaves `encl` only
%% with a value whose type names those variables, so every caller instantiating them with an effectful callable
%% is itself marked by `xa-fncap-targs-cont-ee-p`, the same rule that lets `encl` return such a value at all.
xa_fncap_targ_repub_p(Ta, Encl, Funs, Info, Globs, Stypes) ->
    Kind = al_nth(3, Ta),
    Aval = al_nth(4, Ta),
    Evs = case (Kind =:= peff) of
        true -> al_nth(2, Aval);
        false -> case ((Kind =:= lamrec) andalso
            al_null(xa_fncap_targs_has_poly_or_unk_p(al_nth(9, Aval), Funs, Info, Globs))) of
            true -> al_nth(10, Aval);
            false -> nil
        end
    end,
    Ghit = case ((Encl =:= nil orelse Encl =:= []) orelse (Stypes =:= nil orelse Stypes =:= [])) of
        true -> nil;
        false -> xa_sb_get_val((" ?gfn:" ++ Encl), Stypes)
    end,
    ((not (Evs =:= nil orelse Evs =:= [])) andalso
        (not (Ghit =:= nil orelse Ghit =:= [])) andalso
        al_null(xa_gtyp_evars_minus(Evs, xa_fncap_rawt_evars([al_cdr(Ghit)], nil), nil))).

%% True when `callee`'s declared return type mentions one of the effect variables `evs` that a typed-effect
%% parameter of it carries, so a callable passed at that parameter may be returned or built into the result.
xa_fncap_ret_pubs_evars_p(Callee, Evs, Stypes) ->
    case ((Evs =:= nil orelse Evs =:= []) orelse (Stypes =:= nil orelse Stypes =:= [])) of
        true -> nil;
        false ->
            Ghit = xa_sb_get_val((" ?gfn:" ++ Callee), Stypes),
            case (not (Ghit =:= nil orelse Ghit =:= [])) of
                true ->
                    xa_fncap_any_in_list_p(Evs, xa_fncap_rawt_evars([al_cdr(Ghit)], nil));
                false -> nil
            end
    end.

%% Module-wide `xa-fncap-targs-cont-ee-p` sweep across every analyzed function record.
xa_fncap_any_cont_ee_p(Names, Funs, Info, Globs, Stypes) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false ->
            Rec = xa_sb_get_val(al_car(Names), Info),
            case ((not (Rec =:= nil orelse Rec =:= [])) andalso
                al_truthy(xa_fncap_targs_cont_ee_p(al_nth(10, Rec), al_car(Names), Funs, Info, Globs, Stypes))) of
                true -> true;
                false -> xa_fncap_any_cont_ee_p(al_cdr(Names), Funs, Info, Globs, Stypes)
            end
    end.

%% Runs one inter-procedural capability propagation sweep across functions with dependencies or polymorphic effect calls.
xa_fncap_fp_step(Names, Fncaps, Info, Globs, Stypes, Changed) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Changed, Info);
        false ->
            Fn = al_car(Names),
            Rec = xa_sb_get_val(Fn, Info),
            case (Rec =:= nil orelse Rec =:= []) of
                true -> xa_fncap_fp_step(al_cdr(Names), Fncaps, Info, Globs, Stypes, Changed);
                false ->
                    Ocaps = al_nth(0, Rec),
                    Ncaps0 = xa_fncap_merge_deps(al_nth(2, Rec), Info, Globs, Ocaps),
                    Ncaps = xa_fncap_merge_targs(al_nth(10, Rec), Fncaps, Info, Globs, Stypes, Ncaps0),
                    case (not (Ncaps =:= Ocaps)) of
                        true ->
                            Nrec = [
                                Ncaps,
                                al_nth(1, Rec),
                                al_nth(2, Rec),
                                al_nth(3, Rec),
                                al_nth(4, Rec),
                                al_nth(5, Rec),
                                al_nth(6, Rec),
                                al_nth(7, Rec),
                                al_nth(8, Rec),
                                al_nth(9, Rec),
                                al_nth(10, Rec)
                            ],
                            xa_fncap_fp_step(al_cdr(Names), Fncaps, xa_sb_put(Fn, Nrec, Info), Globs, Stypes, true);
                        false -> xa_fncap_fp_step(al_cdr(Names), Fncaps, Info, Globs, Stypes, Changed)
                    end
            end
    end.

%% Iterates `xa-fncap-fp-step` to a least fixpoint computing transitive capability masks across the call graph.
xa_fncap_fp_loop(Names, Fncaps, Info, Globs, Stypes) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Info;
        false ->
            St = xa_fncap_fp_step(Names, Fncaps, Info, Globs, Stypes, nil),
            case al_truthy(al_car(St)) of
                true -> xa_fncap_fp_loop(Names, Fncaps, al_cdr(St), Globs, Stypes);
                false -> al_cdr(St)
            end
    end.

%% Verifies every capability declared on a function (other than `!dyn`) is permitted by the module's `--caps` allowlist.
xa_fncap_chk_decl_allowed(Fn, Dcaps, Allowed) ->
    case (Dcaps =:= nil orelse Dcaps =:= []) of
        true -> true;
        false ->
            Dc = al_car(Dcaps),
            case ((Dc =:= "dyn") orelse al_truthy(xa_cap_allowed_p(Dc, Allowed))) of
                true -> xa_fncap_chk_decl_allowed(Fn, al_cdr(Dcaps), Allowed);
                false -> error(("Capability error in " ++ (Fn ++ (": declared !" ++ (Dc ++ " not allowed by module --caps")))))
            end
    end.

%% Verifies every transitively required capability is declared on the function (enforcing pure-by-default semantics).
xa_fncap_chk_inf_caps(Fn, Icaps, Deffcaps, Hasdecl, Rawstr) ->
    case (Icaps =:= nil orelse Icaps =:= []) of
        true -> true;
        false ->
            Ic = al_car(Icaps),
            case al_truthy(xa_cap_allowed_p(Ic, Deffcaps)) of
                true -> xa_fncap_chk_inf_caps(Fn, al_cdr(Icaps), Deffcaps, Hasdecl, Rawstr);
                false -> case al_truthy(Hasdecl) of
                    true -> error(("Capability error in " ++ (Fn ++ (": requires !" ++ (Ic ++ (" not in " ++ Rawstr))))));
                    false -> error(("Capability error in " ++ (Fn ++ (": requires !" ++ (Ic ++ (" (functions are pure by default; annotate !" ++ (Ic ++ " if intended)")))))))
                end
            end
    end.

%% Looks up a function's transitive capability bitmask from local `info` or external `.xao2` `globs`.
xa_fncap_fn_mask(Nm, Info, Globs) ->
    Irec = xa_sb_get_val(Nm, Info),
    case (not (Irec =:= nil orelse Irec =:= [])) of
        true -> al_nth(0, Irec);
        false ->
            Xhit = xa_fncap_ext_lookup(Nm, Globs),
            case (Xhit =:= nil orelse Xhit =:= []) of
                true -> 0;
                false -> al_cdr(Xhit)
            end
    end.

%% Checks whether a function is an external declaration with no `.xao2` capability summary (treated as
%% potentially effectful).
xa_fncap_unknown_ext_p(Nm, Funs, Info, Globs) ->
    case al_null(xa_sb_has_p(Nm, Info)) of
        true ->
            case al_null(xa_fncap_ext_lookup(Nm, Globs)) of
                true ->
                    begin
                        Frec = xa_sb_get_val(Nm, Funs),
                        ((not (Frec =:= nil orelse Frec =:= [])) andalso al_null(al_nth(3, Frec)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tests whether a local or external function carries the `!dyn` dynamic-effect permission.
xa_fncap_fn_hasdyn_p(Nm, Fncaps, Info, Globs) ->
    Irec = xa_sb_get_val(Nm, Info),
    case (not (Irec =:= nil orelse Irec =:= [])) of
        true ->
            case (not ((al_nth(0, Irec) band 256) =:= 0)) of
                true -> true;
                false ->
                    Chit = xa_sb_get(Nm, Fncaps),
                    case ((Chit =:= nil orelse Chit =:= []) orelse al_null(al_cdr(Chit))) of
                        true -> nil;
                        false -> al_car(xa_fncap_split_dyn(al_car(al_cdr(Chit)), nil, nil))
                    end
            end;
        false ->
            Xhit = xa_fncap_ext_lookup(Nm, Globs),
            case (Xhit =:= nil orelse Xhit =:= []) of
                true -> nil;
                false -> (not ((al_cdr(Xhit) band 256) =:= 0))
            end
    end.

%% Enforces that every user function passed as a parallel worker
%% (`pmap`/`pmap-vec`/`pfold`/`par-let`/`future`) is strictly pure.
xa_fncap_check_pmapfns(Fn, Pmapfns, Funs, Info, Globs) ->
    case (Pmapfns =:= nil orelse Pmapfns =:= []) of
        true -> true;
        false ->
            Pfn = al_car(Pmapfns),
            case ((not (xa_fncap_fn_mask(Pfn, Info, Globs) =:= 0)) orelse
                al_truthy(xa_fncap_unknown_ext_p(Pfn, Funs, Info, Globs))) of
                true -> error(("Capability error in " ++ (Fn ++ (": pmap target " ++ (Pfn ++ " must be pure")))));
                false -> xa_fncap_check_pmapfns(Fn, al_cdr(Pmapfns), Funs, Info, Globs)
            end
    end.

%% Tests whether any dependency of a lambda is effectful, unknown-extern, or (when `chk-dyn`) carries `!dyn`.
xa_fncap_any_dep_eff_p(Deps, Funs, Info, Globs, ChkDyn, Fncaps) ->
    case (Deps =:= nil orelse Deps =:= []) of
        true -> nil;
        false ->
            D = al_car(Deps),
            case ((not (xa_fncap_fn_mask(D, Info, Globs) =:= 0)) orelse
                al_truthy(xa_fncap_unknown_ext_p(D, Funs, Info, Globs)) orelse
                (al_truthy(ChkDyn) andalso al_truthy(xa_fncap_fn_hasdyn_p(D, Fncaps, Info, Globs)))) of
                true -> true;
                false -> xa_fncap_any_dep_eff_p(al_cdr(Deps), Funs, Info, Globs, ChkDyn, Fncaps)
            end
    end.

%% Explicit-worklist predicate testing whether any typed-effect arg inside an escaping or worker lambda
%% invokes a polymorphic effect var or passes an unknown external function (excluding plain `'dyn` indirection,
%% which already sets `ind` and is enforced by pass 2 and `xa-fncap-check-pmap-ind`).
xa_fncap_targs_has_poly_or_unk_p(Stk, Funs, Info, Globs) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Ta = al_car(Stk),
            Rem = al_cdr(Stk),
            Kind = al_nth(3, Ta),
            Aval = al_nth(4, Ta),
            case ((Kind =:= peff) andalso (not al_null(al_nth(2, Aval)))) of
                true -> true;
                false -> case ((Kind =:= fn) andalso al_truthy(xa_fncap_unknown_ext_p(Aval, Funs, Info, Globs))) of
                    true -> true;
                    false -> case (Kind =:= lamrec) of
                        true -> case (not al_null(al_nth(10, Aval))) of
                            true -> true;
                            false -> xa_fncap_targs_has_poly_or_unk_p(xa_append_fast(al_nth(9, Aval), Rem), Funs, Info, Globs)
                        end;
                        false -> xa_fncap_targs_has_poly_or_unk_p(Rem, Funs, Info, Globs)
                    end
                end
            end
    end.

%% Decides whether a lambda record can perform or escape any side effect (directly or via callees,
%% polymorphic effect vars, nested typed-effect calls, or nested escapes). A dyn pack's thunks do not make the
%% lambda effectful (packing is a pure allocation), though an effectful one still marks the module's escape flag
%% in `xa-fncap-check-elams`.
xa_fncap_lam_eff_p(Lam, Funs, Info, Globs, Fncaps, Stypes) ->
    case (not (al_nth(0, Lam) =:= 0)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_nth(2, Lam) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not al_null(al_nth(7, Lam))) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (not al_null(xa_nth_safe(10, Lam))) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (not (xa_fncap_targ_mask_work(al_nth(9, Lam), Info, Globs, Stypes, 0) =:= 0)) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xa_fncap_targs_has_poly_or_unk_p(al_nth(9, Lam), Funs, Info, Globs) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case xa_fncap_any_dep_eff_p(al_nth(3, Lam), Funs, Info, Globs, true, Fncaps) of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case xa_fncap_any_dep_eff_p(xa_trdyn_drop_thunks(al_nth(4, Lam), nil), Funs, Info, Globs, true, Fncaps) of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    xa_fncap_any_dep_eff_p(al_nth(5, Lam), Funs, Info, Globs, true, Fncaps)
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Enforces that every inline parallel-worker lambda is strictly pure.
xa_fncap_check_pelams(Fn, Pelams, Funs, Info, Globs, Fncaps, Stypes) ->
    case (Pelams =:= nil orelse Pelams =:= []) of
        true -> true;
        false -> case al_truthy(xa_fncap_lam_eff_p(al_car(Pelams), Funs, Info, Globs, Fncaps, Stypes)) of
            true -> error(("Capability error in " ++ (Fn ++ ": pmap worker function must be pure")));
            false -> xa_fncap_check_pelams(Fn, al_cdr(Pelams), Funs, Info, Globs, Fncaps, Stypes)
        end
    end.

%% Describes an escaping first-class value in the `!dyn` diagnostic: an effect-carrying parameter or
%% binding recorded by `xa-fncap-st-escpv` reads as one (a struct field carrying both `!e` and a concrete
%% effect is not a builtin), every other entry is an effectful builtin.
xa_fncap_esc_what(Nm) ->
    case ((al_len(Nm) > 5) andalso (al_sub(Nm, 0, 5) =:= " ?pv ")) of
        true -> ("effect-carrying value " ++ al_sub(Nm, 5, al_len(Nm)));
        false -> ("effectful builtin " ++ Nm)
    end.

%% Enforces that effectful builtins cannot escape as first-class values from non-`!dyn` functions and tracks
%% module-wide `has-ee`.
xa_fncap_check_escbis(Fn, Hasdyn, Istop, Escbis, HasEe) ->
    case (Escbis =:= nil orelse Escbis =:= []) of
        true -> HasEe;
        false -> case ((Istop =:= nil orelse Istop =:= []) andalso (Hasdyn =:= nil orelse Hasdyn =:= [])) of
            true -> error(("Capability error in " ++ (Fn ++ (": " ++ (xa_fncap_esc_what(al_car(Escbis)) ++ " cannot escape as first-class value without !dyn")))));
            false -> true
        end
    end.

%% Enforces that effectful user functions cannot escape as first-class values from non-`!dyn` functions and
%% updates `has-ee`.
xa_fncap_check_escfns(Fn, Hasdyn, Istop, Escfns, Funs, Info, Globs, HasEe) ->
    case (Escfns =:= nil orelse Escfns =:= []) of
        true -> HasEe;
        false ->
            Efn = al_car(Escfns),
            case ((not (xa_fncap_fn_mask(Efn, Info, Globs) =:= 0)) orelse
                al_truthy(xa_fncap_unknown_ext_p(Efn, Funs, Info, Globs))) of
                true ->
                    case ((Istop =:= nil orelse Istop =:= []) andalso
                        (Hasdyn =:= nil orelse Hasdyn =:= []) andalso
                        al_null(xa_trdyn_thunk_fn_p(Efn))) of
                        true -> error(("Capability error in " ++ (Fn ++ (": effectful function " ++ (Efn ++ " cannot escape as first-class value without !dyn")))));
                        false -> xa_fncap_check_escfns(Fn, Hasdyn, Istop, al_cdr(Escfns), Funs, Info, Globs, true)
                    end;
                false -> xa_fncap_check_escfns(Fn, Hasdyn, Istop, al_cdr(Escfns), Funs, Info, Globs, HasEe)
            end
    end.

%% Enforces that effectful closures cannot escape as first-class values from non-`!dyn` functions and updates `has-ee`.
xa_fncap_check_elams(Fn, Hasdyn, Istop, Elams, Funs, Info, Globs, Fncaps, Stypes, HasEe) ->
    case (Elams =:= nil orelse Elams =:= []) of
        true -> HasEe;
        false -> case al_truthy(xa_fncap_lam_eff_p(al_car(Elams), Funs, Info, Globs, Fncaps, Stypes)) of
            true -> case ((Istop =:= nil orelse Istop =:= []) andalso (Hasdyn =:= nil orelse Hasdyn =:= [])) of
                true -> error(("Capability error in " ++ (Fn ++ ": effectful closure cannot escape as first-class value without !dyn")));
                false -> xa_fncap_check_elams(Fn, Hasdyn, Istop, al_cdr(Elams), Funs, Info, Globs, Fncaps, Stypes, true)
            end;
            false -> xa_fncap_check_elams(
                Fn,
                Hasdyn,
                Istop,
                al_cdr(Elams),
                Funs,
                Info,
                Globs,
                Fncaps,
                Stypes,
                case HasEe of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_fncap_any_dep_eff_p(
                            xa_trdyn_keep_thunks(al_nth(4, al_car(Elams)), nil),
                            Funs,
                            Info,
                            Globs,
                            true,
                            Fncaps
                        )
                end
            )
        end
    end.

%% Checks whether any external `.xao2` dependency carries `!dyn` (bit 256), propagating `has-ee` across
%% compilation units.
xa_fncap_deps_ext_dyneff_p(Deps, Info, Globs) ->
    case (Deps =:= nil orelse Deps =:= []) of
        true -> nil;
        false ->
            D = al_car(Deps),
            case al_null(xa_sb_has_p(D, Info)) of
                true ->
                    Xhit = xa_fncap_ext_lookup(D, Globs),
                    case ((not (Xhit =:= nil orelse Xhit =:= [])) andalso
                        is_number(al_cdr(Xhit)) andalso
                        (not ((al_cdr(Xhit) band 256) =:= 0))) of
                        true -> true;
                        false -> xa_fncap_deps_ext_dyneff_p(al_cdr(Deps), Info, Globs)
                    end;
                false -> xa_fncap_deps_ext_dyneff_p(al_cdr(Deps), Info, Globs)
            end
    end.

%% Pass 1 of capability enforcement: checks declared caps, typed-effect call-site bounds, parallel-worker purity,
%% effectful escapes, and records ` ?xf <fn>` masks.
xa_fncap_pass1_loop(Names, Fncaps, Funs, Info, Globs, Stypes, CheckModP, AllowedMod, HasModcaps, HasEe) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(HasEe, Globs);
        false ->
            Fn = al_car(Names),
            Rec = xa_sb_get_val(Fn, Info),
            case (Rec =:= nil orelse Rec =:= []) of
                true ->
                    xa_fncap_pass1_loop(
                        al_cdr(Names),
                        Fncaps,
                        Funs,
                        Info,
                        Globs,
                        Stypes,
                        CheckModP,
                        AllowedMod,
                        HasModcaps,
                        HasEe
                    );
                false ->
                    Chit = xa_sb_get(Fn, Fncaps),
                    Cspec = case ((Chit =:= nil orelse Chit =:= []) orelse al_null(al_cdr(Chit))) of
                        true -> nil;
                        false -> al_cdr(Chit)
                    end,
                    Hasdecl = (not (Cspec =:= nil orelse Cspec =:= [])),
                    Dcaps = case al_truthy(Hasdecl) of
                        true -> al_car(Cspec);
                        false -> nil
                    end,
                    Rawstr = case al_truthy(Hasdecl) of
                        true -> al_cdr(Cspec);
                        false -> ""
                    end,
                    Hasdyn = xa_str_in_list_p("dyn", Dcaps),
                    Efdecl = case ((Stypes =:= nil orelse Stypes =:= []) orelse al_null(xa_sb_has_p(" ?has_fneffdecl", Stypes))) of
                        true -> nil;
                        false -> xa_sb_get_val((" ?fneffdecl:" ++ Fn), Stypes)
                    end,
                    Efset = case (Efdecl =:= nil orelse Efdecl =:= []) of
                        true -> nil;
                        false -> xa_str_list_to_avl(Efdecl, nil)
                    end,
                    _Mck = case (al_truthy(CheckModP) andalso al_truthy(HasModcaps)) of
                        true -> xa_fncap_chk_decl_allowed(Fn, Dcaps, AllowedMod);
                        false -> true
                    end,
                    _Tck = xa_fncap_check_targs_loop(Fn, Efset, al_nth(10, Rec), Funs, Fncaps, Info, Globs, Stypes),
                    _Pfk = xa_fncap_check_pmapfns(Fn, al_nth(6, Rec), Funs, Info, Globs),
                    _Plk = xa_fncap_check_pelams(Fn, al_nth(7, Rec), Funs, Info, Globs, Fncaps, Stypes),
                    Ee1 = xa_fncap_check_escbis(Fn, Hasdyn, nil, al_nth(8, Rec), HasEe),
                    Ee2 = xa_fncap_check_escfns(Fn, Hasdyn, nil, al_nth(4, Rec), Funs, Info, Globs, Ee1),
                    Ee3 = xa_fncap_check_elams(Fn, Hasdyn, nil, al_nth(5, Rec), Funs, Info, Globs, Fncaps, Stypes, Ee2),
                    Imask = al_nth(0, Rec),
                    _Cck = case (Imask =:= 0) of
                        true -> true;
                        false -> xa_fncap_chk_inf_caps(Fn, xa_mask_to_caps(Imask), Dcaps, Hasdecl, Rawstr)
                    end,
                    Ee4 = case Ee3 of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xa_fncap_targs_dyn_ee_p(al_nth(10, Rec), Funs, Fncaps, Info, Globs, Stypes) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_fncap_deps_ext_dyneff_p(al_nth(2, Rec), Info, Globs)
                            end
                    end,
                    Dmask = xa_caps_to_mask(Dcaps),
                    Globs1 = xa_sb_put(
                        (" ?xd " ++ string:lowercase(Fn)),
                        Dmask,
                        xa_sb_put((" ?xf " ++ string:lowercase(Fn)), Imask, Globs)
                    ),
                    xa_fncap_pass1_loop(
                        al_cdr(Names),
                        Fncaps,
                        Funs,
                        Info,
                        Globs1,
                        Stypes,
                        CheckModP,
                        AllowedMod,
                        HasModcaps,
                        Ee4
                    )
            end
    end.

%% Checks whether any parallel-worker lambda performs an indirect/dynamic closure call, directly or through a callee
%% it calls (`xa-fncap-deps-poly-or-ind-p`).
xa_fncap_pelams_ind_p(Pelams, Info, Stypes) ->
    case (Pelams =:= nil orelse Pelams =:= []) of
        true -> nil;
        false -> case al_truthy(al_nth(1, al_car(Pelams))) of
            true -> true;
            false -> case al_truthy(xa_fncap_deps_poly_or_ind_p(al_nth(3, al_car(Pelams)), Info, Stypes)) of
                true -> true;
                false -> xa_fncap_pelams_ind_p(al_cdr(Pelams), Info, Stypes)
            end
        end
    end.

%% True when one of the direct callees `deps` of a parallel worker is effect-polymorphic (` ?fneffdecl:`), so its
%% effect at the call depends on arguments this pass cannot see (`(dispatch r x)` on an `(Router !io)`), or makes an
%% effect-tracked dynamic call of its own (`ind` = `'tracked`), whose callback the type checker charges only to that
%% callee's caller. Once effectful closures escape, either can run one inside the worker, which must stay pure. A
%% callee with an untracked dynamic call is left to pass 2, which requires `!dyn` of it (and so purity checks reject it).
xa_fncap_deps_poly_or_ind_p(Deps, Info, Stypes) ->
    case (Deps =:= nil orelse Deps =:= []) of
        true -> nil;
        false -> case al_truthy(xa_fncap_dep_poly_or_ind_p(al_car(Deps), Info, Stypes)) of
            true -> true;
            false -> xa_fncap_deps_poly_or_ind_p(al_cdr(Deps), Info, Stypes)
        end
    end.

%% One callee of `xa-fncap-deps-poly-or-ind-p`.
xa_fncap_dep_poly_or_ind_p(D, Info, Stypes) ->
    Irec = xa_sb_get_val(D, Info),
    (((not (Irec =:= nil orelse Irec =:= [])) andalso (al_nth(1, Irec) =:= tracked)) orelse
        ((not (Stypes =:= nil orelse Stypes =:= [])) andalso
            (not al_null(xa_sb_get_val((" ?fneffdecl:" ++ D), Stypes))))).

%% Checks whether any parallel-worker target function performs an indirect/dynamic or effect-polymorphic call, itself
%% or through a direct callee (`xa-fncap-deps-poly-or-ind-p`); a worker with effect-typed callback parameters counts
%% too, since its arguments (list elements, fold accumulators) are unchecked.
xa_fncap_pmapfns_ind_p(Pmapfns, Info, Stypes) ->
    case (Pmapfns =:= nil orelse Pmapfns =:= []) of
        true -> nil;
        false ->
            Pfn = al_car(Pmapfns),
            Irec = xa_sb_get_val(Pfn, Info),
            case (((not (Irec =:= nil orelse Irec =:= [])) andalso al_truthy(al_nth(1, Irec))) orelse
                ((not (Irec =:= nil orelse Irec =:= [])) andalso
                    al_truthy(xa_fncap_deps_poly_or_ind_p(al_nth(2, Irec), Info, Stypes))) orelse
                ((not (Stypes =:= nil orelse Stypes =:= [])) andalso
                    (not al_null(xa_sb_get_val((" ?fneffdecl:" ++ Pfn), Stypes)))) orelse
                (not al_null(xa_fncap_callee_eff_params(Pfn, Stypes)))) of
                true -> true;
                false -> xa_fncap_pmapfns_ind_p(al_cdr(Pmapfns), Info, Stypes)
            end
    end.

%% Rejects dynamic closure calls inside parallel workers whenever the module has escaping effectful closures (`has-ee`).
xa_fncap_check_pmap_ind(Fn, Pmapfns, Pelams, Info, Stypes, HasEe, HasPi) ->
    case ((Pmapfns =:= nil orelse Pmapfns =:= []) andalso (Pelams =:= nil orelse Pelams =:= [])) of
        true -> HasPi;
        false ->
            LInd = xa_fncap_pelams_ind_p(Pelams, Info, Stypes),
            FInd = xa_fncap_pmapfns_ind_p(Pmapfns, Info, Stypes),
            case (al_truthy(LInd) andalso al_truthy(HasEe)) of
                true -> error("Capability error: pmap worker lambda cannot perform dynamic closure call when module has escaping effectful closures");
                false -> case (al_truthy(FInd) andalso al_truthy(HasEe)) of
                    true -> error(("Capability error in " ++ (Fn ++ ": pmap target cannot perform dynamic closure call when module has escaping effectful closures")));
                    false -> case HasPi of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case LInd of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> FInd end
                    end
                end
            end
    end.

%% Maps each parameter symbol of a function to its 0-based positional index (keyed by name string) in an AVL table.
xa_fncap_param_idx_map(Pnames, Idx, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> Acc;
        false -> xa_fncap_param_idx_map(al_cdr(Pnames), (Idx + 1), xa_avl_put(al_str(al_car(Pnames)), Idx, Acc))
    end.

%% Checks whether an integer parameter index is already recorded in `xs`.
xa_fncap_int_in_list_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xa_fncap_int_in_list_p(X, al_cdr(Xs))
        end
    end.

%% Walks a function body to verify all dynamic calls target unshadowed parameters of the function directly,
%% returning the list of invoked parameter indices or `'bad` if any other indirect call occurs.
xa_fncap_param_ind_loop(Stk, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Pidxs;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(It),
            Sh = al_cdr(It),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xa_fncap_param_ind_loop(Rem, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs);
                false ->
                    Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> bad;
                        false ->
                            case Hd of
                                quote -> xa_fncap_param_ind_loop(Rem, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs);
                                'let' -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                    true -> xa_fncap_param_ind_loop(Rem, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs);
                                    false ->
                                        Bnds = al_car(Args),
                                        S1 = xa_fncap_push_let_rhss(Bnds, Sh, Rem),
                                        Nsh = xa_sym_set_add_list(xa_o2_let_bnd_names(Bnds, nil), Sh),
                                        xa_fncap_param_ind_loop(
                                            xa_push_exprs_with(Nsh, S1, al_cdr(Args)),
                                            Pmap,
                                            Pset,
                                            Funs,
                                            Info,
                                            Globs,
                                            Stypes,
                                            Pidxs
                                        )
                                end;
                                'let*' -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                    true -> xa_fncap_param_ind_loop(Rem, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs);
                                    false ->
                                        Lr = xa_fncap_push_letstar(al_car(Args), Sh, Rem),
                                        xa_fncap_param_ind_loop(
                                            xa_push_exprs_with(al_car(Lr), al_cdr(Lr), al_cdr(Args)),
                                            Pmap,
                                            Pset,
                                            Funs,
                                            Info,
                                            Globs,
                                            Stypes,
                                            Pidxs
                                        )
                                end;
                                AlCase_1 when AlCase_1 =:= 'mv-let'; AlCase_1 =:= bind -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                    al_null(al_pairp(al_cdr(Args))) orelse
                                    al_null(al_pairp(al_cdr(al_cdr(Args))))) of
                                    true -> xa_fncap_param_ind_loop(Rem, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs);
                                    false ->
                                        Nsh_1 = xa_sym_set_add_list(xa_pure_param_names(al_car(Args), nil), Sh),
                                        S1_1 = al_cons(al_cons(al_nth(1, Args), Sh), xa_push_exprs_with(Nsh_1, Rem, al_cdr(al_cdr(Args)))),
                                        xa_fncap_param_ind_loop(S1_1, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs)
                                end;
                                lambda -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> xa_fncap_param_ind_loop(Rem, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs);
                                    false ->
                                        Lh = xa_parse_lambda_hdr(Args),
                                        Allb = xa_sym_set_add_list(al_nth(1, Lh), xa_sym_set_add_list(Pset, Sh)),
                                        Lr_1 = xa_fncap_analyze_lam_work(
                                            [[Allb, al_nth(4, Lh)]],
                                            Funs,
                                            0,
                                            nil,
                                            nil,
                                            nil,
                                            nil,
                                            nil,
                                            nil,
                                            nil,
                                            0,
                                            nil,
                                            nil,
                                            nil,
                                            [Stypes, "", nil]
                                        ),
                                        case (al_truthy(al_nth(1, Lr_1)) orelse
                                            al_truthy(xa_fncap_has_unknown_ext_p(al_nth(3, Lr_1), Funs, Globs))) of
                                            true -> bad;
                                            false -> xa_fncap_param_ind_loop(Rem, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs)
                                        end
                                end;
                                'cond' -> xa_fncap_param_ind_loop(
                                    xa_fncap_push_cond(Args, Sh, Rem),
                                    Pmap,
                                    Pset,
                                    Funs,
                                    Info,
                                    Globs,
                                    Stypes,
                                    Pidxs
                                );
                                'case' -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> xa_fncap_param_ind_loop(Rem, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs);
                                    false ->
                                        xa_fncap_param_ind_loop(
                                            al_cons(al_cons(al_car(Args), Sh), xa_fncap_push_case(al_cdr(Args), Sh, Rem)),
                                            Pmap,
                                            Pset,
                                            Funs,
                                            Info,
                                            Globs,
                                            Stypes,
                                            Pidxs
                                        )
                                end;
                                AlCase_2 when AlCase_2 =:= 'if'; AlCase_2 =:= 'and'; AlCase_2 =:= 'or'; AlCase_2 =:= progn; AlCase_2 =:= 'catch-return'; AlCase_2 =:= 'return-val'; AlCase_2 =:= values; AlCase_2 =:= 'with-arena' -> xa_fncap_param_ind_loop(
                                    xa_push_exprs_with(Sh, Rem, Args),
                                    Pmap,
                                    Pset,
                                    Funs,
                                    Info,
                                    Globs,
                                    Stypes,
                                    Pidxs
                                );
                                _ -> Hn = al_str(Hd),
                                case (Hn =:= "__xa_vec_lit") of
                                    true -> xa_fncap_param_ind_loop(Rem, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs);
                                    false -> case ((Hn =:= "__xa_setq") orelse (Hn =:= "__xa_uniq")) of
                                        true -> S1_2 = case al_pairp(al_cdr(Args)) of
                                            true -> al_cons(al_cons(al_nth(1, Args), Sh), Rem);
                                            false -> Rem
                                        end,
                                        xa_fncap_param_ind_loop(S1_2, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs);
                                        false -> case (Hn =:= "__xa_while") of
                                            true -> xa_fncap_param_ind_loop(
                                                xa_push_exprs_with(Sh, Rem, Args),
                                                Pmap,
                                                Pset,
                                                Funs,
                                                Info,
                                                Globs,
                                                Stypes,
                                                Pidxs
                                            );
                                            false -> case al_truthy(xa_sb_has_p(Hn, Sh)) of
                                                true -> bad;
                                                false -> case (not al_null(xa_avl_get(Hn, Pmap))) of
                                                    true -> Pidx = al_cdr(xa_avl_get(Hn, Pmap)),
                                                    Np = case al_truthy(xa_fncap_int_in_list_p(Pidx, Pidxs)) of
                                                        true -> Pidxs;
                                                        false -> al_cons(Pidx, Pidxs)
                                                    end,
                                                    xa_fncap_param_ind_loop(
                                                        xa_push_exprs_with(Sh, Rem, Args),
                                                        Pmap,
                                                        Pset,
                                                        Funs,
                                                        Info,
                                                        Globs,
                                                        Stypes,
                                                        Np
                                                    );
                                                    false -> case (not al_null(xa_sb_get_val(Hn, Funs))) of
                                                        true -> Frec = xa_sb_get_val(Hn, Funs),
                                                        case ((xa_list_len(Args) =:= al_nth(1, Frec)) andalso
                                                            al_null(xa_fncap_unknown_ext_p(Hn, Funs, Info, Globs)) andalso
                                                            al_null(xa_fncap_callee_eff_params(Hn, Stypes)) andalso
                                                            ((Stypes =:= nil orelse Stypes =:= []) orelse
                                                                al_null(xa_sb_get_val((" ?fneffdecl:" ++ Hn), Stypes)))) of
                                                            true ->
                                                                xa_fncap_param_ind_loop(
                                                                    xa_push_exprs_with(Sh, Rem, Args),
                                                                    Pmap,
                                                                    Pset,
                                                                    Funs,
                                                                    Info,
                                                                    Globs,
                                                                    Stypes,
                                                                    Pidxs
                                                                );
                                                            false -> bad
                                                        end;
                                                        false -> Hk = xa_fncap_ho_kind(Hn),
                                                        case (Hk =:= nil orelse Hk =:= []) of
                                                            true -> xa_fncap_param_ind_loop(
                                                                xa_push_exprs_with(Sh, Rem, Args),
                                                                Pmap,
                                                                Pset,
                                                                Funs,
                                                                Info,
                                                                Globs,
                                                                Stypes,
                                                                Pidxs
                                                            );
                                                            false -> case (Hk =:= 3) of
                                                                true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                    true -> bad;
                                                                    false ->
                                                                        T0 = al_car(Args),
                                                                        S1_3 = xa_push_exprs_with(Sh, Rem, al_cdr(Args)),
                                                                        case (is_atom(T0) andalso al_null(xa_sb_has_p(al_str(T0), Sh))) of
                                                                            true -> Tn = al_str(T0),
                                                                            Ph = xa_avl_get(Tn, Pmap),
                                                                            case (not (Ph =:= nil orelse Ph =:= [])) of
                                                                                true -> Pidx_1 = al_cdr(Ph),
                                                                                Np_1 = case al_truthy(xa_fncap_int_in_list_p(Pidx_1, Pidxs)) of
                                                                                    true -> Pidxs;
                                                                                    false -> al_cons(Pidx_1, Pidxs)
                                                                                end,
                                                                                xa_fncap_param_ind_loop(S1_3, Pmap, Pset, Funs, Info, Globs, Stypes, Np_1);
                                                                                false -> case (al_truthy(xa_sb_has_p(Tn, Funs)) andalso
                                                                                    al_null(xa_fncap_unknown_ext_p(Tn, Funs, Info, Globs)) andalso
                                                                                    ((Stypes =:= nil orelse Stypes =:= []) orelse
                                                                                        al_null(xa_sb_get_val((" ?fneffdecl:" ++ Tn), Stypes)))) of
                                                                                    true -> xa_fncap_param_ind_loop(S1_3, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs);
                                                                                    false -> case ((not al_null(xa_builtin_info(xa_bi_name(Tn)))) andalso
                                                                                        al_null(xa_fncap_ho_kind(Tn)) andalso
                                                                                        al_null(xa_extern_c_p(Tn, Stypes))) of
                                                                                        true -> xa_fncap_param_ind_loop(S1_3, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs);
                                                                                        false -> bad
                                                                                    end
                                                                                end
                                                                            end;
                                                                            false -> case al_truthy(xa_fncap_is_inline_lam_p(T0)) of
                                                                                true -> Lh_1 = xa_parse_lambda_hdr(al_cdr(T0)),
                                                                                Nsh_2 = xa_sym_set_add_list(al_nth(1, Lh_1), Sh),
                                                                                xa_fncap_param_ind_loop(
                                                                                    xa_push_exprs_with(Nsh_2, S1_3, al_nth(4, Lh_1)),
                                                                                    Pmap,
                                                                                    Pset,
                                                                                    Funs,
                                                                                    Info,
                                                                                    Globs,
                                                                                    Stypes,
                                                                                    Pidxs
                                                                                );
                                                                                false -> bad
                                                                            end
                                                                        end
                                                                end;
                                                                false -> case ((Hk =:= 0) orelse (Hk =:= 1)) of
                                                                    true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                        true -> bad;
                                                                        false ->
                                                                            T0_1 = al_car(Args),
                                                                            S1_4 = xa_push_exprs_with(Sh, Rem, al_cdr(Args)),
                                                                            case al_truthy(xa_fncap_is_inline_lam_p(T0_1)) of
                                                                                true -> Lh_2 = xa_parse_lambda_hdr(al_cdr(T0_1)),
                                                                                Nsh_3 = xa_sym_set_add_list(al_nth(1, Lh_2), Sh),
                                                                                xa_fncap_param_ind_loop(
                                                                                    xa_push_exprs_with(Nsh_3, S1_4, al_nth(4, Lh_2)),
                                                                                    Pmap,
                                                                                    Pset,
                                                                                    Funs,
                                                                                    Info,
                                                                                    Globs,
                                                                                    Stypes,
                                                                                    Pidxs
                                                                                );
                                                                                false -> case (is_atom(T0_1) andalso
                                                                                    al_null(xa_sb_has_p(al_str(T0_1), Sh)) andalso
                                                                                    al_truthy(xa_sb_has_p(al_str(T0_1), Funs)) andalso
                                                                                    al_null(xa_fncap_unknown_ext_p(al_str(T0_1), Funs, Info, Globs)) andalso
                                                                                    ((Stypes =:= nil orelse Stypes =:= []) orelse
                                                                                        al_null(xa_sb_get_val((" ?fneffdecl:" ++ al_str(T0_1)), Stypes)))) of
                                                                                    true -> xa_fncap_param_ind_loop(S1_4, Pmap, Pset, Funs, Info, Globs, Stypes, Pidxs);
                                                                                    false -> bad
                                                                                end
                                                                            end
                                                                    end;
                                                                    false -> xa_fncap_param_ind_loop(
                                                                        xa_push_exprs_with(Sh, Rem, Args),
                                                                        Pmap,
                                                                        Pset,
                                                                        Funs,
                                                                        Info,
                                                                        Globs,
                                                                        Stypes,
                                                                        Pidxs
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
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

