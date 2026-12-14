% [Alien pure view (erlang) | 270 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_h2l_tvec_kind_str/1, xa_air_h2l_tvec_subtag/1, xa_air_h2l_tvec_scale/1, xa_air_h2l_tvec_ety/1, xa_air_h2l_tvec_float_p/1, xa_air_h2l_packed_set_kind/1, xa_air_h2l_tvec_len_kind/1, xa_air_h2l_tvec_ref_kind/7, xa_air_h2l_tvec_bits_idx_p/1, xa_air_h2l_emit_tvec_ref/12, xa_air_h2l_emit_tvec_ref_chk/12, xa_air_h2l_emit_tvec_ref_trap/12, xa_air_h2l_close_trap_call/5, xa_air_h2l_emit_tvec_ref_join/12, xa_air_h2l_emit_packed_set/7, xa_air_wproof_tbl_key/0, xa_air_wproof_tbl/1, xa_air_wproof_twin_name/1, xa_air_wproof_worker_sym_p/1, xa_air_wproof_partner/1, xa_air_wproof_k_ok_p/1, xa_air_wproof_c_ok_p/1, xa_air_wproof_ins_term/4, xa_air_wproof_canon_loop/3, xa_air_wproof_lin_canon/2, xa_air_wproof_coef/2, xa_air_wproof_solve_terms/6, xa_air_wproof_solve_at/4, xa_air_wproof_fact_mem_p/2, xa_air_wproof_facts_and/3, xa_air_wproof_facts_sub_p/2, xa_air_wproof_facts_union/2, xa_air_wproof_pos_map/3, xa_air_wproof_solve_rel/5, xa_air_wproof_solve_rels/4, xa_air_wproof_rel_eq_p/2, xa_air_wproof_rel_mem_p/2, xa_air_wproof_rels_and/3, xa_air_wproof_rels_union/2, xa_air_wproof_named_fact/2, xa_air_wproof_named_terms/3, xa_air_wproof_subst_insts/4, xa_air_wproof_lenof_insts/7, xa_air_wproof_h_info/1, xa_air_wproof_h_eval/2, xa_air_wproof_safe_rt_p/1, xa_air_wproof_make_rt_p/1, xa_air_wproof_safe_inst_p/1, xa_air_wproof_safe_insts_p/3, xa_air_wproof_h_cond_rels/3, xa_air_wproof_edge_truth/2, xa_air_wproof_edge_rels/4, xa_air_wproof_preds_rels/7, xa_air_wproof_rels_walk/4, xa_air_wproof_h_ctor_rel/2, xa_air_wproof_ctor_rels/6, xa_air_wproof_arg_roots/3, xa_air_wproof_site_facts/6, xa_air_wproof_fn_sites/3, xa_air_wproof_entry_facts/2, xa_air_wproof_entry_sites/2, xa_air_wproof_back_id_p/6, xa_air_wproof_edges_to/3, xa_air_wproof_args_id_p/3, xa_air_wproof_fact_fits_p/2, xa_air_wproof_term_idxs/2, xa_air_wproof_idxs_fit_p/2, xa_air_wproof_fit_facts/3, xa_air_wproof_mk_twin/2, xa_air_wproof_twin_facts/1, xa_air_wproof_ninsts/1, xa_air_wproof_ninsts_loop/3, xa_air_wproof_entry/5, xa_air_wproof_trial_p/3, xa_air_wproof_loop_kernel_p/1, xa_air_wproof_has_loop_p/2, xa_air_wproof_has_call_p/2, xa_air_wproof_pick_twins/5, xa_air_wproof_w3_facts/5, xa_air_wproof_peer_ren/4, xa_air_wproof_term_idx_free_p/2, xa_air_wproof_site_key/2, xa_air_wproof_retarget/7, xa_air_wproof_wits/3, xa_air_wproof_all_sites/4, xa_air_wproof_subst_of/1, xa_air_wproof_param_alias/5, xa_air_wproof_alias_ps/4, xa_air_wproof_alias_root/5, xa_air_wproof_targets/3, xa_air_wproof_map_targets/3, xa_air_wproof_live/3, xa_air_wproof_live_bodies/2, xa_air_wproof_assemble/6, xa_air_wproof_w3_cands/5, xa_air_wproof_w3_cand_sites/7, xa_air_wproof_twins_of/4, xa_air_wproof_site_lists/4, xa_air_wproof_mark_final/1, xa_air_wproof_final_chunk/1, xa_air_wproof_final_loop/3, xa_air_wproof_certify_fns/2, xa_air_wproof_certify_fns_opt/2, xa_air_wproof_claim_p/1, xa_air_wproof_params_claim_p/1, xa_air_wproof_facts_claim_p/1, xa_air_wproof_strip_facts/2, xa_air_wproof_reparam/5, xa_air_wproof_cert_facts/4, xa_air_wproof_drop_final/2, xa_air_wproof_reshape/2, xa_air_wproof_strip_ps/1, xa_air_wproof_strip_raw/1, xa_air_wproof_raw_claim_p/1, xa_air_wproof_insts_claim_p/1, xa_air_wproof_strip_insts/2, xa_air_wproof_strip_raw_loop/2, xa_air_wproof_vec_with/3, xa_air_wproof_vec_with_loop/5, xa_air_wproof_refs_cert_p/3, xa_air_wproof_refs_blks/5, xa_air_wproof_refs_insts/5, xa_air_wproof_cert_callee_p/3, xa_air_wproof_gate/2, xa_air_wproof_retarget_fn/2, xa_air_wproof_rt_blks/6, xa_air_wproof_rt_insts/7, xa_air_wproof_rt_args/2, xa_air_wproof_clause/4, xa_air_wproof_op_names/2, xa_air_wproof_seed_terms/2, xa_air_wproof_seed_cert/3, xa_air_wproof_assoc/2, xa_air_wproof_lin_put_off/4, xa_air_wproof_lin_add_off/6, xa_air_wproof_off_ub/4, xa_air_wproof_off_ub_one/4, xa_air_wproof_vec_subtag_p/1, xa_air_wproof_l_pdefs/4, xa_air_wproof_l_pdef_ps/4, xa_air_wproof_l_edges/4, xa_air_wproof_l_edge_ops/3, xa_air_wproof_l_info/1, xa_air_wproof_fi_at/2, xa_air_wproof_fi_ws/2, xa_air_wproof_l_tag0_p/4, xa_air_wproof_l_tag0_edge_p/4, xa_air_wproof_l_bits_of_p/3, xa_air_wproof_l_def/2, xa_air_wproof_rt_name/1, xa_air_wproof_imm_p/2, xa_air_wproof_l_def_blk/2, xa_air_wproof_l_vec_p/4, xa_air_wproof_l_vec_kind_p/2, xa_air_wproof_l_subtag_edge_p/4, xa_air_wproof_l_fix_p/2, xa_air_wproof_l_fix_eds_p/3, xa_air_wproof_l_fix_def_p/1, xa_air_wproof_l_noovf_p/3, xa_air_wproof_l_noovf_at/4, xa_air_wproof_l_false_edge_p/4, xa_air_wproof_nf_add/3, xa_air_wproof_nf_scale/3, xa_air_wproof_nf_scale_ts/4, xa_air_wproof_l_eval/3, xa_air_wproof_l_ev/3, xa_air_wproof_l_iev/3, xa_air_wproof_l_eval_mul/4, xa_air_wproof_l_eval_param/3, xa_air_wproof_l_eval_eds/6, xa_air_wproof_l_ieval/3, xa_air_wproof_l_ieval_add/4, xa_air_wproof_l_ieval_mul/3, xa_air_wproof_small_nf_p/1, xa_air_wproof_small_ts_p/2, xa_air_wproof_l_cond_rels/3, xa_air_wproof_l_join_rels/3, xa_air_wproof_l_join_eds/6, xa_air_wproof_l_cmp_rels/3, xa_air_wproof_l_diff_rel/2, xa_air_wproof_l_ctor_rel/2, xa_air_wproof_clause_of/1, xa_air_wproof_drop_clause/2, xa_air_wproof_wit_facts/2, xa_air_wproof_l_site_ok_p/6, xa_air_wproof_l_site/7, xa_air_wproof_worker_call_p/3, xa_air_wproof_fn_workers/2, xa_air_wproof_calls_of/1, xa_air_wproof_attr_tail/2, xa_air_wproof_names_set/2, xa_air_wproof_l_has_sites_p/2, xa_air_wproof_l_has_blks/4, xa_air_wproof_l_has_insts/4, xa_air_wproof_l_insts/9, xa_air_wproof_l_blks/7, xa_air_wproof_l_run/3, xa_air_wproof_l_check/1, xa_air_wproof_u2_ops/4, xa_air_wproof_u2_blks/6, xa_air_wproof_u2_insts/5, xa_air_wproof_verify_fns/3, xa_air_wproof_twin_map/2, xa_air_wproof_xchk/4, xa_air_wproof_triples/4, xa_air_wproof_triples_insts/3, xa_air_wproof_verify_mod/2, xa_air_wproof_verify_xmod/3, xa_air_wproof_cert_left_p/1, xa_air_wproof_cert_in_p/1, xa_air_wproof_kf_inst_p/4, xa_air_wproof_noesc_p/5, xa_air_wproof_esc_p/3, xa_air_wproof_kf_insts_p/5, xa_air_wproof_kf_p/6, xa_air_wproof_anchors/6, xa_air_wproof_join_args/2, xa_air_wproof_nth_args/3, xa_air_wproof_def_pos/2, xa_air_wproof_dst_idx/3, xa_air_wproof_dsts_have_p/2, xa_air_wproof_ops_kf_p/5, xa_air_wproof_poss_kf_p/5, xa_air_wproof_shape_p/1, xa_air_wproof_any_shape_p/1, xa_air_wproof_cooked/2, xa_air_wproof_w_atom/3, xa_air_wproof_sym_of/2, xa_air_wproof_int_of/2, xa_air_wproof_obj_atoms/2, xa_air_wproof_alloc_atoms/3, xa_air_wproof_store_atoms/6, xa_air_wproof_drop_pfx/3, xa_air_wproof_uses_p/2, xa_air_wproof_vec_count/1, xa_air_wproof_atom_tail/2, xa_air_wproof_atom_mem_p/2, xa_air_wproof_atoms_sub_p/2, xa_air_wproof_atoms_union/2, xa_air_wproof_cond_atoms/4, xa_air_wproof_eq_atom/4, xa_air_wproof_probe/3]).

%% Element kind name string for packed vector kind tag ('f64 'f32 'i64 'i32 'u8).
xa_air_h2l_tvec_kind_str(Ek) ->
    case (Ek =:= f64) of
        true -> "f64-vec";
        false -> case (Ek =:= f32) of
            true -> "f32-vec";
            false -> case (Ek =:= i64) of
                true -> "i64-vec";
                false -> case (Ek =:= i32) of
                    true -> "i32-vec";
                    false -> case (Ek =:= u8) of
                        true -> "u8-vec";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Packed vector runtime subtag for element kind tag ('f64 'f32 'i64 'i32 'u8).
xa_air_h2l_tvec_subtag(Ek) ->
    case (Ek =:= f64) of
        true -> 56;
        false -> case (Ek =:= f32) of
            true -> 88;
            false -> case (Ek =:= i64) of
                true -> 136;
                false -> case (Ek =:= i32) of
                    true -> 184;
                    false -> case (Ek =:= u8) of
                        true -> 248;
                        false -> 0
                    end
                end
            end
        end
    end.

%% Packed vector element byte stride for element kind tag ('f64 'f32 'i64 'i32 'u8).
xa_air_h2l_tvec_scale(Ek) ->
    case ((Ek =:= f64) orelse (Ek =:= i64)) of
        true -> 8;
        false -> case ((Ek =:= f32) orelse (Ek =:= i32)) of
            true -> 4;
            false -> 1
        end
    end.

%% Packed vector raw AIR element type string for element kind tag ('f64 'f32 'i64 'i32 'u8).
xa_air_h2l_tvec_ety(Ek) ->
    case (Ek =:= f64) of
        true -> "f64";
        false -> case (Ek =:= f32) of
            true -> "f32";
            false -> case (Ek =:= i64) of
                true -> "i64";
                false -> case (Ek =:= i32) of
                    true -> "i32";
                    false -> "i8"
                end
            end
        end
    end.

%% True when element kind tag produces a boxed/unboxed f64 result ('f64 or 'f32).
xa_air_h2l_tvec_float_p(Ek) ->
    ((Ek =:= f64) orelse (Ek =:= f32)).

%% Packed vector kind tag for certified affine FBIP setter routine name, else nil.
xa_air_h2l_packed_set_kind(Cname) ->
    case (Cname =:= "rt_fbip_i64_vec_set") of
        true -> i64;
        false -> case (Cname =:= "rt_fbip_f64_vec_set") of
            true -> f64;
            false -> case (Cname =:= "rt_fbip_i32_vec_set") of
                true -> i32;
                false -> case (Cname =:= "rt_fbip_f32_vec_set") of
                    true -> f32;
                    false -> case (Cname =:= "rt_fbip_u8_vec_set") of
                        true -> u8;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Packed vector kind name for explicit `rt_b_*_vec_len` routine name, else nil.
xa_air_h2l_tvec_len_kind(Cname) ->
    case (Cname =:= "rt_b_i64_vec_len") of
        true -> "i64-vec";
        false -> case (Cname =:= "rt_b_f64_vec_len") of
            true -> "f64-vec";
            false -> case (Cname =:= "rt_b_i32_vec_len") of
                true -> "i32-vec";
                false -> case (Cname =:= "rt_b_f32_vec_len") of
                    true -> "f32-vec";
                    false -> case (Cname =:= "rt_b_u8_vec_len") of
                        true -> "u8-vec";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Typed element read lowered by `xa-air-h2l-emit-tvec-ref`: 'f64/'f32/'i64/'i32/'u8 for an explicit
%% typed vector reader or `at` on a vector of known typed-vector kind, else nil.
xa_air_h2l_tvec_ref_kind(Cname, Args, OrigArgs, Dsts, Attrs, Kmap, Valtbl) ->
    case (not (((Cname =:= "rt_b_at") orelse
            (Cname =:= "rt_b_f64_vec_ref") orelse
            (Cname =:= "rt_b_i64_vec_ref") orelse
            (Cname =:= "rt_b_i32_vec_ref") orelse
            (Cname =:= "rt_b_f32_vec_ref") orelse
            (Cname =:= "rt_b_u8_vec_ref")) andalso
        (xa_list_len(Args) =:= 3) andalso
        (is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts)) andalso
        (not al_null(al_nth(0, al_car(Dsts)))) andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
        (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
        (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val"))) of
        true -> nil;
        false -> case (Cname =:= "rt_b_f64_vec_ref") of
            true -> f64;
            false -> case (Cname =:= "rt_b_f32_vec_ref") of
                true -> f32;
                false -> case (Cname =:= "rt_b_i64_vec_ref") of
                    true -> i64;
                    false -> case (Cname =:= "rt_b_i32_vec_ref") of
                        true -> i32;
                        false -> case (Cname =:= "rt_b_u8_vec_ref") of
                            true -> u8;
                            false -> Ak1h = xa_air_v_get_attr(Attrs, "k1"),
                            Ak1 = case (Ak1h =:= nil orelse Ak1h =:= []) of
                                true -> nil;
                                false -> al_cdr(Ak1h)
                            end,
                            case al_truthy(xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, "f64-vec")) of
                                true -> f64;
                                false -> case al_truthy(xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, "f32-vec")) of
                                    true -> f32;
                                    false -> case al_truthy(xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, "i64-vec")) of
                                        true -> i64;
                                        false -> case al_truthy(xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, "i32-vec")) of
                                            true -> i32;
                                            false -> case al_truthy(xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, "u8-vec")) of
                                                true -> u8;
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
    end.

%% True for 8-byte lanes (f64/i64 and boxed `vec` slots): a tagged fixnum index's raw bits (`i << 3`) are already the
%% lane's byte offset, so the read indexes with scale 1 and needs no untagging `l.sar`.
xa_air_h2l_tvec_bits_idx_p(Ek) ->
    (xa_air_h2l_tvec_scale(Ek) =:= 8).

%% Emit the raw element load (constant offset or indexed SIB) for a packed typed vector read; an 8-byte lane takes
%% `ui-op` as the tagged index bits (byte offset, scale 1), narrower lanes the untagged index.
% local
xa_air_h2l_tvec_load_raw(Ek, XOp, UiOp, ConstK, St) ->
    Ety = xa_air_h2l_tvec_ety(Ek),
    Sc = xa_air_h2l_tvec_scale(Ek),
    case (not (ConstK =:= nil orelse ConstK =:= [])) of
        true ->
            xa_air_h2l_emit_fresh(
                Ety,
                "l.load",
                [['imm-type', Ety], XOp, ['imm-i', al_wrap((11 + al_wrap((Sc * ConstK))))]],
                St
            );
        false ->
            xa_air_h2l_emit_fresh(
                Ety,
                "l.loadx",
                [
                    ['imm-type', Ety],
                    XOp,
                    UiOp,
                    [
                        'imm-i',
                        case (Sc =:= 8) of
                            true -> 1;
                            false -> Sc
                        end
                    ],
                    ['imm-i', 11]
                ],
                St
            )
    end.

%% Lower an element read of a packed typed vector inline: fixnum index, unsigned bounds check
%% against count at +3, raw element load at +11. Float elements ('f64/'f32) join unboxed into
%% `f64-unbox-map`; narrow integers ('i32/'u8) sign/zero-extend directly to fixnums without an
%% overflow branch.
xa_air_h2l_emit_tvec_ref(Ek, Rtn, XOp, IOp, Known, ConstK, KnownFix, Inb, Dst, Facts, Attrs, St) ->
    case (al_truthy(Inb) andalso
        al_truthy(Known) andalso
        (not (ConstK =:= nil orelse ConstK =:= [])) andalso
        ((not (Ek =:= i64)) orelse al_truthy(xa_sb_has_p(Dst, xa_air_h2l_st_elideu64(St))))) of
        true ->
            Er = xa_air_h2l_tvec_load_raw(Ek, XOp, nil, ConstK, St),
            case (Ek =:= i64) of
                true -> xa_word_u64_put_map(Dst, al_car(Er), true, al_cdr(Er));
                false -> case (Ek =:= f64) of
                    true -> al_cdr(xa_air_h2l_box_f64_to(al_car(Er), Dst, Facts, Attrs, al_cdr(Er)));
                    false -> case (Ek =:= f32) of
                        true -> Wr = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", [[var, al_car(Er)]], al_cdr(Er)),
                        al_cdr(xa_air_h2l_box_f64_to(al_car(Wr), Dst, Facts, Attrs, al_cdr(Wr)));
                        false -> Extop = case (Ek =:= u8) of
                            true -> "l.zext";
                            false -> "l.sext"
                        end,
                        Xr = xa_air_h2l_emit_fresh("i64", Extop, [['imm-type', "i64"], [var, al_car(Er)]], al_cdr(Er)),
                        Sr = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Xr)], ['imm-i', 3]], al_cdr(Xr)),
                        xa_air_h2l_emit_dst(Dst, "val", "l.fix.word", [[var, al_car(Sr)]], [["tag0", true]], al_cdr(Sr))
                    end
                end
            end;
        false -> xa_air_h2l_emit_tvec_ref_chk(Ek, Rtn, XOp, IOp, Known, ConstK, KnownFix, Inb, Dst, Facts, Attrs, St)
    end.

%% Finish the checked element read once the raw lane value `er` has been loaded.
% local
xa_air_h2l_tvec_ref_finish(Ek, Rtn, XOp, IOp, Er, Sblk, Jblk, Src, Dst, Facts, Attrs, St) ->
    case al_truthy(xa_air_h2l_tvec_float_p(Ek)) of
        true -> Fr = case (Ek =:= f32) of
            true -> xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", [[var, al_car(Er)]], St);
            false -> al_cons(al_car(Er), St)
        end,
        St4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Fr)], Src), al_cdr(Fr)),
        St5 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St4),
        Svr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', Rtn], XOp, IOp], St5),
        Uvr = xa_air_h2l_emit_fresh(
            "f64",
            "call.rt",
            [['imm-sym', "rt_f64_unbox"], [var, al_car(Svr)]],
            al_cdr(Svr)
        ),
        St6 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Uvr)], Src), al_cdr(Uvr)),
        Fvr = xa_air_h2l_fresh_val(St6),
        St7 = xa_air_h2l_open_blk(Jblk, [[al_car(Fvr), "f64", nil]], nil, al_cdr(Fvr)),
        al_cdr(xa_air_h2l_box_f64_to(al_car(Fvr), Dst, Facts, Attrs, St7));
        false -> case ((Ek =:= i32) orelse (Ek =:= u8)) of
            true -> Extop = case (Ek =:= u8) of
                true -> "l.zext";
                false -> "l.sext"
            end,
            Xr = xa_air_h2l_emit_fresh("i64", Extop, [['imm-type', "i64"], [var, al_car(Er)]], St),
            Sxr = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Xr)], ['imm-i', 3]], al_cdr(Xr)),
            Fwr = xa_air_h2l_emit_fresh_attrs(
                "val",
                "l.fix.word",
                [[var, al_car(Sxr)]],
                [["tag0", true]],
                al_cdr(Sxr)
            ),
            St5_1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Fwr)], Src), al_cdr(Fwr)),
            St6_1 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St5_1),
            Svr_1 = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', Rtn], XOp, IOp], St6_1),
            St7_1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Svr_1)], Src), al_cdr(Svr_1)),
            xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St7_1);
            false -> Sxv = xa_air_h2l_fresh_val(St),
            Ovv = xa_air_h2l_fresh_val(al_cdr(Sxv)),
            S1 = xa_air_h2l_emit(
                [[al_car(Sxv), "i64"], [al_car(Ovv), "b1"]],
                "l.mul.ovf",
                [[var, al_car(Er)], ['imm-i', 8]],
                nil,
                al_cdr(Ovv)
            ),
            Bro = xa_air_h2l_fresh_blk(S1),
            St4_1 = begin
                _Th1 = al_cdr(Bro),
                _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ovv), Sblk, nil, al_car(Bro), nil, Src), _Th1),
                xa_air_h2l_open_blk(al_car(Bro), nil, nil, _Th2)
            end,
            Fwr_1 = xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", [[var, al_car(Sxv)]], [["tag0", true]], St4_1),
            St5_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Fwr_1)], Src), al_cdr(Fwr_1)),
            St6_2 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St5_2),
            Svr_2 = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', Rtn], XOp, IOp], St6_2),
            St7_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Svr_2)], Src), al_cdr(Svr_2)),
            xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St7_2)
        end
    end.

%% Emit the checked form of a typed element read (`xa-air-h2l-emit-tvec-ref`), skipping the bounds comparison when
%% `inb` proves the constant index in range; a read whose every failing check raises takes the call-free trap form.
xa_air_h2l_emit_tvec_ref_chk(Ek, Rtn, XOp, IOp, Known, ConstK, KnownFix, Inb, Dst, Facts, Attrs, St) ->
    case al_truthy(xa_air_h2l_tvec_trap_p(Ek, Rtn, Known, Attrs, Dst, St)) of
        true ->
            xa_air_h2l_emit_tvec_ref_trap(
                Ek,
                Rtn,
                XOp,
                IOp,
                Known,
                ConstK,
                KnownFix,
                Inb,
                Dst,
                Facts,
                Attrs,
                St
            );
        false ->
            xa_air_h2l_emit_tvec_ref_join(
                Ek,
                Rtn,
                XOp,
                IOp,
                Known,
                ConstK,
                KnownFix,
                Inb,
                Dst,
                Facts,
                Attrs,
                St
            )
    end.

%% True when every failing check of a typed element read raises (an explicit `rt_b_*_vec_ref`, or `at` on a proven
%% receiver) and no lane needs a returning call: an i64 lane outside the fixnum range boxes through `rtn` unless
%% `fxuse` proves an `h.fx.*` consumer or `elide-u64` elides the box for a `u64` consumer.
% local
xa_air_h2l_tvec_trap_p(Ek, Rtn, Known, Attrs, Dst, St) ->
    case ((not (Ek =:= i64)) orelse
        (not al_null(xa_air_v_get_attr(Attrs, "fxuse"))) orelse
        al_truthy(xa_sb_has_p(Dst, xa_air_h2l_st_elideu64(St)))) of
        true ->
            case Known of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not (Rtn =:= "rt_b_at"))
            end;
        false -> nil
    end.

%% Typed element read whose slow path only raises: a bad index reaches the shared `bounds` trap (the readers' own
%% error), a negative one is rebased in a cold block, and a wrong receiver re-runs `rtn` in a never-returning block.
%% An `inb` of `'var` (a variable index the vector shape facts proved within `[0, count)`) drops only the bounds
%% comparison: the receiver and fixnum index checks stay.
xa_air_h2l_emit_tvec_ref_trap(Ek, Rtn, XOp, IOp, Known, ConstK, KnownFix, Inb, Dst, Facts, Attrs, St) ->
    Src = xa_air_h2l_st_src(St),
    Brg = xa_air_h2l_fresh_blk(St),
    Gblk = al_car(Brg),
    Bce = case case al_truthy(Inb) of true -> (not (ConstK =:= nil orelse ConstK =:= [])); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Inb =:= var) of true -> KnownFix; false -> nil end
    end,
    Brt = case al_truthy(Bce) of
        true -> al_cons(nil, al_cdr(Brg));
        false -> xa_air_h2l_ensure_type_trap_blk("bounds", Src, al_cdr(Brg))
    end,
    Tblk = al_car(Brt),
    St1 = case al_truthy(Known) of
        true -> al_cdr(Brt);
        false -> xa_air_h2l_emit_subtag_guard(XOp, xa_air_h2l_tvec_subtag(Ek), Gblk, Src, al_cdr(Brt))
    end,
    St2 = case ((not (ConstK =:= nil orelse ConstK =:= [])) orelse al_truthy(KnownFix)) of
        true -> St1;
        false -> xa_air_h2l_emit_fix_guard(IOp, Tblk, Src, St1)
    end,
    Cr = case ((ConstK =:= nil orelse ConstK =:= []) andalso (Inb =:= var)) of
        true -> xa_air_h2l_tvec_vidx_inb(Ek, IOp, Src, St2);
        false -> case (ConstK =:= nil orelse ConstK =:= []) of
            true -> xa_air_h2l_tvec_vidx_chk(Ek, XOp, IOp, Tblk, Src, St2);
            false -> case (not al_truthy(Inb)) of
                true -> xa_air_h2l_tvec_cidx_chk(ConstK, XOp, Tblk, Src, St2);
                false -> case al_truthy(Known) of
                    true -> nil;
                    false -> Brl = xa_air_h2l_fresh_blk(St2),
                    [al_car(Brl) | al_cons(nil, xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(Brl), nil, Src), al_cdr(Brl)))]
                end
            end
        end
    end,
    St3 = case (Cr =:= nil orelse Cr =:= []) of
        true -> St2;
        false ->
            S0 = case al_truthy(Bce) of
                true -> al_cdr(al_cdr(Cr));
                false -> xa_air_h2l_finish_local_trap_blk("bounds", Tblk, Src, al_cdr(al_cdr(Cr)))
            end,
            S1 = case al_truthy(Known) of
                true -> S0;
                false -> xa_air_h2l_tvec_emit_trap_blk(Gblk, Rtn, XOp, IOp, Src, S0)
            end,
            xa_air_h2l_open_blk(
                al_car(Cr),
                case al_null(al_nth(1, Cr)) of
                    true -> nil;
                    false -> [[al_nth(1, Cr), "i64", nil]]
                end,
                nil,
                S1
            )
    end,
    UiOp = case ((not (Cr =:= nil orelse Cr =:= [])) andalso (not al_null(al_nth(1, Cr)))) of
        true -> [var, al_nth(1, Cr)];
        false -> nil
    end,
    Er = xa_air_h2l_tvec_load_raw(Ek, XOp, UiOp, ConstK, St3),
    xa_air_h2l_tvec_ref_finish_tr(Ek, Er, Dst, Facts, Attrs, al_cdr(Er)).

%% Bounds check of a variable fixnum index: below the count, or negative and rebased by `+ n` in a cold block, it
%% enters the load block, else the `bounds` trap `tblk`. An 8-byte lane compares the tagged bits against `n << 3` and
%% passes them on as the byte offset. Leaves no block open; returns `(load-blk index-param . st)`.
% local
xa_air_h2l_tvec_vidx_chk(Ek, XOp, IOp, Tblk, Src, St) ->
    BitsP = xa_air_h2l_tvec_bits_idx_p(Ek),
    Wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", [IOp], St),
    Sr = case al_truthy(BitsP) of
        true -> Wir;
        false -> xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Wir)], ['imm-i', 3]], al_cdr(Wir))
    end,
    Lr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], XOp, ['imm-i', 3]], al_cdr(Sr)),
    L8r = case al_truthy(BitsP) of
        true -> xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Lr)], ['imm-i', 3]], al_cdr(Lr));
        false -> Lr
    end,
    Cr = xa_air_h2l_emit_fresh("b1", "l.ult", [[var, al_car(Sr)], [var, al_car(L8r)]], al_cdr(L8r)),
    Brl = xa_air_h2l_fresh_blk(al_cdr(Cr)),
    Brn = xa_air_h2l_fresh_blk(al_cdr(Brl)),
    St1 = begin
        _Th1 = al_cdr(Brn),
        _Th2 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(al_car(Cr), al_car(Brl), [al_car(Sr)], al_car(Brn), nil, Src),
            _Th1
        ),
        xa_air_h2l_open_blk(al_car(Brn), nil, ["cold"], _Th2)
    end,
    Ur = case al_truthy(BitsP) of
        true -> xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Wir)], ['imm-i', 3]], St1);
        false -> al_cons(al_car(Sr), St1)
    end,
    Ar = xa_air_h2l_emit_fresh("i64", "l.add", [[var, al_car(Ur)], [var, al_car(Lr)]], al_cdr(Ur)),
    C2r = xa_air_h2l_emit_fresh("b1", "l.ult", [[var, al_car(Ar)], [var, al_car(Lr)]], al_cdr(Ar)),
    Pxr = case al_truthy(BitsP) of
        true -> xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Ar)], ['imm-i', 3]], al_cdr(C2r));
        false -> al_cons(al_car(Ar), al_cdr(C2r))
    end,
    St2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_car(C2r), al_car(Brl), [al_car(Pxr)], Tblk, nil, Src),
        al_cdr(Pxr)
    ),
    Pr = xa_air_h2l_fresh_val(St2),
    [al_car(Brl) | al_cons(al_car(Pr), al_cdr(Pr))].

%% Variable fixnum index proven within `[0, count)`: enter the load block with no comparison, passing the tagged bits
%% for an 8-byte lane (already the byte offset) or the untagged index otherwise. Leaves no block open; returns
%% `(load-blk index-param . st)` like `xa-air-h2l-tvec-vidx-chk`.
% local
xa_air_h2l_tvec_vidx_inb(Ek, IOp, Src, St) ->
    Wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", [IOp], St),
    Sr = case al_truthy(xa_air_h2l_tvec_bits_idx_p(Ek)) of
        true -> Wir;
        false -> xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Wir)], ['imm-i', 3]], al_cdr(Wir))
    end,
    Brl = xa_air_h2l_fresh_blk(al_cdr(Sr)),
    St1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(Brl), [al_car(Sr)], Src), al_cdr(Brl)),
    Pr = xa_air_h2l_fresh_val(St1),
    [al_car(Brl) | al_cons(al_car(Pr), al_cdr(Pr))].

%% Bounds check of a constant non-negative index (past the count it branches to `tblk`). Leaves no block open;
%% returns `(load-blk nil . st)`.
% local
xa_air_h2l_tvec_cidx_chk(ConstK, XOp, Tblk, Src, St) ->
    Lr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], XOp, ['imm-i', 3]], St),
    Cr = xa_air_h2l_emit_fresh("b1", "l.ult", [['imm-i', ConstK], [var, al_car(Lr)]], al_cdr(Lr)),
    Brl = xa_air_h2l_fresh_blk(al_cdr(Cr)),
    [al_car(Brl) | al_cons(nil, xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Cr), al_car(Brl), nil, Tblk, nil, Src), al_cdr(Brl)))].

%% Cold block `tblk` of a failed receiver guard: `rtn` on the original operands raises the exact type error.
% local
xa_air_h2l_tvec_emit_trap_blk(Tblk, Rtn, XOp, IOp, Src, St) ->
    xa_air_h2l_close_trap_call(Rtn, XOp, IOp, Src, xa_air_h2l_open_blk(Tblk, nil, ["cold"], St)).

%% Close the open cold block with `rtn x i`, a runtime reader call on operands it rejects (it raises and never
%% returns), then `unreachable`. Shared by the typed-vector and string reads.
xa_air_h2l_close_trap_call(Rtn, XOp, IOp, Src, St) ->
    Cr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', Rtn], XOp, IOp], St),
    xa_air_h2l_close_blk(xa_air_mk_term("unreachable", nil, Src, nil), al_cdr(Cr)).

%% Finish a trap-form read in its load block: floats join the unboxed-f64 map, i32/u8 lanes become `tag0`
%% fixnums directly in `dst`, and fixnum-consumed i64 lanes check 61-bit range with `l.mul.ovf` and trap `int`.
% local
xa_air_h2l_tvec_ref_finish_tr(Ek, Er, Dst, Facts, Attrs, St) ->
    case (Ek =:= f64) of
        true -> al_cdr(xa_air_h2l_box_f64_to(al_car(Er), Dst, Facts, Attrs, St));
        false -> case (Ek =:= f32) of
            true -> Wr = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", [[var, al_car(Er)]], St),
            al_cdr(xa_air_h2l_box_f64_to(al_car(Wr), Dst, Facts, Attrs, al_cdr(Wr)));
            false -> case ((Ek =:= i64) andalso al_truthy(xa_sb_has_p(Dst, xa_air_h2l_st_elideu64(St)))) of
                true -> xa_word_u64_put_map(Dst, al_car(Er), true, St);
                false -> case (Ek =:= i64) of
                    true -> Src = xa_air_h2l_st_src(St),
                    Brt = xa_air_h2l_ensure_type_trap_blk("int", Src, St),
                    Itblk = al_car(Brt),
                    Sxv = xa_air_h2l_fresh_val(al_cdr(Brt)),
                    Ovv = xa_air_h2l_fresh_val(al_cdr(Sxv)),
                    S1 = xa_air_h2l_emit(
                        [[al_car(Sxv), "i64"], [al_car(Ovv), "b1"]],
                        "l.mul.ovf",
                        [[var, al_car(Er)], ['imm-i', 8]],
                        nil,
                        al_cdr(Ovv)
                    ),
                    Bro = xa_air_h2l_fresh_blk(S1),
                    S2 = xa_air_h2l_close_blk(
                        xa_air_h2l_br_term(al_car(Ovv), Itblk, nil, al_car(Bro), nil, Src),
                        al_cdr(Bro)
                    ),
                    S3 = xa_air_h2l_finish_local_trap_blk("int", Itblk, Src, S2),
                    S4 = xa_air_h2l_open_blk(al_car(Bro), nil, nil, S3),
                    S5 = xa_air_h2l_emit_dst(Dst, "val", "l.fix.word", [[var, al_car(Sxv)]], [["tag0", true]], S4),
                    xa_air_h2l_st_set_kinds(S5, xa_sb_put(Dst, "fix", xa_air_h2l_st_kmap(S5)), xa_air_h2l_st_dkmap(S5));
                    false -> Xr = xa_air_h2l_emit_fresh(
                        "i64",
                        case (Ek =:= u8) of
                            true -> "l.zext";
                            false -> "l.sext"
                        end,
                        [['imm-type', "i64"], [var, al_car(Er)]],
                        St
                    ),
                    Sr = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Xr)], ['imm-i', 3]], al_cdr(Xr)),
                    xa_air_h2l_emit_dst(Dst, "val", "l.fix.word", [[var, al_car(Sr)]], [["tag0", true]], al_cdr(Sr))
                end
            end
        end
    end.

%% Checked typed element read whose slow path may return (an i64 lane, or `at` on an unproven receiver): every
%% failing check calls `rtn` in one cold block that rejoins the fast path's result.
xa_air_h2l_emit_tvec_ref_join(Ek, Rtn, XOp, IOp, Known, ConstK, KnownFix, Inb, Dst, Facts, Attrs, St) ->
    Src = xa_air_h2l_st_src(St),
    Brs = xa_air_h2l_fresh_blk(St),
    Sblk = al_car(Brs),
    Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
    Jblk = al_car(Brj),
    St1 = case al_truthy(Known) of
        true -> al_cdr(Brj);
        false -> xa_air_h2l_emit_subtag_guard(XOp, xa_air_h2l_tvec_subtag(Ek), Sblk, Src, al_cdr(Brj))
    end,
    St2 = case ((not (ConstK =:= nil orelse ConstK =:= [])) orelse al_truthy(KnownFix)) of
        true -> St1;
        false -> xa_air_h2l_emit_fix_guard(IOp, Sblk, Src, St1)
    end,
    BitsP = case (ConstK =:= nil orelse ConstK =:= []) of
        true ->
            xa_air_h2l_tvec_bits_idx_p(Ek);
        false -> nil
    end,
    Uir = case (not (ConstK =:= nil orelse ConstK =:= [])) of
        true -> al_cons(['imm-i', ConstK], St2);
        false ->
            Wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", [IOp], St2),
            Sr = case al_truthy(BitsP) of
                true -> Wir;
                false -> xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Wir)], ['imm-i', 3]], al_cdr(Wir))
            end,
            al_cons([var, al_car(Sr)], al_cdr(Sr))
    end,
    UiOp = al_car(Uir),
    Bce = case case al_truthy(Inb) of true -> (not (ConstK =:= nil orelse ConstK =:= [])); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (Inb =:= var)
    end,
    St3 = case al_truthy(Bce) of
        true -> al_cdr(Uir);
        false ->
            Lr0 = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], XOp, ['imm-i', 3]], al_cdr(Uir)),
            Lr = case al_truthy(BitsP) of
                true -> xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Lr0)], ['imm-i', 3]], al_cdr(Lr0));
                false -> Lr0
            end,
            Bndr = xa_air_h2l_emit_fresh("b1", "l.ult", [UiOp, [var, al_car(Lr)]], al_cdr(Lr)),
            Brf = xa_air_h2l_fresh_blk(al_cdr(Bndr)),
            _Th1 = al_cdr(Brf),
            _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Bndr), al_car(Brf), nil, Sblk, nil, Src), _Th1),
            xa_air_h2l_open_blk(al_car(Brf), nil, nil, _Th2)
    end,
    Er = xa_air_h2l_tvec_load_raw(Ek, XOp, UiOp, ConstK, St3),
    xa_air_h2l_tvec_ref_finish(Ek, Rtn, XOp, IOp, Er, Sblk, Jblk, Src, Dst, Facts, Attrs, al_cdr(Er)).

%% Unbox/validate lane value `x` for packed setter of kind `ek` and emit `l.storex`. For 8-byte lanes (`f64`/`i64`),
%% `i-var` holds the tagged fixnum bits (byte offset, scale 1) matching `xa-air-h2l-tvec-load-raw`.
% local
xa_air_h2l_emit_packed_set_store(Ek, V, IVar, X, KnownX, Fail, Src, St) ->
    Ty = xa_air_h2l_tvec_ety(Ek),
    Sc0 = xa_air_h2l_tvec_scale(Ek),
    Sc = case (Sc0 =:= 8) of
        true -> 1;
        false -> Sc0
    end,
    case al_truthy(xa_air_h2l_tvec_float_p(Ek)) of
        true -> Fr = xa_air_h2l_unbox_f64_chk(X, KnownX, Fail, Src, St),
        Lane = case (Ek =:= f32) of
            true -> xa_air_h2l_emit_fresh("f32", "l.cvt.f32.f64", [[var, al_car(Fr)]], al_cdr(Fr));
            false -> Fr
        end,
        xa_air_h2l_emit_facts(
            nil,
            "l.storex",
            [['imm-type', Ty], V, [var, IVar], ['imm-i', Sc], ['imm-i', 11], [var, al_car(Lane)]],
            nil,
            nil,
            al_cdr(Lane)
        );
        false -> case ((Ek =:= i64) andalso
            (xa_air_v_op_tag(X) =:= var) andalso
            al_truthy(xa_sb_has_p(xa_air_v_op_arg1(X), xa_air_h2l_st_elideu64(St))) andalso
            (not al_null(xa_word_u64_lookup_signed(X, St)))) of
            true -> xa_air_h2l_emit_facts(
                nil,
                "l.storex",
                [
                    ['imm-type', Ty],
                    V,
                    [var, IVar],
                    ['imm-i', Sc],
                    ['imm-i', 11],
                    [var, xa_word_u64_lookup_signed(X, St)]
                ],
                nil,
                nil,
                St
            );
            false -> S6 = case al_truthy(KnownX) of
                true -> St;
                false -> xa_air_h2l_emit_fix_guard(X, Fail, Src, St)
            end,
            Xw = xa_air_h2l_emit_fresh("i64", "l.val.bits", [X], S6),
            Raw = xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Xw)], ['imm-i', 3]], al_cdr(Xw)),
            Lane_1 = case (Ek =:= u8) of
                true -> Ok = xa_air_h2l_guard("l.ule", [[var, al_car(Raw)], ['imm-i', 255]], Fail, Src, al_cdr(Raw)),
                xa_air_h2l_emit_fresh("i8", "l.trunc", [['imm-type', "i8"], [var, al_car(Raw)]], Ok);
                false -> case (Ek =:= i32) of
                    true -> _Th1 = xa_air_h2l_guard("l.ge", [[var, al_car(Raw)], ['imm-i', -2147483648]], Fail, Src, al_cdr(Raw)),
                    _Th2 = xa_air_h2l_guard("l.le", [[var, al_car(Raw)], ['imm-i', 2147483647]], Fail, Src, _Th1),
                    xa_air_h2l_emit_fresh("i32", "l.trunc", [['imm-type', "i32"], [var, al_car(Raw)]], _Th2);
                    false -> Raw
                end
            end,
            xa_air_h2l_emit_facts(
                nil,
                "l.storex",
                [['imm-type', Ty], V, [var, IVar], ['imm-i', Sc], ['imm-i', 11], [var, al_car(Lane_1)]],
                nil,
                nil,
                al_cdr(Lane_1)
            )
        end
    end.

%% Inline certified affine packed vector setters (`rt_fbip_{i64,f64,i32,f32,u8}_vec_set`).
%% Checks sandbox != 2, subtag (skipped if `known-v`), in-place ownership via `rt_w1d_vec_writable` (the nursery or
%% current arena, or old space outside arenas: the exact test the FBIP routines apply, so large vectors stay inline;
%% expanded inline on x86-64, zero privileged TC slot reads in user AIR!), non-negative in-bounds fixnum index, and raw
%% lane value (consuming `f64-unbox-map` directly for f64/f32 so box allocation is elided). For 8-byte lanes (`i64`/`f64`),
%% checks the tagged fixnum bits directly against `len << 3` and stores with scale 1, sharing the exact bounds expression
%% and byte offset with `i64-vec-ref`/`f64-vec-ref`. Cold slow path re-boxes elided f64 if needed and delegates to the
%% full FBIP routine for frozen/sandboxed/negative-index/fixnum-to-f64/error cases.
xa_air_h2l_emit_packed_set(Ek, Args, KnownV, KnownI, KnownX, Dst, St) ->
    V = al_nth(1, Args),
    Idx = al_nth(2, Args),
    X = al_nth(3, Args),
    UvX = case al_truthy(xa_air_h2l_tvec_float_p(Ek)) of
        true -> xa_air_h2l_lookup_unboxed_f64(X, St);
        false -> nil
    end,
    U64X = case ((Ek =:= i64) andalso
        (xa_air_v_op_tag(X) =:= var) andalso
        al_truthy(xa_sb_has_p(xa_air_v_op_arg1(X), xa_air_h2l_st_elideu64(St)))) of
        true -> xa_word_u64_lookup_signed(X, St);
        false -> nil
    end,
    BitsP = xa_air_h2l_tvec_bits_idx_p(Ek),
    Src = xa_air_h2l_st_src(St),
    Slow = xa_air_h2l_fresh_blk(St),
    Fail = al_car(Slow),
    Join = xa_air_h2l_fresh_blk(al_cdr(Slow)),
    Sb = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [['imm-type', "i64"], ['imm-sym', "sandbox"]],
        al_cdr(Join)
    ),
    S0 = xa_air_h2l_guard("l.ne", [[var, al_car(Sb)], ['imm-i', 2]], Fail, Src, al_cdr(Sb)),
    S1 = case al_truthy(KnownV) of
        true -> S0;
        false -> xa_air_h2l_emit_subtag_guard(V, xa_air_h2l_tvec_subtag(Ek), Fail, Src, S0)
    end,
    Vw = xa_air_h2l_emit_fresh("i64", "l.val.bits", [V], S1),
    Obj = xa_air_h2l_emit_fresh("i64", "l.sub", [[var, al_car(Vw)], ['imm-i', 5]], al_cdr(Vw)),
    Owner = xa_air_h2l_emit_fresh(
        "i64",
        "call.rt",
        [['imm-sym', "rt_w1d_vec_writable"], [var, al_car(Obj)]],
        al_cdr(Obj)
    ),
    S3 = xa_air_h2l_guard("l.ne", [[var, al_car(Owner)], ['imm-i', 0]], Fail, Src, al_cdr(Owner)),
    S4 = case al_truthy(KnownI) of
        true -> S3;
        false -> xa_air_h2l_emit_fix_guard(Idx, Fail, Src, S3)
    end,
    Iw = xa_air_h2l_emit_fresh("i64", "l.val.bits", [Idx], S4),
    I = case al_truthy(BitsP) of
        true -> Iw;
        false -> xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Iw)], ['imm-i', 3]], al_cdr(Iw))
    end,
    Lenr0 = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], V, ['imm-i', 3]], al_cdr(I)),
    Lenr = case al_truthy(BitsP) of
        true -> xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Lenr0)], ['imm-i', 3]], al_cdr(Lenr0));
        false -> Lenr0
    end,
    S5 = xa_air_h2l_guard("l.ult", [[var, al_car(I)], [var, al_car(Lenr)]], Fail, Src, al_cdr(Lenr)),
    S7 = xa_air_h2l_emit_packed_set_store(
        Ek,
        V,
        al_car(I),
        X,
        case KnownX of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                (not (UvX =:= nil orelse UvX =:= []))
        end,
        Fail,
        Src,
        S5
    ),
    S8 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(Join), [xa_air_v_op_arg1(V)], Src), S7),
    S9 = xa_air_h2l_open_blk(Fail, nil, ["cold"], S8),
    Ret = case (not (UvX =:= nil orelse UvX =:= [])) of
        true -> Bx = xa_air_h2l_box_f64_to(UvX, nil, nil, nil, S9),
        xa_air_h2l_emit_fresh("val", "call.rt", [al_nth(0, Args), V, Idx, [var, al_car(Bx)]], al_cdr(Bx));
        false -> case (not (U64X =:= nil orelse U64X =:= [])) of
            true -> Bx_1 = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', "rt_w1d_i64_to_val"], [var, U64X]], S9),
            xa_air_h2l_emit_fresh(
                "val",
                "call.rt",
                [al_nth(0, Args), V, Idx, [var, al_car(Bx_1)]],
                al_cdr(Bx_1)
            );
            false -> xa_air_h2l_emit_fresh("val", "call.rt", Args, S9)
        end
    end,
    S10 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(Join), [al_car(Ret)], Src), al_cdr(Ret)),
    xa_air_h2l_open_blk(al_car(Join), [[Dst, "val", nil]], nil, S10).

%% Reserved data-kinds key of the certificate table (a leading space keeps it apart from every legal data name).
xa_air_wproof_tbl_key() ->
    " wproof".

%% Certificate table (function name -> entry) that `data-kinds` carries, or nil when the module has none.
xa_air_wproof_tbl(Dk) ->
    case (Dk =:= nil orelse Dk =:= []) of
        true -> nil;
        false -> xa_sb_get_val(xa_air_wproof_tbl_key(), Dk)
    end.

%% Name of the guard-free twin of function `nm`.
xa_air_wproof_twin_name(Nm) ->
    ("__air_u_" ++ Nm).

%% True for a worker symbol only a certified direct call may name: a twin (`__air_u_`) or an unchecked f64 worker.
xa_air_wproof_worker_sym_p(S) ->
    case is_list(S) of
        true ->
            case string_eq_at(S, 0, "__air_u_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    string_eq_at(S, 0, "__air_lamu_")
            end;
        false -> nil
    end.

%% Checked same-rep partner of worker symbol `s` (a twin's `<name>`, the raw-only `__air_lam_<name>_f64` of an
%% unchecked f64 worker), else nil.
xa_air_wproof_partner(S) ->
    case (not is_list(S)) of
        true -> nil;
        false -> case al_truthy(string_eq_at(S, 0, "__air_u_")) of
            true -> al_sub(S, 8, al_len(S));
            false -> case al_truthy(string_eq_at(S, 0, "__air_lamu_")) of
                true -> ("__air_lam_" ++ al_sub(S, 11, al_len(S)));
                false -> nil
            end
        end
    end.

%% True when `n` is a canonical constant `K` the schema and the Pillar C arithmetic bound both accept.
xa_air_wproof_k_ok_p(N) ->
    xa_air_lin_ok_p(N).

%% True when `c` is a peer coefficient `1 <= C <= 2^16`.
xa_air_wproof_c_ok_p(C) ->
    case al_truthy(xa_air_lin_ok_p(C)) of true -> ((C >= 1) andalso (C =< 65536)); false -> nil end.

%% Insert `(k . c)` into the index-sorted term list `ts` (merging an equal index, dropping a zero sum); `acc` holds
%% the passed smaller terms in reverse.
xa_air_wproof_ins_term(K, C, Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> xa_rev_prepend(Acc, [al_cons(K, C)]);
        false -> case (al_car(al_car(Ts)) == K) of
            true -> Nc = (C + al_cdr(al_car(Ts))),
            case (Nc == 0) of
                true -> xa_rev_prepend(Acc, al_cdr(Ts));
                false -> xa_rev_prepend(Acc, al_cons(al_cons(K, Nc), al_cdr(Ts)))
            end;
            false -> case (K < al_car(al_car(Ts))) of
                true -> xa_rev_prepend(Acc, al_cons(al_cons(K, C), Ts));
                false -> xa_air_wproof_ins_term(K, C, al_cdr(Ts), al_cons(al_car(Ts), Acc))
            end
        end
    end.

%% Terms `ts` renamed through `ren` (root -> index; nil keeps indices) and sorted, or 'bad for an unmapped root or a
%% coefficient outside the Pillar C bound.
xa_air_wproof_canon_loop(Ts, Ren, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false ->
            K0 = al_car(al_car(Ts)),
            K = case (Ren =:= nil orelse Ren =:= []) of
                true -> K0;
                false -> xa_sb_get_val(K0, Ren)
            end,
            C = al_cdr(al_car(Ts)),
            case ((not is_number(K)) orelse (not al_truthy(xa_air_lin_ok_p(C)))) of
                true -> bad;
                false -> xa_air_wproof_canon_loop(al_cdr(Ts), Ren, xa_air_wproof_ins_term(K, C, Acc, nil))
            end
    end.

%% Pillar C canonical form of normal form `e` (`(c0 . ((root . c) ...))`) after renaming roots through the peer map
%% `ren` and sorting the terms by index: nil when a root has no peer or a constant or coefficient leaves the
%% xa-air-lin-ok-p bound. Two facts are equal exactly when their canonical forms are `equal`.
xa_air_wproof_lin_canon(E, Ren) ->
    case ((E =:= nil orelse E =:= []) orelse (not al_truthy(xa_air_lin_ok_p(al_car(E))))) of
        true -> nil;
        false ->
            Ts = xa_air_wproof_canon_loop(al_cdr(E), Ren, nil),
            case (Ts =:= bad) of
                true -> nil;
                false -> al_cons(al_car(E), Ts)
            end
    end.

%% Coefficient of `root` in the Pillar C term list `ts`, 0 when absent.
xa_air_wproof_coef(Root, Ts) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> 0;
        false -> case (al_car(al_car(Ts)) =:= Root) of
            true -> al_cdr(al_car(Ts));
            false -> xa_air_wproof_coef(Root, al_cdr(Ts))
        end
    end.

%% Peer terms of `len(r) = sign*(rest)` for the solved position `i`: each other root of `ts` mapped to its argument
%% position through `pos` with coefficient `sign*c` (which must be a valid peer coefficient), sorted; 'bad otherwise.
xa_air_wproof_solve_terms(Ts, R, Sign, Pos, I, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false -> case (al_car(al_car(Ts)) =:= R) of
            true -> xa_air_wproof_solve_terms(al_cdr(Ts), R, Sign, Pos, I, Acc);
            false -> J = xa_sb_get_val(al_car(al_car(Ts)), Pos),
            C = (Sign * al_cdr(al_car(Ts))),
            case ((not is_number(J)) orelse (J == I) orelse (not al_truthy(xa_air_wproof_c_ok_p(C)))) of
                true -> bad;
                false -> xa_air_wproof_solve_terms(al_cdr(Ts), R, Sign, Pos, I, xa_air_wproof_ins_term(J, C, Acc, nil))
            end
        end
    end.

%% Fact `(i . (K . terms))` the exact relation `d = 0` (a normal form over length roots) gives the parameter at
%% position `i` whose argument root is `r`, peers mapped through `pos` (root -> first position): solvable only when
%% `r` has coefficient +-1, every peer coefficient is in `1 .. 2^16`, at most 4 peers, and `K >= 0` without peers.
xa_air_wproof_solve_at(D, R, I, Pos) ->
    A = xa_air_wproof_coef(R, al_cdr(D)),
    case (not ((A == 1) orelse (A == -1))) of
        true -> nil;
        false ->
            Sign = case (A == 1) of
                true -> -1;
                false -> 1
            end,
            K = (Sign * al_car(D)),
            Cn = xa_air_wproof_solve_terms(al_cdr(D), R, Sign, Pos, I, nil),
            case (Cn =:= bad) of
                true -> nil;
                false -> case (not al_truthy(xa_air_wproof_k_ok_p(K))) of
                    true -> nil;
                    false -> case ((Cn =:= nil orelse Cn =:= []) andalso (K < 0)) of
                        true -> nil;
                        false -> case (xa_list_len(Cn) > 4) of
                            true -> nil;
                            false -> [I | al_cons(K, Cn)]
                        end
                    end
                end
            end
    end.

%% Member test of a canonical `(I . canon)` fact in `fs`.
xa_air_wproof_fact_mem_p(F, Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_car(Fs) =:= F) of
            true -> true;
            false -> xa_air_wproof_fact_mem_p(F, al_cdr(Fs))
        end
    end.

%% Facts of `a` that `b` also holds, in `a`'s order.
xa_air_wproof_facts_and(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_air_wproof_fact_mem_p(al_car(A), B)) of
            true -> xa_air_wproof_facts_and(al_cdr(A), B, al_cons(al_car(A), Acc));
            false -> xa_air_wproof_facts_and(al_cdr(A), B, Acc)
        end
    end.

%% True when every fact of `need` is in `have`.
xa_air_wproof_facts_sub_p(Need, Have) ->
    case (Need =:= nil orelse Need =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_wproof_fact_mem_p(al_car(Need), Have)) of
            true -> xa_air_wproof_facts_sub_p(al_cdr(Need), Have);
            false -> nil
        end
    end.

%% `fs` with each fact of `xs` it lacks appended (at most 16 facts are kept).
xa_air_wproof_facts_union(Fs, Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (xa_list_len(Fs) >= 16)) of
        true -> Fs;
        false -> case al_truthy(xa_air_wproof_fact_mem_p(al_car(Xs), Fs)) of
            true -> xa_air_wproof_facts_union(Fs, al_cdr(Xs));
            false -> xa_air_wproof_facts_union(xa_append_fast(Fs, [al_car(Xs)]), al_cdr(Xs))
        end
    end.

%% Map from each argument root of `roots` (a list, position order) to its first position.
xa_air_wproof_pos_map(Roots, I, Acc) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> Acc;
        false -> case (is_list(al_car(Roots)) andalso (not al_truthy(xa_sb_has_p(al_car(Roots), Acc)))) of
            true -> xa_air_wproof_pos_map(al_cdr(Roots), al_wrap((I + 1)), xa_sb_put(al_car(Roots), I, Acc));
            false -> xa_air_wproof_pos_map(al_cdr(Roots), al_wrap((I + 1)), Acc)
        end
    end.

%% Facts the relation `d = 0` gives every argument position `i..` of `rs` (remaining roots), consed onto `acc`.
xa_air_wproof_solve_rel(D, Rs, I, Pos, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false ->
            F = case is_list(al_car(Rs)) of
                true -> xa_air_wproof_solve_at(D, al_car(Rs), I, Pos);
                false -> nil
            end,
            xa_air_wproof_solve_rel(
                D,
                al_cdr(Rs),
                al_wrap((I + 1)),
                Pos,
                case ((F =:= nil orelse F =:= []) orelse al_truthy(xa_air_wproof_fact_mem_p(F, Acc))) of
                    true -> Acc;
                    false -> al_cons(F, Acc)
                end
            )
    end.

%% Facts every relation of `rels` gives the argument roots `roots` of one site.
xa_air_wproof_solve_rels(Rels, Roots, Pos, Acc) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_wproof_solve_rels(
                al_cdr(Rels),
                Roots,
                Pos,
                xa_air_wproof_solve_rel(al_car(Rels), Roots, 0, Pos, Acc)
            )
    end.

%% True when the relations `d1 = 0` and `d2 = 0` are the same equation (`d1 = d2` or `d1 = -d2` exactly).
xa_air_wproof_rel_eq_p(D1, D2) ->
    case ((D1 =:= nil orelse D1 =:= []) orelse (D2 =:= nil orelse D2 =:= [])) of
        true -> nil;
        false ->
            A = xa_air_lin_sub(D1, D2, 0),
            B = xa_air_lin_sub(D1, xa_air_lin_sub([0], D2, 0), 0),
            (((is_list(A) andalso A =/= []) andalso (al_car(A) == 0) andalso al_null(al_cdr(A))) orelse
                ((is_list(B) andalso B =/= []) andalso (al_car(B) == 0) andalso al_null(al_cdr(B))))
    end.

%% Member test of relation `d` in `ds` (as the same equation).
xa_air_wproof_rel_mem_p(D, Ds) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_wproof_rel_eq_p(D, al_car(Ds))) of
            true -> true;
            false -> xa_air_wproof_rel_mem_p(D, al_cdr(Ds))
        end
    end.

%% Relations of `a` that `b` also holds.
xa_air_wproof_rels_and(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_air_wproof_rel_mem_p(al_car(A), B)) of
            true -> xa_air_wproof_rels_and(al_cdr(A), B, al_cons(al_car(A), Acc));
            false -> xa_air_wproof_rels_and(al_cdr(A), B, Acc)
        end
    end.

%% `a` with each relation of `xs` it lacks appended, keeping at most 16 relations.
xa_air_wproof_rels_union(A, Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (xa_list_len(A) >= 16)) of
        true -> A;
        false -> case (al_null(al_car(Xs)) orelse
            al_null(al_cdr(al_car(Xs))) orelse
            al_truthy(xa_air_wproof_rel_mem_p(al_car(Xs), A))) of
            true -> xa_air_wproof_rels_union(A, al_cdr(Xs));
            false -> xa_air_wproof_rels_union(xa_append_fast(A, [al_car(Xs)]), al_cdr(Xs))
        end
    end.

%% Named fact of canonical form `cn`: `("len-lin" K (C peer) ...)`, peers named through parameter list `ps`, or
%% `("shape" S)` for a `shape` fact.
xa_air_wproof_named_fact(Cn, Ps) ->
    case al_truthy(xa_air_wproof_shape_p(Cn)) of
        true -> ["shape", al_nth(1, Cn)];
        false -> ["len-lin" | al_cons(al_car(Cn), xa_air_wproof_named_terms(al_cdr(Cn), Ps, nil))]
    end.

%% `(C name)` peer terms of canonical terms `ts`, named through parameter list `ps`.
xa_air_wproof_named_terms(Ts, Ps, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_wproof_named_terms(
                al_cdr(Ts),
                Ps,
                al_cons([al_cdr(al_car(Ts)), xa_air_v_param_name(al_nth(al_car(al_car(Ts)), Ps))], Acc)
            )
    end.

%% Refine/check substitution of the instructions `i..n-1` (`h.refine` and `h.check` results map to their source).
xa_air_wproof_subst_insts(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            Src = case ((Op =:= "h.refine") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                true -> xa_air_v_op_arg1(al_car(Args));
                false -> case ((Op =:= "h.check") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    (xa_air_v_op_tag(al_nth(1, Args)) =:= var)) of
                    true -> xa_air_v_op_arg1(al_nth(1, Args));
                    false -> nil
                end
            end,
            xa_air_wproof_subst_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case (is_list(Src) andalso (is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                    true -> xa_sb_put(al_car(al_car(Dsts)), Src, Acc);
                    false -> Acc
                end
            )
    end.

%% Length-read map of the instructions `i..n-1`: result name -> `(root . kind)` by H2L's own read classification.
xa_air_wproof_lenof_insts(Insts, I, N, Subst, Valtbl, Blocks, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Desc = xa_air_h2l_vs_desc(al_str(xa_air_inst_op(Ins)), Ins, Subst, Valtbl, Blocks),
            Kt = case (Desc =:= nil orelse Desc =:= []) of
                true -> nil;
                false -> xa_air_h2l_vs_tag_kt(al_car(Desc))
            end,
            xa_air_wproof_lenof_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Subst,
                Valtbl,
                Blocks,
                case (Kt =:= nil orelse Kt =:= []) of
                    true -> Acc;
                    false -> xa_sb_put(al_car(al_car(xa_air_inst_dsts(Ins))), al_cons(al_nth(1, Desc), Kt), Acc)
                end
            )
    end.

%% `subst` over every block of `blocks` from index `b` (no length-read scan).
% local
xa_air_wproof_scan_subst_blks(Blocks, B, Nb, Subst) ->
    case (B >= Nb) of
        true -> Subst;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_wproof_scan_subst_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_wproof_subst_insts(Insts, 0, al_len(Insts), Subst)
            )
    end.

%% `lenof` over every block of `blocks` from index `b` using precomputed substitution `subst`.
% local
xa_air_wproof_scan_lenof_blks(Blocks, B, Nb, Valtbl, Subst, Lenof) ->
    case (B >= Nb) of
        true -> Lenof;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_wproof_scan_lenof_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Valtbl,
                Subst,
                xa_air_wproof_lenof_insts(Insts, 0, al_len(Insts), Subst, Valtbl, Blocks, Lenof)
            )
    end.

%% Analysis record `(vec fn blocks valtbl subst lenof preds rpo idom ctx ws succs dag-rnv)` of an AIR-H function; the
%% substitution, length map, dense successor vector, and DAG rank vector are computed once before any query.
xa_air_wproof_h_info(Fn) ->
    xa_air_wproof_h_info_opts(Fn, true, true).

%% Exact Pillar C normal form of AIR-H operand `op` in the function of analysis record `fi`, or nil.
xa_air_wproof_h_eval(Fi, Op) ->
    xa_air_lin_eval_stk([[1, Op, 0]], 0, nil, 0, al_at(Fi, 3), al_at(Fi, 2), al_at(Fi, 1), al_at(Fi, 4)).

%% True for a runtime routine that writes no heap memory a witness depends on (the ACR poll `rt_acr_poll` only yields).
xa_air_wproof_safe_rt_p(Cn) ->
    case (Cn =:= "rt_b_len") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_h2l_vs_tlen_rt_p(Cn) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Cn =:= "rt_b_add") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Cn =:= "rt_b_sub") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Cn =:= "rt_b_mul") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Cn =:= "rt_b_num_eq") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Cn =:= "rt_b_lt") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Cn =:= "rt_b_le") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Cn =:= "rt_b_gt") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Cn =:= "rt_b_ge") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Cn =:= "rt_b_at") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case xa_air_h2l_vs_tref_rt_p(Cn) of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case xa_air_wproof_make_rt_p(Cn) of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            ((Cn =:= "rt_add2") orelse
                                                                                                                (Cn =:= "rt_sub2") orelse
                                                                                                                (Cn =:= "rt_mul2") orelse
                                                                                                                (Cn =:= "rt_b_vec_ref") orelse
                                                                                                                (Cn =:= "rt_b_f64_add") orelse
                                                                                                                (Cn =:= "rt_b_f64_sub") orelse
                                                                                                                (Cn =:= "rt_b_f64_mul") orelse
                                                                                                                (Cn =:= "rt_b_f64_div") orelse
                                                                                                                (Cn =:= "rt_acr_poll"))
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

%% True for a packed or plain vector constructor routine whose result has exactly its first argument's length.
xa_air_wproof_make_rt_p(Cn) ->
    ((Cn =:= "rt_b_f64_vec_make") orelse
        (Cn =:= "rt_b_i64_vec_make") orelse
        (Cn =:= "rt_b_f32_vec_make") orelse
        (Cn =:= "rt_b_i32_vec_make") orelse
        (Cn =:= "rt_b_u8_vec_make")).

%% True when AIR-H or AIR-L instruction `ins` cannot invalidate a length relation: no direct, closure or unknown
%% runtime call, no FBIP reuse, and no heap `write` in its op-table effect mask.
xa_air_wproof_safe_inst_p(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Info = xa_air_op_info(Op),
    case (Op =:= "call.rt") of
        true -> case (is_list(Args) andalso Args =/= []) of
            true ->
                case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                    true ->
                        xa_air_wproof_safe_rt_p(al_str(xa_air_v_op_arg1(al_car(Args))));
                    false -> nil
                end;
            false -> nil
        end;
        false -> case ((Op =:= "call") orelse
            (Op =:= "call.u") orelse
            (Op =:= "call.clo") orelse
            (Op =:= "call.ext") orelse
            (Op =:= "h.mv.call")) of
            true -> nil;
            false -> case (Info =:= nil orelse Info =:= []) of
                true -> nil;
                false -> case (not is_number(al_nth(4, Info))) of
                    true -> nil;
                    false -> ((al_nth(4, Info) band 2) =:= 0)
                end
            end
        end
    end.

%% True when instructions `i..n-1` are all kill-free.
xa_air_wproof_safe_insts_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_air_wproof_safe_inst_p(al_at(Insts, I))) of
            true -> xa_air_wproof_safe_insts_p(Insts, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Relations that `br` condition `c-op` having value `truth` establishes on AIR-H: a true `h.num.eq A B` gives the
%% exact `eval(A) - eval(B) = 0` when both sides normalize (exact promoting arithmetic only; `h.fx.*`, `h.eq` and
%% ordered comparisons give none).
xa_air_wproof_h_cond_rels(Fi, COp, Truth) ->
    Ins = case (al_truthy(Truth) andalso (xa_air_v_op_tag(COp) =:= var)) of
        true -> xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(COp), al_at(Fi, 2), al_at(Fi, 1));
        false -> nil
    end,
    case ((Ins =:= nil orelse Ins =:= []) orelse
        (not (al_str(xa_air_inst_op(Ins)) =:= "h.num.eq")) orelse
        (not (xa_list_len(xa_air_inst_args(Ins)) =:= 2))) of
        true -> nil;
        false ->
            Ea = xa_air_wproof_h_eval(Fi, al_nth(0, xa_air_inst_args(Ins))),
            Eb = case (Ea =:= nil orelse Ea =:= []) of
                true -> nil;
                false -> xa_air_wproof_h_eval(Fi, al_nth(1, xa_air_inst_args(Ins)))
            end,
            D = case (Eb =:= nil orelse Eb =:= []) of
                true -> nil;
                false -> xa_air_lin_sub(Ea, Eb, 0)
            end,
            case ((is_list(D) andalso D =/= []) andalso al_pairp(al_cdr(D))) of
                true -> [D];
                false -> nil
            end
    end.

%% Truth value the edge from `br` terminator arguments `targs` into the block named `bname` gives the condition:
%% 't on the true target only, 'f on the false target only, else nil.
xa_air_wproof_edge_truth(Targs, Bname) ->
    case ((not (xa_list_len(Targs) =:= 3)) orelse
        (not (xa_air_v_op_tag(al_nth(1, Targs)) =:= 'blk-ref')) orelse
        (not (xa_air_v_op_tag(al_nth(2, Targs)) =:= 'blk-ref'))) of
        true -> nil;
        false ->
            Tn = al_nth(1, al_nth(1, Targs)),
            Fname = al_nth(1, al_nth(2, Targs)),
            case ((Tn =:= Bname) andalso (not (Fname =:= Bname))) of
                true -> true;
                false -> case ((Fname =:= Bname) andalso (not (Tn =:= Bname))) of
                    true -> f;
                    false -> nil
                end
            end
    end.

%% Relations the edge from block `p` into block `x` establishes (its `br` condition), read by the AIR-L patterns when
%% `lvl` is set and by the AIR-H `h.num.eq` reader otherwise; none unless every witness origin of the condition (its
%% length reads and their operands) reaches the branch kill-free, so a length read before a kill is never current.
xa_air_wproof_edge_rels(Fi, P, X, Lvl) ->
    Blocks = al_at(Fi, 1),
    Term = xa_air_blk_term(al_at(Blocks, P)),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    Tr = case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "br")) of
        true -> xa_air_wproof_edge_truth(Targs, xa_air_blk_name(al_at(Blocks, X)));
        false -> nil
    end,
    Rs = case (Tr =:= nil orelse Tr =:= []) of
        true -> nil;
        false -> case al_truthy(Lvl) of
            true -> xa_air_wproof_l_cond_rels(Fi, al_nth(0, Targs), (Tr =:= true));
            false -> xa_air_wproof_h_cond_rels(Fi, al_nth(0, Targs), (Tr =:= true))
        end
    end,
    case ((is_list(Rs) andalso Rs =/= []) andalso
        al_truthy(xa_air_wproof_ops_kf_p(Fi, Lvl, [al_nth(0, Targs)], P, -1))) of
        true -> Rs;
        false -> nil
    end.

%% Entry relations of block `x` from its predecessors `ps` given the entry relations `ins` (block -> list) of the
%% blocks already walked; 'none when a predecessor is not walked yet (a back edge), else the intersection over every
%% predecessor edge of `in(p)` plus the relation its branch establishes, both dropped when `p` holds a kill (the
%% compared lengths may change before the branch).
xa_air_wproof_preds_rels(Fi, Ps, X, Ins, Lvl, Acc, First) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            case (not maps:is_key(P, Ins)) of
                true -> none;
                false ->
                    Blk = al_at(al_at(Fi, 1), P),
                    Insts = xa_air_blk_insts(Blk),
                    Safe = xa_air_wproof_safe_insts_p(Insts, 0, al_len(Insts)),
                    Out = case al_truthy(Safe) of
                        true -> xa_air_wproof_rels_union(maps:get(P, Ins, nil), xa_air_wproof_edge_rels(Fi, P, X, Lvl));
                        false -> nil
                    end,
                    xa_air_wproof_preds_rels(
                        Fi,
                        al_cdr(Ps),
                        X,
                        Ins,
                        Lvl,
                        case al_truthy(First) of
                            true -> Out;
                            false -> xa_air_wproof_rels_and(Acc, Out, nil)
                        end,
                        nil
                    )
            end
    end.

%% Forward dataflow over the reverse postorder `rpo`: entry relations of every reached block (`in`, block -> list);
%% the entry block and a block entered by an unwalked back edge start with none.
xa_air_wproof_rels_walk(Fi, Rpo, Lvl, Ins) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Ins;
        false ->
            X = al_car(Rpo),
            Ps = maps:get(X, al_at(Fi, 5), nil),
            R = case ((X =:= 0) orelse (Ps =:= nil orelse Ps =:= [])) of
                true -> nil;
                false -> xa_air_wproof_preds_rels(Fi, Ps, X, Ins, Lvl, nil, true)
            end,
            xa_air_wproof_rels_walk(
                Fi,
                al_cdr(Rpo),
                Lvl,
                al_put(Ins, X, case (R =:= none) of
                    true -> nil;
                    false -> R
                end)
            )
    end.

%% W1 relation of the value `r` an AIR-H constructor defines: `len(r) = eval(N)` for `*-vec-make N fill`, `len(r) = k`
%% for a `k`-element `h.vec.new`; nil otherwise.
xa_air_wproof_h_ctor_rel(Fi, R) ->
    Ins = xa_air_h2l_vs_def_inst(R, al_at(Fi, 2), al_at(Fi, 1)),
    Op = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(Ins))
    end,
    Args = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    case (Op =:= "h.vec.new") of
        true -> [(0 - xa_list_len(Args)) | [al_cons(R, 1)]];
        false -> case ((Op =:= "call.rt") andalso
            (xa_list_len(Args) =:= 3) andalso
            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
            al_truthy(xa_air_wproof_make_rt_p(al_str(xa_air_v_op_arg1(al_car(Args)))))) of
            true -> En = xa_air_wproof_h_eval(Fi, al_nth(1, Args)),
            case (En =:= nil orelse En =:= []) of
                true -> nil;
                false -> xa_air_lin_sub([0 | [al_cons(R, 1)]], En, 0)
            end;
            false -> nil
        end
    end.

%% W1 relations of every argument root of `roots` whose constructor and length operands reach the site before
%% instruction `i` of block `b` kill-free.
xa_air_wproof_ctor_rels(Fi, Roots, Lvl, B, I, Acc) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> Acc;
        false ->
            D0 = case (not is_list(al_car(Roots))) of
                true -> nil;
                false -> case al_truthy(Lvl) of
                    true -> xa_air_wproof_l_ctor_rel(Fi, al_car(Roots));
                    false -> xa_air_wproof_h_ctor_rel(Fi, al_car(Roots))
                end
            end,
            D = case ((is_list(D0) andalso D0 =/= []) andalso
                al_truthy(xa_air_wproof_ops_kf_p(Fi, Lvl, [[var, al_car(Roots)]], B, I))) of
                true -> D0;
                false -> nil
            end,
            xa_air_wproof_ctor_rels(
                Fi,
                al_cdr(Roots),
                Lvl,
                B,
                I,
                case (D =:= nil orelse D =:= []) of
                    true -> Acc;
                    false -> xa_air_wproof_rels_union(Acc, [D])
                end
            )
    end.

%% Argument roots of call operands `args` (position order): the substituted SSA name of a `var`, else nil.
xa_air_wproof_arg_roots(Args, Subst, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_wproof_arg_roots(al_cdr(Args), Subst, al_cons(xa_air_h2l_vs_root(al_car(Args), Subst), Acc))
    end.

%% W1/W2 facts at the call in block `b` before instruction `i` (`-1` for terminator), skipping `shape-raw` when
%% `need-shape-p` is nil (the callee has no struct shape needs).
% local
xa_air_wproof_site_facts_opt(Fi, B, I, Args, Ins, Lvl, NeedShapeP) ->
    Insts = xa_air_blk_insts(al_at(al_at(Fi, 1), B)),
    Upto = case (I < 0) of
        true -> al_len(Insts);
        false -> I
    end,
    Roots = xa_air_wproof_arg_roots(Args, al_at(Fi, 3), nil),
    Pos = xa_air_wproof_pos_map(Roots, 0, #{}),
    R0 = case al_truthy(xa_air_wproof_safe_insts_p(Insts, 0, Upto)) of
        true -> maps:get(B, Ins, nil);
        false -> nil
    end,
    Rels = xa_air_wproof_ctor_rels(Fi, Roots, Lvl, B, I, R0),
    Base = xa_air_wproof_solve_rels(Rels, Roots, Pos, nil),
    case al_truthy(NeedShapeP) of
        true -> xa_air_wproof_shape_raw(Fi, Roots, Lvl, B, I, 0, Base);
        false -> Base
    end.

%% W1/W2 facts at the call in block `b` whose instructions before position `i` (all of them for a terminator, `i` =
%% -1) must be kill-free, with argument operands `args`, given the entry relations `ins` of the walk: the solved
%% `len-lin` facts and, per argument, the raw `shape` atoms its constructor and dominating guards establish.
xa_air_wproof_site_facts(Fi, B, I, Args, Ins, Lvl) ->
    xa_air_wproof_site_facts_opt(Fi, B, I, Args, Ins, Lvl, true).

%% Scan `insts[i..n)` collecting module call sites and witness-source bitmask (1: `h.num.eq`, 2: len ctor, 4: callee in `nm`).
% local
% -spec xa_air_wproof_inst_sites_fl(any(), integer(), integer(), integer(), any(), any(), any(), integer()) -> any().
xa_air_wproof_inst_sites_fl(Insts, I, N, B, Names, Nm, Acc, Fl) ->
    case (I >= N) of
        true -> al_cons(Acc, Fl);
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Args = xa_air_inst_args(Ins),
            Cn = case ((Op =:= "call") orelse (Op =:= "call.u")) of
                true -> xa_air_v_callee_name(Args);
                false -> nil
            end,
            Hit = case is_list(Cn) of
                true ->
                    case al_truthy(xa_sb_has_p(Cn, Names)) of
                        true ->
                            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym');
                        false -> nil
                    end;
                false -> nil
            end,
            F1 = case (Op =:= "h.num.eq") of
                true -> (Fl bor 1);
                false -> case ((Op =:= "h.vec.new") orelse
                    ((Op =:= "call.rt") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                        al_truthy(xa_air_wproof_make_rt_p(al_str(xa_air_v_op_arg1(al_car(Args))))))) of
                    true -> (Fl bor 2);
                    false -> Fl
                end
            end,
            F2 = case (al_truthy(Hit) andalso ((F1 band 4) =:= 0) andalso (not al_null(maps:get(Cn, Nm, nil)))) of
                true -> (F1 bor 4);
                false -> F1
            end,
            xa_air_wproof_inst_sites_fl(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Names,
                Nm,
                case al_truthy(Hit) of
                    true -> al_cons(al_vec([B, I, Cn, al_cdr(Args)]), Acc);
                    false -> Acc
                end,
                F2
            )
    end.

%% Scan blocks `b..nb-1` collecting `(sites . flags)` in one pass for `xa-air-wproof-fn-sites`.
% local
% -spec xa_air_wproof_blk_sites_fl(any(), integer(), integer(), any(), any(), any(), integer()) -> any().
xa_air_wproof_blk_sites_fl(Blocks, B, Nb, Names, Nm, Acc, Fl) ->
    case (B >= Nb) of
        true -> al_cons(lists:reverse(Acc), Fl);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_wproof_inst_sites_fl(Insts, 0, al_len(Insts), B, Names, Nm, Acc, Fl),
            A1 = al_car(R),
            F1 = al_cdr(R),
            Term = xa_air_blk_term(Blk),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false ->
                    O = xa_air_term_op(Term),
                    case is_list(O) of
                        true -> O;
                        false -> al_str(O)
                    end
            end,
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            Cn = case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) of
                true -> xa_air_v_callee_name(Targs);
                false -> nil
            end,
            Hit = case is_list(Cn) of
                true ->
                    case al_truthy(xa_sb_has_p(Cn, Names)) of
                        true ->
                            (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym');
                        false -> nil
                    end;
                false -> nil
            end,
            F2 = case (al_truthy(Hit) andalso ((F1 band 4) =:= 0) andalso (not al_null(maps:get(Cn, Nm, nil)))) of
                true -> (F1 bor 4);
                false -> F1
            end,
            xa_air_wproof_blk_sites_fl(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Names,
                Nm,
                case al_truthy(Hit) of
                    true -> al_cons(al_vec([B, -1, Cn, al_cdr(Targs)]), A1);
                    false -> A1
                end,
                F2
            )
    end.

%% Attach nil facts to every site in `ss` when the caller has neither W1/W2 length sources nor any shape-needing callee.
% local
xa_air_wproof_nil_sites(Ss, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Ss),
            xa_air_wproof_nil_sites(
                al_cdr(Ss),
                al_cons(al_vec([al_at(S, 0), al_at(S, 1), al_at(S, 2), al_at(S, 3), nil]), Acc)
            )
    end.

%% Sites of one function with their W1/W2 facts: `(vec b i callee args facts)`; `nm` maps a callee to the `shape`
%% facts its struct guards need (xa-air-wproof-shape-needs).
xa_air_wproof_fn_sites(Fn, Names, Nm) ->
    Blocks = xa_air_fn_blocks(Fn),
    Sr = xa_air_wproof_blk_sites_fl(Blocks, 0, al_len(Blocks), Names, Nm, nil, 0),
    Ss = al_car(Sr),
    Fl = al_cdr(Sr),
    case (Ss =:= nil orelse Ss =:= []) of
        true -> nil;
        false -> case (Fl =:= 0) of
            true -> xa_air_wproof_nil_sites(Ss, nil);
            false -> HasEq = (not ((Fl band 1) =:= 0)),
            HasLen = (not ((Fl band 3) =:= 0)),
            HasSh = (not ((Fl band 4) =:= 0)),
            Fi = xa_air_wproof_h_info_opts(Fn, HasEq, HasSh),
            Ins = case al_truthy(HasEq) of
                true -> xa_air_wproof_rels_walk(Fi, al_at(Fi, 6), nil, #{});
                false -> #{}
            end,
            xa_air_wproof_sites_facts_fl(Fi, Ss, Ins, Nm, HasLen, nil)
        end
    end.

%% Attach the W1/W2 facts of each site of `ss`, skipping length solving when `has-len` is nil and skipping `shape-raw`
%% when the callee declares no struct shape needs in `nm`.
% local
xa_air_wproof_sites_facts_fl(Fi, Ss, Ins, Nm, HasLen, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Ss),
            Cneeds = maps:get(al_at(S, 2), Nm, nil),
            Fs = case al_truthy(HasLen) of
                true -> xa_air_wproof_site_facts_opt(
                    Fi,
                    al_at(S, 0),
                    al_at(S, 1),
                    al_at(S, 3),
                    Ins,
                    nil,
                    (not (Cneeds =:= nil orelse Cneeds =:= []))
                );
                false -> case (Cneeds =:= nil orelse Cneeds =:= []) of
                    true -> nil;
                    false -> xa_air_wproof_shape_raw(
                        Fi,
                        xa_air_wproof_arg_roots(al_at(S, 3), al_at(Fi, 3), nil),
                        nil,
                        al_at(S, 0),
                        al_at(S, 1),
                        0,
                        nil
                    )
                end
            end,
            xa_air_wproof_sites_facts_fl(
                Fi,
                al_cdr(Ss),
                Ins,
                Nm,
                HasLen,
                al_cons(al_vec([
                    al_at(S, 0),
                    al_at(S, 1),
                    al_at(S, 2),
                    al_at(S, 3),
                    case (Cneeds =:= nil orelse Cneeds =:= []) of
                        true -> Fs;
                        false -> xa_air_wproof_facts_union(Fs, xa_air_wproof_shape_up(Cneeds, Fs, nil))
                    end
                ]), Acc)
            )
    end.

%% Candidate entry facts per callee: the intersection of the facts of every site that witnesses at least one, over
%% the site lists `sl` (`(caller . sites)`), into `em` (callee -> facts).
xa_air_wproof_entry_facts(Sl, Em) ->
    case (Sl =:= nil orelse Sl =:= []) of
        true -> Em;
        false -> xa_air_wproof_entry_facts(al_cdr(Sl), xa_air_wproof_entry_sites(al_cdr(al_car(Sl)), Em))
    end.

%% Fold the sites `ss` of one caller into the candidate entry-fact map `em`.
xa_air_wproof_entry_sites(Ss, Em) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Em;
        false ->
            S = al_car(Ss),
            F = al_at(S, 2),
            Fs = xa_air_wproof_cooked(al_at(S, 4), nil),
            Cur = maps:get(F, Em, nil),
            xa_air_wproof_entry_sites(
                al_cdr(Ss),
                case (Fs =:= nil orelse Fs =:= []) of
                    true -> Em;
                    false -> case (Cur =:= nil orelse Cur =:= []) of
                        true -> al_put(Em, F, al_cons(set, Fs));
                        false -> al_put(Em, F, al_cons(set, xa_air_wproof_facts_and(al_cdr(Cur), Fs, nil)))
                    end
                end
            )
    end.

%% True when argument `j` of every edge into block 0 (the loop back edges of a self-tail-recursive body) is the
%% block-0 parameter `pn` itself, so an entry fact on it holds on every iteration.
xa_air_wproof_back_id_p(Blocks, B, Nb, Bname, J, Pn) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Term = xa_air_blk_term(al_at(Blocks, B)),
            Eds = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_wproof_edges_to(xa_air_term_args(Term), Bname, nil)
            end,
            case al_truthy(xa_air_wproof_args_id_p(Eds, J, Pn)) of
                true -> xa_air_wproof_back_id_p(Blocks, al_wrap((B + 1)), Nb, Bname, J, Pn);
                false -> nil
            end
    end.

%% Argument lists of the `blk-ref` operands of `ops` (switch arms included) that target the block named `bname`.
xa_air_wproof_edges_to(Ops, Bname, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            O = al_car(Ops),
            case ((xa_air_v_op_tag(O) =:= 'blk-ref') andalso (al_nth(1, O) =:= Bname)) of
                true -> xa_air_wproof_edges_to(al_cdr(Ops), Bname, al_cons(al_nth(2, O), Acc));
                false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'sw-arm')) of
                    true -> xa_air_wproof_edges_to(al_cons(al_nth(2, O), al_cdr(Ops)), Bname, Acc);
                    false -> xa_air_wproof_edges_to(al_cdr(Ops), Bname, Acc)
                end
            end
    end.

%% True when argument `j` of every argument list of `eds` is the variable `pn`.
xa_air_wproof_args_id_p(Eds, J, Pn) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> true;
        false -> case ((J < xa_list_len(al_car(Eds))) andalso
            (xa_air_v_op_tag(al_nth(J, al_car(Eds))) =:= var) andalso
            (xa_air_v_op_arg1(al_nth(J, al_car(Eds))) =:= Pn)) of
            true -> xa_air_wproof_args_id_p(al_cdr(Eds), J, Pn);
            false -> nil
        end
    end.

%% True when fact `(I . (K . terms))` (or a `shape` fact on `I`) fits callee `fn`: every named position is a `val`
%% entry parameter that each back edge into block 0 passes unchanged.
xa_air_wproof_fact_fits_p(F, Fn) ->
    xa_air_wproof_idxs_fit_p(
        case al_truthy(xa_air_wproof_shape_p(al_cdr(F))) of
            true -> [al_car(F)];
            false -> al_cons(al_car(F), xa_air_wproof_term_idxs(al_cdr(al_cdr(F)), nil))
        end,
        Fn
    ).

%% Indices of canonical terms `ts`.
xa_air_wproof_term_idxs(Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_wproof_term_idxs(al_cdr(Ts), al_cons(al_car(al_car(Ts)), Acc))
    end.

%% True when every index of `js` names a `val` block-0 parameter of `fn` that block 0's back edges keep.
xa_air_wproof_idxs_fit_p(Js, Fn) ->
    case (Js =:= nil orelse Js =:= []) of
        true -> true;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            B0 = al_at(Blocks, 0),
            Ps = xa_air_blk_params(B0),
            J = al_car(Js),
            P = case (J < xa_list_len(Ps)) of
                true -> al_nth(J, Ps);
                false -> nil
            end,
            case (not (P =:= nil orelse P =:= [])) of
                true ->
                    case (xa_list_len(Ps) =:= xa_list_len(xa_air_fn_params(Fn))) of
                        true ->
                            case (al_str(xa_air_v_param_type(P)) =:= "val") of
                                true ->
                                    case (xa_air_v_param_name(P) =:= xa_air_v_param_name(al_nth(J, xa_air_fn_params(Fn)))) of
                                        true ->
                                            case al_truthy(xa_air_wproof_back_id_p(Blocks, 0, al_len(Blocks), xa_air_blk_name(B0), J, xa_air_v_param_name(P))) of
                                                true ->
                                                    xa_air_wproof_idxs_fit_p(al_cdr(Js), Fn);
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

%% Facts of `fs` that fit callee `fn`.
xa_air_wproof_fit_facts(Fs, Fn, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_air_wproof_fact_fits_p(al_car(Fs), Fn)) of
            true -> xa_air_wproof_fit_facts(al_cdr(Fs), Fn, al_cons(al_car(Fs), Acc));
            false -> xa_air_wproof_fit_facts(al_cdr(Fs), Fn, Acc)
        end
    end.

%% Twin of AIR-H function `fn` with entry facts `efs`: `__air_u_<name>`, the same body, parameters and reps, no external
%% entry attributes, the `ipa-owner` of `<name>` (backtraces) and `(wproof-body twin (entry (I . canon) ...))`.
xa_air_wproof_mk_twin(Fn, Efs) ->
    Attrs = xa_air_ipa_twin_attrs(xa_air_fn_attrs(Fn)),
    xa_air_mk_fn(
        xa_air_wproof_twin_name(xa_air_fn_name(Fn)),
        xa_air_fn_params(Fn),
        xa_air_fn_rets(Fn),
        xa_air_fn_effects(Fn),
        xa_air_fn_caps(Fn),
        xa_air_fn_blocks(Fn),
        xa_air_fn_valtbl(Fn),
        xa_air_fn_valord(Fn),
        xa_air_fn_blkidx(Fn),
        [["wproof-body", ["twin", al_cons("entry", Efs)]] | al_cons(["ipa-owner", xa_air_ipa_origin_name(Fn)], Attrs)]
    ).

%% Entry facts `(I . canon)` of a twin function (its `wproof-body` attribute), nil for any other function.
xa_air_wproof_twin_facts(Fn) ->
    A = xa_air_v_get_attr(xa_air_fn_attrs(Fn), "wproof-body"),
    case ((is_list(A) andalso A =/= []) andalso
        al_pairp(al_cdr(A)) andalso
        (al_car(al_cdr(A)) =:= "twin") andalso
        al_pairp(al_cdr(al_cdr(A)))) of
        true -> al_cdr(al_nth(1, al_cdr(A)));
        false -> nil
    end.

%% Total instruction count of a lowered function (the twin trial metric).
xa_air_wproof_ninsts(Fn) ->
    xa_air_wproof_ninsts_loop(xa_air_fn_blocks(Fn), 0, 0).

%% Instruction count of blocks `b..`.
xa_air_wproof_ninsts_loop(Blocks, B, Acc) ->
    case (B >= al_len(Blocks)) of
        true -> Acc;
        false ->
            xa_air_wproof_ninsts_loop(
                Blocks,
                al_wrap((B + 1)),
                al_wrap((Acc + al_len(xa_air_blk_insts(al_at(Blocks, B)))))
            )
    end.

%% Table entry `(vec role fp facts sites owner)`: `role` 'twin, 'base or 'seen, `fp` the pinned AIR-H text (nil when
%% nothing relies on the body), `facts` a twin's entry facts, `sites` (`"b:i"` -> `(target wits)`), `owner` the twin
%% of a base or the base of a twin.
xa_air_wproof_entry(Role, Fn, Facts, Sites, Owner) ->
    al_vec([
        Role,
        case ((Role =:= twin) orelse (is_list(Sites) andalso Sites =/= []) orelse is_list(Owner)) of
            true -> xa_air_print_fn(Fn);
            false -> nil
        end,
        Facts,
        Sites,
        Owner
    ]).

%% True when the guard-free twin of callee `fn` (entry facts `efs`) lowers to fewer AIR-L instructions than `fn` (after
%% the AIR-L cleanup core when a `shape` fact folds guard branches, whose dead blocks only that cleanup removes).
xa_air_wproof_trial_p(Fn, Efs, Dk) ->
    Tw = xa_air_wproof_mk_twin(Fn, Efs),
    Tbl = xa_sb_put(
        xa_air_fn_name(Tw),
        xa_air_wproof_entry(twin, Tw, Efs, nil, xa_air_fn_name(Fn)),
        xa_sb_put(xa_air_fn_name(Fn), xa_air_wproof_entry(seen, Fn, nil, nil, nil), #{})
    ),
    Dk1 = xa_sb_put(xa_air_wproof_tbl_key(), Tbl, Dk),
    Sh = xa_air_wproof_any_shape_p(Efs),
    L0 = xa_air_h2l_fn_with_data(Fn, Dk1),
    L1 = xa_air_h2l_fn_with_data(Tw, Dk1),
    case al_truthy(Sh) of
        true -> (xa_air_wproof_ninsts(xa_air_opt_l_fn_core(L1)) < xa_air_wproof_ninsts(xa_air_opt_l_fn_core(L0)));
        false -> (xa_air_wproof_ninsts(L1) < xa_air_wproof_ninsts(L0))
    end.

%% True for a twin candidate: an `-O2` (`loop-opt`) function with a loop header or a direct user call (a recursion),
%% the kernels whose repeated checks a certified entry fact can remove (straight-line leaves and `-O1` code keep a
%% single checked body).
xa_air_wproof_loop_kernel_p(Fn) ->
    case al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt")) of
        true ->
            xa_air_wproof_has_loop_p(xa_air_fn_blocks(Fn), 0);
        false -> nil
    end.

%% True when a block of `blocks` from index `b` carries the `loop-header` attribute or a direct `call`.
xa_air_wproof_has_loop_p(Blocks, B) ->
    case (B >= al_len(Blocks)) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, B)), "loop-header")) of
            true -> true;
            false -> case al_truthy(xa_air_wproof_has_call_p(xa_air_blk_insts(al_at(Blocks, B)), 0)) of
                true -> true;
                false -> xa_air_wproof_has_loop_p(Blocks, al_wrap((B + 1)))
            end
        end
    end.

%% True when an instruction of `insts` from index `i` is a direct `call`.
xa_air_wproof_has_call_p(Insts, I) ->
    case (I >= al_len(Insts)) of
        true -> nil;
        false -> case (al_str(xa_air_inst_op(al_at(Insts, I))) =:= "call") of
            true -> true;
            false -> xa_air_wproof_has_call_p(Insts, al_wrap((I + 1)))
        end
    end.

%% Twins worth building: callee -> entry facts, for each loop-kernel candidate of `ks` whose fitting facts are
%% non-empty, whose twin name is free, and whose trial removes code.
xa_air_wproof_pick_twins(Ks, Em, Fm, Dk, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            F = al_car(Ks),
            Fn = maps:get(F, Fm, nil),
            Efs = case ((Fn =:= nil orelse Fn =:= []) orelse
                al_truthy(xa_sb_has_p(xa_air_wproof_twin_name(F), Fm)) orelse
                (not al_truthy(xa_air_wproof_loop_kernel_p(Fn)))) of
                true -> nil;
                false -> xa_air_wproof_fit_facts(al_cdr(maps:get(F, Em, nil)), Fn, nil)
            end,
            xa_air_wproof_pick_twins(
                al_cdr(Ks),
                Em,
                Fm,
                Dk,
                case ((is_list(Efs) andalso Efs =/= []) andalso al_truthy(xa_air_wproof_trial_p(Fn, Efs, Dk))) of
                    true -> al_put(Acc, F, Efs);
                    false -> Acc
                end
            )
    end.

%% W3 facts a twin body with entry facts `gefs` forwards at a site: for each entry fact of a caller parameter passed
%% unchanged at callee position `I`, the same relation with every caller peer mapped to the callee position that
%% receives it (`pos`), and a `shape` fact as it is; a fact whose peer reaches no position is not forwarded.
xa_air_wproof_w3_facts(Gefs, Cps, Roots, Pos, Acc) ->
    case (Gefs =:= nil orelse Gefs =:= []) of
        true -> Acc;
        false ->
            Gf = al_car(Gefs),
            Pn = xa_air_v_param_name(al_nth(al_car(Gf), Cps)),
            I = case is_list(Pn) of
                true -> xa_sb_get_val(Pn, Pos);
                false -> nil
            end,
            Sh = xa_air_wproof_shape_p(al_cdr(Gf)),
            Ren = case (is_number(I) andalso (not al_truthy(Sh))) of
                true -> xa_air_wproof_peer_ren(al_cdr(al_cdr(Gf)), Cps, Pos, #{});
                false -> nil
            end,
            Cn = case (Ren =:= nil orelse Ren =:= []) of
                true -> nil;
                false -> xa_air_wproof_lin_canon(al_cons(al_car(al_cdr(Gf)), al_cdr(al_cdr(Gf))), Ren)
            end,
            F = case (al_truthy(Sh) andalso is_number(I)) of
                true -> al_cons(I, al_cdr(Gf));
                false -> case ((is_list(Cn) andalso Cn =/= []) andalso
                    al_truthy(xa_air_wproof_term_idx_free_p(al_cdr(Cn), I))) of
                    true -> al_cons(I, Cn);
                    false -> nil
                end
            end,
            xa_air_wproof_w3_facts(
                al_cdr(Gefs),
                Cps,
                Roots,
                Pos,
                case ((F =:= nil orelse F =:= []) orelse al_truthy(xa_air_wproof_fact_mem_p(F, Acc))) of
                    true -> Acc;
                    false -> al_cons(F, Acc)
                end
            )
    end.

%% Peer renaming (caller parameter index -> callee position) of canonical terms `ts`, nil when a peer is not passed.
xa_air_wproof_peer_ren(Ts, Cps, Pos, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false ->
            Pn = xa_air_v_param_name(al_nth(al_car(al_car(Ts)), Cps)),
            J = case is_list(Pn) of
                true -> xa_sb_get_val(Pn, Pos);
                false -> nil
            end,
            case is_number(J) of
                true -> xa_air_wproof_peer_ren(al_cdr(Ts), Cps, Pos, al_put(Acc, al_car(al_car(Ts)), J));
                false -> nil
            end
    end.

%% True when no term of `ts` names position `i`.
xa_air_wproof_term_idx_free_p(Ts, I) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case (al_car(al_car(Ts)) == I) of
            true -> nil;
            false -> xa_air_wproof_term_idx_free_p(al_cdr(Ts), I)
        end
    end.

%% Site key of block `b` and instruction index `i` (-1 for the terminator).
xa_air_wproof_site_key(B, I) ->
    (al_str(B) ++ (":" ++ al_str(I))).

%% True when `fs` already holds at least one raw `("shape" "*" ...)` site atom set.
% local
xa_air_wproof_has_raw_shape_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_air_wproof_shape_p(al_cdr(al_car(Fs)))) andalso
            (al_nth(1, al_cdr(al_car(Fs))) =:= "*")) of
            true -> true;
            false -> xa_air_wproof_has_raw_shape_p(al_cdr(Fs))
        end
    end.

%% True when any site in `ss` calls a callee present in twin map `tw`.
% local
xa_air_wproof_sites_hit_tw_p(Ss, Tw) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> nil;
        false -> case maps:is_key(al_at(al_car(Ss), 2), Tw) of
            true -> true;
            false -> xa_air_wproof_sites_hit_tw_p(al_cdr(Ss), Tw)
        end
    end.

%% Retargeted sites of one body: map `"b:i"` -> `(twin wits)` for each site of `ss` whose callee has a twin
%% (`tw`: callee -> entry facts) and whose witnessed facts (W1/W2, plus the W3 facts of a twin body with entry facts
%% `gefs` and parameters `cps`, only when the entry reaches the site kill-free in the twin's record `fi`) contain every entry fact of that
%% twin, a `shape` entry fact by containment of its atoms.
xa_air_wproof_retarget(Ss, Tw, Gefs, Cps, Subst, Fi, Acc) ->
    xa_air_wproof_retarget_fn_opt(Ss, Tw, Gefs, Cps, Subst, Fi, nil, Acc).

%% `xa-air-wproof-retarget` with lazy `shape-raw` fallback via `fn` if a W3 twin carries a shape fact for a non-`nm` callee.
% local
xa_air_wproof_retarget_fn_opt(Ss, Tw, Gefs, Cps, Subst, Fi, Fn, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false ->
            S = al_car(Ss),
            Efs = maps:get(al_at(S, 2), Tw, nil),
            case (Efs =:= nil orelse Efs =:= []) of
                true -> xa_air_wproof_retarget_fn_opt(al_cdr(Ss), Tw, Gefs, Cps, Subst, Fi, Fn, Acc);
                false ->
                    Roots = xa_air_wproof_arg_roots(al_at(S, 3), Subst, nil),
                    W3 = case ((Gefs =:= nil orelse Gefs =:= []) orelse
                        (not al_truthy(xa_air_wproof_kf_p(Fi, #{}, 0, -1, al_at(S, 0), al_at(S, 1))))) of
                        true -> nil;
                        false -> xa_air_wproof_w3_facts(Gefs, Cps, Roots, xa_air_wproof_pos_map(Roots, 0, #{}), nil)
                    end,
                    Sfs0 = al_at(S, 4),
                    Sfs = case ((not (Fn =:= nil orelse Fn =:= [])) andalso
                        al_truthy(xa_air_wproof_any_shape_p(Efs)) andalso
                        (not al_truthy(xa_air_wproof_has_raw_shape_p(Sfs0)))) of
                        true ->
                            xa_air_wproof_shape_raw(
                                case (Fi =:= nil orelse Fi =:= []) of
                                    true -> xa_air_wproof_h_info(Fn);
                                    false -> Fi
                                end,
                                Roots,
                                nil,
                                al_at(S, 0),
                                al_at(S, 1),
                                0,
                                Sfs0
                            );
                        false -> Sfs0
                    end,
                    Sfs1 = case ((Gefs =:= nil orelse Gefs =:= []) andalso al_truthy(xa_air_wproof_any_shape_p(Efs))) of
                        true -> xa_air_wproof_facts_union(Sfs, xa_air_wproof_shape_up(Efs, Sfs, nil));
                        false -> Sfs
                    end,
                    Have0 = xa_air_wproof_facts_union(Sfs1, W3),
                    Have = xa_air_wproof_facts_union(Have0, xa_air_wproof_shape_up(Efs, Have0, nil)),
                    xa_air_wproof_retarget_fn_opt(
                        al_cdr(Ss),
                        Tw,
                        Gefs,
                        Cps,
                        Subst,
                        Fi,
                        Fn,
                        case al_truthy(xa_air_wproof_facts_sub_p(Efs, Have)) of
                            true -> al_put(Acc, xa_air_wproof_site_key(al_at(S, 0), al_at(S, 1)), [xa_air_wproof_twin_name(al_at(S, 2)), xa_air_wproof_wits(Efs, Sfs1, nil)]);
                            false -> Acc
                        end
                    )
            end
    end.

%% Witness entries `(I KIND FACT)` of entry facts `efs` (`w12` when a constructor or guard proved it, else `w3`).
xa_air_wproof_wits(Efs, W12, Acc) ->
    case (Efs =:= nil orelse Efs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_wproof_wits(
                al_cdr(Efs),
                W12,
                al_cons([
                    al_car(al_car(Efs)),
                    case al_truthy(xa_air_wproof_fact_mem_p(al_car(Efs), W12)) of
                        true -> "w12";
                        false -> "w3"
                    end,
                    al_cdr(al_car(Efs))
                ], Acc)
            )
    end.

%% Retarget maps of every body: base `f` -> map, and twin `__air_u_f` -> map for the twins in `tw`, skipping callers with
%% no call targeting `tw`.
xa_air_wproof_all_sites(Sl, Fm, Tw, Acc) ->
    case (Sl =:= nil orelse Sl =:= []) of
        true -> Acc;
        false ->
            F = al_car(al_car(Sl)),
            Ss = al_cdr(al_car(Sl)),
            case (not al_truthy(xa_air_wproof_sites_hit_tw_p(Ss, Tw))) of
                true -> xa_air_wproof_all_sites(al_cdr(Sl), Fm, Tw, Acc);
                false ->
                    Fn = maps:get(F, Fm, nil),
                    Subst = xa_air_wproof_subst_of(Fn),
                    Gefs = maps:get(F, Tw, nil),
                    Bm = xa_air_wproof_retarget_fn_opt(Ss, Tw, nil, nil, Subst, nil, Fn, #{}),
                    A1 = case (al_len(Bm) > 0) of
                        true -> al_put(Acc, F, Bm);
                        false -> Acc
                    end,
                    xa_air_wproof_all_sites(
                        al_cdr(Sl),
                        Fm,
                        Tw,
                        case (Gefs =:= nil orelse Gefs =:= []) of
                            true -> A1;
                            false ->
                                Tm = xa_air_wproof_retarget_fn_opt(
                                    Ss,
                                    Tw,
                                    Gefs,
                                    xa_air_fn_params(Fn),
                                    Subst,
                                    xa_air_wproof_h_info(Fn),
                                    Fn,
                                    #{}
                                ),
                                case (al_len(Tm) > 0) of
                                    true -> al_put(A1, xa_air_wproof_twin_name(F), Tm);
                                    false -> A1
                                end
                        end
                    )
            end
    end.

%% Refine/check substitution of AIR-H or AIR-L function `fn`, extended with its copy parameters
%% (xa-air-wproof-param-alias).
xa_air_wproof_subst_of(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    S0 = xa_air_wproof_scan_subst_blks(Blocks, 0, Nb, #{}),
    xa_air_wproof_param_alias(Blocks, 1, Nb, xa_air_wproof_l_edges(Blocks, 0, Nb, #{}), S0).

%% `subst` extended, for blocks `b..nb-1` in order, with every parameter that each incoming edge binds to one same
%% root (edges passing the parameter itself, the back edges of a loop that keeps it, are ignored): such a parameter
%% always holds that root's value (a `body_0` copy of an entry parameter, say).
xa_air_wproof_param_alias(Blocks, B, Nb, Eds, Subst) ->
    case (B >= Nb) of
        true -> Subst;
        false ->
            Blk = al_at(Blocks, B),
            Es = xa_sb_get_val(xa_air_blk_name(Blk), Eds),
            xa_air_wproof_param_alias(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Eds,
                case (Es =:= nil orelse Es =:= []) of
                    true -> Subst;
                    false -> xa_air_wproof_alias_ps(xa_air_blk_params(Blk), 0, Es, Subst)
                end
            )
    end.

%% Alias the parameters `ps` (position `j` on) whose incoming arguments over edges `es` resolve to one root.
xa_air_wproof_alias_ps(Ps, J, Es, Subst) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Subst;
        false ->
            Pn = xa_air_v_param_name(al_car(Ps)),
            R = case is_list(Pn) of
                true -> xa_air_wproof_alias_root(Es, J, Pn, Subst, nil);
                false -> nil
            end,
            xa_air_wproof_alias_ps(
                al_cdr(Ps),
                al_wrap((J + 1)),
                Es,
                case is_list(R) of
                    true -> xa_sb_put(Pn, R, Subst);
                    false -> Subst
                end
            )
    end.

%% The one root argument `j` of every edge of `es` resolves to (ignoring edges that pass `pn` itself), else nil.
xa_air_wproof_alias_root(Es, J, Pn, Subst, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            Args = al_cdr(al_car(Es)),
            A = case (J < xa_list_len(Args)) of
                true -> al_nth(J, Args);
                false -> nil
            end,
            R = case (xa_air_v_op_tag(A) =:= var) of
                true -> xa_air_h2l_resolve_var(xa_air_v_op_arg1(A), Subst, 0);
                false -> nil
            end,
            case (not is_list(R)) of
                true -> nil;
                false -> case (R =:= Pn) of
                    true -> xa_air_wproof_alias_root(al_cdr(Es), J, Pn, Subst, Acc);
                    false -> case ((Acc =:= nil orelse Acc =:= []) orelse (R =:= Acc)) of
                        true -> xa_air_wproof_alias_root(al_cdr(Es), J, Pn, Subst, R);
                        false -> nil
                    end
                end
            end
    end.

%% Twins (callee names) that retargeted sites of the bodies `ks` (`sm`: body -> retarget map) enter, added to `acc`.
xa_air_wproof_targets(Ks, Sm, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            M = maps:get(al_car(Ks), Sm, nil),
            xa_air_wproof_targets(
                al_cdr(Ks),
                Sm,
                case (M =:= nil orelse M =:= []) of
                    true -> Acc;
                    false -> xa_air_wproof_map_targets(maps:keys(M), M, Acc)
                end
            )
    end.

%% Twin targets of the retarget map `m` (keys `ks`), added to `acc`.
xa_air_wproof_map_targets(Ks, M, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xa_air_wproof_map_targets(al_cdr(Ks), M, al_put(Acc, al_car(maps:get(al_car(Ks), M, nil)), true))
    end.

%% Least set of live twins: those a checked body enters, then those a live twin's body enters, until stable.
xa_air_wproof_live(BaseKs, Sm, Live) ->
    Nl = xa_air_wproof_targets(
        xa_air_wproof_live_bodies(maps:keys(Live), nil),
        Sm,
        xa_air_wproof_targets(BaseKs, Sm, #{})
    ),
    case (al_len(Nl) =:= al_len(Live)) of
        true -> Live;
        false -> xa_air_wproof_live(BaseKs, Sm, Nl)
    end.

%% Twin names of `ks` as body keys.
xa_air_wproof_live_bodies(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xa_air_wproof_live_bodies(al_cdr(Ks), al_cons(al_car(Ks), Acc))
    end.

%% Output function list (the live twins after every original function) and certificate table over `fns`.
xa_air_wproof_assemble(Fns, Tw, Sm, Live, Accf, Tbl) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(xa_append_fast(lists:reverse(Accf), xa_air_wproof_twins_of(lists:reverse(Accf), Tw, Live, nil)), Tbl);
        false ->
            Fn = al_car(Fns),
            F = xa_air_fn_name(Fn),
            Tn = xa_air_wproof_twin_name(F),
            HasTw = xa_sb_has_p(Tn, Live),
            Bs = maps:get(F, Sm, nil),
            Role = case (al_truthy(HasTw) orelse ((not (Bs =:= nil orelse Bs =:= [])) andalso (al_len(Bs) > 0))) of
                true -> base;
                false -> seen
            end,
            T1 = xa_sb_put(
                F,
                xa_air_wproof_entry(
                    Role,
                    Fn,
                    nil,
                    case ((not (Bs =:= nil orelse Bs =:= [])) andalso (al_len(Bs) > 0)) of
                        true -> Bs;
                        false -> nil
                    end,
                    case al_truthy(HasTw) of
                        true -> Tn;
                        false -> nil
                    end
                ),
                Tbl
            ),
            case (not al_truthy(HasTw)) of
                true -> xa_air_wproof_assemble(al_cdr(Fns), Tw, Sm, Live, al_cons(Fn, Accf), T1);
                false ->
                    Twn = xa_air_wproof_mk_twin(Fn, maps:get(F, Tw, nil)),
                    Ts = maps:get(Tn, Sm, nil),
                    xa_air_wproof_assemble(
                        al_cdr(Fns),
                        Tw,
                        Sm,
                        Live,
                        al_cons(Fn, Accf),
                        xa_sb_put(
                            Tn,
                            xa_air_wproof_entry(
                                twin,
                                Twn,
                                maps:get(F, Tw, nil),
                                case ((not (Ts =:= nil orelse Ts =:= [])) andalso (al_len(Ts) > 0)) of
                                    true -> Ts;
                                    false -> nil
                                end,
                                F
                            ),
                            T1
                        )
                    )
            end
    end.

%% Candidate entry facts (callee -> `('set . facts)`) of callees without a twin, from the sites of the caller bodies
%% in `sl` that have a twin in `tw` (facts witnessed there by W1/W2 or forwarded by W3).
xa_air_wproof_w3_cands(Sl, Fm, Tw, Em, Nm) ->
    case (Sl =:= nil orelse Sl =:= []) of
        true -> Em;
        false ->
            G = al_car(al_car(Sl)),
            Gefs = maps:get(G, Tw, nil),
            Fn = maps:get(G, Fm, nil),
            xa_air_wproof_w3_cands(
                al_cdr(Sl),
                Fm,
                Tw,
                case (Gefs =:= nil orelse Gefs =:= []) of
                    true -> Em;
                    false ->
                        xa_air_wproof_w3_cand_sites(
                            al_cdr(al_car(Sl)),
                            Tw,
                            Gefs,
                            xa_air_fn_params(Fn),
                            xa_air_wproof_h_info(Fn),
                            Em,
                            Nm
                        )
                end,
                Nm
            )
    end.

%% Fold the sites `ss` of one twin body (entry facts `gefs`, parameters `cps`, analysis record `fi`) into the W3
%% candidate map `em`; W3 counts only at a site the entry reaches kill-free, and `shape` facts are matched against the
%% callee's needs (`nm`).
xa_air_wproof_w3_cand_sites(Ss, Tw, Gefs, Cps, Fi, Em, Nm) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Em;
        false ->
            S = al_car(Ss),
            F = al_at(S, 2),
            Roots = xa_air_wproof_arg_roots(al_at(S, 3), al_at(Fi, 3), nil),
            W3 = case al_truthy(xa_air_wproof_kf_p(Fi, #{}, 0, -1, al_at(S, 0), al_at(S, 1))) of
                true -> xa_air_wproof_w3_facts(Gefs, Cps, Roots, xa_air_wproof_pos_map(Roots, 0, #{}), nil);
                false -> nil
            end,
            H0 = xa_air_wproof_facts_union(al_at(S, 4), W3),
            Have = case al_null(maps:get(F, Tw, nil)) of
                true ->
                    xa_air_wproof_cooked(
                        xa_air_wproof_facts_union(H0, xa_air_wproof_shape_up(maps:get(F, Nm, nil), H0, nil)),
                        nil
                    );
                false -> nil
            end,
            Cur = maps:get(F, Em, nil),
            xa_air_wproof_w3_cand_sites(
                al_cdr(Ss),
                Tw,
                Gefs,
                Cps,
                Fi,
                case (Have =:= nil orelse Have =:= []) of
                    true -> Em;
                    false -> case (Cur =:= nil orelse Cur =:= []) of
                        true -> al_put(Em, F, al_cons(set, Have));
                        false -> al_put(Em, F, al_cons(set, xa_air_wproof_facts_and(al_cdr(Cur), Have, nil)))
                    end
                end,
                Nm
            )
    end.

%% Live twins of the bases among `fns`, in module order (appended after every original function, so lifted-lambda
%% numbering and `-g` names of the original functions do not move).
xa_air_wproof_twins_of(Fns, Tw, Live, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_sb_has_p(xa_air_wproof_twin_name(xa_air_fn_name(al_car(Fns))), Live)) of
            true -> xa_air_wproof_twins_of(
                al_cdr(Fns),
                Tw,
                Live,
                al_cons(xa_air_wproof_mk_twin(al_car(Fns), maps:get(xa_air_fn_name(al_car(Fns)), Tw, nil)), Acc)
            );
            false -> xa_air_wproof_twins_of(al_cdr(Fns), Tw, Live, Acc)
        end
    end.

%% Site lists `(caller . sites-with-facts)` of every function of `fns` (module function names `names`, callee `shape`
%% needs `nm`).
xa_air_wproof_site_lists(Fns, Names, Nm, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_wproof_site_lists(
                al_cdr(Fns),
                Names,
                Nm,
                al_cons(al_cons(xa_air_fn_name(al_car(Fns)), xa_air_wproof_fn_sites(al_car(Fns), Names, Nm)), Acc)
            )
    end.

%% Mark an optimized AIR-H function final (`h-final`), so the per-function pipeline lowers exactly the certified text.
xa_air_wproof_mark_final(Fn) ->
    case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "h-final")) of
        true -> Fn;
        false ->
            xa_air_mk_fn(
                xa_air_fn_name(Fn),
                xa_air_fn_params(Fn),
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                xa_air_fn_blocks(Fn),
                xa_air_fn_valtbl(Fn),
                xa_air_fn_valord(Fn),
                xa_air_fn_blkidx(Fn),
                al_cons("h-final", xa_air_fn_attrs(Fn))
            )
    end.

%% Optimize and finalize the functions of one task `(fns . data-kinds)` in order.
xa_air_wproof_final_chunk(Task) ->
    xa_air_wproof_final_loop(al_car(Task), al_cdr(Task), nil).

%% Final AIR-H of each function of `fns` (`xa-air-opt-h-fn-dk`, then `h-final`), in order.
xa_air_wproof_final_loop(Fns, Dk, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_wproof_final_loop(
                al_cdr(Fns),
                Dk,
                al_cons(xa_air_wproof_mark_final(xa_air_opt_h_fn_dk(al_car(Fns), Dk)), Acc)
            )
    end.

%% W3 rounds starting from Stage-A `sl-w` and `tw0`, computing site lists only for twins not already in `sl-w`.
%% When `k` hits 0, still populate `sl` for any twins newly picked in the final round so their call sites retarget.
% local
xa_air_wproof_w3_rounds_inc(Sl, SlM, Fm, Dk, Tw, K, Nm) ->
    Sl1 = xa_air_wproof_sl_add_twins(maps:keys(Tw), Fm, Nm, SlM, Sl),
    case (K =< 0) of
        true -> al_cons(Tw, Sl1);
        false ->
            SlM1 = xa_air_wproof_sl_keys(Sl1, #{}),
            Em = xa_air_wproof_w3_cands(Sl1, Fm, Tw, #{}, Nm),
            Ntw = case (al_len(Em) =:= 0) of
                true -> Tw;
                false -> xa_air_wproof_pick_twins(maps:keys(Em), Em, Fm, Dk, Tw)
            end,
            case (al_len(Ntw) =:= al_len(Tw)) of
                true -> al_cons(Tw, Sl1);
                false -> xa_air_wproof_w3_rounds_inc(Sl1, SlM1, Fm, Dk, Ntw, al_wrap((K - 1)), Nm)
            end
    end.

%% Two-stage lazy certifier: finalizes only potential witness callers and struct-guard functions first, then only
%% candidate loop-kernel callees in `em`, reusing Stage-A `nm`, `sl-w`, and `tw0` if any twin survives trial.
% local
xa_air_wproof_certify_core(Fns, DataKinds, KeepFin) ->
    Fm0 = xa_air_wproof_fn_map_u(Fns, #{}),
    SfsM = xa_air_wproof_struct_set(Fns, #{}),
    HasSt = (al_len(SfsM) > 0),
    Sp = xa_air_wproof_stage_a_split(Fns, Fm0, SfsM, HasSt, nil, nil, nil),
    Stg = al_nth(0, Sp),
    Wcs = al_nth(1, Sp),
    Sfs = al_nth(2, Sp),
    case (Wcs =:= nil orelse Wcs =:= []) of
        true -> al_cons(Fns, DataKinds);
        false ->
            FinM0 = xa_air_wproof_final_h_map(Stg, DataKinds, #{}),
            Nm = case (Sfs =:= nil orelse Sfs =:= []) of
                true -> #{};
                false -> xa_air_wproof_needs_map(xa_air_wproof_lookup_fns(Sfs, FinM0, nil), #{})
            end,
            SlW = xa_air_wproof_site_lists(xa_air_wproof_lookup_fns(Wcs, FinM0, nil), Fm0, Nm, nil),
            Em = xa_air_wproof_entry_facts(SlW, #{}),
            case (al_len(Em) =:= 0) of
                true ->
                    al_cons(case al_truthy(KeepFin) of
    true -> xa_air_wproof_merge_final(Fns, FinM0, nil);
    false -> Fns
end, DataKinds);
                false ->
                    Eks = xa_air_wproof_free_keys(maps:keys(Em), Fm0, nil),
                    Pc = xa_air_wproof_pick_cands(Eks, Fm0, FinM0, nil),
                    FinM1 = case (Pc =:= nil orelse Pc =:= []) of
                        true -> FinM0;
                        false -> xa_air_wproof_final_h_map(Pc, DataKinds, FinM0)
                    end,
                    Tw0 = xa_air_wproof_pick_twins(Eks, Em, FinM1, DataKinds, #{}),
                    case (al_len(Tw0) =:= 0) of
                        true ->
                            al_cons(case al_truthy(KeepFin) of
    true -> xa_air_wproof_merge_final(Fns, FinM1, nil);
    false -> Fns
end, DataKinds);
                        false ->
                            Rest = xa_air_wproof_unfinalized(Fns, FinM1, nil),
                            FinM2 = case (Rest =:= nil orelse Rest =:= []) of
                                true -> FinM1;
                                false -> xa_air_wproof_final_h_map(Rest, DataKinds, FinM1)
                            end,
                            Fns1 = xa_air_wproof_merge_final(Fns, FinM2, nil),
                            Wr = xa_air_wproof_w3_rounds_inc(SlW, xa_air_wproof_sl_keys(SlW, #{}), FinM2, DataKinds, Tw0, 4, Nm),
                            Tw = al_car(Wr),
                            Sl = xa_air_wproof_sl_add_extra_shape(Fns1, FinM2, Nm, Tw, SfsM, al_cdr(Wr)),
                            Sm = xa_air_wproof_all_sites(Sl, FinM2, Tw, #{}),
                            Live = xa_air_wproof_live(maps:keys(FinM2), Sm, #{}),
                            case (al_len(Live) =:= 0) of
                                true ->
                                    al_cons(case al_truthy(KeepFin) of
    true -> Fns1;
    false -> Fns
end, DataKinds);
                                false ->
                                    R = xa_air_wproof_assemble(Fns1, Tw, Sm, Live, nil, #{}),
                                    al_cons(al_car(R), xa_sb_put(xa_air_wproof_tbl_key(), al_cdr(R), DataKinds))
                            end
                    end
            end
    end.

%% Module-wide certifier on final AIR-H, run before any chunk split, slice split or LPT partition: `(fns . data-kinds)`
%% with the live twins inserted and the certificate table under the reserved data-kinds key. A module without a
%% certifiable site, or whose analysis keeps no twin, comes back unchanged (byte identity).
xa_air_wproof_certify_fns(Fns, DataKinds) ->
    xa_air_wproof_certify_core(Fns, DataKinds, nil).

%% Optimizing-pipeline certifier: identical to xa-air-wproof-certify-fns, except when no twin survives it retains any
%% already-finalized `h-final` functions so the caller skips re-running `xa-air-opt-h-fn-dk` on them.
xa_air_wproof_certify_fns_opt(Fns, DataKinds) ->
    xa_air_wproof_certify_core(Fns, DataKinds, true).

%% True for a W13-C claim fact the gate strips from parameters (`len-lin`, `shape`, the internal `cert` wrapper).
xa_air_wproof_claim_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            begin
                H = al_str(al_car(F)),
                ((H =:= "len-lin") orelse (H =:= "shape") orelse (H =:= "cert"))
            end;
        false -> nil
    end.

%% True when some parameter of `ps` carries a claim fact.
xa_air_wproof_params_claim_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_wproof_facts_claim_p(xa_air_v_param_facts(al_car(Ps)))) of
            true -> true;
            false -> xa_air_wproof_params_claim_p(al_cdr(Ps))
        end
    end.

%% True when the fact list `fs` holds a claim fact.
xa_air_wproof_facts_claim_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_wproof_claim_p(al_car(Fs))) of
            true -> true;
            false -> xa_air_wproof_facts_claim_p(al_cdr(Fs))
        end
    end.

%% Fact list `fs` without claim facts.
xa_air_wproof_strip_facts(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_air_wproof_claim_p(al_car(Fs))) of
            true -> xa_air_wproof_strip_facts(al_cdr(Fs), Acc);
            false -> xa_air_wproof_strip_facts(al_cdr(Fs), al_cons(al_car(Fs), Acc))
        end
    end.

%% Parameters `ps` (index `i` on) without claim facts, each `(I . canon)` of `efs` at its index added as a
%% `("cert" FACT)` wrapper named through the parameter list `all`.
xa_air_wproof_reparam(Ps, I, Efs, All, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Fs0 = xa_air_wproof_strip_facts(xa_air_v_param_facts(P), nil),
            Fs = xa_air_wproof_cert_facts(Efs, I, All, Fs0),
            xa_air_wproof_reparam(
                al_cdr(Ps),
                al_wrap((I + 1)),
                Efs,
                All,
                al_cons(case (Fs =:= nil orelse Fs =:= []) of
                    true -> [al_nth(0, P), al_nth(1, P)];
                    false -> [al_nth(0, P), al_nth(1, P), Fs]
                end, Acc)
            )
    end.

%% Fact list `fs` plus the `cert` wrapper of every entry fact of `efs` on parameter index `i`.
xa_air_wproof_cert_facts(Efs, I, All, Fs) ->
    case (Efs =:= nil orelse Efs =:= []) of
        true -> Fs;
        false -> case (al_car(al_car(Efs)) == I) of
            true -> xa_air_wproof_cert_facts(
                al_cdr(Efs),
                I,
                All,
                xa_append_fast(Fs, [["cert", xa_air_wproof_named_fact(al_cdr(al_car(Efs)), All)]])
            );
            false -> xa_air_wproof_cert_facts(al_cdr(Efs), I, All, Fs)
        end
    end.

%% Attribute list `attrs` without the internal `h-final` marker.
xa_air_wproof_drop_final(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_str(al_car(Attrs)) =:= "h-final") of
            true -> xa_air_wproof_drop_final(al_cdr(Attrs), Acc);
            false -> xa_air_wproof_drop_final(al_cdr(Attrs), al_cons(al_car(Attrs), Acc))
        end
    end.

%% `fn` with parameter claims removed (and `efs` seeded as `cert` facts on the function and block-0 parameters) and
%% without `h-final`; `fn` itself when nothing changes.
xa_air_wproof_reshape(Fn, Efs) ->
    Attrs = xa_air_fn_attrs(Fn),
    Hf = xa_air_v_has_attr_p(Attrs, "h-final"),
    Blocks = xa_air_fn_blocks(Fn),
    B0 = case (al_len(Blocks) > 0) of
        true -> al_at(Blocks, 0);
        false -> nil
    end,
    Cp = case (is_list(Efs) andalso Efs =/= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_wproof_params_claim_p(xa_air_fn_params(Fn)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not (B0 =:= nil orelse B0 =:= [])) of
                        true ->
                            xa_air_wproof_params_claim_p(xa_air_blk_params(B0));
                        false -> nil
                    end
            end
    end,
    case (not (al_truthy(Hf) orelse al_truthy(Cp))) of
        true -> Fn;
        false ->
            Ps = xa_air_fn_params(Fn),
            Nps = case al_truthy(Cp) of
                true -> xa_air_wproof_reparam(Ps, 0, Efs, Ps, nil);
                false -> Ps
            end,
            Nb0 = case ((not al_truthy(Cp)) orelse (B0 =:= nil orelse B0 =:= [])) of
                true -> B0;
                false ->
                    xa_air_mk_blk(
                        xa_air_blk_id(B0),
                        xa_air_blk_name(B0),
                        xa_air_wproof_reparam(xa_air_blk_params(B0), 0, Efs, Ps, nil),
                        xa_air_blk_insts(B0),
                        xa_air_blk_term(B0),
                        xa_air_blk_attrs(B0)
                    )
            end,
            Nblocks = case (Nb0 =:= B0) of
                true -> Blocks;
                false -> xa_air_wproof_vec_with(Blocks, 0, Nb0)
            end,
            xa_air_mk_fn(
                xa_air_fn_name(Fn),
                Nps,
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                Nblocks,
                xa_air_fn_valtbl(Fn),
                xa_air_fn_valord(Fn),
                xa_air_fn_blkidx(Fn),
                xa_air_wproof_drop_final(Attrs, nil)
            )
    end.

%% Parameters `ps` without W13-C claim facts (C-F2: no `cert`, `len-lin` or `shape` fact reaches AIR-L); `ps` itself
%% when none carries one.
xa_air_wproof_strip_ps(Ps) ->
    case al_truthy(xa_air_wproof_params_claim_p(Ps)) of
        true -> xa_air_wproof_reparam(Ps, 0, nil, Ps, nil);
        false -> Ps
    end.

%% Raw H2L blocks `(name params insts term attrs)` with claim facts (C-F2) stripped from their parameters and from
%% their instructions' facts.
xa_air_wproof_strip_raw(Blks) ->
    case al_truthy(xa_air_wproof_raw_claim_p(Blks)) of
        true -> xa_air_wproof_strip_raw_loop(Blks, nil);
        false -> Blks
    end.

%% True when a raw block of `blks` has a parameter or an instruction with a claim fact.
xa_air_wproof_raw_claim_p(Blks) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_air_wproof_params_claim_p(al_nth(1, al_car(Blks)))) orelse
            al_truthy(xa_air_wproof_insts_claim_p(al_nth(2, al_car(Blks))))) of
            true -> true;
            false -> xa_air_wproof_raw_claim_p(al_cdr(Blks))
        end
    end.

%% True when an instruction of the list `xs` carries a claim fact.
xa_air_wproof_insts_claim_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_air_wproof_facts_claim_p(xa_air_inst_facts(al_car(Xs)))) of
            true -> true;
            false -> xa_air_wproof_insts_claim_p(al_cdr(Xs))
        end
    end.

%% Instruction list `xs` with claim facts removed from every instruction.
xa_air_wproof_strip_insts(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            xa_air_wproof_strip_insts(
                al_cdr(Xs),
                al_cons(case al_truthy(xa_air_wproof_facts_claim_p(xa_air_inst_facts(X))) of
                    true ->
                        xa_air_mk_inst(
                            xa_air_inst_dsts(X),
                            xa_air_inst_op(X),
                            xa_air_inst_args(X),
                            xa_air_wproof_strip_facts(xa_air_inst_facts(X), nil),
                            xa_air_inst_src(X),
                            xa_air_inst_attrs(X)
                        );
                    false -> X
                end, Acc)
            )
    end.

%% Strip loop of xa-air-wproof-strip-raw.
xa_air_wproof_strip_raw_loop(Blks, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Blks),
            xa_air_wproof_strip_raw_loop(
                al_cdr(Blks),
                al_cons([
                    al_nth(0, B),
                    xa_air_wproof_strip_ps(al_nth(1, B)),
                    case al_truthy(xa_air_wproof_insts_claim_p(al_nth(2, B))) of
                        true -> xa_air_wproof_strip_insts(al_nth(2, B), nil);
                        false -> al_nth(2, B)
                    end,
                    al_nth(3, B),
                    al_nth(4, B)
                ], Acc)
            )
    end.

%% Copy of vector `v` with slot `i` replaced by `x`.
xa_air_wproof_vec_with(V, I, X) ->
    xa_air_list_to_vec(xa_air_wproof_vec_with_loop(V, al_wrap((al_len(V) - 1)), I, X, nil)).

%% Slots `0..k` of `v` as a list, slot `i` replaced by `x`.
xa_air_wproof_vec_with_loop(V, K, I, X, Acc) ->
    case (K < 0) of
        true -> Acc;
        false ->
            xa_air_wproof_vec_with_loop(
                V,
                al_wrap((K - 1)),
                I,
                X,
                al_cons(case (K =:= I) of
                    true -> X;
                    false -> al_at(V, K)
                end, Acc)
            )
    end.

%% True when a call or tailcall of `fn` names a twin of `tbl` or, with `bases`, a function the table gave a twin.
xa_air_wproof_refs_cert_p(Fn, Tbl, Bases) ->
    Blocks = xa_air_fn_blocks(Fn),
    xa_air_wproof_refs_blks(Blocks, 0, al_len(Blocks), Tbl, Bases).

%% Scan of blocks `b..nb-1` for `xa-air-wproof-refs-cert-p`.
xa_air_wproof_refs_blks(Blocks, B, Nb, Tbl, Bases) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Insts = xa_air_blk_insts(Blk),
            case case (not (Term =:= nil orelse Term =:= [])) of
                true ->
                    xa_air_wproof_cert_callee_p(xa_air_v_callee_name(xa_air_term_args(Term)), Tbl, Bases);
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_air_wproof_refs_insts(Insts, 0, al_len(Insts), Tbl, Bases) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_air_wproof_refs_blks(Blocks, al_wrap((B + 1)), Nb, Tbl, Bases)
                    end
            end
    end.

%% Scan of instructions `i..n-1` for `xa-air-wproof-refs-cert-p`.
xa_air_wproof_refs_insts(Insts, I, N, Tbl, Bases) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Isv = (is_tuple(Ins) andalso element(1, Ins) =:= al_vec),
            O0 = case al_truthy(Isv) of
                true -> al_at(Ins, 2);
                false -> xa_air_inst_op(Ins)
            end,
            O = case is_list(O0) of
                true -> O0;
                false -> al_str(O0)
            end,
            case (((O =:= "call") orelse (O =:= "call.u")) andalso
                al_truthy(xa_air_wproof_cert_callee_p(
                    xa_air_v_callee_name(
                        case al_truthy(Isv) of
                            true -> al_at(Ins, 3);
                            false -> xa_air_inst_args(Ins)
                        end
                    ),
                    Tbl,
                    Bases
                ))) of
                true -> true;
                false -> xa_air_wproof_refs_insts(Insts, al_wrap((I + 1)), N, Tbl, Bases)
            end
    end.

%% True when callee name `cn` is a twin of the table `tbl` or, with `bases`, a base the table gave a twin. A user
%% function whose name merely looks like a worker (`__air_u_x`) is an ordinary table entry and neither.
xa_air_wproof_cert_callee_p(Cn, Tbl, Bases) ->
    case ((not is_list(Cn)) orelse
        ((Bases =:= nil orelse Bases =:= []) andalso
            (not ((al_len(Cn) >= 8) andalso
                (al_at(Cn, 0) =:= 95) andalso
                al_truthy(string_eq_at(Cn, 0, "__air_u_")))))) of
        true -> nil;
        false ->
            E = xa_sb_get_val(Cn, Tbl),
            case (not (E =:= nil orelse E =:= [])) of
                true ->
                    case (al_at(E, 0) =:= twin) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(Bases) of
                                true ->
                                    ((al_at(E, 0) =:= base) andalso is_list(al_at(E, 4)));
                                false -> nil
                            end
                    end;
                false -> nil
            end
    end.

%% First step of the H2L funnel (xa-air-h2l-fn-with-data): with no certificate table every claim is inert and no site
%% is retargeted; with an entry whose pinned text differs from `fn`, or with no entry while `fn` calls a certified
%% function or a twin (or a body certified with no retargeted site now names a twin), compilation stops (`wproof: <fn>
%% changed after certification`); otherwise a twin gets its entry facts as `cert` facts and its certified struct
%% guards folded (xa-air-l-worker-drop-guards), and every certified site of `fn` is retargeted with its clause.
xa_air_wproof_gate(Fn, DataMap) ->
    Tbl = xa_air_wproof_tbl(DataMap),
    case (Tbl =:= nil orelse Tbl =:= []) of
        true -> xa_air_wproof_reshape(Fn, nil);
        false ->
            Nm = xa_air_fn_name(Fn),
            E = xa_sb_get_val(Nm, Tbl),
            case (((E =:= nil orelse E =:= []) andalso al_truthy(xa_air_wproof_refs_cert_p(Fn, Tbl, true))) orelse
                ((not (E =:= nil orelse E =:= [])) andalso
                    is_list(al_at(E, 1)) andalso
                    (not (al_at(E, 1) =:= xa_air_print_fn(Fn)))) orelse
                ((not (E =:= nil orelse E =:= [])) andalso
                    (al_at(E, 0) =:= seen) andalso
                    al_truthy(xa_air_wproof_refs_cert_p(Fn, Tbl, nil)))) of
                true -> error(("wproof: " ++ (Nm ++ " changed after certification")));
                false -> case (E =:= nil orelse E =:= []) of
                    true -> xa_air_wproof_reshape(Fn, nil);
                    false -> TwP = (al_at(E, 0) =:= twin),
                    F0 = xa_air_wproof_reshape(
                        Fn,
                        case al_truthy(TwP) of
                            true -> al_at(E, 2);
                            false -> nil
                        end
                    ),
                    F1 = case al_truthy(TwP) of
                        true -> xa_air_l_worker_drop_guards(F0);
                        false -> F0
                    end,
                    case al_null(al_at(E, 3)) of
                        true -> F1;
                        false -> xa_air_wproof_retarget_fn(F1, al_at(E, 3))
                    end
                end
            end
    end.

%% `fn` with every site of the retarget map `sm` calling its twin and carrying the `(wproof ID (ops ...) (wit ...))`
%% clause (an in-memory `wproof` attribute; no parser accepts it), and the function attribute `(wproof-calls T ...)`
%% naming those twins, so AIR-L revalidation knows which callees are workers.
xa_air_wproof_retarget_fn(Fn, Sm) ->
    Blocks = xa_air_fn_blocks(Fn),
    xa_air_mk_fn(
        xa_air_fn_name(Fn),
        xa_air_fn_params(Fn),
        xa_air_fn_rets(Fn),
        xa_air_fn_effects(Fn),
        xa_air_fn_caps(Fn),
        xa_air_list_to_vec(xa_air_wproof_rt_blks(Blocks, 0, al_len(Blocks), xa_air_fn_name(Fn), Sm, nil)),
        xa_air_fn_valtbl(Fn),
        xa_air_fn_valord(Fn),
        xa_air_fn_blkidx(Fn),
        al_cons(al_cons("wproof-calls", maps:keys(xa_air_wproof_map_targets(maps:keys(Sm), Sm, #{}))), xa_air_fn_attrs(Fn))
    ).

%% Retargeted copies of blocks `b..nb-1`.
xa_air_wproof_rt_blks(Blocks, B, Nb, Fname, Sm, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Te = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> maps:get(xa_air_wproof_site_key(B, -1), Sm, nil)
            end,
            Nterm = case (Te =:= nil orelse Te =:= []) of
                true -> Term;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Term),
                        xa_air_wproof_rt_args(xa_air_term_args(Term), Te),
                        xa_air_term_src(Term),
                        xa_append_fast(
                            xa_air_term_attrs(Term),
                            [xa_air_wproof_clause(Fname, xa_air_wproof_site_key(B, -1), xa_air_term_args(Term), Te)]
                        )
                    )
            end,
            xa_air_wproof_rt_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Fname,
                Sm,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_air_list_to_vec(xa_air_wproof_rt_insts(Insts, 0, al_len(Insts), B, Fname, Sm, nil)),
                    Nterm,
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Retargeted copies of instructions `i..n-1` of block `b`.
xa_air_wproof_rt_insts(Insts, I, N, B, Fname, Sm, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(Insts, I),
            K = xa_air_wproof_site_key(B, I),
            Se = maps:get(K, Sm, nil),
            xa_air_wproof_rt_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Fname,
                Sm,
                al_cons(case (Se =:= nil orelse Se =:= []) of
                    true -> Ins;
                    false ->
                        xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            xa_air_inst_op(Ins),
                            xa_air_wproof_rt_args(xa_air_inst_args(Ins), Se),
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            xa_append_fast(xa_air_inst_attrs(Ins), [xa_air_wproof_clause(Fname, K, xa_air_inst_args(Ins), Se)])
                        )
                end, Acc)
            )
    end.

%% Call operands `args` with the callee replaced by the twin of site entry `se`.
xa_air_wproof_rt_args(Args, Se) ->
    al_cons([xa_air_v_op_tag(al_car(Args)), al_car(Se)], al_cdr(Args)).

%% The `("wproof" (ID ("ops" V ...) ("wit" (I KIND FACT) ...)))` attribute of a retargeted site.
xa_air_wproof_clause(Fname, Key, Args, Se) ->
    [
        "wproof",
        [
            (Fname ++ ("@" ++ Key)),
            al_cons("ops", xa_air_wproof_op_names(al_cdr(Args), nil)),
            al_cons("wit", al_nth(1, Se))
        ]
    ].

%% SSA names of the `var` operands of `args` (nil for any other operand).
xa_air_wproof_op_names(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_wproof_op_names(
                al_cdr(Args),
                al_cons(case (xa_air_v_op_tag(al_car(Args)) =:= var) of
                    true -> xa_air_v_op_arg1(al_car(Args));
                    false -> nil
                end, Acc)
            )
    end.

%% `(C name)` peer terms of a named `len-lin` fact as a Pillar C term list over parameter names, starting from `ts`.
xa_air_wproof_seed_terms(Xs, Ts) ->
    case (Ts =:= bad) of
        true -> bad;
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> Ts;
            false -> case (not (al_pairp(al_car(Xs)) andalso
                is_number(al_nth(0, al_car(Xs))) andalso
                is_list(al_nth(1, al_car(Xs))))) of
                true -> bad;
                false -> xa_air_wproof_seed_terms(
                    al_cdr(Xs),
                    xa_air_lin_add_term(al_nth(1, al_car(Xs)), (0 - al_nth(0, al_car(Xs))), Ts, nil)
                )
            end
        end
    end.

%% H2L consumer of a certified entry fact (`(cert FACT)` on parameter `pn`): seeds the H2L-local Pillar C bound state
%% exactly as a true `h.num.eq` guard does (both differences through xa-air-lin-record-ge), and an exact length for a
%% peer-free fact; anything else leaves `ml` unchanged.
xa_air_wproof_seed_cert(Pn, F, Ml) ->
    case (not ((is_list(F) andalso F =/= []) andalso
        (al_car(F) =:= "len-lin") andalso
        al_pairp(al_cdr(F)) andalso
        is_number(al_nth(1, F)) andalso
        is_list(Pn))) of
        true -> Ml;
        false ->
            K = al_nth(1, F),
            Ts = xa_air_wproof_seed_terms(al_cdr(al_cdr(F)), [al_cons(Pn, 1)]),
            D1 = case (Ts =:= bad) of
                true -> nil;
                false -> al_cons((0 - K), Ts)
            end,
            D2 = case (D1 =:= nil orelse D1 =:= []) of
                true -> nil;
                false -> xa_air_lin_sub([0], D1, 0)
            end,
            Ml1 = case (D2 =:= nil orelse D2 =:= []) of
                true -> Ml;
                false -> xa_air_lin_record_ge(D2, xa_air_lin_record_ge(D1, Ml))
            end,
            case (al_null(al_cdr(al_cdr(F))) andalso (K >= 0) andalso al_truthy(xa_air_lin_ok_p(K))) of
                true -> xa_air_h2l_vs_set_exact(Pn, "gen", K, xa_air_h2l_vs_raise(Pn, K, Ml1));
                false -> Ml1
            end
    end.

%% Value paired with `k` in the association list `al`, else nil.
xa_air_wproof_assoc(K, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Al)) =:= K) of
            true -> al_cdr(al_car(Al));
            false -> xa_air_wproof_assoc(K, al_cdr(Al))
        end
    end.

%% Record `len(p) >= len(q) + c` (`c >= 1`) under ` lin+:q` for the offset-aware bound of xa-air-wproof-lin-add-off.
xa_air_wproof_lin_put_off(P, Q, C, Ml) ->
    case ((P =:= nil orelse P =:= []) orelse
        (Q =:= nil orelse Q =:= []) orelse
        (P =:= Q) orelse
        (not al_truthy(xa_air_lin_ok_p(C))) orelse
        (C < 1)) of
        true -> Ml;
        false ->
            K = (" lin+:" ++ Q),
            Cur = xa_sb_get_val(K, Ml),
            Old = xa_air_wproof_assoc(P, Cur),
            case ((is_number(Old) andalso (Old >= C)) orelse (xa_list_len(Cur) >= 16)) of
                true -> Ml;
                false -> xa_sb_put(K, al_cons(al_cons(P, C), Cur), Ml)
            end
    end.

%% Offset-aware bound of `d = x + k` (`1 <= k <= 1024`, either operand order): for every `s` with `x < len(s)` and
%% every recorded `len(p) >= len(s) + c` with `c >= k`, record `d < len(p)`; the sum neither wraps nor goes negative.
xa_air_wproof_lin_add_off(Op, Ins, Subst, Valtbl, Blocks, Ml) ->
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    case (not (((Op =:= "h.fx.add") orelse (Op =:= "h.add")) andalso
        (xa_list_len(Args) =:= 2) andalso
        (is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts)))) of
        true -> Ml;
        false ->
            Kb = xa_air_h2l_bce_const(al_nth(1, Args), Valtbl, Blocks),
            K = case (Kb =:= nil orelse Kb =:= []) of
                true -> xa_air_h2l_bce_const(al_nth(0, Args), Valtbl, Blocks);
                false -> Kb
            end,
            X = case (Kb =:= nil orelse Kb =:= []) of
                true -> al_nth(1, Args);
                false -> al_nth(0, Args)
            end,
            Xr = xa_air_h2l_vs_root(X, Subst),
            Bs = case (Xr =:= nil orelse Xr =:= []) of
                true -> nil;
                false -> xa_sb_get_val(("B|" ++ Xr), Ml)
            end,
            case ((K =:= nil orelse K =:= []) orelse
                (K < 1) orelse
                (K > 1024) orelse
                (Bs =:= nil orelse Bs =:= []) orelse
                al_null(xa_sb_get_val(("Z|" ++ al_car(al_car(Dsts))), Ml))) of
                true -> Ml;
                false -> xa_air_wproof_off_ub(al_car(al_car(Dsts)), K, Bs, Ml)
            end
    end.

%% Record `d < len(p)` for each `len(p) >= len(s) + c` (`c >= k`) of every `s` of `bs`.
xa_air_wproof_off_ub(D, K, Bs, Ml) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Ml;
        false ->
            xa_air_wproof_off_ub(
                D,
                K,
                al_cdr(Bs),
                xa_air_wproof_off_ub_one(D, K, xa_sb_get_val((" lin+:" ++ al_car(Bs)), Ml), Ml)
            )
    end.

%% Record `d < len(p)` for each `(p . c)` of `ents` with `c >= k`.
xa_air_wproof_off_ub_one(D, K, Ents, Ml) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> Ml;
        false -> case (al_cdr(al_car(Ents)) >= K) of
            true -> xa_air_wproof_off_ub_one(D, K, al_cdr(Ents), xa_air_h2l_bce_add_ub(D, al_car(al_car(Ents)), Ml));
            false -> xa_air_wproof_off_ub_one(D, K, al_cdr(Ents), Ml)
        end
    end.

%% Vector-family header subtags (plain vector and the packed families), whose count word sits at +3.
xa_air_wproof_vec_subtag_p(K) ->
    (is_number(K) andalso
        ((K == 104) orelse
            (K == 56) orelse
            (K == 88) orelse
            (K == 136) orelse
            (K == 184) orelse
            (K == 248))).

%% Block-parameter definitions (name -> `(block . position)`) of blocks `b..nb-1` using in-place `!map`.
% !unique: Acc: !map, -> !map
% -spec xa_air_wproof_l_pdefs(any(), any(), any(), map()) -> map().
xa_air_wproof_l_pdefs(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            xa_air_wproof_l_pdefs(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_wproof_l_pdef_ps(xa_air_blk_params(al_at(Blocks, B)), B, 0, Acc)
            )
    end.

%% Definitions of the parameters `ps` (position `j` on) of block `b`.
% !unique: Acc: !map, -> !map
% -spec xa_air_wproof_l_pdef_ps(any(), any(), any(), map()) -> map().
xa_air_wproof_l_pdef_ps(Ps, B, J, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            xa_air_wproof_l_pdef_ps(
                al_cdr(Ps),
                B,
                al_wrap((J + 1)),
                al_put(Acc, xa_air_v_param_name(al_car(Ps)), al_cons(B, J))
            )
    end.

%% Incoming edges (block name -> list of `(pred . args)`) of blocks `b..nb-1` using in-place `!map`.
% !unique: Acc: !map, -> !map
% -spec xa_air_wproof_l_edges(any(), any(), any(), map()) -> map().
xa_air_wproof_l_edges(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Term = xa_air_blk_term(al_at(Blocks, B)),
            xa_air_wproof_l_edges(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                case (Term =:= nil orelse Term =:= []) of
                    true -> Acc;
                    false -> xa_air_wproof_l_edge_ops(xa_air_term_args(Term), B, Acc)
                end
            )
    end.

%% Record the `blk-ref` operands of `ops` (switch arms included) as incoming edges from block `b`.
% !unique: Acc: !map, -> !map
% -spec xa_air_wproof_l_edge_ops(any(), any(), map()) -> map().
xa_air_wproof_l_edge_ops(Ops, B, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            O = al_car(Ops),
            case (xa_air_v_op_tag(O) =:= 'blk-ref') of
                true -> K = al_nth(1, O),
                xa_air_wproof_l_edge_ops(
                    al_cdr(Ops),
                    B,
                    al_put(Acc, K, al_cons(al_cons(B, al_nth(2, O)), maps:get(K, Acc, nil)))
                );
                false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'sw-arm')) of
                    true -> xa_air_wproof_l_edge_ops(al_cons(al_nth(2, O), al_cdr(Ops)), B, Acc);
                    false -> xa_air_wproof_l_edge_ops(al_cdr(Ops), B, Acc)
                end
            end
    end.

%% AIR-L analysis record: as xa-air-wproof-h-info, with slot 4 holding `(pdefs . edges)` instead of a length map.
xa_air_wproof_l_info(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Cr = xa_air_opt_blks_pri(Blocks, xa_air_fn_blkidx(Fn)),
    Preds = al_nth(0, Cr),
    Rpo = al_nth(1, Cr),
    Sm = xa_air_wproof_succs_v(Preds, 0, Nb, xa_air_mk_vec_fill(Nb, nil)),
    DagRnv = case (Nb =< xa_air_opt_dense_cap()) of
        true ->
            Rnv = xa_air_opt_rpo_rank(Rpo, Nb),
            case al_truthy(xa_air_wproof_dag_p(Sm, Rnv, 0, Nb)) of
                true -> Rnv;
                false -> nil
            end;
        false -> nil
    end,
    al_vec([
        Fn,
        Blocks,
        xa_air_fn_valtbl(Fn),
        xa_air_wproof_subst_of(Fn),
        al_cons(xa_air_wproof_l_pdefs(Blocks, 0, Nb, #{}), xa_air_wproof_l_edges(Blocks, 0, Nb, #{})),
        Preds,
        Rpo,
        al_nth(2, Cr),
        -1,
        #{},
        Sm,
        DagRnv
    ]).

%% Copy of AIR-L analysis record `fi` whose context block (slot 8, where a value word is used) is `b`.
xa_air_wproof_fi_at(Fi, B) ->
    al_vec([
        al_at(Fi, 0),
        al_at(Fi, 1),
        al_at(Fi, 2),
        al_at(Fi, 3),
        al_at(Fi, 4),
        al_at(Fi, 5),
        al_at(Fi, 6),
        al_at(Fi, 7),
        B,
        al_at(Fi, 9),
        case (al_len(Fi) > 10) of
            true -> al_at(Fi, 10);
            false -> nil
        end,
        case (al_len(Fi) > 11) of
            true -> al_at(Fi, 11);
            false -> nil
        end
    ]).

%% Copy of AIR-L analysis record `fi` with the worker set (slot 9) `ws`.
xa_air_wproof_fi_ws(Fi, Ws) ->
    al_vec([
        al_at(Fi, 0),
        al_at(Fi, 1),
        al_at(Fi, 2),
        al_at(Fi, 3),
        al_at(Fi, 4),
        al_at(Fi, 5),
        al_at(Fi, 6),
        al_at(Fi, 7),
        al_at(Fi, 8),
        Ws,
        case (al_len(Fi) > 10) of
            true -> al_at(Fi, 10);
            false -> nil
        end,
        case (al_len(Fi) > 11) of
            true -> al_at(Fi, 11);
            false -> nil
        end
    ]).

%% True when the value `v` is a fixnum on entry to block `b`: some block on its dominator chain is entered only
%% through the true edge of `l.eq (l.and W 7) 0` where `W` is `v`'s value word (or an `l.or` of it with another word).
xa_air_wproof_l_tag0_p(Fi, V, B, Steps) ->
    case ((not is_number(B)) orelse (B < 0) orelse (Steps =< 0)) of
        true -> nil;
        false ->
            Ps = maps:get(B, al_at(Fi, 5), nil),
            case ((is_list(Ps) andalso Ps =/= []) andalso
                al_null(al_cdr(Ps)) andalso
                al_truthy(xa_air_wproof_l_tag0_edge_p(Fi, al_car(Ps), B, V))) of
                true -> true;
                false -> case (B =:= 0) of
                    true -> nil;
                    false -> D = maps:get(B, al_at(Fi, 7), nil),
                    case ((D =:= nil orelse D =:= []) orelse (D == B)) of
                        true -> nil;
                        false -> xa_air_wproof_l_tag0_p(Fi, V, D, al_wrap((Steps - 1)))
                    end
                end
            end
    end.

%% True when the edge `p -> b` is the true edge of a fixnum tag test of `v`'s value word.
xa_air_wproof_l_tag0_edge_p(Fi, P, B, V) ->
    Term = xa_air_blk_term(al_at(al_at(Fi, 1), P)),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    Tr = case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "br")) of
        true -> xa_air_wproof_edge_truth(Targs, xa_air_blk_name(al_at(al_at(Fi, 1), B)));
        false -> nil
    end,
    C = case (Tr =:= true) of
        true -> xa_air_wproof_l_def(Fi, al_nth(0, Targs));
        false -> nil
    end,
    Ca = case (C =:= nil orelse C =:= []) of
        true -> nil;
        false -> xa_air_inst_args(C)
    end,
    A = case ((not (C =:= nil orelse C =:= [])) andalso
        (al_str(xa_air_inst_op(C)) =:= "l.eq") andalso
        (xa_list_len(Ca) =:= 2) andalso
        al_truthy(xa_air_wproof_imm_p(al_nth(1, Ca), 0))) of
        true -> xa_air_wproof_l_def(Fi, al_nth(0, Ca));
        false -> nil
    end,
    W = case ((not (A =:= nil orelse A =:= [])) andalso
        (al_str(xa_air_inst_op(A)) =:= "l.and") andalso
        al_truthy(xa_air_wproof_imm_p(al_nth(1, xa_air_inst_args(A)), 7))) of
        true -> xa_air_wproof_l_def(Fi, al_nth(0, xa_air_inst_args(A)));
        false -> nil
    end,
    Vr = xa_air_h2l_vs_root(V, al_at(Fi, 3)),
    case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> case (al_str(xa_air_inst_op(W)) =:= "l.val.bits") of
            true -> (xa_air_h2l_vs_root(al_car(xa_air_inst_args(W)), al_at(Fi, 3)) =:= Vr);
            false -> case (al_str(xa_air_inst_op(W)) =:= "l.or") of
                true -> xa_air_wproof_l_bits_of_p(Fi, xa_air_inst_args(W), Vr);
                false -> nil
            end
        end
    end.

%% True when one of the operands `ops` is the value word of root `vr`.
xa_air_wproof_l_bits_of_p(Fi, Ops, Vr) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            D = xa_air_wproof_l_def(Fi, al_car(Ops)),
            ((not (D =:= nil orelse D =:= [])) andalso
                (al_str(xa_air_inst_op(D)) =:= "l.val.bits") andalso
                (xa_air_h2l_vs_root(al_car(xa_air_inst_args(D)), al_at(Fi, 3)) =:= Vr))
        end) of
            true -> true;
            false -> xa_air_wproof_l_bits_of_p(Fi, al_cdr(Ops), Vr)
        end
    end.

%% Defining instruction of the root of AIR-L operand `op`, or nil (parameters, immediates).
xa_air_wproof_l_def(Fi, Op) ->
    R = xa_air_h2l_vs_root(Op, al_at(Fi, 3)),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> xa_air_h2l_vs_def_inst(R, al_at(Fi, 2), al_at(Fi, 1))
    end.

%% Call target of `call.rt` instruction `ins`, else nil.
xa_air_wproof_rt_name(Ins) ->
    Args = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    case ((not (Ins =:= nil orelse Ins =:= [])) andalso
        (al_str(xa_air_inst_op(Ins)) =:= "call.rt") andalso
        (is_list(Args) andalso Args =/= []) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
        true -> al_str(xa_air_v_op_arg1(al_car(Args)));
        false -> nil
    end.

%% True for an immediate operand `(i k)` with value `k`.
xa_air_wproof_imm_p(Op, K) ->
    ((xa_air_v_op_tag(Op) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(Op)) andalso
        (xa_air_v_op_arg1(Op) == K)).

%% Index of the block that defines root `r` of an AIR-L value, else -1.
xa_air_wproof_l_def_blk(Fi, R) ->
    Ve = xa_air_v_val_entry(R, al_at(Fi, 2)),
    Vb = case (is_list(Ve) andalso Ve =/= []) of
        true -> al_nth(3, Ve);
        false -> nil
    end,
    case is_number(Vb) of
        true -> Vb;
        false -> -1
    end.

%% True when the value `x` is proven a vector-family object on entry to block `b`: some block on its dominator chain
%% is entered only through the true edge of `l.eq (l.and (l.load X -5) 248) SUB` with a vector subtag `SUB`.
xa_air_wproof_l_vec_p(Fi, X, B, Steps) ->
    case ((B < 0) orelse (Steps =< 0)) of
        true -> nil;
        false ->
            Ps = maps:get(B, al_at(Fi, 5), nil),
            Hit = case (is_list(Ps) andalso Ps =/= []) of
                true ->
                    case al_null(al_cdr(Ps)) of
                        true ->
                            xa_air_wproof_l_subtag_edge_p(Fi, al_car(Ps), B, X);
                        false -> nil
                    end;
                false -> nil
            end,
            case al_truthy(Hit) of
                true -> true;
                false -> case (B =:= 0) of
                    true -> nil;
                    false -> D = maps:get(B, al_at(Fi, 7), nil),
                    case ((D =:= nil orelse D =:= []) orelse (D == B)) of
                        true -> nil;
                        false -> xa_air_wproof_l_vec_p(Fi, X, D, al_wrap((Steps - 1)))
                    end
                end
            end
    end.

%% True when root `x` carries a compiler-proven vector-family kind fact (a parameter or value fact H2L and the
%% closed-world analysis maintain; no AIR-L pass weakens it), so its count word at +3 is its length.
xa_air_wproof_l_vec_kind_p(Fi, X) ->
    Fs = xa_air_v_val_facts(X, al_at(Fi, 2)),
    case xa_air_h2l_bce_mem_fact_p(["kind", "vec"], Fs) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_h2l_bce_mem_fact_p(["kind", "f64-vec"], Fs) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_h2l_bce_mem_fact_p(["kind", "i64-vec"], Fs) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_air_h2l_bce_mem_fact_p(["kind", "f32-vec"], Fs) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xa_air_h2l_bce_mem_fact_p(["kind", "i32-vec"], Fs) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            xa_air_h2l_bce_mem_fact_p(["kind", "u8-vec"], Fs)
                                    end
                            end
                    end
            end
    end.

%% True when the edge `p -> b` is the true edge of a vector subtag test of `x`.
xa_air_wproof_l_subtag_edge_p(Fi, P, B, X) ->
    Term = xa_air_blk_term(al_at(al_at(Fi, 1), P)),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    Tr = case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "br")) of
        true -> xa_air_wproof_edge_truth(Targs, xa_air_blk_name(al_at(al_at(Fi, 1), B)));
        false -> nil
    end,
    C = case (Tr =:= true) of
        true -> xa_air_wproof_l_def(Fi, al_nth(0, Targs));
        false -> nil
    end,
    Ca = case (C =:= nil orelse C =:= []) of
        true -> nil;
        false -> xa_air_inst_args(C)
    end,
    A = case ((not (C =:= nil orelse C =:= [])) andalso
        (al_str(xa_air_inst_op(C)) =:= "l.eq") andalso
        (xa_list_len(Ca) =:= 2) andalso
        (xa_air_v_op_tag(al_nth(1, Ca)) =:= 'imm-i') andalso
        al_truthy(xa_air_wproof_vec_subtag_p(xa_air_v_op_arg1(al_nth(1, Ca))))) of
        true -> xa_air_wproof_l_def(Fi, al_nth(0, Ca));
        false -> nil
    end,
    H = case ((not (A =:= nil orelse A =:= [])) andalso
        (al_str(xa_air_inst_op(A)) =:= "l.and") andalso
        al_truthy(xa_air_wproof_imm_p(al_nth(1, xa_air_inst_args(A)), 248))) of
        true -> xa_air_wproof_l_def(Fi, al_nth(0, xa_air_inst_args(A)));
        false -> nil
    end,
    case (not (H =:= nil orelse H =:= [])) of
        true ->
            case (al_str(xa_air_inst_op(H)) =:= "l.load") of
                true ->
                    case (xa_list_len(xa_air_inst_args(H)) =:= 3) of
                        true ->
                            case al_truthy(xa_air_wproof_imm_p(al_nth(2, xa_air_inst_args(H)), -5)) of
                                true ->
                                    (xa_air_h2l_vs_root(al_nth(1, xa_air_inst_args(H)), al_at(Fi, 3)) =:= X);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when AIR-L value operand `op` is a fixnum by construction: a length routine result, an integer constant, an
%% `l.fix.word`, a value H2L tagged `fix`, or a join parameter every incoming argument of which is one of those.
xa_air_wproof_l_fix_p(Fi, Op) ->
    Ins = xa_air_wproof_l_def(Fi, Op),
    R = xa_air_h2l_vs_root(Op, al_at(Fi, 3)),
    case (not (Ins =:= nil orelse Ins =:= [])) of
        true -> xa_air_wproof_l_fix_def_p(Ins);
        false ->
            Pd = case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xa_sb_get_val(R, al_car(al_at(Fi, 4)))
            end,
            Eds = case (Pd =:= nil orelse Pd =:= []) of
                true -> nil;
                false -> xa_sb_get_val(xa_air_blk_name(al_at(al_at(Fi, 1), al_car(Pd))), al_cdr(al_at(Fi, 4)))
            end,
            case (is_list(Eds) andalso Eds =/= []) of
                true ->
                    case (not (al_car(Pd) =:= 0)) of
                        true ->
                            xa_air_wproof_l_fix_eds_p(Fi, Eds, al_cdr(Pd));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when argument `j` of every incoming edge of `eds` has a fixnum-producing definition.
xa_air_wproof_l_fix_eds_p(Fi, Eds, J) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Args = al_cdr(al_car(Eds)),
            case (J < xa_list_len(Args)) of
                true ->
                    begin
                        D = xa_air_wproof_l_def(Fi, al_nth(J, Args)),
                        case (not (D =:= nil orelse D =:= [])) of true -> xa_air_wproof_l_fix_def_p(D); false -> nil end
                    end;
                false -> nil
            end
        end) of
            true -> xa_air_wproof_l_fix_eds_p(Fi, al_cdr(Eds), J);
            false -> nil
        end
    end.

%% True when AIR-L instruction `ins` always defines a fixnum (see xa-air-wproof-l-fix-p).
xa_air_wproof_l_fix_def_p(Ins) ->
    O = al_str(xa_air_inst_op(Ins)),
    Cn = xa_air_wproof_rt_name(Ins),
    case (O =:= "l.fix.word") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case ((O =:= "h.const") andalso (xa_air_v_op_tag(al_car(xa_air_inst_args(Ins))) =:= 'imm-i')) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case case is_list(Cn) of
                        true ->
                            case (Cn =:= "rt_b_len") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xa_air_h2l_vs_tlen_rt_p(Cn)
                            end;
                        false -> nil
                    end of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            xa_air_v_has_fact_p(xa_air_inst_facts(Ins), "fix")
                    end
            end
    end.

%% True when block `b` (where the result of the checked `l.{add,sub,mul}.ovf` instruction `ovf` is used) is dominated
%% by that operation's no-overflow (false) flag edge: some block on `b`'s dominator chain is entered only through it.
xa_air_wproof_l_noovf_p(Fi, Ovf, B) ->
    Fl = al_nth(1, xa_air_inst_dsts(Ovf)),
    case (is_list(Fl) andalso Fl =/= []) of
        true ->
            xa_air_wproof_l_noovf_at(Fi, al_car(Fl), B, 64);
        false -> nil
    end.

%% Dominator walk of xa-air-wproof-l-noovf-p for flag name `flag` from block `b`.
xa_air_wproof_l_noovf_at(Fi, Flag, B, Steps) ->
    case ((not is_number(B)) orelse (B < 0) orelse (Steps =< 0)) of
        true -> nil;
        false ->
            Ps = maps:get(B, al_at(Fi, 5), nil),
            case ((is_list(Ps) andalso Ps =/= []) andalso
                al_null(al_cdr(Ps)) andalso
                al_truthy(xa_air_wproof_l_false_edge_p(Fi, al_car(Ps), B, Flag))) of
                true -> true;
                false -> case (B =:= 0) of
                    true -> nil;
                    false -> D = maps:get(B, al_at(Fi, 7), nil),
                    case ((D =:= nil orelse D =:= []) orelse (D == B)) of
                        true -> nil;
                        false -> xa_air_wproof_l_noovf_at(Fi, Flag, D, al_wrap((Steps - 1)))
                    end
                end
            end
    end.

%% True when the edge `p -> b` is the false edge of a `br` on the variable `flag`.
xa_air_wproof_l_false_edge_p(Fi, P, B, Flag) ->
    Term = xa_air_blk_term(al_at(al_at(Fi, 1), P)),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    ((not (Term =:= nil orelse Term =:= [])) andalso
        (al_str(xa_air_term_op(Term)) =:= "br") andalso
        (xa_air_wproof_edge_truth(Targs, xa_air_blk_name(al_at(al_at(Fi, 1), B))) =:= f) andalso
        (xa_air_v_op_tag(al_nth(0, Targs)) =:= var) andalso
        (xa_air_v_op_arg1(al_nth(0, Targs)) =:= Flag)).

%% Linear sum `ea + s*eb` of two normal forms (`s` = 1 or -1), nil past the Pillar C bound.
xa_air_wproof_nf_add(Ea, Eb, S) ->
    case ((Ea =:= nil orelse Ea =:= []) orelse (Eb =:= nil orelse Eb =:= [])) of
        true -> nil;
        false -> case (S == 1) of
            true -> xa_air_lin_sub(Ea, xa_air_lin_sub([0], Eb, 0), 0);
            false -> xa_air_lin_sub(Ea, Eb, 0)
        end
    end.

%% Normal form `k * e`, nil past the bound.
xa_air_wproof_nf_scale(E, K, Acc) ->
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false -> xa_air_wproof_nf_scale_ts(al_cdr(E), K, (K * al_car(E)), nil)
    end.

%% Scale loop of xa-air-wproof-nf-scale over terms `ts`.
xa_air_wproof_nf_scale_ts(Ts, K, C0, Acc) ->
    case (not al_truthy(xa_air_lin_ok_p(C0))) of
        true -> nil;
        false -> case (Ts =:= nil orelse Ts =:= []) of
            true -> al_cons(C0, lists:reverse(Acc));
            false -> case (not al_truthy(xa_air_lin_ok_p((K * al_cdr(al_car(Ts)))))) of
                true -> nil;
                false -> xa_air_wproof_nf_scale_ts(
                    al_cdr(Ts),
                    K,
                    C0,
                    al_cons(al_cons(al_car(al_car(Ts)), (K * al_cdr(al_car(Ts)))), Acc)
                )
            end
        end
    end.

%% Exact normal form of the AIR-L `val` operand `op` (a fixnum value over length roots), or nil; `fuel` bounds the
%% definition chain (joins evaluate every incoming argument and must agree).
xa_air_wproof_l_eval(Fi, Op, Fuel) ->
    R = xa_air_h2l_vs_root(Op, al_at(Fi, 3)),
    Ins = case ((R =:= nil orelse R =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false -> xa_air_h2l_vs_def_inst(R, al_at(Fi, 2), al_at(Fi, 1))
    end,
    O = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(Ins))
    end,
    Args = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    Cn = xa_air_wproof_rt_name(Ins),
    case ((R =:= nil orelse R =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false -> case (Ins =:= nil orelse Ins =:= []) of
            true -> xa_air_wproof_l_eval_param(Fi, R, Fuel);
            false -> case ((O =:= "h.const") andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i') andalso
                al_truthy(xa_air_lin_ok_p(xa_air_v_op_arg1(al_car(Args))))) of
                true -> [xa_air_v_op_arg1(al_car(Args))];
                false -> case (is_list(Cn) andalso
                    ((Cn =:= "rt_b_len") orelse al_truthy(xa_air_h2l_vs_tlen_rt_p(Cn))) andalso
                    (xa_list_len(Args) =:= 2)) of
                    true -> X = xa_air_h2l_vs_root(al_nth(1, Args), al_at(Fi, 3)),
                    case (X =:= nil orelse X =:= []) of
                        true -> nil;
                        false -> [0 | [al_cons(X, 1)]]
                    end;
                    false -> case (is_list(Cn) andalso
                        (xa_list_len(Args) =:= 3) andalso
                        ((Cn =:= "rt_add2") orelse (Cn =:= "rt_b_add"))) of
                        true -> xa_air_wproof_nf_add(
                            xa_air_wproof_l_ev(Fi, al_nth(1, Args), Fuel),
                            xa_air_wproof_l_ev(Fi, al_nth(2, Args), Fuel),
                            1
                        );
                        false -> case (is_list(Cn) andalso
                            (xa_list_len(Args) =:= 3) andalso
                            ((Cn =:= "rt_sub2") orelse (Cn =:= "rt_b_sub"))) of
                            true -> xa_air_wproof_nf_add(
                                xa_air_wproof_l_ev(Fi, al_nth(1, Args), Fuel),
                                xa_air_wproof_l_ev(Fi, al_nth(2, Args), Fuel),
                                -1
                            );
                            false -> case (is_list(Cn) andalso
                                (xa_list_len(Args) =:= 3) andalso
                                ((Cn =:= "rt_mul2") orelse (Cn =:= "rt_b_mul"))) of
                                true -> xa_air_wproof_l_eval_mul(Fi, al_nth(1, Args), al_nth(2, Args), Fuel);
                                false -> case ((O =:= "h.refine") andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> xa_air_wproof_l_ev(Fi, al_car(Args), Fuel);
                                    false -> case (O =:= "l.fix.word") of
                                        true -> E = xa_air_wproof_l_ieval(
                                            xa_air_wproof_fi_at(Fi, xa_air_wproof_l_def_blk(Fi, R)),
                                            al_car(Args),
                                            al_wrap((Fuel - 1))
                                        ),
                                        case ((is_list(E) andalso E =/= []) andalso (al_car(E) == 8)) of
                                            true -> al_cdr(E);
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
    end.

%% Sub-evaluation step of xa-air-wproof-l-eval with one unit of fuel spent (keeps the walk tail-call shaped).
xa_air_wproof_l_ev(Fi, Op, Fuel) ->
    xa_air_wproof_l_eval(Fi, Op, al_wrap((Fuel - 1))).

%% Sub-evaluation step of xa-air-wproof-l-ieval with one unit of fuel spent.
xa_air_wproof_l_iev(Fi, Op, Fuel) ->
    xa_air_wproof_l_ieval(Fi, Op, al_wrap((Fuel - 1))).

%% Normal form of a multiplication by an integer constant (either operand order), or nil.
xa_air_wproof_l_eval_mul(Fi, A, B, Fuel) ->
    Ea = xa_air_wproof_l_eval(Fi, A, al_wrap((Fuel - 1))),
    Eb = xa_air_wproof_l_eval(Fi, B, al_wrap((Fuel - 1))),
    case ((Ea =:= nil orelse Ea =:= []) orelse (Eb =:= nil orelse Eb =:= [])) of
        true -> nil;
        false -> case al_null(al_cdr(Ea)) of
            true -> xa_air_wproof_nf_scale(Eb, al_car(Ea), nil);
            false -> case al_null(al_cdr(Eb)) of
                true -> xa_air_wproof_nf_scale(Ea, al_car(Eb), nil);
                false -> nil
            end
        end
    end.

%% Normal form of block parameter `r`: every incoming edge's argument at its position evaluates to one equal form.
xa_air_wproof_l_eval_param(Fi, R, Fuel) ->
    Pd = xa_sb_get_val(R, al_car(al_at(Fi, 4))),
    Eds = case (Pd =:= nil orelse Pd =:= []) of
        true -> nil;
        false -> xa_sb_get_val(xa_air_blk_name(al_at(al_at(Fi, 1), al_car(Pd))), al_cdr(al_at(Fi, 4)))
    end,
    case ((Eds =:= nil orelse Eds =:= []) orelse (al_car(Pd) =:= 0)) of
        true -> nil;
        false -> xa_air_wproof_l_eval_eds(Fi, Eds, al_cdr(Pd), Fuel, nil, true)
    end.

%% Common normal form of argument `j` over incoming edges `eds`, or nil when one differs or does not evaluate.
xa_air_wproof_l_eval_eds(Fi, Eds, J, Fuel, Acc, First) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> Acc;
        false ->
            Args = al_cdr(al_car(Eds)),
            E = case (J < xa_list_len(Args)) of
                true -> xa_air_wproof_l_eval(Fi, al_nth(J, Args), al_wrap((Fuel - 1)));
                false -> nil
            end,
            case (E =:= nil orelse E =:= []) of
                true -> nil;
                false -> case (al_truthy(First) orelse (E =:= Acc)) of
                    true -> xa_air_wproof_l_eval_eds(Fi, al_cdr(Eds), J, Fuel, E, nil);
                    false -> case al_truthy(begin
                        D = xa_air_lin_sub(E, Acc, 0),
                        ((is_list(D) andalso D =/= []) andalso (al_car(D) == 0) andalso al_null(al_cdr(D)))
                    end) of
                        true -> xa_air_wproof_l_eval_eds(Fi, al_cdr(Eds), J, Fuel, Acc, nil);
                        false -> nil
                    end
                end
            end
    end.

%% `(scale . form)` of the raw AIR-L `i64` operand `op`, whose value is `scale * form` (scale 8 for fixnum value words,
%% 1 for raw counts), or nil. A checked `*.ovf` result counts only where its no-overflow edge dominates the context
%% block (slot 8), and `l.shl 3` only over a small form that cannot wrap.
xa_air_wproof_l_ieval(Fi, Op, Fuel) ->
    Ins = case (Fuel =< 0) of
        true -> nil;
        false -> xa_air_wproof_l_def(Fi, Op)
    end,
    O = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(Ins))
    end,
    Args = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> case (((O =:= "l.add.ovf") orelse (O =:= "l.sub.ovf") orelse (O =:= "l.mul.ovf")) andalso
            (not al_truthy(xa_air_wproof_l_noovf_p(Fi, Ins, al_at(Fi, 8))))) of
            true -> nil;
            false -> case (O =:= "l.val.bits") of
                true -> case (al_truthy(xa_air_wproof_l_fix_p(Fi, al_car(Args))) orelse
                    al_truthy(xa_air_wproof_l_tag0_p(Fi, al_car(Args), al_at(Fi, 8), 64))) of
                    true ->
                        E = xa_air_wproof_l_eval(Fi, al_car(Args), al_wrap((Fuel - 1))),
                        case (E =:= nil orelse E =:= []) of
                            true -> nil;
                            false -> al_cons(8, E)
                        end;
                    false -> nil
                end;
                false -> case ((O =:= "l.load") andalso
                    (xa_list_len(Args) =:= 3) andalso
                    al_truthy(xa_air_wproof_imm_p(al_nth(2, Args), 3))) of
                    true -> X = xa_air_h2l_vs_root(al_nth(1, Args), al_at(Fi, 3)),
                    case ((not (X =:= nil orelse X =:= [])) andalso
                        (al_truthy(xa_air_wproof_l_vec_kind_p(Fi, X)) orelse
                            al_truthy(xa_air_wproof_l_vec_p(Fi, X, xa_air_wproof_l_def_blk(Fi, al_car(al_car(xa_air_inst_dsts(Ins)))), 64)))) of
                        true -> [1 | [0 | [al_cons(X, 1)]]];
                        false -> nil
                    end;
                    false -> case ((O =:= "l.shl") andalso al_truthy(xa_air_wproof_imm_p(al_nth(1, Args), 3))) of
                        true -> E_1 = xa_air_wproof_l_iev(Fi, al_car(Args), Fuel),
                        case ((is_list(E_1) andalso E_1 =/= []) andalso
                            (al_car(E_1) == 1) andalso
                            al_truthy(xa_air_wproof_small_nf_p(al_cdr(E_1)))) of
                            true -> al_cons(8, al_cdr(E_1));
                            false -> nil
                        end;
                        false -> case ((O =:= "l.sar") andalso al_truthy(xa_air_wproof_imm_p(al_nth(1, Args), 3))) of
                            true -> E_2 = xa_air_wproof_l_iev(Fi, al_car(Args), Fuel),
                            case ((is_list(E_2) andalso E_2 =/= []) andalso (al_car(E_2) == 8)) of
                                true -> al_cons(1, al_cdr(E_2));
                                false -> nil
                            end;
                            false -> case ((O =:= "l.add.ovf") orelse (O =:= "l.sub.ovf") orelse (O =:= "l.add")) of
                                true -> xa_air_wproof_l_ieval_add(Fi, O, Args, Fuel);
                                false -> case (O =:= "l.mul.ovf") of
                                    true -> xa_air_wproof_l_ieval_mul(Fi, Args, Fuel);
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% `(scale . form)` of an AIR-L integer add or subtract: both operands at one scale, or an immediate (either order for
%% an add) divisible by the scale; a wrapping `l.add` only over small length forms (no `i64` wrap is possible).
xa_air_wproof_l_ieval_add(Fi, O, Args0, Fuel) ->
    Args = case ((not (O =:= "l.sub.ovf")) andalso (xa_air_v_op_tag(al_nth(0, Args0)) =:= 'imm-i')) of
        true -> [al_nth(1, Args0), al_nth(0, Args0)];
        false -> Args0
    end,
    Ea = xa_air_wproof_l_ieval(Fi, al_nth(0, Args), al_wrap((Fuel - 1))),
    B = al_nth(1, Args),
    Eb = case (Ea =:= nil orelse Ea =:= []) of
        true -> nil;
        false -> case (xa_air_v_op_tag(B) =:= 'imm-i') of
            true -> M = xa_air_v_op_arg1(B),
            case (is_number(M) andalso
                (al_mod(M, al_car(Ea)) == 0) andalso
                al_truthy(xa_air_lin_ok_p(al_wrap(al_div(M, al_car(Ea)))))) of
                true -> [al_car(Ea) | [al_wrap(al_div(M, al_car(Ea)))]];
                false -> nil
            end;
            false -> xa_air_wproof_l_ieval(Fi, B, al_wrap((Fuel - 1)))
        end
    end,
    S = case (O =:= "l.sub.ovf") of
        true -> -1;
        false -> 1
    end,
    Sum = case ((Eb =:= nil orelse Eb =:= []) orelse (not (al_car(Ea) == al_car(Eb)))) of
        true -> nil;
        false -> xa_air_wproof_nf_add(al_cdr(Ea), al_cdr(Eb), S)
    end,
    case (Sum =:= nil orelse Sum =:= []) of
        true -> nil;
        false -> case ((O =:= "l.add") andalso (not al_truthy(xa_air_wproof_small_nf_p(Sum)))) of
            true -> nil;
            false -> al_cons(al_car(Ea), Sum)
        end
    end.

%% `(scale . form)` of a checked AIR-L multiply by an immediate (either order): `m * scale * form`, at scale 8 when that
%% factor is a multiple of 8, else at scale 1.
xa_air_wproof_l_ieval_mul(Fi, Args, Fuel) ->
    A = al_nth(0, Args),
    B = al_nth(1, Args),
    ImmA = (xa_air_v_op_tag(A) =:= 'imm-i'),
    M = case al_truthy(ImmA) of
        true -> xa_air_v_op_arg1(A);
        false -> case (xa_air_v_op_tag(B) =:= 'imm-i') of
            true -> xa_air_v_op_arg1(B);
            false -> nil
        end
    end,
    E = case is_number(M) of
        true ->
            xa_air_wproof_l_iev(
                Fi,
                case al_truthy(ImmA) of
                    true -> B;
                    false -> A
                end,
                Fuel
            );
        false -> nil
    end,
    F = case (E =:= nil orelse E =:= []) of
        true -> 0;
        false -> (M * al_car(E))
    end,
    case ((E =:= nil orelse E =:= []) orelse (not al_truthy(xa_air_lin_ok_p(F)))) of
        true -> nil;
        false -> case (al_mod(F, 8) == 0) of
            true -> X = xa_air_wproof_nf_scale(al_cdr(E), al_wrap(al_div(F, 8)), nil),
            case (X =:= nil orelse X =:= []) of
                true -> nil;
                false -> al_cons(8, X)
            end;
            false -> X_1 = xa_air_wproof_nf_scale(al_cdr(E), F, nil),
            case (X_1 =:= nil orelse X_1 =:= []) of
                true -> nil;
                false -> al_cons(1, X_1)
            end
        end
    end.

%% True for a normal form whose raw `i64` sum of two or `l.shl 3` scaling cannot wrap: at most 4 terms, coefficient
%% magnitudes summing to at most 1024, and a Pillar C bounded constant (lengths stay below 2^48, value below 2^59).
xa_air_wproof_small_nf_p(E) ->
    case (xa_list_len(al_cdr(E)) =< 4) of
        true ->
            case al_truthy(xa_air_lin_ok_p(al_car(E))) of
                true ->
                    (xa_air_wproof_small_ts_p(al_cdr(E), 0) =< 1024);
                false -> nil
            end;
        false -> nil
    end.

%% Sum of the coefficient magnitudes of `ts` (from `acc`).
xa_air_wproof_small_ts_p(Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false ->
            xa_air_wproof_small_ts_p(
                al_cdr(Ts),
                (Acc + case (al_cdr(al_car(Ts)) < 0) of
                    true -> (0 - al_cdr(al_car(Ts)));
                    false -> al_cdr(al_car(Ts))
                end)
            )
    end.

%% Relations the AIR-L condition `c-op` having value `truth` establishes (the H2L lowering patterns of `h.num.eq`).
xa_air_wproof_l_cond_rels(Fi, COp, Truth) ->
    Ins = xa_air_wproof_l_def(Fi, COp),
    R = case (Ins =:= nil orelse Ins =:= []) of
        true -> xa_air_h2l_vs_root(COp, al_at(Fi, 3));
        false -> nil
    end,
    case ((Ins =:= nil orelse Ins =:= []) andalso is_list(R)) of
        true -> xa_air_wproof_l_join_rels(Fi, R, Truth);
        false -> xa_air_wproof_l_cmp_rels(Fi, Ins, Truth)
    end.

%% Relations of a `b1` join parameter `r`: those every incoming argument establishes with value `truth`.
xa_air_wproof_l_join_rels(Fi, R, Truth) ->
    Pd = xa_sb_get_val(R, al_car(al_at(Fi, 4))),
    Eds = case (Pd =:= nil orelse Pd =:= []) of
        true -> nil;
        false -> xa_sb_get_val(xa_air_blk_name(al_at(al_at(Fi, 1), al_car(Pd))), al_cdr(al_at(Fi, 4)))
    end,
    case (Eds =:= nil orelse Eds =:= []) of
        true -> nil;
        false -> xa_air_wproof_l_join_eds(Fi, Eds, al_cdr(Pd), Truth, nil, true)
    end.

%% Intersection over incoming edges `eds` of the relations their argument `j` establishes.
xa_air_wproof_l_join_eds(Fi, Eds, J, Truth, Acc, First) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> Acc;
        false ->
            Args = al_cdr(al_car(Eds)),
            Rs = case (J < xa_list_len(Args)) of
                true -> xa_air_wproof_l_cmp_rels(Fi, xa_air_wproof_l_def(Fi, al_nth(J, Args)), Truth);
                false -> nil
            end,
            case (Rs =:= nil orelse Rs =:= []) of
                true -> nil;
                false ->
                    xa_air_wproof_l_join_eds(
                        Fi,
                        al_cdr(Eds),
                        J,
                        Truth,
                        case al_truthy(First) of
                            true -> Rs;
                            false -> xa_air_wproof_rels_and(Acc, Rs, nil)
                        end,
                        nil
                    )
            end
    end.

%% Relations of one AIR-L comparison instruction `ins` with value `truth`.
xa_air_wproof_l_cmp_rels(Fi0, Ins, Truth) ->
    Fi = case (Ins =:= nil orelse Ins =:= []) of
        true -> Fi0;
        false -> xa_air_wproof_fi_at(Fi0, xa_air_wproof_l_def_blk(Fi0, al_car(al_car(xa_air_inst_dsts(Ins)))))
    end,
    O = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(Ins))
    end,
    Args = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    A = case (xa_list_len(Args) =:= 2) of
        true -> xa_air_wproof_l_def(Fi, al_nth(0, Args));
        false -> nil
    end,
    B = case (xa_list_len(Args) =:= 2) of
        true -> xa_air_wproof_l_def(Fi, al_nth(1, Args));
        false -> nil
    end,
    case (not (xa_list_len(Args) =:= 2)) of
        true -> nil;
        false -> case ((O =:= "l.eq") andalso
            al_truthy(Truth) andalso
            (not (A =:= nil orelse A =:= [])) andalso
            (not (B =:= nil orelse B =:= [])) andalso
            (al_str(xa_air_inst_op(A)) =:= "l.val.bits") andalso
            (al_str(xa_air_inst_op(B)) =:= "l.val.bits")) of
            true -> xa_air_wproof_l_diff_rel(
                xa_air_wproof_l_eval(Fi, al_car(xa_air_inst_args(A)), 32),
                xa_air_wproof_l_eval(Fi, al_car(xa_air_inst_args(B)), 32)
            );
            false -> case ((O =:= "l.eq") andalso al_truthy(Truth)) of
                true -> Ea = xa_air_wproof_l_ieval(Fi, al_nth(0, Args), 32),
                Eb = xa_air_wproof_l_ieval(Fi, al_nth(1, Args), 32),
                case ((is_list(Ea) andalso Ea =/= []) andalso
                    (is_list(Eb) andalso Eb =/= []) andalso
                    (al_car(Ea) == al_car(Eb))) of
                    true -> xa_air_wproof_l_diff_rel(al_cdr(Ea), al_cdr(Eb));
                    false -> nil
                end;
                false -> case ((((O =:= "l.ne") andalso al_truthy(Truth)) orelse
                        ((O =:= "l.eq") andalso (not al_truthy(Truth)))) andalso
                    al_truthy(xa_air_wproof_imm_p(al_nth(1, Args), 7)) andalso
                    (not (A =:= nil orelse A =:= [])) andalso
                    (al_str(xa_air_inst_op(A)) =:= "l.val.bits")) of
                    true -> Q = xa_air_wproof_l_def(Fi, al_car(xa_air_inst_args(A))),
                    Qa = case (Q =:= nil orelse Q =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Q)
                    end,
                    case ((xa_air_wproof_rt_name(Q) =:= "rt_b_num_eq") andalso (xa_list_len(Qa) =:= 3)) of
                        true ->
                            xa_air_wproof_l_diff_rel(
                                xa_air_wproof_l_eval(Fi, al_nth(1, Qa), 32),
                                xa_air_wproof_l_eval(Fi, al_nth(2, Qa), 32)
                            );
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% `(list ea - eb)` when both forms exist and the difference has a length term, else nil.
xa_air_wproof_l_diff_rel(Ea, Eb) ->
    D = case ((Ea =:= nil orelse Ea =:= []) orelse (Eb =:= nil orelse Eb =:= [])) of
        true -> nil;
        false -> xa_air_lin_sub(Ea, Eb, 0)
    end,
    case ((is_list(D) andalso D =/= []) andalso al_pairp(al_cdr(D))) of
        true -> [D];
        false -> nil
    end.

%% W1 relation of the AIR-L value `r` defined by a surviving `*-vec-make N fill` (`len(r) = eval(N)`), or by the
%% lowered `h.vec.new` (a plain vector `l.alloc` with subtag 104 whose count word holds `k`: `len(r) = k`), else nil.
xa_air_wproof_l_ctor_rel(Fi, R) ->
    Ins = xa_air_h2l_vs_def_inst(R, al_at(Fi, 2), al_at(Fi, 1)),
    Cn = xa_air_wproof_rt_name(Ins),
    Args = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    K = case ((not (Ins =:= nil orelse Ins =:= [])) andalso (al_str(xa_air_inst_op(Ins)) =:= "l.tag")) of
        true -> xa_air_wproof_vec_count(xa_air_wproof_obj_atoms(Fi, R));
        false -> nil
    end,
    case is_number(K) of
        true -> [(0 - K) | [al_cons(R, 1)]];
        false -> case (is_list(Cn) andalso al_truthy(xa_air_wproof_make_rt_p(Cn)) andalso (xa_list_len(Args) =:= 3)) of
            true -> En = xa_air_wproof_l_eval(Fi, al_nth(1, Args), 32),
            case (En =:= nil orelse En =:= []) of
                true -> nil;
                false -> xa_air_lin_sub([0 | [al_cons(R, 1)]], En, 0)
            end;
            false -> nil
        end
    end.

%% `(t . clause)` of the `wproof` attribute in an instruction or terminator attribute list, else nil.
xa_air_wproof_clause_of(Attrs) ->
    xa_air_v_get_attr(Attrs, "wproof").

%% Attribute list `attrs` without its `wproof` clause.
xa_air_wproof_drop_clause(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Attrs)) andalso (al_str(al_car(al_car(Attrs))) =:= "wproof")) of
            true -> xa_air_wproof_drop_clause(al_cdr(Attrs), Acc);
            false -> xa_air_wproof_drop_clause(al_cdr(Attrs), al_cons(al_car(Attrs), Acc))
        end
    end.

%% Entry facts `(I . canon)` that the witness list `wits` (`(I KIND FACT)`) claims.
xa_air_wproof_wit_facts(Wits, Acc) ->
    case (Wits =:= nil orelse Wits =:= []) of
        true -> lists:reverse(Acc);
        false ->
            W = al_car(Wits),
            case ((is_list(W) andalso W =/= []) andalso
                is_number(al_nth(0, W)) andalso
                al_pairp(al_cdr(W)) andalso
                al_pairp(al_cdr(al_cdr(W))) andalso
                al_pairp(al_nth(2, W))) of
                true -> xa_air_wproof_wit_facts(al_cdr(Wits), al_cons(al_cons(al_nth(0, W), al_nth(2, W)), Acc));
                false -> xa_air_wproof_wit_facts(al_cdr(Wits), al_cons(bad, Acc))
            end
    end.

%% True when the site in block `b` (instruction `i`, -1 for the terminator) of the AIR-L function of record `fi`, with
%% call operands `args` and `wproof` clause `cl`, re-derives every claimed fact from the final AIR-L: W1/W2 relations
%% through xa-air-wproof-site-facts (a `shape` fact by containment of its atoms), and W3 only from the entry facts of a
%% `(wproof-body twin ...)` function whose parameters block 0 never rebinds and whose entry reaches the site kill-free.
xa_air_wproof_l_site_ok_p(Fi, B, I, Args, Cl, Ins) ->
    Wits = case ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl)) andalso al_pairp(al_nth(2, Cl))) of
        true -> al_cdr(al_nth(2, Cl));
        false -> nil
    end,
    Need = xa_air_wproof_wit_facts(Wits, nil),
    Fn = al_at(Fi, 0),
    case ((Need =:= nil orelse Need =:= []) orelse al_truthy(xa_air_wproof_fact_mem_p(bad, Need))) of
        true -> nil;
        false ->
            W12 = xa_air_wproof_site_facts(Fi, B, I, Args, Ins, true),
            Gefs = xa_air_wproof_fit_facts(xa_air_wproof_twin_facts(Fn), Fn, nil),
            Roots = case (Gefs =:= nil orelse Gefs =:= []) of
                true -> nil;
                false -> xa_air_wproof_arg_roots(Args, al_at(Fi, 3), nil)
            end,
            W3 = case ((Gefs =:= nil orelse Gefs =:= []) orelse
                (not al_truthy(xa_air_wproof_kf_p(Fi, #{}, 0, -1, B, I)))) of
                true -> nil;
                false -> xa_air_wproof_w3_facts(Gefs, xa_air_fn_params(Fn), Roots, xa_air_wproof_pos_map(Roots, 0, #{}), nil)
            end,
            Have = xa_air_wproof_facts_union(W12, W3),
            xa_air_wproof_facts_sub_p(
                Need,
                xa_air_wproof_facts_union(Have, xa_air_wproof_shape_up(Need, Have, nil))
            )
    end.

%% Checked operands, callee and attributes of one AIR-L call site `(callee-op args attrs)`: unchanged when its clause
%% re-derives (operand names refreshed in `ops`), else demoted to the checked same-rep partner without a clause;
%% `strict` collects an error instead of demoting. Returns `(vec args attrs err)`.
xa_air_wproof_l_site(Fi, B, I, Args, Attrs, Ins, Strict) ->
    Cn = xa_air_v_callee_name(Args),
    Cl = xa_air_wproof_clause_of(Attrs),
    Fname = xa_air_fn_name(al_at(Fi, 0)),
    Ok = case (is_list(Cl) andalso Cl =/= []) of
        true ->
            xa_air_wproof_l_site_ok_p(Fi, B, I, al_cdr(Args), al_cdr(Cl), Ins);
        false -> nil
    end,
    Pt = xa_air_wproof_partner(Cn),
    case al_truthy(Ok) of
        true -> al_vec([
            Args,
            xa_append_fast(
                xa_air_wproof_drop_clause(Attrs, nil),
                [
                    [
                        "wproof",
                        [
                            al_car(al_cdr(Cl)),
                            al_cons("ops", xa_air_wproof_op_names(al_cdr(Args), nil)),
                            al_nth(2, al_cdr(Cl))
                        ]
                    ]
                ]
            ),
            nil
        ]);
        false -> case al_truthy(Strict) of
            true -> al_vec([
                Args,
                Attrs,
                ("[AIR verify] " ++ (Fname ++ (": call of worker " ++ (Cn ++ " without a valid (wproof ...) witness (C-U1/C-U2)"))))
            ]);
            false -> case (Pt =:= nil orelse Pt =:= []) of
                true -> error(("wproof: no same-rep demotion target for " ++ Fname));
                false -> al_vec([
                    al_cons([xa_air_v_op_tag(al_car(Args)), Pt], al_cdr(Args)),
                    xa_air_wproof_drop_clause(Attrs, nil),
                    nil
                ])
            end
        end
    end.

%% True when operands `args` of opcode `op` are a direct call of a worker in `ws` (the twins the gate retargeted this
%% function to, plus every module twin for the backstop); a merely worker-named user function is never a worker.
xa_air_wproof_worker_call_p(Op, Args, Ws) ->
    case ((Op =:= "call") orelse
        (Op =:= "call.u") orelse
        (Op =:= "tailcall") orelse
        (Op =:= "tailcall.u")) of
        true ->
            case (is_list(Args) andalso Args =/= []) of
                true ->
                    case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                        true ->
                            xa_sb_has_p(xa_air_v_callee_name(Args), Ws);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Worker set of function `fn`: the targets its `wproof-calls` attribute names, added to `acc`.
xa_air_wproof_fn_workers(Fn, Acc) ->
    xa_air_wproof_names_set(xa_air_wproof_calls_of(Fn), Acc).

%% Names of the `wproof-calls` attribute of `fn`.
xa_air_wproof_calls_of(Fn) ->
    xa_air_wproof_attr_tail(xa_air_fn_attrs(Fn), "wproof-calls").

%% Tail (after the key) of the first list attribute `(key ...)` of `attrs`, else nil.
xa_air_wproof_attr_tail(Attrs, K) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Attrs)) andalso (al_str(al_car(al_car(Attrs))) =:= K)) of
            true -> al_cdr(al_car(Attrs));
            false -> xa_air_wproof_attr_tail(al_cdr(Attrs), K)
        end
    end.

%% Set `acc` with every string of `xs` added.
xa_air_wproof_names_set(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            xa_air_wproof_names_set(
                al_cdr(Xs),
                case is_list(al_car(Xs)) of
                    true -> xa_sb_put(al_car(Xs), true, Acc);
                    false -> Acc
                end
            )
    end.

%% True when some instruction or terminator of `fn` calls a worker of `ws` or carries a `wproof` clause.
xa_air_wproof_l_has_sites_p(Fn, Ws) ->
    Blocks = xa_air_fn_blocks(Fn),
    xa_air_wproof_l_has_blks(Blocks, 0, al_len(Blocks), Ws).

%% Scan of blocks `b..nb-1` for xa-air-wproof-l-has-sites-p.
xa_air_wproof_l_has_blks(Blocks, B, Nb, Ws) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Insts = xa_air_blk_insts(Blk),
            case case (not (Term =:= nil orelse Term =:= [])) of
                true ->
                    case xa_air_wproof_worker_call_p(al_str(xa_air_term_op(Term)), xa_air_term_args(Term), Ws) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            al_pairp(xa_air_wproof_clause_of(xa_air_term_attrs(Term)))
                    end;
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_wproof_l_has_insts(Insts, 0, al_len(Insts), Ws) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_air_wproof_l_has_blks(Blocks, al_wrap((B + 1)), Nb, Ws)
                    end
            end
    end.

%% Scan of instructions `i..n-1` for xa-air-wproof-l-has-sites-p.
xa_air_wproof_l_has_insts(Insts, I, N, Ws) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_at(Insts, I),
            case xa_air_wproof_worker_call_p(al_str(xa_air_inst_op(Ins)), xa_air_inst_args(Ins), Ws) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_pairp(xa_air_wproof_clause_of(xa_air_inst_attrs(Ins)))
            end
        end) of
            true -> true;
            false -> xa_air_wproof_l_has_insts(Insts, al_wrap((I + 1)), N, Ws)
        end
    end.

%% Checked copies of instructions `i..n-1` of block `b`: `(insts . errs)`.
xa_air_wproof_l_insts(Fi, Insts, I, N, B, Ins, Strict, Acc, Errs) ->
    case (I >= N) of
        true -> al_cons(lists:reverse(Acc), Errs);
        false ->
            X = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(X)),
            Args = xa_air_inst_args(X),
            Site = case xa_air_wproof_worker_call_p(Op, Args, al_at(Fi, 9)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_pairp(xa_air_wproof_clause_of(xa_air_inst_attrs(X)))
            end,
            R = case al_truthy(Site) of
                true -> xa_air_wproof_l_site(Fi, B, I, Args, xa_air_inst_attrs(X), Ins, Strict);
                false -> nil
            end,
            xa_air_wproof_l_insts(
                Fi,
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Ins,
                Strict,
                al_cons(case (R =:= nil orelse R =:= []) of
                    true -> X;
                    false ->
                        xa_air_mk_inst(
                            xa_air_inst_dsts(X),
                            xa_air_inst_op(X),
                            al_at(R, 0),
                            xa_air_inst_facts(X),
                            xa_air_inst_src(X),
                            al_at(R, 1)
                        )
                end, Acc),
                case ((not (R =:= nil orelse R =:= [])) andalso is_list(al_at(R, 2))) of
                    true -> al_cons(al_at(R, 2), Errs);
                    false -> Errs
                end
            )
    end.

%% Checked copies of blocks `b..nb-1`: `(blocks . errs)`.
xa_air_wproof_l_blks(Fi, B, Nb, Ins, Strict, Acc, Errs) ->
    case (B >= Nb) of
        true -> al_cons(lists:reverse(Acc), Errs);
        false ->
            Blk = al_at(al_at(Fi, 1), B),
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_wproof_l_insts(Fi, Insts, 0, al_len(Insts), B, Ins, Strict, nil, Errs),
            Term = xa_air_blk_term(Blk),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            Tsite = case (not (Term =:= nil orelse Term =:= [])) of
                true ->
                    case xa_air_wproof_worker_call_p(Top, xa_air_term_args(Term), al_at(Fi, 9)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            al_pairp(xa_air_wproof_clause_of(xa_air_term_attrs(Term)))
                    end;
                false -> nil
            end,
            Tr = case al_truthy(Tsite) of
                true -> xa_air_wproof_l_site(Fi, B, -1, xa_air_term_args(Term), xa_air_term_attrs(Term), Ins, Strict);
                false -> nil
            end,
            Nterm = case (Tr =:= nil orelse Tr =:= []) of
                true -> Term;
                false -> xa_air_mk_term(xa_air_term_op(Term), al_at(Tr, 0), xa_air_term_src(Term), al_at(Tr, 1))
            end,
            xa_air_wproof_l_blks(
                Fi,
                al_wrap((B + 1)),
                Nb,
                Ins,
                Strict,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_air_list_to_vec(al_car(Ir)),
                    Nterm,
                    xa_air_blk_attrs(Blk)
                ), Acc),
                case ((not (Tr =:= nil orelse Tr =:= [])) andalso is_list(al_at(Tr, 2))) of
                    true -> al_cons(al_at(Tr, 2), al_cdr(Ir));
                    false -> al_cdr(Ir)
                end
            )
    end.

%% `(fn' . errs)` after re-deriving every `wproof` site of AIR-L function `fn` whose callee is in the worker set `ws`
%% or that carries a clause (demoting, or with `strict` reporting).
xa_air_wproof_l_run(Fn, Strict, Ws) ->
    case (not al_truthy(xa_air_wproof_l_has_sites_p(Fn, Ws))) of
        true -> [Fn];
        false ->
            Fi = xa_air_wproof_fi_ws(xa_air_wproof_l_info(Fn), Ws),
            Ins = xa_air_wproof_rels_walk(Fi, al_at(Fi, 6), true, #{}),
            R = xa_air_wproof_l_blks(Fi, 0, al_len(al_at(Fi, 1)), Ins, Strict, nil, nil),
            al_cons(xa_air_mk_fn(
    xa_air_fn_name(Fn),
    xa_air_fn_params(Fn),
    xa_air_fn_rets(Fn),
    xa_air_fn_effects(Fn),
    xa_air_fn_caps(Fn),
    xa_air_list_to_vec(al_car(R)),
    xa_air_fn_valtbl(Fn),
    xa_air_fn_valord(Fn),
    xa_air_fn_blkidx(Fn),
    xa_air_fn_attrs(Fn)
), al_cdr(R))
    end.

%% AIR-L revalidation, the last step of `xa-air-opt-l-fn`: a `wproof` site whose witness no longer re-derives is
%% demoted to its checked same-rep partner (`<name>` for `__air_u_<name>`); a function without sites is unchanged.
xa_air_wproof_l_check(Lfn) ->
    al_car(xa_air_wproof_l_run(Lfn, nil, xa_air_wproof_fn_workers(Lfn, #{}))).

%% Symbol operands of `ops` naming a worker of `ws` outside the callee position (C-U2), as errors consed onto `acc`.
xa_air_wproof_u2_ops(Ops, Fname, Ws, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            O = al_car(Ops),
            xa_air_wproof_u2_ops(
                al_cdr(Ops),
                Fname,
                Ws,
                case ((is_list(O) andalso O =/= []) andalso
                    ((al_car(O) =:= 'imm-sym') orelse (al_car(O) =:= 'imm-str')) andalso
                    al_truthy(xa_sb_has_p(al_str(al_nth(1, O)), Ws))) of
                    true -> al_cons(("[AIR verify] " ++ (Fname ++ (": worker " ++ (al_str(al_nth(1, O)) ++ " referenced outside a direct call (C-U2)")))), Acc);
                    false -> Acc
                end
            )
    end.

%% C-U2 errors of blocks `b..nb-1`: a worker of `ws` named by any operand other than a direct call's callee.
xa_air_wproof_u2_blks(Blocks, B, Nb, Fname, Ws, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            A1 = case (Term =:= nil orelse Term =:= []) of
                true -> Acc;
                false ->
                    xa_air_wproof_u2_ops(
                        case al_truthy(xa_air_wproof_worker_call_p(al_str(xa_air_term_op(Term)), xa_air_term_args(Term), Ws)) of
                            true -> al_cdr(xa_air_term_args(Term));
                            false -> xa_air_term_args(Term)
                        end,
                        Fname,
                        Ws,
                        Acc
                    )
            end,
            xa_air_wproof_u2_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Fname,
                Ws,
                xa_air_wproof_u2_insts(xa_air_blk_insts(Blk), 0, Fname, Ws, A1)
            )
    end.

%% C-U2 errors of instructions `i..`.
xa_air_wproof_u2_insts(Insts, I, Fname, Ws, Acc) ->
    case (I >= al_len(Insts)) of
        true -> Acc;
        false ->
            X = al_at(Insts, I),
            Args = xa_air_inst_args(X),
            xa_air_wproof_u2_insts(
                Insts,
                al_wrap((I + 1)),
                Fname,
                Ws,
                xa_air_wproof_u2_ops(
                    case al_truthy(xa_air_wproof_worker_call_p(al_str(xa_air_inst_op(X)), Args, Ws)) of
                        true -> al_cdr(Args);
                        false -> Args
                    end,
                    Fname,
                    Ws,
                    Acc
                )
            )
    end.

%% Verifier backstop over a module's functions `fns` (C-U1, C-U2, C-F1..C-F3, C-N1) given the module's twins `tm`:
%% every call of a worker (a module twin or a target the function's `wproof-calls` names) must re-derive its `wproof`
%% clause (rejecting instead of demoting), no operand names a worker outside a direct call, and the claim facts obey
%% xa-air-wproof-fact-errs; errors are consed onto `errs`.
xa_air_wproof_verify_fns(Fns, Tm, Errs) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Errs;
        false ->
            Fn = al_car(Fns),
            Blocks = xa_air_fn_blocks(Fn),
            Fname = al_str(xa_air_fn_name(Fn)),
            Ws = xa_air_wproof_fn_workers(Fn, Tm),
            E1 = case ((is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) andalso
                al_truthy(xa_air_wproof_l_has_sites_p(Fn, Ws))) of
                true -> xa_append_fast(al_cdr(xa_air_wproof_l_run(Fn, true, Ws)), Errs);
                false -> Errs
            end,
            E2 = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
                true -> xa_air_wproof_u2_blks(Blocks, 0, al_len(Blocks), Fname, Ws, E1);
                false -> E1
            end,
            E3 = case al_truthy(xa_air_wproof_cert_left_p(xa_air_fn_params(Fn))) of
                true -> al_cons(("[AIR verify] " ++ (Fname ++ ": internal (cert ...) fact on a parameter (C-F2)")), E2);
                false -> E2
            end,
            E4 = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
                true -> xa_air_wproof_fact_errs(Fn, Fname, E3);
                false -> E3
            end,
            xa_air_wproof_verify_fns(al_cdr(Fns), Tm, E4)
    end.

%% Map of every twin of `fns` (name -> its `wproof-body` entry facts).
xa_air_wproof_twin_map(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Efs = xa_air_wproof_twin_facts(al_car(Fns)),
            xa_air_wproof_twin_map(
                al_cdr(Fns),
                case (Efs =:= nil orelse Efs =:= []) of
                    true -> Acc;
                    false -> xa_sb_put(xa_air_fn_name(al_car(Fns)), Efs, Acc)
                end
            )
    end.

%% Errors for the sites among `ops`-carrying instructions `xs` (instructions or terminators as `(op args attrs)`)
%% whose clause facts differ from the entry list of the twin they enter (`tm`).
xa_air_wproof_xchk(Xs, Tm, Fname, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            X = al_car(Xs),
            Cl = xa_air_wproof_clause_of(al_nth(2, X)),
            Cn = xa_air_v_callee_name(al_nth(1, X)),
            Want = case is_list(Cn) of
                true -> xa_sb_get_val(Cn, Tm);
                false -> nil
            end,
            Have = case ((is_list(Cl) andalso Cl =/= []) andalso
                al_pairp(al_cdr(Cl)) andalso
                al_pairp(al_cdr(al_cdr(Cl))) andalso
                al_pairp(al_nth(2, al_cdr(Cl)))) of
                true -> xa_air_wproof_wit_facts(al_cdr(al_nth(2, al_cdr(Cl))), nil);
                false -> nil
            end,
            xa_air_wproof_xchk(
                al_cdr(Xs),
                Tm,
                Fname,
                case ((is_list(Cl) andalso Cl =/= []) andalso
                    (is_list(Want) andalso Want =/= []) andalso
                    (not (al_truthy(xa_air_wproof_facts_sub_p(Want, Have)) andalso
                        al_truthy(xa_air_wproof_facts_sub_p(Have, Want))))) of
                    true -> al_cons(("[AIR verify] " ++ (Fname ++ (": wproof site of " ++ (Cn ++ " does not match its twin entry facts")))), Acc);
                    false -> Acc
                end
            )
    end.

%% `(op args attrs)` triples of every instruction and terminator of blocks `b..nb-1`.
xa_air_wproof_triples(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            A1 = case (Term =:= nil orelse Term =:= []) of
                true -> Acc;
                false -> al_cons([xa_air_term_op(Term), xa_air_term_args(Term), xa_air_term_attrs(Term)], Acc)
            end,
            xa_air_wproof_triples(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_wproof_triples_insts(xa_air_blk_insts(Blk), 0, A1)
            )
    end.

%% Triples of instructions `i..`.
xa_air_wproof_triples_insts(Insts, I, Acc) ->
    case (I >= al_len(Insts)) of
        true -> Acc;
        false ->
            X = al_at(Insts, I),
            xa_air_wproof_triples_insts(
                Insts,
                al_wrap((I + 1)),
                al_cons([xa_air_inst_op(X), xa_air_inst_args(X), xa_air_inst_attrs(X)], Acc)
            )
    end.

%% Module backstop: xa-air-wproof-verify-fns over `fns`, plus every `wproof` site's facts against the entry list of the
%% twin it enters (a twin whose entry list claims a fact one of its sites does not witness is rejected).
xa_air_wproof_verify_mod(Fns, Errs) ->
    Tm = xa_air_wproof_twin_map(Fns, #{}),
    xa_air_wproof_verify_xmod(Fns, Tm, xa_air_wproof_verify_fns(Fns, Tm, Errs)).

%% Cross-check loop of xa-air-wproof-verify-mod.
xa_air_wproof_verify_xmod(Fns, Tm, Errs) ->
    case ((Fns =:= nil orelse Fns =:= []) orelse (al_len(Tm) =:= 0)) of
        true -> Errs;
        false ->
            Blocks = xa_air_fn_blocks(al_car(Fns)),
            xa_air_wproof_verify_xmod(
                al_cdr(Fns),
                Tm,
                case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
                    true ->
                        xa_air_wproof_xchk(
                            xa_air_wproof_triples(Blocks, 0, al_len(Blocks), nil),
                            Tm,
                            al_str(xa_air_fn_name(al_car(Fns))),
                            Errs
                        );
                    false -> Errs
                end
            )
    end.

%% True when a parameter of `ps` carries an internal `cert` wrapper.
xa_air_wproof_cert_left_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_wproof_cert_in_p(xa_air_v_param_facts(al_car(Ps)))) of
            true -> true;
            false -> xa_air_wproof_cert_left_p(al_cdr(Ps))
        end
    end.

%% True when the fact list `fs` holds a `cert` wrapper.
xa_air_wproof_cert_in_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso (al_str(al_car(al_car(Fs))) =:= "cert")) of
            true -> true;
            false -> xa_air_wproof_cert_in_p(al_cdr(Fs))
        end
    end.

%% True when instruction `i` of `insts` cannot kill a witness whose operand chain holds the roots of `own`: a safe
%% instruction (xa-air-wproof-safe-inst-p), or a store into a still-unescaped fresh allocation outside that chain.
xa_air_wproof_kf_inst_p(Fi, Own, Insts, I) ->
    Ins = al_at(Insts, I),
    Args = xa_air_inst_args(Ins),
    B = case ((al_str(xa_air_inst_op(Ins)) =:= "l.store") andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args))) of
        true -> xa_air_h2l_vs_root(al_nth(1, Args), al_at(Fi, 3));
        false -> nil
    end,
    Ve = case ((B =:= nil orelse B =:= []) orelse maps:is_key(B, Own)) of
        true -> nil;
        false -> xa_air_v_val_entry(B, al_at(Fi, 2))
    end,
    D = case (is_list(Ve) andalso Ve =/= []) of
        true -> xa_air_h2l_vs_def_inst(B, al_at(Fi, 2), al_at(Fi, 1));
        false -> nil
    end,
    O = case (D =:= nil orelse D =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(D))
    end,
    case xa_air_wproof_safe_inst_p(Ins) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case ((O =:= "l.alloc") orelse (O =:= "l.alloc.fill")) of
                true ->
                    case al_truthy(xa_air_wproof_dsts_have_p(xa_air_inst_dsts(D), B)) of
                        true ->
                            case (xa_air_blk_insts(al_at(al_at(Fi, 1), al_nth(3, Ve))) =:= Insts) of
                                true ->
                                    case (al_nth(4, Ve) < I) of
                                        true ->
                                            xa_air_wproof_noesc_p(Fi, B, Insts, al_wrap((al_nth(4, Ve) + 1)), I);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when instructions `k..i` of `insts` use the allocation `b` only as an `l.store` base: no tag, call, stored
%% value, address arithmetic or other alias of it exists yet, so a store into it cannot reach a witnessed value.
xa_air_wproof_noesc_p(Fi, B, Insts, K, I) ->
    X = case (K > I) of
        true -> nil;
        false -> al_at(Insts, K)
    end,
    As = case (X =:= nil orelse X =:= []) of
        true -> nil;
        false -> xa_air_inst_args(X)
    end,
    St = ((not (X =:= nil orelse X =:= [])) andalso
        (al_str(xa_air_inst_op(X)) =:= "l.store") andalso
        (is_list(As) andalso As =/= []) andalso
        al_pairp(al_cdr(As))),
    case (X =:= nil orelse X =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_wproof_esc_p(
            case al_truthy(St) of
                true -> al_cons(al_car(As), al_cdr(al_cdr(As)));
                false -> As
            end,
            B,
            al_at(Fi, 3)
        )) of
            true -> nil;
            false -> xa_air_wproof_noesc_p(Fi, B, Insts, al_wrap((K + 1)), I)
        end
    end.

%% True when an operand of `ops` (nested lists included) is a variable whose root is `b`.
xa_air_wproof_esc_p(Ops, B, Subst) ->
    case (not (is_list(Ops) andalso Ops =/= [])) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso (xa_air_h2l_vs_root(al_car(Ops), Subst) =:= B)) of
            true -> true;
            false -> case (al_pairp(al_car(Ops)) andalso (not (xa_air_v_op_tag(al_car(Ops)) =:= var))) of
                true -> xa_air_wproof_esc_p((al_car(Ops) ++ al_cdr(Ops)), B, Subst);
                false -> xa_air_wproof_esc_p(al_cdr(Ops), B, Subst)
            end
        end
    end.

%% True when instructions `i..n-1` of `insts` are kill-free for the chain `own`.
xa_air_wproof_kf_insts_p(Fi, Own, Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_air_wproof_kf_inst_p(Fi, Own, Insts, I)) of
            true -> xa_air_wproof_kf_insts_p(Fi, Own, Insts, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Adds block `x` as a successor of each predecessor in `ps` inside dense `!vec` `sm`.
% local
% !unique: Sm: !vec, -> !vec
% -spec xa_air_wproof_succ_add_v(any(), integer(), list()) -> list().
xa_air_wproof_succ_add_v(Ps, X, Sm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Sm;
        false ->
            P = al_car(Ps),
            xa_air_wproof_succ_add_v(al_cdr(Ps), X, vec_set(Sm, P, al_cons(X, al_at(Sm, P))))
    end.

%% Builds a dense successor vector (length `nb`) once from predecessor map `preds`.
% local
% !unique: Sm: !vec, -> !vec
% -spec xa_air_wproof_succs_v(any(), integer(), integer(), list()) -> list().
xa_air_wproof_succs_v(Preds, B, Nb, Sm) ->
    case (B >= Nb) of
        true -> Sm;
        false ->
            xa_air_wproof_succs_v(
                Preds,
                al_wrap((B + 1)),
                Nb,
                xa_air_wproof_succ_add_v(maps:get(B, Preds, nil), B, Sm)
            )
    end.

%% Dense `!i64-vec` forward reachability marking `seen` on push so each block enters `work` at most once.
% local
% !unique: Seen: !i64-vec
% -spec xa_air_wproof_reach_v_push(any(), any(), list(), list(integer()), any()) -> any().
xa_air_wproof_reach_v_push(Ns, Work, Nbr, Seen, Acc) ->
    case (is_list(Ns) andalso Ns =/= []) of
        true -> Y = al_car(Ns),
        case (al_at(Seen, Y) =:= 0) of
            true ->
                xa_air_wproof_reach_v_push(
                    al_cdr(Ns),
                    al_cons(Y, Work),
                    Nbr,
                    i64_vec_set(Seen, Y, 1),
                    al_cons(Y, Acc)
                );
            false -> xa_air_wproof_reach_v_push(al_cdr(Ns), Work, Nbr, Seen, Acc)
        end;
        false -> case (Work =:= nil orelse Work =:= []) of
            true -> al_cons(Seen, Acc);
            false -> xa_air_wproof_reach_v_push(al_at(Nbr, al_car(Work)), al_cdr(Work), Nbr, Seen, Acc)
        end
    end.

%% Dense `!i64-vec` forward reachability from `work` through neighbor vector `nbr`; returns `(seen-vec . visited-list)`.
% local
% !unique: Seen: !i64-vec
% -spec xa_air_wproof_reach_v(any(), list(), list(integer()), any()) -> any().
xa_air_wproof_reach_v(Work, Nbr, Seen, Acc) ->
    xa_air_wproof_reach_v_push(Work, nil, Nbr, Seen, Acc).

%% Dense `!i64-vec` backward reachability marking `seen` on push through predecessor map `nbr`.
% local
% !unique: Seen: !i64-vec, -> !i64-vec
% -spec xa_air_wproof_reach_m_push(any(), any(), any(), list(integer())) -> list(integer()).
xa_air_wproof_reach_m_push(Ns, Work, Nbr, Seen) ->
    case (is_list(Ns) andalso Ns =/= []) of
        true -> Y = al_car(Ns),
        case (al_at(Seen, Y) =:= 0) of
            true -> xa_air_wproof_reach_m_push(al_cdr(Ns), al_cons(Y, Work), Nbr, i64_vec_set(Seen, Y, 1));
            false -> xa_air_wproof_reach_m_push(al_cdr(Ns), Work, Nbr, Seen)
        end;
        false -> case (Work =:= nil orelse Work =:= []) of
            true -> Seen;
            false -> xa_air_wproof_reach_m_push(maps:get(al_car(Work), Nbr, nil), al_cdr(Work), Nbr, Seen)
        end
    end.

%% Dense `!i64-vec` backward reachability from `work` through predecessor map `nbr`.
% local
% !unique: Seen: !i64-vec, -> !i64-vec
% -spec xa_air_wproof_reach_m(any(), any(), list(integer())) -> list(integer()).
xa_air_wproof_reach_m(Work, Nbr, Seen) ->
    xa_air_wproof_reach_m_push(Work, nil, Nbr, Seen).

%% True when every block of `ks` that can also reach the target (dense `bk` vector) is kill-free as a whole.
% local
% -spec xa_air_wproof_mid_kf_v(any(), any(), any(), list(integer())) -> any().
xa_air_wproof_mid_kf_v(Fi, Own, Ks, Bk) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case ((not (al_at(Bk, al_car(Ks)) =:= 0)) andalso
            al_truthy(begin
                Is = xa_air_blk_insts(al_at(al_at(Fi, 1), al_car(Ks))),
                (not al_truthy(xa_air_wproof_kf_insts_p(Fi, Own, Is, 0, al_len(Is))))
            end)) of
            true -> nil;
            false -> xa_air_wproof_mid_kf_v(Fi, Own, al_cdr(Ks), Bk)
        end
    end.

%% True when no instruction that may kill a witness with chain `own` lies on any path from just after instruction `j`
%% of block `q` (-1: the block start) to just before instruction `upto` of block `p` (-1: its terminator); false when
%% no such path exists. Blocks on a path through a cycle are checked whole.
xa_air_wproof_kf_p(Fi, Own, Q, J, P, Upto) ->
    Blocks = al_at(Fi, 1),
    Nb = al_len(Blocks),
    Qis = xa_air_blk_insts(al_at(Blocks, Q)),
    Pis = xa_air_blk_insts(al_at(Blocks, P)),
    Pn = case (Upto < 0) of
        true -> al_len(Pis);
        false -> Upto
    end,
    Direct = ((Q =:= P) andalso (J < Pn)),
    case (al_truthy(Direct) andalso
        (not al_truthy(xa_air_wproof_kf_insts_p(Fi, Own, Qis, al_wrap((J + 1)), Pn)))) of
        true -> nil;
        false ->
            Dr = case (al_len(Fi) > 11) of
                true -> al_at(Fi, 11);
                false -> nil
            end,
            case ((not (Dr =:= nil orelse Dr =:= [])) andalso
                (al_at(Dr, Q) >= 0) andalso
                (al_at(Dr, Q) >= al_at(Dr, P))) of
                true -> Direct;
                false ->
                    Sm = case ((al_len(Fi) > 10) andalso al_vecp(al_at(Fi, 10))) of
                        true -> al_at(Fi, 10);
                        false -> xa_air_wproof_succs_v(al_at(Fi, 5), 0, Nb, xa_air_mk_vec_fill(Nb, nil))
                    end,
                    Qsuccs = al_at(Sm, Q),
                    case (Qsuccs =:= nil orelse Qsuccs =:= []) of
                        true -> Direct;
                        false ->
                            Fwr = xa_air_wproof_reach_v(Qsuccs, Sm, al_vec(lists:duplicate(Nb, 0)), nil),
                            Around = (not (al_at(al_car(Fwr), P) =:= 0)),
                            case (not al_truthy(Around)) of
                                true -> Direct;
                                false ->
                                    case al_truthy(xa_air_wproof_kf_insts_p(Fi, Own, Qis, al_wrap((J + 1)), al_len(Qis))) of
                                        true ->
                                            case al_truthy(xa_air_wproof_kf_insts_p(Fi, Own, Pis, 0, Pn)) of
                                                true ->
                                                    xa_air_wproof_mid_kf_v(
                                                        Fi,
                                                        Own,
                                                        al_cdr(Fwr),
                                                        xa_air_wproof_reach_m(maps:get(P, al_at(Fi, 5), nil), al_at(Fi, 5), al_vec(lists:duplicate(Nb, 0)))
                                                    );
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% `(positions . own)` of the witness origins in the operand chains of `ops`: the `(b . i)` of every defining
%% non-`h.const` instruction (through refine/check substitution, operands and AIR-L join arguments), `own` the roots
%% seen; `l.tag X 5` owns `X` without walking its construction stores. 'bad past `fuel` or for an unknown position.
xa_air_wproof_anchors(Fi, Lvl, Ops, Fuel, Own, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(Acc, Own);
        false -> case (Fuel =< 0) of
            true -> bad;
            false -> R = case (xa_air_v_op_tag(al_car(Ops)) =:= var) of
                true -> xa_air_h2l_vs_root(al_car(Ops), al_at(Fi, 3));
                false -> nil
            end,
            case ((R =:= nil orelse R =:= []) orelse maps:is_key(R, Own)) of
                true -> xa_air_wproof_anchors(Fi, Lvl, al_cdr(Ops), Fuel, Own, Acc);
                false ->
                    Ins = xa_air_h2l_vs_def_inst(R, al_at(Fi, 2), al_at(Fi, 1)),
                    O = case (Ins =:= nil orelse Ins =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Ins))
                    end,
                    Pos = case ((Ins =:= nil orelse Ins =:= []) orelse (O =:= "h.const")) of
                        true -> nil;
                        false -> xa_air_wproof_def_pos(Fi, R)
                    end,
                    TagX = case (O =:= "l.tag") of
                        true -> xa_air_h2l_vs_root(al_car(xa_air_inst_args(Ins)), al_at(Fi, 3));
                        false -> nil
                    end,
                    More = case is_list(TagX) of
                        true -> nil;
                        false -> case (not (Ins =:= nil orelse Ins =:= [])) of
                            true -> xa_air_inst_args(Ins);
                            false -> case al_truthy(Lvl) of
                                true -> xa_air_wproof_join_args(Fi, R);
                                false -> nil
                            end
                        end
                    end,
                    case ((not (Ins =:= nil orelse Ins =:= [])) andalso
                        (not (O =:= "h.const")) andalso
                        (Pos =:= nil orelse Pos =:= [])) of
                        true -> bad;
                        false ->
                            xa_air_wproof_anchors(
                                Fi,
                                Lvl,
                                xa_append_fast(More, al_cdr(Ops)),
                                al_wrap((Fuel - 1)),
                                al_put(case is_list(TagX) of
                                    true -> al_put(Own, TagX, true);
                                    false -> Own
                                end, R, true),
                                case (Pos =:= nil orelse Pos =:= []) of
                                    true -> Acc;
                                    false -> al_cons(Pos, Acc)
                                end
                            )
                    end
            end
        end
    end.

%% Incoming arguments of AIR-L join parameter `r` over every edge (none for an entry or unknown parameter).
xa_air_wproof_join_args(Fi, R) ->
    Pd = xa_sb_get_val(R, al_car(al_at(Fi, 4))),
    Eds = case ((Pd =:= nil orelse Pd =:= []) orelse (al_car(Pd) =:= 0)) of
        true -> nil;
        false -> xa_sb_get_val(xa_air_blk_name(al_at(al_at(Fi, 1), al_car(Pd))), al_cdr(al_at(Fi, 4)))
    end,
    xa_air_wproof_nth_args(Eds, al_cdr(Pd), nil).

%% Argument `j` of each edge `(pred . args)` of `eds`.
xa_air_wproof_nth_args(Eds, J, Acc) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> Acc;
        false -> case (J < xa_list_len(al_cdr(al_car(Eds)))) of
            true -> xa_air_wproof_nth_args(al_cdr(Eds), J, al_cons(al_nth(J, al_cdr(al_car(Eds))), Acc));
            false -> xa_air_wproof_nth_args(al_cdr(Eds), J, Acc)
        end
    end.

%% `(b . i)` of the instruction defining root `r`, else nil (O(1) via `valtbl` index with scan fallback).
xa_air_wproof_def_pos(Fi, R) ->
    Ve = xa_air_v_val_entry(R, al_at(Fi, 2)),
    Blocks = al_at(Fi, 1),
    B = case ((is_list(Ve) andalso Ve =/= []) andalso is_number(al_nth(3, Ve))) of
        true -> al_nth(3, Ve);
        false -> -1
    end,
    case ((B < 0) orelse (B >= al_len(Blocks))) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            Vi = case (is_list(Ve) andalso Ve =/= []) of
                true ->
                    al_nth(3, case (is_list(Ve) andalso Ve =/= []) of
    true -> al_cdr(Ve);
    false -> nil
end);
                false -> nil
            end,
            case (is_number(Vi) andalso
                (Vi >= 0) andalso
                (Vi < al_len(Insts)) andalso
                al_truthy(xa_air_wproof_dsts_have_p(xa_air_inst_dsts(al_at(Insts, Vi)), R))) of
                true -> al_cons(B, Vi);
                false ->
                    I = xa_air_wproof_dst_idx(Insts, 0, R),
                    case (I < 0) of
                        true -> nil;
                        false -> al_cons(B, I)
                    end
            end
    end.

%% Index of the instruction of `insts` (from `i`) that defines `r`, else -1.
xa_air_wproof_dst_idx(Insts, I, R) ->
    case (I >= al_len(Insts)) of
        true -> -1;
        false -> case al_truthy(xa_air_wproof_dsts_have_p(xa_air_inst_dsts(al_at(Insts, I)), R)) of
            true -> I;
            false -> xa_air_wproof_dst_idx(Insts, al_wrap((I + 1)), R)
        end
    end.

%% True when the destination list `ds` names `r`.
xa_air_wproof_dsts_have_p(Ds, R) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ds)) andalso (al_car(al_car(Ds)) =:= R)) of
            true -> true;
            false -> xa_air_wproof_dsts_have_p(al_cdr(Ds), R)
        end
    end.

%% True when every witness origin of the operand chains of `ops` reaches the point before instruction `i` of block `b`
%% (-1: its terminator) along kill-free paths only.
xa_air_wproof_ops_kf_p(Fi, Lvl, Ops, B, I) ->
    A = xa_air_wproof_anchors(Fi, Lvl, Ops, 64, #{}, nil),
    case (not (A =:= bad)) of
        true ->
            xa_air_wproof_poss_kf_p(Fi, al_cdr(A), al_car(A), B, I);
        false -> nil
    end.

%% True when each origin `(q . j)` of `as` reaches the target kill-free.
xa_air_wproof_poss_kf_p(Fi, Own, As, B, I) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_wproof_kf_p(Fi, Own, al_car(al_car(As)), al_cdr(al_car(As)), B, I)) of
            true -> xa_air_wproof_poss_kf_p(Fi, Own, al_cdr(As), B, I);
            false -> nil
        end
    end.

%% True for a canonical `shape` fact (the other canonical facts are `len-lin` forms `(K . terms)`).
xa_air_wproof_shape_p(Cn) ->
    ((is_list(Cn) andalso Cn =/= []) andalso (al_car(Cn) =:= "shape")).

%% True when one fact `(I . canon)` of `fs` is a `shape` fact.
xa_air_wproof_any_shape_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_wproof_shape_p(al_cdr(al_car(Fs)))) of
            true -> true;
            false -> xa_air_wproof_any_shape_p(al_cdr(Fs))
        end
    end.

%% Facts of `fs` without the raw `("shape" "*" ...)` site atom sets.
xa_air_wproof_cooked(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(xa_air_wproof_shape_p(al_cdr(al_car(Fs)))) andalso
            (al_nth(1, al_cdr(al_car(Fs))) =:= "*")) of
            true -> xa_air_wproof_cooked(al_cdr(Fs), Acc);
            false -> xa_air_wproof_cooked(al_cdr(Fs), al_cons(al_car(Fs), Acc))
        end
    end.

%% Atom `"w:O:K:V"` of the word at tagged offset `o`.
xa_air_wproof_w_atom(O, K, V) ->
    ("w:" ++ (al_str(O) ++ (":" ++ (K ++ (":" ++ V))))).

%% Struct symbol a constant operand names (`h.const (sym S)`, through `l.val.bits` on AIR-L), else nil.
xa_air_wproof_sym_of(Fi, Op) ->
    D = case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_air_wproof_l_def(Fi, Op);
        false -> nil
    end,
    O = case (D =:= nil orelse D =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(D))
    end,
    A = case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> al_car(xa_air_inst_args(D))
    end,
    case ((O =:= "h.const") andalso (xa_air_v_op_tag(A) =:= 'imm-sym')) of
        true -> al_str(xa_air_v_op_arg1(A));
        false -> case (O =:= "l.val.bits") of
            true -> xa_air_wproof_sym_of(Fi, A);
            false -> nil
        end
    end.

%% Integer a constant operand names (an immediate or `h.const (i K)`), else nil.
xa_air_wproof_int_of(Fi, Op) ->
    D = case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_air_wproof_l_def(Fi, Op);
        false -> nil
    end,
    A = case ((not (D =:= nil orelse D =:= [])) andalso (al_str(xa_air_inst_op(D)) =:= "h.const")) of
        true -> al_car(xa_air_inst_args(D));
        false -> Op
    end,
    case ((xa_air_v_op_tag(A) =:= 'imm-i') andalso is_number(xa_air_v_op_arg1(A))) of
        true -> xa_air_v_op_arg1(A);
        false -> nil
    end.

%% Layout atoms the constructor of root `r` establishes: an AIR-H `h.vec.new` (a struct is a vector whose slot 0 is its
%% symbol) or a fresh `l.alloc` that `l.tag X 5` tags, with its header word and the constant words stored into it
%% before tagging; nil otherwise.
xa_air_wproof_obj_atoms(Fi, R) ->
    Ins = xa_air_h2l_vs_def_inst(R, al_at(Fi, 2), al_at(Fi, 1)),
    O = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(Ins))
    end,
    Args = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    case (O =:= "h.vec.new") of
        true -> S = case (is_list(Args) andalso Args =/= []) of
            true -> xa_air_wproof_sym_of(Fi, al_car(Args));
            false -> nil
        end,
        ["tag5" | ["sub:104" | al_cons(xa_air_wproof_w_atom(3, "i", al_str(xa_list_len(Args))), case is_list(S) of
    true -> [xa_air_wproof_w_atom(11, "s", S)];
    false -> nil
end)]];
        false -> case ((O =:= "l.tag") andalso
            (xa_list_len(Args) =:= 2) andalso
            al_truthy(xa_air_wproof_imm_p(al_nth(1, Args), 5))) of
            true -> xa_air_wproof_alloc_atoms(Fi, R, al_car(Args));
            false -> nil
        end
    end.

%% Atoms of the tagged allocation `xop` that `l.tag` defines as `r`: the `l.alloc (i SIZE) (i HDR)` in the same block
%% and every store into it between the allocation and the tag; nil when the pointer escapes before the tag.
xa_air_wproof_alloc_atoms(Fi, R, Xop) ->
    X = case (xa_air_v_op_tag(Xop) =:= var) of
        true -> xa_air_v_op_arg1(Xop);
        false -> nil
    end,
    Ap = case (X =:= nil orelse X =:= []) of
        true -> nil;
        false -> xa_air_wproof_def_pos(Fi, X)
    end,
    Tp = xa_air_wproof_def_pos(Fi, R),
    Insts = case (Ap =:= nil orelse Ap =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(al_at(al_at(Fi, 1), al_car(Ap)))
    end,
    A = case (Ap =:= nil orelse Ap =:= []) of
        true -> nil;
        false -> al_at(Insts, al_cdr(Ap))
    end,
    Aa = case (A =:= nil orelse A =:= []) of
        true -> nil;
        false -> xa_air_inst_args(A)
    end,
    case ((A =:= nil orelse A =:= []) orelse
        (Tp =:= nil orelse Tp =:= []) orelse
        (not (al_car(Ap) =:= al_car(Tp))) orelse
        (not (al_str(xa_air_inst_op(A)) =:= "l.alloc")) orelse
        (not (xa_list_len(Aa) =:= 2)) orelse
        (not (xa_air_v_op_tag(al_nth(1, Aa)) =:= 'imm-i'))) of
        true -> nil;
        false ->
            H = xa_air_v_op_arg1(al_nth(1, Aa)),
            xa_air_wproof_store_atoms(
                Fi,
                Insts,
                al_wrap((al_cdr(Ap) + 1)),
                al_cdr(Tp),
                X,
                ["tag5", ("sub:" ++ al_str((H band 248))), ("hsz:" ++ al_str((H bsr 8)))]
            )
    end.

%% Atoms `acc` updated by the instructions `i..n-1` before the tag of allocation `x`: a constant store at a fixed
%% offset sets that word's atom, any other store there clears it, and any other use of `x` (an escape) gives nil.
xa_air_wproof_store_atoms(Fi, Insts, I, N, X, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            St = ((al_str(xa_air_inst_op(Ins)) =:= "l.store") andalso
                (xa_list_len(Args) =:= 4) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, Args)) =:= X)),
            case (al_truthy(St) andalso (xa_air_v_op_tag(al_nth(2, Args)) =:= 'imm-i')) of
                true -> O = al_wrap((xa_air_v_op_arg1(al_nth(2, Args)) - 5)),
                Kept = xa_air_wproof_drop_pfx(Acc, ("w:" ++ (al_str(O) ++ ":")), nil),
                Iv = xa_air_wproof_int_of(Fi, al_nth(3, Args)),
                Sv = xa_air_wproof_sym_of(Fi, al_nth(3, Args)),
                At = case (is_number(Iv) andalso (xa_air_v_op_tag(al_nth(3, Args)) =:= 'imm-i')) of
                    true -> xa_air_wproof_w_atom(O, "i", al_str(Iv));
                    false -> case is_list(Sv) of
                        true -> xa_air_wproof_w_atom(O, "s", Sv);
                        false -> nil
                    end
                end,
                xa_air_wproof_store_atoms(
                    Fi,
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    X,
                    case (At =:= nil orelse At =:= []) of
                        true -> Kept;
                        false -> al_cons(At, Kept)
                    end
                );
                false -> case al_truthy(xa_air_wproof_uses_p(Args, X)) of
                    true -> nil;
                    false -> xa_air_wproof_store_atoms(Fi, Insts, al_wrap((I + 1)), N, X, Acc)
                end
            end
    end.

%% Atoms of `as` that do not start with `pfx`.
xa_air_wproof_drop_pfx(As, Pfx, Acc) ->
    case (As =:= nil orelse As =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(string_eq_at(al_car(As), 0, Pfx)) of
            true -> xa_air_wproof_drop_pfx(al_cdr(As), Pfx, Acc);
            false -> xa_air_wproof_drop_pfx(al_cdr(As), Pfx, al_cons(al_car(As), Acc))
        end
    end.

%% True when an operand of `args` is the variable `x`.
xa_air_wproof_uses_p(Args, X) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Args)) =:= var) andalso (xa_air_v_op_arg1(al_car(Args)) =:= X)) of
            true -> true;
            false -> xa_air_wproof_uses_p(al_cdr(Args), X)
        end
    end.

%% Element count `k` of a plain vector whose atoms `as` hold subtag 104 and the count word `w:3:i:k`, else nil.
xa_air_wproof_vec_count(As) ->
    C = xa_air_wproof_atom_tail(As, "w:3:i:"),
    N = case (is_list(C) andalso al_truthy(xa_air_wproof_atom_mem_p("sub:104", As))) of
        true -> al_int(C);
        false -> nil
    end,
    case (is_number(N) andalso (not is_float(N)) andalso (N >= 0) andalso al_truthy(xa_air_lin_ok_p(N))) of
        true -> N;
        false -> nil
    end.

%% Tail after `pfx` of the first atom of `as` starting with it, else nil.
xa_air_wproof_atom_tail(As, Pfx) ->
    case (As =:= nil orelse As =:= []) of
        true -> nil;
        false -> case al_truthy(string_eq_at(al_car(As), 0, Pfx)) of
            true -> al_sub(al_car(As), al_len(Pfx), al_len(al_car(As)));
            false -> xa_air_wproof_atom_tail(al_cdr(As), Pfx)
        end
    end.

%% Member test of atom `a` in `as`.
xa_air_wproof_atom_mem_p(A, As) ->
    case (As =:= nil orelse As =:= []) of
        true -> nil;
        false -> case (al_car(As) =:= A) of
            true -> true;
            false -> xa_air_wproof_atom_mem_p(A, al_cdr(As))
        end
    end.

%% True when every atom of `as` is in `bs`.
xa_air_wproof_atoms_sub_p(As, Bs) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_wproof_atom_mem_p(al_car(As), Bs)) of
            true -> xa_air_wproof_atoms_sub_p(al_cdr(As), Bs);
            false -> nil
        end
    end.

%% `acc` with every atom of `as` it lacks appended.
xa_air_wproof_atoms_union(Acc, As) ->
    case (As =:= nil orelse As =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_air_wproof_atom_mem_p(al_car(As), Acc)) of
            true -> xa_air_wproof_atoms_union(Acc, al_cdr(As));
            false -> xa_air_wproof_atoms_union(xa_append_fast(Acc, [al_car(As)]), al_cdr(As))
        end
    end.

%% Atoms of branch condition `c-op` on root `r` when true (AIR-H and AIR-L guards: `h.is` kinds, the tag, header subtag
%% and size tests, the vector count, a slot word against a struct symbol); nil otherwise. `h.is (kind vec)` also admits
%% raw structs (subtags 120, 152), so as a witness (`wit`) it gives only `tag5`; to fold or as a need it adds `sub:104`.
xa_air_wproof_cond_atoms(Fi, COp, R, Wit) ->
    Ins = xa_air_wproof_l_def(Fi, COp),
    O = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(Ins))
    end,
    Args = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    case (not (xa_list_len(Args) =:= 2)) of
        true -> nil;
        false -> case (O =:= "h.is") of
            true -> K = case (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-kind') of
                true -> al_str(xa_air_v_op_arg1(al_nth(0, Args)));
                false -> ""
            end,
            case (not (xa_air_h2l_vs_root(al_nth(1, Args), al_at(Fi, 3)) =:= R)) of
                true -> nil;
                false -> case (K =:= "vec") of
                    true -> case al_truthy(Wit) of
                        true -> ["tag5"];
                        false -> ["tag5", "sub:104"]
                    end;
                    false -> case (K =:= "raw-f64-struct") of
                        true -> ["tag5", "sub:120"];
                        false -> nil
                    end
                end
            end;
            false -> case ((O =:= "l.eq") orelse (O =:= "h.fx.eq") orelse (O =:= "h.eq")) of
                true -> A = xa_air_wproof_eq_atom(Fi, al_nth(0, Args), al_nth(1, Args), R),
                case is_list(A) of
                    true -> [A];
                    false -> case is_list(xa_air_wproof_eq_atom(Fi, al_nth(1, Args), al_nth(0, Args), R)) of
                        true -> [xa_air_wproof_eq_atom(Fi, al_nth(1, Args), al_nth(0, Args), R)];
                        false -> nil
                    end
                end;
                false -> nil
            end
        end
    end.

%% Atom of the equality `probe = konst` on root `r` (see xa-air-wproof-cond-atoms), else nil.
xa_air_wproof_eq_atom(Fi, Probe, Konst, R) ->
    Pr = xa_air_wproof_probe(Fi, Probe, R),
    K = case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false -> xa_air_wproof_int_of(Fi, Konst)
    end,
    Sy = case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false -> xa_air_wproof_sym_of(Fi, Konst)
    end,
    case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false -> case ((al_car(Pr) =:= "tag") andalso is_number(K) andalso (K == 5)) of
            true -> "tag5";
            false -> case ((al_car(Pr) =:= "sub") andalso is_number(K)) of
                true -> ("sub:" ++ al_str(K));
                false -> case ((al_car(Pr) =:= "hsz") andalso is_number(K)) of
                    true -> ("hsz:" ++ al_str(K));
                    false -> case ((al_car(Pr) =:= "cnt8") andalso is_number(K) andalso ((K band 7) == 0)) of
                        true -> xa_air_wproof_w_atom(3, "i", al_str((K bsr 3)));
                        false -> case ((al_car(Pr) =:= "cnt") andalso is_number(K)) of
                            true -> xa_air_wproof_w_atom(3, "i", al_str(K));
                            false -> case ((al_car(Pr) =:= "w") andalso is_list(Sy)) of
                                true -> xa_air_wproof_w_atom(al_nth(1, Pr), "s", Sy);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Probe shape of operand `op` on root `r`: `("tag")`, `("sub")`, `("hsz")`, `("cnt8")`, `("cnt")` or `("w" O)`.
xa_air_wproof_probe(Fi, Op, R) ->
    D = xa_air_wproof_l_def(Fi, Op),
    O = case (D =:= nil orelse D =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(D))
    end,
    As = case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> xa_air_inst_args(D)
    end,
    H = case (xa_list_len(As) =:= 2) of
        true -> xa_air_wproof_l_def(Fi, al_nth(0, As));
        false -> nil
    end,
    Ho = case (H =:= nil orelse H =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(H))
    end,
    case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> case ((O =:= "h.vec.len") andalso (xa_air_h2l_vs_root(al_car(As), al_at(Fi, 3)) =:= R)) of
            true -> ["cnt"];
            false -> case ((O =:= "h.vec.ref") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_h2l_vs_root(al_car(As), al_at(Fi, 3)) =:= R) andalso
                (xa_air_wproof_int_of(Fi, al_nth(1, As)) =:= 0)) of
                true -> ["w", 11];
                false -> case (O =:= "l.load") of
                    true -> case al_truthy(xa_air_wproof_load_of_p(Fi, D, R)) of
                        true -> ["w", xa_air_v_op_arg1(al_nth(2, As))];
                        false -> nil
                    end;
                    false -> case (O =:= "l.val.bits") of
                        true -> Q = xa_air_wproof_l_def(Fi, al_car(As)),
                        case ((not (Q =:= nil orelse Q =:= [])) andalso al_truthy(xa_air_wproof_load_of_p(Fi, Q, R))) of
                            true -> ["w", xa_air_v_op_arg1(al_nth(2, xa_air_inst_args(Q)))];
                            false -> nil
                        end;
                        false -> case (H =:= nil orelse H =:= []) of
                            true -> nil;
                            false -> case ((O =:= "l.and") andalso
                                al_truthy(xa_air_wproof_imm_p(al_nth(1, As), 7)) andalso
                                (Ho =:= "l.val.bits") andalso
                                (xa_air_h2l_vs_root(al_car(xa_air_inst_args(H)), al_at(Fi, 3)) =:= R)) of
                                true -> ["tag"];
                                false -> case (not ((Ho =:= "l.load") andalso al_truthy(xa_air_wproof_load_of_p(Fi, H, R)))) of
                                    true -> nil;
                                    false -> case ((O =:= "l.and") andalso
                                        al_truthy(xa_air_wproof_imm_p(al_nth(1, As), 248)) andalso
                                        al_truthy(xa_air_wproof_imm_p(al_nth(2, xa_air_inst_args(H)), -5))) of
                                        true -> ["sub"];
                                        false -> case ((O =:= "l.shr") andalso
                                            al_truthy(xa_air_wproof_imm_p(al_nth(1, As), 8)) andalso
                                            al_truthy(xa_air_wproof_imm_p(al_nth(2, xa_air_inst_args(H)), -5))) of
                                            true -> ["hsz"];
                                            false -> case ((O =:= "l.shl") andalso
                                                al_truthy(xa_air_wproof_imm_p(al_nth(1, As), 3)) andalso
                                                al_truthy(xa_air_wproof_imm_p(al_nth(2, xa_air_inst_args(H)), 3))) of
                                                true -> ["cnt8"];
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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

