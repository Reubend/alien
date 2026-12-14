% [Alien pure view (erlang) | 314 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_sroa_key/2, xa_air_sroa_vname/1, xa_air_sroa_imm_int/1, xa_air_sroa_imm_type/1, xa_air_sroa_dst1/1, xa_air_sroa_op_ok_p/2, xa_air_sroa_mk_root/8, xa_air_sroa_r_kind/1, xa_air_sroa_r_tag/1, xa_air_sroa_r_hdr/1, xa_air_sroa_r_slots/1, xa_air_sroa_r_elems/1, xa_air_sroa_hdr_kind/1, xa_air_sroa_kind_test/2, xa_air_sroa_fact_test/2, xa_air_sroa_count_refs/3, xa_air_sroa_scan_allocs/5, xa_air_sroa_scan_ptr_uses/6, xa_air_sroa_store_slots/8, xa_air_sroa_alloc_root/5, xa_air_sroa_vec_slots/3, xa_air_sroa_value_root/3, xa_air_sroa_scan_values/5, xa_air_sroa_add_alloc_roots/4, xa_air_sroa_values_loop/4, xa_air_sroa_ptr_loop/5, xa_air_sroa_allocs_loop/4, xa_air_sroa_discover/2, xa_air_sroa_edges/2, xa_air_sroa_inst_targets/4, xa_air_sroa_mark_edge_targets/2, xa_air_sroa_cfg_loop/5, xa_air_sroa_alias_fwds/3, xa_air_sroa_common_root/4, xa_air_sroa_alias_bparams/8, xa_air_sroa_arg_lens_p/2, xa_air_sroa_alias_blocks/8, xa_air_sroa_alias_fix/7, xa_air_sroa_seed_alias/2, xa_air_sroa_op_root/3, xa_air_sroa_ci_of/2, xa_air_sroa_cv_of/2, xa_air_sroa_pow2/2, xa_air_sroa_fold_i64/3, xa_air_sroa_fold_cmp/3, xa_air_sroa_fold_vcmp/3, xa_air_sroa_field_op/5, xa_air_sroa_hdr_load_p/2, xa_air_sroa_vec_len/1, xa_air_sroa_const_inst/4, xa_air_sroa_const_insts/6, xa_air_sroa_consts/8, xa_air_sroa_succ_names/2, xa_air_sroa_inst_succs/4, xa_air_sroa_edge_names/2, xa_air_sroa_reach/5, xa_air_sroa_alias_args/5, xa_air_sroa_alias_nested/4, xa_air_sroa_mark_bad/2, xa_air_sroa_use_action/6, xa_air_sroa_classify_insts/9, xa_air_sroa_classify_edge/6, xa_air_sroa_grp_edge_p/4, xa_air_sroa_param_name_at/3, xa_air_sroa_classify_term/4, xa_air_sroa_classify/9, xa_air_sroa_drop_bad/4, xa_air_sroa_solve/3, xa_air_sroa_grp_prop/4, xa_air_sroa_all_in_p/2, xa_air_sroa_any_in_p/2, xa_air_sroa_del_all/2, xa_air_sroa_plan/5, xa_air_sroa_plan_dels/2, xa_air_sroa_plan_acts/3, xa_air_sroa_plan_aliases/5, xa_air_sroa_resolve/3, xa_air_sroa_int_in_p/2, xa_air_sroa_subst_ops/3, xa_air_sroa_subst_blk_ref/2, xa_air_sroa_drop_args/6, xa_air_sroa_assq/2, xa_air_sroa_expand/4, xa_air_sroa_facts/4, xa_air_sroa_remat/4, xa_air_sroa_rw_insts/6, xa_air_sroa_rw_params/6, xa_air_sroa_rw_blocks/7, xa_air_sroa_blkidx/4, xa_air_sroa_all_good/2, xa_air_sroa_round/2, xa_air_sroa_round_core/1, xa_air_sroa_apply/7, xa_air_sroa_plan_split/3, xa_air_sroa_spec_params/2, xa_air_sroa_cv_insts/4, xa_air_sroa_cv_scan/4, xa_air_sroa_op_const/2, xa_air_sroa_defs_insts/4, xa_air_sroa_defs_dsts/2, xa_air_sroa_defnames/4, xa_air_sroa_inc_edges/3, xa_air_sroa_inc_src/4, xa_air_sroa_src_lens_p/2, xa_air_sroa_gc_params/5, xa_air_sroa_gc_blocks/7, xa_air_sroa_arg_class/6, xa_air_sroa_gc_args_ok/6, xa_air_sroa_gc_sweep/7, xa_air_sroa_gc_fix/7, xa_air_sroa_gc_pairs_es/5, xa_air_sroa_gc_pairs/4, xa_air_sroa_lab_init/3, xa_air_sroa_lab_sweep/3, xa_air_sroa_lab_fix/3, xa_air_sroa_lab_groups/4, xa_air_sroa_gf_es/7, xa_air_sroa_gf/6, xa_air_sroa_slots_match/3, xa_air_sroa_shapes_ok/3, xa_air_sroa_slot_const/5, xa_air_sroa_slot_split/7, xa_air_sroa_on_cycle_p/3, xa_air_sroa_loop_grp_p/4, xa_air_sroa_mk_group/8, xa_air_sroa_mk_groups/10, xa_air_sroa_groups/8, xa_air_sroa_fnames/6, xa_air_sroa_spec_slots/2, xa_air_sroa_pseudo_root/3, xa_air_sroa_gx_params/6, xa_air_sroa_gx_feed/3, xa_air_sroa_gx_loop/5, xa_air_sroa_gx/5, xa_air_sroa_entry_split/1, xa_air_sroa_vp_map/3, xa_air_sroa_vp_params/4, xa_air_sroa_vplan/2, xa_air_sroa_vg_pure_p/3, xa_air_sroa_vg_tail/3, xa_air_sroa_vg_tails/5, xa_air_sroa_version_try/2, xa_air_sroa_insts_defs/4, xa_air_sroa_dst_names/2, xa_air_sroa_cl_names/4, xa_air_sroa_cl_maps/8, xa_air_sroa_cl_vars/3, xa_air_sroa_cl_ref/3, xa_air_sroa_cl_ops/4, xa_air_sroa_cl_dsts/3, xa_air_sroa_cl_insts/6, xa_air_sroa_cl_blocks/6, xa_air_sroa_vg_fresh/2, xa_air_sroa_vg_fresh_blk/1, xa_air_sroa_vg_emit/2, xa_air_sroa_vg_def/5, xa_air_sroa_vg_close/3, xa_air_sroa_vg_br/3, xa_air_sroa_vg_consts/5, xa_air_sroa_vg_loads/4, xa_air_sroa_vg_slot_op/4, xa_air_sroa_vg_stores/5, xa_air_sroa_vg_vec/6, xa_air_sroa_vg_build/3, xa_air_sroa_vg_ext/4, xa_air_sroa_ve_exts/5, xa_air_sroa_vg_exts/5, xa_air_sroa_ve_subargs/4, xa_air_sroa_ve_edge/4, xa_air_sroa_ve_ops/5, xa_air_sroa_ve_any_p/2, xa_air_sroa_chain_extend/2, xa_air_sroa_ce_blocks/6, xa_air_sroa_version/2, xa_air_sroa_fn_map/2, xa_air_sroa_clo_attrs_ok/1, xa_air_sroa_all_val_p/1, xa_air_sroa_lam_ok_p/1, xa_air_sroa_self_insts/4, xa_air_sroa_env_insts/8, xa_air_sroa_env_blocks/7, xa_air_sroa_keep_insts/6, xa_air_sroa_env_rebuild/6, xa_air_sroa_cap_params/5, xa_air_sroa_mk_like/4, xa_air_sroa_env_fn/3, xa_air_sroa_self_scan/4, xa_air_sroa_clo_kinds/1, xa_air_sroa_clo_name/4, xa_air_sroa_clo_insts/5, xa_air_sroa_clo_roots/5, xa_air_sroa_clo_alias_grps/7, xa_air_sroa_clo_alias_ps/3, xa_air_sroa_clo_pmap/3, xa_air_sroa_clo_alias/4, xa_air_sroa_clo_site/5, xa_air_sroa_clo_cls_insts/6, xa_air_sroa_clo_cls_term/4, xa_air_sroa_clo_cls/5, xa_air_sroa_clo_analyze/3, xa_air_sroa_clo_pick/2, xa_air_sroa_clo_hof_site/1, xa_air_sroa_inst_at/2, xa_air_sroa_drop_nth/3, xa_air_sroa_param_vars/2, xa_air_sroa_clo_call/4, xa_air_sroa_clo_reps/5, xa_air_sroa_clo_treps/8, xa_air_sroa_clo_drop/5, xa_air_sroa_clo_rw_insts/6, xa_air_sroa_clo_rw/7, xa_air_sroa_clo_apply/7, xa_air_sroa_no_tail_p/3, xa_air_sroa_has_tail_p/1, xa_air_sroa_hof_spec/7, xa_air_sroa_names_pend_p/2, xa_air_sroa_insts_pend_p/4, xa_air_sroa_refs_pend_p/4, xa_air_sroa_dead_clo_insts/6, xa_air_sroa_dead_clo_blks/6, xa_air_sroa_clo_hof/8, xa_air_sroa_clo_step/7, xa_air_sroa_clo_iter/7, xa_air_sroa_clo_fn/3, xa_air_sroa_clo_fns_loop/6, xa_air_sroa_clo_fns/2, xa_air_sroa_fn_loop/3, xa_air_sroa_has_vg_p/1, xa_air_sroa_vg_name_in_p/1, xa_air_opt_sroa_fn/1, xa_air_opt_sroa_inl_kinds/2, xa_air_sroa_n_insts/4, xa_air_sroa_traps_cold_p/3, xa_air_sroa_returns_fresh_p/3, xa_air_sroa_defined_fresh_p/4, xa_air_opt_sroa_inl_rt_p/2, xa_air_opt_sroa_fn_dk/2, xa_air_opt_h_fn_dk/2, xa_air_opt_h_fn_dk_lit/3, xa_air_sroa_st_src_a/0, xa_air_sroa_st_src_b/0, xa_air_sroa_st_src_c/0, xa_air_sroa_st_pt/1, xa_air_sroa_st_src_d/0, xa_air_sroa_st_src_e/0, xa_air_sroa_st_count/5, xa_air_sroa_st_count_insts/5, xa_air_sroa_st_n/3, xa_air_sroa_st_blk_p/3, xa_air_sroa_st_map/2, xa_air_sroa_selftest/0, xa_air_opt_l_bswap_fn/1, xa_air_opt_dp_keep_ptr_inv2/1, xa_air_opt_dp_track_rel/6, xa_air_opt_dp_eval_rel_ult/3, xa_air_uiv2_edges/6, xa_air_sroa_inc_pos/3, xa_air_opt_uiv2_fn_ex/1, xa_air_opt_uiv2_one_fn_ex/3]).

%% Integer key of instruction `i` of block `b` in the per-function action maps.
xa_air_sroa_key(B, I) ->
    al_wrap((al_wrap((B * 1048576)) + I)).

%% Variable name of a `(var name)` operand, or nil for any other operand.
xa_air_sroa_vname(Op) ->
    case ((is_list(Op) andalso Op =/= []) andalso (al_car(Op) =:= var)) of
        true -> al_nth(1, Op);
        false -> nil
    end.

%% Fixnum payload of an `(imm-i k)` operand, or nil (also for a 64-bit literal outside the fixnum range, so constant
%% folding never feeds a BigInt to the `fx*` ops).
xa_air_sroa_imm_int(Op) ->
    case ((is_list(Op) andalso Op =/= []) andalso
        (al_car(Op) =:= 'imm-i') andalso
        is_number(al_nth(1, Op)) andalso
        (not is_float(al_nth(1, Op))) andalso
        al_truthy(xa_air_l_fixnum_fits(al_nth(1, Op)))) of
        true -> al_nth(1, Op);
        false -> nil
    end.

%% Type string of an `(imm-type T)` operand, or nil.
xa_air_sroa_imm_type(Op) ->
    case ((is_list(Op) andalso Op =/= []) andalso (al_car(Op) =:= 'imm-type')) of
        true -> al_str(al_nth(1, Op));
        false -> nil
    end.

%% Single destination name of an instruction, or nil when it has none or several.
xa_air_sroa_dst1(Ins) ->
    Dsts = xa_air_inst_dsts(Ins),
    case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
        true -> xa_air_v_dst_name(al_car(Dsts));
        false -> nil
    end.

%% True when a field operand of AIR type `ty` can stand in for a read: a variable, or an immediate one instruction
%% rematerializes (`h.const` for `val`, `l.add k 0` for `i64`).
xa_air_sroa_op_ok_p(Op, Ty) ->
    Tag = case (is_list(Op) andalso Op =/= []) of
        true -> al_car(Op);
        false -> nil
    end,
    case (Tag =:= var) of
        true -> true;
        false -> case (Ty =:= "i64") of
            true -> (Tag =:= 'imm-i');
            false -> case (Ty =:= "val") of
                true -> ((Tag =:= 'imm-i') orelse
                    (Tag =:= 'imm-nil') orelse
                    (Tag =:= 'imm-t') orelse
                    (Tag =:= 'imm-sym'));
                false -> nil
            end
        end
    end.

%% Root record of one candidate: (kind tag hdr slots elems ptr def-key del-keys). `slots` maps a tagged byte offset to
%% `(type . operand)`, `elems` holds the pair fields `(car cdr)`, `ptr` names the raw allocation (or nil), `def-key`
%% keys the defining instruction and `del-keys` the allocation and its initializing stores.
xa_air_sroa_mk_root(Kind, Tag, Hdr, Slots, Elems, Ptr, DefKey, DelKeys) ->
    [Kind, Tag, Hdr, Slots, Elems, Ptr, DefKey, DelKeys].

%% Kind name of a root record.
xa_air_sroa_r_kind(R) ->
    al_nth(0, R).

%% Pointer tag of a root record.
xa_air_sroa_r_tag(R) ->
    al_nth(1, R).

%% Header word of a root record (nil for a pair).
xa_air_sroa_r_hdr(R) ->
    al_nth(2, R).

%% Tagged-offset slot map of a root record.
xa_air_sroa_r_slots(R) ->
    al_nth(3, R).

%% Pair fields `(car cdr)` of a root record.
xa_air_sroa_r_elems(R) ->
    al_nth(4, R).

%% Header kind name of a scalar-replaceable raw allocation (raw i64/f64 struct or boxed vector), or nil.
xa_air_sroa_hdr_kind(Hdr) ->
    K = (Hdr band 255),
    case (K =:= 152) of
        true -> "raw-i64-struct";
        false -> case (K =:= 120) of
            true -> "raw-f64-struct";
            false -> case (K =:= 104) of
                true -> "vec";
                false -> nil
            end
        end
    end.

%% Static result of an `h.is` / `h.check` kind test on a root ('yes, 'no, or nil when undecided), evaluated exactly as
%% H-to-L lowers the test (`xa-air-h2l-kind-spec`): a pair has pointer tag 1, every other root pointer tag 5 and the
%% header subtag of its kind (so `vec` also holds for a raw struct), and a fresh record is never nil or a number.
xa_air_sroa_kind_test(R, K) ->
    Spec = xa_air_h2l_kind_spec(K),
    Tag = xa_air_sroa_r_tag(R),
    Hdr = xa_air_sroa_r_hdr(R),
    Sub = case (Hdr =:= nil orelse Hdr =:= []) of
        true -> nil;
        false -> (Hdr band 248)
    end,
    case (Spec =:= nil orelse Spec =:= []) of
        true -> nil;
        false -> case (al_car(Spec) =:= word) of
            true -> no;
            false -> case (al_car(Spec) =:= tag) of
                true -> case (al_cdr(Spec) =:= Tag) of
                    true -> yes;
                    false -> no
                end;
                false -> case (al_car(Spec) =:= subtags) of
                    true -> case ((Tag =:= 5) andalso
                        (not (Sub =:= nil orelse Sub =:= [])) andalso
                        al_truthy(xa_air_sroa_int_in_p(Sub, al_cdr(Spec)))) of
                        true -> yes;
                        false -> no
                    end;
                    false -> case (al_car(Spec) =:= number) of
                        true -> no;
                        false -> case (al_car(Spec) =:= list) of
                            true -> case (Tag =:= 1) of
                                true -> yes;
                                false -> no
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Static truth of an `h.refine` / `h.check` fact on a root: kind and pointer-tag facts are decided, any other fact is not.
xa_air_sroa_fact_test(R, F) ->
    case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= "kind")) of
        true -> xa_air_sroa_kind_test(R, al_nth(1, F));
        false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= "tag")) of
            true -> case (al_nth(1, F) =:= xa_air_sroa_r_tag(R)) of
                true -> yes;
                false -> no
            end;
            false -> nil
        end
    end.

%% Adds one to `cnt[name]` for each `(var name)` of `ops` (block-reference arguments included) that `keys` holds.
xa_air_sroa_count_refs(Ops, Keys, Cnt) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Cnt;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case (Tag =:= var) of
                true -> Nm = al_nth(1, Op),
                C = maps:get(Nm, Cnt, nil),
                xa_air_sroa_count_refs(
                    al_cdr(Ops),
                    Keys,
                    case maps:is_key(Nm, Keys) of
                        true ->
                            al_put(Cnt, Nm, al_wrap((case (C =:= nil orelse C =:= []) of
                        true -> 0;
                        false -> C
                    end + 1)));
                        false -> Cnt
                    end
                );
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_air_sroa_count_refs(xa_append_fast(al_nth(2, Op), al_cdr(Ops)), Keys, Cnt);
                    false -> case (Tag =:= 'sw-arm') of
                        true -> xa_air_sroa_count_refs(al_cons(al_nth(2, Op), al_cdr(Ops)), Keys, Cnt);
                        false -> xa_air_sroa_count_refs(al_cdr(Ops), Keys, Cnt)
                    end
                end
            end
    end.

%% Pass A over one block: indexes `l.alloc` results as `name -> (blk idx size hdr)`.
xa_air_sroa_scan_allocs(Insts, I, N, B, Allocs) ->
    case (I >= N) of
        true -> Allocs;
        false ->
            Ins = al_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            D0 = xa_air_sroa_dst1(Ins),
            Ok = ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.alloc") andalso
                (xa_list_len(Args) =:= 2) andalso
                (not al_null(xa_air_sroa_imm_int(al_nth(0, Args)))) andalso
                (not al_null(xa_air_sroa_imm_int(al_nth(1, Args))))),
            xa_air_sroa_scan_allocs(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                case al_truthy(Ok) of
                    true -> al_put(Allocs, D0, [B, I, xa_air_sroa_imm_int(al_nth(0, Args)), xa_air_sroa_imm_int(al_nth(1, Args))]);
                    false -> Allocs
                end
            )
    end.

%% Pass B over one block: for every `l.alloc` pointer, records its `l.store`s `(b i type off val)` and `l.tag`s
%% `(b i dst tag)` and counts every reference. Returns `(stores tags refs)`.
xa_air_sroa_scan_ptr_uses(Insts, I, N, B, Allocs, St) ->
    case (I >= N) of
        true -> St;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            P = case (is_list(Args) andalso Args =/= []) of
                true ->
                    xa_air_sroa_vname(
                        case (Op =:= "l.tag") of
                            true -> al_car(Args);
                            false -> al_nth(1, Args)
                        end
                    );
                false -> nil
            end,
            Hit = ((not (P =:= nil orelse P =:= [])) andalso maps:is_key(P, Allocs)),
            Refs = xa_air_sroa_count_refs(Args, Allocs, al_nth(2, St)),
            Stores = case (al_truthy(Hit) andalso
                (Op =:= "l.store") andalso
                (xa_list_len(Args) =:= 4) andalso
                (not al_null(xa_air_sroa_imm_type(al_nth(0, Args)))) andalso
                (not al_null(xa_air_sroa_imm_int(al_nth(2, Args))))) of
                true -> al_put(al_nth(0, St), P, al_cons([B, I, xa_air_sroa_imm_type(al_nth(0, Args)), xa_air_sroa_imm_int(al_nth(2, Args)), al_nth(3, Args)], maps:get(P, al_nth(0, St), nil)));
                false -> al_nth(0, St)
            end,
            Tags = case (al_truthy(Hit) andalso
                (Op =:= "l.tag") andalso
                (xa_list_len(Args) =:= 2) andalso
                (not al_null(xa_air_sroa_dst1(Ins))) andalso
                (not al_null(xa_air_sroa_imm_int(al_nth(1, Args))))) of
                true -> al_put(al_nth(1, St), P, al_cons([B, I, xa_air_sroa_dst1(Ins), xa_air_sroa_imm_int(al_nth(1, Args))], maps:get(P, al_nth(1, St), nil)));
                false -> al_nth(1, St)
            end,
            xa_air_sroa_scan_ptr_uses(Insts, al_wrap((I + 1)), N, B, Allocs, [Stores, Tags, Refs])
    end.

%% Folds a raw allocation's stores into a tagged-offset slot map plus the keys to delete, or nil when a store is not an
%% 8-byte aligned in-bounds i64/val/f64 field write between the allocation `ai` and the tag `ti` of block `ab`, writes a
%% slot twice, or stores a value no read can rematerialize.
xa_air_sroa_store_slots(Sts, Ab, Ai, Ti, Size, Tag, Slots, Dels) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(Slots, Dels);
        false ->
            S = al_car(Sts),
            Ty = al_nth(2, S),
            Off = al_nth(3, S),
            Key = al_wrap((Off - Tag)),
            case ((al_nth(0, S) =:= Ab) andalso
                (al_nth(1, S) > Ai) andalso
                (al_nth(1, S) < Ti) andalso
                ((Ty =:= "i64") orelse (Ty =:= "val") orelse (Ty =:= "f64")) andalso
                (Off >= 8) andalso
                (al_wrap((Off + 8)) =< Size) andalso
                (al_mod(Off, 8) =:= 0) andalso
                (not maps:is_key(Key, Slots)) andalso
                al_truthy(xa_air_sroa_op_ok_p(al_nth(4, S), Ty))) of
                true ->
                    xa_air_sroa_store_slots(
                        al_cdr(Sts),
                        Ab,
                        Ai,
                        Ti,
                        Size,
                        Tag,
                        al_put(Slots, Key, al_cons(Ty, al_nth(4, S))),
                        al_cons(xa_air_sroa_key(al_nth(0, S), al_nth(1, S)), Dels)
                    );
                false -> nil
            end
    end.

%% Root record `(name . record)` of one tagged raw allocation, or nil when its tag, header, stores or reference count
%% (every reference must be one of its own initializing stores or its single `l.tag`) disqualify it.
xa_air_sroa_alloc_root(P, Ainfo, Stores, Tags, Refs) ->
    Tg = maps:get(P, Tags, nil),
    Sts = maps:get(P, Stores, nil),
    Nref = maps:get(P, Refs, nil),
    Ab = al_nth(0, Ainfo),
    Ai = al_nth(1, Ainfo),
    Size = al_nth(2, Ainfo),
    Hdr = al_nth(3, Ainfo),
    Kind = xa_air_sroa_hdr_kind(Hdr),
    case ((is_list(Tg) andalso Tg =/= []) andalso
        al_null(al_cdr(Tg)) andalso
        (not (Kind =:= nil orelse Kind =:= [])) andalso
        (al_nth(3, al_car(Tg)) =:= 5) andalso
        (al_nth(0, al_car(Tg)) =:= Ab) andalso
        (al_wrap(al_div(Hdr, 256)) =:= Size) andalso
        (not (Nref =:= nil orelse Nref =:= [])) andalso
        (Nref =:= al_wrap((xa_list_len(Sts) + 1)))) of
        true ->
            Sr = xa_air_sroa_store_slots(Sts, Ab, Ai, al_nth(1, al_car(Tg)), Size, 5, #{}, nil),
            case (Sr =:= nil orelse Sr =:= []) of
                true -> nil;
                false ->
                    al_cons(al_nth(2, al_car(Tg)), xa_air_sroa_mk_root(
    Kind,
    5,
    Hdr,
    al_car(Sr),
    nil,
    P,
    xa_air_sroa_key(Ab, al_nth(1, al_car(Tg))),
    al_cons(xa_air_sroa_key(Ab, Ai), al_cdr(Sr))
))
            end;
        false -> nil
    end.

%% Element slots of an `h.vec.new` root (element k at tagged offset 11+8k), or nil when an element cannot be read back.
xa_air_sroa_vec_slots(Args, K, Slots) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Slots;
        false -> case (not al_truthy(xa_air_sroa_op_ok_p(al_car(Args), "val"))) of
            true -> nil;
            false -> xa_air_sroa_vec_slots(
                al_cdr(Args),
                al_wrap((K + 1)),
                al_put(Slots, al_wrap((11 + al_wrap((K * 8)))), al_cons("val", al_car(Args)))
            )
        end
    end.

%% Root record of a fresh composite value instruction (`h.vec.new` boxed vector or `h.cons` pair), or nil.
xa_air_sroa_value_root(Op, Args, Key) ->
    case ((Op =:= "h.cons") andalso
        (xa_list_len(Args) =:= 2) andalso
        al_truthy(xa_air_sroa_op_ok_p(al_nth(0, Args), "val")) andalso
        al_truthy(xa_air_sroa_op_ok_p(al_nth(1, Args), "val"))) of
        true -> xa_air_sroa_mk_root("pair", 1, nil, #{}, Args, nil, Key, nil);
        false -> case ((Op =:= "h.vec.new") andalso (is_list(Args) andalso Args =/= [])) of
            true -> N = xa_list_len(Args),
            Slots = xa_air_sroa_vec_slots(Args, 0, al_put(#{}, 3, ["i64" | ['imm-i', N]])),
            case (Slots =:= nil orelse Slots =:= []) of
                true -> nil;
                false ->
                    xa_air_sroa_mk_root(
                        "vec",
                        5,
                        al_wrap((al_wrap((al_wrap((16 + al_wrap((N * 8)))) * 256)) + 104)),
                        Slots,
                        nil,
                        nil,
                        Key,
                        nil
                    )
            end;
            false -> nil
        end
    end.

%% Pass C over one block: collects composite value roots, the `h.refine` / `h.check` forwarding pairs `(dst . src)` and
%% `h.const` integer and symbol constants. Returns `(roots names fwds)`.
xa_air_sroa_scan_values(Insts, I, N, B, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            D0 = xa_air_sroa_dst1(Ins),
            R = case (D0 =:= nil orelse D0 =:= []) of
                true -> nil;
                false -> xa_air_sroa_value_root(Op, Args, xa_air_sroa_key(B, I))
            end,
            Src = case (D0 =:= nil orelse D0 =:= []) of
                true -> nil;
                false -> case (Op =:= "h.refine") of
                    true -> xa_air_sroa_vname(al_car(Args));
                    false -> case (Op =:= "h.check") of
                        true -> xa_air_sroa_vname(al_nth(1, Args));
                        false -> nil
                    end
                end
            end,
            xa_air_sroa_scan_values(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                [
                    case (R =:= nil orelse R =:= []) of
                        true -> al_nth(0, Acc);
                        false -> al_put(al_nth(0, Acc), D0, R)
                    end,
                    case (R =:= nil orelse R =:= []) of
                        true -> al_nth(1, Acc);
                        false -> al_cons(D0, al_nth(1, Acc))
                    end,
                    case (Src =:= nil orelse Src =:= []) of
                        true -> al_nth(2, Acc);
                        false -> al_cons(al_cons(D0, Src), al_nth(2, Acc))
                    end
                ]
            )
    end.

%% Adds the raw allocation roots of `ps` (allocation pointer names) to `(roots names fwds)`.
xa_air_sroa_add_alloc_roots(Ps, Allocs, St, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            Pr = xa_air_sroa_alloc_root(
                al_car(Ps),
                maps:get(al_car(Ps), Allocs, nil),
                al_nth(0, St),
                al_nth(1, St),
                al_nth(2, St)
            ),
            xa_air_sroa_add_alloc_roots(
                al_cdr(Ps),
                Allocs,
                St,
                case (Pr =:= nil orelse Pr =:= []) of
                    true -> Acc;
                    false ->
                        [
                            al_put(al_nth(0, Acc), al_car(Pr), al_cdr(Pr)),
                            al_cons(al_car(Pr), al_nth(1, Acc)),
                            al_nth(2, Acc)
                        ]
                end
            )
    end.

%% Discovery pass C over all blocks: composite value roots and forwarding pairs. Returns `(roots names fwds)`.
xa_air_sroa_values_loop(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_sroa_values_loop(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_sroa_scan_values(Insts, 0, al_len(Insts), B, Acc)
            )
    end.

%% Discovery pass B over all blocks (terminators included in the reference counts). Returns `(stores tags refs)`.
xa_air_sroa_ptr_loop(Blocks, B, Nb, Allocs, St) ->
    case (B >= Nb) of
        true -> St;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            St1 = xa_air_sroa_scan_ptr_uses(Insts, 0, al_len(Insts), B, Allocs, St),
            Refs = xa_air_sroa_count_refs(xa_air_term_args(xa_air_blk_term(Blk)), Allocs, al_nth(2, St1)),
            xa_air_sroa_ptr_loop(Blocks, al_wrap((B + 1)), Nb, Allocs, [al_nth(0, St1), al_nth(1, St1), Refs])
    end.

%% Collects the `l.alloc` pointers of all blocks as `name -> (blk idx size hdr)`.
xa_air_sroa_allocs_loop(Blocks, B, Nb, Allocs) ->
    case (B >= Nb) of
        true -> Allocs;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_sroa_allocs_loop(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_sroa_scan_allocs(Insts, 0, al_len(Insts), B, Allocs)
            )
    end.

%% Runs candidate discovery over a function's blocks. Returns `(roots names fwds)`.
xa_air_sroa_discover(Blocks, Nb) ->
    Acc = xa_air_sroa_values_loop(Blocks, 0, Nb, [#{}, nil, nil]),
    Allocs = xa_air_sroa_allocs_loop(Blocks, 0, Nb, #{}),
    case (al_len(Allocs) =:= 0) of
        true -> Acc;
        false ->
            St = xa_air_sroa_ptr_loop(Blocks, 0, Nb, Allocs, [#{}, #{}, #{}]),
            xa_air_sroa_add_alloc_roots(maps:keys(al_nth(1, St)), Allocs, St, Acc)
    end.

%% Records every block-reference target of `ops` (and its argument list) into `inc` (name -> list of arg lists).
xa_air_sroa_edges(Ops, Inc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Inc;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case (Tag =:= 'blk-ref') of
                true -> xa_air_sroa_edges(
                    al_cdr(Ops),
                    al_put(Inc, al_nth(1, Op), al_cons(al_nth(2, Op), maps:get(al_nth(1, Op), Inc, nil)))
                );
                false -> case (Tag =:= 'sw-arm') of
                    true -> xa_air_sroa_edges(al_cons(al_nth(2, Op), al_cdr(Ops)), Inc);
                    false -> xa_air_sroa_edges(al_cdr(Ops), Inc)
                end
            end
    end.

%% Marks block-reference targets of instruction operands (handlers) as ineligible for parameter aliasing.
xa_air_sroa_inst_targets(Insts, I, N, Badt) ->
    case (I >= N) of
        true -> Badt;
        false ->
            xa_air_sroa_inst_targets(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_sroa_mark_edge_targets(xa_air_inst_args(al_at(Insts, I)), Badt)
            )
    end.

%% Adds every block-reference target name of `ops` to the set `badt`.
xa_air_sroa_mark_edge_targets(Ops, Badt) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Badt;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case (Tag =:= 'blk-ref') of
                true -> xa_air_sroa_mark_edge_targets(al_cdr(Ops), al_put(Badt, al_nth(1, Op), true));
                false -> case (Tag =:= 'sw-arm') of
                    true -> xa_air_sroa_mark_edge_targets(al_cons(al_nth(2, Op), al_cdr(Ops)), Badt);
                    false -> xa_air_sroa_mark_edge_targets(al_cdr(Ops), Badt)
                end
            end
    end.

%% Builds `(inc . badt)`: the terminator edges into each block and the blocks whose parameters may not alias (entry,
%% handler blocks and instruction-level targets).
xa_air_sroa_cfg_loop(Blocks, B, Nb, Inc, Badt) ->
    case (B >= Nb) of
        true -> al_cons(Inc, Badt);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Badt1 = case ((B =:= 0) orelse al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) of
                true -> al_put(Badt, xa_air_blk_name(Blk), true);
                false -> Badt
            end,
            xa_air_sroa_cfg_loop(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_sroa_edges(xa_air_term_args(xa_air_blk_term(Blk)), Inc),
                xa_air_sroa_inst_targets(Insts, 0, al_len(Insts), Badt1)
            )
    end.

%% Forwards aliases through `h.refine` / `h.check` pairs. Returns `(alias . changed)`.
xa_air_sroa_alias_fwds(Fwds, Alias, Chg) ->
    case (Fwds =:= nil orelse Fwds =:= []) of
        true -> al_cons(Alias, Chg);
        false ->
            F = al_car(Fwds),
            R = maps:get(al_cdr(F), Alias, nil),
            case ((R =:= nil orelse R =:= []) orelse maps:is_key(al_car(F), Alias)) of
                true -> xa_air_sroa_alias_fwds(al_cdr(Fwds), Alias, Chg);
                false -> xa_air_sroa_alias_fwds(al_cdr(Fwds), al_put(Alias, al_car(F), R), true)
            end
    end.

%% Common root of argument `j` over every incoming argument list, or nil when one is missing or not an alias of it.
xa_air_sroa_common_root(Arglists, J, Alias, Root) ->
    case (Arglists =:= nil orelse Arglists =:= []) of
        true -> Root;
        false ->
            Nm = xa_air_sroa_vname(al_nth(J, al_car(Arglists))),
            R = case (Nm =:= nil orelse Nm =:= []) of
                true -> nil;
                false -> maps:get(Nm, Alias, nil)
            end,
            case ((R =:= nil orelse R =:= []) orelse
                ((not (Root =:= nil orelse Root =:= [])) andalso (not (R =:= Root)))) of
                true -> nil;
                false -> xa_air_sroa_common_root(al_cdr(Arglists), J, Alias, R)
            end
    end.

%% Aliases each parameter of one block whose incoming arguments all alias one root; records it in `pmap`
%% (name -> (block . index)). Returns `(alias pmap changed)`.
xa_air_sroa_alias_bparams(Ps, J, Bname, Arglists, Nps, Alias, Pmap, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [Alias, Pmap, Chg];
        false ->
            Nm = xa_air_v_param_name(al_car(Ps)),
            R = case (maps:is_key(Nm, Alias) orelse (Arglists =:= nil orelse Arglists =:= [])) of
                true -> nil;
                false -> xa_air_sroa_common_root(Arglists, J, Alias, nil)
            end,
            LensOk = xa_air_sroa_arg_lens_p(Arglists, Nps),
            case ((not (R =:= nil orelse R =:= [])) andalso al_truthy(LensOk)) of
                true ->
                    xa_air_sroa_alias_bparams(
                        al_cdr(Ps),
                        al_wrap((J + 1)),
                        Bname,
                        Arglists,
                        Nps,
                        al_put(Alias, Nm, R),
                        al_put(Pmap, Nm, al_cons(Bname, J)),
                        true
                    );
                false -> xa_air_sroa_alias_bparams(al_cdr(Ps), al_wrap((J + 1)), Bname, Arglists, Nps, Alias, Pmap, Chg)
            end
    end.

%% True when every incoming argument list has exactly `n` entries.
xa_air_sroa_arg_lens_p(Arglists, N) ->
    case (Arglists =:= nil orelse Arglists =:= []) of
        true -> true;
        false -> case (not (xa_list_len(al_car(Arglists)) =:= N)) of
            true -> nil;
            false -> xa_air_sroa_arg_lens_p(al_cdr(Arglists), N)
        end
    end.

%% One parameter-aliasing sweep over all eligible blocks. Returns `(alias pmap changed)`.
xa_air_sroa_alias_blocks(Blocks, B, Nb, Inc, Badt, Alias, Pmap, Chg) ->
    case (B >= Nb) of
        true -> [Alias, Pmap, Chg];
        false ->
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Ps = xa_air_blk_params(Blk),
            case ((Ps =:= nil orelse Ps =:= []) orelse maps:is_key(Bname, Badt)) of
                true -> xa_air_sroa_alias_blocks(Blocks, al_wrap((B + 1)), Nb, Inc, Badt, Alias, Pmap, Chg);
                false ->
                    R = xa_air_sroa_alias_bparams(
                        Ps,
                        0,
                        Bname,
                        maps:get(Bname, Inc, nil),
                        xa_list_len(Ps),
                        Alias,
                        Pmap,
                        Chg
                    ),
                    xa_air_sroa_alias_blocks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Inc,
                        Badt,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R)
                    )
            end
    end.

%% Alias fixpoint over forwarding instructions and block parameters (bounded by `fuel` sweeps).
%% Returns `(alias . pmap)`, `alias` mapping every alias name (roots included) to its root name.
% -spec xa_air_sroa_alias_fix(any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_sroa_alias_fix(Blocks, Inc, Badt, Fwds, Alias, Pmap, Fuel) ->
    Fr = xa_air_sroa_alias_fwds(Fwds, Alias, nil),
    Br = xa_air_sroa_alias_blocks(Blocks, 0, al_len(Blocks), Inc, Badt, al_car(Fr), Pmap, nil),
    case ((Fuel > 0) andalso (al_truthy(al_cdr(Fr)) orelse al_truthy(al_nth(2, Br)))) of
        true -> xa_air_sroa_alias_fix(Blocks, Inc, Badt, Fwds, al_nth(0, Br), al_nth(1, Br), al_wrap((Fuel - 1)));
        false -> al_cons(al_nth(0, Br), al_nth(1, Br))
    end.

%% Seeds the alias map with each root naming itself.
xa_air_sroa_seed_alias(Names, Alias) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Alias;
        false -> xa_air_sroa_seed_alias(al_cdr(Names), al_put(Alias, al_car(Names), al_car(Names)))
    end.

%% Active root record of an operand (an alias of a root in `good`), or nil.
xa_air_sroa_op_root(Op, Ctx, Good) ->
    Nm = xa_air_sroa_vname(Op),
    Rn = case (Nm =:= nil orelse Nm =:= []) of
        true -> nil;
        false -> maps:get(Nm, al_nth(1, Ctx), nil)
    end,
    case ((not (Rn =:= nil orelse Rn =:= [])) andalso maps:is_key(Rn, Good)) of
        true -> maps:get(Rn, al_nth(0, Ctx), nil);
        false -> nil
    end.

%% Known i64 integer of an operand (`imm-i` or a propagated i64 constant), or nil.
xa_air_sroa_ci_of(Op, Ci) ->
    K = xa_air_sroa_imm_int(Op),
    case (not (K =:= nil orelse K =:= [])) of
        true -> K;
        false ->
            Nm = xa_air_sroa_vname(Op),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> nil;
                false -> maps:get(Nm, Ci, nil)
            end
    end.

%% Known val constant of an operand as `(i . k)` or `(s . name)`, or nil.
xa_air_sroa_cv_of(Op, Cv) ->
    Tag = case (is_list(Op) andalso Op =/= []) of
        true -> al_car(Op);
        false -> nil
    end,
    case (Tag =:= 'imm-i') of
        true -> case al_null(xa_air_sroa_imm_int(Op)) of
            true -> nil;
            false -> al_cons(i, al_nth(1, Op))
        end;
        false -> case (Tag =:= 'imm-sym') of
            true -> al_cons(s, al_str(al_nth(1, Op)));
            false -> case (Tag =:= var) of
                true -> maps:get(al_nth(1, Op), Cv, nil);
                false -> nil
            end
        end
    end.

%% Exact 2^k for k >= 0 (uses BigInt `*` so shifts >= 60 never wrap 61-bit fixnums).
% -spec xa_air_sroa_pow2(integer(), any()) -> any().
xa_air_sroa_pow2(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_air_sroa_pow2(al_wrap((K - 1)), (Acc * 2))
    end.

%% Folds an `l.shr` / `l.and` of a non-negative known 61-bit i64 fixnum by an immediate shift/mask, or nil.
xa_air_sroa_fold_i64(Op, Args, Ci) ->
    A = xa_air_sroa_ci_of(al_nth(0, Args), Ci),
    K = xa_air_sroa_imm_int(al_nth(1, Args)),
    case ((A =:= nil orelse A =:= []) orelse (K =:= nil orelse K =:= []) orelse (A < 0) orelse (K < 0)) of
        true -> nil;
        false -> case ((Op =:= "l.shr") andalso (K < 64)) of
            true -> case (K >= 60) of
                true -> 0;
                false -> (A bsr (K band 63))
            end;
            false -> case (Op =:= "l.and") of
                true -> (A band K);
                false -> nil
            end
        end
    end.

%% Folds an integer comparison of two non-negative known i64 operands to 'true / 'false, or nil.
xa_air_sroa_fold_cmp(Op, Args, Ci) ->
    A = xa_air_sroa_ci_of(al_nth(0, Args), Ci),
    B = xa_air_sroa_ci_of(al_nth(1, Args), Ci),
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= []) orelse (A < 0) orelse (B < 0)) of
        true -> nil;
        false ->
            R = case (Op =:= "l.eq") of
                true -> (A =:= B);
                false -> case (Op =:= "l.ne") of
                    true -> (not (A =:= B));
                    false -> case ((Op =:= "l.uge") orelse (Op =:= "l.ge")) of
                        true -> (A >= B);
                        false -> case ((Op =:= "l.ugt") orelse (Op =:= "l.gt")) of
                            true -> (A > B);
                            false -> case ((Op =:= "l.ule") orelse (Op =:= "l.le")) of
                                true -> (A =< B);
                                false -> case ((Op =:= "l.ult") orelse (Op =:= "l.lt")) of
                                    true -> (A < B);
                                    false -> none
                                end
                            end
                        end
                    end
                end
            end,
            case (R =:= none) of
                true -> nil;
                false -> case al_truthy(R) of
                    true -> '$alien:sym:true';
                    false -> '$alien:sym:false'
                end
            end
    end.

%% Folds a fixnum comparison or identity test of two known val constants to 'true / 'false, or nil.
xa_air_sroa_fold_vcmp(Op, Args, Cv) ->
    A = xa_air_sroa_cv_of(al_nth(0, Args), Cv),
    B = xa_air_sroa_cv_of(al_nth(1, Args), Cv),
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false -> case (Op =:= "h.eq") of
            true -> case ((al_car(A) =:= al_car(B)) andalso (al_cdr(A) =:= al_cdr(B))) of
                true -> '$alien:sym:true';
                false -> '$alien:sym:false'
            end;
            false -> case (not ((al_car(A) =:= i) andalso (al_car(B) =:= i))) of
                true -> nil;
                false -> case (Op =:= "h.fx.eq") of
                    true -> case (al_cdr(A) =:= al_cdr(B)) of
                        true -> '$alien:sym:true';
                        false -> '$alien:sym:false'
                    end;
                    false -> case (Op =:= "h.fx.lt") of
                        true -> case (al_cdr(A) < al_cdr(B)) of
                            true -> '$alien:sym:true';
                            false -> '$alien:sym:false'
                        end;
                        false -> case (Op =:= "h.fx.le") of
                            true -> case (al_cdr(A) =< al_cdr(B)) of
                                true -> '$alien:sym:true';
                                false -> '$alien:sym:false'
                            end;
                            false -> case (Op =:= "h.fx.gt") of
                                true -> case (al_cdr(A) > al_cdr(B)) of
                                    true -> '$alien:sym:true';
                                    false -> '$alien:sym:false'
                                end;
                                false -> case (Op =:= "h.fx.ge") of
                                    true -> case (al_cdr(A) >= al_cdr(B)) of
                                        true -> '$alien:sym:true';
                                        false -> '$alien:sym:false'
                                    end;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Field operand a read of root `r` yields, or nil: `l.load` (type `ty`, tagged offset), `h.car` / `h.cdr`, or
%% `h.vec.ref` with a known non-negative index. A header read is resolved separately.
xa_air_sroa_field_op(R, Op, Args, Ci, Cv) ->
    case (Op =:= "l.load") of
        true -> Ty = xa_air_sroa_imm_type(al_nth(0, Args)),
        Off = xa_air_sroa_imm_int(al_nth(2, Args)),
        S = case ((Ty =:= nil orelse Ty =:= []) orelse
            (Off =:= nil orelse Off =:= []) orelse
            (not (xa_list_len(Args) =:= 3))) of
            true -> nil;
            false -> maps:get(Off, xa_air_sroa_r_slots(R), nil)
        end,
        case ((is_list(S) andalso S =/= []) andalso (al_car(S) =:= Ty)) of
            true -> al_cdr(S);
            false -> nil
        end;
        false -> case ((Op =:= "h.car") andalso (xa_air_sroa_r_kind(R) =:= "pair")) of
            true -> al_nth(0, xa_air_sroa_r_elems(R));
            false -> case ((Op =:= "h.cdr") andalso (xa_air_sroa_r_kind(R) =:= "pair")) of
                true -> al_nth(1, xa_air_sroa_r_elems(R));
                false -> case ((Op =:= "h.vec.ref") andalso
                    (xa_air_sroa_r_kind(R) =:= "vec") andalso
                    (xa_list_len(Args) =:= 2)) of
                    true -> Kc = xa_air_sroa_cv_of(al_nth(1, Args), Cv),
                    K = case ((is_list(Kc) andalso Kc =/= []) andalso (al_car(Kc) =:= i)) of
                        true -> al_cdr(Kc);
                        false -> nil
                    end,
                    S_1 = case ((K =:= nil orelse K =:= []) orelse (K < 0)) of
                        true -> nil;
                        false -> maps:get(al_wrap((11 + al_wrap((K * 8)))), xa_air_sroa_r_slots(R), nil)
                    end,
                    case ((is_list(S_1) andalso S_1 =/= []) andalso (al_car(S_1) =:= "val")) of
                        true -> al_cdr(S_1);
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% True when an `l.load` of root `r` reads its header word.
xa_air_sroa_hdr_load_p(R, Args) ->
    ((not al_null(xa_air_sroa_r_hdr(R))) andalso
        (xa_list_len(Args) =:= 3) andalso
        (xa_air_sroa_imm_type(al_nth(0, Args)) =:= "i64") andalso
        (xa_air_sroa_imm_int(al_nth(2, Args)) =:= al_wrap((0 - xa_air_sroa_r_tag(R))))).

%% Vector length of an active vector root, from its length slot, or nil.
xa_air_sroa_vec_len(R) ->
    S = maps:get(3, xa_air_sroa_r_slots(R), nil),
    case ((xa_air_sroa_r_kind(R) =:= "vec") andalso
        (is_list(S) andalso S =/= []) andalso
        (al_car(S) =:= "i64")) of
        true -> xa_air_sroa_imm_int(al_cdr(S));
        false -> nil
    end.

%% Records the constant facts one instruction defines given the active roots: header and field reads, kind tests,
%% vector lengths and the comparisons over them. Returns `(ci cv cb)`.
xa_air_sroa_const_inst(Ins, Ctx, Good, Cs) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    D0 = xa_air_sroa_dst1(Ins),
    Ci = al_nth(0, Cs),
    Cv = al_nth(1, Cs),
    Cb = al_nth(2, Cs),
    R0 = case (is_list(Args) andalso Args =/= []) of
        true -> xa_air_sroa_op_root(al_car(Args), Ctx, Good);
        false -> nil
    end,
    R1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
        true -> xa_air_sroa_op_root(al_nth(1, Args), Ctx, Good);
        false -> nil
    end,
    case ((D0 =:= nil orelse D0 =:= []) orelse
        maps:is_key(D0, Ci) orelse
        maps:is_key(D0, Cv) orelse
        maps:is_key(D0, Cb)) of
        true -> Cs;
        false -> case (Op =:= "h.const") of
            true -> C = xa_air_sroa_cv_of(al_car(Args), Cv),
            case (C =:= nil orelse C =:= []) of
                true -> Cs;
                false -> [Ci, al_put(Cv, D0, C), Cb]
            end;
            false -> case ((not (R1 =:= nil orelse R1 =:= [])) andalso
                (Op =:= "l.load") andalso
                al_truthy(xa_air_sroa_hdr_load_p(R1, Args))) of
                true -> [al_put(Ci, D0, xa_air_sroa_r_hdr(R1)), Cv, Cb];
                false -> case ((not (R1 =:= nil orelse R1 =:= [])) andalso (Op =:= "l.load")) of
                    true -> F = xa_air_sroa_field_op(R1, Op, Args, Ci, Cv),
                    Ty = xa_air_sroa_imm_type(al_nth(0, Args)),
                    case (F =:= nil orelse F =:= []) of
                        true -> Cs;
                        false -> case (Ty =:= "i64") of
                            true -> K = xa_air_sroa_ci_of(F, Ci),
                            case (K =:= nil orelse K =:= []) of
                                true -> Cs;
                                false -> [al_put(Ci, D0, K), Cv, Cb]
                            end;
                            false -> case (Ty =:= "val") of
                                true -> C_1 = xa_air_sroa_cv_of(F, Cv),
                                case (C_1 =:= nil orelse C_1 =:= []) of
                                    true -> Cs;
                                    false -> [Ci, al_put(Cv, D0, C_1), Cb]
                                end;
                                false -> Cs
                            end
                        end
                    end;
                    false -> case ((not (R1 =:= nil orelse R1 =:= [])) andalso
                        (Op =:= "h.is") andalso
                        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-kind')) of
                        true -> K_1 = xa_air_sroa_kind_test(R1, al_str(al_nth(1, al_car(Args)))),
                        case (K_1 =:= nil orelse K_1 =:= []) of
                            true -> Cs;
                            false ->
                                [
                                    Ci,
                                    Cv,
                                    al_put(Cb, D0, case (K_1 =:= yes) of
                                        true -> '$alien:sym:true';
                                        false -> '$alien:sym:false'
                                    end)
                                ]
                        end;
                        false -> case ((not (R0 =:= nil orelse R0 =:= [])) andalso (Op =:= "h.null?")) of
                            true -> [Ci, Cv, al_put(Cb, D0, '$alien:sym:false')];
                            false -> case ((not (R0 =:= nil orelse R0 =:= [])) andalso (Op =:= "h.vec.len")) of
                                true -> N = xa_air_sroa_vec_len(R0),
                                case (N =:= nil orelse N =:= []) of
                                    true -> Cs;
                                    false -> [Ci, al_put(Cv, D0, al_cons(i, N)), Cb]
                                end;
                                false -> case ((not (R0 =:= nil orelse R0 =:= [])) andalso
                                    ((Op =:= "h.car") orelse (Op =:= "h.cdr") orelse (Op =:= "h.vec.ref"))) of
                                    true -> F_1 = xa_air_sroa_field_op(R0, Op, Args, Ci, Cv),
                                    C_2 = case (F_1 =:= nil orelse F_1 =:= []) of
                                        true -> nil;
                                        false -> xa_air_sroa_cv_of(F_1, Cv)
                                    end,
                                    case (C_2 =:= nil orelse C_2 =:= []) of
                                        true -> Cs;
                                        false -> [Ci, al_put(Cv, D0, C_2), Cb]
                                    end;
                                    false -> case ((Op =:= "l.shr") orelse (Op =:= "l.and")) of
                                        true -> K_2 = xa_air_sroa_fold_i64(Op, Args, Ci),
                                        case (K_2 =:= nil orelse K_2 =:= []) of
                                            true -> Cs;
                                            false -> [al_put(Ci, D0, K_2), Cv, Cb]
                                        end;
                                        false -> case ((al_len(Op) > 2) andalso (al_sub(Op, 0, 2) =:= "l.") andalso (xa_list_len(Args) =:= 2)) of
                                            true -> T1 = xa_air_sroa_fold_cmp(Op, Args, Ci),
                                            case (T1 =:= nil orelse T1 =:= []) of
                                                true -> Cs;
                                                false -> [Ci, Cv, al_put(Cb, D0, T1)]
                                            end;
                                            false -> case ((al_len(Op) > 2) andalso (al_sub(Op, 0, 2) =:= "h.") andalso (xa_list_len(Args) =:= 2)) of
                                                true -> T1_1 = xa_air_sroa_fold_vcmp(Op, Args, Cv),
                                                case (T1_1 =:= nil orelse T1_1 =:= []) of
                                                    true -> Cs;
                                                    false -> [Ci, Cv, al_put(Cb, D0, T1_1)]
                                                end;
                                                false -> Cs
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

%% Constant sweep over one block's instructions.
xa_air_sroa_const_insts(Insts, I, N, Ctx, Good, Cs) ->
    case (I >= N) of
        true -> Cs;
        false ->
            xa_air_sroa_const_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Ctx,
                Good,
                xa_air_sroa_const_inst(al_at(Insts, I), Ctx, Good, Cs)
            )
    end.

%% Constant sweeps over all blocks, repeated (bounded by `fuel`) until no new fact appears. Returns `(ci cv cb)`.
% -spec xa_air_sroa_consts(any(), any(), any(), any(), any(), any(), integer(), integer()) -> any().
xa_air_sroa_consts(Blocks, B, Nb, Ctx, Good, Cs, Fuel, N0) ->
    case (B >= Nb) of
        true ->
            N1 = al_wrap((al_len(al_nth(0, Cs)) + al_wrap((al_len(al_nth(1, Cs)) + al_len(al_nth(2, Cs)))))),
            case ((Fuel > 0) andalso (not (N1 =:= N0))) of
                true -> xa_air_sroa_consts(Blocks, 0, Nb, Ctx, Good, Cs, al_wrap((Fuel - 1)), N1);
                false -> Cs
            end;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_sroa_consts(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Ctx,
                Good,
                xa_air_sroa_const_insts(Insts, 0, al_len(Insts), Ctx, Good, Cs),
                Fuel,
                N0
            )
    end.

%% Successor block names of one block under the decided branches of `cb` (instruction-level targets included).
xa_air_sroa_succ_names(Blk, Cb) ->
    Term = xa_air_opt_cfold_term(xa_air_blk_term(Blk), Cb),
    Insts = xa_air_blk_insts(Blk),
    xa_air_sroa_inst_succs(Insts, 0, al_len(Insts), xa_air_sroa_edge_names(xa_air_term_args(Term), nil)).

%% Appends the instruction-level block-reference targets of `insts` to `acc`.
xa_air_sroa_inst_succs(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_sroa_inst_succs(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_sroa_edge_names(xa_air_inst_args(al_at(Insts, I)), Acc)
            )
    end.

%% Prepends the block-reference target names of `ops` to `acc`.
xa_air_sroa_edge_names(Ops, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case (Tag =:= 'blk-ref') of
                true -> xa_air_sroa_edge_names(al_cdr(Ops), al_cons(al_nth(1, Op), Acc));
                false -> case (Tag =:= 'sw-arm') of
                    true -> xa_air_sroa_edge_names(al_cons(al_nth(2, Op), al_cdr(Ops)), Acc);
                    false -> xa_air_sroa_edge_names(al_cdr(Ops), Acc)
                end
            end
    end.

%% Worklist reachability from the entry block over decided edges. Returns the set of reachable block names.
xa_air_sroa_reach(Work, Blocks, Blkidx, Cb, Seen) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> Seen;
        false ->
            Nm = al_car(Work),
            case maps:is_key(Nm, Seen) of
                true -> xa_air_sroa_reach(al_cdr(Work), Blocks, Blkidx, Cb, Seen);
                false ->
                    Bi = maps:get(Nm, Blkidx, nil),
                    case (Bi =:= nil orelse Bi =:= []) of
                        true -> xa_air_sroa_reach(al_cdr(Work), Blocks, Blkidx, Cb, Seen);
                        false ->
                            xa_air_sroa_reach(
                                xa_append_fast(xa_air_sroa_succ_names(al_at(Blocks, Bi), Cb), al_cdr(Work)),
                                Blocks,
                                Blkidx,
                                Cb,
                                al_put(Seen, Nm, true)
                            )
                    end
            end
    end.

%% Positions of the operands of `args` that alias an active root, as a list of `(pos . root-name)`. An alias nested in
%% a `blk-ref` or `sw-arm` operand (an `h.case` target argument) gets position -1, which no use action accepts.
xa_air_sroa_alias_args(Args, J, Ctx, Good, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Args),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            Nm = xa_air_sroa_vname(Op),
            Rn = case (Nm =:= nil orelse Nm =:= []) of
                true -> nil;
                false -> maps:get(Nm, al_nth(1, Ctx), nil)
            end,
            xa_air_sroa_alias_args(
                al_cdr(Args),
                al_wrap((J + 1)),
                Ctx,
                Good,
                case ((Tag =:= 'blk-ref') orelse (Tag =:= 'sw-arm')) of
                    true -> xa_air_sroa_alias_nested([Op], Ctx, Good, Acc);
                    false -> case ((not (Rn =:= nil orelse Rn =:= [])) andalso maps:is_key(Rn, Good)) of
                        true -> al_cons(al_cons(J, Rn), Acc);
                        false -> Acc
                    end
                end
            )
    end.

%% Worklist walk of nested `blk-ref` / `sw-arm` operands: every active alias found is recorded at position -1.
xa_air_sroa_alias_nested(Ops, Ctx, Good, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            Nm = xa_air_sroa_vname(Op),
            Rn = case (Nm =:= nil orelse Nm =:= []) of
                true -> nil;
                false -> maps:get(Nm, al_nth(1, Ctx), nil)
            end,
            case (Tag =:= 'blk-ref') of
                true -> xa_air_sroa_alias_nested(xa_append_fast(al_nth(2, Op), al_cdr(Ops)), Ctx, Good, Acc);
                false -> case (Tag =:= 'sw-arm') of
                    true -> xa_air_sroa_alias_nested(al_cons(al_nth(2, Op), al_cdr(Ops)), Ctx, Good, Acc);
                    false -> case ((not (Rn =:= nil orelse Rn =:= [])) andalso maps:is_key(Rn, Good)) of
                        true -> xa_air_sroa_alias_nested(al_cdr(Ops), Ctx, Good, al_cons(al_cons(-1, Rn), Acc));
                        false -> xa_air_sroa_alias_nested(al_cdr(Ops), Ctx, Good, Acc)
                    end
                end
            end
    end.

%% Marks every root of a `(pos . root)` list bad.
xa_air_sroa_mark_bad(Hits, Bad) ->
    case (Hits =:= nil orelse Hits =:= []) of
        true -> Bad;
        false -> xa_air_sroa_mark_bad(al_cdr(Hits), al_put(Bad, al_cdr(al_car(Hits)), true))
    end.

%% Rewrite action for one use of root `r` at operand `pos` of instruction `ins`, or nil when the use escapes:
%% 'del (a decided forwarding check whose result `alias` maps to the same root `rn`), `(rep inst)` or
%% `(val dst type operand)` for a field read.
xa_air_sroa_use_action(R, Rn, Pos, Ins, Cs, Alias) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    Src = xa_air_inst_src(Ins),
    Ci = al_nth(0, Cs),
    Cv = al_nth(1, Cs),
    case (Pos < 0) of
        true -> nil;
        false -> case (not ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts)))) of
            true -> nil;
            false -> case (((Op =:= "h.refine") orelse (Op =:= "h.check")) andalso
                (not (maps:get(xa_air_v_dst_name(al_car(Dsts)), Alias, nil) =:= Rn))) of
                true -> nil;
                false -> case ((Op =:= "h.refine") andalso
                    (Pos =:= 0) andalso
                    (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-fact')) of
                    true -> case (xa_air_sroa_fact_test(R, al_nth(1, al_nth(1, Args))) =:= yes) of
                        true -> del;
                        false -> nil
                    end;
                    false -> case ((Op =:= "h.check") andalso (Pos =:= 1) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-kind')) of
                        true -> case (xa_air_sroa_kind_test(R, al_str(al_nth(1, al_car(Args)))) =:= yes) of
                            true -> del;
                            false -> nil
                        end;
                        false -> case ((Op =:= "h.is") andalso (Pos =:= 1) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-kind')) of
                            true -> K = xa_air_sroa_kind_test(R, al_str(al_nth(1, al_car(Args)))),
                            case (K =:= nil orelse K =:= []) of
                                true -> nil;
                                false -> [rep, xa_air_opt_h_b1_fold_inst(Dsts, Src, nil, (K =:= yes))]
                            end;
                            false -> case ((Op =:= "h.null?") andalso (Pos =:= 0)) of
                                true -> [rep, xa_air_opt_h_b1_fold_inst(Dsts, Src, nil, nil)];
                                false -> case ((Op =:= "l.load") andalso (Pos =:= 1) andalso al_truthy(xa_air_sroa_hdr_load_p(R, Args))) of
                                    true -> [rep, xa_air_mk_inst(Dsts, "l.add", [['imm-i', xa_air_sroa_r_hdr(R)], ['imm-i', 0]], nil, Src, nil)];
                                    false -> case ((Op =:= "h.vec.len") andalso (Pos =:= 0) andalso (not al_null(xa_air_sroa_vec_len(R)))) of
                                        true -> C = ['imm-i', xa_air_sroa_vec_len(R)],
                                        [rep, xa_air_mk_inst(Dsts, "h.const", [C], ["fix"], Src, nil)];
                                        false -> case (((Op =:= "l.load") andalso (Pos =:= 1)) orelse
                                            ((Pos =:= 0) andalso ((Op =:= "h.car") orelse (Op =:= "h.cdr") orelse (Op =:= "h.vec.ref")))) of
                                            true -> F = xa_air_sroa_field_op(R, Op, Args, Ci, Cv),
                                            Ty = case (Op =:= "l.load") of
                                                true -> xa_air_sroa_imm_type(al_nth(0, Args));
                                                false -> "val"
                                            end,
                                            case (F =:= nil orelse F =:= []) of
                                                true -> nil;
                                                false -> [val, xa_air_v_dst_name(al_car(Dsts)), Ty, F]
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

%% Classifies the instructions of one reachable block. Returns `(bad acts)`, `acts` mapping a root name to its list of
%% `(key . action)`.
xa_air_sroa_classify_insts(Insts, I, N, B, Ctx, Good, Cs, Bad, Acts) ->
    case (I >= N) of
        true -> [Bad, Acts];
        false ->
            Ins = al_at(Insts, I),
            Hits = xa_air_sroa_alias_args(xa_air_inst_args(Ins), 0, Ctx, Good, nil),
            case (Hits =:= nil orelse Hits =:= []) of
                true -> xa_air_sroa_classify_insts(Insts, al_wrap((I + 1)), N, B, Ctx, Good, Cs, Bad, Acts);
                false -> case al_pairp(al_cdr(Hits)) of
                    true -> xa_air_sroa_classify_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Ctx,
                        Good,
                        Cs,
                        xa_air_sroa_mark_bad(Hits, Bad),
                        Acts
                    );
                    false -> Rn = al_cdr(al_car(Hits)),
                    A = xa_air_sroa_use_action(
                        maps:get(Rn, al_nth(0, Ctx), nil),
                        Rn,
                        al_car(al_car(Hits)),
                        Ins,
                        Cs,
                        al_nth(1, Ctx)
                    ),
                    case (A =:= nil orelse A =:= []) of
                        true ->
                            xa_air_sroa_classify_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Ctx,
                                Good,
                                Cs,
                                al_put(Bad, Rn, true),
                                Acts
                            );
                        false ->
                            xa_air_sroa_classify_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Ctx,
                                Good,
                                Cs,
                                Bad,
                                al_put(Acts, Rn, al_cons(al_cons(xa_air_sroa_key(B, I), A), maps:get(Rn, Acts, nil)))
                            )
                    end
                end
            end
    end.

%% Checks the block-reference arguments of a reachable terminator: an active alias may only flow into a parameter that
%% aliases the same root. Returns the updated bad set.
xa_air_sroa_classify_edge(Bname, Args, J, Ctx, Good, Bad) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Bad;
        false ->
            Nm = xa_air_sroa_vname(al_car(Args)),
            Rn = case (Nm =:= nil orelse Nm =:= []) of
                true -> nil;
                false -> maps:get(Nm, al_nth(1, Ctx), nil)
            end,
            Pn = xa_air_sroa_param_name_at(Ctx, Bname, J),
            Ok = case (Rn =:= nil orelse Rn =:= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not maps:is_key(Rn, Good)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case ((not (Pn =:= nil orelse Pn =:= [])) andalso
                                maps:is_key(Pn, al_nth(4, Ctx)) andalso
                                (maps:get(Pn, al_nth(1, Ctx), nil) =:= Rn)) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xa_air_sroa_grp_edge_p(Ctx, Good, Pn, Rn)
                            end
                    end
            end,
            xa_air_sroa_classify_edge(
                Bname,
                al_cdr(Args),
                al_wrap((J + 1)),
                Ctx,
                Good,
                case al_truthy(Ok) of
                    true -> Bad;
                    false -> al_put(Bad, Rn, true)
                end
            )
    end.

%% True when root `rn` may flow into active phi-group parameter `pn`: a parameter or feeding root of the same group.
xa_air_sroa_grp_edge_p(Ctx, Good, Pn, Rn) ->
    Gid = case (Pn =:= nil orelse Pn =:= []) of
        true -> nil;
        false -> maps:get(Pn, al_nth(6, Ctx), nil)
    end,
    case (not (Gid =:= nil orelse Gid =:= [])) of
        true ->
            case maps:is_key(Pn, Good) of
                true ->
                    case (maps:get(Rn, al_nth(6, Ctx), nil) =:= Gid) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_sroa_int_in_p(Gid, maps:get(Rn, al_nth(7, Ctx), nil))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Name of parameter `j` of block `bname`, or nil.
xa_air_sroa_param_name_at(Ctx, Bname, J) ->
    Bi = maps:get(Bname, al_nth(3, Ctx), nil),
    case (Bi =:= nil orelse Bi =:= []) of
        true -> nil;
        false ->
            P = al_nth(J, xa_air_blk_params(al_at(al_nth(2, Ctx), Bi))),
            case (P =:= nil orelse P =:= []) of
                true -> nil;
                false -> xa_air_v_param_name(P)
            end
    end.

%% Checks all operands of a reachable terminator (decided branches folded first): a direct alias operand escapes.
xa_air_sroa_classify_term(Ops, Ctx, Good, Bad) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Bad;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case (Tag =:= 'blk-ref') of
                true -> xa_air_sroa_classify_term(
                    al_cdr(Ops),
                    Ctx,
                    Good,
                    xa_air_sroa_classify_edge(al_nth(1, Op), al_nth(2, Op), 0, Ctx, Good, Bad)
                );
                false -> case (Tag =:= 'sw-arm') of
                    true -> xa_air_sroa_classify_term(al_cons(al_nth(2, Op), al_cdr(Ops)), Ctx, Good, Bad);
                    false -> xa_air_sroa_classify_term(
                        al_cdr(Ops),
                        Ctx,
                        Good,
                        xa_air_sroa_mark_bad(xa_air_sroa_alias_args([Op], 0, Ctx, Good, nil), Bad)
                    )
                end
            end
    end.

%% Classifies every reachable block. Returns `(bad acts)`.
xa_air_sroa_classify(Blocks, B, Nb, Ctx, Good, Cs, Reach, Bad, Acts) ->
    case (B >= Nb) of
        true -> [Bad, Acts];
        false ->
            Blk = al_at(Blocks, B),
            case (not maps:is_key(xa_air_blk_name(Blk), Reach)) of
                true -> xa_air_sroa_classify(Blocks, al_wrap((B + 1)), Nb, Ctx, Good, Cs, Reach, Bad, Acts);
                false ->
                    Insts = xa_air_blk_insts(Blk),
                    R = xa_air_sroa_classify_insts(Insts, 0, al_len(Insts), B, Ctx, Good, Cs, Bad, Acts),
                    Term = xa_air_opt_cfold_term(xa_air_blk_term(Blk), al_nth(2, Cs)),
                    Bad2 = xa_air_sroa_classify_term(xa_air_term_args(Term), Ctx, Good, al_nth(0, R)),
                    xa_air_sroa_classify(Blocks, al_wrap((B + 1)), Nb, Ctx, Good, Cs, Reach, Bad2, al_nth(1, R))
            end
    end.

%% Removes the roots of `names` that `bad` holds from the active set. Returns `(good . removed-any)`.
xa_air_sroa_drop_bad(Names, Bad, Good, Chg) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Good, Chg);
        false -> case (maps:is_key(al_car(Names), Bad) andalso maps:is_key(al_car(Names), Good)) of
            true -> xa_air_sroa_drop_bad(al_cdr(Names), Bad, maps:remove(al_car(Names), Good), true);
            false -> xa_air_sroa_drop_bad(al_cdr(Names), Bad, Good, Chg)
        end
    end.

%% Shrinks the active root set to a fixed point: constant facts and reachability come from the active roots only, and a
%% root with an escaping use in a reachable block leaves the set. Returns `(good cs reach acts)`.
% -spec xa_air_sroa_solve(any(), any(), integer()) -> any().
xa_air_sroa_solve(Ctx, Good, Fuel) ->
    Blocks = al_nth(2, Ctx),
    Nb = al_len(Blocks),
    Cs = xa_air_sroa_consts(Blocks, 0, Nb, Ctx, Good, [#{}, #{}, #{}], 6, 0),
    Reach = xa_air_sroa_reach([xa_air_blk_name(al_at(Blocks, 0))], Blocks, al_nth(3, Ctx), al_nth(2, Cs), #{}),
    Cr = xa_air_sroa_classify(Blocks, 0, Nb, Ctx, Good, Cs, Reach, #{}, #{}),
    Dr = xa_air_sroa_drop_bad(al_nth(5, Ctx), al_nth(0, Cr), Good, nil),
    Gp = xa_air_sroa_grp_prop(maps:keys(al_nth(8, Ctx)), al_nth(8, Ctx), al_car(Dr), nil),
    Chg = case al_cdr(Dr) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Gp) end,
    case (al_truthy(Chg) andalso (Fuel > 0) andalso (al_len(al_car(Gp)) > 0)) of
        true -> xa_air_sroa_solve(Ctx, al_car(Gp), al_wrap((Fuel - 1)));
        false ->
            [
                case al_truthy(Chg) of
                    true -> #{};
                    false -> Good
                end,
                Cs,
                Reach,
                al_nth(1, Cr)
            ]
    end.

%% Drops every parameter of a phi group that has a parameter or feeding root outside the active set. Returns
%% `(good . removed-any)`.
xa_air_sroa_grp_prop(Gids, Gmem, Good, Chg) ->
    case (Gids =:= nil orelse Gids =:= []) of
        true -> al_cons(Good, Chg);
        false ->
            M = maps:get(al_car(Gids), Gmem, nil),
            Dead = ((not al_truthy(xa_air_sroa_all_in_p(al_car(M), Good))) orelse
                (not al_truthy(xa_air_sroa_all_in_p(al_cdr(M), Good)))),
            Live = xa_air_sroa_any_in_p(al_car(M), Good),
            case (al_truthy(Dead) andalso al_truthy(Live)) of
                true -> xa_air_sroa_grp_prop(al_cdr(Gids), Gmem, xa_air_sroa_del_all(al_car(M), Good), true);
                false -> xa_air_sroa_grp_prop(al_cdr(Gids), Gmem, Good, Chg)
            end
    end.

%% True when the set `s` holds every name of `xs`.
xa_air_sroa_all_in_p(Xs, S) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not maps:is_key(al_car(Xs), S)) of
            true -> nil;
            false -> xa_air_sroa_all_in_p(al_cdr(Xs), S)
        end
    end.

%% True when the set `s` holds some name of `xs`.
xa_air_sroa_any_in_p(Xs, S) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Xs), S) of
            true -> true;
            false -> xa_air_sroa_any_in_p(al_cdr(Xs), S)
        end
    end.

%% Removes every name of `xs` from the set `s`.
xa_air_sroa_del_all(Xs, S) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> S;
        false ->
            xa_air_sroa_del_all(
                al_cdr(Xs),
                case maps:is_key(al_car(Xs), S) of
                    true -> maps:remove(al_car(Xs), S);
                    false -> S
                end
            )
    end.

%% Builds the rewrite tables of the surviving roots: `(act subst dead drop)` with `act` (key -> action), `subst`
%% (field read dst -> variable), `dead` (alias names) and `drop` (block name -> dropped parameter indices).
xa_air_sroa_plan(Names, Ctx, Good, Acts, Tbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Tbl;
        false ->
            Rn = al_car(Names),
            case (not maps:is_key(Rn, Good)) of
                true -> xa_air_sroa_plan(al_cdr(Names), Ctx, Good, Acts, Tbl);
                false ->
                    R = maps:get(Rn, al_nth(0, Ctx), nil),
                    Act0 = xa_air_sroa_plan_dels(al_cons(al_nth(6, R), al_nth(7, R)), al_nth(0, Tbl)),
                    St = xa_air_sroa_plan_acts(maps:get(Rn, Acts, nil), Act0, al_nth(1, Tbl)),
                    xa_air_sroa_plan(
                        al_cdr(Names),
                        Ctx,
                        Good,
                        Acts,
                        [al_car(St), al_cdr(St), al_nth(2, Tbl), al_nth(3, Tbl)]
                    )
            end
    end.

%% Marks the defining, allocation and store instruction keys of a surviving root for deletion.
xa_air_sroa_plan_dels(Keys, Act) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Act;
        false -> case al_null(al_car(Keys)) of
            true -> xa_air_sroa_plan_dels(al_cdr(Keys), Act);
            false -> xa_air_sroa_plan_dels(al_cdr(Keys), al_put(Act, al_car(Keys), del))
        end
    end.

%% Adds one root's use actions to `act`, routing variable field reads into `subst`. Returns `(act . subst)`.
xa_air_sroa_plan_acts(As, Act, Subst) ->
    case (As =:= nil orelse As =:= []) of
        true -> al_cons(Act, Subst);
        false ->
            K = al_car(al_car(As)),
            A = al_cdr(al_car(As)),
            case ((is_list(A) andalso A =/= []) andalso
                (al_car(A) =:= val) andalso
                (xa_air_v_op_tag(al_nth(3, A)) =:= var)) of
                true -> xa_air_sroa_plan_acts(al_cdr(As), al_put(Act, K, del), al_put(Subst, al_nth(1, A), al_nth(3, A)));
                false -> xa_air_sroa_plan_acts(al_cdr(As), al_put(Act, K, A), Subst)
            end
    end.

%% Collects the dead alias names and dropped block parameters of the surviving roots by walking the alias names.
xa_air_sroa_plan_aliases(Anames, Ctx, Good, Dead, Drop) ->
    case (Anames =:= nil orelse Anames =:= []) of
        true -> al_cons(Dead, Drop);
        false ->
            Nm = al_car(Anames),
            Rn = maps:get(Nm, al_nth(1, Ctx), nil),
            Pp = maps:get(Nm, al_nth(4, Ctx), nil),
            case (not maps:is_key(Rn, Good)) of
                true -> xa_air_sroa_plan_aliases(al_cdr(Anames), Ctx, Good, Dead, Drop);
                false ->
                    xa_air_sroa_plan_aliases(
                        al_cdr(Anames),
                        Ctx,
                        Good,
                        al_put(Dead, Nm, true),
                        case (Pp =:= nil orelse Pp =:= []) of
                            true -> Drop;
                            false -> al_put(Drop, al_car(Pp), al_cons(al_cdr(Pp), maps:get(al_car(Pp), Drop, nil)))
                        end
                    )
            end
    end.

%% Resolves an operand through the substitution map (bounded chain walk).
% -spec xa_air_sroa_resolve(any(), any(), integer()) -> any().
xa_air_sroa_resolve(Op, Subst, Fuel) ->
    Nm = xa_air_sroa_vname(Op),
    Rep = case (Nm =:= nil orelse Nm =:= []) of
        true -> nil;
        false -> maps:get(Nm, Subst, nil)
    end,
    case ((Rep =:= nil orelse Rep =:= []) orelse (Fuel =< 0)) of
        true -> Op;
        false -> xa_air_sroa_resolve(Rep, Subst, al_wrap((Fuel - 1)))
    end.

%% True when integer `j` occurs in list `xs`.
xa_air_sroa_int_in_p(J, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= J) of
            true -> true;
            false -> xa_air_sroa_int_in_p(J, al_cdr(Xs))
        end
    end.

%% Substitutes operands under the plan `tbl`, dropping or expanding the arguments of removed or split parameters.
xa_air_sroa_subst_ops(Ops, Tbl, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            xa_air_sroa_subst_ops(
                al_cdr(Ops),
                Tbl,
                al_cons(case (Tag =:= var) of
                    true -> xa_air_sroa_resolve(Op, al_nth(1, Tbl), 64);
                    false -> case (Tag =:= 'blk-ref') of
                        true -> xa_air_sroa_subst_blk_ref(Op, Tbl);
                        false -> case ((Tag =:= 'sw-arm') andalso (xa_air_v_op_tag(al_nth(2, Op)) =:= 'blk-ref')) of
                            true -> ['sw-arm', al_nth(1, Op), xa_air_sroa_subst_blk_ref(al_nth(2, Op), Tbl)];
                            false -> Op
                        end
                    end
                end, Acc)
            )
    end.

%% Block reference with the arguments of its target's removed parameters dropped, split ones expanded, rest substituted.
xa_air_sroa_subst_blk_ref(Op, Tbl) ->
    [
        'blk-ref',
        al_nth(1, Op),
        xa_air_sroa_drop_args(
            al_nth(2, Op),
            0,
            maps:get(al_nth(1, Op), al_nth(3, Tbl), nil),
            maps:get(al_nth(1, Op), al_nth(4, Tbl), nil),
            Tbl,
            nil
        )
    ].

%% Block-reference argument list without the dropped indices `dj`, split indices `sp` expanded, the rest substituted.
xa_air_sroa_drop_args(Args, J, Dj, Sp, Tbl, Acc) ->
    Se = case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> xa_air_sroa_assq(J, Sp)
    end,
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_air_sroa_int_in_p(J, Dj)) of
            true -> xa_air_sroa_drop_args(al_cdr(Args), al_wrap((J + 1)), Dj, Sp, Tbl, Acc);
            false -> case (not (Se =:= nil orelse Se =:= [])) of
                true -> xa_air_sroa_drop_args(
                    al_cdr(Args),
                    al_wrap((J + 1)),
                    Dj,
                    Sp,
                    Tbl,
                    xa_air_sroa_expand(al_car(Args), al_cdr(Se), Tbl, Acc)
                );
                false -> xa_air_sroa_drop_args(
                    al_cdr(Args),
                    al_wrap((J + 1)),
                    Dj,
                    Sp,
                    Tbl,
                    al_cons(xa_air_sroa_resolve(al_car(Args), al_nth(1, Tbl), 64), Acc)
                )
            end
        end
    end.

%% Entry `(j . specs)` of a split list, or nil.
xa_air_sroa_assq(J, Sp) ->
    case (Sp =:= nil orelse Sp =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Sp)) =:= J) of
            true -> al_car(Sp);
            false -> xa_air_sroa_assq(J, al_cdr(Sp))
        end
    end.

%% Pushes the field operands (spec order) of the root an argument into a split parameter aliases onto `acc`.
xa_air_sroa_expand(Op, Specs, Tbl, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Acc;
        false ->
            Ctx = al_nth(5, Tbl),
            R = maps:get(maps:get(xa_air_sroa_vname(Op), al_nth(1, Ctx), nil), al_nth(0, Ctx), nil),
            K = al_nth(0, al_car(Specs)),
            F = case (K =:= -1) of
                true -> al_nth(0, xa_air_sroa_r_elems(R));
                false -> case (K =:= -2) of
                    true -> al_nth(1, xa_air_sroa_r_elems(R));
                    false -> al_cdr(maps:get(K, xa_air_sroa_r_slots(R), nil))
                end
            end,
            xa_air_sroa_expand(Op, al_cdr(Specs), Tbl, al_cons(xa_air_sroa_resolve(F, al_nth(1, Tbl), 64), Acc))
    end.

%% Facts with `len-of` references renamed through `subst` and dropped when they name a dead alias or a non-variable.
xa_air_sroa_facts(Facts, Subst, Dead, Acc) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Facts),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= "len-of") andalso al_pairp(al_cdr(F))) of
                true ->
                    Rep = xa_air_sroa_resolve([var, al_nth(1, F)], Subst, 64),
                    xa_air_sroa_facts(
                        al_cdr(Facts),
                        Subst,
                        Dead,
                        case ((not (al_car(Rep) =:= var)) orelse maps:is_key(al_nth(1, Rep), Dead)) of
                            true -> Acc;
                            false -> al_cons(["len-of", al_nth(1, Rep)], Acc)
                        end
                    );
                false -> xa_air_sroa_facts(al_cdr(Facts), Subst, Dead, al_cons(F, Acc))
            end
    end.

%% Materializes a non-variable field operand read into `dst` of type `ty` (`h.const` or `l.add k 0`).
xa_air_sroa_remat(Dst, Ty, Op, Src) ->
    case (Ty =:= "i64") of
        true -> xa_air_mk_inst([[Dst, "i64"]], "l.add", [Op, ['imm-i', 0]], nil, Src, nil);
        false -> xa_air_mk_inst([[Dst, "val"]], "h.const", [Op], nil, Src, nil)
    end.

%% Rewrites one block's instructions under the plan. Returns the new instruction list (reversed in `acc`).
xa_air_sroa_rw_insts(Insts, I, N, B, Tbl, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(Insts, I),
            A = maps:get(xa_air_sroa_key(B, I), al_nth(0, Tbl), nil),
            Subst = al_nth(1, Tbl),
            case (A =:= del) of
                true -> xa_air_sroa_rw_insts(Insts, al_wrap((I + 1)), N, B, Tbl, Acc);
                false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= rep)) of
                    true -> xa_air_sroa_rw_insts(Insts, al_wrap((I + 1)), N, B, Tbl, al_cons(al_nth(1, A), Acc));
                    false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= val)) of
                        true -> xa_air_sroa_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            B,
                            Tbl,
                            al_cons(xa_air_sroa_remat(
                                al_nth(1, A),
                                al_nth(2, A),
                                xa_air_sroa_resolve(al_nth(3, A), Subst, 64),
                                xa_air_inst_src(Ins)
                            ), Acc)
                        );
                        false -> xa_air_sroa_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            B,
                            Tbl,
                            al_cons(xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                xa_air_inst_op(Ins),
                                xa_air_sroa_subst_ops(xa_air_inst_args(Ins), Tbl, nil),
                                xa_air_sroa_facts(xa_air_inst_facts(Ins), Subst, al_nth(2, Tbl), nil),
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            ), Acc)
                        )
                    end
                end
            end
    end.

%% Block parameters without the dropped indices, split ones replaced by their field parameters, the `len-of` facts of
%% the rest renamed like instruction facts.
xa_air_sroa_rw_params(Ps, J, Dj, Sp, Tbl, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_air_sroa_int_in_p(J, Dj)) of
            true -> xa_air_sroa_rw_params(al_cdr(Ps), al_wrap((J + 1)), Dj, Sp, Tbl, Acc);
            false -> case (not al_null(xa_air_sroa_assq(J, Sp))) of
                true -> xa_air_sroa_rw_params(
                    al_cdr(Ps),
                    al_wrap((J + 1)),
                    Dj,
                    Sp,
                    Tbl,
                    xa_air_sroa_spec_params(al_cdr(xa_air_sroa_assq(J, Sp)), Acc)
                );
                false -> P = al_car(Ps),
                xa_air_sroa_rw_params(
                    al_cdr(Ps),
                    al_wrap((J + 1)),
                    Dj,
                    Sp,
                    Tbl,
                    al_cons(case (al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                        true -> [al_nth(0, P), al_nth(1, P), xa_air_sroa_facts(al_nth(2, P), al_nth(1, Tbl), al_nth(2, Tbl), nil)];
                        false -> P
                    end, Acc)
                )
            end
        end
    end.

%% Rewrites every reachable block (decided branches become jumps) and drops the unreachable ones.
xa_air_sroa_rw_blocks(Blocks, B, Nb, Reach, Cb, Tbl, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            case (not maps:is_key(Bname, Reach)) of
                true -> xa_air_sroa_rw_blocks(Blocks, al_wrap((B + 1)), Nb, Reach, Cb, Tbl, Acc);
                false ->
                    Insts = xa_air_blk_insts(Blk),
                    Term = xa_air_opt_cfold_term(xa_air_blk_term(Blk), Cb),
                    Nterm = xa_air_mk_term(
                        xa_air_term_op(Term),
                        xa_air_sroa_subst_ops(xa_air_term_args(Term), Tbl, nil),
                        xa_air_term_src(Term),
                        xa_air_term_attrs(Term)
                    ),
                    Nblk = xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        Bname,
                        xa_air_sroa_rw_params(
                            xa_air_blk_params(Blk),
                            0,
                            maps:get(Bname, al_nth(3, Tbl), nil),
                            maps:get(Bname, al_nth(4, Tbl), nil),
                            Tbl,
                            nil
                        ),
                        xa_air_list_to_vec(xa_air_sroa_rw_insts(Insts, 0, al_len(Insts), B, Tbl, nil)),
                        Nterm,
                        xa_air_blk_attrs(Blk)
                    ),
                    xa_air_sroa_rw_blocks(Blocks, al_wrap((B + 1)), Nb, Reach, Cb, Tbl, al_cons(Nblk, Acc))
            end
    end.

%% Block-name index of a block vector, rebuilt here because an inliner may leave the function's own index stale.
xa_air_sroa_blkidx(Blocks, B, Nb, Idx) ->
    case (B >= Nb) of
        true -> Idx;
        false -> xa_air_sroa_blkidx(Blocks, al_wrap((B + 1)), Nb, al_put(Idx, xa_air_blk_name(al_at(Blocks, B)), B))
    end.

%% Initial active set: every discovered root.
xa_air_sroa_all_good(Names, Good) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Good;
        false -> xa_air_sroa_all_good(al_cdr(Names), al_put(Good, al_car(Names), true))
    end.

%% One SROA round over a function, retried on a loop-versioned copy when nothing changes (extending the guard tails of
%% this pass invocation only when `tails-ok`). Returns `fn` itself when no root survives.
xa_air_sroa_round(Fn, TailsOk) ->
    R = xa_air_sroa_round_core(Fn),
    case (R =:= Fn) of
        true -> xa_air_sroa_version_try(Fn, TailsOk);
        false -> R
    end.

%% One SROA round without loop versioning: discovery, aliasing, loop-carried phi groups, the escape fixed point and
%% the rewrite. Returns `fn` itself when no root survives.
xa_air_sroa_round_core(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Disc = xa_air_sroa_discover(Blocks, Nb),
    Names = al_nth(1, Disc),
    case (Names =:= nil orelse Names =:= []) of
        true -> Fn;
        false ->
            Cfg = xa_air_sroa_cfg_loop(Blocks, 0, Nb, #{}, #{}),
            Af0 = xa_air_sroa_alias_fix(
                Blocks,
                al_car(Cfg),
                al_cdr(Cfg),
                al_nth(2, Disc),
                xa_air_sroa_seed_alias(Names, #{}),
                #{},
                8
            ),
            Gx = xa_air_sroa_gx(Blocks, Nb, Cfg, al_car(Af0), Disc),
            Af = case al_null(al_nth(5, Gx)) of
                true -> Af0;
                false ->
                    xa_air_sroa_alias_fix(
                        Blocks,
                        al_car(Cfg),
                        al_cdr(Cfg),
                        al_nth(2, Disc),
                        xa_air_sroa_seed_alias(al_nth(1, Gx), #{}),
                        #{},
                        8
                    )
            end,
            Blkidx = xa_air_sroa_blkidx(Blocks, 0, Nb, #{}),
            Ctx = [
                al_nth(0, Gx),
                al_car(Af),
                Blocks,
                Blkidx,
                al_cdr(Af),
                al_nth(1, Gx),
                al_nth(2, Gx),
                al_nth(3, Gx),
                al_nth(4, Gx)
            ],
            Sv = xa_air_sroa_solve(
                Ctx,
                xa_air_sroa_all_good(al_nth(1, Gx), #{}),
                al_wrap((2 * al_wrap((xa_list_len(al_nth(1, Gx)) + 1))))
            ),
            case (al_len(al_nth(0, Sv)) =:= 0) of
                true -> Fn;
                false -> xa_air_sroa_apply(Fn, Blocks, Nb, Ctx, Af, Gx, Sv)
            end
    end.

%% Rewrites `fn` under the solved active set `sv`: deletions, field substitutions, dropped and split parameters.
xa_air_sroa_apply(Fn, Blocks, Nb, Ctx, Af, Gx, Sv) ->
    Good = al_nth(0, Sv),
    T0 = xa_air_sroa_plan(al_nth(5, Ctx), Ctx, Good, al_nth(3, Sv), [#{}, #{}, #{}, #{}]),
    Dd = xa_air_sroa_plan_aliases(maps:keys(al_car(Af)), Ctx, Good, #{}, #{}),
    Tbl = [
        al_nth(0, T0),
        al_nth(1, T0),
        al_car(Dd),
        al_cdr(Dd),
        xa_air_sroa_plan_split(al_nth(5, Gx), Good, #{}),
        Ctx
    ],
    xa_air_opt_rebuild_fn(
        Fn,
        xa_air_sroa_rw_blocks(Blocks, 0, Nb, al_nth(2, Sv), al_nth(2, al_nth(1, Sv)), Tbl, nil)
    ).

%% Split table of the surviving group parameters `(p bname j specs)`: block name -> list of `(j . specs)`.
xa_air_sroa_plan_split(Ps, Good, Spl) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Spl;
        false ->
            E = al_car(Ps),
            xa_air_sroa_plan_split(
                al_cdr(Ps),
                Good,
                case maps:is_key(al_nth(0, E), Good) of
                    true -> al_put(Spl, al_nth(1, E), al_cons(al_cons(al_nth(2, E), al_nth(3, E)), maps:get(al_nth(1, E), Spl, nil)));
                    false -> Spl
                end
            )
    end.

%% Field parameters `(name type)` of one split parameter's specs `((slot type name) ...)`, pushed onto `acc`.
xa_air_sroa_spec_params(Specs, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Acc;
        false ->
            xa_air_sroa_spec_params(
                al_cdr(Specs),
                al_cons([al_nth(2, al_car(Specs)), al_nth(1, al_car(Specs)), nil], Acc)
            )
    end.

%% Records the `h.const` symbol or fixnum operand of each destination of one block's instructions into `cvm`.
xa_air_sroa_cv_insts(Insts, I, N, Cvm) ->
    case (I >= N) of
        true -> Cvm;
        false ->
            Ins = al_at(Insts, I),
            D0 = xa_air_sroa_dst1(Ins),
            Args = xa_air_inst_args(Ins),
            A0 = case (is_list(Args) andalso Args =/= []) of
                true -> al_car(Args);
                false -> nil
            end,
            Ok = ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "h.const") andalso
                (is_list(A0) andalso A0 =/= []) andalso
                ((al_car(A0) =:= 'imm-sym') orelse (not al_null(xa_air_sroa_imm_int(A0))))),
            xa_air_sroa_cv_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case al_truthy(Ok) of
                    true -> al_put(Cvm, D0, A0);
                    false -> Cvm
                end
            )
    end.

%% Symbol and fixnum constants of every `h.const` destination of a function.
xa_air_sroa_cv_scan(Blocks, B, Nb, Cvm) ->
    case (B >= Nb) of
        true -> Cvm;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_sroa_cv_scan(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_sroa_cv_insts(Insts, 0, al_len(Insts), Cvm)
            )
    end.

%% Constant immediate a field operand stands for (a symbol or fixnum immediate, or an `h.const` of one), or nil.
xa_air_sroa_op_const(Op, Cvm) ->
    Tag = case (is_list(Op) andalso Op =/= []) of
        true -> al_car(Op);
        false -> nil
    end,
    case (Tag =:= var) of
        true -> maps:get(al_nth(1, Op), Cvm, nil);
        false -> case (Tag =:= 'imm-sym') of
            true -> Op;
            false -> case (not al_null(xa_air_sroa_imm_int(Op))) of
                true -> Op;
                false -> nil
            end
        end
    end.

%% Adds the names one block defines (parameters and destinations) to the set `s`.
xa_air_sroa_defs_insts(Insts, I, N, S) ->
    case (I >= N) of
        true -> S;
        false ->
            xa_air_sroa_defs_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_sroa_defs_dsts(xa_air_inst_dsts(al_at(Insts, I)), S)
            )
    end.

%% Adds the destination names of `ds` (or block parameters) to the set `s`.
xa_air_sroa_defs_dsts(Ds, S) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> S;
        false -> xa_air_sroa_defs_dsts(al_cdr(Ds), al_put(S, al_nth(0, al_car(Ds)), true))
    end.

%% Every SSA name the blocks define (rebuilt here because an inliner may leave the value table stale).
xa_air_sroa_defnames(Blocks, B, Nb, S) ->
    case (B >= Nb) of
        true -> S;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            xa_air_sroa_defnames(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_sroa_defs_insts(Insts, 0, al_len(Insts), xa_air_sroa_defs_dsts(xa_air_blk_params(Blk), S))
            )
    end.

%% Adds the terminator edges of `ops` leaving block `b` to `inc` as `target -> list of (b . args)`.
xa_air_sroa_inc_edges(Ops, B, Inc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Inc;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case (Tag =:= 'blk-ref') of
                true -> xa_air_sroa_inc_edges(
                    al_cdr(Ops),
                    B,
                    al_put(Inc, al_nth(1, Op), al_cons(al_cons(B, al_nth(2, Op)), maps:get(al_nth(1, Op), Inc, nil)))
                );
                false -> case (Tag =:= 'sw-arm') of
                    true -> xa_air_sroa_inc_edges(al_cons(al_nth(2, Op), al_cdr(Ops)), B, Inc);
                    false -> xa_air_sroa_inc_edges(al_cdr(Ops), B, Inc)
                end
            end
    end.

%% Terminator edges into every block with their source block index.
xa_air_sroa_inc_src(Blocks, B, Nb, Inc) ->
    case (B >= Nb) of
        true -> Inc;
        false ->
            xa_air_sroa_inc_src(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_sroa_inc_edges(xa_air_term_args(xa_air_blk_term(al_at(Blocks, B))), B, Inc)
            )
    end.

%% True when every incoming edge `(src . args)` of `es` carries exactly `n` arguments.
xa_air_sroa_src_lens_p(Es, N) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case (not (xa_list_len(al_cdr(al_car(Es))) =:= N)) of
            true -> nil;
            false -> xa_air_sroa_src_lens_p(al_cdr(Es), N)
        end
    end.

%% Adds the unaliased `val` parameters of one block to the candidates `cand` (name -> (block . index)).
xa_air_sroa_gc_params(Ps, J, Bname, Alias, Cand) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Cand;
        false ->
            Nm = xa_air_v_param_name(al_car(Ps)),
            xa_air_sroa_gc_params(
                al_cdr(Ps),
                al_wrap((J + 1)),
                Bname,
                Alias,
                case ((al_str(xa_air_v_param_type(al_car(Ps))) =:= "val") andalso (not maps:is_key(Nm, Alias))) of
                    true -> al_put(Cand, Nm, al_cons(Bname, J));
                    false -> Cand
                end
            )
    end.

%% Candidate phi parameters: unaliased `val` parameters of blocks eligible for aliasing with uniform incoming edges.
xa_air_sroa_gc_blocks(Blocks, B, Nb, Inc, Badt, Alias, Cand) ->
    case (B >= Nb) of
        true -> Cand;
        false ->
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Ps = xa_air_blk_params(Blk),
            Es = maps:get(Bname, Inc, nil),
            xa_air_sroa_gc_blocks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Inc,
                Badt,
                Alias,
                case ((Ps =:= nil orelse Ps =:= []) orelse
                    (Es =:= nil orelse Es =:= []) orelse
                    maps:is_key(Bname, Badt) orelse
                    (not al_truthy(xa_air_sroa_src_lens_p(Es, xa_list_len(Ps))))) of
                    true -> Cand;
                    false -> xa_air_sroa_gc_params(Ps, 0, Bname, Alias, Cand)
                end
            )
    end.

%% Class of an incoming argument of a candidate: 'param (a candidate), 'root (an alias of a discovered root), 'ext (a
%% variable passed by a source block of the set `ext-ok`, or by any block when it is `t`), or nil.
xa_air_sroa_arg_class(Op, Src, Alias, Roots, Cand, ExtOk) ->
    Nm = xa_air_sroa_vname(Op),
    case (Nm =:= nil orelse Nm =:= []) of
        true -> nil;
        false -> case maps:is_key(Nm, Cand) of
            true -> param;
            false -> case (maps:is_key(Nm, Alias) andalso maps:is_key(maps:get(Nm, Alias, nil), Roots)) of
                true -> root;
                false -> case ((not (ExtOk =:= nil orelse ExtOk =:= [])) andalso
                    ((ExtOk =:= true) orelse maps:is_key(Src, ExtOk))) of
                    true -> ext;
                    false -> nil
                end
            end
        end
    end.

%% True when argument `j` of every incoming edge of `es` classifies.
xa_air_sroa_gc_args_ok(Es, J, Alias, Roots, Cand, ExtOk) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case al_null(xa_air_sroa_arg_class(al_nth(J, al_cdr(al_car(Es))), al_car(al_car(Es)), Alias, Roots, Cand, ExtOk)) of
            true -> nil;
            false -> xa_air_sroa_gc_args_ok(al_cdr(Es), J, Alias, Roots, Cand, ExtOk)
        end
    end.

%% One greatest-fixed-point sweep dropping candidates with an unclassifiable incoming argument. Returns (cand . changed).
xa_air_sroa_gc_sweep(Names, Inc, Alias, Roots, Cand, ExtOk, Chg) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Cand, Chg);
        false ->
            Pj = maps:get(al_car(Names), Cand, nil),
            case ((Pj =:= nil orelse Pj =:= []) orelse
                al_truthy(xa_air_sroa_gc_args_ok(maps:get(al_car(Pj), Inc, nil), al_cdr(Pj), Alias, Roots, Cand, ExtOk))) of
                true -> xa_air_sroa_gc_sweep(al_cdr(Names), Inc, Alias, Roots, Cand, ExtOk, Chg);
                false ->
                    xa_air_sroa_gc_sweep(
                        al_cdr(Names),
                        Inc,
                        Alias,
                        Roots,
                        maps:remove(al_car(Names), Cand),
                        ExtOk,
                        true
                    )
            end
    end.

%% Coinductive candidate set: sweeps until stable, or no candidate when `fuel` runs out first.
% -spec xa_air_sroa_gc_fix(any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_sroa_gc_fix(Names, Inc, Alias, Roots, Cand, ExtOk, Fuel) ->
    R = xa_air_sroa_gc_sweep(Names, Inc, Alias, Roots, Cand, ExtOk, nil),
    case (not al_truthy(al_cdr(R))) of
        true -> al_car(R);
        false -> case (Fuel > 0) of
            true -> xa_air_sroa_gc_fix(Names, Inc, Alias, Roots, al_car(R), ExtOk, al_wrap((Fuel - 1)));
            false -> #{}
        end
    end.

%% Appends `(p . q)` for every incoming argument `j` of `es` that names a candidate `q`.
xa_air_sroa_gc_pairs_es(Es, J, P, Cand, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            Q = xa_air_sroa_vname(al_nth(J, al_cdr(al_car(Es)))),
            xa_air_sroa_gc_pairs_es(
                al_cdr(Es),
                J,
                P,
                Cand,
                case ((not (Q =:= nil orelse Q =:= [])) andalso maps:is_key(Q, Cand)) of
                    true -> al_cons(al_cons(P, Q), Acc);
                    false -> Acc
                end
            )
    end.

%% Parameter flow pairs `(p . q)`: candidate `q` passed into candidate `p`.
xa_air_sroa_gc_pairs(Names, Inc, Cand, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Pj = maps:get(al_car(Names), Cand, nil),
            xa_air_sroa_gc_pairs(
                al_cdr(Names),
                Inc,
                Cand,
                case (Pj =:= nil orelse Pj =:= []) of
                    true -> Acc;
                    false -> xa_air_sroa_gc_pairs_es(maps:get(al_car(Pj), Inc, nil), al_cdr(Pj), al_car(Names), Cand, Acc)
                end
            )
    end.

%% Initial component labels: the k-th name gets label k.
% -spec xa_air_sroa_lab_init(any(), integer(), any()) -> any().
xa_air_sroa_lab_init(Names, K, Lab) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Lab;
        false -> xa_air_sroa_lab_init(al_cdr(Names), al_wrap((K + 1)), al_put(Lab, al_car(Names), K))
    end.

%% One label sweep: both ends of each pair take the smaller label. Returns (lab . changed).
xa_air_sroa_lab_sweep(Pairs, Lab, Chg) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> al_cons(Lab, Chg);
        false ->
            P = al_car(al_car(Pairs)),
            Q = al_cdr(al_car(Pairs)),
            A = maps:get(P, Lab, nil),
            B = maps:get(Q, Lab, nil),
            case (A =:= B) of
                true -> xa_air_sroa_lab_sweep(al_cdr(Pairs), Lab, Chg);
                false -> case (A < B) of
                    true -> xa_air_sroa_lab_sweep(al_cdr(Pairs), al_put(Lab, Q, A), true);
                    false -> xa_air_sroa_lab_sweep(al_cdr(Pairs), al_put(Lab, P, B), true)
                end
            end
    end.

%% Connected-component labels of the flow pairs (bounded sweeps; an unconverged split only forms smaller groups).
% -spec xa_air_sroa_lab_fix(any(), any(), integer()) -> any().
xa_air_sroa_lab_fix(Pairs, Lab, Fuel) ->
    R = xa_air_sroa_lab_sweep(Pairs, Lab, nil),
    case (al_truthy(al_cdr(R)) andalso (Fuel > 0)) of
        true -> xa_air_sroa_lab_fix(Pairs, al_car(R), al_wrap((Fuel - 1)));
        false -> al_car(R)
    end.

%% Surviving candidates grouped by label: label -> list of names.
xa_air_sroa_lab_groups(Names, Lab, Cand, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> case (not maps:is_key(al_car(Names), Cand)) of
            true -> xa_air_sroa_lab_groups(al_cdr(Names), Lab, Cand, Acc);
            false -> L = maps:get(al_car(Names), Lab, nil),
            xa_air_sroa_lab_groups(
                al_cdr(Names),
                Lab,
                Cand,
                al_put(Acc, L, al_cons(al_car(Names), maps:get(L, Acc, nil)))
            )
        end
    end.

%% Feeding roots of argument `j` of the edges `es` (a set) and whether an entry value feeds it. Returns (fs . ext).
xa_air_sroa_gf_es(Es, J, Alias, Roots, Cand, Fs, Ext) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(Fs, Ext);
        false ->
            Op = al_nth(J, al_cdr(al_car(Es))),
            Cl = xa_air_sroa_arg_class(Op, al_car(al_car(Es)), Alias, Roots, Cand, true),
            xa_air_sroa_gf_es(
                al_cdr(Es),
                J,
                Alias,
                Roots,
                Cand,
                case (Cl =:= root) of
                    true -> al_put(Fs, maps:get(xa_air_sroa_vname(Op), Alias, nil), true);
                    false -> Fs
                end,
                case Ext of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Cl =:= ext) end
            )
    end.

%% Feeding roots and entry-value flag of the parameters `ps` of one group. Returns (fs . ext).
xa_air_sroa_gf(Ps, Inc, Alias, Roots, Cand, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            Pj = maps:get(al_car(Ps), Cand, nil),
            xa_air_sroa_gf(
                al_cdr(Ps),
                Inc,
                Alias,
                Roots,
                Cand,
                xa_air_sroa_gf_es(
                    maps:get(al_car(Pj), Inc, nil),
                    al_cdr(Pj),
                    Alias,
                    Roots,
                    Cand,
                    al_car(Acc),
                    al_cdr(Acc)
                )
            )
    end.

%% True when every slot of `keys` has the same type in slot maps `a` and `b`.
xa_air_sroa_slots_match(Keys, A, B) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> true;
        false -> case (not (maps:is_key(al_car(Keys), B) andalso
            (al_car(maps:get(al_car(Keys), A, nil)) =:= al_car(maps:get(al_car(Keys), B, nil))))) of
            true -> nil;
            false -> xa_air_sroa_slots_match(al_cdr(Keys), A, B)
        end
    end.

%% True when every feeding root of `fs` has the kind, pointer tag, header and slot layout of `r0`.
xa_air_sroa_shapes_ok(Fs, Roots, R0) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false ->
            R = maps:get(al_car(Fs), Roots, nil),
            case (xa_air_sroa_r_kind(R) =:= xa_air_sroa_r_kind(R0)) of
                true ->
                    case (xa_air_sroa_r_tag(R) =:= xa_air_sroa_r_tag(R0)) of
                        true ->
                            case (xa_air_sroa_r_hdr(R) =:= xa_air_sroa_r_hdr(R0)) of
                                true ->
                                    case (al_len(xa_air_sroa_r_slots(R)) =:= al_len(xa_air_sroa_r_slots(R0))) of
                                        true ->
                                            case al_truthy(xa_air_sroa_slots_match(
                                                maps:keys(xa_air_sroa_r_slots(R0)),
                                                xa_air_sroa_r_slots(R0),
                                                xa_air_sroa_r_slots(R)
                                            )) of
                                                true ->
                                                    xa_air_sroa_shapes_ok(al_cdr(Fs), Roots, R0);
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
    end.

%% Constant of slot `k` agreed on by every feeding root of `fs`, or nil.
xa_air_sroa_slot_const(Fs, Roots, K, Cvm, C) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> C;
        false ->
            X = xa_air_sroa_op_const(
                al_cdr(maps:get(K, xa_air_sroa_r_slots(maps:get(al_car(Fs), Roots, nil)), nil)),
                Cvm
            ),
            case ((X =:= nil orelse X =:= []) orelse ((not (C =:= nil orelse C =:= [])) andalso (not (X =:= C)))) of
                true -> nil;
                false -> xa_air_sroa_slot_const(al_cdr(Fs), Roots, K, Cvm, X)
            end
    end.

%% Splits the slots of the group shape into `(consts . fields)`: consts maps a slot to `(type . immediate)`, fields lists
%% the varying `(slot . type)` in slot order.
xa_air_sroa_slot_split(Keys, R0, Fs, Roots, Cvm, Consts, Fields) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> al_cons(Consts, lists:reverse(Fields));
        false ->
            K = al_car(Keys),
            Ty = al_car(maps:get(K, xa_air_sroa_r_slots(R0), nil)),
            C = xa_air_sroa_slot_const(Fs, Roots, K, Cvm, nil),
            case (C =:= nil orelse C =:= []) of
                true -> xa_air_sroa_slot_split(al_cdr(Keys), R0, Fs, Roots, Cvm, Consts, al_cons(al_cons(K, Ty), Fields));
                false -> xa_air_sroa_slot_split(al_cdr(Keys), R0, Fs, Roots, Cvm, al_put(Consts, K, al_cons(Ty, C)), Fields)
            end
    end.

%% True when block `bname` lies on a CFG cycle (it is reachable from one of its successors).
xa_air_sroa_on_cycle_p(Bname, Blocks, Blkidx) ->
    Bi = maps:get(Bname, Blkidx, nil),
    ((not (Bi =:= nil orelse Bi =:= [])) andalso
        maps:is_key(Bname, xa_air_sroa_reach(xa_air_sroa_succ_names(al_at(Blocks, Bi), #{}), Blocks, Blkidx, #{}, #{}))).

%% True when some parameter of `ps` belongs to a block on a CFG cycle (the group is loop-carried).
xa_air_sroa_loop_grp_p(Ps, Cand, Blocks, Blkidx) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_sroa_on_cycle_p(al_car(maps:get(al_car(Ps), Cand, nil)), Blocks, Blkidx)) of
            true -> true;
            false -> xa_air_sroa_loop_grp_p(al_cdr(Ps), Cand, Blocks, Blkidx)
        end
    end.

%% One phi group `(ps fs fields consts r0 ext)` from a component `ps`, or nil without a uniformly shaped feeding root,
%% or with an entry value feeding it unless `ext-ok` and the group is loop-carried (only a loop can version on its
%% shape). A group every edge feeds with fresh roots may be acyclic: an `if` or `match` whose arms each build the record.
xa_air_sroa_mk_group(Ps, Bx, Inc, Alias, Roots, Cand, Cvm, ExtOk) ->
    Fe = xa_air_sroa_gf(Ps, Inc, Alias, Roots, Cand, [#{}]),
    Fs = maps:keys(al_car(Fe)),
    R0 = case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> maps:get(al_car(Fs), Roots, nil)
    end,
    case ((R0 =:= nil orelse R0 =:= []) orelse
        (al_truthy(al_cdr(Fe)) andalso (not al_truthy(ExtOk))) orelse
        (not al_truthy(xa_air_sroa_shapes_ok(Fs, Roots, R0))) orelse
        (al_truthy(al_cdr(Fe)) andalso
            (not al_truthy(xa_air_sroa_loop_grp_p(Ps, Cand, al_car(Bx), al_cdr(Bx)))))) of
        true -> nil;
        false ->
            Sp = case (xa_air_sroa_r_kind(R0) =:= "pair") of
                true -> [#{} | [al_cons(-1, "val"), al_cons(-2, "val")]];
                false -> xa_air_sroa_slot_split(maps:keys(xa_air_sroa_r_slots(R0)), R0, Fs, Roots, Cvm, #{}, nil)
            end,
            case (xa_list_len(al_cdr(Sp)) > 16) of
                true -> nil;
                false -> [Ps, Fs, al_cdr(Sp), al_car(Sp), R0, al_cdr(Fe)]
            end
    end.

%% Builds the groups of every component label of `labs`.
xa_air_sroa_mk_groups(Labs, Gm, Bx, Inc, Alias, Roots, Cand, Cvm, ExtOk, Acc) ->
    case (Labs =:= nil orelse Labs =:= []) of
        true -> Acc;
        false ->
            G = xa_air_sroa_mk_group(maps:get(al_car(Labs), Gm, nil), Bx, Inc, Alias, Roots, Cand, Cvm, ExtOk),
            xa_air_sroa_mk_groups(
                al_cdr(Labs),
                Gm,
                Bx,
                Inc,
                Alias,
                Roots,
                Cand,
                Cvm,
                ExtOk,
                case (G =:= nil orelse G =:= []) of
                    true -> Acc;
                    false -> al_cons(G, Acc)
                end
            )
    end.

%% Phi groups of a function: candidate parameters every incoming edge feeds with a root alias or another candidate
%% (greatest fixed point), split into connected components. Returns `(cand . groups)`.
xa_air_sroa_groups(Blocks, Nb, Inc, Badt, Alias, Roots, Cvm, ExtOk) ->
    Cand0 = xa_air_sroa_gc_blocks(Blocks, 0, Nb, Inc, Badt, Alias, #{}),
    Names = maps:keys(Cand0),
    N = al_wrap((xa_list_len(Names) + 1)),
    case (Names =:= nil orelse Names =:= []) of
        true -> [Cand0];
        false ->
            Cand = xa_air_sroa_gc_fix(Names, Inc, Alias, Roots, Cand0, ExtOk, N),
            Pairs = xa_air_sroa_gc_pairs(Names, Inc, Cand, nil),
            Lab = xa_air_sroa_lab_fix(Pairs, xa_air_sroa_lab_init(Names, 0, #{}), N),
            Gm = xa_air_sroa_lab_groups(Names, Lab, Cand, #{}),
            al_cons(Cand, xa_air_sroa_mk_groups(
    maps:keys(Gm),
    Gm,
    al_cons(Blocks, xa_air_sroa_blkidx(Blocks, 0, Nb, #{})),
    Inc,
    Alias,
    Roots,
    Cand,
    Cvm,
    ExtOk,
    nil
))
    end.

%% Field specs `((slot type name) ...)` of group parameter `p` with fresh names. Returns (specs . taken).
% -spec xa_air_sroa_fnames(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_sroa_fnames(Fields, P, Vt, Taken, K, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> al_cons(lists:reverse(Acc), Taken);
        false ->
            Nm = xa_air_opt_licm_fresh(P, "_sr", K, Vt, Taken),
            xa_air_sroa_fnames(
                al_cdr(Fields),
                P,
                Vt,
                al_put(Taken, Nm, true),
                al_wrap((K + 1)),
                al_cons([al_car(al_car(Fields)), al_cdr(al_car(Fields)), Nm], Acc)
            )
    end.

%% Slot map of a group parameter's root record: the constants plus one field variable per spec.
xa_air_sroa_spec_slots(Specs, Slots) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Slots;
        false ->
            xa_air_sroa_spec_slots(
                al_cdr(Specs),
                al_put(Slots, al_nth(0, al_car(Specs)), [al_nth(1, al_car(Specs)) | [var, al_nth(2, al_car(Specs))]])
            )
    end.

%% Root record of a group parameter: the group shape read through its field variables (no defining instruction).
xa_air_sroa_pseudo_root(R0, Consts, Specs) ->
    case (xa_air_sroa_r_kind(R0) =:= "pair") of
        true ->
            xa_air_sroa_mk_root(
                "pair",
                1,
                nil,
                #{},
                [[var, al_nth(2, al_nth(0, Specs))], [var, al_nth(2, al_nth(1, Specs))]],
                nil,
                nil,
                nil
            );
        false ->
            xa_air_sroa_mk_root(
                xa_air_sroa_r_kind(R0),
                xa_air_sroa_r_tag(R0),
                xa_air_sroa_r_hdr(R0),
                xa_air_sroa_spec_slots(Specs, Consts),
                nil,
                nil,
                nil,
                nil
            )
    end.

%% Adds the parameters of group `g` (number `gid`) to the extension `(roots names gmap gfeed gmem psplit taken)`.
xa_air_sroa_gx_params(Ps, G, Gid, Cand, Vt, Gx) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Gx;
        false ->
            P = al_car(Ps),
            Fr = xa_air_sroa_fnames(al_nth(2, G), P, Vt, al_nth(6, Gx), 0, nil),
            Pj = maps:get(P, Cand, nil),
            xa_air_sroa_gx_params(
                al_cdr(Ps),
                G,
                Gid,
                Cand,
                Vt,
                [
                    al_put(al_nth(0, Gx), P, xa_air_sroa_pseudo_root(al_nth(4, G), al_nth(3, G), al_car(Fr))),
                    al_cons(P, al_nth(1, Gx)),
                    al_put(al_nth(2, Gx), P, Gid),
                    al_nth(3, Gx),
                    al_nth(4, Gx),
                    al_cons([P, al_car(Pj), al_cdr(Pj), al_car(Fr)], al_nth(5, Gx)),
                    al_cdr(Fr)
                ]
            )
    end.

%% Records group `gid` as a group of each feeding root of `fs`.
xa_air_sroa_gx_feed(Fs, Gid, Gfeed) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Gfeed;
        false ->
            xa_air_sroa_gx_feed(
                al_cdr(Fs),
                Gid,
                al_put(Gfeed, al_car(Fs), al_cons(Gid, maps:get(al_car(Fs), Gfeed, nil)))
            )
    end.

%% Adds every group of `gs` to the extension.
% -spec xa_air_sroa_gx_loop(any(), integer(), any(), any(), any()) -> any().
xa_air_sroa_gx_loop(Gs, Gid, Cand, Vt, Gx) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> Gx;
        false ->
            G = al_car(Gs),
            Gx1 = xa_air_sroa_gx_params(al_nth(0, G), G, Gid, Cand, Vt, Gx),
            xa_air_sroa_gx_loop(
                al_cdr(Gs),
                al_wrap((Gid + 1)),
                Cand,
                Vt,
                [
                    al_nth(0, Gx1),
                    al_nth(1, Gx1),
                    al_nth(2, Gx1),
                    xa_air_sroa_gx_feed(al_nth(1, G), Gid, al_nth(3, Gx1)),
                    al_put(al_nth(4, Gx1), Gid, al_cons(al_nth(0, G), al_nth(1, G))),
                    al_nth(5, Gx1),
                    al_nth(6, Gx1)
                ]
            )
    end.

%% Phi-group extension of the discovered roots: `(roots names gmap gfeed gmem psplit taken)`, where group parameters
%% become roots of their own read through fresh field variables.
xa_air_sroa_gx(Blocks, Nb, Cfg, Alias, Disc) ->
    Gr = xa_air_sroa_groups(
        Blocks,
        Nb,
        xa_air_sroa_inc_src(Blocks, 0, Nb, #{}),
        al_cdr(Cfg),
        Alias,
        al_nth(0, Disc),
        xa_air_sroa_cv_scan(Blocks, 0, Nb, #{}),
        nil
    ),
    Gx0 = [al_nth(0, Disc), al_nth(1, Disc), #{}, #{}, #{}, nil, #{}],
    case al_null(al_cdr(Gr)) of
        true -> Gx0;
        false -> xa_air_sroa_gx_loop(al_cdr(Gr), 0, al_car(Gr), xa_air_sroa_defnames(Blocks, 0, Nb, #{}), Gx0)
    end.

%% Gives a function whose entry block is a loop header a fresh parameter-passing entry block (`fn` when it is not).
xa_air_sroa_entry_split(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Inc = al_car(xa_air_sroa_cfg_loop(Blocks, 0, Nb, #{}, #{})),
    case (not maps:is_key(xa_air_blk_name(al_at(Blocks, 0)), Inc)) of
        true -> Fn;
        false ->
            xa_air_opt_rebuild_fn(
                Fn,
                xa_air_list_to_vec(
                    xa_air_opt_licm_entry_pre(
                        xa_air_opt_licm_vec_to_list(Blocks, al_wrap((Nb - 1)), nil),
                        nil,
                        xa_air_sroa_blkidx(Blocks, 0, Nb, #{}),
                        xa_air_sroa_defnames(Blocks, 0, Nb, #{})
                    )
                )
            )
    end.

%% Versioned group parameters of the groups `gs` fed by an entry value: block name -> (index -> group).
xa_air_sroa_vp_map(Gs, Cand, Vp) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> Vp;
        false ->
            xa_air_sroa_vp_map(
                al_cdr(Gs),
                Cand,
                case al_truthy(al_nth(5, al_car(Gs))) of
                    true -> xa_air_sroa_vp_params(al_nth(0, al_car(Gs)), al_car(Gs), Cand, Vp);
                    false -> Vp
                end
            )
    end.

%% Adds each parameter of group `g` to the versioning map.
xa_air_sroa_vp_params(Ps, G, Cand, Vp) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Vp;
        false ->
            Pj = maps:get(al_car(Ps), Cand, nil),
            M = maps:get(al_car(Pj), Vp, nil),
            xa_air_sroa_vp_params(
                al_cdr(Ps),
                G,
                Cand,
                al_put(Vp, al_car(Pj), al_put(case (M =:= nil orelse M =:= []) of
                    true -> #{};
                    false -> M
                end, al_cdr(Pj), G))
            )
    end.

%% Versioning plan `(vp alias roots tails)` of a function, or nil when no group needs a guard or the function has
%% handlers or instruction-level block targets. Unknown values may enter from the entry block or from the
%% tail of an earlier version guard (`tails`: block index -> failure edge).
xa_air_sroa_vplan(Fn, TailsOk) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Disc = xa_air_sroa_discover(Blocks, Nb),
    Cfg = xa_air_sroa_cfg_loop(Blocks, 0, Nb, #{}, #{}),
    case (al_null(al_nth(1, Disc)) orelse (not (al_len(al_cdr(Cfg)) =:= 1))) of
        true -> nil;
        false ->
            Af = xa_air_sroa_alias_fix(
                Blocks,
                al_car(Cfg),
                al_cdr(Cfg),
                al_nth(2, Disc),
                xa_air_sroa_seed_alias(al_nth(1, Disc), #{}),
                #{},
                8
            ),
            Inc = xa_air_sroa_inc_src(Blocks, 0, Nb, #{}),
            Tails = case al_truthy(TailsOk) of
                true -> xa_air_sroa_vg_tails(Blocks, 1, Nb, Inc, #{});
                false -> #{}
            end,
            Gr = xa_air_sroa_groups(
                Blocks,
                Nb,
                Inc,
                al_cdr(Cfg),
                al_car(Af),
                al_nth(0, Disc),
                xa_air_sroa_cv_scan(Blocks, 0, Nb, #{}),
                al_put(Tails, 0, true)
            ),
            Vp = xa_air_sroa_vp_map(al_cdr(Gr), al_car(Gr), #{}),
            case (al_len(Vp) =:= 0) of
                true -> nil;
                false -> [Vp, al_car(Af), al_nth(0, Disc), Tails]
            end
    end.

%% True when every instruction of `insts` is a side-effect-free guard or copy operation of a version guard chain.
% -spec xa_air_sroa_vg_pure_p(any(), integer(), integer()) -> any().
xa_air_sroa_vg_pure_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Insts, I))),
            case ((Op =:= "l.load") orelse
                (Op =:= "h.refine") orelse
                (Op =:= "h.is") orelse
                (Op =:= "h.const") orelse
                (Op =:= "h.car") orelse
                (Op =:= "h.cdr") orelse
                (Op =:= "l.eq") orelse
                (Op =:= "h.eq") orelse
                (Op =:= "l.alloc") orelse
                (Op =:= "l.store") orelse
                (Op =:= "l.tag") orelse
                (Op =:= "h.cons") orelse
                (Op =:= "h.vec.new") orelse
                (Op =:= "l.add")) of
                true ->
                    xa_air_sroa_vg_pure_p(Insts, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Failure edge of a version guard tail: block `b` named `sroa_vg*` ending in a jump, with one predecessor ending in a
%% guard `br` to it, both holding only guard and copy instructions. Returns the failure edge or nil.
xa_air_sroa_vg_tail(Blocks, B, Inc) ->
    Blk = al_at(Blocks, B),
    Bn = xa_air_blk_name(Blk),
    Es = maps:get(Bn, Inc, nil),
    Pb = case ((is_list(Es) andalso Es =/= []) andalso al_null(al_cdr(Es))) of
        true -> al_at(Blocks, al_car(al_car(Es)));
        false -> nil
    end,
    Pt = case (Pb =:= nil orelse Pb =:= []) of
        true -> nil;
        false -> xa_air_blk_term(Pb)
    end,
    Pa = case (Pt =:= nil orelse Pt =:= []) of
        true -> nil;
        false -> xa_air_term_args(Pt)
    end,
    case ((al_len(Bn) > 7) andalso
        (al_sub(Bn, 0, 7) =:= "sroa_vg") andalso
        (al_str(xa_air_term_op(xa_air_blk_term(Blk))) =:= "jump") andalso
        (not (Pt =:= nil orelse Pt =:= [])) andalso
        (al_str(xa_air_term_op(Pt)) =:= "br") andalso
        (xa_list_len(Pa) =:= 3) andalso
        (al_nth(1, al_nth(1, Pa)) =:= Bn) andalso
        (xa_air_v_op_tag(al_nth(2, Pa)) =:= 'blk-ref') andalso
        (not (al_nth(1, al_nth(2, Pa)) =:= Bn)) andalso
        al_truthy(xa_air_sroa_vg_pure_p(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)))) andalso
        al_truthy(xa_air_sroa_vg_pure_p(xa_air_blk_insts(Pb), 0, al_len(xa_air_blk_insts(Pb))))) of
        true -> al_nth(2, Pa);
        false -> nil
    end.

%% Version guard tails of blocks `b`..: block index -> failure edge.
xa_air_sroa_vg_tails(Blocks, B, Nb, Inc, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            F = xa_air_sroa_vg_tail(Blocks, B, Inc),
            xa_air_sroa_vg_tails(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Inc,
                case (F =:= nil orelse F =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, B, F)
                end
            )
    end.

%% Second chance for a function the plain round left unchanged: versions its loops whose phi groups an unknown entry
%% value also feeds, kept only when SROA then replaces every guard-built copy.
xa_air_sroa_version_try(Fn, TailsOk) ->
    D = xa_air_sroa_discover(xa_air_fn_blocks(Fn), al_len(xa_air_fn_blocks(Fn))),
    case al_null(al_nth(1, D)) of
        true -> Fn;
        false ->
            Fn1 = xa_air_sroa_entry_split(Fn),
            Vx = xa_air_sroa_vplan(Fn1, TailsOk),
            case (Vx =:= nil orelse Vx =:= []) of
                true -> Fn;
                false ->
                    B1 = xa_air_fn_blocks(Fn1),
                    Full = xa_air_sroa_ve_any_p(xa_air_term_args(xa_air_blk_term(al_at(B1, 0))), Vx),
                    Vr = case (not al_truthy(Full)) of
                        true -> xa_air_sroa_chain_extend(Fn1, Vx);
                        false -> case (xa_air_sroa_n_insts(B1, 0, al_len(B1), 0) =< 400) of
                            true -> xa_air_sroa_version(Fn1, Vx);
                            false -> nil
                        end
                    end,
                    R = case (Vr =:= nil orelse Vr =:= []) of
                        true -> Fn;
                        false -> xa_air_sroa_round_core(al_car(Vr))
                    end,
                    Bs = xa_air_fn_blocks(R),
                    case ((not (Vr =:= nil orelse Vr =:= [])) andalso
                        (not (R =:= al_car(Vr))) andalso
                        (not al_truthy(xa_air_sroa_any_in_p(al_cdr(Vr), xa_air_sroa_defnames(Bs, 0, al_len(Bs), #{}))))) of
                        true -> R;
                        false -> Fn
                    end
            end
    end.

%% Names an instruction list defines, pushed onto `acc`.
xa_air_sroa_insts_defs(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_sroa_insts_defs(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_sroa_dst_names(xa_air_inst_dsts(al_at(Insts, I)), Acc)
            )
    end.

%% Destination (or parameter) names of `ds`, pushed onto `acc`.
xa_air_sroa_dst_names(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false -> xa_air_sroa_dst_names(al_cdr(Ds), al_cons(al_nth(0, al_car(Ds)), Acc))
    end.

%% Renaming map entries `name -> (var fresh)` for the names `ns`. Returns (vm . taken).
xa_air_sroa_cl_names(Ns, Vt, Vm, Taken) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> al_cons(Vm, Taken);
        false ->
            Nn = xa_air_opt_licm_fresh(al_car(Ns), "_ov", 0, Vt, Taken),
            xa_air_sroa_cl_names(al_cdr(Ns), Vt, al_put(Vm, al_car(Ns), [var, Nn]), al_put(Taken, Nn, true))
    end.

%% Clone maps of blocks `b`.. (block and SSA names to fresh `_ov` names). Returns (vm bm bi taken).
xa_air_sroa_cl_maps(Blocks, B, Nb, Vt, Bi, Vm, Bm, Taken) ->
    case (B >= Nb) of
        true -> [Vm, Bm, Bi, Taken];
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Bn = xa_air_opt_licm_fresh_blk((xa_air_blk_name(Blk) ++ "_ov"), 0, Bi),
            R = xa_air_sroa_cl_names(
                xa_air_sroa_insts_defs(Insts, 0, al_len(Insts), xa_air_sroa_dst_names(xa_air_blk_params(Blk), nil)),
                Vt,
                Vm,
                Taken
            ),
            xa_air_sroa_cl_maps(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Vt,
                al_put(Bi, Bn, true),
                al_car(R),
                al_put(Bm, xa_air_blk_name(Blk), Bn),
                al_cdr(R)
            )
    end.

%% Variable operands renamed through `vm`.
xa_air_sroa_cl_vars(Ops, Vm, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = case (xa_air_v_op_tag(al_car(Ops)) =:= var) of
                true -> maps:get(al_nth(1, al_car(Ops)), Vm, nil);
                false -> nil
            end,
            xa_air_sroa_cl_vars(
                al_cdr(Ops),
                Vm,
                al_cons(case (R =:= nil orelse R =:= []) of
                    true -> al_car(Ops);
                    false -> R
                end, Acc)
            )
    end.

%% Block reference retargeted through `bm` with renamed arguments.
xa_air_sroa_cl_ref(Op, Vm, Bm) ->
    N = maps:get(al_nth(1, Op), Bm, nil),
    [
        'blk-ref',
        case (N =:= nil orelse N =:= []) of
            true -> al_nth(1, Op);
            false -> N
        end,
        xa_air_sroa_cl_vars(al_nth(2, Op), Vm, nil)
    ].

%% Operands renamed through the clone maps (block references and switch arms included).
xa_air_sroa_cl_ops(Ops, Vm, Bm, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            xa_air_sroa_cl_ops(
                al_cdr(Ops),
                Vm,
                Bm,
                al_cons(case (Tag =:= var) of
                    true -> al_car(xa_air_sroa_cl_vars([Op], Vm, nil));
                    false -> case (Tag =:= 'blk-ref') of
                        true -> xa_air_sroa_cl_ref(Op, Vm, Bm);
                        false -> case ((Tag =:= 'sw-arm') andalso (xa_air_v_op_tag(al_nth(2, Op)) =:= 'blk-ref')) of
                            true -> ['sw-arm', al_nth(1, Op), xa_air_sroa_cl_ref(al_nth(2, Op), Vm, Bm)];
                            false -> Op
                        end
                    end
                end, Acc)
            )
    end.

%% Renamed destinations or parameters: the name from `vm`, the type and the facts (`len-of` renamed) kept.
xa_air_sroa_cl_dsts(Ds, Vm, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ds),
            Nn = al_nth(1, maps:get(al_nth(0, D), Vm, nil)),
            Rest = case (al_pairp(al_cdr(D)) andalso al_pairp(al_cdr(al_cdr(D)))) of
                true -> [al_nth(1, D), xa_air_sroa_facts(al_nth(2, D), Vm, #{}, nil)];
                false -> al_cdr(D)
            end,
            xa_air_sroa_cl_dsts(al_cdr(Ds), Vm, al_cons(al_cons(Nn, Rest), Acc))
    end.

%% Renamed copy of an instruction vector.
xa_air_sroa_cl_insts(Insts, I, N, Vm, Bm, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            xa_air_sroa_cl_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Vm,
                Bm,
                al_cons(xa_air_mk_inst(
                    xa_air_sroa_cl_dsts(xa_air_inst_dsts(Ins), Vm, nil),
                    xa_air_inst_op(Ins),
                    xa_air_sroa_cl_ops(xa_air_inst_args(Ins), Vm, Bm, nil),
                    xa_air_sroa_facts(xa_air_inst_facts(Ins), Vm, #{}, nil),
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ), Acc)
            )
    end.

%% Renamed copies of blocks `b`.. (the original loop version a failed entry guard runs).
xa_air_sroa_cl_blocks(Blocks, B, Nb, Vm, Bm, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Insts = xa_air_blk_insts(Blk),
            xa_air_sroa_cl_blocks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Vm,
                Bm,
                al_cons(xa_air_mk_blk(
                    -1,
                    maps:get(xa_air_blk_name(Blk), Bm, nil),
                    xa_air_sroa_cl_dsts(xa_air_blk_params(Blk), Vm, nil),
                    xa_air_sroa_cl_insts(Insts, 0, al_len(Insts), Vm, Bm, nil),
                    xa_air_mk_term(
                        xa_air_term_op(Term),
                        xa_air_sroa_cl_ops(xa_air_term_args(Term), Vm, Bm, nil),
                        xa_air_term_src(Term),
                        xa_air_term_attrs(Term)
                    ),
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Guard builder state `(vt taken bi cnt blocks records cur-name cur-insts)`: fresh SSA name `<base><n>`.
xa_air_sroa_vg_fresh(Base, St) ->
    Nm = xa_air_opt_licm_fresh(Base, "", al_nth(3, St), al_nth(0, St), al_nth(1, St)),
    [Nm | [
    al_nth(0, St),
    al_put(al_nth(1, St), Nm, true),
    al_nth(2, St),
    al_wrap((al_nth(3, St) + 1)),
    al_nth(4, St),
    al_nth(5, St),
    al_nth(6, St),
    al_nth(7, St)
]].

%% Fresh guard block name; returns (name . st).
xa_air_sroa_vg_fresh_blk(St) ->
    Nm = xa_air_opt_licm_fresh_blk("sroa_vg", al_nth(3, St), al_nth(2, St)),
    [Nm | [
    al_nth(0, St),
    al_nth(1, St),
    al_put(al_nth(2, St), Nm, true),
    al_wrap((al_nth(3, St) + 1)),
    al_nth(4, St),
    al_nth(5, St),
    al_nth(6, St),
    al_nth(7, St)
]].

%% Appends an instruction to the current guard block.
xa_air_sroa_vg_emit(Ins, St) ->
    [
        al_nth(0, St),
        al_nth(1, St),
        al_nth(2, St),
        al_nth(3, St),
        al_nth(4, St),
        al_nth(5, St),
        al_nth(6, St),
        al_cons(Ins, al_nth(7, St))
    ].

%% Emits `(= (<fresh> ty) (op args...))`; returns (var . st).
xa_air_sroa_vg_def(Base, Ty, Op, Args, St) ->
    Nr = xa_air_sroa_vg_fresh(Base, St),
    al_cons([var, al_car(Nr)], xa_air_sroa_vg_emit(xa_air_mk_inst([[al_car(Nr), Ty]], Op, Args, nil, nil, nil), al_cdr(Nr))).

%% Ends the current guard block with `term` and opens block `next` (nil for none).
xa_air_sroa_vg_close(Term, Next, St) ->
    Blk = xa_air_mk_blk(-1, al_nth(6, St), nil, xa_air_list_to_vec(lists:reverse(al_nth(7, St))), Term, nil),
    [
        al_nth(0, St),
        al_nth(1, St),
        al_nth(2, St),
        al_nth(3, St),
        al_cons(Blk, al_nth(4, St)),
        al_nth(5, St),
        Next,
        nil
    ].

%% Ends the current guard block with `br cnd next fail` and continues in a fresh block `next`.
xa_air_sroa_vg_br(Cnd, Fail, St) ->
    Nr = xa_air_sroa_vg_fresh_blk(St),
    xa_air_sroa_vg_close(
        xa_air_mk_term("br", [Cnd, ['blk-ref', al_car(Nr), nil], Fail], nil, nil),
        al_car(Nr),
        al_cdr(Nr)
    ).

%% Emits one equality check per constant slot of `keys` on the refined entry value `ur`, failing to `fail`.
xa_air_sroa_vg_consts(Keys, Consts, Ur, Fail, St) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> St;
        false ->
            C = maps:get(al_car(Keys), Consts, nil),
            Ty = al_car(C),
            X = xa_air_sroa_vg_def("sroa_vf", Ty, "l.load", [['imm-type', Ty], Ur, ['imm-i', al_car(Keys)]], St),
            E = case (Ty =:= "val") of
                true ->
                    Y = xa_air_sroa_vg_def("sroa_vc", "val", "h.const", [al_cdr(C)], al_cdr(X)),
                    xa_air_sroa_vg_def("sroa_vk", "b1", "h.eq", [al_car(X), al_car(Y)], al_cdr(Y));
                false -> xa_air_sroa_vg_def("sroa_vk", "b1", "l.eq", [al_car(X), al_cdr(C)], al_cdr(X))
            end,
            xa_air_sroa_vg_consts(al_cdr(Keys), Consts, Ur, Fail, xa_air_sroa_vg_br(al_car(E), Fail, al_cdr(E)))
    end.

%% Loads the varying fields of the refined entry value `ur`. Returns (slot -> (type . var) . st).
xa_air_sroa_vg_loads(Fields, Ur, St, Vals) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> al_cons(Vals, St);
        false ->
            K = al_car(al_car(Fields)),
            Ty = al_cdr(al_car(Fields)),
            X = xa_air_sroa_vg_def("sroa_vf", Ty, "l.load", [['imm-type', Ty], Ur, ['imm-i', K]], St),
            xa_air_sroa_vg_loads(al_cdr(Fields), Ur, al_cdr(X), al_put(Vals, K, al_cons(Ty, al_car(X))))
    end.

%% Operand `(type . op)` of slot `k` for the copy: a loaded field, an `h.const` of a `val` constant or the immediate.
xa_air_sroa_vg_slot_op(K, Vals, Consts, St) ->
    V = maps:get(K, Vals, nil),
    C = maps:get(K, Consts, nil),
    case (not (V =:= nil orelse V =:= [])) of
        true -> al_cons(V, St);
        false -> case (al_car(C) =:= "val") of
            true -> R = xa_air_sroa_vg_def("sroa_vc", "val", "h.const", [al_cdr(C)], St),
            al_cons(al_cons("val", al_car(R)), al_cdr(R));
            false -> al_cons(C, St)
        end
    end.

%% Emits the initializing stores of a raw copy `p` for the slots `keys`.
xa_air_sroa_vg_stores(Keys, P, Vals, Consts, St) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> St;
        false ->
            O = xa_air_sroa_vg_slot_op(al_car(Keys), Vals, Consts, St),
            xa_air_sroa_vg_stores(
                al_cdr(Keys),
                P,
                Vals,
                Consts,
                xa_air_sroa_vg_emit(
                    xa_air_mk_inst(
                        nil,
                        "l.store",
                        [['imm-type', al_car(al_car(O))], P, ['imm-i', al_wrap((al_car(Keys) + 5))], al_cdr(al_car(O))],
                        nil,
                        nil,
                        nil
                    ),
                    al_cdr(O)
                )
            )
    end.

%% Emits the elements `k`.. of a boxed vector copy and the `h.vec.new`. Returns (var . st).
xa_air_sroa_vg_vec(N, K, Vals, Consts, St, Acc) ->
    case (K >= N) of
        true -> xa_air_sroa_vg_def("sroa_vr", "val", "h.vec.new", lists:reverse(Acc), St);
        false ->
            O = xa_air_sroa_vg_slot_op(al_wrap((11 + al_wrap((K * 8)))), Vals, Consts, St),
            xa_air_sroa_vg_vec(N, al_wrap((K + 1)), Vals, Consts, al_cdr(O), al_cons(al_cdr(al_car(O)), Acc))
    end.

%% Emits a fresh record of group `g`'s shape holding the fields of the refined entry value `ur`. Returns (var . st).
xa_air_sroa_vg_build(Ur, G, St) ->
    R0 = al_nth(4, G),
    Ld = xa_air_sroa_vg_loads(al_nth(2, G), Ur, St, #{}),
    case al_null(al_nth(5, R0)) of
        true -> xa_air_sroa_vg_vec(xa_air_sroa_vec_len(R0), 0, al_car(Ld), al_nth(3, G), al_cdr(Ld), nil);
        false ->
            Hdr = xa_air_sroa_r_hdr(R0),
            P = xa_air_sroa_vg_def(
                "sroa_vp",
                "ptr",
                "l.alloc",
                [['imm-i', al_wrap(al_div(Hdr, 256))], ['imm-i', Hdr]],
                al_cdr(Ld)
            ),
            S1 = xa_air_sroa_vg_stores(
                maps:keys(xa_air_sroa_r_slots(R0)),
                al_car(P),
                al_car(Ld),
                al_nth(3, G),
                al_cdr(P)
            ),
            xa_air_sroa_vg_def("sroa_vr", "val", "l.tag", [al_car(P), ['imm-i', 5]], S1)
    end.

%% Emits the guard and copy of entry value `u` for group `g`: kind and exact header tests, constant slot checks, field
%% loads and a fresh record of the group shape, any failed test jumping to `fail`. Returns (var . st).
xa_air_sroa_vg_ext(U, G, Fail, St) ->
    R0 = al_nth(4, G),
    K = xa_air_sroa_r_kind(R0),
    C1 = xa_air_sroa_vg_def("sroa_vk", "b1", "h.is", [['imm-kind', K], U], St),
    Ur = xa_air_sroa_vg_def(
        "sroa_vu",
        "val",
        "h.refine",
        [U, ['imm-fact', ["kind", K]]],
        xa_air_sroa_vg_br(al_car(C1), Fail, al_cdr(C1))
    ),
    case (K =:= "pair") of
        true ->
            A = xa_air_sroa_vg_def("sroa_vf", "val", "h.car", [al_car(Ur)], al_cdr(Ur)),
            D = xa_air_sroa_vg_def("sroa_vf", "val", "h.cdr", [al_car(Ur)], al_cdr(A)),
            xa_air_sroa_vg_def("sroa_vr", "val", "h.cons", [al_car(A), al_car(D)], al_cdr(D));
        false ->
            H = xa_air_sroa_vg_def(
                "sroa_vh",
                "i64",
                "l.load",
                [['imm-type', "i64"], al_car(Ur), ['imm-i', al_wrap((0 - xa_air_sroa_r_tag(R0)))]],
                al_cdr(Ur)
            ),
            C2 = xa_air_sroa_vg_def(
                "sroa_vk",
                "b1",
                "l.eq",
                [al_car(H), ['imm-i', xa_air_sroa_r_hdr(R0)]],
                al_cdr(H)
            ),
            S3 = xa_air_sroa_vg_consts(
                maps:keys(al_nth(3, G)),
                al_nth(3, G),
                al_car(Ur),
                Fail,
                xa_air_sroa_vg_br(al_car(C2), Fail, al_cdr(C2))
            ),
            xa_air_sroa_vg_build(al_car(Ur), G, S3)
    end.

%% Entry-value positions `(j . group)` of one entry edge: versioned parameters fed a variable that aliases no root.
% -spec xa_air_sroa_ve_exts(any(), integer(), any(), any(), any()) -> any().
xa_air_sroa_ve_exts(Args, J, Gm, Vx, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            G = case (Gm =:= nil orelse Gm =:= []) of
                true -> nil;
                false -> maps:get(J, Gm, nil)
            end,
            Nm = xa_air_sroa_vname(al_car(Args)),
            Ext = ((not (G =:= nil orelse G =:= [])) andalso
                (not (Nm =:= nil orelse Nm =:= [])) andalso
                (not (maps:is_key(Nm, al_nth(1, Vx)) andalso
                    maps:is_key(maps:get(Nm, al_nth(1, Vx), nil), al_nth(2, Vx))))),
            xa_air_sroa_ve_exts(
                al_cdr(Args),
                al_wrap((J + 1)),
                Gm,
                Vx,
                case al_truthy(Ext) of
                    true -> al_cons(al_cons(J, G), Acc);
                    false -> Acc
                end
            )
    end.

%% Guards and copies every entry value of `ex`. Returns (index -> copy var . st), recording the copies in `st`.
xa_air_sroa_vg_exts(Ex, Args, Fail, St, Subs) ->
    case (Ex =:= nil orelse Ex =:= []) of
        true -> al_cons(Subs, St);
        false ->
            J = al_car(al_car(Ex)),
            R = xa_air_sroa_vg_ext(al_nth(J, Args), al_cdr(al_car(Ex)), Fail, St),
            S1 = al_cdr(R),
            xa_air_sroa_vg_exts(
                al_cdr(Ex),
                Args,
                Fail,
                [
                    al_nth(0, S1),
                    al_nth(1, S1),
                    al_nth(2, S1),
                    al_nth(3, S1),
                    al_nth(4, S1),
                    al_cons(al_nth(1, al_car(R)), al_nth(5, S1)),
                    al_nth(6, S1),
                    al_nth(7, S1)
                ],
                al_put(Subs, J, al_car(R))
            )
    end.

%% Edge arguments with the guarded positions replaced by their copies.
% -spec xa_air_sroa_ve_subargs(any(), integer(), any(), any()) -> any().
xa_air_sroa_ve_subargs(Args, J, Subs, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = maps:get(J, Subs, nil),
            xa_air_sroa_ve_subargs(
                al_cdr(Args),
                al_wrap((J + 1)),
                Subs,
                al_cons(case (R =:= nil orelse R =:= []) of
                    true -> al_car(Args);
                    false -> R
                end, Acc)
            )
    end.

%% Routes one edge through a guard chain when it feeds an unknown value to a versioned parameter: success copies the
%% value and continues into the loop, failure takes `bm` (a fixed edge, or the clone of the target under the map `bm`).
%% Returns (edge . st).
xa_air_sroa_ve_edge(Ref, Vx, Bm, St) ->
    Ex = xa_air_sroa_ve_exts(al_nth(2, Ref), 0, maps:get(al_nth(1, Ref), al_nth(0, Vx), nil), Vx, nil),
    case (Ex =:= nil orelse Ex =:= []) of
        true -> al_cons(Ref, St);
        false ->
            Nr = xa_air_sroa_vg_fresh_blk(St),
            S0 = al_cdr(Nr),
            S1 = [
                al_nth(0, S0),
                al_nth(1, S0),
                al_nth(2, S0),
                al_nth(3, S0),
                al_nth(4, S0),
                al_nth(5, S0),
                al_car(Nr),
                nil
            ],
            Gr = xa_air_sroa_vg_exts(
                Ex,
                al_nth(2, Ref),
                case is_map(Bm) of
                    true -> ['blk-ref', maps:get(al_nth(1, Ref), Bm, nil), al_nth(2, Ref)];
                    false -> Bm
                end,
                S1,
                #{}
            ),
            Jt = xa_air_mk_term(
                "jump",
                [['blk-ref', al_nth(1, Ref), xa_air_sroa_ve_subargs(al_nth(2, Ref), 0, al_car(Gr), nil)]],
                nil,
                nil
            ),
            al_cons(['blk-ref', al_car(Nr), nil], xa_air_sroa_vg_close(Jt, nil, al_cdr(Gr)))
    end.

%% Rewrites the entry terminator operands edge by edge. Returns (ops . st).
xa_air_sroa_ve_ops(Ops, Vx, Bm, St, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case (Tag =:= 'blk-ref') of
                true -> R = xa_air_sroa_ve_edge(Op, Vx, Bm, St),
                xa_air_sroa_ve_ops(al_cdr(Ops), Vx, Bm, al_cdr(R), al_cons(al_car(R), Acc));
                false -> case ((Tag =:= 'sw-arm') andalso (xa_air_v_op_tag(al_nth(2, Op)) =:= 'blk-ref')) of
                    true -> R_1 = xa_air_sroa_ve_edge(al_nth(2, Op), Vx, Bm, St),
                    xa_air_sroa_ve_ops(
                        al_cdr(Ops),
                        Vx,
                        Bm,
                        al_cdr(R_1),
                        al_cons(['sw-arm', al_nth(1, Op), al_car(R_1)], Acc)
                    );
                    false -> xa_air_sroa_ve_ops(al_cdr(Ops), Vx, Bm, St, al_cons(Op, Acc))
                end
            end
    end.

%% True when some edge of `ops` feeds an unknown value to a versioned parameter.
xa_air_sroa_ve_any_p(Ops, Vx) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= 'blk-ref') andalso
            al_pairp(xa_air_sroa_ve_exts(
                al_nth(2, al_car(Ops)),
                0,
                maps:get(al_nth(1, al_car(Ops)), al_nth(0, Vx), nil),
                Vx,
                nil
            ))) of
            true -> true;
            false -> case (xa_air_v_op_tag(al_car(Ops)) =:= 'sw-arm') of
                true -> xa_air_sroa_ve_any_p(al_cons(al_nth(2, al_car(Ops)), al_cdr(Ops)), Vx);
                false -> xa_air_sroa_ve_any_p(al_cdr(Ops), Vx)
            end
        end
    end.

%% Extends the guard tails of an already versioned function: each tail edge feeding unknown values (fields an earlier
%% copy loaded) to versioned parameters gets its own guard chain failing to the tail's failure edge. Returns
%% (fn . copy-names).
xa_air_sroa_chain_extend(Fn, Vx) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    St0 = [
        xa_air_sroa_defnames(Blocks, 0, Nb, #{}),
        #{},
        xa_air_sroa_blkidx(Blocks, 0, Nb, #{}),
        0,
        nil,
        nil,
        nil,
        nil
    ],
    R = xa_air_sroa_ce_blocks(Blocks, 0, Nb, Vx, St0, nil),
    al_cons(xa_air_opt_rebuild_fn(
    Fn,
    xa_air_list_to_vec(xa_append_fast(al_car(R), lists:reverse(al_nth(4, al_cdr(R)))))
), al_nth(5, al_cdr(R))).

%% Blocks with every guard tail terminator routed through new guard chains. Returns (blocks . st).
xa_air_sroa_ce_blocks(Blocks, B, Nb, Vx, St, Acc) ->
    case (B >= Nb) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            Blk = al_at(Blocks, B),
            F = maps:get(B, al_nth(3, Vx), nil),
            Term = xa_air_blk_term(Blk),
            Er = case (F =:= nil orelse F =:= []) of
                true -> nil;
                false -> xa_air_sroa_ve_ops(xa_air_term_args(Term), Vx, F, St, nil)
            end,
            xa_air_sroa_ce_blocks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Vx,
                case (Er =:= nil orelse Er =:= []) of
                    true -> St;
                    false -> al_cdr(Er)
                end,
                al_cons(case (Er =:= nil orelse Er =:= []) of
                    true -> Blk;
                    false ->
                        xa_air_mk_blk(
                            xa_air_blk_id(Blk),
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            xa_air_blk_insts(Blk),
                            xa_air_mk_term(xa_air_term_op(Term), al_car(Er), xa_air_term_src(Term), xa_air_term_attrs(Term)),
                            xa_air_blk_attrs(Blk)
                        )
                end, Acc)
            )
    end.

%% Loop-versioned copy of `fn` under plan `vx`: the entry block, its guard chains, the blocks to optimize and a renamed
%% original copy behind every failed guard. Returns (fn . copy-names).
xa_air_sroa_version(Fn, Vx) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Vt = xa_air_sroa_defnames(Blocks, 0, Nb, #{}),
    Cm = xa_air_sroa_cl_maps(Blocks, 1, Nb, Vt, xa_air_sroa_blkidx(Blocks, 0, Nb, #{}), #{}, #{}, #{}),
    E = al_at(Blocks, 0),
    Term = xa_air_blk_term(E),
    Er = xa_air_sroa_ve_ops(
        xa_air_term_args(Term),
        Vx,
        al_nth(1, Cm),
        [Vt, al_nth(3, Cm), al_nth(2, Cm), 0, nil, nil, nil, nil],
        nil
    ),
    Ne = xa_air_mk_blk(
        0,
        xa_air_blk_name(E),
        xa_air_blk_params(E),
        xa_air_blk_insts(E),
        xa_air_mk_term(xa_air_term_op(Term), al_car(Er), xa_air_term_src(Term), xa_air_term_attrs(Term)),
        xa_air_blk_attrs(E)
    ),
    Ob = xa_air_sroa_cl_blocks(Blocks, 1, Nb, al_nth(0, Cm), al_nth(1, Cm), nil),
    Body = al_cdr(xa_air_opt_licm_vec_to_list(Blocks, al_wrap((Nb - 1)), nil)),
    al_cons(xa_air_opt_rebuild_fn(
    Fn,
    xa_air_list_to_vec(al_cons(Ne, xa_append_fast(Body, xa_append_fast(lists:reverse(al_nth(4, al_cdr(Er))), Ob))))
), al_nth(5, al_cdr(Er))).

%% Name -> function index of a module's functions.
xa_air_sroa_fn_map(Fns, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false -> xa_air_sroa_fn_map(al_cdr(Fns), al_put(M, xa_air_fn_name(al_car(Fns)), al_car(Fns)))
    end.

%% True when every attribute of a closure call site is semantic-free for a direct call: `pure`, `cap` (the inliner checks
%% the callee's capabilities) or a `ret-guard` of `any`.
xa_air_sroa_clo_attrs_ok(Attrs) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> true;
        false -> case (not al_pairp(al_car(Attrs))) of
            true -> nil;
            false -> case ((al_car(al_car(Attrs)) =:= "pure") orelse (al_car(al_car(Attrs)) =:= "cap")) of
                true -> xa_air_sroa_clo_attrs_ok(al_cdr(Attrs));
                false -> case ((al_car(al_car(Attrs)) =:= "ret-guard") andalso (al_nth(1, al_car(Attrs)) =:= "any")) of
                    true -> xa_air_sroa_clo_attrs_ok(al_cdr(Attrs));
                    false -> nil
                end
            end
        end
    end.

%% True when every parameter spec of `ps` has type `val`.
xa_air_sroa_all_val_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (not (al_str(xa_air_v_param_type(al_car(Ps))) =:= "val")) of
            true -> nil;
            false -> xa_air_sroa_all_val_p(al_cdr(Ps))
        end
    end.

%% True when `fn` can stand behind a devirtualized closure: one `val` result, `val` parameters, no instrumentation or
%% special entry attribute and no variadic result.
xa_air_sroa_lam_ok_p(Fn) ->
    case (not (Fn =:= nil orelse Fn =:= [])) of
        true ->
            case (xa_air_fn_rets(Fn) =:= ["val"]) of
                true ->
                    case (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(Fn))) of
                        true ->
                            case al_truthy(xa_air_sroa_all_val_p(xa_air_fn_params(Fn))) of
                                true ->
                                    (xa_list_len(xa_air_blk_params(al_at(xa_air_fn_blocks(Fn), 0))) =:= xa_list_len(xa_air_fn_params(Fn)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Collects `l.clo.self` results of one block's instructions into the set `s`.
xa_air_sroa_self_insts(Insts, I, N, S) ->
    case (I >= N) of
        true -> S;
        false ->
            Ins = al_at(Insts, I),
            xa_air_sroa_self_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((al_str(xa_air_inst_op(Ins)) =:= "l.clo.self") andalso (not al_null(xa_air_sroa_dst1(Ins)))) of
                    true -> al_put(S, xa_air_sroa_dst1(Ins), true);
                    false -> S
                end
            )
    end.

%% Environment rewrite of one block of a lambda: capture loads become cap parameters (`subst`), `l.clo.self` and those
%% loads are deleted (`dels`). Returns `(subst dels)` or nil when the closure itself is used any other way.
xa_air_sroa_env_insts(Insts, I, N, B, Selfs, Ncaps, Cps, St) ->
    case (I >= N) of
        true -> St;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Hit = (al_len(xa_air_sroa_count_refs(Args, Selfs, #{})) > 0),
            Off = case (xa_list_len(Args) =:= 3) of
                true -> xa_air_sroa_imm_int(al_nth(2, Args));
                false -> nil
            end,
            K = case (Off =:= nil orelse Off =:= []) of
                true -> -1;
                false -> al_wrap(al_div(al_wrap((Off - 36)), 8))
            end,
            CapP = case al_truthy(Hit) of
                true ->
                    ((Op =:= "l.load") andalso
                        (xa_air_sroa_imm_type(al_car(Args)) =:= "val") andalso
                        maps:is_key(xa_air_sroa_vname(al_nth(1, Args)), Selfs) andalso
                        (not (Off =:= nil orelse Off =:= [])) andalso
                        (Off >= 36) andalso
                        (al_mod(al_wrap((Off - 36)), 8) =:= 0) andalso
                        (K < Ncaps) andalso
                        (not al_null(xa_air_sroa_dst1(Ins))));
                false -> nil
            end,
            case (Op =:= "l.clo.self") of
                true -> xa_air_sroa_env_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    B,
                    Selfs,
                    Ncaps,
                    Cps,
                    [al_nth(0, St), al_put(al_nth(1, St), xa_air_sroa_key(B, I), true)]
                );
                false -> case (not al_truthy(Hit)) of
                    true -> xa_air_sroa_env_insts(Insts, al_wrap((I + 1)), N, B, Selfs, Ncaps, Cps, St);
                    false -> case al_truthy(CapP) of
                        true -> xa_air_sroa_env_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            B,
                            Selfs,
                            Ncaps,
                            Cps,
                            [
                                al_put(al_nth(0, St), xa_air_sroa_dst1(Ins), [var, al_nth(K, Cps)]),
                                al_put(al_nth(1, St), xa_air_sroa_key(B, I), true)
                            ]
                        );
                        false -> nil
                    end
                end
            end
    end.

%% Environment rewrite over every block of a lambda (terminators may not use the closure). Returns `(subst dels)` or nil.
xa_air_sroa_env_blocks(Blocks, B, Nb, Selfs, Ncaps, Cps, St) ->
    case ((St =:= nil orelse St =:= []) orelse (B >= Nb)) of
        true -> St;
        false -> case (al_len(xa_air_sroa_count_refs(xa_air_term_args(xa_air_blk_term(al_at(Blocks, B))), Selfs, #{})) > 0) of
            true -> nil;
            false -> Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_sroa_env_blocks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Selfs,
                Ncaps,
                Cps,
                xa_air_sroa_env_insts(Insts, 0, al_len(Insts), B, Selfs, Ncaps, Cps, St)
            )
        end
    end.

%% Instructions of one block without the keys of `dels`.
xa_air_sroa_keep_insts(Insts, I, N, B, Dels, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_sroa_keep_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Dels,
                case maps:is_key(xa_air_sroa_key(B, I), Dels) of
                    true -> Acc;
                    false -> al_cons(al_at(Insts, I), Acc)
                end
            )
    end.

%% Blocks without the deleted instructions; the entry block gets `pre` prepended to its parameters.
xa_air_sroa_env_rebuild(Blocks, B, Nb, Dels, Pre, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            xa_air_sroa_env_rebuild(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Dels,
                Pre,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    case (B =:= 0) of
                        true -> xa_append_fast(Pre, xa_air_blk_params(Blk));
                        false -> xa_air_blk_params(Blk)
                    end,
                    xa_air_sroa_keep_insts(Insts, 0, al_len(Insts), B, Dels, nil),
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Fresh parameter specs `(name val nil)` for `n` captured values.
% -spec xa_air_sroa_cap_params(any(), integer(), any(), any(), any()) -> any().
xa_air_sroa_cap_params(N, K, Vt, Taken, Acc) ->
    case (K >= N) of
        true -> lists:reverse(Acc);
        false ->
            Nm = xa_air_opt_licm_fresh("sroa_cap", "", K, Vt, Taken),
            xa_air_sroa_cap_params(
                N,
                al_wrap((K + 1)),
                Vt,
                al_put(Taken, Nm, true),
                al_cons([Nm, "val", nil], Acc)
            )
    end.

%% Builds the function `name` taking `pre` (fresh parameter specs) before the parameters of `fn`, over `blocks`.
xa_air_sroa_mk_like(Fn, Name, Pre, Blocks) ->
    xa_air_opt_rebuild_fn(
        xa_air_mk_fn(
            Name,
            xa_append_fast(Pre, xa_air_fn_params(Fn)),
            xa_air_fn_rets(Fn),
            xa_air_fn_effects(Fn),
            xa_air_fn_caps(Fn),
            Blocks,
            #{},
            nil,
            #{},
            xa_air_fn_attrs(Fn)
        ),
        Blocks
    ).

%% Environment-unpacked copy `name` of lambda `fn` for `ncaps` captures: the captures become leading parameters and every
%% capture load reads them, or nil when the lambda uses its closure any other way.
xa_air_sroa_env_fn(Fn, Ncaps, Name) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Selfs = xa_air_sroa_self_scan(Blocks, 0, Nb, #{}),
    Vt = xa_air_sroa_defnames(Blocks, 0, Nb, #{}),
    Pre = xa_air_sroa_cap_params(Ncaps, 0, Vt, #{}, nil),
    Cps = xa_air_sroa_dst_names(lists:reverse(Pre), nil),
    St = xa_air_sroa_env_blocks(Blocks, 0, Nb, Selfs, Ncaps, Cps, [#{}, #{}]),
    case (St =:= nil orelse St =:= []) of
        true -> nil;
        false ->
            Bs = xa_air_sroa_env_rebuild(Blocks, 0, Nb, al_nth(1, St), Pre, nil),
            xa_air_sroa_mk_like(Fn, Name, Pre, xa_air_opt_apply_subst_blks(Bs, 0, Nb, al_nth(0, St), nil))
    end.

%% `l.clo.self` results of every block.
xa_air_sroa_self_scan(Blocks, B, Nb, S) ->
    case (B >= Nb) of
        true -> S;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_sroa_self_scan(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_sroa_self_insts(Insts, 0, al_len(Insts), S)
            )
    end.

%% Data kinds under which an unpacked lambda or specialized higher-order function is checked as an inline candidate.
xa_air_sroa_clo_kinds(Dk) ->
    al_put(al_put(Dk, 'rt-ok', true), 'trap-ok', true).

%% Fresh module-unique name `<base>__sroa_env<k>`.
% -spec xa_air_sroa_clo_name(any(), any(), any(), integer()) -> any().
xa_air_sroa_clo_name(Base, Fm, Pend, K) ->
    Nm = (Base ++ ("__sroa_env" ++ al_str(K))),
    case (maps:is_key(Nm, Fm) orelse maps:is_key(Nm, Pend)) of
        true -> xa_air_sroa_clo_name(Base, Fm, Pend, al_wrap((K + 1)));
        false -> Nm
    end.

%% Local closure roots of one block: `name -> (target nparams caps)` for each `h.clo.new` of a known lambda.
xa_air_sroa_clo_insts(Insts, I, N, Fm, Roots) ->
    case (I >= N) of
        true -> Roots;
        false ->
            Ins = al_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            D0 = xa_air_sroa_dst1(Ins),
            Tgt = case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "h.clo.new") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true -> maps:get(al_str(al_nth(1, al_car(Args))), Fm, nil);
                false -> nil
            end,
            Ok = case (not (Tgt =:= nil orelse Tgt =:= [])) of
                true ->
                    case al_truthy(xa_air_sroa_lam_ok_p(Tgt)) of
                        true ->
                            ((not al_truthy(xa_air_v_is_consuming_p(Ins))) andalso
                                (not al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(Ins), "unique"))));
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_sroa_clo_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Fm,
                case al_truthy(Ok) of
                    true -> al_put(Roots, D0, [xa_air_fn_name(Tgt), xa_list_len(xa_air_fn_params(Tgt)), al_cdr(Args)]);
                    false -> Roots
                end
            )
    end.

%% Local closure roots of a function.
xa_air_sroa_clo_roots(Blocks, B, Nb, Fm, Roots) ->
    case (B >= Nb) of
        true -> Roots;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_sroa_clo_roots(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Fm,
                xa_air_sroa_clo_insts(Insts, 0, al_len(Insts), Fm, Roots)
            )
    end.

%% Aliases each parameter of the components `labs` fed by exactly one closure root. Returns (alias . pmap).
xa_air_sroa_clo_alias_grps(Labs, Gm, Inc, Alias, Roots, Cand, Pmap) ->
    case (Labs =:= nil orelse Labs =:= []) of
        true -> al_cons(Alias, Pmap);
        false ->
            Ps = maps:get(al_car(Labs), Gm, nil),
            Fe = xa_air_sroa_gf(Ps, Inc, Alias, Roots, Cand, [#{}]),
            Fs = maps:keys(al_car(Fe)),
            case ((is_list(Fs) andalso Fs =/= []) andalso
                al_null(al_cdr(Fs)) andalso
                (not al_truthy(al_cdr(Fe)))) of
                true ->
                    xa_air_sroa_clo_alias_grps(
                        al_cdr(Labs),
                        Gm,
                        Inc,
                        xa_air_sroa_clo_alias_ps(Ps, al_car(Fs), Alias),
                        Roots,
                        Cand,
                        xa_air_sroa_clo_pmap(Ps, Cand, Pmap)
                    );
                false -> xa_air_sroa_clo_alias_grps(al_cdr(Labs), Gm, Inc, Alias, Roots, Cand, Pmap)
            end
    end.

%% Maps every name of `ps` to root `rn`.
xa_air_sroa_clo_alias_ps(Ps, Rn, Alias) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Alias;
        false -> xa_air_sroa_clo_alias_ps(al_cdr(Ps), Rn, al_put(Alias, al_car(Ps), Rn))
    end.

%% Records the `(block . index)` of every parameter of `ps`.
xa_air_sroa_clo_pmap(Ps, Cand, Pmap) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Pmap;
        false -> xa_air_sroa_clo_pmap(al_cdr(Ps), Cand, al_put(Pmap, al_car(Ps), maps:get(al_car(Ps), Cand, nil)))
    end.

%% Aliases of the closure roots through block parameters every edge feeds with one closure (greatest fixed point, so a
%% closure carried unchanged around a loop stays known). Returns (alias . pmap).
xa_air_sroa_clo_alias(Blocks, Nb, Badt, Roots) ->
    Alias = xa_air_sroa_seed_alias(maps:keys(Roots), #{}),
    Inc = xa_air_sroa_inc_src(Blocks, 0, Nb, #{}),
    Cand0 = xa_air_sroa_gc_blocks(Blocks, 0, Nb, Inc, Badt, Alias, #{}),
    Names = maps:keys(Cand0),
    N = al_wrap((xa_list_len(Names) + 1)),
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Alias, #{});
        false ->
            Cand = xa_air_sroa_gc_fix(Names, Inc, Alias, Roots, Cand0, nil, N),
            Pairs = xa_air_sroa_gc_pairs(Names, Inc, Cand, nil),
            Gm = xa_air_sroa_lab_groups(
                Names,
                xa_air_sroa_lab_fix(Pairs, xa_air_sroa_lab_init(Names, 0, #{}), N),
                Cand,
                #{}
            ),
            xa_air_sroa_clo_alias_grps(maps:keys(Gm), Gm, Inc, Alias, Roots, Cand, #{})
    end.

%% Site of a closure use at operand `pos` of instruction `ins`, or nil when it escapes: 'fc (`rt_b_funcall`), 'clo
%% (`call.clo`) with the target's arity, or `(hof . name)` (the closure passed to a known function).
xa_air_sroa_clo_site(Ins, Pos, Info, Fm, Fname) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    One = ((is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts)) andalso
        (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "val")),
    Aok = xa_air_sroa_clo_attrs_ok(xa_air_inst_attrs(Ins)),
    N = xa_list_len(Args),
    case (not (al_truthy(One) andalso al_truthy(Aok))) of
        true -> nil;
        false -> case ((Op =:= "call.rt") andalso
            (Pos =:= 1) andalso
            (xa_air_v_callee_name(Args) =:= "rt_b_funcall") andalso
            (al_wrap((N - 2)) =:= al_nth(1, Info))) of
            true -> fc;
            false -> case ((Op =:= "call.clo") andalso (Pos =:= 0) andalso (al_wrap((N - 1)) =:= al_nth(1, Info))) of
                true -> clo;
                false -> case ((Op =:= "call") andalso
                    (Pos >= 1) andalso
                    al_null(xa_air_inst_attrs(Ins)) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                    maps:is_key(xa_air_v_callee_name(Args), Fm) andalso
                    (not (xa_air_v_callee_name(Args) =:= Fname))) of
                    true -> [hof, xa_air_v_callee_name(Args), Pos];
                    false -> nil
                end
            end
        end
    end.

%% Classifies the closure uses of one block's instructions. Returns `(bad sites)`, sites mapping a root to `(key . site)`.
xa_air_sroa_clo_cls_insts(Insts, I, N, B, Cctx, St) ->
    case (I >= N) of
        true -> St;
        false ->
            Ins = al_at(Insts, I),
            Good = al_nth(0, Cctx),
            Hits = xa_air_sroa_alias_args(xa_air_inst_args(Ins), 0, al_nth(4, Cctx), Good, nil),
            Rn = case ((is_list(Hits) andalso Hits =/= []) andalso al_null(al_cdr(Hits))) of
                true -> al_cdr(al_car(Hits));
                false -> nil
            end,
            S = case (Rn =:= nil orelse Rn =:= []) of
                true -> nil;
                false ->
                    xa_air_sroa_clo_site(
                        Ins,
                        al_car(al_car(Hits)),
                        maps:get(Rn, Good, nil),
                        al_nth(2, Cctx),
                        al_nth(3, Cctx)
                    )
            end,
            xa_air_sroa_clo_cls_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Cctx,
                case (Hits =:= nil orelse Hits =:= []) of
                    true -> St;
                    false -> case (S =:= nil orelse S =:= []) of
                        true -> [xa_air_sroa_mark_bad(Hits, al_nth(0, St)), al_nth(1, St)];
                        false -> [
                            al_nth(0, St),
                            al_put(al_nth(1, St), Rn, al_cons(al_cons(xa_air_sroa_key(B, I), S), maps:get(Rn, al_nth(1, St), nil)))
                        ]
                    end
                end
            )
    end.

%% Classifies a terminator: a `tailcall.clo` of a closure with matching arity is a 'tail site (keyed -1-b); other
%% operands escape unless they are edges into a parameter aliasing the same closure.
xa_air_sroa_clo_cls_term(Term, B, Cctx, St) ->
    Args = xa_air_term_args(Term),
    Good = al_nth(0, Cctx),
    Hits = xa_air_sroa_alias_args(Args, 0, al_nth(4, Cctx), Good, nil),
    Rn = case ((is_list(Hits) andalso Hits =/= []) andalso
        al_null(al_cdr(Hits)) andalso
        (al_car(al_car(Hits)) =:= 0)) of
        true -> al_cdr(al_car(Hits));
        false -> nil
    end,
    case ((not (Rn =:= nil orelse Rn =:= [])) andalso
        (al_str(xa_air_term_op(Term)) =:= "tailcall.clo") andalso
        al_truthy(xa_air_sroa_clo_attrs_ok(xa_air_term_attrs(Term))) andalso
        (al_wrap((xa_list_len(Args) - 1)) =:= al_nth(1, maps:get(Rn, Good, nil)))) of
        true ->
            [
                al_nth(0, St),
                al_put(al_nth(1, St), Rn, al_cons(al_cons(al_wrap((-1 - B)), tail), maps:get(Rn, al_nth(1, St), nil)))
            ];
        false -> [xa_air_sroa_classify_term(Args, al_nth(4, Cctx), Good, al_nth(0, St)), al_nth(1, St)]
    end.

%% Classifies the closure uses of every block. Returns `(bad sites)`.
xa_air_sroa_clo_cls(Blocks, B, Nb, Cctx, St) ->
    case (B >= Nb) of
        true -> St;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            S1 = xa_air_sroa_clo_cls_insts(Insts, 0, al_len(Insts), B, Cctx, St),
            xa_air_sroa_clo_cls(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Cctx,
                xa_air_sroa_clo_cls_term(xa_air_blk_term(Blk), B, Cctx, S1)
            )
    end.

%% Closure analysis of a function: `(roots alias pmap bad sites)` for the closure roots `roots`.
xa_air_sroa_clo_analyze(Fn, Roots, Fm) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Cfg = xa_air_sroa_cfg_loop(Blocks, 0, Nb, #{}, #{}),
    Ap = xa_air_sroa_clo_alias(Blocks, Nb, al_cdr(Cfg), Roots),
    Ectx = [nil, al_car(Ap), Blocks, xa_air_sroa_blkidx(Blocks, 0, Nb, #{}), al_cdr(Ap), nil, #{}, #{}, #{}],
    Cl = xa_air_sroa_clo_cls(Blocks, 0, Nb, [Roots, al_car(Ap), Fm, xa_air_fn_name(Fn), Ectx], [#{}, #{}]),
    [Roots, al_car(Ap), al_cdr(Ap), al_nth(0, Cl), al_nth(1, Cl)].

%% First closure root of `rns` free of escapes with at least one site, or nil.
xa_air_sroa_clo_pick(Rns, An) ->
    case (Rns =:= nil orelse Rns =:= []) of
        true -> nil;
        false -> case ((not maps:is_key(al_car(Rns), al_nth(3, An))) andalso
            al_pairp(maps:get(al_car(Rns), al_nth(4, An), nil))) of
            true -> al_car(Rns);
            false -> xa_air_sroa_clo_pick(al_cdr(Rns), An)
        end
    end.

%% First higher-order site `(key . (hof . name))` among `sites`, or nil.
xa_air_sroa_clo_hof_site(Sites) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> nil;
        false -> case al_pairp(al_cdr(al_car(Sites))) of
            true -> al_car(Sites);
            false -> xa_air_sroa_clo_hof_site(al_cdr(Sites))
        end
    end.

%% Instruction at key `key` of a block vector.
xa_air_sroa_inst_at(Blocks, Key) ->
    al_at(xa_air_blk_insts(al_at(Blocks, al_wrap(al_div(Key, 1048576)))), al_mod(Key, 1048576)).

%% List `xs` without its element at index `k`.
% -spec xa_air_sroa_drop_nth(any(), integer(), any()) -> any().
xa_air_sroa_drop_nth(Xs, K, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (K =:= 0) of
            true -> xa_append_fast(lists:reverse(Acc), al_cdr(Xs));
            false -> xa_air_sroa_drop_nth(al_cdr(Xs), al_wrap((K - 1)), al_cons(al_car(Xs), Acc))
        end
    end.

%% Variable operands of parameter specs.
xa_air_sroa_param_vars(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_sroa_param_vars(al_cdr(Ps), al_cons([var, al_nth(0, al_car(Ps))], Acc))
    end.

%% Direct call of a devirtualized closure site: `(call (sym tgt) caps... rest...)` with the site's results and facts.
xa_air_sroa_clo_call(Ins, Tgt, Caps, Rest) ->
    xa_air_mk_inst(
        xa_air_inst_dsts(Ins),
        "call",
        al_cons(['imm-sym', Tgt], xa_append_fast(Caps, Rest)),
        xa_air_inst_facts(Ins),
        xa_air_inst_src(Ins),
        nil
    ).

%% Instruction replacements of the direct sites `sites` (key -> inst) for target `tgt` and captured operands `caps`.
xa_air_sroa_clo_reps(Sites, Blocks, Tgt, Caps, Reps) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> Reps;
        false ->
            K = al_car(al_car(Sites)),
            S = al_cdr(al_car(Sites)),
            Ins = case (K < 0) of
                true -> nil;
                false -> xa_air_sroa_inst_at(Blocks, K)
            end,
            Args = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ins)
            end,
            xa_air_sroa_clo_reps(
                al_cdr(Sites),
                Blocks,
                Tgt,
                Caps,
                case (S =:= fc) of
                    true -> al_put(Reps, K, xa_air_sroa_clo_call(Ins, Tgt, Caps, al_cdr(al_cdr(Args))));
                    false -> case (S =:= clo) of
                        true -> al_put(Reps, K, xa_air_sroa_clo_call(Ins, Tgt, Caps, al_cdr(Args)));
                        false -> Reps
                    end
                end
            )
    end.

%% Terminator replacements of the tail sites (block -> (extra-inst . term)): a direct `tailcall` when `spec`, else a
%% direct call returning its result. Returns (treps . taken).
xa_air_sroa_clo_treps(Sites, Blocks, Tgt, Caps, Spec, Vt, Taken, Treps) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> al_cons(Treps, Taken);
        false ->
            K = al_car(al_car(Sites)),
            B = al_wrap((-1 - K)),
            Term = case (K < 0) of
                true -> xa_air_blk_term(al_at(Blocks, B));
                false -> nil
            end,
            Rest = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> al_cdr(xa_air_term_args(Term))
            end,
            Cargs = al_cons(['imm-sym', Tgt], xa_append_fast(Caps, Rest)),
            Nm = case ((Term =:= nil orelse Term =:= []) orelse al_truthy(Spec)) of
                true -> nil;
                false -> xa_air_opt_licm_fresh("sroa_ct", "", B, Vt, Taken)
            end,
            xa_air_sroa_clo_treps(
                al_cdr(Sites),
                Blocks,
                Tgt,
                Caps,
                Spec,
                Vt,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Taken;
                    false -> al_put(Taken, Nm, true)
                end,
                case (Term =:= nil orelse Term =:= []) of
                    true -> Treps;
                    false -> case al_truthy(Spec) of
                        true -> al_put(Treps, B, al_cons(nil, xa_air_mk_term("tailcall", Cargs, xa_air_term_src(Term), nil)));
                        false -> al_put(Treps, B, al_cons(xa_air_mk_inst([[Nm, "val"]], "call", Cargs, nil, xa_air_term_src(Term), nil), xa_air_mk_term("ret", [[var, Nm]], xa_air_term_src(Term), nil)))
                    end
                end
            )
    end.

%% Dropped alias parameters of closure root `rn`: block name -> indices.
xa_air_sroa_clo_drop(Ps, Alias, Pmap, Rn, Drop) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Drop;
        false ->
            Pj = maps:get(al_car(Ps), Pmap, nil),
            xa_air_sroa_clo_drop(
                al_cdr(Ps),
                Alias,
                Pmap,
                Rn,
                case (maps:get(al_car(Ps), Alias, nil) =:= Rn) of
                    true -> al_put(Drop, al_car(Pj), al_cons(al_cdr(Pj), maps:get(al_car(Pj), Drop, nil)));
                    false -> Drop
                end
            )
    end.

%% Instructions of one block under the replacements `reps`, reversed onto `acc`.
xa_air_sroa_clo_rw_insts(Insts, I, N, B, Reps, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            R = maps:get(xa_air_sroa_key(B, I), Reps, nil),
            xa_air_sroa_clo_rw_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Reps,
                al_cons(case (R =:= nil orelse R =:= []) of
                    true -> al_at(Insts, I);
                    false -> R
                end, Acc)
            )
    end.

%% Rewrites every block for closure devirtualization: replaced instructions and terminators, alias parameters and
%% their edge arguments dropped.
xa_air_sroa_clo_rw(Blocks, B, Nb, Reps, Treps, Drop, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Insts = xa_air_blk_insts(Blk),
            Tr = maps:get(B, Treps, nil),
            Tbl = [#{}, #{}, #{}, Drop, #{}, nil],
            Ri = xa_air_sroa_clo_rw_insts(Insts, 0, al_len(Insts), B, Reps, nil),
            T0 = xa_air_blk_term(Blk),
            Term = case (Tr =:= nil orelse Tr =:= []) of
                true ->
                    xa_air_mk_term(
                        xa_air_term_op(T0),
                        xa_air_sroa_subst_ops(xa_air_term_args(T0), Tbl, nil),
                        xa_air_term_src(T0),
                        xa_air_term_attrs(T0)
                    );
                false -> al_cdr(Tr)
            end,
            xa_air_sroa_clo_rw(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Reps,
                Treps,
                Drop,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    Bname,
                    xa_air_sroa_rw_params(xa_air_blk_params(Blk), 0, maps:get(Bname, Drop, nil), nil, Tbl, nil),
                    xa_air_list_to_vec(
                        lists:reverse(case ((not (Tr =:= nil orelse Tr =:= [])) andalso (not al_null(al_car(Tr)))) of
                            true -> al_cons(al_car(Tr), Ri);
                            false -> Ri
                        end)
                    ),
                    Term,
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Devirtualized blocks of closure root `rn` under analysis `an`: every site calls `tgt` with `caps` directly (tail sites
%% as a direct tailcall when `spec`), alias parameters dropped, plus the extra dropped parameters `drop0`.
xa_air_sroa_clo_apply(Blocks, An, Rn, Tgt, Caps, Spec, Drop0) ->
    Sites = maps:get(Rn, al_nth(4, An), nil),
    Nb = al_len(Blocks),
    Tr = xa_air_sroa_clo_treps(
        Sites,
        Blocks,
        Tgt,
        Caps,
        Spec,
        xa_air_sroa_defnames(Blocks, 0, Nb, #{}),
        #{},
        #{}
    ),
    xa_air_sroa_clo_rw(
        Blocks,
        0,
        Nb,
        xa_air_sroa_clo_reps(Sites, Blocks, Tgt, Caps, #{}),
        al_car(Tr),
        xa_air_sroa_clo_drop(maps:keys(al_nth(2, An)), al_nth(1, An), al_nth(2, An), Rn, Drop0),
        nil
    ).

%% True when no block of `blocks` ends in a direct or unknown tail call.
% -spec xa_air_sroa_no_tail_p(any(), integer(), integer()) -> any().
xa_air_sroa_no_tail_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false -> case al_truthy(begin
            Op = al_str(xa_air_term_op(xa_air_blk_term(al_at(Blocks, B)))),
            ((Op =:= "tailcall") orelse (Op =:= "tailcall.u") orelse (Op =:= "tailcall.clo"))
        end) of
            true -> nil;
            false -> xa_air_sroa_no_tail_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% True when a site list holds a tail site.
xa_air_sroa_has_tail_p(Sites) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(Sites)) =:= tail) of
            true -> true;
            false -> xa_air_sroa_has_tail_p(al_cdr(Sites))
        end
    end.

%% Specialization `name` of higher-order function `h` for a closure passed as its parameter `idx`: the parameter becomes
%% leading capture parameters and every call of it a direct call of `tgt`. Nil when `h` uses the closure otherwise.
xa_air_sroa_hof_spec(H, Idx, Tgt, Nparams, Ncaps, Name, Fm) ->
    Blocks = xa_air_fn_blocks(H),
    Nb = al_len(Blocks),
    E = al_at(Blocks, 0),
    P = al_nth(Idx, xa_air_blk_params(E)),
    V = case (P =:= nil orelse P =:= []) of
        true -> nil;
        false -> xa_air_v_param_name(P)
    end,
    Roots = case (V =:= nil orelse V =:= []) of
        true -> #{};
        false -> al_put(#{}, V, [Tgt, Nparams, nil])
    end,
    An = case ((V =:= nil orelse V =:= []) orelse (not al_truthy(xa_air_sroa_lam_ok_p(H)))) of
        true -> nil;
        false -> xa_air_sroa_clo_analyze(H, Roots, Fm)
    end,
    Sites = case (An =:= nil orelse An =:= []) of
        true -> nil;
        false -> maps:get(V, al_nth(4, An), nil)
    end,
    case ((An =:= nil orelse An =:= []) orelse
        maps:is_key(V, al_nth(3, An)) orelse
        (Sites =:= nil orelse Sites =:= []) orelse
        (not al_null(xa_air_sroa_clo_hof_site(Sites)))) of
        true -> nil;
        false ->
            Pre = xa_air_sroa_cap_params(Ncaps, 0, xa_air_sroa_defnames(Blocks, 0, Nb, #{}), #{}, nil),
            Bs = xa_air_sroa_clo_apply(
                Blocks,
                An,
                V,
                Tgt,
                xa_air_sroa_param_vars(Pre, nil),
                true,
                al_put(#{}, xa_air_blk_name(E), [Idx])
            ),
            Bs2 = xa_air_sroa_env_rebuild(Bs, 0, Nb, #{}, Pre, nil),
            xa_air_opt_rebuild_fn(
                xa_air_mk_fn(
                    Name,
                    xa_append_fast(Pre, xa_air_sroa_drop_nth(xa_air_fn_params(H), Idx, nil)),
                    xa_air_fn_rets(H),
                    xa_air_fn_effects(H),
                    xa_air_fn_caps(H),
                    Bs2,
                    #{},
                    nil,
                    #{},
                    xa_air_fn_attrs(H)
                ),
                Bs2
            )
    end.

%% True when an operand list names one of the functions of `pend` by symbol.
xa_air_sroa_names_pend_p(Ops, Pend) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= 'imm-sym') andalso
            maps:is_key(al_str(al_nth(1, al_car(Ops))), Pend)) of
            true -> true;
            false -> xa_air_sroa_names_pend_p(al_cdr(Ops), Pend)
        end
    end.

%% True when some instruction of `insts` names a function of `pend`.
% -spec xa_air_sroa_insts_pend_p(any(), integer(), integer(), any()) -> any().
xa_air_sroa_insts_pend_p(Insts, I, N, Pend) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_sroa_names_pend_p(xa_air_inst_args(al_at(Insts, I)), Pend)) of
            true -> true;
            false -> xa_air_sroa_insts_pend_p(Insts, al_wrap((I + 1)), N, Pend)
        end
    end.

%% True when some block still refers to a function of `pend` (an unpacked lambda the inliner did not splice).
% -spec xa_air_sroa_refs_pend_p(any(), integer(), integer(), any()) -> any().
xa_air_sroa_refs_pend_p(Blocks, B, Nb, Pend) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            case xa_air_sroa_insts_pend_p(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Pend) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_air_sroa_names_pend_p(xa_air_term_args(xa_air_blk_term(Blk)), Pend) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_air_sroa_refs_pend_p(Blocks, al_wrap((B + 1)), Nb, Pend)
                    end
            end
    end.

%% Instructions of one block without the unused `h.clo.new` of the devirtualized closures `names`.
% -spec xa_air_sroa_dead_clo_insts(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_sroa_dead_clo_insts(Insts, I, N, Names, Uses, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            D0 = xa_air_sroa_dst1(Ins),
            Dead = ((not (D0 =:= nil orelse D0 =:= [])) andalso
                maps:is_key(D0, Names) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "h.clo.new") andalso
                (not maps:is_key(D0, Uses))),
            xa_air_sroa_dead_clo_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Names,
                Uses,
                case al_truthy(Dead) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

%% Blocks without the unused allocations of the devirtualized closures.
% -spec xa_air_sroa_dead_clo_blks(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_sroa_dead_clo_blks(Blocks, B, Nb, Names, Uses, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            xa_air_sroa_dead_clo_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Names,
                Uses,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_air_sroa_dead_clo_insts(
                        xa_air_blk_insts(Blk),
                        0,
                        al_len(xa_air_blk_insts(Blk)),
                        Names,
                        Uses,
                        nil
                    ),
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Devirtualizes the higher-order site `site` of closure `rn` (unpacked lambda `ename`): the callee is specialized for
%% the closure and inlined. Returns the new function, or nil when specialization or inlining fails.
xa_air_sroa_clo_hof(Fn, An, Rn, Site, Ename, Fm, Dk, Pend) ->
    Info = maps:get(Rn, al_nth(0, An), nil),
    Hname = al_nth(1, al_cdr(Site)),
    Pos = al_nth(2, al_cdr(Site)),
    Sname = xa_air_sroa_clo_name(Hname, Fm, Pend, 0),
    Hc = xa_air_sroa_hof_spec(
        maps:get(Hname, Fm, nil),
        al_wrap((Pos - 1)),
        Ename,
        al_nth(1, Info),
        xa_list_len(al_nth(2, Info)),
        Sname,
        Fm
    ),
    case ((Hc =:= nil orelse Hc =:= []) orelse
        (not al_truthy(xa_air_opt_h_inline_callee_ok_p(Hc, xa_air_sroa_clo_kinds(Dk))))) of
        true -> nil;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Ins = xa_air_sroa_inst_at(Blocks, al_car(Site)),
            Call = xa_air_sroa_clo_call(
                Ins,
                Sname,
                al_nth(2, Info),
                xa_air_sroa_drop_nth(al_cdr(xa_air_inst_args(Ins)), al_wrap((Pos - 1)), nil)
            ),
            Bs = xa_air_sroa_clo_rw(Blocks, 0, al_len(Blocks), al_put(#{}, al_car(Site), Call), #{}, #{}, nil),
            Fn2 = xa_air_opt_h_inline_fn(xa_air_opt_rebuild_fn(Fn, Bs), al_put(#{}, Sname, Hc), #{}),
            B2 = xa_air_fn_blocks(Fn2),
            case al_truthy(xa_air_sroa_refs_pend_p(B2, 0, al_len(B2), al_put(#{}, Sname, true))) of
                true -> nil;
                false -> Fn2
            end
    end.

%% One devirtualization step for closure `rn`: its unpacked lambda `ef` replaces either one higher-order site
%% (specialized and inlined) or every direct site. Returns the new function, or nil when the step is not possible.
xa_air_sroa_clo_step(Fn, An, Rn, Ef, Fm, Dk, Pend) ->
    Sites = maps:get(Rn, al_nth(4, An), nil),
    Hs = xa_air_sroa_clo_hof_site(Sites),
    Ename = xa_air_fn_name(Ef),
    Eb = xa_air_fn_blocks(Ef),
    case (not al_truthy(xa_air_opt_h_inline_callee_ok_p(Ef, xa_air_sroa_clo_kinds(Dk)))) of
        true -> nil;
        false -> case (al_truthy(xa_air_sroa_has_tail_p(Sites)) andalso
            (not al_truthy(xa_air_sroa_no_tail_p(Eb, 0, al_len(Eb))))) of
            true -> nil;
            false -> case (not (Hs =:= nil orelse Hs =:= [])) of
                true -> xa_air_sroa_clo_hof(Fn, An, Rn, Hs, Ename, Fm, Dk, Pend);
                false -> xa_air_opt_rebuild_fn(
                    Fn,
                    xa_air_sroa_clo_apply(
                        xa_air_fn_blocks(Fn),
                        An,
                        Rn,
                        Ename,
                        al_nth(2, maps:get(Rn, al_nth(0, An), nil)),
                        nil,
                        #{}
                    )
                )
            end
        end
    end.

%% Devirtualizes the local closures of `fn` one step at a time (bounded by `fuel`; closures in `skip` failed). Returns
%% `(fn pend names)`: the unpacked lambdas still to inline and the devirtualized closure names.
% -spec xa_air_sroa_clo_iter(any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_sroa_clo_iter(Fn, Fm, Dk, Pend, Names, Skip, Fuel) ->
    Blocks = xa_air_fn_blocks(Fn),
    Roots = xa_air_sroa_del_all(maps:keys(Skip), xa_air_sroa_clo_roots(Blocks, 0, al_len(Blocks), Fm, #{})),
    An = case (al_len(Roots) =:= 0) of
        true -> nil;
        false -> xa_air_sroa_clo_analyze(Fn, Roots, Fm)
    end,
    Rn = case (An =:= nil orelse An =:= []) of
        true -> nil;
        false -> xa_air_sroa_clo_pick(maps:keys(Roots), An)
    end,
    case ((Rn =:= nil orelse Rn =:= []) orelse (Fuel =< 0)) of
        true -> [Fn, Pend, Names];
        false ->
            Info = maps:get(Rn, Roots, nil),
            Ename = xa_air_sroa_clo_name(al_nth(0, Info), Fm, Pend, 0),
            Ef = xa_air_sroa_env_fn(maps:get(al_nth(0, Info), Fm, nil), xa_list_len(al_nth(2, Info)), Ename),
            Fn2 = case (Ef =:= nil orelse Ef =:= []) of
                true -> nil;
                false -> xa_air_sroa_clo_step(Fn, An, Rn, Ef, Fm, Dk, Pend)
            end,
            case (Fn2 =:= nil orelse Fn2 =:= []) of
                true -> xa_air_sroa_clo_iter(Fn, Fm, Dk, Pend, Names, al_put(Skip, Rn, true), al_wrap((Fuel - 1)));
                false ->
                    xa_air_sroa_clo_iter(
                        Fn2,
                        Fm,
                        Dk,
                        al_put(Pend, Ename, Ef),
                        al_put(Names, Rn, true),
                        Skip,
                        al_wrap((Fuel - 1))
                    )
            end
    end.

%% Devirtualizes the escape-free local closures of one `-O2` (`loop-opt`) function: every unpacked lambda is inlined and
%% the dead closure allocations dropped, or `fn` is returned unchanged when any unpacked call would remain.
xa_air_sroa_clo_fn(Fn, Fm, Dk) ->
    case (not al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt"))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Roots = xa_air_sroa_clo_roots(Blocks, 0, al_len(Blocks), Fm, #{}),
            case (al_len(Roots) =:= 0) of
                true -> Fn;
                false ->
                    R = xa_air_sroa_clo_iter(Fn, Fm, Dk, #{}, #{}, #{}, 8),
                    case (al_len(al_nth(1, R)) =:= 0) of
                        true -> Fn;
                        false ->
                            Fn2 = xa_air_opt_h_inline_fn(al_nth(0, R), al_nth(1, R), #{}),
                            B2 = xa_air_fn_blocks(Fn2),
                            Nb = al_len(B2),
                            case al_truthy(xa_air_sroa_refs_pend_p(B2, 0, Nb, al_nth(1, R))) of
                                true -> Fn;
                                false ->
                                    xa_air_opt_rebuild_fn(
                                        Fn2,
                                        xa_air_sroa_dead_clo_blks(B2, 0, Nb, al_nth(2, R), xa_air_opt_count_uses_blks(B2, 0, Nb, #{}), nil)
                                    )
                            end
                    end
            end
    end.

%% Applies `xa-air-sroa-clo-fn` across `fs`, preserving the list identity `orig` when nothing changes.
xa_air_sroa_clo_fns_loop(Fs, Orig, Fm, Dk, Acc, Chg) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> Orig
            end;
        false ->
            Nf = xa_air_sroa_clo_fn(al_car(Fs), Fm, Dk),
            xa_air_sroa_clo_fns_loop(
                al_cdr(Fs),
                Orig,
                Fm,
                Dk,
                al_cons(Nf, Acc),
                case Chg of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not (Nf =:= al_car(Fs)))
                end
            )
    end.

%% Module entry of closure devirtualization, run before the AIR-H inliner: escape-free local closures of `-O2` functions
%% become direct inlined calls of their lambdas (captures passed as values), and their allocations disappear.
xa_air_sroa_clo_fns(Fns, Dk) ->
    xa_air_opt_par_sroa_clo_fns(Fns, Dk).

%% Repeats SROA rounds (bounded by `fuel`) so a record that only escaped into another record's fields (`Point` inside
%% `Rect`) is replaced once its container is gone. Guard tails become extensible once this invocation versions a
%% function that had none, so no other pass can have retargeted their failure edges.
% -spec xa_air_sroa_fn_loop(any(), integer(), any()) -> any().
xa_air_sroa_fn_loop(Fn, Fuel, TailsOk) ->
    case (Fuel =< 0) of
        true -> Fn;
        false ->
            R = xa_air_sroa_round(Fn, TailsOk),
            case (R =:= Fn) of
                true -> Fn;
                false ->
                    xa_air_sroa_fn_loop(
                        R,
                        al_wrap((Fuel - 1)),
                        case TailsOk of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (not al_truthy(xa_air_sroa_has_vg_p(Fn))) of
                                    true ->
                                        xa_air_sroa_has_vg_p(R);
                                    false -> nil
                                end
                        end
                    )
            end
    end.

%% True when some block of `fn` is a loop-version guard block (`sroa_vg*`).
xa_air_sroa_has_vg_p(Fn) ->
    Bi = xa_air_sroa_blkidx(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn)), #{}),
    xa_air_sroa_vg_name_in_p(maps:keys(Bi)).

%% True when some name of `ns` starts with `sroa_vg`.
xa_air_sroa_vg_name_in_p(Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case ((al_len(al_car(Ns)) > 7) andalso (al_sub(al_car(Ns), 0, 7) =:= "sroa_vg")) of
            true -> true;
            false -> xa_air_sroa_vg_name_in_p(al_cdr(Ns))
        end
    end.

%% Public per-function entry without module data kinds: scalar-replaces non-escaping fresh records of `-O2`
%% (`loop-opt`) functions and forwards their `f64` boxes (`xa-air-opt-sroa-fn-dk`), returning other functions unchanged.
xa_air_opt_sroa_fn(Fn) ->
    xa_air_opt_sroa_fn_dk(Fn, nil).

%% Data-kind table for a multi-block inline candidate. An `-O2` (`loop-opt`) user callee is marked `rt-ok`, admitting
%% the boxing and checked-read slow paths of its inlined struct reads (`xa-air-opt-sroa-inl-rt-p`). It is also marked
%% `trap-ok`, so the AIR-H inliner clones its `trap` exits as the x86-64 M4b inliner does, when those exits are all
%% `cold` (typed-parameter unboxing), the callee returns a record it allocates (a constructor or wrapper whose record
%% SROA can then replace in the caller), or it is tiny (at most 40 instructions: a guarded struct consumer such as a
%% point sum). Larger callees with error exits stay out of line, so hot callers keep their inline budget. Generated
%% struct accessors and updaters (`__xa_sv` first parameter) keep their out-of-line cold error path, and runtime
%% routines (no `loop-opt`) keep the stricter rule.
xa_air_opt_sroa_inl_kinds(Fn, DataKinds) ->
    P0 = al_car(xa_air_fn_params(Fn)),
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((not al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt"))) orelse
        ((is_list(P0) andalso P0 =/= []) andalso (al_str(xa_air_v_param_name(P0)) =:= "__xa_sv"))) of
        true -> DataKinds;
        false -> case (al_truthy(xa_air_sroa_traps_cold_p(Blocks, 0, Nb)) orelse
            al_truthy(xa_air_sroa_returns_fresh_p(Blocks, 0, Nb)) orelse
            (xa_air_sroa_n_insts(Blocks, 0, Nb, 0) =< 40)) of
            true -> al_put(al_put(DataKinds, 'rt-ok', true), 'trap-ok', true);
            false -> al_put(DataKinds, 'rt-ok', true)
        end
    end.

%% Total instruction count of a block vector.
xa_air_sroa_n_insts(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            xa_air_sroa_n_insts(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_wrap((Acc + al_len(xa_air_blk_insts(al_at(Blocks, B)))))
            )
    end.

%% True when every block ending in `trap` is marked `cold`.
xa_air_sroa_traps_cold_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            case ((not (Term =:= nil orelse Term =:= [])) andalso
                (al_str(xa_air_term_op(Term)) =:= "trap") andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold")))) of
                true -> nil;
                false -> xa_air_sroa_traps_cold_p(Blocks, al_wrap((B + 1)), Nb)
            end
    end.

%% True when some block returns a record it allocates itself (`l.tag`, `h.vec.new` or `h.cons` result).
xa_air_sroa_returns_fresh_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            V = case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "ret")) of
                true -> xa_air_sroa_vname(al_car(xa_air_term_args(Term)));
                false -> nil
            end,
            Insts = xa_air_blk_insts(Blk),
            case ((not (V =:= nil orelse V =:= [])) andalso
                al_truthy(xa_air_sroa_defined_fresh_p(Insts, 0, al_len(Insts), V))) of
                true -> true;
                false -> xa_air_sroa_returns_fresh_p(Blocks, al_wrap((B + 1)), Nb)
            end
    end.

%% True when `insts` define `v` by a fresh-record instruction.
xa_air_sroa_defined_fresh_p(Insts, I, N, V) ->
    case (I >= N) of
        true -> nil;
        false -> case (xa_air_sroa_dst1(al_at(Insts, I)) =:= V) of
            true -> Op = al_str(xa_air_inst_op(al_at(Insts, I))),
            ((Op =:= "l.tag") orelse (Op =:= "h.vec.new") orelse (Op =:= "h.cons"));
            false -> xa_air_sroa_defined_fresh_p(Insts, al_wrap((I + 1)), N, V)
        end
    end.

%% Runtime routines an AIR-H inline candidate may call: the leaf FFI whitelist, plus, for an `-O2` callee (`rt-ok`),
%% the scalar boxing/unboxing and checked-read slow paths of typed struct constructors and accessors.
xa_air_opt_sroa_inl_rt_p(RtName, DataKinds) ->
    case xa_air_opt_h_inline_leaf_rt_p(RtName) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_null(maps:get('rt-ok', DataKinds, nil))) of
                true ->
                    case xa_word_rt_bitop_p(RtName) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xa_word_rt_fix_p(RtName) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xa_word_u64_rt_p(RtName) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            ((RtName =:= "rt_val_to_raw_i64") orelse
                                                (RtName =:= "rt_i64_to_val") orelse
                                                (RtName =:= "rt_b_vec_ref") orelse
                                                (RtName =:= "rt_b_f64") orelse
                                                (RtName =:= "rt_b_f64_i64") orelse
                                                (RtName =:= "rt_f64_from_i64_u") orelse
                                                (RtName =:= "rt_b_f64_add") orelse
                                                (RtName =:= "rt_b_f64_sub") orelse
                                                (RtName =:= "rt_b_f64_mul") orelse
                                                (RtName =:= "rt_b_f64_div") orelse
                                                (RtName =:= "rt_b_f64_lt") orelse
                                                (RtName =:= "rt_b_f64_gt") orelse
                                                (RtName =:= "rt_b_f64_eq") orelse
                                                (RtName =:= "rt_b_f64_sqrt") orelse
                                                (RtName =:= "rt_b_f64_floor") orelse
                                                (RtName =:= "rt_b_f64_ceil") orelse
                                                (RtName =:= "rt_b_f64_trunc") orelse
                                                (RtName =:= "rt_b_f64_to_int") orelse
                                                (RtName =:= "rt_b_f64_to_bits") orelse
                                                (RtName =:= "rt_b_bits_to_f64") orelse
                                                (RtName =:= "rt_b_f64_vec_ref") orelse
                                                (RtName =:= "rt_b_f32_vec_ref") orelse
                                                (RtName =:= "rt_b_i64_vec_ref") orelse
                                                (RtName =:= "rt_b_i32_vec_ref") orelse
                                                (RtName =:= "rt_b_u8_vec_ref") orelse
                                                (RtName =:= "rt_fbip_i64_vec_set") orelse
                                                (RtName =:= "rt_fbip_f64_vec_set") orelse
                                                (RtName =:= "rt_fbip_i32_vec_set") orelse
                                                (RtName =:= "rt_fbip_f32_vec_set") orelse
                                                (RtName =:= "rt_fbip_u8_vec_set"))
                                    end
                            end
                    end;
                false -> nil
            end
    end.

%% Per-function `-O2` entry with the module data kinds `dk` (or nil): SROA rounds, then f64 box forwarding, on
%% `loop-opt` functions; other functions (the runtime, `-O1` code) are returned unchanged.
xa_air_opt_sroa_fn_dk(Fn, Dk) ->
    case al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt")) of
        true -> xa_air_sroa_bx_fn(xa_air_sroa_fn_loop(Fn, 6, nil), Dk);
        false -> Fn
    end.

%% Optimizes an isolated function (after `-O2` SROA and f64 box forwarding with the module data kinds `dk`, the
%% H-to-L data-kind table its caller lowers with). A `loop-opt` function whose cleaned-up CFG then threads a constant
%% tag dispatch (`xa-air-sroa-tt-clean`) runs SROA, box forwarding and the AIR-H pipeline once more on the result.
xa_air_opt_h_fn_dk(Fn, Dk) ->
    xa_air_opt_h_fn_dk_lit(Fn, Dk, nil).

%% `xa-air-opt-h-fn-dk` with the module's literal vectors `literals` for AIR-H constant folding (the module optimizer
%% `xa-air-opt-h-mod-opts`, so `--emit-air-l` shows the code native lowering emits). A function the W13-C certifier
%% already finalized (`h-final`) is returned unchanged, so the certified AIR-H text is exactly what H2L lowers.
xa_air_opt_h_fn_dk_lit(Fn, Dk, Literals) ->
    case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "h-final")) of
        true -> Fn;
        false ->
            H1 = xa_air_opt_h_fn_with_literals(xa_air_opt_sroa_fn_dk(Fn, Dk), Literals),
            case (not al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(H1), "loop-opt"))) of
                true -> H1;
                false ->
                    T1 = xa_air_sroa_tt_clean(H1),
                    case (T1 =:= H1) of
                        true -> H1;
                        false -> xa_air_opt_h_fn_with_literals(xa_air_opt_sroa_fn_dk(T1, Dk), Literals)
                    end
            end
    end.

%% Self-test fixture functions, part 1: a raw struct read through a join, its cold slow path and its header check (all
%% replaced), the same struct returned (kept), the same struct in a function without `loop-opt` (untouched), and a
%% `vec` kind test on a raw struct (true, as H-to-L lowers it).
xa_air_sroa_st_src_a() ->
    Alloc = ("      (= (s val) (h.const (sym __struct_pt)))\n      (= (p ptr) (l.alloc (i 32) (i 8344)))\n" ++ "      (l.store (type val) p (i 8) s)\n      (l.store (type i64) p (i 16) a)\n" ++ "      (l.store (type i64) p (i 24) b)\n      (= (r val) (l.tag p (i 5)))\n"),
    Reads = ("    (block j ((q val))\n      (= (k b1) (h.is (kind raw-i64-struct) q))\n      (br k ok slow))\n" ++ "    (block ok ()\n      (= (q2 val) (h.refine q (fact (kind raw-i64-struct))))\n" ++ "      (= (h i64) (l.load (type i64) q2 (i -5)))\n      (= (sz i64) (l.shr h (i 8)))\n" ++ "      (= (big b1) (l.uge sz (i 32)))\n      (br big rd slow))\n" ++ "    (block rd ()\n      (= (x i64) (l.load (type i64) q2 (i 11)))\n" ++ "      (= (y i64) (l.load (type i64) q2 (i 19)))\n      (= (z i64) (l.add x y))\n" ++ "      (= (zv val) (l.fix.word z))\n      (ret zv))\n" ++ "    (block slow ()\n      (= (one val) (h.const (i 1)))\n" ++ "      (= (e val) (call.rt (sym rt_b_vec_ref) q one))\n      (ret e)))\n"),
    ("  (func sroa_raw ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n" ++ "    (block entry ((a i64) (b i64))\n" ++ Alloc ++ "      (jump j r))\n" ++ Reads ++ "  (func sroa_noattr ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((a i64) (b i64))\n" ++ Alloc ++ "      (jump j r))\n" ++ Reads ++ "  (func sroa_ret ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n" ++ "    (block entry ((a i64) (b i64))\n" ++ Alloc ++ "      (ret r)))\n" ++ "  (func sroa_vecp ((a i64) (b i64) (y val) (n val)) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div) loop-opt)\n" ++ "    (block entry ((a i64) (b i64) (y val) (n val))\n" ++ Alloc ++ "      (= (kv b1) (h.is (kind vec) r))\n      (br kv yes no))\n" ++ "    (block yes ()\n      (ret y))\n    (block no ()\n      (ret n)))\n").

%% Self-test fixture functions, part 2: a pair forwarded through a block parameter (replaced), two pairs merged at a join
%% (replaced: an acyclic phi group) and returned from it (kept), a pair compared by identity (kept), and a tuple read by
%% constant index and length (replaced).
xa_air_sroa_st_src_b() ->
    ("  (func sroa_pair ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" ++ "    (block entry ((a val) (b val))\n      (= (c val) (h.cons a b))\n      (jump j c))\n" ++ "    (block j ((d val))\n      (= (x val) (h.cdr d))\n      (ret x)))\n" ++ "  (func sroa_merge ((a val) (b val) (f b1)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" ++ "    (block entry ((a val) (b val) (f b1))\n      (br f l r))\n" ++ "    (block l ()\n      (= (c1 val) (h.cons a b))\n      (jump j c1))\n" ++ "    (block r ()\n      (= (c2 val) (h.cons b a))\n      (jump j c2))\n" ++ "    (block j ((d val))\n      (= (x val) (h.car d))\n      (ret x)))\n" ++ "  (func sroa_merge_esc ((a val) (b val) (f b1)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" ++ "    (block entry ((a val) (b val) (f b1))\n      (br f l r))\n" ++ "    (block l ()\n      (= (c1 val) (h.cons a b))\n      (jump j c1))\n" ++ "    (block r ()\n      (= (c2 val) (h.cons b a))\n      (jump j c2))\n" ++ "    (block j ((d val))\n      (ret d)))\n" ++ "  (func sroa_eq ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" ++ "    (block entry ((a val) (b val))\n      (= (c val) (h.cons a b))\n      (= (e b1) (h.eq c c))\n" ++ "      (br e y n))\n    (block y ()\n      (= (x val) (h.car c))\n      (ret x))\n" ++ "    (block n ()\n      (ret b)))\n" ++ "  (func sroa_vec ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" ++ "    (block entry ((a val) (b val))\n      (= (s val) (h.const (sym __struct_gp)))\n" ++ "      (= (v val) (h.vec.new s a b))\n      (= (n val) (h.vec.len v))\n      (= (k val) (h.const (i 3)))\n" ++ "      (= (ok b1) (h.fx.eq n k))\n      (br ok rd bad))\n" ++ "    (block rd ()\n      (= (i2 val) (h.const (i 2)))\n      (= (x val) (h.vec.ref v i2))\n      (ret x))\n" ++ "    (block bad ()\n      (ret v)))\n").

%% Self-test fixture functions, part 3: a pair passed as an `h.case` target argument (kept: the nested block reference
%% is an escape) and a raw struct holding a non-fixnum 64-bit literal compared by `l.eq` (replaced, never folded).
xa_air_sroa_st_src_c() ->
    ("  (func sroa_case ((a val) (b val) (x val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n" ++ "    (block entry ((a val) (b val) (x val))\n      (= (c val) (h.cons a b))\n" ++ "      (h.case x (((i 1) (t1 c))) (default (t1 c)))\n      (jump (t1 c)))\n" ++ "    (block t1 ((p val))\n      (= (y val) (h.car p))\n      (ret y)))\n" ++ "  (func sroa_big ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n" ++ "    (block entry ((a i64) (b i64))\n      (= (s val) (h.const (sym __struct_pt)))\n" ++ "      (= (p ptr) (l.alloc (i 32) (i 8344)))\n      (l.store (type val) p (i 8) s)\n" ++ "      (l.store (type i64) p (i 16) (i 4611686018427387904))\n      (l.store (type i64) p (i 24) b)\n" ++ "      (= (r val) (l.tag p (i 5)))\n      (= (x i64) (l.load (type i64) r (i 11)))\n" ++ "      (= (e b1) (l.eq x (i 4611686018427387904)))\n      (br e y n))\n" ++ "    (block y ()\n      (= (av val) (l.fix.word a))\n      (ret av))\n" ++ "    (block n ()\n      (= (bv val) (l.fix.word b))\n      (ret bv))))\n").

%% Self-test fixture text allocating a raw `pt` struct `r<sfx>` from `x<sfx>` and `y<sfx>`.
xa_air_sroa_st_pt(Sfx) ->
    ("      (= (s" ++ Sfx ++ " val) (h.const (sym __struct_pt)))\n      (= (p" ++ Sfx ++ " ptr) (l.alloc (i 32) (i 8344)))\n" ++ "      (l.store (type val) p" ++ Sfx ++ " (i 8) s" ++ Sfx ++ ")\n      (l.store (type i64) p" ++ Sfx ++ " (i 16) x" ++ Sfx ++ ")\n" ++ "      (l.store (type i64) p" ++ Sfx ++ " (i 24) y" ++ Sfx ++ ")\n      (= (r" ++ Sfx ++ " val) (l.tag p" ++ Sfx ++ " (i 5)))\n").

%% Self-test fixture functions, part 4: loop-carried phi groups. A raw `pt` struct and a pair accumulator (replaced), the
%% pair returned at loop exit (kept), two struct shapes merged around the loop (kept) and an unknown entry struct
%% (loop-versioned: only the original copy behind the failed guard allocates).
xa_air_sroa_st_src_d() ->
    Pt = xa_air_sroa_st_pt("1"),
    Pt0 = xa_air_sroa_st_pt("0"),
    Hd = ("    (block hd ((q val) (k i64))\n      (= (kq b1) (h.is (kind raw-i64-struct) q))\n      (br kq ok slow))\n" ++ "    (block ok ()\n      (= (q2 val) (h.refine q (fact (kind raw-i64-struct))))\n" ++ "      (= (x i64) (l.load (type i64) q2 (i 11)))\n      (= (y i64) (l.load (type i64) q2 (i 19)))\n" ++ "      (= (c b1) (l.lt k n))\n      (br c bd ex))\n" ++ "    (block slow ()\n      (= (one val) (h.const (i 1)))\n" ++ "      (= (e val) (call.rt (sym rt_b_vec_ref) q one))\n      (ret e))\n" ++ "    (block ex ()\n      (= (z i64) (l.add x y))\n      (= (zv val) (l.fix.word z))\n      (ret zv))\n" ++ "    (block bd ()\n      (= (x1 i64) (l.add x (i 1)))\n      (= (y1 i64) (l.add y k))\n"),
    Attrs = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n",
    ConsHd = ("    (block hd ((p val) (k i64))\n      (= (x val) (h.car p))\n      (= (y val) (h.cdr p))\n" ++ "      (= (z b1) (l.eq k (i 0)))\n      (br z ex bd))\n" ++ "    (block bd ()\n      (= (c1 val) (h.cons y x))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump hd c1 k1))\n"),
    ("  (func phi_pt ((a i64) (n i64)) -> (val)\n" ++ Attrs ++ "    (block entry ((a i64) (n i64))\n" ++ "      (= (x0 i64) (l.add a (i 0)))\n      (= (y0 i64) (l.add a (i 1)))\n" ++ Pt0 ++ "      (jump hd r0 (i 0)))\n" ++ Hd ++ Pt ++ "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r1 k1)))\n" ++ "  (func phi_mixed ((a i64) (n i64)) -> (val)\n" ++ Attrs ++ "    (block entry ((a i64) (n i64))\n" ++ "      (= (x0 i64) (l.add a (i 0)))\n      (= (y0 i64) (l.add a (i 1)))\n" ++ Pt0 ++ "      (jump hd r0 (i 0)))\n" ++ Hd ++ "      (= (p2 ptr) (l.alloc (i 24) (i 6296)))\n      (l.store (type val) p2 (i 8) s0)\n" ++ "      (l.store (type i64) p2 (i 16) y1)\n      (= (r2 val) (l.tag p2 (i 5)))\n" ++ "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r2 k1)))\n" ++ "  (func phi_ver ((q0 val) (n i64)) -> (val)\n" ++ Attrs ++ "    (block entry ((q0 val) (n i64))\n      (jump hd q0 (i 0)))\n" ++ Hd ++ Pt ++ "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r1 k1)))\n" ++ "  (func phi_cons ((a val) (b val) (n i64)) -> (val)\n" ++ Attrs ++ "    (block entry ((a val) (b val) (n i64))\n" ++ "      (= (c val) (h.cons a b))\n      (jump hd c n))\n" ++ ConsHd ++ "    (block ex ()\n      (ret x)))\n" ++ "  (func phi_esc ((a val) (b val) (n i64)) -> (val)\n" ++ Attrs ++ "    (block entry ((a val) (b val) (n i64))\n" ++ "      (= (c val) (h.cons a b))\n      (jump hd c n))\n" ++ ConsHd ++ "    (block ex ()\n      (ret p)))\n").

%% Self-test fixture functions, part 5: local closures. Called through `rt_b_funcall`, through `call.clo` in a loop, by a
%% tail call and through a known higher-order function (all devirtualized and inlined), returned or stored (kept), and
%% in a function without `loop-opt` (untouched).
xa_air_sroa_st_src_e() ->
    Attrs = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n",
    ("  (func clo_lam ((x val)) -> (val)\n    (attrs (effects read trap))\n    (block entry ((x val))\n" ++ "      (= (s val) (l.clo.self))\n      (= (cp val) (l.load (type val) s (i 36)))\n" ++ "      (= (y val) (h.fx.add x cp))\n      (ret y)))\n" ++ "  (func clo_ap ((f val) (x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((f val) (x val))\n      (= (r val) (call.rt (sym rt_b_funcall) f x))\n      (ret r)))\n" ++ "  (func clo_fc ((a val) (k val)) -> (val)\n" ++ Attrs ++ "    (block entry ((a val) (k val))\n" ++ "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret r)))\n" ++ "  (func clo_noattr ((a val) (k val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((a val) (k val))\n" ++ "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret r)))\n" ++ "  (func clo_loop ((a val) (k val) (n i64)) -> (val)\n" ++ Attrs ++ "    (block entry ((a val) (k val) (n i64))\n" ++ "      (jump hd a (i 0)))\n    (block hd ((acc val) (i i64))\n      (= (z b1) (l.lt i n))\n      (br z bd ex))\n" ++ "    (block bd ()\n      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.clo c acc) (attr pure t))\n" ++ "      (= (i1 i64) (l.add i (i 1)))\n      (jump hd r i1))\n    (block ex ()\n      (ret acc)))\n" ++ "  (func clo_tail ((a val) (k val)) -> (val)\n" ++ Attrs ++ "    (block entry ((a val) (k val))\n" ++ "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (tailcall.clo c a (attr pure t))))\n" ++ "  (func clo_hof ((a val) (k val)) -> (val)\n" ++ Attrs ++ "    (block entry ((a val) (k val))\n" ++ "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call (sym clo_ap) c a))\n      (ret r)))\n" ++ "  (func clo_esc ((a val) (k val)) -> (val)\n" ++ Attrs ++ "    (block entry ((a val) (k val))\n" ++ "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret c)))\n" ++ "  (func clo_st ((a val) (k val)) -> (val)\n" ++ Attrs ++ "    (block entry ((a val) (k val))\n" ++ "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.clo c a) (attr pure t))\n      (= (p val) (h.cons r c))\n" ++ "      (ret p)))\n").

%% Number of instructions with opcode `op` over all blocks of a function.
xa_air_sroa_st_count(Blocks, B, Nb, Op, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_sroa_st_count(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Op,
                xa_air_sroa_st_count_insts(Insts, 0, al_len(Insts), Op, Acc)
            )
    end.

%% Instruction walk of `xa-air-sroa-st-count`.
xa_air_sroa_st_count_insts(Insts, I, N, Op, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_sroa_st_count_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Op,
                case (al_str(xa_air_inst_op(al_at(Insts, I))) =:= Op) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Count of opcode `op` in function `fname` of module `m` (-1 when the function is missing).
xa_air_sroa_st_n(M, Fname, Op) ->
    Fn = xa_air_opt_licm_st_find_fn(M, Fname),
    case (Fn =:= nil orelse Fn =:= []) of
        true -> -1;
        false ->
            Bs = xa_air_fn_blocks(Fn),
            xa_air_sroa_st_count(Bs, 0, al_len(Bs), Op, 0)
    end.

%% True when function `fname` of module `m` has a block named `bname`.
xa_air_sroa_st_blk_p(M, Fname, Bname) ->
    Fn = xa_air_opt_licm_st_find_fn(M, Fname),
    ((not (Fn =:= nil orelse Fn =:= [])) andalso
        maps:is_key(Bname, xa_air_sroa_blkidx(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn)), #{}))).

%% Applies `xa-air-opt-sroa-fn` to every function of a module.
xa_air_sroa_st_map(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_sroa_st_map(al_cdr(Fns), al_cons(xa_air_opt_sroa_fn(al_car(Fns)), Acc))
    end.

%% Runs the SROA self-test: replaced fixtures lose their allocations and dead slow paths, escaping ones keep them, a
%% function without `loop-opt` is untouched, and the rewritten module passes the AIR verifier; the box-forwarding checks
%% (`xa-air-sroa-bx-selftest`) run first. Returns nil on success or the failing check names.
xa_air_sroa_selftest() ->
    Pr = xa_air_parse_str(("(air-module st_sroa\n" ++ (xa_air_sroa_st_src_a() ++ (xa_air_sroa_st_src_b() ++ (xa_air_sroa_st_src_d() ++ (xa_air_sroa_st_src_e() ++ xa_air_sroa_st_src_c())))))),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> [("sroa-parse: " ++ al_str(al_cdr(Pr)))];
        false ->
            M0 = al_cdr(Pr),
            Fns = xa_air_sroa_st_map(xa_air_sroa_clo_fns(xa_air_mod_funcs(M0), #{}), nil),
            M = xa_air_mk_mod(xa_air_mod_name(M0), xa_air_mod_data(M0), Fns, xa_air_mod_attrs(M0)),
            V0 = xa_air_verify_mod(M0),
            V1 = xa_air_verify_mod(M),
            xa_air_opt_licm_st_fails(
                [
                    xa_air_opt_licm_st_check((not al_null(al_car(V0))), "sroa-fixture-verify"),
                    xa_air_opt_licm_st_check((not al_null(al_car(V1))), "sroa-out-verify"),
                    xa_air_opt_licm_st_check((xa_air_sroa_st_n(M, "sroa_raw", "l.alloc") =:= 0), "sroa-raw-alloc-gone"),
                    xa_air_opt_licm_st_check((xa_air_sroa_st_n(M, "sroa_raw", "l.store") =:= 0), "sroa-raw-stores-gone"),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "sroa_raw", "call.rt") =:= 0),
                        "sroa-raw-slow-path-gone"
                    ),
                    xa_air_opt_licm_st_check((xa_air_sroa_st_n(M, "sroa_raw", "l.load") =:= 0), "sroa-raw-loads-gone"),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_licm_st_find_fn(M, "sroa_noattr") =:= xa_air_opt_licm_st_find_fn(M0, "sroa_noattr")),
                        "sroa-no-attr-untouched"
                    ),
                    xa_air_opt_licm_st_check((xa_air_sroa_st_n(M, "sroa_ret", "l.alloc") =:= 1), "sroa-returned-kept"),
                    xa_air_opt_licm_st_check(
                        case (xa_air_sroa_st_n(M, "sroa_vecp", "l.alloc") =:= 0) of
                            true ->
                                case al_truthy(xa_air_sroa_st_blk_p(M, "sroa_vecp", "yes")) of
                                    true ->
                                        (not al_truthy(xa_air_sroa_st_blk_p(M, "sroa_vecp", "no")));
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        "sroa-raw-struct-is-vec"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "sroa_pair", "h.cons") =:= 0),
                        "sroa-pair-param-replaced"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "sroa_merge", "h.cons") =:= 0),
                        "sroa-merged-pairs-replaced"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "sroa_merge_esc", "h.cons") =:= 2),
                        "sroa-merged-returned-kept"
                    ),
                    xa_air_opt_licm_st_check((xa_air_sroa_st_n(M, "sroa_eq", "h.cons") =:= 1), "sroa-identity-kept"),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "sroa_vec", "h.vec.new") =:= 0),
                        "sroa-tuple-replaced"
                    ),
                    xa_air_opt_licm_st_check((xa_air_sroa_st_n(M, "sroa_case", "h.cons") =:= 1), "sroa-hcase-arg-kept"),
                    xa_air_opt_licm_st_check(
                        case (xa_air_sroa_st_n(M, "sroa_big", "l.alloc") =:= 0) of
                            true ->
                                case (xa_air_sroa_st_n(M, "sroa_big", "l.eq") =:= 1) of
                                    true ->
                                        case al_truthy(xa_air_sroa_st_blk_p(M, "sroa_big", "y")) of
                                            true ->
                                                xa_air_sroa_st_blk_p(M, "sroa_big", "n");
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        "sroa-big-imm-not-folded"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(M, "phi_pt", "l.alloc") =:= 0) andalso
                            (xa_air_sroa_st_n(M, "phi_pt", "call.rt") =:= 0)),
                        "sroa-phi-pt-loop-replaced"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "phi_cons", "h.cons") =:= 0),
                        "sroa-phi-cons-loop-replaced"
                    ),
                    xa_air_opt_licm_st_check((xa_air_sroa_st_n(M, "phi_esc", "h.cons") =:= 2), "sroa-phi-escaping-kept"),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "phi_mixed", "l.alloc") =:= 2),
                        "sroa-phi-mixed-shape-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(M, "phi_ver", "l.alloc") =:= 1) andalso
                            (xa_air_sroa_st_n(M, "phi_ver", "h.is") =:= 2)),
                        "sroa-phi-entry-versioned"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(M, "clo_fc", "h.clo.new") =:= 0) andalso
                            (xa_air_sroa_st_n(M, "clo_fc", "call.rt") =:= 0) andalso
                            (xa_air_sroa_st_n(M, "clo_fc", "h.fx.add") =:= 1)),
                        "sroa-clo-funcall-devirt"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(M, "clo_loop", "h.clo.new") =:= 0) andalso
                            (xa_air_sroa_st_n(M, "clo_loop", "call.clo") =:= 0)),
                        "sroa-clo-loop-devirt"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(M, "clo_tail", "h.clo.new") =:= 0) andalso
                            (xa_air_sroa_st_n(M, "clo_tail", "h.fx.add") =:= 1)),
                        "sroa-clo-tail-devirt"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(M, "clo_hof", "h.clo.new") =:= 0) andalso
                            (xa_air_sroa_st_n(M, "clo_hof", "call") =:= 0)),
                        "sroa-clo-hof-devirt"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "clo_noattr", "h.clo.new") =:= 1),
                        "sroa-clo-no-attr-untouched"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "clo_esc", "h.clo.new") =:= 1),
                        "sroa-clo-returned-kept"
                    ),
                    xa_air_opt_licm_st_check((xa_air_sroa_st_n(M, "clo_st", "h.clo.new") =:= 1), "sroa-clo-stored-kept")
                ],
                lists:reverse(xa_air_sroa_bx_selftest())
            )
    end.

%% Opcode string of an AIR-L instruction.
% local
xa_air_bsw_op(Ins) ->
    O = xa_air_inst_op(Ins),
    case is_list(O) of
        true -> O;
        false -> al_str(O)
    end.

%% Single destination SSA name of an instruction when its type is `want` (or any when `want` is nil), else nil.
% local
xa_air_bsw_dst(Ins, Want) ->
    Ds = xa_air_inst_dsts(Ins),
    case ((is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        ((Want =:= nil orelse Want =:= []) orelse (al_str(xa_air_v_dst_type(al_car(Ds))) =:= Want))) of
        true -> xa_air_v_dst_name(al_car(Ds));
        false -> nil
    end.

%% SSA variable name of operand `o`, or nil.
% local
xa_air_bsw_var(O) ->
    case ((is_list(O) andalso O =/= []) andalso (xa_air_v_op_tag(O) =:= var)) of
        true -> xa_air_v_op_arg1(O);
        false -> nil
    end.

%% Integer immediate value of operand `o` (non-f64), or nil.
% local
xa_air_bsw_imm(O) ->
    case ((is_list(O) andalso O =/= []) andalso
        (xa_air_v_op_tag(O) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(O)) andalso
        (not is_float(xa_air_v_op_arg1(O)))) of
        true -> xa_air_v_op_arg1(O);
        false -> nil
    end.

%% Map `(var . imm)` for commutative `(l.and v k)` / `(l.and k v)` instruction `ins`, else nil.
% local
xa_air_bsw_and_vk(Ins) ->
    case (not (xa_air_bsw_op(Ins) =:= "l.and")) of
        true -> nil;
        false ->
            As = xa_air_inst_args(Ins),
            V0 = case (xa_list_len(As) =:= 2) of
                true -> xa_air_bsw_var(al_nth(0, As));
                false -> nil
            end,
            V1 = case (xa_list_len(As) =:= 2) of
                true -> xa_air_bsw_var(al_nth(1, As));
                false -> nil
            end,
            K0 = case (xa_list_len(As) =:= 2) of
                true -> xa_air_bsw_imm(al_nth(0, As));
                false -> nil
            end,
            K1 = case (xa_list_len(As) =:= 2) of
                true -> xa_air_bsw_imm(al_nth(1, As));
                false -> nil
            end,
            case ((not (V0 =:= nil orelse V0 =:= [])) andalso (not (K1 =:= nil orelse K1 =:= []))) of
                true -> al_cons(V0, K1);
                false -> case ((not (V1 =:= nil orelse V1 =:= [])) andalso (not (K0 =:= nil orelse K0 =:= []))) of
                    true -> al_cons(V1, K0);
                    false -> nil
                end
            end
    end.

%% `(var . k)` for `(l.shl|l.shr|l.sar v k)` matching predicate `sh-ok` (0=shl, 1=shr/sar), else nil.
% local
xa_air_bsw_sh_vk(Ins, Dir) ->
    Op = xa_air_bsw_op(Ins),
    case (not al_truthy(case (Dir =:= 0) of
        true -> (Op =:= "l.shl");
        false -> ((Op =:= "l.shr") orelse (Op =:= "l.sar"))
    end)) of
        true -> nil;
        false ->
            As = xa_air_inst_args(Ins),
            V = case (xa_list_len(As) =:= 2) of
                true -> xa_air_bsw_var(al_nth(0, As));
                false -> nil
            end,
            K = case (xa_list_len(As) =:= 2) of
                true -> xa_air_bsw_imm(al_nth(1, As));
                false -> nil
            end,
            case ((not (V =:= nil orelse V =:= [])) andalso (not (K =:= nil orelse K =:= []))) of
                true -> al_cons(V, K);
                false -> nil
            end
    end.

%% Type string of SSA operand `o`, checking newly emitted `defs` before `valtbl`.
% local
xa_air_bsw_op_ty(O, Defs, Valtbl) ->
    Vn = xa_air_bsw_var(O),
    Di = case (Vn =:= nil orelse Vn =:= []) of
        true -> nil;
        false -> maps:get(Vn, Defs, nil)
    end,
    case (not (Di =:= nil orelse Di =:= [])) of
        true -> al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Di))));
        false -> al_str(xa_air_v_op_type(O, Valtbl))
    end.

%% True when SSA name `vn` is provably bounded unsigned in `[0, lim]` (bits above `lim` are zero).
% local
xa_air_bsw_ubound_p(Vn, Lim, Defs, Valtbl) ->
    Ins = maps:get(Vn, Defs, nil),
    case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false ->
            Op = xa_air_bsw_op(Ins),
            As = xa_air_inst_args(Ins),
            case (Op =:= "l.and") of
                true -> Vk = xa_air_bsw_and_vk(Ins),
                ((not (Vk =:= nil orelse Vk =:= [])) andalso (al_cdr(Vk) >= 0) andalso (al_cdr(Vk) =< Lim));
                false -> case ((Op =:= "l.zext") andalso (xa_list_len(As) =:= 2)) of
                    true -> St = xa_air_bsw_op_ty(al_nth(1, As), Defs, Valtbl),
                    (((St =:= "i8") andalso (Lim >= 255)) orelse
                        ((St =:= "i16") andalso (Lim >= 65535)) orelse
                        ((St =:= "i32") andalso (Lim >= 4294967295)));
                    false -> case ((Op =:= "l.shl") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_bsw_imm(al_nth(1, As)) =:= 3) andalso
                        (not al_null(xa_air_bsw_var(al_nth(0, As))))) of
                        true -> xa_air_bsw_ubound_p(xa_air_bsw_var(al_nth(0, As)), (Lim bsr 3), Defs, Valtbl);
                        false -> nil
                    end
                end
            end
    end.

%% Unwrap `(l.val.bits (l.fix.word (attr tag0 t) w))` to SSA name `w`, else return `vn`.
% local
xa_air_bsw_peel_bits(Vn, Defs) ->
    Di = maps:get(Vn, Defs, nil),
    case ((not (Di =:= nil orelse Di =:= [])) andalso
        (xa_air_bsw_op(Di) =:= "l.val.bits") andalso
        al_pairp(xa_air_inst_args(Di))) of
        true ->
            Fv = xa_air_bsw_var(al_car(xa_air_inst_args(Di))),
            Fi = case (Fv =:= nil orelse Fv =:= []) of
                true -> nil;
                false -> maps:get(Fv, Defs, nil)
            end,
            case ((not (Fi =:= nil orelse Fi =:= [])) andalso
                (xa_air_bsw_op(Fi) =:= "l.fix.word") andalso
                al_truthy(xa_air_opt_tags_has_p(xa_air_inst_attrs(Fi), "tag0")) andalso
                al_pairp(xa_air_inst_args(Fi)) andalso
                (not al_null(xa_air_bsw_var(al_car(xa_air_inst_args(Fi)))))) of
                true -> xa_air_bsw_var(al_car(xa_air_inst_args(Fi)));
                false -> Vn
            end;
        false -> Vn
    end.

%% Classify a shifted+masked byte-extraction leaf `vn` into `(x-var . (kind . lane-bit))` for bswap32/bswap16
%% (kind 32=raw32, 35=tagged32, 16=raw16, 19=tagged16), or nil.
% local
xa_air_bsw_leaf(Vn, Defs, Valtbl) ->
    Ins = maps:get(Vn, Defs, nil),
    case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false ->
            Ak = xa_air_bsw_and_vk(Ins),
            Sl = xa_air_bsw_sh_vk(Ins, 0),
            Sr = xa_air_bsw_sh_vk(Ins, 1),
            case (not (Sl =:= nil orelse Sl =:= [])) of
                true -> D1 = maps:get(al_car(Sl), Defs, nil),
                A1 = case (D1 =:= nil orelse D1 =:= []) of
                    true -> nil;
                    false -> xa_air_bsw_and_vk(D1)
                end,
                K = al_cdr(Sl),
                M = case (A1 =:= nil orelse A1 =:= []) of
                    true -> -1;
                    false -> al_cdr(A1)
                end,
                case (A1 =:= nil orelse A1 =:= []) of
                    true -> nil;
                    false -> case ((K =:= 24) andalso (M =:= 255)) of
                        true -> [al_car(A1) | al_cons(32, 1)];
                        false -> case ((K =:= 8) andalso (M =:= 65280)) of
                            true -> [al_car(A1) | al_cons(32, 2)];
                            false -> case ((K =:= 24) andalso (M =:= 2040)) of
                                true -> [al_car(A1) | al_cons(35, 1)];
                                false -> case ((K =:= 8) andalso (M =:= 522240)) of
                                    true -> [al_car(A1) | al_cons(35, 2)];
                                    false -> case ((K =:= 8) andalso (M =:= 255)) of
                                        true -> [al_car(A1) | al_cons(16, 1)];
                                        false -> case ((K =:= 8) andalso (M =:= 2040)) of
                                            true -> [al_car(A1) | al_cons(19, 1)];
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case (not (Sr =:= nil orelse Sr =:= [])) of
                    true -> D1_1 = maps:get(al_car(Sr), Defs, nil),
                    A1_1 = case (D1_1 =:= nil orelse D1_1 =:= []) of
                        true -> nil;
                        false -> xa_air_bsw_and_vk(D1_1)
                    end,
                    K_1 = al_cdr(Sr),
                    M_1 = case (A1_1 =:= nil orelse A1_1 =:= []) of
                        true -> -1;
                        false -> al_cdr(A1_1)
                    end,
                    case ((not (A1_1 =:= nil orelse A1_1 =:= [])) andalso (K_1 =:= 8) andalso (M_1 =:= 16711680)) of
                        true -> [al_car(A1_1) | al_cons(32, 4)];
                        false -> case ((not (A1_1 =:= nil orelse A1_1 =:= [])) andalso (K_1 =:= 24) andalso (M_1 =:= 4278190080)) of
                            true -> [al_car(A1_1) | al_cons(32, 8)];
                            false -> case ((not (A1_1 =:= nil orelse A1_1 =:= [])) andalso (K_1 =:= 8) andalso (M_1 =:= 133693440)) of
                                true -> [al_car(A1_1) | al_cons(35, 4)];
                                false -> case ((not (A1_1 =:= nil orelse A1_1 =:= [])) andalso (K_1 =:= 24) andalso (M_1 =:= 34225520640)) of
                                    true -> [al_car(A1_1) | al_cons(35, 8)];
                                    false -> case ((not (A1_1 =:= nil orelse A1_1 =:= [])) andalso (K_1 =:= 8) andalso (M_1 =:= 65280)) of
                                        true -> [al_car(A1_1) | al_cons(16, 2)];
                                        false -> case ((not (A1_1 =:= nil orelse A1_1 =:= [])) andalso (K_1 =:= 8) andalso (M_1 =:= 522240)) of
                                            true -> [al_car(A1_1) | al_cons(19, 2)];
                                            false -> case ((K_1 =:= 24) andalso al_truthy(xa_air_bsw_ubound_p(al_car(Sr), 4294967295, Defs, Valtbl))) of
                                                true -> [al_car(Sr) | al_cons(32, 8)];
                                                false -> case ((K_1 =:= 8) andalso al_truthy(xa_air_bsw_ubound_p(al_car(Sr), 65535, Defs, Valtbl))) of
                                                    true -> [al_car(Sr) | al_cons(16, 2)];
                                                    false -> nil
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> case (not (Ak =:= nil orelse Ak =:= [])) of
                        true -> D1_2 = maps:get(al_car(Ak), Defs, nil),
                        S0 = case (D1_2 =:= nil orelse D1_2 =:= []) of
                            true -> nil;
                            false -> xa_air_bsw_sh_vk(D1_2, 0)
                        end,
                        S1 = case (D1_2 =:= nil orelse D1_2 =:= []) of
                            true -> nil;
                            false -> xa_air_bsw_sh_vk(D1_2, 1)
                        end,
                        M_2 = al_cdr(Ak),
                        case ((not (S0 =:= nil orelse S0 =:= [])) andalso (al_cdr(S0) =:= 24) andalso (M_2 =:= 4278190080)) of
                            true -> [al_car(S0) | al_cons(32, 1)];
                            false -> case ((not (S0 =:= nil orelse S0 =:= [])) andalso (al_cdr(S0) =:= 8) andalso (M_2 =:= 16711680)) of
                                true -> [al_car(S0) | al_cons(32, 2)];
                                false -> case ((not (S0 =:= nil orelse S0 =:= [])) andalso (al_cdr(S0) =:= 24) andalso (M_2 =:= 34225520640)) of
                                    true -> [al_car(S0) | al_cons(35, 1)];
                                    false -> case ((not (S0 =:= nil orelse S0 =:= [])) andalso (al_cdr(S0) =:= 8) andalso (M_2 =:= 133693440)) of
                                        true -> [al_car(S0) | al_cons(35, 2)];
                                        false -> case ((not (S0 =:= nil orelse S0 =:= [])) andalso (al_cdr(S0) =:= 8) andalso (M_2 =:= 65280)) of
                                            true -> [al_car(S0) | al_cons(16, 1)];
                                            false -> case ((not (S0 =:= nil orelse S0 =:= [])) andalso (al_cdr(S0) =:= 8) andalso (M_2 =:= 522240)) of
                                                true -> [al_car(S0) | al_cons(19, 1)];
                                                false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso (al_cdr(S1) =:= 8) andalso (M_2 =:= 65280)) of
                                                    true -> [al_car(S1) | al_cons(32, 4)];
                                                    false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso (al_cdr(S1) =:= 24) andalso (M_2 =:= 255)) of
                                                        true -> [al_car(S1) | al_cons(32, 8)];
                                                        false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso (al_cdr(S1) =:= 8) andalso (M_2 =:= 522240)) of
                                                            true -> [al_car(S1) | al_cons(35, 4)];
                                                            false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso (al_cdr(S1) =:= 24) andalso (M_2 =:= 2040)) of
                                                                true -> [al_car(S1) | al_cons(35, 8)];
                                                                false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso (al_cdr(S1) =:= 8) andalso (M_2 =:= 255)) of
                                                                    true -> [al_car(S1) | al_cons(16, 2)];
                                                                    false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso (al_cdr(S1) =:= 8) andalso (M_2 =:= 2040)) of
                                                                        true -> [al_car(S1) | al_cons(19, 2)];
                                                                        false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso
                                                                            (al_cdr(S1) =:= 24) andalso
                                                                            (M_2 =:= -8) andalso
                                                                            al_truthy(xa_air_bsw_ubound_p(al_car(S1), 34359738360, Defs, Valtbl))) of
                                                                            true -> [al_car(S1) | al_cons(35, 8)];
                                                                            false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso
                                                                                (al_cdr(S1) =:= 8) andalso
                                                                                (M_2 =:= -8) andalso
                                                                                al_truthy(xa_air_bsw_ubound_p(al_car(S1), 524280, Defs, Valtbl))) of
                                                                                true -> [al_car(S1) | al_cons(19, 2)];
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

%% Flatten an `l.or`/`l.xor` tree (worklist `wl`) into up to 4 leaf variable names, or nil if deeper/non-var.
% local
% -spec xa_air_bsw_flat(any(), any(), any(), integer()) -> any().
xa_air_bsw_flat(Wl, Defs, Acc, N) ->
    case (N > 4) of
        true -> nil;
        false -> case (Wl =:= nil orelse Wl =:= []) of
            true -> Acc;
            false -> Vn = xa_air_bsw_var(al_car(Wl)),
            Ins = case (Vn =:= nil orelse Vn =:= []) of
                true -> nil;
                false -> maps:get(Vn, Defs, nil)
            end,
            Op = case (Ins =:= nil orelse Ins =:= []) of
                true -> "";
                false -> xa_air_bsw_op(Ins)
            end,
            As = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ins)
            end,
            case (Vn =:= nil orelse Vn =:= []) of
                true -> nil;
                false -> case (((Op =:= "l.or") orelse (Op =:= "l.xor")) andalso (xa_list_len(As) =:= 2)) of
                    true -> xa_air_bsw_flat([al_nth(0, As) | al_cons(al_nth(1, As), al_cdr(Wl))], Defs, Acc, N);
                    false -> xa_air_bsw_flat(al_cdr(Wl), Defs, al_cons(Vn, Acc), al_wrap((N + 1)))
                end
            end
        end
    end.

%% Match flattened leaves `ls` as one complete bswap32 (4 lanes) or bswap16 (2 lanes) over one `x`: `(x . kind)` or nil.
% local
% -spec xa_air_bsw_check_leaves(any(), any(), any(), any(), integer(), integer()) -> any().
xa_air_bsw_check_leaves(Ls, Defs, Valtbl, X, Kd, Mask) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true ->
            case ((((Kd =:= 32) orelse (Kd =:= 35)) andalso (Mask =:= 15)) orelse
                (((Kd =:= 16) orelse (Kd =:= 19)) andalso (Mask =:= 3))) of
                true -> al_cons(X, Kd);
                false -> nil
            end;
        false ->
            Lf = xa_air_bsw_leaf(al_car(Ls), Defs, Valtbl),
            case (Lf =:= nil orelse Lf =:= []) of
                true -> nil;
                false ->
                    Lx = al_car(Lf),
                    Lk = al_car(al_cdr(Lf)),
                    Lb = al_cdr(al_cdr(Lf)),
                    case (((not (X =:= nil orelse X =:= [])) andalso (not (Lx =:= X))) orelse
                        ((Kd > 0) andalso (not (Lk =:= Kd))) orelse
                        (not ((Mask band Lb) =:= 0))) of
                        true -> nil;
                        false -> xa_air_bsw_check_leaves(al_cdr(Ls), Defs, Valtbl, Lx, Lk, (Mask bor Lb))
                    end
            end
    end.

%% Fresh SSA name `bsw_<n>` absent from `valtbl`, returning `(name . next-id)`.
% local
% -spec xa_air_bsw_fresh(integer(), any()) -> any().
xa_air_bsw_fresh(Nid, Valtbl) ->
    Nm = ("bsw_" ++ al_str(Nid)),
    case maps:is_key(Nm, Valtbl) of
        true -> xa_air_bsw_fresh(al_wrap((Nid + 1)), Valtbl);
        false -> al_cons(Nm, al_wrap((Nid + 1)))
    end.

%% Emit the `l.bswap` instruction sequence replacing SWAR root `dst` (`(x . kd)`): `(rev-insts . next-id)`.
% local
% -spec xa_air_bsw_emit(any(), any(), integer(), any(), integer(), any()) -> any().
xa_air_bsw_emit(Dst, X, Kd, Src, Nid, Valtbl) ->
    TagP = ((Kd =:= 35) orelse (Kd =:= 19)),
    Mty = case ((Kd =:= 32) orelse (Kd =:= 35)) of
        true -> "i32";
        false -> "i16"
    end,
    R0 = case al_truthy(TagP) of
        true -> xa_air_bsw_fresh(Nid, Valtbl);
        false -> al_cons(X, Nid)
    end,
    R1 = xa_air_bsw_fresh(al_cdr(R0), Valtbl),
    R2 = xa_air_bsw_fresh(al_cdr(R1), Valtbl),
    R3 = case al_truthy(TagP) of
        true -> xa_air_bsw_fresh(al_cdr(R2), Valtbl);
        false -> al_cons(Dst, al_cdr(R2))
    end,
    ISar = case al_truthy(TagP) of
        true -> [xa_air_mk_inst([[al_car(R0), "i64"]], "l.sar", [[var, X], ['imm-i', 3]], nil, Src, nil)];
        false -> nil
    end,
    ITr = xa_air_mk_inst(
        [[al_car(R1), Mty]],
        "l.trunc",
        [['imm-type', Mty], [var, al_car(R0)]],
        nil,
        Src,
        nil
    ),
    IBs = xa_air_mk_inst([[al_car(R2), Mty]], "l.bswap", [[var, al_car(R1)]], nil, Src, nil),
    IZx = xa_air_mk_inst(
        [[al_car(R3), "i64"]],
        "l.zext",
        [['imm-type', "i64"], [var, al_car(R2)]],
        nil,
        Src,
        nil
    ),
    ISh = case al_truthy(TagP) of
        true -> [xa_air_mk_inst([[Dst, "i64"]], "l.shl", [[var, al_car(R3)], ['imm-i', 3]], nil, Src, nil)];
        false -> nil
    end,
    al_cons((lists:reverse(ISh) ++ [IZx | [IBs | al_cons(ITr, ISar)]]), al_cdr(R3)).

%% Collect single-dst `i64`/`i32`/`i16` instruction definitions across all blocks and detect any `l.or`/`l.xor` candidate.
% local
% -spec xa_air_bsw_scan_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_bsw_scan_blks(Blocks, B, Nb, Defs, HasCand) ->
    case (B >= Nb) of
        true -> al_cons(Defs, HasCand);
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            R = xa_air_bsw_scan_insts(Insts, 0, al_len(Insts), Defs, HasCand),
            xa_air_bsw_scan_blks(Blocks, al_wrap((B + 1)), Nb, al_car(R), al_cdr(R))
    end.

%% Scan one block's instructions for `xa-air-bsw-scan-blks`.
% local
% -spec xa_air_bsw_scan_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_bsw_scan_insts(Insts, I, N, Defs, HasCand) ->
    case (I >= N) of
        true -> al_cons(Defs, HasCand);
        false ->
            Ins = al_at(Insts, I),
            D = xa_air_bsw_dst(Ins, nil),
            Op = xa_air_bsw_op(Ins),
            xa_air_bsw_scan_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case (D =:= nil orelse D =:= []) of
                    true -> Defs;
                    false -> al_put(Defs, D, Ins)
                end,
                case HasCand of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        ((not (D =:= nil orelse D =:= [])) andalso
                            ((Op =:= "l.or") orelse (Op =:= "l.xor") orelse (Op =:= "l.trunc") orelse (Op =:= "l.sar")))
                end
            )
    end.

%% Rewrite SWAR bswap32/bswap16 trees and narrow `(sar (shl (zext x) 3) 3)` / `(trunc (zext x))` round-trips in one block.
% local
% -spec xa_air_bsw_rw_insts(list(), integer(), integer(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_bsw_rw_insts(Insts, I, N, Defs, Valtbl, Nid, Sub, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                Defs,
                Nid,
                Sub,
                Chg
            ];
        false ->
            Ins0 = al_at(Insts, I),
            Ins = case (al_len(Sub) =:= 0) of
                true -> Ins0;
                false -> xa_air_opt_subst_inst(Ins0, Sub)
            end,
            Op = xa_air_bsw_op(Ins),
            As = xa_air_inst_args(Ins),
            D = xa_air_bsw_dst(Ins, nil),
            Dty = case (D =:= nil orelse D =:= []) of
                true -> "";
                false -> al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins))))
            end,
            case ((not (D =:= nil orelse D =:= [])) andalso
                (Dty =:= "i64") andalso
                ((Op =:= "l.or") orelse (Op =:= "l.xor")) andalso
                (xa_list_len(As) =:= 2)) of
                true -> Ls = xa_air_bsw_flat(As, Defs, nil, 0),
                M = case ((Ls =:= nil orelse Ls =:= []) orelse
                    (not ((xa_list_len(Ls) =:= 4) orelse (xa_list_len(Ls) =:= 2)))) of
                    true -> nil;
                    false -> xa_air_bsw_check_leaves(Ls, Defs, Valtbl, nil, 0, 0)
                end,
                case (M =:= nil orelse M =:= []) of
                    true ->
                        xa_air_bsw_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            al_put(Defs, D, Ins),
                            Valtbl,
                            Nid,
                            Sub,
                            al_cons(Ins, Acc),
                            case Chg of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    (not (Ins =:= Ins0))
                            end
                        );
                    false ->
                        Em = xa_air_bsw_emit(D, al_car(M), al_cdr(M), xa_air_inst_src(Ins), Nid, Valtbl),
                        D1 = xa_air_bsw_put_list(al_car(Em), Defs),
                        xa_air_bsw_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            D1,
                            Valtbl,
                            al_cdr(Em),
                            Sub,
                            xa_append_fast(al_car(Em), Acc),
                            true
                        )
                end;
                false -> case ((not (D =:= nil orelse D =:= [])) andalso
                    (Op =:= "l.sar") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_bsw_imm(al_nth(1, As)) =:= 3) andalso
                    (not al_null(xa_air_bsw_var(al_nth(0, As))))) of
                    true -> Di = maps:get(xa_air_bsw_peel_bits(xa_air_bsw_var(al_nth(0, As)), Defs), Defs, nil),
                    Sh = case (Di =:= nil orelse Di =:= []) of
                        true -> nil;
                        false -> xa_air_bsw_sh_vk(Di, 0)
                    end,
                    Zv = case ((not (Sh =:= nil orelse Sh =:= [])) andalso (al_cdr(Sh) =:= 3)) of
                        true -> al_car(Sh);
                        false -> nil
                    end,
                    Zi = case (Zv =:= nil orelse Zv =:= []) of
                        true -> nil;
                        false -> maps:get(Zv, Defs, nil)
                    end,
                    case ((not (Zi =:= nil orelse Zi =:= [])) andalso
                        (xa_air_bsw_op(Zi) =:= "l.zext") andalso
                        al_truthy(xa_air_bsw_ubound_p(Zv, 4294967295, Defs, Valtbl))) of
                        true ->
                            xa_air_bsw_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Defs,
                                Valtbl,
                                Nid,
                                al_put(Sub, D, [var, Zv]),
                                Acc,
                                true
                            );
                        false ->
                            xa_air_bsw_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                al_put(Defs, D, Ins),
                                Valtbl,
                                Nid,
                                Sub,
                                al_cons(Ins, Acc),
                                case Chg of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        (not (Ins =:= Ins0))
                                end
                            )
                    end;
                    false -> case ((not (D =:= nil orelse D =:= [])) andalso
                        (Op =:= "l.trunc") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (not al_null(xa_air_bsw_var(al_nth(1, As))))) of
                        true -> Zi_1 = maps:get(xa_air_bsw_var(al_nth(1, As)), Defs, nil),
                        Zas = case ((not (Zi_1 =:= nil orelse Zi_1 =:= [])) andalso (xa_air_bsw_op(Zi_1) =:= "l.zext")) of
                            true -> xa_air_inst_args(Zi_1);
                            false -> nil
                        end,
                        Xv = case ((is_list(Zas) andalso Zas =/= []) andalso (xa_list_len(Zas) =:= 2)) of
                            true -> xa_air_bsw_var(al_nth(1, Zas));
                            false -> nil
                        end,
                        Xdi = case (Xv =:= nil orelse Xv =:= []) of
                            true -> nil;
                            false -> maps:get(Xv, Defs, nil)
                        end,
                        Xty = case (Xv =:= nil orelse Xv =:= []) of
                            true -> "";
                            false -> case (not (Xdi =:= nil orelse Xdi =:= [])) of
                                true -> al_str(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Xdi))));
                                false -> al_str(xa_air_v_op_type([var, Xv], Valtbl))
                            end
                        end,
                        case ((not (Xv =:= nil orelse Xv =:= [])) andalso (Xty =:= Dty)) of
                            true ->
                                xa_air_bsw_rw_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Defs,
                                    Valtbl,
                                    Nid,
                                    al_put(Sub, D, [var, Xv]),
                                    Acc,
                                    true
                                );
                            false ->
                                xa_air_bsw_rw_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    al_put(Defs, D, Ins),
                                    Valtbl,
                                    Nid,
                                    Sub,
                                    al_cons(Ins, Acc),
                                    case Chg of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            (not (Ins =:= Ins0))
                                    end
                                )
                        end;
                        false -> xa_air_bsw_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            case (D =:= nil orelse D =:= []) of
                                true -> Defs;
                                false -> al_put(Defs, D, Ins)
                            end,
                            Valtbl,
                            Nid,
                            Sub,
                            al_cons(Ins, Acc),
                            case Chg of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    (not (Ins =:= Ins0))
                            end
                        )
                    end
                end
            end
    end.

%% Add instructions in list `xs` into `defs` by their single destination name.
% local
xa_air_bsw_put_list(Xs, Defs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Defs;
        false ->
            D = xa_air_bsw_dst(al_car(Xs), nil),
            xa_air_bsw_put_list(
                al_cdr(Xs),
                case (D =:= nil orelse D =:= []) of
                    true -> Defs;
                    false -> al_put(Defs, D, al_car(Xs))
                end
            )
    end.

%% Rewrite all blocks of `blocks` in order for `xa-air-opt-l-bswap-fn`.
% local
% -spec xa_air_bsw_rw_blks(list(), integer(), integer(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_bsw_rw_blks(Blocks, B, Nb, Defs, Valtbl, Nid, Sub, Acc, Chg) ->
    case (B >= Nb) of
        true -> [lists:reverse(Acc), Sub, Chg];
        false ->
            Blk = al_at(Blocks, B),
            R = xa_air_bsw_rw_insts(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                Defs,
                Valtbl,
                Nid,
                Sub,
                nil,
                nil
            ),
            Ni = al_nth(0, R),
            Tm0 = xa_air_blk_term(Blk),
            Tm = case ((Tm0 =:= nil orelse Tm0 =:= []) orelse (al_len(al_nth(3, R)) =:= 0)) of
                true -> Tm0;
                false -> xa_air_opt_subst_term(Tm0, al_nth(3, R))
            end,
            Bchg = case al_nth(4, R) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not (Tm =:= Tm0))
            end,
            Nbk = case al_truthy(Bchg) of
                true ->
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        Ni,
                        Tm,
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_bsw_rw_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_nth(1, R),
                Valtbl,
                al_nth(2, R),
                al_nth(3, R),
                al_cons(Nbk, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bchg end
            )
    end.

%% Recognize tagged/untagged SWAR bswap32 and bswap16 byte-reversal trees into `l.bswap` and fold narrow round-trips.
xa_air_opt_l_bswap_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case (Nb =:= 0) of
        true -> Fn;
        false ->
            Sc = xa_air_bsw_scan_blks(Blocks, 0, Nb, #{}, nil),
            case (not al_truthy(al_cdr(Sc))) of
                true -> Fn;
                false ->
                    Valtbl = xa_air_fn_valtbl(Fn),
                    R = xa_air_bsw_rw_blks(Blocks, 0, Nb, al_car(Sc), Valtbl, 0, #{}, nil, nil),
                    case (not al_truthy(al_nth(2, R))) of
                        true -> Fn;
                        false ->
                            Bv0 = xa_air_list_to_vec(al_nth(0, R)),
                            Bv = case (al_len(al_nth(1, R)) =:= 0) of
                                true -> Bv0;
                                false -> xa_air_opt_apply_subst_blks(Bv0, 0, Nb, al_nth(1, R), nil)
                            end,
                            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, Bv))
                    end
            end
    end.

%% Keep GC-/call-invariant dom-prop `ptr-m` keys across calls and merges (incl. immutable length & `ult` facts).
xa_air_opt_dp_keep_ptr_inv2(PtrM) ->
    al_map_fold(fun(Out, K, V) -> case (is_list(K) andalso
        (((al_len(K) >= 5) andalso
                (al_truthy(string_eq_at(K, 0, "s104:")) orelse
                    al_truthy(string_eq_at(K, 0, "shl3:")) orelse
                    al_truthy(string_eq_at(K, 0, "ub8v:")))) orelse
            ((al_len(K) >= 4) andalso
                (al_truthy(string_eq_at(K, 0, "ref:")) orelse
                    al_truthy(string_eq_at(K, 0, "ls3:")) orelse
                    al_truthy(string_eq_at(K, 0, "lb8:")) orelse
                    al_truthy(string_eq_at(K, 0, "lbv:")) orelse
                    al_truthy(string_eq_at(K, 0, "ubv:")))) orelse
            ((al_len(K) >= 3) andalso
                (al_truthy(string_eq_at(K, 0, "lv:")) orelse
                    al_truthy(string_eq_at(K, 0, "lb:")) orelse
                    al_truthy(string_eq_at(K, 0, "ul:")) orelse
                    al_truthy(string_eq_at(K, 0, "um:")) orelse
                    al_truthy(string_eq_at(K, 0, "ak:")))))) of
        true -> al_put(Out, K, V);
        false -> Out
    end end, #{}, PtrM).

%% Track immutable string/packed-vec length (`lv:`/`ls3:`/`lb:`/`lb8:`/`lbv:`), derived bounds (`ubv:`/`ub8v:`), and `ak:`.
xa_air_opt_dp_track_rel(D0, Dty, Op, Args, Valtbl, PtrM) ->
    case ((Dty =:= "val") andalso
        (Op =:= "l.fix.word") andalso
        (is_list(Args) andalso Args =/= []) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= var)) of
        true -> H = maps:get(("lb8:" ++ xa_air_v_op_arg1(al_car(Args))), PtrM, nil),
        case (H =:= nil orelse H =:= []) of
            true -> PtrM;
            false -> al_put(PtrM, ("lbv:" ++ D0), H)
        end;
        false -> case (not (Dty =:= "i64")) of
            true -> PtrM;
            false -> case ((Op =:= "l.load") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                al_pairp(al_cdr(al_cdr(Args))) andalso
                (xa_air_v_op_tag(al_car(al_cdr(Args))) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, Args)) =:= 'imm-i')) of
                true -> V = xa_air_v_op_arg1(al_car(al_cdr(Args))),
                Rv = xa_air_opt_dp_ref_get(V, PtrM),
                Off = xa_air_v_op_arg1(al_nth(2, Args)),
                case (al_truthy(xa_air_opt_licm_vec_len_args_p(Args, Valtbl)) orelse
                    ((Off =:= 3) andalso
                        (maps:is_key(("s104:" ++ V), PtrM) orelse maps:is_key(("s104:" ++ Rv), PtrM)))) of
                    true -> al_put(al_put(PtrM, ("lv:" ++ D0), Rv), ("lb:" ++ D0), al_cons(Rv, 0));
                    false -> PtrM
                end;
                false -> case ((Op =:= "l.val.bits") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                    true -> H_1 = maps:get(("lbv:" ++ xa_air_v_op_arg1(al_car(Args))), PtrM, nil),
                    case (H_1 =:= nil orelse H_1 =:= []) of
                        true -> PtrM;
                        false -> al_put(PtrM, ("lb8:" ++ D0), H_1)
                    end;
                    false -> case ((Op =:= "l.shl") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                        (al_car(al_cdr(Args)) =:= ['imm-i', 3])) of
                        true -> Rv_1 = maps:get(("lv:" ++ xa_air_v_op_arg1(al_car(Args))), PtrM, nil),
                        case (Rv_1 =:= nil orelse Rv_1 =:= []) of
                            true -> PtrM;
                            false -> al_put(al_put(PtrM, ("ls3:" ++ D0), Rv_1), ("lb8:" ++ D0), al_cons(Rv_1, 0))
                        end;
                        false -> case ((Op =:= "l.sar") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_pairp(al_cdr(Args)) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                            (al_car(al_cdr(Args)) =:= ['imm-i', 3])) of
                            true -> U = maps:get(("ub8v:" ++ xa_air_v_op_arg1(al_car(Args))), PtrM, nil),
                            case (U =:= nil orelse U =:= []) of
                                true -> PtrM;
                                false -> al_put(PtrM, ("ubv:" ++ D0), U)
                            end;
                            false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args))) of
                                true -> A0 = al_car(Args),
                                A1 = al_car(al_cdr(Args)),
                                SubP = (Op =:= "l.sub"),
                                V0 = case ((xa_air_v_op_tag(A0) =:= var) andalso (xa_air_v_op_tag(A1) =:= 'imm-i')) of
                                    true -> al_cons(xa_air_v_op_arg1(A0), xa_air_v_op_arg1(A1));
                                    false -> case ((not al_truthy(SubP)) andalso
                                        (xa_air_v_op_tag(A1) =:= var) andalso
                                        (xa_air_v_op_tag(A0) =:= 'imm-i')) of
                                        true -> al_cons(xa_air_v_op_arg1(A1), xa_air_v_op_arg1(A0));
                                        false -> nil
                                    end
                                end,
                                case ((V0 =:= nil orelse V0 =:= []) orelse
                                    (not al_truthy(xa_air_opt_kb_word_p(al_cdr(V0)))) orelse
                                    (al_cdr(V0) == -9223372036854775808)) of
                                    true -> PtrM;
                                    false ->
                                        Bn = al_car(V0),
                                        D = case al_truthy(SubP) of
                                            true -> (0 - al_cdr(V0));
                                            false -> al_cdr(V0)
                                        end,
                                        P1 = case ((D >= 1) andalso (D =< 64)) of
                                            true -> al_put(PtrM, ("ak:" ++ D0), al_cons(Bn, D));
                                            false -> PtrM
                                        end,
                                        Lv = maps:get(("lv:" ++ Bn), PtrM, nil),
                                        Ls3 = maps:get(("ls3:" ++ Bn), PtrM, nil),
                                        Ub = maps:get(("ubv:" ++ Bn), PtrM, nil),
                                        P2 = case ((not (Lv =:= nil orelse Lv =:= [])) andalso (D >= -64) andalso (D =< 0)) of
                                            true -> al_put(P1, ("lb:" ++ D0), al_cons(Lv, (0 - D)));
                                            false -> P1
                                        end,
                                        P3 = case ((not (Ls3 =:= nil orelse Ls3 =:= [])) andalso
                                            (D >= -512) andalso
                                            (D =< 0) andalso
                                            (al_mod(D, 8) == 0)) of
                                            true -> al_put(P2, ("lb8:" ++ D0), al_cons(Ls3, al_div((0 - D), 8)));
                                            false -> P2
                                        end,
                                        case ((not (Ub =:= nil orelse Ub =:= [])) andalso (D >= 1) andalso (D < al_cdr(Ub))) of
                                            true -> al_put(P3, ("ubv:" ++ D0), al_cons(al_car(Ub), (al_cdr(Ub) - D)));
                                            false -> P3
                                        end
                                end;
                                false -> PtrM
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `(l.ult a0 a1)` is mathematically guaranteed by dominating `ul:`/`um:` or derived-bound `ubv:` in `ptr-m`.
xa_air_opt_dp_eval_rel_ult(A0, A1, PtrM) ->
    case (al_len(PtrM) > 0) of
        true ->
            case (xa_air_v_op_tag(A0) =:= var) of
                true ->
                    case (xa_air_v_op_tag(A1) =:= var) of
                        true ->
                            begin
                                Ia = xa_air_v_op_arg1(A0),
                                Lb = xa_air_v_op_arg1(A1),
                                case maps:is_key(("ul:" ++ (Ia ++ (":" ++ Lb))), PtrM) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case begin
                                            Lv = maps:get(("lv:" ++ Lb), PtrM, nil),
                                            Ub = maps:get(("ubv:" ++ Ia), PtrM, nil),
                                            ((not (Lv =:= nil orelse Lv =:= [])) andalso
                                                (not (Ub =:= nil orelse Ub =:= [])) andalso
                                                (Lv =:= al_car(Ub)) andalso
                                                (al_cdr(Ub) >= 1))
                                        end of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                begin
                                                    Ak = maps:get(("ak:" ++ Ia), PtrM, nil),
                                                    case (not (Ak =:= nil orelse Ak =:= [])) of
                                                        true ->
                                                            begin
                                                                Mk = maps:get(("um:" ++ (al_car(Ak) ++ (":" ++ Lb))), PtrM, nil),
                                                                (is_number(Mk) andalso (al_cdr(Ak) =< Mk))
                                                            end;
                                                        false -> nil
                                                    end
                                                end
                                        end
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `blocks` contains a `call.rt` to `rt_fbip_*_vec_set` (skip unboxing before PTW rewrites vector sets).
% local
% -spec xa_air_uiv2_has_fbip_vec_p(list(), integer(), integer()) -> any().
xa_air_uiv2_has_fbip_vec_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, B)),
            case al_truthy(xa_air_cs_has_fbip_p(Iv, 0, al_len(Iv))) of
                true -> true;
                false -> xa_air_uiv2_has_fbip_vec_p(Blocks, al_wrap((B + 1)), Nb)
            end
    end.

%% Collect all incoming `(pred-bid . arg-op)` edges targeting `(hname, pos)` across `blocks`.
% -spec xa_air_uiv2_edges(list(), integer(), integer(), any(), integer(), any()) -> any().
xa_air_uiv2_edges(Blocks, B, Nb, Hname, Pos, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            xa_air_uiv2_edges(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Hname,
                Pos,
                xa_air_uiv2_edges_ops(Tas, B, Hname, Pos, Acc)
            )
    end.

%% Appends `(b . arg)` entries from terminator operands `ops` targeting `(hname, pos)`.
% local
% -spec xa_air_uiv2_edges_ops(any(), integer(), any(), integer(), any()) -> any().
xa_air_uiv2_edges_ops(Ops, B, Hname, Pos, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Op)) =:= Hname)) of
                true -> Ea = xa_air_v_op_arg2(Op),
                xa_air_uiv2_edges_ops(
                    al_cdr(Ops),
                    B,
                    Hname,
                    Pos,
                    case (Pos < xa_list_len(Ea)) of
                        true -> al_cons(al_cons(B, al_nth(Pos, Ea)), Acc);
                        false -> Acc
                    end
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_uiv2_edges_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), B, Hname, Pos, Acc);
                    false -> xa_air_uiv2_edges_ops(al_cdr(Ops), B, Hname, Pos, Acc)
                end
            end
    end.

%% True when `vbits` (result of `l.val.bits p`) feeds `l.sar 3`, `l.add`/`l.sub`, or signed/eq comparison in `bks`.
% local
% -spec xa_air_uiv2_vbits_pays_p(any(), any(), list()) -> any().
xa_air_uiv2_vbits_pays_p(Vbits, Bks, Blocks) ->
    case (Bks =:= nil orelse Bks =:= []) of
        true -> nil;
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, al_car(Bks))),
            case al_truthy(xa_air_uiv2_vbits_pays_is(Iv, 0, al_len(Iv), Vbits)) of
                true -> true;
                false -> xa_air_uiv2_vbits_pays_p(Vbits, al_cdr(Bks), Blocks)
            end
    end.

%% Checks whether `vbits` feeds an untaggable shift, add/sub, or comparison inside instruction vector `iv`.
% local
% -spec xa_air_uiv2_vbits_pays_is(list(), integer(), integer(), any()) -> any().
xa_air_uiv2_vbits_pays_is(Iv, I, N, Vbits) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Hit = ((is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                (((Op =:= "l.sar") andalso
                        (al_nth(0, As) =:= [var, Vbits]) andalso
                        (al_nth(1, As) =:= ['imm-i', 3])) orelse
                    (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                        ((al_nth(0, As) =:= [var, Vbits]) orelse (al_nth(1, As) =:= [var, Vbits]))) orelse
                    (((Op =:= "l.eq") orelse
                            (Op =:= "l.ne") orelse
                            (Op =:= "l.lt") orelse
                            (Op =:= "l.le") orelse
                            (Op =:= "l.gt") orelse
                            (Op =:= "l.ge")) andalso
                        ((al_nth(0, As) =:= [var, Vbits]) orelse (al_nth(1, As) =:= [var, Vbits]))))),
            case al_truthy(Hit) of
                true -> true;
                false -> xa_air_uiv2_vbits_pays_is(Iv, al_wrap((I + 1)), N, Vbits)
            end
    end.

%% Check `p`'s uses across `blocks`: rejects hot-loop non-`l.val.bits` uses (except edges to `cand-pos-m` of `hname`).
%% Returns `(has-any-vbits . has-val-use-anywhere)` or nil.
% local
% -spec xa_air_uiv2_chk_uses(any(), integer(), any(), integer(), any(), list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_uiv2_chk_uses(P, Hbid, Hname, Pos, BodySet, Blocks, B, Nb, CandPosM, HasVb, AnyVal) ->
    case (B >= Nb) of
        true -> al_cons(HasVb, AnyVal);
        false ->
            Blk = al_at(Blocks, B),
            InLp = maps:is_key(B, BodySet),
            ColdP = case xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "pwf-cold")
            end,
            Iv = xa_air_blk_insts(Blk),
            Ir = xa_air_uiv2_chk_is(Iv, 0, al_len(Iv), P, InLp, ColdP, HasVb, AnyVal),
            case (Ir =:= nil orelse Ir =:= []) of
                true -> nil;
                false ->
                    Tm = xa_air_blk_term(Blk),
                    Tas = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    Tr = xa_air_uiv2_chk_tm(Tas, P, Hname, Pos, InLp, ColdP, CandPosM, al_cdr(Ir)),
                    case (Tr =:= nil orelse Tr =:= []) of
                        true -> nil;
                        false ->
                            xa_air_uiv2_chk_uses(
                                P,
                                Hbid,
                                Hname,
                                Pos,
                                BodySet,
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                CandPosM,
                                al_car(Ir),
                                al_cdr(Tr)
                            )
                    end
            end
    end.

%% Validates uses of `p` inside one block's instructions, rejecting hot-loop non-`l.val.bits` and pinned uses.
% local
% -spec xa_air_uiv2_chk_is(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_uiv2_chk_is(Iv, I, N, P, InLp, ColdP, HasVb, AnyVal) ->
    case (I >= N) of
        true -> al_cons(HasVb, AnyVal);
        false ->
            Ins = al_at(Iv, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case (not al_truthy(xa_air_uiv2_ops_has_p(As, P))) of
                true -> xa_air_uiv2_chk_is(Iv, al_wrap((I + 1)), N, P, InLp, ColdP, HasVb, AnyVal);
                false -> case al_truthy(xa_air_r1_pinned_inst_p(Ins)) of
                    true -> nil;
                    false -> case ((Op =:= "l.val.bits") andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_null(al_cdr(As)) andalso
                        (al_car(As) =:= [var, P])) of
                        true -> xa_air_uiv2_chk_is(Iv, al_wrap((I + 1)), N, P, InLp, ColdP, true, AnyVal);
                        false -> case (al_truthy(InLp) andalso (not al_truthy(ColdP))) of
                            true -> nil;
                            false -> xa_air_uiv2_chk_is(Iv, al_wrap((I + 1)), N, P, InLp, ColdP, HasVb, true)
                        end
                    end
                end
            end
    end.

%% Validates uses of `p` inside one block's terminator, allowing self/partner header edges and exit uses.
% local
% -spec xa_air_uiv2_chk_tm(any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_uiv2_chk_tm(Ops, P, Hname, Pos, InLp, ColdP, CandPosM, AnyVal) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(true, AnyVal);
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Op)) =:= Hname)) of
                true -> Er = xa_air_uiv2_chk_bref(xa_air_v_op_arg2(Op), 0, P, Pos, InLp, ColdP, CandPosM, AnyVal),
                case (Er =:= nil orelse Er =:= []) of
                    true -> nil;
                    false -> xa_air_uiv2_chk_tm(al_cdr(Ops), P, Hname, Pos, InLp, ColdP, CandPosM, al_cdr(Er))
                end;
                false -> case (Tg =:= 'blk-ref') of
                    true -> case al_truthy(xa_air_uiv2_ops_has_p(xa_air_v_op_arg2(Op), P)) of
                        true ->
                            case (al_truthy(InLp) andalso (not al_truthy(ColdP))) of
                                true -> nil;
                                false -> xa_air_uiv2_chk_tm(al_cdr(Ops), P, Hname, Pos, InLp, ColdP, CandPosM, true)
                            end;
                        false -> xa_air_uiv2_chk_tm(al_cdr(Ops), P, Hname, Pos, InLp, ColdP, CandPosM, AnyVal)
                    end;
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_uiv2_chk_tm(
                            al_cons(al_nth(2, Op), al_cdr(Ops)),
                            P,
                            Hname,
                            Pos,
                            InLp,
                            ColdP,
                            CandPosM,
                            AnyVal
                        );
                        false -> case ((Tg =:= var) andalso (xa_air_v_op_arg1(Op) =:= P)) of
                            true -> case (al_truthy(InLp) andalso (not al_truthy(ColdP))) of
                                true -> nil;
                                false -> xa_air_uiv2_chk_tm(al_cdr(Ops), P, Hname, Pos, InLp, ColdP, CandPosM, true)
                            end;
                            false -> xa_air_uiv2_chk_tm(al_cdr(Ops), P, Hname, Pos, InLp, ColdP, CandPosM, AnyVal)
                        end
                    end
                end
            end
    end.

%% Checks header-edge argument list `ea` for direct uses of `p` targeting non-candidate slots.
% local
% -spec xa_air_uiv2_chk_bref(any(), integer(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_uiv2_chk_bref(Ea, J, P, Pos, InLp, ColdP, CandPosM, AnyVal) ->
    case (Ea =:= nil orelse Ea =:= []) of
        true -> al_cons(true, AnyVal);
        false ->
            A = al_car(Ea),
            case (not ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= P))) of
                true -> xa_air_uiv2_chk_bref(al_cdr(Ea), al_wrap((J + 1)), P, Pos, InLp, ColdP, CandPosM, AnyVal);
                false -> case ((J =:= Pos) orelse maps:is_key(J, CandPosM)) of
                    true -> xa_air_uiv2_chk_bref(al_cdr(Ea), al_wrap((J + 1)), P, Pos, InLp, ColdP, CandPosM, AnyVal);
                    false -> case (al_truthy(InLp) andalso (not al_truthy(ColdP))) of
                        true -> nil;
                        false -> xa_air_uiv2_chk_bref(al_cdr(Ea), al_wrap((J + 1)), P, Pos, InLp, ColdP, CandPosM, true)
                    end
                end
            end
    end.

%% Tail-recursively returns true when operand list `ops` references SSA variable `v`.
% local
xa_air_uiv2_ops_has_p(Ops, V) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso (xa_air_v_op_arg1(al_car(Ops)) =:= V)) of
            true -> true;
            false -> case (xa_air_v_op_tag(al_car(Ops)) =:= 'blk-ref') of
                true -> xa_air_uiv2_ops_has_p(xa_append_fast(xa_air_v_op_arg2(al_car(Ops)), al_cdr(Ops)), V);
                false -> case (xa_air_v_op_tag(al_car(Ops)) =:= 'sw-arm') of
                    true -> xa_air_uiv2_ops_has_p(al_cons(al_nth(2, al_car(Ops)), al_cdr(Ops)), V);
                    false -> xa_air_uiv2_ops_has_p(al_cdr(Ops), V)
                end
            end
        end
    end.

%% Extracts `(src-bid . arg[pos])` pairs from precomputed `xa-air-sroa-inc-src` edge list in O(deg_in).
% -spec xa_air_sroa_inc_pos(any(), integer(), any()) -> any().
xa_air_sroa_inc_pos(Es, Pos, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            E = al_car(Es),
            xa_air_sroa_inc_pos(
                al_cdr(Es),
                Pos,
                case (Pos < xa_list_len(al_cdr(E))) of
                    true -> al_cons(al_cons(al_car(E), al_nth(Pos, al_cdr(E))), Acc);
                    false -> Acc
                end
            )
    end.

%% Select all profitable `val (fix)` params of header `hbid` (recording proven `fit60` range flag in element 3).
% local
% -spec xa_air_uiv2_pick_params(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_uiv2_pick_params(Ps, J, Hbid, Hname, BodySet, AllKs, Blocks, Nb, Valtbl, Frefs, CandM, IncM, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Pfs = xa_air_v_param_facts(P),
            Ok0 = case (al_str(xa_air_v_param_type(P)) =:= "val") of
                true ->
                    case al_truthy(xa_air_v_has_fact_p(Pfs, "fix")) of
                        true ->
                            ((not maps:is_key(Pn, Frefs)) andalso
                                (not maps:is_key(("uiv2_" ++ Pn), Valtbl)) andalso
                                (not maps:is_key(("uiv2s_" ++ Pn), Valtbl)));
                        false -> nil
                    end;
                false -> nil
            end,
            Eds = case al_truthy(Ok0) of
                true -> xa_air_sroa_inc_pos(maps:get(Hname, IncM, nil), J, nil);
                false -> nil
            end,
            Ok1 = case al_truthy(Ok0) of
                true ->
                    case (is_list(Eds) andalso Eds =/= []) of
                        true ->
                            case al_pairp(al_cdr(Eds)) of true -> xa_air_uiv2_eds_vars_p(Eds); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end,
            Ur = case al_truthy(Ok1) of
                true -> xa_air_uiv2_chk_uses(Pn, Hbid, Hname, J, BodySet, Blocks, 0, Nb, CandM, nil, nil);
                false -> nil
            end,
            VbNm = case ((is_list(Ur) andalso Ur =/= []) andalso al_truthy(al_car(Ur))) of
                true -> xa_air_uiv2_find_vbits_body(AllKs, Blocks, Pn);
                false -> nil
            end,
            Pays = case (not (VbNm =:= nil orelse VbNm =:= [])) of
                true ->
                    xa_air_uiv2_vbits_pays_p(VbNm, AllKs, Blocks);
                false -> nil
            end,
            Rg = case al_truthy(Pays) of
                true -> xa_air_opt_kb_param_rng(Pfs);
                false -> nil
            end,
            F60 = ((is_list(Rg) andalso Rg =/= []) andalso
                (al_car(Rg) >= -288230376151711744) andalso
                (al_cdr(Rg) =< 288230376151711743)),
            xa_air_uiv2_pick_params(
                al_cdr(Ps),
                al_wrap((J + 1)),
                Hbid,
                Hname,
                BodySet,
                AllKs,
                Blocks,
                Nb,
                Valtbl,
                Frefs,
                CandM,
                IncM,
                case al_truthy(Pays) of
                    true -> al_cons([J, Pn, al_cdr(Ur), F60], Acc);
                    false -> Acc
                end
            )
    end.

%% Returns true when every incoming edge argument in `eds` is a `'var` operand.
% local
xa_air_uiv2_eds_vars_p(Eds) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> true;
        false -> case (not (xa_air_v_op_tag(al_cdr(al_car(Eds))) =:= var)) of
            true -> nil;
            false -> xa_air_uiv2_eds_vars_p(al_cdr(Eds))
        end
    end.

%% Finds the first `(l.val.bits p)` destination name across blocks `bks`.
% local
% -spec xa_air_uiv2_find_vbits_body(any(), list(), any()) -> any().
xa_air_uiv2_find_vbits_body(Bks, Blocks, P) ->
    case (Bks =:= nil orelse Bks =:= []) of
        true -> nil;
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, al_car(Bks))),
            R = xa_air_uiv_find_vbits(Iv, 0, al_len(Iv), P),
            case (not (R =:= nil orelse R =:= [])) of
                true -> R;
                false -> xa_air_uiv2_find_vbits_body(al_cdr(Bks), Blocks, P)
            end
    end.

%% Collects parameter slot indices of eligible `val (fix)` header params not referenced in facts.
% local
% -spec xa_air_uiv2_cand_pos(any(), integer(), any(), any(), any()) -> any().
xa_air_uiv2_cand_pos(Ps, J, Frefs, Valtbl, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Ok = case (al_str(xa_air_v_param_type(P)) =:= "val") of
                true ->
                    case al_truthy(xa_air_v_has_fact_p(xa_air_v_param_facts(P), "fix")) of
                        true ->
                            ((not maps:is_key(Pn, Frefs)) andalso
                                (not maps:is_key(("uiv2_" ++ Pn), Valtbl)) andalso
                                (not maps:is_key(("uiv2s_" ++ Pn), Valtbl)));
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_uiv2_cand_pos(
                al_cdr(Ps),
                al_wrap((J + 1)),
                Frefs,
                Valtbl,
                case al_truthy(Ok) of
                    true -> al_put(M, J, true);
                    false -> M
                end
            )
    end.

%% Rewrites all incoming edges targeting `hname` to pass untagged `i64` values and records edge pre-insts.
% local
% -spec xa_air_uiv2_rw_edges(list(), integer(), integer(), any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_uiv2_rw_edges(Blocks, B, Nb, Hname, SelPos, SelNm, Valtbl, Idom, Tid, AddM, TmM) ->
    case (B >= Nb) of
        true -> [AddM, TmM, Tid];
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            case (Tm =:= nil orelse Tm =:= []) of
                true ->
                    xa_air_uiv2_rw_edges(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Hname,
                        SelPos,
                        SelNm,
                        Valtbl,
                        Idom,
                        Tid,
                        AddM,
                        TmM
                    );
                false ->
                    R = xa_air_uiv2_rw_tops(
                        xa_air_term_args(Tm),
                        B,
                        Hname,
                        SelPos,
                        SelNm,
                        Valtbl,
                        Blocks,
                        Idom,
                        Tid,
                        nil,
                        nil,
                        nil
                    ),
                    xa_air_uiv2_rw_edges(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Hname,
                        SelPos,
                        SelNm,
                        Valtbl,
                        Idom,
                        al_nth(2, R),
                        case al_null(al_nth(1, R)) of
                            true -> AddM;
                            false -> al_put(AddM, B, lists:reverse(al_nth(1, R)))
                        end,
                        case al_truthy(al_nth(3, R)) of
                            true -> al_put(TmM, B, xa_air_mk_term(xa_air_term_op(Tm), al_nth(0, R), xa_air_term_src(Tm), xa_air_term_attrs(Tm)));
                            false -> TmM
                        end
                    )
            end
    end.

%% Rewrites one `blk-ref` targeting `hname`, emitting edge untag instructions into `adds`.
% local
% -spec xa_air_uiv2_rw_bref(any(), integer(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_uiv2_rw_bref(Op, B, Hname, SelPos, SelNm, Valtbl, Blocks, Idom, Tid, Adds) ->
    case ((xa_air_v_op_tag(Op) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Op)) =:= Hname)) of
        true ->
            R = xa_air_uiv2_rw_ea(xa_air_v_op_arg2(Op), 0, B, SelPos, SelNm, Valtbl, Blocks, Idom, Tid, nil, Adds),
            [['blk-ref', xa_air_v_op_arg1(Op), al_nth(0, R)], al_nth(1, R), al_nth(2, R), true];
        false -> [Op, Adds, Tid, nil]
    end.

%% Rewrites all `blk-ref` and `sw-arm` terminator operands targeting `hname` for block `b`.
% local
% -spec xa_air_uiv2_rw_tops(any(), integer(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_uiv2_rw_tops(Ops, B, Hname, SelPos, SelNm, Valtbl, Blocks, Idom, Tid, Acc, Adds, Chg) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> [lists:reverse(Acc), Adds, Tid, Chg];
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= 'blk-ref') of
                true -> R = xa_air_uiv2_rw_bref(Op, B, Hname, SelPos, SelNm, Valtbl, Blocks, Idom, Tid, Adds),
                xa_air_uiv2_rw_tops(
                    al_cdr(Ops),
                    B,
                    Hname,
                    SelPos,
                    SelNm,
                    Valtbl,
                    Blocks,
                    Idom,
                    al_nth(2, R),
                    al_cons(al_nth(0, R), Acc),
                    al_nth(1, R),
                    case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(3, R) end
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> R_1 = xa_air_uiv2_rw_bref(al_nth(2, Op), B, Hname, SelPos, SelNm, Valtbl, Blocks, Idom, Tid, Adds),
                    xa_air_uiv2_rw_tops(
                        al_cdr(Ops),
                        B,
                        Hname,
                        SelPos,
                        SelNm,
                        Valtbl,
                        Blocks,
                        Idom,
                        al_nth(2, R_1),
                        al_cons(['sw-arm', al_nth(1, Op), al_nth(0, R_1)], Acc),
                        al_nth(1, R_1),
                        case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> al_nth(3, R_1) end
                    );
                    false -> xa_air_uiv2_rw_tops(
                        al_cdr(Ops),
                        B,
                        Hname,
                        SelPos,
                        SelNm,
                        Valtbl,
                        Blocks,
                        Idom,
                        Tid,
                        al_cons(Op, Acc),
                        Adds,
                        Chg
                    )
                end
            end
    end.

%% Rewrites one edge's argument list, bypassing `(l.fix.word w)` when dominating `b` or reusing existing `l.sar 3`.
% local
% -spec xa_air_uiv2_rw_ea(any(), integer(), integer(), any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_uiv2_rw_ea(Ea, J, B, SelPos, SelNm, Valtbl, Blocks, Idom, Tid, Acc, Adds) ->
    case (Ea =:= nil orelse Ea =:= []) of
        true -> [lists:reverse(Acc), Adds, Tid];
        false ->
            A = al_car(Ea),
            Sp = maps:get(J, SelPos, nil),
            case (Sp =:= nil orelse Sp =:= []) of
                true ->
                    xa_air_uiv2_rw_ea(
                        al_cdr(Ea),
                        al_wrap((J + 1)),
                        B,
                        SelPos,
                        SelNm,
                        Valtbl,
                        Blocks,
                        Idom,
                        Tid,
                        al_cons(A, Acc),
                        Adds
                    );
                false ->
                    Av = xa_air_v_op_arg1(A),
                    HitU = maps:get(Av, SelNm, nil),
                    case (not (HitU =:= nil orelse HitU =:= [])) of
                        true ->
                            xa_air_uiv2_rw_ea(
                                al_cdr(Ea),
                                al_wrap((J + 1)),
                                B,
                                SelPos,
                                SelNm,
                                Valtbl,
                                Blocks,
                                Idom,
                                Tid,
                                al_cons([var, HitU], Acc),
                                Adds
                            );
                        false ->
                            Iv = xa_air_blk_insts(al_at(Blocks, B)),
                            Ni = al_len(Iv),
                            Fw = xa_air_uiv2_fixword_src(Av, B, Valtbl, Blocks, Idom),
                            Vb = case (Fw =:= nil orelse Fw =:= []) of
                                true ->
                                    case (xa_air_v_op_tag(A) =:= var) of
                                        true -> xa_air_uiv_find_vbits(Iv, 0, Ni, Av);
                                        false -> nil
                                    end;
                                false -> Fw
                            end,
                            Hs = case (Vb =:= nil orelse Vb =:= []) of
                                true -> nil;
                                false -> xa_air_uiv2_find_sar3(Iv, 0, Ni, Vb)
                            end,
                            case (not (Hs =:= nil orelse Hs =:= [])) of
                                true -> xa_air_uiv2_rw_ea(
                                    al_cdr(Ea),
                                    al_wrap((J + 1)),
                                    B,
                                    SelPos,
                                    SelNm,
                                    Valtbl,
                                    Blocks,
                                    Idom,
                                    Tid,
                                    al_cons([var, Hs], Acc),
                                    Adds
                                );
                                false -> case (not (Vb =:= nil orelse Vb =:= [])) of
                                    true -> Fr = xa_air_opt_fresh_var("uiv2e_", Tid, Valtbl),
                                    Un = al_car(Fr),
                                    I1 = xa_air_mk_inst([[Un, "i64"]], "l.sar", [[var, Vb], ['imm-i', 3]], nil, nil, nil),
                                    xa_air_uiv2_rw_ea(
                                        al_cdr(Ea),
                                        al_wrap((J + 1)),
                                        B,
                                        SelPos,
                                        SelNm,
                                        Valtbl,
                                        Blocks,
                                        Idom,
                                        al_cdr(Fr),
                                        al_cons([var, Un], Acc),
                                        al_cons(I1, Adds)
                                    );
                                    false -> Fr1 = xa_air_opt_fresh_var("uiv2b_", Tid, Valtbl),
                                    Bn = al_car(Fr1),
                                    Fr2 = xa_air_opt_fresh_var("uiv2e_", al_cdr(Fr1), Valtbl),
                                    Un_1 = al_car(Fr2),
                                    I1_1 = xa_air_mk_inst([[Bn, "i64"]], "l.val.bits", [A], nil, nil, nil),
                                    I2 = xa_air_mk_inst([[Un_1, "i64"]], "l.sar", [[var, Bn], ['imm-i', 3]], nil, nil, nil),
                                    xa_air_uiv2_rw_ea(
                                        al_cdr(Ea),
                                        al_wrap((J + 1)),
                                        B,
                                        SelPos,
                                        SelNm,
                                        Valtbl,
                                        Blocks,
                                        Idom,
                                        al_cdr(Fr2),
                                        al_cons([var, Un_1], Acc),
                                        [I2 | al_cons(I1_1, Adds)]
                                    )
                                end
                            end
                    end
            end
    end.

%% Rewrite header params, prepend `l.shl`, drop `(l.val.bits p)` into `subst`, materialize `val` re-tags ONLY inside
%% exit/cold blocks that actually use `p` directly (never in the hot loop header!), and hoist invariant `l.val.bits(fix)` in `H`.
% local
% -spec xa_air_uiv2_apply_hdr(any(), list(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_uiv2_apply_hdr(Fn, Blocks, Hbid, Hname, BodyKs, Sel, Valtbl, Idom, F60M) ->
    Nb = al_len(Blocks),
    Sm = xa_air_uiv2_build_sel(Sel, #{}, #{}, #{}, nil, F60M),
    SelPos = al_nth(0, Sm),
    SelNm = al_nth(1, Sm),
    ShlByP = al_nth(2, Sm),
    Prep = al_nth(3, Sm),
    F601 = al_nth(4, Sm),
    Er = xa_air_uiv2_rw_edges(Blocks, 0, Nb, Hname, SelPos, SelNm, Valtbl, Idom, 0, #{}, #{}),
    AddM0 = al_nth(0, Er),
    TmM = al_nth(1, Er),
    Tid0 = al_nth(2, Er),
    PreB = maps:get(Hbid, Idom, nil),
    Hiv = xa_air_blk_insts(al_at(Blocks, Hbid)),
    Hr = case ((not (BodyKs =:= nil orelse BodyKs =:= [])) andalso
        (not (PreB =:= nil orelse PreB =:= [])) andalso
        (not (PreB =:= Hbid))) of
        true ->
            xa_air_uiv2_hoist_inv_fix(
                Hiv,
                0,
                al_len(Hiv),
                PreB,
                Hbid,
                Valtbl,
                Idom,
                ShlByP,
                Tid0,
                nil,
                #{},
                #{}
            );
        false -> [nil, #{}, #{}, Tid0]
    end,
    AddM = case al_null(al_nth(0, Hr)) of
        true -> AddM0;
        false -> al_put(AddM0, PreB, xa_append_fast(maps:get(PreB, AddM0, nil), lists:reverse(al_nth(0, Hr))))
    end,
    Br = xa_air_uiv2_rw_blks(
        Blocks,
        0,
        Nb,
        Hbid,
        SelPos,
        SelNm,
        ShlByP,
        Prep,
        AddM,
        TmM,
        Valtbl,
        al_nth(3, Hr),
        al_nth(1, Hr),
        nil
    ),
    Bv0 = al_car(Br),
    Sub = al_cdr(Br),
    Bv = case (al_len(Sub) =:= 0) of
        true -> Bv0;
        false -> xa_air_opt_apply_subst_blks(Bv0, 0, Nb, Sub, nil)
    end,
    al_cons(xa_air_opt_rebuild_fn_bi(Fn, Bv, xa_air_fn_blkidx(Fn)), F601).

%% Hoists loop-invariant `(l.val.bits q)` (`q` a dominating `val (fix)`) from `H` to `pre-b` for cmp untagging.
% local
% -spec xa_air_uiv2_hoist_inv_fix(list(), integer(), integer(), integer(), integer(), any(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_uiv2_hoist_inv_fix(Iv, I, N, PreB, Hbid, Valtbl, Idom, ShlByP, Tid, Adds, Sub, Qseen) ->
    case (I >= N) of
        true -> [Adds, Sub, Qseen, Tid];
        false ->
            Ins = al_at(Iv, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Ok = ((Op =:= "l.val.bits") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (is_list(As) andalso As =/= []) andalso
                al_null(al_cdr(As)) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                (not maps:is_key(xa_air_v_op_arg1(al_car(As)), ShlByP))),
            case (not al_truthy(Ok)) of
                true ->
                    xa_air_uiv2_hoist_inv_fix(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        PreB,
                        Hbid,
                        Valtbl,
                        Idom,
                        ShlByP,
                        Tid,
                        Adds,
                        Sub,
                        Qseen
                    );
                false ->
                    Qn = xa_air_v_op_arg1(al_car(As)),
                    Dn = xa_air_v_dst_name(al_car(Ds)),
                    Prev = maps:get(Qn, Qseen, nil),
                    case (not (Prev =:= nil orelse Prev =:= [])) of
                        true ->
                            xa_air_uiv2_hoist_inv_fix(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                PreB,
                                Hbid,
                                Valtbl,
                                Idom,
                                ShlByP,
                                Tid,
                                Adds,
                                al_put(Sub, Dn, [var, Prev]),
                                Qseen
                            );
                        false ->
                            Qfs = xa_air_v_val_facts(Qn, Valtbl),
                            Qe = xa_air_v_val_entry(Qn, Valtbl),
                            Qdef = case (is_list(Qe) andalso Qe =/= []) of
                                true -> al_nth(3, Qe);
                                false -> nil
                            end,
                            Inv = case al_truthy(xa_air_v_has_fact_p(Qfs, "fix")) of
                                true ->
                                    case is_number(Qdef) of
                                        true ->
                                            case (not (Qdef =:= Hbid)) of true -> xa_air_v_dom_p(Qdef, PreB, Idom); false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            case (not al_truthy(Inv)) of
                                true ->
                                    xa_air_uiv2_hoist_inv_fix(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        PreB,
                                        Hbid,
                                        Valtbl,
                                        Idom,
                                        ShlByP,
                                        Tid,
                                        Adds,
                                        Sub,
                                        Qseen
                                    );
                                false ->
                                    F1 = xa_air_opt_fresh_var("uiv2ib_", Tid, Valtbl),
                                    Bn = al_car(F1),
                                    F2 = xa_air_opt_fresh_var("uiv2iu_", al_cdr(F1), Valtbl),
                                    Un = al_car(F2),
                                    F3 = xa_air_opt_fresh_var("uiv2is_", al_cdr(F2), Valtbl),
                                    Sn = al_car(F3),
                                    I1 = xa_air_mk_inst([[Bn, "i64"]], "l.val.bits", [[var, Qn]], nil, nil, nil),
                                    I2 = xa_air_mk_inst([[Un, "i64"]], "l.sar", [[var, Bn], ['imm-i', 3]], nil, nil, nil),
                                    I3 = xa_air_mk_inst([[Sn, "i64"]], "l.shl", [[var, Un], ['imm-i', 3]], nil, nil, nil),
                                    xa_air_uiv2_hoist_inv_fix(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        PreB,
                                        Hbid,
                                        Valtbl,
                                        Idom,
                                        ShlByP,
                                        al_cdr(F3),
                                        [I3 | [I2 | al_cons(I1, Adds)]],
                                        al_put(Sub, Dn, [var, Sn]),
                                        al_put(Qseen, Qn, Sn)
                                    )
                            end
                    end
            end
    end.

%% Builds parameter-rewrite tables, header `l.shl` pre-instructions, and proven `fit60` seeds for `sel`.
% local
xa_air_uiv2_build_sel(Sel, PosM, NmM, ShlM, Prep, F60M) ->
    case (Sel =:= nil orelse Sel =:= []) of
        true -> [PosM, NmM, ShlM, lists:reverse(Prep), F60M];
        false ->
            It = al_car(Sel),
            Pos = al_nth(0, It),
            Pn = al_nth(1, It),
            Is60 = al_nth(3, It),
            Un = ("uiv2_" ++ Pn),
            Sn = ("uiv2s_" ++ Pn),
            I1 = xa_air_mk_inst([[Sn, "i64"]], "l.shl", [[var, Un], ['imm-i', 3]], nil, nil, nil),
            xa_air_uiv2_build_sel(
                al_cdr(Sel),
                al_put(PosM, Pos, al_cons(Pn, Un)),
                al_put(NmM, Pn, Un),
                al_put(ShlM, Pn, Sn),
                al_cons(I1, Prep),
                case al_truthy(Is60) of
                    true -> al_put(F60M, Un, true);
                    false -> F60M
                end
            )
    end.

%% Replaces selected `val (fix)` parameters in header parameter list `ps` with unboxed `i64` params.
% local
% -spec xa_air_uiv2_rw_ps(any(), integer(), any(), any()) -> any().
xa_air_uiv2_rw_ps(Ps, J, SelPos, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sp = maps:get(J, SelPos, nil),
            xa_air_uiv2_rw_ps(
                al_cdr(Ps),
                al_wrap((J + 1)),
                SelPos,
                al_cons(case (Sp =:= nil orelse Sp =:= []) of
                    true -> al_car(Ps);
                    false -> [al_cdr(Sp), "i64", nil]
                end, Acc)
            )
    end.

%% Insert `adds` at end of `insts`, keeping any trailing `b1` compare at the very end for x86-64 `cmp; jcc` fusion.
% local
xa_air_uiv2_append_adds(Insts, Adds) ->
    case ((Adds =:= nil orelse Adds =:= []) orelse (Insts =:= nil orelse Insts =:= [])) of
        true -> xa_append_fast(Insts, Adds);
        false ->
            Rev = lists:reverse(Insts),
            Last = al_car(Rev),
            Ds = xa_air_inst_dsts(Last),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "b1")) of
                true -> xa_append_fast(lists:reverse(al_cdr(Rev)), xa_append_fast(Adds, [Last]));
                false -> xa_append_fast(Insts, Adds)
            end
    end.

%% Materialize `(l.fix.word (l.shl uiv2_p 3))` locally at the top of an exit/cold block `b` for each unboxed `p` used there.
% local
% -spec xa_air_uiv2_blk_mat(any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_uiv2_blk_mat(Pks, SelNm, Insts, Tm, Valtbl, Tid, Prep, Lsub) ->
    case (Pks =:= nil orelse Pks =:= []) of
        true -> [lists:reverse(Prep), Lsub, Tid];
        false ->
            Pn = al_car(Pks),
            Used = case xa_air_uiv2_ilist_has_p(Insts, Pn) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not (Tm =:= nil orelse Tm =:= [])) of
                        true ->
                            xa_air_uiv2_ops_has_p(xa_air_term_args(Tm), Pn);
                        false -> nil
                    end
            end,
            case (not al_truthy(Used)) of
                true -> xa_air_uiv2_blk_mat(al_cdr(Pks), SelNm, Insts, Tm, Valtbl, Tid, Prep, Lsub);
                false ->
                    Un = maps:get(Pn, SelNm, nil),
                    F1 = xa_air_opt_fresh_var("uiv2xs_", Tid, Valtbl),
                    Sn = al_car(F1),
                    F2 = xa_air_opt_fresh_var("uiv2xv_", al_cdr(F1), Valtbl),
                    Vn = al_car(F2),
                    I1 = xa_air_mk_inst([[Sn, "i64"]], "l.shl", [[var, Un], ['imm-i', 3]], nil, nil, nil),
                    I2 = xa_air_mk_inst([[Vn, "val"]], "l.fix.word", [[var, Sn]], nil, nil, [["tag0", true]]),
                    xa_air_uiv2_blk_mat(
                        al_cdr(Pks),
                        SelNm,
                        Insts,
                        Tm,
                        Valtbl,
                        al_cdr(F2),
                        [I2 | al_cons(I1, Prep)],
                        al_put(Lsub, Pn, [var, Vn])
                    )
            end
    end.

%% Returns true when any instruction in list `insts` references SSA variable `v`.
% local
xa_air_uiv2_ilist_has_p(Insts, V) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_uiv2_ops_has_p(xa_air_inst_args(al_car(Insts)), V)) of
            true -> true;
            false -> xa_air_uiv2_ilist_has_p(al_cdr(Insts), V)
        end
    end.

%% Applies local substitution map `lsub` to every instruction in list `insts`.
% local
xa_air_uiv2_subst_ilist(Insts, Lsub, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_uiv2_subst_ilist(
                al_cdr(Insts),
                Lsub,
                al_cons(xa_air_opt_subst_inst(al_car(Insts), Lsub), Acc)
            )
    end.

%% Rewrites all blocks with unboxed header params, stripped `l.val.bits`, edge adds, and exit re-tags.
% local
% -spec xa_air_uiv2_rw_blks(list(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_uiv2_rw_blks(Blocks, B, Nb, Hbid, SelPos, SelNm, ShlByP, Prep, AddM, TmM, Valtbl, Tid, Sub, Acc) ->
    case (B >= Nb) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Sub);
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Ir = xa_air_uiv2_strip_vbits(Iv, 0, al_len(Iv), ShlByP, Sub, nil),
            Insts0 = al_car(Ir),
            Sub1 = al_cdr(Ir),
            Ntm0 = case maps:is_key(B, TmM) of
                true -> maps:get(B, TmM, nil);
                false -> xa_air_blk_term(Blk)
            end,
            Mr = xa_air_uiv2_blk_mat(maps:keys(SelNm), SelNm, Insts0, Ntm0, Valtbl, Tid, nil, #{}),
            Mprep = al_nth(0, Mr),
            Lsub = al_nth(1, Mr),
            Tid1 = al_nth(2, Mr),
            Insts0b = case (al_len(Lsub) =:= 0) of
                true -> Insts0;
                false -> xa_air_r1_prepend_list(Mprep, xa_air_uiv2_subst_ilist(Insts0, Lsub, nil))
            end,
            Ntm = case (al_len(Lsub) =:= 0) of
                true -> Ntm0;
                false -> xa_air_opt_subst_term(Ntm0, Lsub)
            end,
            Insts1 = case (B =:= Hbid) of
                true -> xa_air_r1_prepend_list(Prep, Insts0b);
                false -> Insts0b
            end,
            Adds = maps:get(B, AddM, nil),
            Insts2 = case (Adds =:= nil orelse Adds =:= []) of
                true -> Insts1;
                false -> xa_air_uiv2_append_adds(Insts1, Adds)
            end,
            Nbp = case (B =:= Hbid) of
                true -> xa_air_uiv2_rw_ps(xa_air_blk_params(Blk), 0, SelPos, nil);
                false -> xa_air_blk_params(Blk)
            end,
            xa_air_uiv2_rw_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Hbid,
                SelPos,
                SelNm,
                ShlByP,
                Prep,
                AddM,
                TmM,
                Valtbl,
                Tid1,
                Sub1,
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Nbp, xa_air_list_to_vec(Insts2), Ntm, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

%% Drops `(l.val.bits p)` instructions for unboxed params and records their replacements in `sub`.
% local
% -spec xa_air_uiv2_strip_vbits(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_uiv2_strip_vbits(Iv, I, N, ShlByP, Sub, Acc) ->
    case (I >= N) of
        true -> al_cons(lists:reverse(Acc), Sub);
        false ->
            Ins = al_at(Iv, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Hit = case ((Op =:= "l.val.bits") andalso
                (not (Dn =:= nil orelse Dn =:= [])) andalso
                (is_list(As) andalso As =/= []) andalso
                al_null(al_cdr(As)) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var)) of
                true -> maps:get(xa_air_v_op_arg1(al_car(As)), ShlByP, nil);
                false -> nil
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> xa_air_uiv2_strip_vbits(Iv, al_wrap((I + 1)), N, ShlByP, al_put(Sub, Dn, [var, Hit]), Acc);
                false -> case ((not (Dn =:= nil orelse Dn =:= [])) andalso maps:is_key(Dn, Sub)) of
                    true -> xa_air_uiv2_strip_vbits(Iv, al_wrap((I + 1)), N, ShlByP, Sub, Acc);
                    false -> xa_air_uiv2_strip_vbits(Iv, al_wrap((I + 1)), N, ShlByP, Sub, al_cons(Ins, Acc))
                end
            end
    end.

%% Check whether a non-loop join block param `p` (`val`) has ALL incoming edges from `(l.fix.word w)` dominating each pred
%% and ALL uses across `fn` strictly `(l.val.bits p)` (proving `p` is `fix` even when `bw` omitted `(facts fix)`).
% local
xa_air_uiv2_join_eds_fw_p(Eds, Blocks, Valtbl, Idom) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> true;
        false -> case (not (xa_air_v_op_tag(al_cdr(al_car(Eds))) =:= var)) of
            true -> nil;
            false -> case al_null(xa_air_uiv2_fixword_src(
                xa_air_v_op_arg1(al_cdr(al_car(Eds))),
                al_car(al_car(Eds)),
                Valtbl,
                Blocks,
                Idom
            )) of
                true -> nil;
                false -> xa_air_uiv2_join_eds_fw_p(al_cdr(Eds), Blocks, Valtbl, Idom)
            end
        end
    end.

%% Picks non-loop `val` join parameters fed strictly by `l.fix.word` and consumed strictly by `l.val.bits`.
% local
% -spec xa_air_uiv2_pick_join(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_uiv2_pick_join(Ps, J, Jbid, Jname, AllKs, Blocks, Nb, Valtbl, Idom, Frefs, IncM, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Ok0 = ((al_str(xa_air_v_param_type(P)) =:= "val") andalso
                (not maps:is_key(Pn, Frefs)) andalso
                (not maps:is_key(("uiv2_" ++ Pn), Valtbl)) andalso
                (not maps:is_key(("uiv2s_" ++ Pn), Valtbl))),
            Eds = case al_truthy(Ok0) of
                true -> xa_air_sroa_inc_pos(maps:get(Jname, IncM, nil), J, nil);
                false -> nil
            end,
            Ok1 = case al_truthy(Ok0) of
                true ->
                    case (is_list(Eds) andalso Eds =/= []) of
                        true ->
                            case al_pairp(al_cdr(Eds)) of
                                true ->
                                    xa_air_uiv2_join_eds_fw_p(Eds, Blocks, Valtbl, Idom);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Ur = case al_truthy(Ok1) of
                true -> xa_air_uiv2_chk_uses(Pn, Jbid, Jname, J, #{}, Blocks, 0, Nb, #{}, nil, nil);
                false -> nil
            end,
            Ok2 = case (is_list(Ur) andalso Ur =/= []) of
                true ->
                    case al_truthy(al_car(Ur)) of true -> (not al_truthy(al_cdr(Ur))); false -> nil end;
                false -> nil
            end,
            xa_air_uiv2_pick_join(
                al_cdr(Ps),
                al_wrap((J + 1)),
                Jbid,
                Jname,
                AllKs,
                Blocks,
                Nb,
                Valtbl,
                Idom,
                Frefs,
                IncM,
                case al_truthy(Ok2) of
                    true -> al_cons([J, Pn, nil, nil], Acc);
                    false -> Acc
                end
            )
    end.

%% True when any non-cold block in `bks` contains a GC-capable call (skip `uiv2` when a hot call forces raw-`i64` spills).
% local
% -spec xa_air_uiv2_body_hot_gc_p(any(), list()) -> any().
xa_air_uiv2_body_hot_gc_p(Bks, Blocks) ->
    case (Bks =:= nil orelse Bks =:= []) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, al_car(Bks)),
            Ba = xa_air_blk_attrs(Blk),
            Cold = case xa_air_v_has_attr_p(Ba, "cold") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_v_has_attr_p(Ba, "pwf-cold")
            end,
            Iv = xa_air_blk_insts(Blk),
            case ((not al_truthy(Cold)) andalso al_truthy(xa_air_uiv2_iv_gc_p(Iv, 0, al_len(Iv)))) of
                true -> true;
                false -> xa_air_uiv2_body_hot_gc_p(al_cdr(Bks), Blocks)
            end
    end.

%% Scans one block's instructions for any GC-capable call (`call`, `call.u`, `call.clo`, or GC `call.rt`; excludes `nogc` and `rt_w1d_vec_writable`).
% local
% -spec xa_air_uiv2_iv_gc_p(list(), integer(), integer()) -> any().
xa_air_uiv2_iv_gc_p(Iv, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            IsCall = ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.clo") orelse (Op =:= "call.rt")),
            NogcRt = case (Op =:= "call.rt") of
                true ->
                    case xa_air_opt_l_dp_nogc_call_p(Op, xa_air_inst_attrs(Ins)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((is_list(As) andalso As =/= []) andalso
                                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                                (al_str(xa_air_v_op_arg1(al_car(As))) =:= "rt_w1d_vec_writable"))
                    end;
                false -> nil
            end,
            case (al_truthy(IsCall) andalso (not al_truthy(NogcRt))) of
                true -> true;
                false -> xa_air_uiv2_iv_gc_p(Iv, al_wrap((I + 1)), N)
            end
    end.

%% Iterates `xa-air-uiv2-pick-params` to a fixpoint so partner-slot chains (p0 -> p1 -> p2) close cleanly.
% local
% -spec xa_air_uiv2_pick_fix(any(), integer(), any(), any(), any(), any(), integer(), any(), any(), any(), integer(), any()) -> any().
xa_air_uiv2_pick_fix(Bps, H, Bn, BodySet, AllKs, Blocks, Nb, Valtbl, Frefs, Cm, OnlyPos, IncM) ->
    case (al_len(Cm) =:= 0) of
        true -> nil;
        false ->
            Sel = xa_air_uiv2_filter_pos(
                xa_air_uiv2_pick_params(Bps, 0, H, Bn, BodySet, AllKs, Blocks, Nb, Valtbl, Frefs, Cm, IncM, nil),
                OnlyPos
            ),
            Cm1 = xa_air_uiv2_sel_pos_set(Sel, #{}),
            case ((Sel =:= nil orelse Sel =:= []) orelse (al_len(Cm1) =:= al_len(Cm))) of
                true -> Sel;
                false -> xa_air_uiv2_pick_fix(Bps, H, Bn, BodySet, AllKs, Blocks, Nb, Valtbl, Frefs, Cm1, OnlyPos, IncM)
            end
    end.

%% Finds the first eligible loop header or fixnum join block in `rpo` and unboxes its selected params.
% local
% -spec xa_air_uiv2_try_rpo(any(), any(), any(), list(), any(), any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_uiv2_try_rpo(Fn, Rpo, AllKs, Blocks, PredsM, Idom, BeM, Valtbl, Frefs, InstTgts, OnlyPos, F60M, IncM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> nil;
        false ->
            H = al_car(Rpo),
            Blk = al_at(Blocks, H),
            Bn = al_str(xa_air_blk_name(Blk)),
            Bes = maps:get(H, BeM, nil),
            Bps = xa_air_blk_params(Blk),
            IsHdr = case (H > 0) of
                true ->
                    case (is_list(Bes) andalso Bes =/= []) of
                        true ->
                            case (is_list(Bps) andalso Bps =/= []) of
                                true ->
                                    case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "loop-header")) of
                                        true ->
                                            ((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                                                (not maps:is_key(Bn, InstTgts)));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            IsJoin = ((not al_truthy(IsHdr)) andalso
                (OnlyPos < 0) andalso
                (H > 0) andalso
                (Bes =:= nil orelse Bes =:= []) andalso
                (is_list(Bps) andalso Bps =/= []) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                (not maps:is_key(Bn, InstTgts))),
            case al_truthy(IsHdr) of
                true -> BodySet = xa_air_cs_loop_bfs(Bes, H, PredsM, al_put(#{}, H, true)),
                BodyKs = maps:keys(BodySet),
                HotGc = xa_air_uiv2_body_hot_gc_p(BodyKs, Blocks),
                Cm0 = case al_truthy(HotGc) of
                    true -> #{};
                    false -> case (OnlyPos >= 0) of
                        true -> al_put(#{}, OnlyPos, true);
                        false -> xa_air_uiv2_cand_pos(Bps, 0, Frefs, Valtbl, #{})
                    end
                end,
                Sel = xa_air_uiv2_pick_fix(
                    Bps,
                    H,
                    Bn,
                    BodySet,
                    AllKs,
                    Blocks,
                    al_len(Blocks),
                    Valtbl,
                    Frefs,
                    Cm0,
                    OnlyPos,
                    IncM
                ),
                case (Sel =:= nil orelse Sel =:= []) of
                    true ->
                        xa_air_uiv2_try_rpo(
                            Fn,
                            al_cdr(Rpo),
                            AllKs,
                            Blocks,
                            PredsM,
                            Idom,
                            BeM,
                            Valtbl,
                            Frefs,
                            InstTgts,
                            OnlyPos,
                            F60M,
                            IncM
                        );
                    false -> xa_air_uiv2_apply_hdr(Fn, Blocks, H, Bn, BodyKs, Sel, Valtbl, Idom, F60M)
                end;
                false -> case al_truthy(IsJoin) of
                    true -> Sel_1 = xa_air_uiv2_pick_join(Bps, 0, H, Bn, AllKs, Blocks, al_len(Blocks), Valtbl, Idom, Frefs, IncM, nil),
                    case (Sel_1 =:= nil orelse Sel_1 =:= []) of
                        true ->
                            xa_air_uiv2_try_rpo(
                                Fn,
                                al_cdr(Rpo),
                                AllKs,
                                Blocks,
                                PredsM,
                                Idom,
                                BeM,
                                Valtbl,
                                Frefs,
                                InstTgts,
                                OnlyPos,
                                F60M,
                                IncM
                            );
                        false -> xa_air_uiv2_apply_hdr(Fn, Blocks, H, Bn, nil, Sel_1, Valtbl, Idom, F60M)
                    end;
                    false -> xa_air_uiv2_try_rpo(
                        Fn,
                        al_cdr(Rpo),
                        AllKs,
                        Blocks,
                        PredsM,
                        Idom,
                        BeM,
                        Valtbl,
                        Frefs,
                        InstTgts,
                        OnlyPos,
                        F60M,
                        IncM
                    )
                end
            end
    end.

%% Filters selected parameter list `sel` to a single slot `only-pos` when non-negative.
% local
% -spec xa_air_uiv2_filter_pos(any(), integer()) -> any().
xa_air_uiv2_filter_pos(Sel, OnlyPos) ->
    case (OnlyPos < 0) of
        true -> Sel;
        false -> case (Sel =:= nil orelse Sel =:= []) of
            true -> nil;
            false -> case (al_nth(0, al_car(Sel)) =:= OnlyPos) of
                true -> [al_car(Sel)];
                false -> xa_air_uiv2_filter_pos(al_cdr(Sel), OnlyPos)
            end
        end
    end.

%% Builds a slot-index set from selected parameter tuples `sel`.
% local
xa_air_uiv2_sel_pos_set(Sel, M) ->
    case (Sel =:= nil orelse Sel =:= []) of
        true -> M;
        false -> xa_air_uiv2_sel_pos_set(al_cdr(Sel), al_put(M, al_nth(0, al_car(Sel)), true))
    end.

%% Runs up to `rem` unboxing rounds across eligible loop headers and fixnum joins, accumulating `f60-m`.
% local
% -spec xa_air_uiv2_rounds(any(), integer(), integer(), any()) -> any().
xa_air_uiv2_rounds(Fn, Rem, OnlyPos, F60M) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case ((Rem =< 0) orelse
        (Nb < 3) orelse
        (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> al_cons(Fn, F60M);
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            case al_truthy(xa_air_opt_rpo_has_hcase_p(Rpo, Blocks)) of
                true -> al_cons(Fn, F60M);
                false ->
                    BeM = xa_air_cs_back_edges(Rpo, Blocks, Blkidx, Idom, #{}),
                    Frefs = xa_air_uiv_fact_refs(Fn, Blocks, 0, Nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
                    It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                    IncM = xa_air_sroa_inc_src(Blocks, 0, Nb, #{}),
                    Hit = xa_air_uiv2_try_rpo(
                        Fn,
                        Rpo,
                        Rpo,
                        Blocks,
                        PredsM,
                        Idom,
                        BeM,
                        xa_air_fn_valtbl(Fn),
                        Frefs,
                        It,
                        OnlyPos,
                        F60M,
                        IncM
                    ),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> al_cons(Fn, F60M);
                        false -> xa_air_uiv2_rounds(al_car(Hit), al_wrap((Rem - 1)), OnlyPos, al_cdr(Hit))
                    end
            end
    end.

%% Generalized `-O2` `val (fix)` loop-header + fixnum-join unboxing returning `(new-fn . f60-seed)`.
xa_air_opt_uiv2_fn_ex(Fn) ->
    xa_air_uiv2_rounds(Fn, 10, -1, #{}).

%% Unboxes a single `val (fix)` loop-header parameter slot `pos`, returning `(new-fn . f60-seed)`.
% -spec xa_air_opt_uiv2_one_fn_ex(any(), integer(), any()) -> any().
xa_air_opt_uiv2_one_fn_ex(Fn, Pos, F60M) ->
    xa_air_uiv2_rounds(Fn, 1, Pos, F60M).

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

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->
    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);
al_map_fold(_, _, _) -> erlang:error(badarg).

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

