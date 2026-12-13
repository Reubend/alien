% [Alien pure view (erlang) | 235 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_h2l_mk_st/3, xa_air_h2l_st_vid/1, xa_air_h2l_st_insts/1, xa_air_h2l_st_fblks/1, xa_air_h2l_st_bid/1, xa_air_h2l_st_uvals/1, xa_air_h2l_st_ublks/1, xa_air_h2l_st_subst/1, xa_air_h2l_st_src/1, xa_air_h2l_st_kmap/1, xa_air_h2l_st_dkmap/1, xa_air_h2l_st_f64map/1, xa_air_h2l_st_elidebox/1, xa_air_h2l_st_traptype/1, xa_air_h2l_st_with_cold/2, xa_air_h2l_st_set_vid/2, xa_air_h2l_st_set_vid_inst/3, xa_air_h2l_st_push_inst/2, xa_air_h2l_st_set_bid/2, xa_air_h2l_st_set_blk/5, xa_air_h2l_st_add_fblk/2, xa_air_h2l_st_set_src/2, xa_air_h2l_st_set_kinds/3, xa_air_h2l_st_u64map/1, xa_air_h2l_st_set_u64map/2, xa_air_h2l_st_elideu64/1, xa_air_h2l_st_set_elideu64/2, xa_air_h2l_st_o2_p/1, xa_air_h2l_st_set_o2/2, xa_air_h2l_st_set_f64map/2, xa_air_h2l_st_set_elidebox/2, xa_air_h2l_st_set_traptype/2, xa_air_h2l_st_localf/1, xa_air_h2l_st_set_localf/2, xa_air_h2l_st_set_subst/2, xa_air_h2l_st_vs/1, xa_air_h2l_st_set_vs/2, xa_air_h2l_st_fxw/1, xa_air_h2l_tag0_def_p/2, xa_air_h2l_note_fxw/4, xa_air_h2l_mul_witness_p/3, xa_air_h2l_mul_untag_b_p/5, xa_air_l_r1w_def/2, xa_air_l_r1w_call_ins_p/1, xa_air_l_r1w_calls_p/3, xa_air_l_r1w_targets/2, xa_air_l_r1w_preds_add/3, xa_air_l_r1w_catch_targets/4, xa_air_l_r1w_preds/4, xa_air_l_r1w_local_p/6, xa_air_l_r1w_built_p/5, xa_air_l_r1w_mulh_next_p/2, xa_air_l_r1w_eq2/3, xa_air_l_r1w_mul_ok_p/5, xa_air_l_r1w_tainted_op_p/2, xa_air_l_r1w_any_tainted_p/2, xa_air_l_r1w_clears_p/1, xa_air_l_r1w_taints_p/6, xa_air_l_r1w_taint_insts/7, xa_air_l_r1w_taint_params/3, xa_air_l_r1w_taint_edges/3, xa_air_l_r1w_taint_blks/6, xa_air_l_r1w_taint_fix/5, xa_air_l_r1w_drop_tag0/2, xa_air_l_r1w_strip_p/2, xa_air_l_r1w_insts/6, xa_air_l_r1w_blks/6, xa_air_l_r1w_fn/1, xa_air_h2l_fresh_val/1, xa_air_h2l_fresh_blk/1, xa_air_h2l_trap_find/2, xa_air_h2l_ensure_type_trap_blk/3, xa_air_h2l_finish_local_trap_blk/4, xa_air_h2l_emit_trap_blk_val/5, xa_air_h2l_open_blk/4, xa_air_h2l_emit_inst/2, xa_air_h2l_close_blk/2, xa_air_h2l_emit/5, xa_air_h2l_emit_facts/6, xa_air_h2l_emit_dst/6, xa_air_h2l_emit_fresh/4, xa_air_h2l_emit_fresh_attrs/5, xa_air_h2l_jump_term/3, xa_air_h2l_br_term/6, xa_air_h2l_emit_trap_blk/4, xa_air_h2l_all_fix_vec_p/3, xa_air_h2l_build_data_kinds/2, xa_air_h2l_extract_fact_kind/1, xa_air_h2l_op_is_kind_p/3, xa_air_h2l_norm_kind/1, xa_air_h2l_op_known_kind/4, xa_air_h2l_kind_may_be_p/2, xa_air_h2l_op_may_be_kind_p/5, xa_air_h2l_at_fix_p/3, xa_air_h2l_inst_kind/5, xa_air_h2l_refine_narrows_p/2, xa_air_h2l_kind_spec/1, xa_air_h2l_refine_tag5/2, xa_air_h2l_emit_subtag_loop/5, xa_air_h2l_emit_is_join_res/2, xa_air_h2l_emit_is/4, xa_air_h2l_const_fixnum/3, xa_air_h2l_op_known_fix_p/3, xa_air_h2l_known_vec_new_p/2, xa_air_h2l_pow2_exp_loop/2, xa_air_h2l_pow2_exp/1, xa_air_h2l_pow2_val_loop/2, xa_air_h2l_fx_unbox/3, xa_air_h2l_fx_tag_cond/5, xa_air_h2l_guard_fx2/7, xa_air_h2l_fx_bin_l_op/1, xa_air_h2l_fx_cmp_l_op/1, xa_air_h2l_emit_pow2_divmod_body/6, xa_air_h2l_floor_adjust_mask/3, xa_air_h2l_floor_adjust_const/5, xa_air_h2l_emit_floored_divmod_body/8, xa_air_h2l_emit_fx_divmod/8, xa_air_h2l_odd_split/2, xa_air_h2l_u64_inv_loop/3, xa_air_h2l_u64_inv/1, xa_air_h2l_fxmod_def/5, xa_air_h2l_fx_eq0_mod/7, xa_air_h2l_emit_fx_divisible/4, xa_air_h2l_emit_fx/10, xa_air_h2l_gen_arith_info/1, xa_air_h2l_gen_arith_info_attrs/2, xa_air_h2l_gen_cmp_info/1, xa_air_h2l_mul_untag_p/3, xa_air_h2l_emit_gen_arith_body/11, xa_air_h2l_emit_gen_arith/9, xa_air_h2l_emit_gen_cmp/9, xa_air_h2l_emit_gen_divmod_guards/13, xa_air_h2l_emit_gen_divmod/9, xa_air_h2l_b3_sink_term_p/1, xa_air_h2l_b3_box_args_l/5, xa_air_h2l_b3_rw_insts_l/4, xa_air_h2l_b3_box_at_sink_l/4, xa_air_h2l_b3_sink_blk_p/1, xa_air_h2l_b3_box_args/5, xa_air_h2l_b3_rw_insts/6, xa_air_h2l_b3_box_at_sink/2, xa_air_wproof_load_of_p/3, xa_air_wproof_guard_atoms/8, xa_air_wproof_shape_raw/7, xa_air_wproof_shape_up/3, xa_air_wproof_has_atoms_p/2, xa_air_wproof_struct_fn_p/1, xa_air_wproof_struct_blks_p/2, xa_air_wproof_struct_insts_p/2, xa_air_wproof_needs_map/2, xa_air_wproof_shape_needs/1, xa_air_wproof_needs_ps/4, xa_air_wproof_atom_sym/1, xa_air_wproof_tested_atoms/5, xa_air_l_worker_drop_guards/1, xa_air_wproof_shape_efs/2, xa_air_wproof_fold_blks/6, xa_air_wproof_drop_is/3, xa_air_wproof_vec_drop/4, xa_air_wproof_var_uses/4, xa_air_wproof_tree_uses/4, xa_air_wproof_fold_p/4, xa_air_wproof_ast_scan/4, xa_air_wproof_ast_mk_p/2, xa_air_wproof_ends_p/2, xa_air_wproof_ast_defs_p/2, xa_air_wproof_module_proposals_p/1, xa_air_opt_add_preds_u/3, xa_air_opt_add_in_edges_u/3, xa_air_opt_h_mv_cands_p/2, xa_air_opt_h_filter_mv_fns/2, xa_air_opt_idom_dense/4, xa_air_wproof_dag_p/4, xa_air_wproof_h_info_opts/3, xa_air_wproof_struct_set/2, xa_air_wproof_stage_a_split/7, xa_air_wproof_has_loop_or_clo_p/2, xa_air_wproof_fn_map_u/2, xa_air_wproof_fn_map_add/2, xa_air_wproof_pick_cands/4, xa_air_wproof_free_keys/3, xa_air_wproof_merge_final/3, xa_air_wproof_unfinalized/3, xa_air_wproof_lookup_fns/3, xa_air_wproof_sl_add_twins/5, xa_air_wproof_sl_keys/2, xa_air_wproof_final_h_map/3, xa_air_wproof_sl_add_extra_shape/6, xa_air_h2l_seed_blks_u/13, xa_air_h2l_scan_meta_u/12, xa_air_opt_r2_post_dom_fn/1, xa_air_r2_apply_edits/5, xa_air_opt_r2_const_hoist_fn/1]).

%% State vector: 6-slot hot (vec vid insts-rev fblks-rev bid blk-hdr cold) + 15-slot cold
%% Hot slots:
%%  0: next-vid       1: cur-binsts-rev  2: fblks-rev       3: next-bid
%%  4: blk-hdr (nil or (vec bname bparams battrs))           5: cold (15 slots)
%% Cold slots:
%%  0: used-vals      1: used-blks       2: subst           3: cur-src
%%  4: kind-map       5: data-kind-map   6: f64-unbox-map   7: elide-box-set
%%  8: trap-type (nil or (cons bid src))
%%  9: vector shape facts (nil or 9-slot vec, see xa-air-h2l-vs-*)
%% 10: block-local `h.f64.unbox` results (used only in their defining block; renamed instead of copied)
%% 11: structurally tag-0 fixnum values (xa-air-h2l-note-fxw)
%% 12: u64-unbox-map (boxed `val` -> raw unboxed `i64` SSA vreg)
%% 13: elide-u64-set (u64-producing destinations whose `val` boxing is elided)
%% 14: o2-p (non-nil for `-O2` non-compact functions enabling heavy inline HAMT lowerings)
xa_air_h2l_mk_st(UsedVals, UsedBlks, Subst) ->
    al_vec([
        0,
        nil,
        nil,
        0,
        nil,
        al_vec([UsedVals, UsedBlks, Subst, nil, #{}, #{}, #{}, #{}, nil, nil, nil, #{}, #{}, #{}, nil])
    ]).

%% Read the next SSA value counter for fresh `l_*` AIR-L virtual registers.
xa_air_h2l_st_vid(St) ->
    al_at(St, 0).

%% Read the reversed instruction list accumulated in the currently open AIR-L block.
xa_air_h2l_st_insts(St) ->
    al_at(St, 1).

%% Read the reversed list of finalized raw AIR-L basic blocks for the current function.
xa_air_h2l_st_fblks(St) ->
    al_at(St, 2).

%% Read the next basic-block counter for fresh `lb_*` AIR-L block labels.
xa_air_h2l_st_bid(St) ->
    al_at(St, 3).

%% Read the set of pre-existing SSA value names in the function that fresh `l_*` names must skip.
xa_air_h2l_st_uvals(St) ->
    al_at(al_at(St, 5), 0).

%% Read the set of pre-existing basic-block labels in the function that fresh `lb_*` names must skip.
xa_air_h2l_st_ublks(St) ->
    al_at(al_at(St, 5), 1).

%% Read the variable substitution map collapsing eliminated `h.refine`/`h.check` results to their source
%% SSA values.
xa_air_h2l_st_subst(St) ->
    al_at(al_at(St, 5), 2).

%% Read the source-location metadata attached to the AIR-H instruction currently being lowered.
xa_air_h2l_st_src(St) ->
    al_at(al_at(St, 5), 3).

%% Read the SSA value-to-kind map used to elide redundant tag checks during H->L lowering.
xa_air_h2l_st_kmap(St) ->
    al_at(al_at(St, 5), 4).

%% Read the module data-label-to-kind map used to infer constant kinds from `imm-data` operands.
xa_air_h2l_st_dkmap(St) ->
    al_at(al_at(St, 5), 5).

%% Read the per-block map from boxed `val` f64 destinations to their live unboxed `f64` SSA counterparts.
xa_air_h2l_st_f64map(St) ->
    al_at(al_at(St, 5), 6).

%% Read the set of f64-producing SSA destinations whose heap box allocation can be elided safely.
xa_air_h2l_st_elidebox(St) ->
    al_at(al_at(St, 5), 7).

%% Read the shared per-function trap-block alist `(kind bid . src)`, or `'no-share` inside arena/catch regions.
xa_air_h2l_st_traptype(St) ->
    al_at(al_at(St, 5), 8).

%% Rebuild the hot 6-slot H->L state vector with a replacement cold state vector.
xa_air_h2l_st_with_cold(St, Ncold) ->
    al_vec([al_at(St, 0), al_at(St, 1), al_at(St, 2), al_at(St, 3), al_at(St, 4), Ncold]).

%% Advance the hot `l_*` SSA value counter in the H->L state.
xa_air_h2l_st_set_vid(St, Vid) ->
    al_vec([Vid, al_at(St, 1), al_at(St, 2), al_at(St, 3), al_at(St, 4), al_at(St, 5)]).

%% Atomically advance the `l_*` SSA value counter and prepend an emitted AIR-L instruction.
xa_air_h2l_st_set_vid_inst(St, Vid, Ins) ->
    al_vec([Vid, al_cons(Ins, al_at(St, 1)), al_at(St, 2), al_at(St, 3), al_at(St, 4), al_at(St, 5)]).

%% Prepend a lowered AIR-L instruction onto the currently open block's reversed instruction list.
xa_air_h2l_st_push_inst(St, Ins) ->
    vec_set(St, 1, al_cons(Ins, al_at(St, 1))).

%% Update the next `lb_*` basic-block ID counter in the hot H->L state.
xa_air_h2l_st_set_bid(St, Bid) ->
    al_vec([al_at(St, 0), al_at(St, 1), al_at(St, 2), Bid, al_at(St, 4), al_at(St, 5)]).

%% Replace the currently open AIR-L block header and instruction list.
xa_air_h2l_st_set_blk(St, Bname, Bparams, Binsts, Battrs) ->
    Hdr = case ((Bname =:= nil orelse Bname =:= []) andalso
        (Bparams =:= nil orelse Bparams =:= []) andalso
        (Battrs =:= nil orelse Battrs =:= [])) of
        true -> nil;
        false -> al_vec([Bname, Bparams, Battrs])
    end,
    al_vec([al_at(St, 0), Binsts, al_at(St, 2), al_at(St, 3), Hdr, al_at(St, 5)]).

%% Append a closed raw AIR-L block to the finished list and clear the open block header and instructions.
xa_air_h2l_st_add_fblk(St, Fblk) ->
    al_vec([al_at(St, 0), nil, al_cons(Fblk, al_at(St, 2)), al_at(St, 3), nil, al_at(St, 5)]).

%% Set the current source-location tag propagated to all AIR-L instructions emitted for the active H instruction.
xa_air_h2l_st_set_src(St, Src) ->
    C = al_at(St, 5),
    case (al_at(C, 3) =:= Src) of
        true -> St;
        false -> xa_air_h2l_st_with_cold(St, vec_set(C, 3, Src))
    end.

%% Install the precomputed SSA `kind-map` and module `data-kind-map` into the H->L state.
xa_air_h2l_st_set_kinds(St, KindMap, DataMap) ->
    C = al_at(St, 5),
    xa_air_h2l_st_with_cold(
        St,
        al_vec([
            al_at(C, 0),
            al_at(C, 1),
            al_at(C, 2),
            al_at(C, 3),
            KindMap,
            DataMap,
            al_at(C, 6),
            al_at(C, 7),
            al_at(C, 8),
            al_at(C, 9),
            al_at(C, 10),
            al_at(C, 11),
            al_at(C, 12),
            al_at(C, 13),
            al_at(C, 14)
        ])
    ).

%% Read the function-wide boxed-to-unboxed `u64` raw `i64` tracking map.
xa_air_h2l_st_u64map(St) ->
    al_at(al_at(St, 5), 12).

%% Replace the boxed-to-unboxed `u64` raw `i64` tracking map.
xa_air_h2l_st_set_u64map(St, U64map) ->
    C = al_at(St, 5),
    case (al_at(C, 12) =:= U64map) of
        true -> St;
        false -> xa_air_h2l_st_with_cold(St, vec_set(C, 12, U64map))
    end.

%% Read the precomputed set of u64 destinations whose `val` boxing can be elided.
xa_air_h2l_st_elideu64(St) ->
    al_at(al_at(St, 5), 13).

%% Install the precomputed set of u64 destinations whose `val` boxing can be elided.
xa_air_h2l_st_set_elideu64(St, M) ->
    C = al_at(St, 5),
    xa_air_h2l_st_with_cold(St, vec_set(C, 13, M)).

%% Read whether heavy `-O2` inline H->L lowerings (e.g. fixnum/short-string HAMT map-get) are enabled.
xa_air_h2l_st_o2_p(St) ->
    al_at(al_at(St, 5), 14).

%% Enable or disable heavy `-O2` inline H->L lowerings for the current function.
xa_air_h2l_st_set_o2(St, O2P) ->
    C = al_at(St, 5),
    xa_air_h2l_st_with_cold(St, vec_set(C, 14, O2P)).

%% Replace the function-wide boxed-to-unboxed `f64` tracking map (entries valid wherever `def-blk[dst]` dominates under SSA).
xa_air_h2l_st_set_f64map(St, F64map) ->
    C = al_at(St, 5),
    case (al_at(C, 6) =:= F64map) of
        true -> St;
        false -> xa_air_h2l_st_with_cold(St, vec_set(C, 6, F64map))
    end.

%% Install the precomputed set of f64 destinations whose heap boxing can be elided.
xa_air_h2l_st_set_elidebox(St, Elidebox) ->
    C = al_at(St, 5),
    xa_air_h2l_st_with_cold(St, vec_set(C, 7, Elidebox)).

%% Update the shared trap-block registry (or set `'no-share` for functions containing regions).
xa_air_h2l_st_set_traptype(St, Tt) ->
    C = al_at(St, 5),
    xa_air_h2l_st_with_cold(St, vec_set(C, 8, Tt)).

%% Read the set of block-local `h.f64.unbox` results.
xa_air_h2l_st_localf(St) ->
    al_at(al_at(St, 5), 10).

%% Install the set of block-local `h.f64.unbox` results.
xa_air_h2l_st_set_localf(St, M) ->
    C = al_at(St, 5),
    xa_air_h2l_st_with_cold(St, vec_set(C, 10, M)).

%% Replace the substitution map (block-local renames are added and dropped around one block).
xa_air_h2l_st_set_subst(St, Subst) ->
    C = al_at(St, 5),
    case (al_at(C, 2) =:= Subst) of
        true -> St;
        false -> xa_air_h2l_st_with_cold(St, vec_set(C, 2, Subst))
    end.

%% Read the per-function vector shape facts (`xa-air-h2l-vs-analyze`), or nil when disabled.
xa_air_h2l_st_vs(St) ->
    al_at(al_at(St, 5), 9).

%% Replace the vector shape facts.
xa_air_h2l_st_set_vs(St, Vs) ->
    C = al_at(St, 5),
    xa_air_h2l_st_with_cold(St, vec_set(C, 9, Vs)).

%% Read the set of values whose lowering made them fixnums by construction (xa-air-h2l-note-fxw).
xa_air_h2l_st_fxw(St) ->
    al_at(al_at(St, 5), 11).

%% True when instruction `ins` defines `w` with its low 3 bits zero by construction: a left shift by 3 or more, or an
%% `l.and` or `l.mul` with an immediate multiple of 8. alien-ir-verify proves the same results fixnums (GC-root rule
%% R1) from the machine code alone, without the compiler's facts.
xa_air_h2l_tag0_def_p(Ins, W) ->
    Ds = xa_air_inst_dsts(Ins),
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    case (is_list(Ds) andalso Ds =/= []) of
        true ->
            case al_null(al_cdr(Ds)) of
                true ->
                    case (xa_air_v_dst_name(al_car(Ds)) =:= W) of
                        true ->
                            case (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64") of
                                true ->
                                    case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            case al_pairp(al_cdr(Args)) of
                                                true ->
                                                    begin
                                                        A0 = al_car(Args),
                                                        A1 = al_nth(1, Args),
                                                        case (Op =:= "l.shl") of
                                                            true -> case (xa_air_v_op_tag(A1) =:= 'imm-i') of
                                                                true ->
                                                                    case al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(A1))) of
                                                                        true ->
                                                                            ((xa_air_v_op_arg1(A1) band 63) >= 3);
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                            false -> case ((Op =:= "l.and") orelse (Op =:= "l.mul")) of
                                                                true -> (((xa_air_v_op_tag(A1) =:= 'imm-i') andalso (al_mod(xa_air_v_op_arg1(A1), 8) == 0)) orelse
                                                                    ((xa_air_v_op_tag(A0) =:= 'imm-i') andalso (al_mod(xa_air_v_op_arg1(A0), 8) == 0)));
                                                                false -> nil
                                                            end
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
    end.

%% Before `dname` is defined by `(l.fix.word w)`, record it as a fixnum by construction when the instruction emitted
%% just before defines `w` that way (xa-air-h2l-tag0-def-p), as the inline word, byte and shift lowerings do; returns
%% the state. A product keeps such a value as its tagged factor (xa-air-h2l-mul-untag-b-p).
xa_air_h2l_note_fxw(Dname, Op, Args, St) ->
    case ((Op =:= "l.fix.word") andalso
        (is_list(Args) andalso Args =/= []) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
        al_pairp(xa_air_h2l_st_insts(St)) andalso
        al_truthy(xa_air_h2l_tag0_def_p(al_car(xa_air_h2l_st_insts(St)), xa_air_v_op_arg1(al_car(Args))))) of
        true ->
            C = al_at(St, 5),
            xa_air_h2l_st_with_cold(St, vec_set(C, 11, al_put(al_at(C, 11), Dname, true)));
        false -> St
    end.

%% True when operand `opnd` of a fixnum product carries a tag witness alien-ir-verify sees in the machine code: this
%% lowering tag-checks it (`fix` nil: not statically proven) or it is a fixnum by construction (xa-air-h2l-note-fxw).
xa_air_h2l_mul_witness_p(Opnd, Fix, St) ->
    ((not al_truthy(Fix)) orelse
        ((xa_air_v_op_tag(Opnd) =:= var) andalso
            maps:is_key(xa_air_v_op_arg1(Opnd), xa_air_h2l_st_fxw(St)))).

%% True when a product of two variable fixnums untags its second operand instead of its first. `(w >> 3) * v` is
%% tag-correct only when `v` is a fixnum, so the tagged factor must be the operand with a visible witness whenever
%% only one has one. Untagging a fixnum by construction (`x << 3`) lets strength reduction fold `(x << 3) >> 3` to
%% the raw `x`, leaving a raw times a fact-trusted factor that alien-ir-verify cannot prove a fixnum (R1) when the
%% product is live across a GC call, such as the cold call of an inline `bytes-u64-at`.
xa_air_h2l_mul_untag_b_p(AOp, BOp, AFix, BFix, St) ->
    case (not al_truthy(xa_air_h2l_mul_witness_p(BOp, BFix, St))) of
        true ->
            xa_air_h2l_mul_witness_p(AOp, AFix, St);
        false -> nil
    end.

%% Defining instruction of SSA var `vn` in `fn` (its first destination is `vn`), or nil for a block parameter.
xa_air_l_r1w_def(Vn, Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Ve = xa_air_v_val_entry(Vn, xa_air_fn_valtbl(Fn)),
    B = case (Ve =:= nil orelse Ve =:= []) of
        true -> -1;
        false -> al_nth(3, Ve)
    end,
    I = case (Ve =:= nil orelse Ve =:= []) of
        true -> -1;
        false -> al_nth(4, Ve)
    end,
    case ((not is_number(B)) orelse
        (not is_number(I)) orelse
        (B < 0) orelse
        (I < 0) orelse
        (B >= xa_air_v_nblks(Blocks))) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blocks, B)),
            D = case (I < xa_air_v_ninsts(Insts)) of
                true -> xa_air_v_inst_at(Insts, I);
                false -> nil
            end,
            Ds = case (D =:= nil orelse D =:= []) of
                true -> nil;
                false -> xa_air_inst_dsts(D)
            end,
            case ((is_list(Ds) andalso Ds =/= []) andalso (xa_air_v_dst_name(al_car(Ds)) =:= Vn)) of
                true -> D;
                false -> nil
            end
    end.

%% True when `ins` may reach a safepoint or a call: a call, an allocation, a barrier store (`l.store.wb`, whose
%% remembered-set slow path is a call) or any AIR-H op.
xa_air_l_r1w_call_ins_p(Ins) ->
    O = al_str(xa_air_inst_op(Ins)),
    case xa_air_v_any_call_op_p(O) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case string_eq_at(O, 0, "l.alloc") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (O =:= "l.store.wb") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            string_eq_at(O, 0, "h.")
                    end
            end
    end.

%% True when an instruction of `insts[i..n)` satisfies xa-air-l-r1w-call-ins-p.
xa_air_l_r1w_calls_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_l_r1w_call_ins_p(al_at(Insts, I))) of
            true -> true;
            false -> xa_air_l_r1w_calls_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Block names a terminator's operands `args` target (`blk-ref` operands and the targets of `sw-arm` operands).
xa_air_l_r1w_targets(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false -> case (xa_air_v_op_tag(al_car(Args)) =:= 'blk-ref') of
            true -> xa_air_l_r1w_targets(al_cdr(Args), al_cons(xa_air_v_op_arg1(al_car(Args)), Acc));
            false -> case (xa_air_v_op_tag(al_car(Args)) =:= 'sw-arm') of
                true -> xa_air_l_r1w_targets(al_cdr(Args), al_cons(xa_air_v_op_arg1(al_nth(2, al_car(Args))), Acc));
                false -> xa_air_l_r1w_targets(al_cdr(Args), Acc)
            end
        end
    end.

%% xa-air-l-r1w-preds entries for edges from block `b` to the names `ts` using in-place `!map`.
% !unique: M: !map, -> !map
% -spec xa_air_l_r1w_preds_add(any(), any(), map()) -> map().
xa_air_l_r1w_preds_add(Ts, B, M) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> M;
        false ->
            E = maps:get(al_car(Ts), M, nil),
            xa_air_l_r1w_preds_add(
                al_cdr(Ts),
                B,
                al_put(M, al_car(Ts), case (E =:= nil orelse E =:= []) of
                    true -> al_cons(1, B);
                    false -> al_cons(al_wrap((al_car(E) + 1)), B)
                end)
            )
    end.

%% Names of the handler blocks `h.catch.enter` instructions of `insts[i..n)` name (implicit unwind edges).
xa_air_l_r1w_catch_targets(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            xa_air_l_r1w_catch_targets(
                Insts,
                al_wrap((I + 1)),
                N,
                case (al_str(xa_air_inst_op(Ins)) =:= "h.catch.enter") of
                    true -> xa_air_l_r1w_targets(xa_air_inst_args(Ins), Acc);
                    false -> Acc
                end
            )
    end.

%% Map from block name to `(edge-count . last-predecessor-index)` over `blocks[b..nb)`: terminator edges, the implicit
%% edges of `h.catch.enter` handlers, and (seeded by xa-air-l-r1w-fn) the function entry into block 0.
% !unique: M: !map, -> !map
% -spec xa_air_l_r1w_preds(any(), any(), any(), map()) -> map().
xa_air_l_r1w_preds(Blocks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            Insts = xa_air_blk_insts(Blk),
            Ts = case (not (Tm =:= nil orelse Tm =:= [])) of
                true -> xa_air_l_r1w_targets(xa_air_term_args(Tm), nil);
                false -> nil
            end,
            xa_air_l_r1w_preds(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_l_r1w_preds_add(xa_air_l_r1w_catch_targets(Insts, 0, al_len(Insts), Ts), B, M)
            )
    end.

%% True when SSA var `vn` is defined before position `j` of block `b` with no instruction that may call in between
%% (xa-air-l-r1w-call-ins-p): in `b` itself, or in one of up to `k` unique predecessors reached through call-free blocks.
xa_air_l_r1w_local_p(Vn, B, J, Fn, Preds, K) ->
    Blocks = xa_air_fn_blocks(Fn),
    Ve = xa_air_v_val_entry(Vn, xa_air_fn_valtbl(Fn)),
    Db = case (Ve =:= nil orelse Ve =:= []) of
        true -> -1;
        false -> al_nth(3, Ve)
    end,
    Di = case (Ve =:= nil orelse Ve =:= []) of
        true -> -1;
        false -> al_nth(4, Ve)
    end,
    Insts = xa_air_blk_insts(al_at(Blocks, B)),
    Here = (is_number(Db) andalso (Db =:= B)),
    case (not is_number(Di)) of
        true -> nil;
        false -> case al_truthy(xa_air_l_r1w_calls_p(
            Insts,
            case al_truthy(Here) of
                true -> al_wrap((Di + 1));
                false -> 0
            end,
            J
        )) of
            true -> nil;
            false -> case al_truthy(Here) of
                true -> (Di < J);
                false -> case (K =< 0) of
                    true -> nil;
                    false -> E = maps:get(xa_air_blk_name(al_at(Blocks, B)), Preds, nil),
                    case (not (E =:= nil orelse E =:= [])) of
                        true ->
                            case (al_car(E) =:= 1) of
                                true ->
                                    case (al_cdr(E) >= 0) of
                                        true ->
                                            xa_air_l_r1w_local_p(
                                                Vn,
                                                al_cdr(E),
                                                al_len(xa_air_blk_insts(al_at(Blocks, al_cdr(E)))),
                                                Fn,
                                                Preds,
                                                al_wrap((K - 1))
                                            );
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when product factor `op` of the multiply at `insts[j]` of block `b` is a fixnum word alien-ir-verify proves
%% whatever the register allocation: a constant multiple of 8, or an i64 left shift by 3 or more or `l.and` / `l.mul`
%% by a multiple of 8 defined with no call before the multiply (xa-air-l-r1w-local-p; the proof then survives every
%% move, spill and reload).
xa_air_l_r1w_built_p(Op, B, J, Fn, Preds) ->
    case (xa_air_v_op_tag(Op) =:= 'imm-i') of
        true -> N = xa_air_v_op_arg1(Op),
        (is_number(N) andalso (not is_float(N)) andalso (al_mod(N, 8) == 0));
        false -> case (xa_air_v_op_tag(Op) =:= var) of
            true -> D = xa_air_l_r1w_def(xa_air_v_op_arg1(Op), Fn),
            case (not (D =:= nil orelse D =:= [])) of
                true ->
                    case al_truthy(xa_air_h2l_tag0_def_p(D, xa_air_v_op_arg1(Op))) of
                        true ->
                            xa_air_l_r1w_local_p(xa_air_v_op_arg1(Op), B, J, Fn, Preds, 4);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% True when `insts[j]` (an `l.mul`) is followed by an `l.mulh` / `l.umulh` of the same operands, which the x86-64
%% backend fuses into a one-operand multiply that carries no fixnum proof.
xa_air_l_r1w_mulh_next_p(Insts, J) ->
    case (al_wrap((J + 1)) < al_len(Insts)) of
        true ->
            begin
                Nx = al_at(Insts, al_wrap((J + 1))),
                case al_truthy(xa_air_l_r1w_eq2(al_str(xa_air_inst_op(Nx)), "l.mulh", "l.umulh")) of
                    true ->
                        (xa_air_inst_args(Nx) =:= xa_air_inst_args(al_at(Insts, J)));
                    false -> nil
                end
            end;
        false -> nil
    end.

%% True when string `s` equals `a` or `b`.
xa_air_l_r1w_eq2(S, A, B) ->
    ((S =:= A) orelse (S =:= B)).

%% True when the `l.mul` / `l.mul.ovf` at `insts[j]` of block `b` has a register-allocation-proof fixnum factor
%% (xa-air-l-r1w-built-p) and no fused high multiply (xa-air-l-r1w-mulh-next-p): its product is a proven fixnum.
xa_air_l_r1w_mul_ok_p(Insts, J, B, Fn, Preds) ->
    A = xa_air_inst_args(al_at(Insts, J)),
    case (is_list(A) andalso A =/= []) of
        true ->
            case al_pairp(al_cdr(A)) of
                true ->
                    case (not al_truthy(xa_air_l_r1w_mulh_next_p(Insts, J))) of
                        true ->
                            case xa_air_l_r1w_built_p(al_nth(0, A), B, J, Fn, Preds) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_air_l_r1w_built_p(al_nth(1, A), B, J, Fn, Preds)
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when operand `op` is a var in the tainted set `tm`.
xa_air_l_r1w_tainted_op_p(Op, Tm) ->
    ((xa_air_v_op_tag(Op) =:= var) andalso maps:is_key(xa_air_v_op_arg1(Op), Tm)).

%% True when some operand of `args` is tainted (xa-air-l-r1w-tainted-op-p).
xa_air_l_r1w_any_tainted_p(Args, Tm) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_l_r1w_tainted_op_p(al_car(Args), Tm)) of
            true -> true;
            false -> xa_air_l_r1w_any_tainted_p(al_cdr(Args), Tm)
        end
    end.

%% True when `ins` re-establishes a fixnum proof whatever its inputs: an `l.and` with an immediate multiple of 8 or a
%% left shift by an immediate 3 or more.
xa_air_l_r1w_clears_p(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    A = xa_air_inst_args(Ins),
    case (is_list(A) andalso A =/= []) of
        true ->
            case al_pairp(al_cdr(A)) of
                true ->
                    begin
                        C = al_nth(1, A),
                        case (xa_air_v_op_tag(C) =:= 'imm-i') of
                            true ->
                                case is_number(xa_air_v_op_arg1(C)) of
                                    true ->
                                        case (not is_float(xa_air_v_op_arg1(C))) of
                                            true ->
                                                case ((Op =:= "l.and") andalso (al_mod(xa_air_v_op_arg1(C), 8) == 0)) of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        case (Op =:= "l.shl") of
                                                            true ->
                                                                case al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(C))) of
                                                                    true ->
                                                                        ((xa_air_v_op_arg1(C) band 63) >= 3);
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
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when the first destination of `ins` is tainted by it, given the tainted set `tm`: an unproven product
%% (xa-air-l-r1w-mul-ok-p) or an `i64` op other than a proof-restoring one (xa-air-l-r1w-clears-p) with a tainted
%% operand. A tainted value may be a raw word to alien-ir-verify.
xa_air_l_r1w_taints_p(Insts, J, B, Fn, Preds, Tm) ->
    Ins = al_at(Insts, J),
    Ds = xa_air_inst_dsts(Ins),
    Op = al_str(xa_air_inst_op(Ins)),
    case (is_list(Ds) andalso Ds =/= []) of
        true ->
            case (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64") of
                true ->
                    case al_truthy(xa_air_l_r1w_eq2(Op, "l.mul", "l.mul.ovf")) of
                        true -> (not al_truthy(xa_air_l_r1w_mul_ok_p(Insts, J, B, Fn, Preds)));
                        false -> case al_truthy(xa_air_l_r1w_clears_p(Ins)) of
                            true -> nil;
                            false -> case al_truthy(string_eq_at(Op, 0, "l.")) of
                                true -> xa_air_l_r1w_any_tainted_p(xa_air_inst_args(Ins), Tm);
                                false -> nil
                            end
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tainted set `tm` after the instructions `insts[j..n)` of block `b`.
xa_air_l_r1w_taint_insts(Insts, J, N, B, Fn, Preds, Tm) ->
    case (J >= N) of
        true -> Tm;
        false ->
            xa_air_l_r1w_taint_insts(
                Insts,
                al_wrap((J + 1)),
                N,
                B,
                Fn,
                Preds,
                case al_truthy(xa_air_l_r1w_taints_p(Insts, J, B, Fn, Preds, Tm)) of
                    true -> al_put(Tm, xa_air_v_dst_name(al_car(xa_air_inst_dsts(al_at(Insts, J)))), true);
                    false -> Tm
                end
            )
    end.

%% Tainted set `tm` after marking each `i64` block parameter of `params` whose incoming argument in `vals` is tainted.
xa_air_l_r1w_taint_params(Params, Vals, Tm) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
        true -> Tm;
        false ->
            xa_air_l_r1w_taint_params(
                al_cdr(Params),
                al_cdr(Vals),
                case ((al_str(xa_air_v_param_type(al_car(Params))) =:= "i64") andalso
                    al_truthy(xa_air_l_r1w_tainted_op_p(al_car(Vals), Tm))) of
                    true -> al_put(Tm, xa_air_v_param_name(al_car(Params)), true);
                    false -> Tm
                end
            )
    end.

%% Tainted set `tm` after the edge arguments of terminator operands `args` (`blk-ref` and `sw-arm` targets).
xa_air_l_r1w_taint_edges(Args, Fn, Tm) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Tm;
        false ->
            A = al_car(Args),
            Br = case (xa_air_v_op_tag(A) =:= 'blk-ref') of
                true -> A;
                false -> case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                    true -> al_nth(2, A);
                    false -> nil
                end
            end,
            Bi = case (Br =:= nil orelse Br =:= []) of
                true -> nil;
                false -> maps:get(xa_air_v_op_arg1(Br), xa_air_fn_blkidx(Fn), nil)
            end,
            xa_air_l_r1w_taint_edges(
                al_cdr(Args),
                Fn,
                case is_number(Bi) of
                    true -> xa_air_l_r1w_taint_params(xa_air_blk_params(al_at(xa_air_fn_blocks(Fn), Bi)), al_nth(2, Br), Tm);
                    false -> Tm
                end
            )
    end.

%% One pass of the taint analysis over `blocks[b..nb)`.
xa_air_l_r1w_taint_blks(Blocks, B, Nb, Fn, Preds, Tm) ->
    case (B >= Nb) of
        true -> Tm;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm1 = xa_air_l_r1w_taint_insts(Insts, 0, al_len(Insts), B, Fn, Preds, Tm),
            Term = xa_air_blk_term(Blk),
            xa_air_l_r1w_taint_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Fn,
                Preds,
                case (not (Term =:= nil orelse Term =:= [])) of
                    true -> xa_air_l_r1w_taint_edges(xa_air_term_args(Term), Fn, Tm1);
                    false -> Tm1
                end
            )
    end.

%% Fixpoint of xa-air-l-r1w-taint-blks from `tm` (the set only grows, so it ends within the number of values).
xa_air_l_r1w_taint_fix(Blocks, Nb, Fn, Preds, Tm) ->
    Tm1 = xa_air_l_r1w_taint_blks(Blocks, 0, Nb, Fn, Preds, Tm),
    case (al_len(Tm1) =:= al_len(Tm)) of
        true -> Tm1;
        false -> xa_air_l_r1w_taint_fix(Blocks, Nb, Fn, Preds, Tm1)
    end.

%% `attrs` without its `tag0` entries.
xa_air_l_r1w_drop_tag0(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Attrs)) andalso (al_str(al_car(al_car(Attrs))) =:= "tag0")) of
            true -> xa_air_l_r1w_drop_tag0(al_cdr(Attrs), Acc);
            false -> xa_air_l_r1w_drop_tag0(al_cdr(Attrs), al_cons(al_car(Attrs), Acc))
        end
    end.

%% True when `ins` is an `l.fix.word` carrying `tag0` whose operand is tainted in `tm`.
xa_air_l_r1w_strip_p(Ins, Tm) ->
    case (al_str(xa_air_inst_op(Ins)) =:= "l.fix.word") of
        true ->
            case al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(Ins), "tag0")) of
                true ->
                    case al_pairp(xa_air_inst_args(Ins)) of
                        true ->
                            xa_air_l_r1w_tainted_op_p(al_car(xa_air_inst_args(Ins)), Tm);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Instructions of one block with the `tag0` of every tainted `l.fix.word` dropped, or nil when none is.
xa_air_l_r1w_insts(Insts, I, N, Tm, Acc, Chg) ->
    case (I >= N) of
        true ->
            case al_truthy(Chg) of
                true -> xa_air_list_to_vec(lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Ins = al_at(Insts, I),
            case al_truthy(xa_air_l_r1w_strip_p(Ins, Tm)) of
                true ->
                    xa_air_l_r1w_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Tm,
                        al_cons(xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            xa_air_inst_op(Ins),
                            xa_air_inst_args(Ins),
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            xa_air_l_r1w_drop_tag0(xa_air_inst_attrs(Ins), nil)
                        ), Acc),
                        true
                    );
                false -> xa_air_l_r1w_insts(Insts, al_wrap((I + 1)), N, Tm, al_cons(Ins, Acc), Chg)
            end
    end.

%% Blocks `blocks[b..)` rewritten by xa-air-l-r1w-insts onto `acc`, with `chg` true once any block changed.
xa_air_l_r1w_blks(Blocks, B, Nb, Tm, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            case al_truthy(Chg) of
                true -> xa_air_list_to_vec(lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ni = xa_air_l_r1w_insts(Insts, 0, al_len(Insts), Tm, nil, nil),
            xa_air_l_r1w_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Tm,
                al_cons(case (Ni =:= nil orelse Ni =:= []) of
                    true -> Blk;
                    false ->
                        xa_air_mk_blk(
                            xa_air_blk_id(Blk),
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            Ni,
                            xa_air_blk_term(Blk),
                            xa_air_blk_attrs(Blk)
                        )
                end, Acc),
                case Chg of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not (Ni =:= nil orelse Ni =:= []))
                end
            )
    end.

%% Scan `insts[i..n)` for R1W necessity bitmask: bit 1 `l.mul`/`l.mul.ovf` seed, bit 2 `l.fix.word` sink.
% local
% -spec xa_air_l_r1w_need_insts(any(), integer(), integer(), integer()) -> integer().
xa_air_l_r1w_need_insts(Insts, I, N, Mask) ->
    case ((I >= N) orelse (Mask =:= 3)) of
        true -> Mask;
        false ->
            Ins = al_at(Insts, I),
            O0 = case (is_tuple(Ins) andalso element(1, Ins) =:= al_vec) of
                true -> al_at(Ins, 2);
                false -> xa_air_inst_op(Ins)
            end,
            Op = case is_list(O0) of
                true -> O0;
                false -> al_str(O0)
            end,
            M1 = case ((Op =:= "l.mul") orelse (Op =:= "l.mul.ovf")) of
                true -> (Mask bor 1);
                false -> case (Op =:= "l.fix.word") of
                    true -> (Mask bor 2);
                    false -> Mask
                end
            end,
            xa_air_l_r1w_need_insts(Insts, al_wrap((I + 1)), N, M1)
    end.

%% True when `blocks[b..nb)` contains both an `l.mul`/`l.mul.ovf` taint source and an `l.fix.word` target.
% local
% -spec xa_air_l_r1w_needs_p(any(), integer(), integer(), integer()) -> boolean().
xa_air_l_r1w_needs_p(Blocks, B, Nb, Mask) ->
    case (Mask =:= 3) of
        true -> true;
        false -> case (B >= Nb) of
            true -> nil;
            false -> Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_l_r1w_needs_p(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_l_r1w_need_insts(Insts, 0, al_len(Insts), Mask)
            )
        end
    end.

%% GC-root rule R1 legalization of a function's final AIR-L, run by both backends before instruction selection.
%% Products whose fixnum proof alien-ir-verify might not see after register allocation (no constant or call-free
%% built factor, xa-air-l-r1w-mul-ok-p) taint every `i64` value computed from them up to a proof-restoring mask or
%% shift, through block parameters too; each `l.fix.word` of a tainted value loses `tag0`, so the backend masks it.
xa_air_l_r1w_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blocks),
    case ((Nb =:= 0) orelse (not al_truthy(xa_air_l_r1w_needs_p(Blocks, 0, Nb, 0)))) of
        true -> Fn;
        false ->
            Preds0 = al_put(#{}, xa_air_blk_name(al_at(Blocks, 0)), al_cons(1, -1)),
            Preds = xa_air_l_r1w_preds(Blocks, 0, Nb, Preds0),
            Tm = xa_air_l_r1w_taint_fix(Blocks, Nb, Fn, Preds, #{}),
            Nbs = case (al_len(Tm) =:= 0) of
                true -> nil;
                false -> xa_air_l_r1w_blks(Blocks, 0, Nb, Tm, nil, nil)
            end,
            case (Nbs =:= nil orelse Nbs =:= []) of
                true -> Fn;
                false ->
                    xa_air_mk_fn(
                        xa_air_fn_name(Fn),
                        xa_air_fn_params(Fn),
                        xa_air_fn_rets(Fn),
                        xa_air_fn_effects(Fn),
                        xa_air_fn_caps(Fn),
                        Nbs,
                        xa_air_fn_valtbl(Fn),
                        xa_air_fn_valord(Fn),
                        xa_air_fn_blkidx(Fn),
                        xa_air_fn_attrs(Fn)
                    )
            end
    end.

%% Zero-allocation static RO-data `"l_64".."l_127"` lookup via binary dispatch.
% local
% -spec xa_air_h2l_l_name_hi(integer()) -> string().
xa_air_h2l_l_name_hi(Vid) ->
    case (Vid < 96) of
        true -> case (Vid < 80) of
            true -> case (Vid < 72) of
                true ->
                    case Vid of
                        64 -> "l_64";
                        65 -> "l_65";
                        66 -> "l_66";
                        67 -> "l_67";
                        68 -> "l_68";
                        69 -> "l_69";
                        70 -> "l_70";
                        _ -> "l_71"
                    end;
                false ->
                    case Vid of
                        72 -> "l_72";
                        73 -> "l_73";
                        74 -> "l_74";
                        75 -> "l_75";
                        76 -> "l_76";
                        77 -> "l_77";
                        78 -> "l_78";
                        _ -> "l_79"
                    end
            end;
            false -> case (Vid < 88) of
                true -> case Vid of
                    80 -> "l_80";
                    81 -> "l_81";
                    82 -> "l_82";
                    83 -> "l_83";
                    84 -> "l_84";
                    85 -> "l_85";
                    86 -> "l_86";
                    _ -> "l_87"
                end;
                false -> case Vid of
                    88 -> "l_88";
                    89 -> "l_89";
                    90 -> "l_90";
                    91 -> "l_91";
                    92 -> "l_92";
                    93 -> "l_93";
                    94 -> "l_94";
                    _ -> "l_95"
                end
            end
        end;
        false -> case (Vid < 112) of
            true -> case (Vid < 104) of
                true ->
                    case Vid of
                        96 -> "l_96";
                        97 -> "l_97";
                        98 -> "l_98";
                        99 -> "l_99";
                        100 -> "l_100";
                        101 -> "l_101";
                        102 -> "l_102";
                        _ -> "l_103"
                    end;
                false ->
                    case Vid of
                        104 -> "l_104";
                        105 -> "l_105";
                        106 -> "l_106";
                        107 -> "l_107";
                        108 -> "l_108";
                        109 -> "l_109";
                        110 -> "l_110";
                        _ -> "l_111"
                    end
            end;
            false -> case (Vid < 120) of
                true -> case Vid of
                    112 -> "l_112";
                    113 -> "l_113";
                    114 -> "l_114";
                    115 -> "l_115";
                    116 -> "l_116";
                    117 -> "l_117";
                    118 -> "l_118";
                    _ -> "l_119"
                end;
                false -> case Vid of
                    120 -> "l_120";
                    121 -> "l_121";
                    122 -> "l_122";
                    123 -> "l_123";
                    124 -> "l_124";
                    125 -> "l_125";
                    126 -> "l_126";
                    _ -> "l_127"
                end
            end
        end
    end.

%% Zero-allocation static RO-data `"l_0".."l_127"` lookup via binary dispatch, else `cat` + `number-to-string`.
% local
% -spec xa_air_h2l_l_name(integer()) -> string().
xa_air_h2l_l_name(Vid) ->
    case ((Vid < 0) orelse (Vid >= 128)) of
        true -> ("l_" ++ al_str(Vid));
        false -> case (Vid >= 64) of
            true -> xa_air_h2l_l_name_hi(Vid);
            false -> case (Vid < 32) of
                true -> case (Vid < 16) of
                    true -> case (Vid < 8) of
                        true ->
                            case Vid of
                                0 -> "l_0";
                                1 -> "l_1";
                                2 -> "l_2";
                                3 -> "l_3";
                                4 -> "l_4";
                                5 -> "l_5";
                                6 -> "l_6";
                                _ -> "l_7"
                            end;
                        false ->
                            case Vid of
                                8 -> "l_8";
                                9 -> "l_9";
                                10 -> "l_10";
                                11 -> "l_11";
                                12 -> "l_12";
                                13 -> "l_13";
                                14 -> "l_14";
                                _ -> "l_15"
                            end
                    end;
                    false -> case (Vid < 24) of
                        true -> case Vid of
                            16 -> "l_16";
                            17 -> "l_17";
                            18 -> "l_18";
                            19 -> "l_19";
                            20 -> "l_20";
                            21 -> "l_21";
                            22 -> "l_22";
                            _ -> "l_23"
                        end;
                        false -> case Vid of
                            24 -> "l_24";
                            25 -> "l_25";
                            26 -> "l_26";
                            27 -> "l_27";
                            28 -> "l_28";
                            29 -> "l_29";
                            30 -> "l_30";
                            _ -> "l_31"
                        end
                    end
                end;
                false -> case (Vid < 48) of
                    true -> case (Vid < 40) of
                        true ->
                            case Vid of
                                32 -> "l_32";
                                33 -> "l_33";
                                34 -> "l_34";
                                35 -> "l_35";
                                36 -> "l_36";
                                37 -> "l_37";
                                38 -> "l_38";
                                _ -> "l_39"
                            end;
                        false ->
                            case Vid of
                                40 -> "l_40";
                                41 -> "l_41";
                                42 -> "l_42";
                                43 -> "l_43";
                                44 -> "l_44";
                                45 -> "l_45";
                                46 -> "l_46";
                                _ -> "l_47"
                            end
                    end;
                    false -> case (Vid < 56) of
                        true -> case Vid of
                            48 -> "l_48";
                            49 -> "l_49";
                            50 -> "l_50";
                            51 -> "l_51";
                            52 -> "l_52";
                            53 -> "l_53";
                            54 -> "l_54";
                            _ -> "l_55"
                        end;
                        false -> case Vid of
                            56 -> "l_56";
                            57 -> "l_57";
                            58 -> "l_58";
                            59 -> "l_59";
                            60 -> "l_60";
                            61 -> "l_61";
                            62 -> "l_62";
                            _ -> "l_63"
                        end
                    end
                end
            end
        end
    end.

%% Scan forward from `vid` until `"l_<vid>"` is absent from `used`, returning `(name . next-vid)`.
% local
% -spec xa_air_h2l_fresh_l_loop(integer(), any()) -> any().
xa_air_h2l_fresh_l_loop(Vid, Used) ->
    Cand = xa_air_h2l_l_name(Vid),
    case al_null(maps:is_key(Cand, Used)) of
        true -> al_cons(Cand, al_wrap((Vid + 1)));
        false -> xa_air_h2l_fresh_l_loop(al_wrap((Vid + 1)), Used)
    end.

%% Allocate a fresh `l_*` SSA variable name avoiding all pre-existing value names in the function.
xa_air_h2l_fresh_val(St) ->
    Vid = xa_air_h2l_st_vid(St),
    Uv = xa_air_h2l_st_uvals(St),
    case (Uv =:= nil orelse Uv =:= []) of
        true -> al_cons(xa_air_h2l_l_name(Vid), xa_air_h2l_st_set_vid(St, al_wrap((Vid + 1))));
        false ->
            R = xa_air_h2l_fresh_l_loop(Vid, Uv),
            al_cons(al_car(R), xa_air_h2l_st_set_vid(St, al_cdr(R)))
    end.

%% Allocate a fresh `lb_*` basic-block label avoiding all pre-existing block labels in the function.
xa_air_h2l_fresh_blk(St) ->
    R = xa_air_l_fresh_val_loop("lb_", xa_air_h2l_st_bid(St), xa_air_h2l_st_ublks(St)),
    al_cons(al_car(R), xa_air_h2l_st_set_bid(St, al_cdr(R))).

%% Look up an existing shared trap block entry by trap kind in the function's trap alist.
xa_air_h2l_trap_find(Kind, Lst) ->
    case (Lst =:= nil orelse Lst =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Lst)) =:= Kind) of
            true -> al_car(Lst);
            false -> xa_air_h2l_trap_find(Kind, al_cdr(Lst))
        end
    end.

%% Shared per-function trap blocks, one per trap kind (an alist of (kind bid . src)); 'no-share inside regions.
xa_air_h2l_ensure_type_trap_blk(Kind, Src, St) ->
    Cur = xa_air_h2l_st_traptype(St),
    Ent = case (is_list(Cur) andalso Cur =/= []) of
        true -> xa_air_h2l_trap_find(Kind, Cur);
        false -> nil
    end,
    case (is_list(Ent) andalso Ent =/= []) of
        true -> al_cons(al_car(al_cdr(Ent)), St);
        false -> case (Cur =:= 'no-share') of
            true -> xa_air_h2l_fresh_blk(St);
            false -> Brt = xa_air_h2l_fresh_blk(St),
            Tblk = al_car(Brt),
            al_cons(Tblk, xa_air_h2l_st_set_traptype(al_cdr(Brt), al_cons([Kind | al_cons(Tblk, Src)], Cur)))
        end
    end.

%% Emit a local cold trap block immediately when trap-block sharing is disabled (`'no-share`); no-op when shared.
xa_air_h2l_finish_local_trap_blk(Kind, Tblk, Src, St) ->
    case (xa_air_h2l_st_traptype(St) =:= 'no-share') of
        true -> xa_air_h2l_emit_trap_blk(Tblk, Kind, Src, St);
        false -> St
    end.

%% Trap block carrying the offending value (kind "i64": typed-i64 guard failure needs the value's type for the message).
%% Always emitted locally (the value is only in scope here), right after the branch that targets it.
xa_air_h2l_emit_trap_blk_val(Bname, TrapKind, Vop, Src, St) ->
    _Th1 = St,
    _Th2 = xa_air_h2l_open_blk(Bname, nil, ["cold"], _Th1),
    xa_air_h2l_close_blk(xa_air_mk_term("trap", [['imm-sym', TrapKind], Vop], Src, nil), _Th2).

%% Open an AIR-L basic block with empty instructions, explicit parameters, and attributes.
xa_air_h2l_open_blk(Bname, Bparams, Battrs, St) ->
    xa_air_h2l_st_set_blk(St, Bname, Bparams, nil, Battrs).

%% Append a pre-constructed AIR-L instruction to the currently open block.
xa_air_h2l_emit_inst(Ins, St) ->
    xa_air_h2l_st_push_inst(St, Ins).

%% Specialize 1-arg `tailcall.rt rt_b_print` / `rt_b_print_err` on a proven `"string"` argument to `rt_b_print*_str`.
% local
xa_air_h2l_spec_print_term(Term, Kmap) ->
    case ((not (Term =:= nil orelse Term =:= [])) andalso
        (al_str(xa_air_term_op(Term)) =:= "tailcall.rt")) of
        true ->
            Args = xa_air_term_args(Term),
            case ((is_list(Args) andalso Args =/= []) andalso
                (xa_list_len(Args) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-sym') andalso
                al_truthy(begin
                    Cn = al_str(xa_air_v_op_arg1(al_nth(0, Args))),
                    ((Cn =:= "rt_b_print") orelse (Cn =:= "rt_b_print_err"))
                end) andalso
                al_truthy(xa_air_h2l_op_is_kind_p(al_nth(1, Args), Kmap, "string"))) of
                true ->
                    Cn_1 = case (al_str(xa_air_v_op_arg1(al_nth(0, Args))) =:= "rt_b_print") of
                        true -> "rt_b_print_str";
                        false -> "rt_b_print_err_str"
                    end,
                    xa_air_mk_term(
                        "tailcall.rt",
                        [['imm-sym', Cn_1], al_nth(1, Args)],
                        xa_air_term_src(Term),
                        xa_air_term_attrs(Term)
                    );
                false -> Term
            end;
        false -> Term
    end.

%% Record a raw block in lowering order, unpacking the shared header only once; for cold B3 error-sink blocks
%% carrying unboxed `f64` values in `f64map`, materializes `rt_f64_box` immediately before each audited sink use.
xa_air_h2l_close_blk(Term, St) ->
    Term_1 = xa_air_h2l_spec_print_term(Term, xa_air_h2l_st_kmap(St)),
    Hdr = al_at(St, 4),
    Insts0 = lists:reverse(xa_air_h2l_st_insts(St)),
    Battrs = case (Hdr =:= nil orelse Hdr =:= []) of
        true -> nil;
        false -> al_at(Hdr, 2)
    end,
    F64m = xa_air_h2l_st_f64map(St),
    B3P = case (not (F64m =:= nil orelse F64m =:= [])) of
        true ->
            case (al_len(F64m) > 0) of
                true ->
                    case al_truthy(xa_air_v_has_attr_p(Battrs, "cold")) of
                        true ->
                            xa_air_h2l_b3_sink_term_p(Term_1);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Rw = case al_truthy(B3P) of
        true -> xa_air_h2l_b3_box_at_sink_l(Insts0, Term_1, F64m, St);
        false -> [Insts0, Term_1, St]
    end,
    Fblk = case (Hdr =:= nil orelse Hdr =:= []) of
        true -> [nil, nil, al_nth(0, Rw), al_nth(1, Rw), nil];
        false -> [al_at(Hdr, 0), al_at(Hdr, 1), al_nth(0, Rw), al_nth(1, Rw), Battrs]
    end,
    xa_air_h2l_st_add_fblk(al_nth(2, Rw), Fblk).

%% Emit an AIR-L instruction carrying the current source location and empty fact list.
xa_air_h2l_emit(Dsts, Op, Args, Attrs, St) ->
    xa_air_h2l_emit_inst(xa_air_mk_inst(Dsts, Op, Args, nil, xa_air_h2l_st_src(St), Attrs), St).

%% Emit an AIR-L instruction preserving explicit type/aliasing facts and attributes.
xa_air_h2l_emit_facts(Dsts, Op, Args, Facts, Attrs, St) ->
    xa_air_h2l_emit_inst(xa_air_mk_inst(Dsts, Op, Args, Facts, xa_air_h2l_st_src(St), Attrs), St).

%% Emit a single-destination AIR-L instruction writing into an already-named SSA variable (noting a fixnum built by
%% construction, xa-air-h2l-note-fxw).
xa_air_h2l_emit_dst(Dname, Ty, Op, Args, Attrs, St) ->
    xa_air_h2l_emit([[Dname, Ty]], Op, Args, Attrs, xa_air_h2l_note_fxw(Dname, Op, Args, St)).

%% Emit a single-destination AIR-L instruction into a fresh `l_*` SSA variable with no attributes.
xa_air_h2l_emit_fresh(Ty, Op, Args, St) ->
    Vid = xa_air_h2l_st_vid(St),
    Uv = xa_air_h2l_st_uvals(St),
    case (Uv =:= nil orelse Uv =:= []) of
        true ->
            Vn = xa_air_h2l_l_name(Vid),
            Ins = xa_air_mk_inst([[Vn, Ty]], Op, Args, nil, xa_air_h2l_st_src(St), nil),
            al_cons(Vn, xa_air_h2l_st_set_vid_inst(St, al_wrap((Vid + 1)), Ins));
        false ->
            Vr = xa_air_h2l_fresh_l_loop(Vid, Uv),
            Vn_1 = al_car(Vr),
            Ins_1 = xa_air_mk_inst([[Vn_1, Ty]], Op, Args, nil, xa_air_h2l_st_src(St), nil),
            al_cons(Vn_1, xa_air_h2l_st_set_vid_inst(St, al_cdr(Vr), Ins_1))
    end.

%% Emit a single-destination AIR-L instruction into a fresh `l_*` SSA variable with explicit attributes.
xa_air_h2l_emit_fresh_attrs(Ty, Op, Args, Attrs, St) ->
    Vid = xa_air_h2l_st_vid(St),
    Uv = xa_air_h2l_st_uvals(St),
    case (Uv =:= nil orelse Uv =:= []) of
        true ->
            Vn = xa_air_h2l_l_name(Vid),
            Ins = xa_air_mk_inst([[Vn, Ty]], Op, Args, nil, xa_air_h2l_st_src(St), Attrs),
            al_cons(Vn, xa_air_h2l_st_set_vid_inst(St, al_wrap((Vid + 1)), Ins));
        false ->
            Vr = xa_air_h2l_fresh_l_loop(Vid, Uv),
            Vn_1 = al_car(Vr),
            Ins_1 = xa_air_mk_inst([[Vn_1, Ty]], Op, Args, nil, xa_air_h2l_st_src(St), Attrs),
            al_cons(Vn_1, xa_air_h2l_st_set_vid_inst(St, al_cdr(Vr), Ins_1))
    end.

%% Construct an unconditional AIR-L `jump` terminator forwarding SSA variable arguments.
xa_air_h2l_jump_term(Target, ArgVars, Src) ->
    xa_air_mk_term("jump", [['blk-ref', Target, xa_air_l_map_vars(ArgVars, nil)]], Src, nil).

%% Construct a conditional AIR-L `br` terminator forwarding branch arguments to both target blocks.
xa_air_h2l_br_term(CondV, TBlk, TArgs, FBlk, FArgs, Src) ->
    xa_air_mk_term(
        "br",
        [
            [var, CondV],
            ['blk-ref', TBlk, xa_air_l_map_vars(TArgs, nil)],
            ['blk-ref', FBlk, xa_air_l_map_vars(FArgs, nil)]
        ],
        Src,
        nil
    ).

%% Emit a standalone cold basic block terminating immediately with `(trap <kind>)`.
xa_air_h2l_emit_trap_blk(Bname, TrapKind, Src, St) ->
    _Th1 = St,
    _Th2 = xa_air_h2l_open_blk(Bname, nil, ["cold"], _Th1),
    xa_air_h2l_close_blk(xa_air_mk_term("trap", [['imm-sym', TrapKind]], Src, nil), _Th2).

%% True when every element in `[i, n)` of static vector datum `v` is an inline 61-bit fixnum (never BigInt/f64/heap).
xa_air_h2l_all_fix_vec_p(V, I, N) ->
    case (I >= N) of
        true -> true;
        false -> E = al_at(V, I),
        case (is_number(E) andalso
            al_null(is_float(E)) andalso
            (E >= -1152921504606846976) andalso
            (E =< 1152921504606846975)) of
            true -> xa_air_h2l_all_fix_vec_p(V, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Fact / kind helpers for H->L
%% Map each module data label to its runtime kind string (`string`, `f64`, `vec`, `pair`, `bigint`); a string
%% payload of at most 32 bytes is also kept under "$s:<label>" for `xa-air-h2l-short-str-const`, an `f64`
%% payload under "$f:<label>" for `xa-air-h2l-f64-const-raw`, and a plain subtag-104 `vec` literal's exact
%% length under "$vl:<label>" (plus "$vf:<label>" = t when every element is a fixnum).
xa_air_h2l_build_data_kinds(Data, Acc) ->
    case (Data =:= nil orelse Data =:= []) of
        true -> Acc;
        false ->
            D = al_car(Data),
            xa_air_h2l_build_data_kinds(
                al_cdr(Data),
                case ((is_list(D) andalso D =/= []) andalso al_pairp(al_cdr(D)) andalso is_list(al_nth(0, D))) of
                    true ->
                        K = al_str(al_nth(1, D)),
                        PlP = al_pairp(al_cdr(al_cdr(D))),
                        Acc1 = xa_sb_put(al_nth(0, D), K, Acc),
                        case ((K =:= "string") andalso
                            al_truthy(PlP) andalso
                            is_list(al_nth(2, D)) andalso
                            (al_len(al_nth(2, D)) =< 32)) of
                            true -> xa_sb_put(("$s:" ++ al_nth(0, D)), al_nth(2, D), Acc1);
                            false -> case ((K =:= "f64") andalso al_truthy(PlP) andalso is_float(al_nth(2, D))) of
                                true -> xa_sb_put(("$f:" ++ al_nth(0, D)), al_nth(2, D), Acc1);
                                false -> case ((K =:= "vec") andalso al_truthy(PlP) andalso al_vecp(al_nth(2, D))) of
                                    true -> V = al_nth(2, D),
                                    Vn = al_len(V),
                                    Acc2 = xa_sb_put(("$vl:" ++ al_nth(0, D)), Vn, Acc1),
                                    case al_truthy(xa_air_h2l_all_fix_vec_p(V, 0, Vn)) of
                                        true -> xa_sb_put(("$vf:" ++ al_nth(0, D)), true, Acc2);
                                        false -> Acc2
                                    end;
                                    false -> case ((K =:= "bigint") andalso
                                        al_truthy(PlP) andalso
                                        is_number(al_nth(2, D)) andalso
                                        al_null(is_float(al_nth(2, D)))) of
                                        true -> Nv = al_nth(2, D),
                                        U64 = al_mod(Nv, 18446744073709551616),
                                        I64v = case (U64 >= 9223372036854775808) of
                                            true -> (U64 - 18446744073709551616);
                                            false -> U64
                                        end,
                                        Acc2_1 = xa_sb_put(("$i:" ++ al_nth(0, D)), I64v, Acc1),
                                        case ((Nv >= 0) andalso (Nv < 18446744073709551616)) of
                                            true -> xa_sb_put(("$u:" ++ al_nth(0, D)), true, Acc2_1);
                                            false -> Acc2_1
                                        end;
                                        false -> Acc1
                                    end
                                end
                            end
                        end;
                    false -> Acc
                end
            )
    end.

%% Extract the first recognized runtime kind name from an AIR fact list (`"pair"`, `("kind" "pair")`, or the
%% fixnum fact `"fix"`, which maps to kind "fix").
xa_air_h2l_extract_fact_kind(Facts) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false ->
            F = al_car(Facts),
            case is_list(F) of
                true -> case ((F =:= "fix") orelse (not al_null(xa_air_kind_info(F)))) of
                    true -> F;
                    false -> xa_air_h2l_extract_fact_kind(al_cdr(Facts))
                end;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    (al_str(al_car(F)) =:= "kind") andalso
                    al_pairp(al_cdr(F))) of
                    true -> al_str(al_nth(1, F));
                    false -> xa_air_h2l_extract_fact_kind(al_cdr(Facts))
                end
            end
    end.

%% Check whether a variable operand is recorded as having `target-kind` in the function's kind map.
xa_air_h2l_op_is_kind_p(OrigOp, KindMap, TargetKind) ->
    ((xa_air_v_op_tag(OrigOp) =:= var) andalso
        (xa_sb_get_val(xa_air_v_op_arg1(OrigOp), KindMap) =:= TargetKind)).

%% Normalize short kind aliases (`str`/`sym`/`clo`/`struct`) before kind-disjointness checks.
xa_air_h2l_norm_kind(K) ->
    case (K =:= "str") of
        true -> "string";
        false -> case (K =:= "sym") of
            true -> "symbol";
            false -> case (K =:= "clo") of
                true -> "closure";
                false -> case (K =:= "struct") of
                    true -> "vec";
                    false -> K
                end
            end
        end
    end.

%% Return the known static kind string of a variable operand from `kind-map` or the verifier fact chain, else nil.
xa_air_h2l_op_known_kind(Op, KindMap, Valtbl, Blocks) ->
    case (not (xa_air_v_op_tag(Op) =:= var)) of
        true -> nil;
        false ->
            Vn = xa_air_v_op_arg1(Op),
            Km = xa_sb_get_val(Vn, KindMap),
            case is_list(Km) of
                true -> Km;
                false -> case ((Valtbl =:= nil orelse Valtbl =:= []) orelse (Blocks =:= nil orelse Blocks =:= [])) of
                    true -> nil;
                    false -> Kf = xa_air_v_chain_get_fact_loop(Vn, "kind", Valtbl, Blocks, #{}, 0),
                    case (Kf =:= nil orelse Kf =:= []) of
                        true -> nil;
                        false -> al_str(al_cdr(Kf))
                    end
                end
            end
    end.

%% Test whether a value statically known to have kind `known` (or nil if unknown) can possibly match `target`.
xa_air_h2l_kind_may_be_p(Known, Target) ->
    case (Known =:= nil orelse Known =:= []) of
        true -> true;
        false ->
            Kk = xa_air_h2l_norm_kind(Known),
            Tk = xa_air_h2l_norm_kind(Target),
            case (Kk =:= Tk) of
                true -> true;
                false -> case (Tk =:= "vec") of
                    true -> ((Kk =:= "raw-f64-struct") orelse (Kk =:= "raw-i64-struct"));
                    false -> case ((Tk =:= "raw-f64-struct") orelse (Tk =:= "raw-i64-struct")) of
                        true -> (Kk =:= "vec");
                        false -> case (Tk =:= "pair") of
                            true -> (Kk =:= "list");
                            false -> case (Tk =:= "nil") of
                                true -> (Kk =:= "list");
                                false -> case (Tk =:= "list") of
                                    true -> ((Kk =:= "pair") orelse (Kk =:= "nil"));
                                    false -> case (Tk =:= "number") of
                                        true -> ((Kk =:= "fix") orelse (Kk =:= "bigint") orelse (Kk =:= "int") orelse (Kk =:= "f64"));
                                        false -> case ((Tk =:= "fix") orelse (Tk =:= "bigint")) of
                                            true -> ((Kk =:= "number") orelse (Kk =:= "int"));
                                            false -> case (Tk =:= "f64") of
                                                true -> (Kk =:= "number");
                                                false -> case (Tk =:= "int") of
                                                    true -> ((Kk =:= "fix") orelse (Kk =:= "bigint") orelse (Kk =:= "number"));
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

%% Test whether `op` can possibly have runtime kind `target`, avoiding dead tagged loads on conflicting `(kind ...)` facts.
xa_air_h2l_op_may_be_kind_p(Op, KindMap, Valtbl, Blocks, Target) ->
    xa_air_h2l_kind_may_be_p(xa_air_h2l_op_known_kind(Op, KindMap, Valtbl, Blocks), Target).

%% True for `at` on a receiver proven to be an i32/u8 vector or a string: every element or byte code it returns is a
%% fixnum (any other outcome traps), so arithmetic and index uses of the result need no tag test.
xa_air_h2l_at_fix_p(Rtn, Args, KindMap) ->
    case (Rtn =:= "rt_b_at") of
        true ->
            case (xa_list_len(Args) =:= 3) of
                true ->
                    case (xa_air_v_op_tag(al_nth(1, Args)) =:= var) of
                        true ->
                            begin
                                K = xa_sb_get_val(xa_air_v_op_arg1(al_nth(1, Args)), KindMap),
                                ((K =:= "i32-vec") orelse (K =:= "u8-vec") orelse (K =:= "string") orelse (K =:= "str"))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Infer the static runtime kind produced by an AIR-H instruction from its facts, opcode, constant
%% payload, or runtime callee.
xa_air_h2l_inst_kind(Op, Args, Facts, KindMap, DataMap) ->
    Fk = xa_air_h2l_extract_fact_kind(Facts),
    case (not (Fk =:= nil orelse Fk =:= [])) of
        true -> Fk;
        false -> case (Op =:= "h.const") of
            true -> case (Args =:= nil orelse Args =:= []) of
                true -> nil;
                false ->
                    Tg = xa_air_v_op_tag(al_car(Args)),
                    case (Tg =:= 'imm-i') of
                        true -> "fix";
                        false -> case (Tg =:= 'imm-nil') of
                            true -> "nil";
                            false -> case (Tg =:= 'imm-sym') of
                                true -> "symbol";
                                false -> case (Tg =:= 'imm-str') of
                                    true -> "string";
                                    false -> case (Tg =:= 'imm-data') of
                                        true -> xa_sb_get_val(al_str(xa_air_v_op_arg1(al_car(Args))), DataMap);
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
            end;
            false -> case (Op =:= "l.fix.word") of
                true -> "fix";
                false -> case al_truthy(string_eq_at(Op, 0, "l.")) of
                    true -> nil;
                    false -> case (Op =:= "h.refine") of
                        true -> F1 = case al_pairp(al_cdr(Args)) of
                            true -> xa_air_v_op_arg1(al_nth(1, Args));
                            false -> nil
                        end,
                        Rk = case (F1 =:= nil orelse F1 =:= []) of
                            true -> nil;
                            false -> xa_air_h2l_extract_fact_kind([F1])
                        end,
                        case (not (Rk =:= nil orelse Rk =:= [])) of
                            true -> Rk;
                            false -> case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                                true -> xa_sb_get_val(xa_air_v_op_arg1(al_car(Args)), KindMap);
                                false -> nil
                            end
                        end;
                        false -> case (Op =:= "h.check") of
                            true -> case (is_list(Args) andalso Args =/= []) of
                                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                                false -> nil
                            end;
                            false -> case (Op =:= "h.cons") of
                                true -> "pair";
                                false -> case (Op =:= "h.vec.new") of
                                    true -> "vec";
                                    false -> case (Op =:= "h.f64.box") of
                                        true -> "f64";
                                        false -> case ((Op =:= "h.map.put") orelse (Op =:= "h.map.put.reuse")) of
                                            true -> "map";
                                            false -> case ((al_truthy(string_eq_at(Op, 0, "h.fx.")) andalso
                                                    ((not al_null(xa_air_h2l_fx_bin_l_op(Op))) orelse
                                                        (Op =:= "h.fx.mul") orelse
                                                        (Op =:= "h.fx.shl") orelse
                                                        (Op =:= "h.fx.shr") orelse
                                                        (Op =:= "h.fx.div") orelse
                                                        (Op =:= "h.fx.mod"))) orelse
                                                (Op =:= "h.vec.len") orelse
                                                (Op =:= "h.str.len") orelse
                                                (Op =:= "h.str.byte")) of
                                                true -> "fix";
                                                false -> case (Op =:= "call.rt") of
                                                    true -> Rtn = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-sym')) of
                                                        true -> al_str(xa_air_v_op_arg1(al_nth(0, Args)));
                                                        false -> nil
                                                    end,
                                                    case ((Rtn =:= "rt_b_f64_add") orelse
                                                        (Rtn =:= "rt_b_f64_sub") orelse
                                                        (Rtn =:= "rt_b_f64_mul") orelse
                                                        (Rtn =:= "rt_b_f64_div") orelse
                                                        (Rtn =:= "rt_b_f64_fma") orelse
                                                        (Rtn =:= "rt_b_f32_fma") orelse
                                                        (Rtn =:= "rt_b_f64_sqrt") orelse
                                                        (Rtn =:= "rt_b_f64_floor") orelse
                                                        (Rtn =:= "rt_b_f64_ceil") orelse
                                                        (Rtn =:= "rt_b_f64_trunc") orelse
                                                        (Rtn =:= "rt_b_f64") orelse
                                                        (Rtn =:= "rt_b_f64_i64")) of
                                                        true -> "f64";
                                                        false -> case ((Rtn =:= "rt_b_make_map") orelse
                                                            (Rtn =:= "rt_b_map_put") orelse
                                                            (Rtn =:= "rt_fbip_map_put") orelse
                                                            (Rtn =:= "rt_b_map_from_pairs") orelse
                                                            (Rtn =:= "rt_b_map_merge") orelse
                                                            (Rtn =:= "rt_b_map_del")) of
                                                            true -> "map";
                                                            false -> case ((Rtn =:= "rt_b_sym") orelse
                                                                (Rtn =:= "rt_b_string_to_symbol") orelse
                                                                (Rtn =:= "rt_str_range_to_sym")) of
                                                                true -> "symbol";
                                                                false -> case ((Rtn =:= "rt_b_f64_to_str") orelse
                                                                    (Rtn =:= "rt_b_str") orelse
                                                                    (Rtn =:= "rt_str_append2") orelse
                                                                    (Rtn =:= "rt_b_string_append") orelse
                                                                    (Rtn =:= "rt_b_number_to_string") orelse
                                                                    (Rtn =:= "rt_b_symbol_to_string") orelse
                                                                    (Rtn =:= "rt_b_mmap_file") orelse
                                                                    (Rtn =:= "rt_b_read_file") orelse
                                                                    (Rtn =:= "rt_b_bytes_concat") orelse
                                                                    (Rtn =:= "rt_b_strbuf_to_str") orelse
                                                                    (Rtn =:= "rt_b_print_str") orelse
                                                                    (Rtn =:= "rt_b_print_err_str")) of
                                                                    true -> "string";
                                                                    false -> case ((Rtn =:= "rt_b_vec") orelse (Rtn =:= "rt_b_vec_set") orelse (Rtn =:= "rt_fbip_vec_set")) of
                                                                        true -> "vec";
                                                                        false -> case ((Rtn =:= "rt_b_f64_vec_ref") orelse
                                                                            (Rtn =:= "rt_b_f32_vec_ref") orelse
                                                                            (Rtn =:= "rt_ext_bytes_f32_dot_at") orelse
                                                                            (Rtn =:= "rt_ext_bytes_f32_l2_at") orelse
                                                                            (Rtn =:= "rt_ffi_read_f64") orelse
                                                                            (Rtn =:= "rt_ffi_read_f32") orelse
                                                                            (Rtn =:= "rt_ffi_f64_dot_ptr") orelse
                                                                            ((Rtn =:= "rt_b_at") andalso
                                                                                (xa_list_len(Args) =:= 3) andalso
                                                                                (al_truthy(xa_air_h2l_op_is_kind_p(al_nth(1, Args), KindMap, "f64-vec")) orelse
                                                                                    al_truthy(xa_air_h2l_op_is_kind_p(al_nth(1, Args), KindMap, "f32-vec"))))) of
                                                                            true -> "f64";
                                                                            false -> case ((Rtn =:= "rt_b_i64_vec_make") orelse
                                                                                (Rtn =:= "rt_b_i64_vec_from_list") orelse
                                                                                (Rtn =:= "rt_b_i64_vec_set") orelse
                                                                                (Rtn =:= "rt_fbip_i64_vec_set") orelse
                                                                                al_truthy(xa_word_ntt_rt_p(Rtn)) orelse
                                                                                (Rtn =:= "rt_b_fd_mmap_read_i64_vec") orelse
                                                                                (Rtn =:= "rt_b_bytes_to_i64_vec") orelse
                                                                                (Rtn =:= "rt_b_i32_vec_hist")) of
                                                                                true -> "i64-vec";
                                                                                false -> case ((Rtn =:= "rt_b_f64_vec_from_list") orelse
                                                                                    (Rtn =:= "rt_b_f64_vec_set") orelse
                                                                                    (Rtn =:= "rt_fbip_f64_vec_set") orelse
                                                                                    (Rtn =:= "rt_b_fd_mmap_read_f64_vec") orelse
                                                                                    (Rtn =:= "rt_b_bytes_to_f64_vec") orelse
                                                                                    (Rtn =:= "rt_b_f64_vec_scatter_add") orelse
                                                                                    (Rtn =:= "rt_b_f64_vec_mul_add1")) of
                                                                                    true -> "f64-vec";
                                                                                    false -> case ((Rtn =:= "rt_b_i32_vec_make") orelse
                                                                                        (Rtn =:= "rt_b_i32_vec_from_list") orelse
                                                                                        (Rtn =:= "rt_b_i32_vec_set") orelse
                                                                                        (Rtn =:= "rt_fbip_i32_vec_set") orelse
                                                                                        (Rtn =:= "rt_b_fd_mmap_read_i32_vec") orelse
                                                                                        (Rtn =:= "rt_b_bytes_to_i32_vec") orelse
                                                                                        (Rtn =:= "rt_b_i32_vec_filter_range") orelse
                                                                                        (Rtn =:= "rt_b_f64_vec_filter_sel") orelse
                                                                                        (Rtn =:= "rt_b_i32_vec_pack_cond") orelse
                                                                                        (Rtn =:= "rt_b_i32_vec_filter_sel")) of
                                                                                        true -> "i32-vec";
                                                                                        false -> case ((Rtn =:= "rt_b_f32_vec_make") orelse
                                                                                            (Rtn =:= "rt_b_f32_vec_from_list") orelse
                                                                                            (Rtn =:= "rt_b_f32_vec_set") orelse
                                                                                            (Rtn =:= "rt_fbip_f32_vec_set") orelse
                                                                                            (Rtn =:= "rt_b_fd_mmap_read_f32_vec") orelse
                                                                                            (Rtn =:= "rt_b_bytes_to_f32_vec")) of
                                                                                            true -> "f32-vec";
                                                                                            false -> case ((Rtn =:= "rt_b_u8_vec_make") orelse
                                                                                                (Rtn =:= "rt_b_u8_vec_from_list") orelse
                                                                                                (Rtn =:= "rt_b_u8_vec_set") orelse
                                                                                                (Rtn =:= "rt_fbip_u8_vec_set") orelse
                                                                                                (Rtn =:= "rt_b_fd_mmap_read_u8") orelse
                                                                                                (Rtn =:= "rt_b_i32_vec_mask_range") orelse
                                                                                                (Rtn =:= "rt_b_f64_vec_mask_filter")) of
                                                                                                true -> "u8-vec";
                                                                                                false -> case ((Rtn =:= "rt_ext_bytes_from_str") orelse
                                                                                                    (Rtn =:= "rt_ext_bytes_slice") orelse
                                                                                                    (Rtn =:= "rt_ffi_ext_bytes_wrap")) of
                                                                                                    true -> "ext-bytes";
                                                                                                    false -> case ((Rtn =:= "rt_mut_bytes_set_u8") orelse
                                                                                                        (Rtn =:= "rt_mut_bytes_set_u16") orelse
                                                                                                        (Rtn =:= "rt_mut_bytes_set_u32") orelse
                                                                                                        (Rtn =:= "rt_mut_bytes_set_i64") orelse
                                                                                                        (Rtn =:= "rt_mut_bytes_fill") orelse
                                                                                                        (Rtn =:= "rt_mut_bytes_copy_from") orelse
                                                                                                        (Rtn =:= "rt_mut_bytes_swizzle4") orelse
                                                                                                        (Rtn =:= "rt_mut_bytes_color_conv") orelse
                                                                                                        (Rtn =:= "rt_mut_bytes_png_unfilter") orelse
                                                                                                        (Rtn =:= "rt_mut_bytes_yuv420_to_rgba")) of
                                                                                                        true -> "mut-bytes";
                                                                                                        false -> case (Rtn =:= "rt_ext_bytes_to_str") of
                                                                                                            true -> "string";
                                                                                                            false -> case ((Rtn =:= "rt_ext_bytes_len") orelse
                                                                                                                (Rtn =:= "rt_ext_bytes_u8_at") orelse
                                                                                                                (Rtn =:= "rt_ext_bytes_u16_at") orelse
                                                                                                                (Rtn =:= "rt_ext_bytes_u32_at") orelse
                                                                                                                (Rtn =:= "rt_ext_bytes_crc32c") orelse
                                                                                                                (Rtn =:= "rt_ext_bytes_cmp_str_range") orelse
                                                                                                                (Rtn =:= "rt_mut_bytes_len") orelse
                                                                                                                (Rtn =:= "rt_mut_bytes_u8_at") orelse
                                                                                                                (Rtn =:= "rt_mut_bytes_u16_at") orelse
                                                                                                                (Rtn =:= "rt_mut_bytes_u32_at")) of
                                                                                                                true -> "fix";
                                                                                                                false -> case ((Rtn =:= "rt_b_i64_vec_ref") orelse
                                                                                                                    (Rtn =:= "rt_i64_to_val") orelse
                                                                                                                    (Rtn =:= "rt_u64_to_val") orelse
                                                                                                                    (Rtn =:= "rt_b_f64_to_int") orelse
                                                                                                                    (Rtn =:= "rt_b_int") orelse
                                                                                                                    (Rtn =:= "rt_ffi_i64_to_val") orelse
                                                                                                                    (Rtn =:= "rt_ffi_u64_to_val") orelse
                                                                                                                    (Rtn =:= "rt_ffi_read_i64") orelse
                                                                                                                    (Rtn =:= "rt_ffi_read_i32") orelse
                                                                                                                    (Rtn =:= "rt_ffi_read_u32") orelse
                                                                                                                    (Rtn =:= "rt_ffi_read_u8") orelse
                                                                                                                    (Rtn =:= "rt_ffi_read_u32_be") orelse
                                                                                                                    (Rtn =:= "rt_ffi_read_u64_be")) of
                                                                                                                    true -> "int";
                                                                                                                    false -> case ((Rtn =:= "rt_add2") orelse
                                                                                                                        (Rtn =:= "rt_sub2") orelse
                                                                                                                        (Rtn =:= "rt_mul2") orelse
                                                                                                                        (Rtn =:= "rt_div2") orelse
                                                                                                                        (Rtn =:= "rt_mod2") orelse
                                                                                                                        (Rtn =:= "rt_neg")) of
                                                                                                                        true -> "number";
                                                                                                                        false -> case (Rtn =:= "rt_b_future") of
                                                                                                                            true -> "future";
                                                                                                                            false -> case ((Rtn =:= "rt_b_len") orelse
                                                                                                                                (Rtn =:= "rt_b_length") orelse
                                                                                                                                (Rtn =:= "rt_b_i64_vec_len") orelse
                                                                                                                                (Rtn =:= "rt_b_f64_vec_len") orelse
                                                                                                                                (Rtn =:= "rt_b_i32_vec_len") orelse
                                                                                                                                (Rtn =:= "rt_b_f32_vec_len") orelse
                                                                                                                                (Rtn =:= "rt_b_u8_vec_len") orelse
                                                                                                                                (Rtn =:= "rt_b_i32_vec_ref") orelse
                                                                                                                                (Rtn =:= "rt_b_u8_vec_ref") orelse
                                                                                                                                (Rtn =:= "rt_b_vec_len") orelse
                                                                                                                                (Rtn =:= "rt_b_string_length") orelse
                                                                                                                                (Rtn =:= "rt_b_bytes_skip_ws") orelse
                                                                                                                                (Rtn =:= "rt_b_bytes_scan_atom") orelse
                                                                                                                                (Rtn =:= "rt_b_bytes_find_byte") orelse
                                                                                                                                al_truthy(xa_word_rt_fix_p(Rtn)) orelse
                                                                                                                                (Rtn =:= "rt_b_bytes_crc32c") orelse
                                                                                                                                (Rtn =:= "rt_b_i64_vec_count_distinct_sel") orelse
                                                                                                                                (Rtn =:= "rt_b_bytes_find_byte_in") orelse
                                                                                                                                (Rtn =:= "rt_b_bytes_find_json_special") orelse
                                                                                                                                (Rtn =:= "rt_b_bytes_find_html_special") orelse
                                                                                                                                (Rtn =:= "rt_b_bytes_skip_json_ws") orelse
                                                                                                                                (Rtn =:= "rt_b_strbuf_len") orelse
                                                                                                                                al_truthy(xa_air_h2l_at_fix_p(Rtn, Args, KindMap))) of
                                                                                                                                true -> "fix";
                                                                                                                                false -> xa_word_rt_kind(Rtn)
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
    end.

%% True when an `h.refine` re-proves a heap kind contradicting the static kind its input already carries, so
%% collapsing the refinement into that input would strip the justification a guarded header or field read at a
%% negative offset needs to pass `xa-air-verify-mod` on the AIR-L module. Such a refinement is lowered as a
%% real AIR-L instruction (both backend kits emit it as a move) instead of being substituted away.
xa_air_h2l_refine_narrows_p(Args, KindMap) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse
        (not al_pairp(al_cdr(Args))) orelse
        (not (xa_air_v_op_tag(al_car(Args)) =:= var))) of
        true -> nil;
        false ->
            F1 = xa_air_v_op_arg1(al_nth(1, Args)),
            Rk = case (F1 =:= nil orelse F1 =:= []) of
                true -> nil;
                false -> xa_air_h2l_extract_fact_kind([F1])
            end,
            Pk = xa_sb_get_val(xa_air_v_op_arg1(al_car(Args)), KindMap),
            ((not (Rk =:= nil orelse Rk =:= [])) andalso
                (not (Pk =:= nil orelse Pk =:= [])) andalso
                (not (Rk =:= Pk)))
    end.

%% Kind classification for h.is / h.check
%% Classify an AIR kind name into its low-level representation test: exact word (`nil`), 3-bit low tag,
%% heap header subtag list, `list`, or `number`.
xa_air_h2l_kind_spec(K) ->
    case (K =:= "nil") of
        true -> al_cons(word, 7);
        false -> case (K =:= "fix") of
            true -> al_cons(tag, 0);
            false -> case (K =:= "pair") of
                true -> al_cons(tag, 1);
                false -> case ((K =:= "string") orelse (K =:= "str")) of
                    true -> al_cons(tag, 2);
                    false -> case ((K =:= "symbol") orelse (K =:= "sym")) of
                        true -> al_cons(tag, 3);
                        false -> case ((K =:= "closure") orelse (K =:= "clo")) of
                            true -> al_cons(tag, 4);
                            false -> case (K =:= "bigint") of
                                true -> al_cons(tag, 6);
                                false -> case (K =:= "number") of
                                    true -> [number];
                                    false -> case (K =:= "list") of
                                        true -> [list];
                                        false -> case (K =:= "cell") of
                                            true -> [subtags | [40]];
                                            false -> case (K =:= "f64-vec") of
                                                true -> [subtags | [56]];
                                                false -> case (K =:= "ext-bytes") of
                                                    true -> [subtags | [64]];
                                                    false -> case (K =:= "mut-bytes") of
                                                        true -> [subtags | [96]];
                                                        false -> case (K =:= "pid") of
                                                            true -> [subtags | [72]];
                                                            false -> case (K =:= "f32-vec") of
                                                                true -> [subtags | [88]];
                                                                false -> case ((K =:= "vec") orelse (K =:= "struct")) of
                                                                    true -> [subtags | [104, 120, 152]];
                                                                    false -> case (K =:= "raw-f64-struct") of
                                                                        true -> [subtags | [120]];
                                                                        false -> case (K =:= "i64-vec") of
                                                                            true -> [subtags | [136]];
                                                                            false -> case (K =:= "raw-i64-struct") of
                                                                                true -> [subtags | [152]];
                                                                                false -> case (K =:= "map") of
                                                                                    true -> [subtags | [168]];
                                                                                    false -> case (K =:= "future") of
                                                                                        true -> [subtags | [176]];
                                                                                        false -> case (K =:= "i32-vec") of
                                                                                            true -> [subtags | [184]];
                                                                                            false -> case (K =:= "slice") of
                                                                                                true -> [subtags | [200]];
                                                                                                false -> case (K =:= "strbuf") of
                                                                                                    true -> [subtags | [208]];
                                                                                                    false -> case (K =:= "f64") of
                                                                                                        true -> [subtags | [216]];
                                                                                                        false -> case (K =:= "hnode") of
                                                                                                            true -> [subtags | [232]];
                                                                                                            false -> case (K =:= "u8-vec") of
                                                                                                                true -> [subtags | [248]];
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

%% Refine a value on the edge where its 3-bit pointer tag was just proven to be 5, so the header read at `-5`
%% stays inside the window `xa-air-verify-mod` checks even when the value still carries a disjoint static kind
%% fact. A union member guard reaches exactly that: `(or f64 str)` tests the `f64` subtag on a value the
%% compiler already knows is a string. Non-variable operands carry no facts and pass through unchanged.
xa_air_h2l_refine_tag5(XOp, St) ->
    case (not (xa_air_v_op_tag(XOp) =:= var)) of
        true -> al_cons(XOp, St);
        false ->
            Rr = xa_air_h2l_emit_fresh("val", "h.refine", [XOp, ['imm-fact', ["tag", 5]]], St),
            al_cons([var, al_car(Rr)], al_cdr(Rr))
    end.

%% Emit a short-circuiting chain of `l.eq` branches checking an object's masked header subtag against one
%% or more valid subtag codes.
xa_air_h2l_emit_subtag_loop(Subv, Subtags, Jblk, Src, St) ->
    St1 = al_car(Subtags),
    Rem = al_cdr(Subtags),
    case (Rem =:= nil orelse Rem =:= []) of
        true ->
            Cr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, Subv], ['imm-i', St1]], St),
            St2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Cr)], Src), al_cdr(Cr)),
            St2;
        false ->
            Cr_1 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, Subv], ['imm-i', St1]], St),
            Brn = xa_air_h2l_fresh_blk(al_cdr(Cr_1)),
            Nblk = al_car(Brn),
            _Th1 = xa_air_h2l_close_blk(
                xa_air_h2l_br_term(al_car(Cr_1), Jblk, [al_car(Cr_1)], Nblk, nil, Src),
                al_cdr(Brn)
            ),
            _Th2 = xa_air_h2l_open_blk(Nblk, nil, nil, _Th1),
            xa_air_h2l_emit_subtag_loop(Subv, Rem, Jblk, Src, _Th2)
    end.

%% Choose the destination `b1` SSA variable name for a multi-block `h.is` join block (reusing `dst-opt`
%% or allocating fresh).
xa_air_h2l_emit_is_join_res(DstOpt, St) ->
    case (DstOpt =:= nil orelse DstOpt =:= []) of
        true -> xa_air_h2l_fresh_val(St);
        false -> al_cons(DstOpt, St)
    end.

%% Lower an `h.is` / `h.check` runtime kind test into AIR-L low-tag, word, or tag-5 header subtag comparisons.
xa_air_h2l_emit_is(Kind, XOp, DstOpt, St) ->
    Spec = xa_air_h2l_kind_spec(Kind),
    Known = xa_air_h2l_op_known_kind(XOp, xa_air_h2l_st_kmap(St), nil, nil),
    Src = xa_air_h2l_st_src(St),
    case ((Spec =:= nil orelse Spec =:= []) orelse
        (not al_truthy(xa_air_h2l_kind_may_be_p(Known, Kind)))) of
        true -> case (DstOpt =:= nil orelse DstOpt =:= []) of
            true -> xa_air_h2l_emit_fresh("b1", "l.eq", [['imm-i', 0], ['imm-i', 1]], St);
            false -> al_cons(DstOpt, xa_air_h2l_emit_dst(DstOpt, "b1", "l.eq", [['imm-i', 0], ['imm-i', 1]], nil, St))
        end;
        false -> case ((al_car(Spec) =:= number) andalso
            ((Known =:= "fix") orelse
                (Known =:= "bigint") orelse
                (Known =:= "f64") orelse
                (Known =:= "number"))) of
            true -> case (DstOpt =:= nil orelse DstOpt =:= []) of
                true -> xa_air_h2l_emit_fresh("b1", "l.eq", [['imm-i', 0], ['imm-i', 0]], St);
                false -> al_cons(DstOpt, xa_air_h2l_emit_dst(DstOpt, "b1", "l.eq", [['imm-i', 0], ['imm-i', 0]], nil, St))
            end;
            false -> Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [XOp], St),
            Wv = al_car(Wr),
            St1 = al_cdr(Wr),
            case (al_car(Spec) =:= word) of
                true -> case (DstOpt =:= nil orelse DstOpt =:= []) of
                    true -> xa_air_h2l_emit_fresh("b1", "l.eq", [[var, Wv], ['imm-i', al_cdr(Spec)]], St1);
                    false -> al_cons(DstOpt, xa_air_h2l_emit_dst(DstOpt, "b1", "l.eq", [[var, Wv], ['imm-i', al_cdr(Spec)]], nil, St1))
                end;
                false -> case (al_car(Spec) =:= tag) of
                    true -> Tr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, Wv], ['imm-i', 7]], St1),
                    Tv = al_car(Tr),
                    St2 = al_cdr(Tr),
                    case (DstOpt =:= nil orelse DstOpt =:= []) of
                        true -> xa_air_h2l_emit_fresh("b1", "l.eq", [[var, Tv], ['imm-i', al_cdr(Spec)]], St2);
                        false -> al_cons(DstOpt, xa_air_h2l_emit_dst(DstOpt, "b1", "l.eq", [[var, Tv], ['imm-i', al_cdr(Spec)]], nil, St2))
                    end;
                    false -> case (al_car(Spec) =:= list) of
                        true -> Nr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, Wv], ['imm-i', 7]], St1),
                        IsNil = al_car(Nr),
                        Brp = xa_air_h2l_fresh_blk(al_cdr(Nr)),
                        Pblk = al_car(Brp),
                        Brj = xa_air_h2l_fresh_blk(al_cdr(Brp)),
                        Jblk = al_car(Brj),
                        St2_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(IsNil, Jblk, [IsNil], Pblk, nil, Src), al_cdr(Brj)),
                        St3 = xa_air_h2l_open_blk(Pblk, nil, nil, St2_1),
                        Tr_1 = xa_air_h2l_emit_fresh("i64", "l.and", [[var, Wv], ['imm-i', 7]], St3),
                        Pr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tr_1)], ['imm-i', 1]], al_cdr(Tr_1)),
                        St4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Pr)], Src), al_cdr(Pr)),
                        Rr = xa_air_h2l_emit_is_join_res(DstOpt, St4),
                        Rv = al_car(Rr),
                        al_cons(Rv, xa_air_h2l_open_blk(Jblk, [[Rv, "b1", nil]], nil, al_cdr(Rr)));
                        false -> case (al_car(Spec) =:= subtags) of
                            true -> Tr_2 = xa_air_h2l_emit_fresh("i64", "l.and", [[var, Wv], ['imm-i', 7]], St1),
                            T5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tr_2)], ['imm-i', 5]], al_cdr(Tr_2)),
                            IsT5 = al_car(T5r),
                            Brh = xa_air_h2l_fresh_blk(al_cdr(T5r)),
                            Hblk = al_car(Brh),
                            Brj_1 = xa_air_h2l_fresh_blk(al_cdr(Brh)),
                            Jblk_1 = al_car(Brj_1),
                            St2_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(IsT5, Hblk, nil, Jblk_1, [IsT5], Src), al_cdr(Brj_1)),
                            St3_1 = xa_air_h2l_open_blk(Hblk, nil, nil, St2_2),
                            Rfr = xa_air_h2l_refine_tag5(XOp, St3_1),
                            Hr = xa_air_h2l_emit_fresh(
                                "i64",
                                "l.load",
                                [['imm-type', "i64"], al_car(Rfr), ['imm-i', -5]],
                                al_cdr(Rfr)
                            ),
                            Sr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Hr)], ['imm-i', 248]], al_cdr(Hr)),
                            St4_1 = xa_air_h2l_emit_subtag_loop(al_car(Sr), al_cdr(Spec), Jblk_1, Src, al_cdr(Sr)),
                            Rr_1 = xa_air_h2l_emit_is_join_res(DstOpt, St4_1),
                            Rv_1 = al_car(Rr_1),
                            al_cons(Rv_1, xa_air_h2l_open_blk(Jblk_1, [[Rv_1, "b1", nil]], nil, al_cdr(Rr_1)));
                            false -> Tr_3 = xa_air_h2l_emit_fresh("i64", "l.and", [[var, Wv], ['imm-i', 7]], St1),
                            Tg = al_car(Tr_3),
                            Fr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, Tg], ['imm-i', 0]], al_cdr(Tr_3)),
                            IsFix = al_car(Fr),
                            Brb = xa_air_h2l_fresh_blk(al_cdr(Fr)),
                            Bblk = al_car(Brb),
                            Br5 = xa_air_h2l_fresh_blk(al_cdr(Brb)),
                            T5blk = al_car(Br5),
                            Brh_1 = xa_air_h2l_fresh_blk(al_cdr(Br5)),
                            Hblk_1 = al_car(Brh_1),
                            Brj_2 = xa_air_h2l_fresh_blk(al_cdr(Brh_1)),
                            Jblk_2 = al_car(Brj_2),
                            St2_3 = xa_air_h2l_close_blk(xa_air_h2l_br_term(IsFix, Jblk_2, [IsFix], Bblk, nil, Src), al_cdr(Brj_2)),
                            St3_2 = xa_air_h2l_open_blk(Bblk, nil, nil, St2_3),
                            Bir = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, Tg], ['imm-i', 6]], St3_2),
                            St4_2 = xa_air_h2l_close_blk(
                                xa_air_h2l_br_term(al_car(Bir), Jblk_2, [al_car(Bir)], T5blk, nil, Src),
                                al_cdr(Bir)
                            ),
                            St5 = xa_air_h2l_open_blk(T5blk, nil, nil, St4_2),
                            T5r_1 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, Tg], ['imm-i', 5]], St5),
                            St6 = xa_air_h2l_close_blk(
                                xa_air_h2l_br_term(al_car(T5r_1), Hblk_1, nil, Jblk_2, [al_car(T5r_1)], Src),
                                al_cdr(T5r_1)
                            ),
                            St7 = xa_air_h2l_open_blk(Hblk_1, nil, nil, St6),
                            Rfr_1 = xa_air_h2l_refine_tag5(XOp, St7),
                            Hr_1 = xa_air_h2l_emit_fresh(
                                "i64",
                                "l.load",
                                [['imm-type', "i64"], al_car(Rfr_1), ['imm-i', -5]],
                                al_cdr(Rfr_1)
                            ),
                            Sr_1 = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Hr_1)], ['imm-i', 248]], al_cdr(Hr_1)),
                            F64r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Sr_1)], ['imm-i', 216]], al_cdr(Sr_1)),
                            St8 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk_2, [al_car(F64r)], Src), al_cdr(F64r)),
                            Rr_2 = xa_air_h2l_emit_is_join_res(DstOpt, St8),
                            Rv_2 = al_car(Rr_2),
                            al_cons(Rv_2, xa_air_h2l_open_blk(Jblk_2, [[Rv_2, "b1", nil]], nil, al_cdr(Rr_2)))
                        end
                    end
                end
            end
        end
    end.

%% Constant fixnum, known-fixnum, and power-of-2 helpers
%% Resolve an SSA operand back to its compile-time 61-bit fixnum immediate `(t . n)` if defined by
%% `h.const`, else nil.
xa_air_h2l_const_fixnum(Opnd, Valtbl, Blocks) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            Ve = xa_air_v_val_entry(xa_air_v_op_arg1(Opnd), Valtbl),
            case (Ve =:= nil orelse Ve =:= []) of
                true -> nil;
                false ->
                    DefSite = al_cdr(al_cdr(al_cdr(Ve))),
                    DefInst = al_cdr(DefSite),
                    Op0 = al_car(al_cdr(DefInst)),
                    case (not (case is_list(Op0) of
                        true -> Op0;
                        false -> al_str(Op0)
                    end =:= "h.const")) of
                        true -> nil;
                        false ->
                            B = al_car(DefSite),
                            I = al_car(DefInst),
                            case ((B >= 0) andalso (B < al_len(Blocks)) andalso (I >= 0)) of
                                true ->
                                    Insts = xa_air_blk_insts(al_at(Blocks, B)),
                                    case (I < al_len(Insts)) of
                                        true ->
                                            Inst = al_at(Insts, I),
                                            Iargs = case (is_tuple(Inst) andalso element(1, Inst) =:= al_vec) of
                                                true -> al_at(Inst, 3);
                                                false -> xa_air_inst_args(Inst)
                                            end,
                                            case ((is_list(Iargs) andalso Iargs =/= []) andalso (xa_air_v_op_tag(al_car(Iargs)) =:= 'imm-i')) of
                                                true ->
                                                    N = xa_air_v_op_arg1(al_car(Iargs)),
                                                    case (is_number(N) andalso (not is_float(N)) andalso al_truthy(xa_air_l_fixnum_fits(N))) of
                                                        true -> al_cons(true, N);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end
    end.

%% Check whether an operand is statically known to hold a tagged fixnum via immediate, `fix` fact chain,
%% or `h.const`.
xa_air_h2l_op_known_fix_p(Opnd, Valtbl, Blocks) ->
    Tg = xa_air_v_op_tag(Opnd),
    case (Tg =:= 'imm-i') of
        true -> xa_air_l_fixnum_fits(xa_air_v_op_arg1(Opnd));
        false -> case (Tg =:= var) of
            true -> Vn = xa_air_v_op_arg1(Opnd),
            case xa_air_v_chain_has_fact_loop(Vn, "fix", Valtbl, Blocks, #{}, 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not al_null(xa_air_h2l_const_fixnum(Opnd, Valtbl, Blocks)))
            end;
            false -> nil
        end
    end.

%% Check whether an SSA operand is directly produced by `h.vec.new` (guaranteeing standard boxed vector
%% layout, subtag 104).
xa_air_h2l_known_vec_new_p(Opnd, Valtbl) ->
    case (xa_air_v_op_tag(Opnd) =:= var) of
        true ->
            begin
                Ve = xa_air_v_val_entry(xa_air_v_op_arg1(Opnd), Valtbl),
                ((not (Ve =:= nil orelse Ve =:= [])) andalso (al_str(al_nth(5, Ve)) =:= "h.vec.new"))
            end;
        false -> nil
    end.

%% Repeatedly divide by 2 to find the exponent `k` (<= 59) of a power-of-two integer, or return -1.
% -spec xa_air_h2l_pow2_exp_loop(any(), integer()) -> integer().
xa_air_h2l_pow2_exp_loop(N, K) ->
    case (K > 59) of
        true -> -1;
        false -> case (N == 1) of
            true -> K;
            false -> case (not (al_mod(N, 2) == 0)) of
                true -> -1;
                false -> xa_air_h2l_pow2_exp_loop(al_div(N, 2), al_wrap((K + 1)))
            end
        end
    end.

%% Return `k >= 1` when `n` is a positive integer power of two (`2^k`), or -1 otherwise.
% -spec xa_air_h2l_pow2_exp(any()) -> integer().
xa_air_h2l_pow2_exp(N) ->
    case ((not is_number(N)) orelse is_float(N) orelse (N =< 1)) of
        true -> -1;
        false -> xa_air_h2l_pow2_exp_loop(N, 0)
    end.

%% Compute `2^k` iteratively for building power-of-two modulo bitmasks.
% -spec xa_air_h2l_pow2_val_loop(integer(), any()) -> any().
xa_air_h2l_pow2_val_loop(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_air_h2l_pow2_val_loop(al_wrap((K - 1)), (Acc * 2))
    end.

%% Extract a tagged fixnum operand's 64-bit bit pattern (folded to `n * 8` when constant, or via `l.val.bits`).
xa_air_h2l_fx_unbox(Opnd, Cnst, St) ->
    case (not (Cnst =:= nil orelse Cnst =:= [])) of
        true -> al_cons(['imm-i', (al_cdr(Cnst) * 8)], St);
        false ->
            R = xa_air_h2l_emit_fresh("i64", "l.val.bits", [Opnd], St),
            al_cons([var, al_car(R)], al_cdr(R))
    end.

%% Emit the minimal low-3-bit tag-zero check covering only operands not statically proven to be fixnums.
xa_air_h2l_fx_tag_cond(WaOp, WbOp, AFix, BFix, St) ->
    case (al_truthy(AFix) andalso al_truthy(BFix)) of
        true -> al_cons(nil, St);
        false -> case al_truthy(AFix) of
            true -> Andr = xa_air_h2l_emit_fresh("i64", "l.and", [WbOp, ['imm-i', 7]], St),
            Okr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Andr)], ['imm-i', 0]], al_cdr(Andr)),
            al_cons(al_car(Okr), al_cdr(Okr));
            false -> case al_truthy(BFix) of
                true -> Andr_1 = xa_air_h2l_emit_fresh("i64", "l.and", [WaOp, ['imm-i', 7]], St),
                Okr_1 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Andr_1)], ['imm-i', 0]], al_cdr(Andr_1)),
                al_cons(al_car(Okr_1), al_cdr(Okr_1));
                false -> Orr = xa_air_h2l_emit_fresh("i64", "l.or", [WaOp, WbOp], St),
                Andr_2 = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Orr)], ['imm-i', 7]], al_cdr(Orr)),
                Okr_2 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Andr_2)], ['imm-i', 0]], al_cdr(Andr_2)),
                al_cons(al_car(Okr_2), al_cdr(Okr_2))
            end
        end
    end.

%% Fixnum guard + op lowering for h.fx.*
%% Unbox two `h.fx.*` operands and emit a branch to an `int` type-trap block if either operand lacks a
%% static fixnum proof.
xa_air_h2l_guard_fx2(AOp, BOp, AFix, BFix, AConst, BConst, St) ->
    Src = xa_air_h2l_st_src(St),
    Ar = xa_air_h2l_fx_unbox(AOp, AConst, St),
    WaOp = al_car(Ar),
    Br = xa_air_h2l_fx_unbox(BOp, BConst, al_cdr(Ar)),
    WbOp = al_car(Br),
    Cr = xa_air_h2l_fx_tag_cond(WaOp, WbOp, AFix, BFix, al_cdr(Br)),
    OkV = al_car(Cr),
    St1 = al_cdr(Cr),
    case (OkV =:= nil orelse OkV =:= []) of
        true -> [WaOp, WbOp, St1];
        false ->
            Bro = xa_air_h2l_fresh_blk(St1),
            Oblk = al_car(Bro),
            Brt = xa_air_h2l_ensure_type_trap_blk("int", Src, al_cdr(Bro)),
            Tblk = al_car(Brt),
            _Th1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(OkV, Oblk, nil, Tblk, nil, Src), al_cdr(Brt)),
            _Th2 = xa_air_h2l_finish_local_trap_blk("int", Tblk, Src, _Th1),
            _Th3 = xa_air_h2l_open_blk(Oblk, nil, nil, _Th2),
            [WaOp, WbOp, _Th3]
    end.

%% Map fixnum arithmetic/bitwise AIR-H opcodes whose tagged-word representations operate directly (`add`,
%% `sub`, `and`, `or`, `xor`) to AIR-L ops.
xa_air_h2l_fx_bin_l_op(Op) ->
    case (Op =:= "h.fx.add") of
        true -> "l.add";
        false -> case (Op =:= "h.fx.sub") of
            true -> "l.sub";
            false -> case (Op =:= "h.fx.and") of
                true -> "l.and";
                false -> case (Op =:= "h.fx.or") of
                    true -> "l.or";
                    false -> case (Op =:= "h.fx.xor") of
                        true -> "l.xor";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Map fixnum comparison AIR-H opcodes (`h.fx.eq`/`lt`/`le`/`gt`/`ge`) to signed AIR-L integer comparisons.
xa_air_h2l_fx_cmp_l_op(Op) ->
    case (Op =:= "h.fx.eq") of
        true -> "l.eq";
        false -> case (Op =:= "h.fx.lt") of
            true -> "l.lt";
            false -> case (Op =:= "h.fx.le") of
                true -> "l.le";
                false -> case (Op =:= "h.fx.gt") of
                    true -> "l.gt";
                    false -> case (Op =:= "h.fx.ge") of
                        true -> "l.ge";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Emit strength-reduced floored division (`sar k` + mask `-8`) or modulo (`and (2^k - 1)*8`) on tagged
%% fixnum words for power-of-two divisors.
xa_air_h2l_emit_pow2_divmod_body(IsDiv, WaOp, K, DstOpt, Attrs, St) ->
    Rr = case al_truthy(IsDiv) of
        true ->
            Sr = xa_air_h2l_emit_fresh("i64", "l.sar", [WaOp, ['imm-i', K]], St),
            xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Sr)], ['imm-i', -8]], al_cdr(Sr));
        false ->
            Mask = ((xa_air_h2l_pow2_val_loop(K, 1) - 1) * 8),
            xa_air_h2l_emit_fresh("i64", "l.and", [WaOp, ['imm-i', Mask]], St)
    end,
    Fattrs = case al_truthy(xa_air_v_has_attr_p(Attrs, "tag0")) of
        true -> Attrs;
        false -> al_cons(["tag0", true], Attrs)
    end,
    case (DstOpt =:= nil orelse DstOpt =:= []) of
        true -> xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", [[var, al_car(Rr)]], Fattrs, al_cdr(Rr));
        false -> xa_air_h2l_emit_dst(DstOpt, "val", "l.fix.word", [[var, al_car(Rr)]], Fattrs, al_cdr(Rr))
    end.

%% Produce -1 when the truncated remainder must be adjusted for a variable divisor, else 0.
%% A fixnum remainder cannot be INT64_MIN: xor/sub can select rem or -rem before testing its sign.
xa_air_h2l_floor_adjust_mask(Rem, BuOp, St) ->
    Sign = xa_air_h2l_emit_fresh("i64", "l.sar", [BuOp, ['imm-i', 63]], St),
    Sop = [var, al_car(Sign)],
    Flip = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, Rem], Sop], al_cdr(Sign)),
    Dir = xa_air_h2l_emit_fresh("i64", "l.sub", [[var, al_car(Flip)], Sop], al_cdr(Flip)),
    xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Dir)], ['imm-i', 63]], al_cdr(Dir)).

%% Branch-free floor fix for a constant divisor d != 0: m = (d > 0 ? rem : -rem) >> 63 is -1 iff rem's sign opposes d
%% (|rem| < |d|, no overflow); the floored result is q + m or rem + (m & d). Returns (i64-var . st).
xa_air_h2l_floor_adjust_const(IsDiv, Q, Rem, D, St) ->
    Tr = case (D > 0) of
        true -> al_cons(Rem, St);
        false -> xa_air_h2l_emit_fresh("i64", "l.sub", [['imm-i', 0], [var, Rem]], St)
    end,
    Mr = xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Tr)], ['imm-i', 63]], al_cdr(Tr)),
    case al_truthy(IsDiv) of
        true -> xa_air_h2l_emit_fresh("i64", "l.add", [[var, Q], [var, al_car(Mr)]], al_cdr(Mr));
        false ->
            Ar = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Mr)], ['imm-i', D]], al_cdr(Mr)),
            xa_air_h2l_emit_fresh("i64", "l.add", [[var, Rem], [var, al_car(Ar)]], al_cdr(Ar))
    end.

%% Lower general fixnum floored division or modulo using signed `l.sdiv`/`l.srem` with branchless
%% sign-mismatch floor adjustment.
xa_air_h2l_emit_floored_divmod_body(IsDiv, WaOp, WbOp, AConst, BConst, DstOpt, Attrs, St) ->
    Aur = case (not (AConst =:= nil orelse AConst =:= [])) of
        true -> al_cons(['imm-i', al_cdr(AConst)], St);
        false ->
            R = xa_air_h2l_emit_fresh("i64", "l.sar", [WaOp, ['imm-i', 3]], St),
            al_cons([var, al_car(R)], al_cdr(R))
    end,
    AuOp = al_car(Aur),
    Bur = case (not (BConst =:= nil orelse BConst =:= [])) of
        true -> al_cons(['imm-i', al_cdr(BConst)], al_cdr(Aur));
        false ->
            R_1 = xa_air_h2l_emit_fresh("i64", "l.sar", [WbOp, ['imm-i', 3]], al_cdr(Aur)),
            al_cons([var, al_car(R_1)], al_cdr(R_1))
    end,
    BuOp = al_car(Bur),
    Qrr = case al_truthy(IsDiv) of
        true ->
            Qr = xa_air_h2l_emit_fresh("i64", "l.sdiv", [AuOp, BuOp], al_cdr(Bur)),
            Qv = al_car(Qr),
            Pr = xa_air_h2l_emit_fresh("i64", "l.mul", [[var, Qv], BuOp], al_cdr(Qr)),
            Rr = xa_air_h2l_emit_fresh("i64", "l.sub", [AuOp, [var, al_car(Pr)]], al_cdr(Pr)),
            [Qv, al_car(Rr), al_cdr(Rr)];
        false ->
            Rr_1 = xa_air_h2l_emit_fresh("i64", "l.srem", [AuOp, BuOp], al_cdr(Bur)),
            [nil, al_car(Rr_1), al_cdr(Rr_1)]
    end,
    Q = al_nth(0, Qrr),
    Rem = al_nth(1, Qrr),
    Selr = case ((not (BConst =:= nil orelse BConst =:= [])) andalso (not (al_cdr(BConst) == 0))) of
        true -> xa_air_h2l_floor_adjust_const(IsDiv, Q, Rem, al_cdr(BConst), al_nth(2, Qrr));
        false ->
            Mr = xa_air_h2l_floor_adjust_mask(Rem, BuOp, al_nth(2, Qrr)),
            Mask = [var, al_car(Mr)],
            case al_truthy(IsDiv) of
                true -> xa_air_h2l_emit_fresh("i64", "l.add", [[var, Q], Mask], al_cdr(Mr));
                false ->
                    Ar = xa_air_h2l_emit_fresh("i64", "l.and", [Mask, BuOp], al_cdr(Mr)),
                    xa_air_h2l_emit_fresh("i64", "l.add", [[var, Rem], [var, al_car(Ar)]], al_cdr(Ar))
            end
    end,
    Shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Selr)], ['imm-i', 3]], al_cdr(Selr)),
    Fattrs = case al_truthy(xa_air_v_has_attr_p(Attrs, "tag0")) of
        true -> Attrs;
        false -> al_cons(["tag0", true], Attrs)
    end,
    case (DstOpt =:= nil orelse DstOpt =:= []) of
        true -> xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", [[var, al_car(Shr)]], Fattrs, al_cdr(Shr));
        false -> xa_air_h2l_emit_dst(DstOpt, "val", "l.fix.word", [[var, al_car(Shr)]], Fattrs, al_cdr(Shr))
    end.

%% Lower `h.fx.div`/`h.fx.mod` with a zero-divisor `div0` trap check (skipped for non-zero constants) and
%% power-of-two fast path.
xa_air_h2l_emit_fx_divmod(IsDiv, WaOp, WbOp, AConst, BConst, Dst, Attrs, St) ->
    Src = xa_air_h2l_st_src(St),
    Nb = case (BConst =:= nil orelse BConst =:= []) of
        true -> nil;
        false -> al_cdr(BConst)
    end,
    P2k = case (Nb =:= nil orelse Nb =:= []) of
        true -> -1;
        false -> xa_air_h2l_pow2_exp(Nb)
    end,
    IsPow2Fast = case (P2k >= 1) of
        true ->
            case IsDiv of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (P2k =< 28) end;
        false -> nil
    end,
    StBody = case ((not (Nb =:= nil orelse Nb =:= [])) andalso (not (Nb == 0))) of
        true -> St;
        false ->
            Nzr = xa_air_h2l_emit_fresh("b1", "l.ne", [WbOp, ['imm-i', 0]], St),
            Brd = xa_air_h2l_fresh_blk(al_cdr(Nzr)),
            Dblk = al_car(Brd),
            Br0 = xa_air_h2l_fresh_blk(al_cdr(Brd)),
            Zblk = al_car(Br0),
            _Th1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Nzr), Dblk, nil, Zblk, nil, Src), al_cdr(Br0)),
            _Th2 = xa_air_h2l_emit_trap_blk(Zblk, "div0", Src, _Th1),
            xa_air_h2l_open_blk(Dblk, nil, nil, _Th2)
    end,
    case al_truthy(IsPow2Fast) of
        true -> xa_air_h2l_emit_pow2_divmod_body(IsDiv, WaOp, P2k, Dst, Attrs, StBody);
        false -> xa_air_h2l_emit_floored_divmod_body(IsDiv, WaOp, WbOp, AConst, BConst, Dst, Attrs, StBody)
    end.

%% Split a positive integer into `(s . q)` with `n = 2^s * q` and `q` odd.
% -spec xa_air_h2l_odd_split(any(), integer()) -> any().
xa_air_h2l_odd_split(N, S) ->
    case (al_mod(N, 2) == 0) of
        true -> xa_air_h2l_odd_split(al_div(N, 2), al_wrap((S + 1)));
        false -> al_cons(S, N)
    end.

%% One Newton step `x * (2 - q*x) mod 2^64` per call (operands kept non-negative), doubling the correct low
%% bits of the inverse of odd `q`; the seed `q` is right to 3 bits, so 5 steps reach 64.
% -spec xa_air_h2l_u64_inv_loop(any(), any(), integer()) -> any().
xa_air_h2l_u64_inv_loop(Q, X, K) ->
    case (K =< 0) of
        true -> X;
        false ->
            W = 18446744073709551616,
            Qx = al_mod((Q * X), W),
            F = al_mod(((W + 2) - Qx), W),
            xa_air_h2l_u64_inv_loop(Q, al_mod((X * F), W), al_wrap((K - 1)))
    end.

%% The inverse of odd `q` modulo 2^64, in signed i64 form for an `imm-i` operand.
xa_air_h2l_u64_inv(Q) ->
    X = xa_air_h2l_u64_inv_loop(Q, Q, 5),
    case (X >= 9223372036854775808) of
        true -> (X - 18446744073709551616);
        false -> X
    end.

%% `(x . d)` when operand `m` (unsubstituted, so it still names the dividend's `h.fx.mod`) is the result of
%% `(h.fx.mod x C)` for a variable dividend `x` (after substitution) and a constant C whose |C| = d has an odd
%% factor of at least 3 (powers of two keep their cheaper mask lowering), else nil.
xa_air_h2l_fxmod_def(MOrig, MOp, Valtbl, Blocks, Subst) ->
    case ((not (xa_air_v_op_tag(MOrig) =:= var)) orelse (not (MOrig =:= MOp))) of
        true -> nil;
        false ->
            Ve = xa_air_v_val_entry(xa_air_v_op_arg1(MOrig), Valtbl),
            case ((Ve =:= nil orelse Ve =:= []) orelse
                (not (al_str(al_nth(5, Ve)) =:= "h.fx.mod")) orelse
                (al_nth(3, Ve) < 0) orelse
                (al_nth(4, Ve) < 0)) of
                true -> nil;
                false ->
                    Iargs = xa_air_inst_args(xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(Blocks, al_nth(3, Ve))), al_nth(4, Ve))),
                    case (not ((is_list(Iargs) andalso Iargs =/= []) andalso al_pairp(al_cdr(Iargs)))) of
                        true -> nil;
                        false ->
                            C = xa_air_h2l_const_fixnum(al_car(al_cdr(Iargs)), Valtbl, Blocks),
                            Cv = case (C =:= nil orelse C =:= []) of
                                true -> 0;
                                false -> al_cdr(C)
                            end,
                            D = case (Cv < 0) of
                                true -> (0 - Cv);
                                false -> Cv
                            end,
                            X = al_car(xa_air_h2l_subst_ops([al_car(Iargs)], Subst)),
                            case ((D > 2) andalso (xa_air_v_op_tag(X) =:= var) andalso (al_cdr(xa_air_h2l_odd_split(D, 0)) > 1)) of
                                true -> al_cons(X, D);
                                false -> nil
                            end
                    end
            end
    end.

%% `(x . d)` when an `h.fx.eq` compares a qualifying `(h.fx.mod x C)` result (xa-air-h2l-fxmod-def) with the
%% constant 0, on either side, else nil.
xa_air_h2l_fx_eq0_mod(OrigArgs, Args, AConst, BConst, Valtbl, Blocks, Subst) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        (is_list(OrigArgs) andalso OrigArgs =/= []) andalso
        al_pairp(al_cdr(OrigArgs)))) of
        true -> nil;
        false -> case ((not (BConst =:= nil orelse BConst =:= [])) andalso
            (al_cdr(BConst) == 0) andalso
            (AConst =:= nil orelse AConst =:= [])) of
            true -> xa_air_h2l_fxmod_def(al_car(OrigArgs), al_car(Args), Valtbl, Blocks, Subst);
            false -> case ((not (AConst =:= nil orelse AConst =:= [])) andalso
                (al_cdr(AConst) == 0) andalso
                (BConst =:= nil orelse BConst =:= [])) of
                true -> xa_air_h2l_fxmod_def(al_car(al_cdr(OrigArgs)), al_car(al_cdr(Args)), Valtbl, Blocks, Subst);
                false -> nil
            end
        end
    end.

%% Lower `(fx= (fxmod x C) 0)` to a multiply divisibility test on the dividend (the `h.fx.mod`, which dominates the
%% compare, already checked x's fixnum tag; its value goes dead when the compare was its only use). With |C| = d =
%% 2^s * q, q odd: x' = x + K*d (K*d = ceil(2^60/d)*d) is a non-negative u64 below 2^62 and d | x iff d | x', and
%% d | x' iff rotr64(x' * q^-1 mod 2^64, s) <=u floor((2^64 - 1) / d).
xa_air_h2l_emit_fx_divisible(X, D, Dst, St) ->
    Sq = xa_air_h2l_odd_split(D, 0),
    S = al_car(Sq),
    Kd = (al_div((1152921504606846975 + D), D) * D),
    Xb = xa_air_h2l_emit_fresh("i64", "l.val.bits", [X], St),
    Xu = xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Xb)], ['imm-i', 3]], al_cdr(Xb)),
    Xp = xa_air_h2l_emit_fresh("i64", "l.add", [[var, al_car(Xu)], ['imm-i', Kd]], al_cdr(Xu)),
    Pr = xa_air_h2l_emit_fresh(
        "i64",
        "l.mul",
        [[var, al_car(Xp)], ['imm-i', xa_air_h2l_u64_inv(al_cdr(Sq))]],
        al_cdr(Xp)
    ),
    Rr = case (S =:= 0) of
        true -> Pr;
        false ->
            Lo = xa_air_h2l_emit_fresh("i64", "l.shr", [[var, al_car(Pr)], ['imm-i', S]], al_cdr(Pr)),
            Hi = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Pr)], ['imm-i', al_wrap((64 - S))]], al_cdr(Lo)),
            xa_air_h2l_emit_fresh("i64", "l.or", [[var, al_car(Lo)], [var, al_car(Hi)]], al_cdr(Hi))
    end,
    xa_air_h2l_emit_dst(
        Dst,
        "b1",
        "l.ule",
        [[var, al_car(Rr)], ['imm-i', al_div(18446744073709551615, D)]],
        nil,
        al_cdr(Rr)
    ).

%% Lower any `h.fx.*` arithmetic, bitwise, shift, comparison, or divmod instruction into guarded AIR-L
%% integer operations. A product of two variables untags the operand without a visible tag witness
%% (xa-air-h2l-mul-untag-b-p), so its tagged factor is the checked or by-construction one.
xa_air_h2l_emit_fx(Op, AOp, BOp, Dst, Attrs, AFix, BFix, AConst, BConst, St) ->
    Gr = xa_air_h2l_guard_fx2(AOp, BOp, AFix, BFix, AConst, BConst, St),
    WaOp = al_nth(0, Gr),
    WbOp = al_nth(1, Gr),
    St1 = al_nth(2, Gr),
    Binop = xa_air_h2l_fx_bin_l_op(Op),
    Cmpop = xa_air_h2l_fx_cmp_l_op(Op),
    T0Attrs = case al_truthy(xa_air_v_has_attr_p(Attrs, "tag0")) of
        true -> Attrs;
        false -> al_cons(["tag0", true], Attrs)
    end,
    case (not (Binop =:= nil orelse Binop =:= [])) of
        true -> Rr = xa_air_h2l_emit_fresh("i64", Binop, [WaOp, WbOp], St1),
        xa_air_h2l_emit_dst(Dst, "val", "l.fix.word", [[var, al_car(Rr)]], T0Attrs, al_cdr(Rr));
        false -> case (not (Cmpop =:= nil orelse Cmpop =:= [])) of
            true -> xa_air_h2l_emit_dst(Dst, "b1", Cmpop, [WaOp, WbOp], Attrs, St1);
            false -> case (Op =:= "h.fx.mul") of
                true -> Rr_1 = case ((not (AConst =:= nil orelse AConst =:= [])) andalso
                    al_truthy(xa_air_h2l_mul_untag_p(WbOp, al_cdr(AConst), BFix))) of
                    true -> Sr = xa_air_h2l_emit_fresh("i64", "l.sar", [WbOp, ['imm-i', 3]], St1),
                    xa_air_h2l_emit_fresh(
                        "i64",
                        "l.mul",
                        [['imm-i', (al_cdr(AConst) * 8)], [var, al_car(Sr)]],
                        al_cdr(Sr)
                    );
                    false -> case (not (AConst =:= nil orelse AConst =:= [])) of
                        true -> xa_air_h2l_emit_fresh("i64", "l.mul", [['imm-i', al_cdr(AConst)], WbOp], St1);
                        false -> case ((not (BConst =:= nil orelse BConst =:= [])) andalso
                            al_truthy(xa_air_h2l_mul_untag_p(WaOp, al_cdr(BConst), AFix))) of
                            true -> Sr_1 = xa_air_h2l_emit_fresh("i64", "l.sar", [WaOp, ['imm-i', 3]], St1),
                            xa_air_h2l_emit_fresh(
                                "i64",
                                "l.mul",
                                [[var, al_car(Sr_1)], ['imm-i', (al_cdr(BConst) * 8)]],
                                al_cdr(Sr_1)
                            );
                            false -> case (not (BConst =:= nil orelse BConst =:= [])) of
                                true -> xa_air_h2l_emit_fresh("i64", "l.mul", [WaOp, ['imm-i', al_cdr(BConst)]], St1);
                                false -> Sw = xa_air_h2l_mul_untag_b_p(AOp, BOp, AFix, BFix, St1),
                                Ur = xa_air_h2l_emit_fresh(
                                    "i64",
                                    "l.sar",
                                    [
                                        case al_truthy(Sw) of
                                            true -> WbOp;
                                            false -> WaOp
                                        end,
                                        ['imm-i', 3]
                                    ],
                                    St1
                                ),
                                xa_air_h2l_emit_fresh(
                                    "i64",
                                    "l.mul",
                                    [
                                        [var, al_car(Ur)],
                                        case al_truthy(Sw) of
                                            true -> WaOp;
                                            false -> WbOp
                                        end
                                    ],
                                    al_cdr(Ur)
                                )
                            end
                        end
                    end
                end,
                xa_air_h2l_emit_dst(Dst, "val", "l.fix.word", [[var, al_car(Rr_1)]], T0Attrs, al_cdr(Rr_1));
                false -> case (Op =:= "h.fx.shl") of
                    true -> Sr_2 = case (not (BConst =:= nil orelse BConst =:= [])) of
                        true -> al_cons(['imm-i', al_cdr(BConst)], St1);
                        false ->
                            R = xa_air_h2l_emit_fresh("i64", "l.sar", [WbOp, ['imm-i', 3]], St1),
                            al_cons([var, al_car(R)], al_cdr(R))
                    end,
                    Rr_2 = xa_air_h2l_emit_fresh("i64", "l.shl", [WaOp, al_car(Sr_2)], al_cdr(Sr_2)),
                    xa_air_h2l_emit_dst(Dst, "val", "l.fix.word", [[var, al_car(Rr_2)]], T0Attrs, al_cdr(Rr_2));
                    false -> case (Op =:= "h.fx.shr") of
                        true -> Aur = case (not (AConst =:= nil orelse AConst =:= [])) of
                            true -> al_cons(['imm-i', al_cdr(AConst)], St1);
                            false ->
                                R_1 = xa_air_h2l_emit_fresh("i64", "l.sar", [WaOp, ['imm-i', 3]], St1),
                                al_cons([var, al_car(R_1)], al_cdr(R_1))
                        end,
                        Sr_3 = case (not (BConst =:= nil orelse BConst =:= [])) of
                            true -> al_cons(['imm-i', al_cdr(BConst)], al_cdr(Aur));
                            false ->
                                R_2 = xa_air_h2l_emit_fresh("i64", "l.sar", [WbOp, ['imm-i', 3]], al_cdr(Aur)),
                                al_cons([var, al_car(R_2)], al_cdr(R_2))
                        end,
                        Rur = xa_air_h2l_emit_fresh("i64", "l.sar", [al_car(Aur), al_car(Sr_3)], al_cdr(Sr_3)),
                        Rr_3 = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Rur)], ['imm-i', 3]], al_cdr(Rur)),
                        xa_air_h2l_emit_dst(Dst, "val", "l.fix.word", [[var, al_car(Rr_3)]], T0Attrs, al_cdr(Rr_3));
                        false -> xa_air_h2l_emit_fx_divmod((Op =:= "h.fx.div"), WaOp, WbOp, AConst, BConst, Dst, Attrs, St1)
                    end
                end
            end
        end
    end.

%% Generic arithmetic (h.add / h.sub / h.mul) and comparisons (h.lt / h.le / h.gt / h.ge / h.num.eq)
%% Map generic `h.add`/`h.sub`/`h.mul` to `(overflow-l-op runtime-fallback is-mul)` descriptors.
xa_air_h2l_gen_arith_info(Op) ->
    case (Op =:= "h.add") of
        true -> ["l.add.ovf", "rt_add2", nil];
        false -> case (Op =:= "h.sub") of
            true -> ["l.sub.ovf", "rt_sub2", nil];
            false -> case (Op =:= "h.mul") of
                true -> ["l.mul.ovf", "rt_mul2", true];
                false -> nil
            end
        end
    end.

%% Like xa-air-h2l-gen-arith-info, but a later step of a direct n-ary fold (`(attr vfold t)`) falls back to the
%% rt_*2_fold routine, which raises the f64-fold diagnostic when the accumulator is f64 and the operand is not.
xa_air_h2l_gen_arith_info_attrs(Op, Attrs) ->
    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "vfold"))) of
        true -> xa_air_h2l_gen_arith_info(Op);
        false -> case (Op =:= "h.add") of
            true -> ["l.add.ovf", "rt_add2_fold", nil];
            false -> case (Op =:= "h.sub") of
                true -> ["l.sub.ovf", "rt_sub2_fold", nil];
                false -> case (Op =:= "h.mul") of
                    true -> ["l.mul.ovf", "rt_mul2_fold", true];
                    false -> nil
                end
            end
        end
    end.

%% Map generic numeric comparisons (`h.lt`/`le`/`gt`/`ge`/`h.num.eq`) to `(l-cmp-op runtime-fallback)` descriptors.
xa_air_h2l_gen_cmp_info(Op) ->
    case (Op =:= "h.lt") of
        true -> ["l.lt", "rt_b_lt"];
        false -> case (Op =:= "h.le") of
            true -> ["l.le", "rt_b_le"];
            false -> case (Op =:= "h.gt") of
                true -> ["l.gt", "rt_b_gt"];
                false -> case (Op =:= "h.ge") of
                    true -> ["l.ge", "rt_b_ge"];
                    false -> case (Op =:= "h.num.eq") of
                        true -> ["l.eq", "rt_b_num_eq"];
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when a generic `h.mul` fast path by fixnum constant `c` must untag its variable operand `w-op` first. The
%% tagged word times the untagged `c` is tag-correct only for a proven fixnum, and a fact-trusted operand (`trusted`:
%% no tag check was emitted, as for a typed call result or a closed-world `def-` parameter) carries no proof that
%% alien-ir-verify can see, so its product would be raw (R1) whenever it stays live across a GC call.
xa_air_h2l_mul_untag_p(WOp, C, Trusted) ->
    case al_truthy(Trusted) of
        true ->
            ((al_car(WOp) =:= var) andalso (not (al_mod(C, 8) == 0)));
        false -> nil
    end.

%% Emit the fixnum fast-path overflow-checked arithmetic op (`l.add/sub/mul.ovf`) branching to the slow
%% path on signed overflow. A constant multiplier against a fact-trusted operand (xa-air-h2l-mul-untag-p) multiplies
%% `(w >> 3)` by the tagged constant `8c` like the variable-multiplier path: the same product and overflow flag for
%% every fixnum `w`, with the low 3 bits zero whatever `w` holds, so the result is a fixnum word by construction.
xa_air_h2l_emit_gen_arith_body(OvfOp, IsMul, WaOp, WbOp, AConst, BConst, Trusted, Oblk, Sblk, Src, St) ->
    Lr = case (not al_truthy(IsMul)) of
        true -> [WaOp, WbOp, St];
        false -> case ((not (AConst =:= nil orelse AConst =:= [])) andalso
            al_truthy(xa_air_h2l_mul_untag_p(WbOp, al_cdr(AConst), Trusted))) of
            true -> Sr = xa_air_h2l_emit_fresh("i64", "l.sar", [WbOp, ['imm-i', 3]], St),
            [['imm-i', (al_cdr(AConst) * 8)], [var, al_car(Sr)], al_cdr(Sr)];
            false -> case (not (AConst =:= nil orelse AConst =:= [])) of
                true -> [['imm-i', al_cdr(AConst)], WbOp, St];
                false -> case ((not (BConst =:= nil orelse BConst =:= [])) andalso
                    al_truthy(xa_air_h2l_mul_untag_p(WaOp, al_cdr(BConst), Trusted))) of
                    true -> Sr_1 = xa_air_h2l_emit_fresh("i64", "l.sar", [WaOp, ['imm-i', 3]], St),
                    [[var, al_car(Sr_1)], ['imm-i', (al_cdr(BConst) * 8)], al_cdr(Sr_1)];
                    false -> case (not (BConst =:= nil orelse BConst =:= [])) of
                        true -> [WaOp, ['imm-i', al_cdr(BConst)], St];
                        false -> Sr_2 = xa_air_h2l_emit_fresh("i64", "l.sar", [WaOp, ['imm-i', 3]], St),
                        [[var, al_car(Sr_2)], WbOp, al_cdr(Sr_2)]
                    end
                end
            end
        end
    end,
    Lhs = al_nth(0, Lr),
    Rhs = al_nth(1, Lr),
    St1 = al_nth(2, Lr),
    Rwr = xa_air_h2l_fresh_val(St1),
    Rw = al_car(Rwr),
    Ovfr = xa_air_h2l_fresh_val(al_cdr(Rwr)),
    Ovf = al_car(Ovfr),
    _Th1 = xa_air_h2l_emit([[Rw, "i64"], [Ovf, "b1"]], OvfOp, [Lhs, Rhs], nil, al_cdr(Ovfr)),
    _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(Ovf, Sblk, nil, Oblk, nil, Src), _Th1),
    al_cons(Rw, _Th2).

%% Lower generic `h.add`/`h.sub`/`h.mul` into an inline fixnum fast path with overflow check and cold
%% runtime fallback (`rt_add2`/`sub2`/`mul2`). A product of two variables passes its operands swapped when only the
%% first has a visible tag witness (xa-air-h2l-mul-untag-b-p), so the body untags the other one.
xa_air_h2l_emit_gen_arith(Info, AOp, BOp, Dst, AFix, BFix, AConst, BConst, St) ->
    OvfOp = al_nth(0, Info),
    RtLbl = al_nth(1, Info),
    IsMul = al_nth(2, Info),
    Src = xa_air_h2l_st_src(St),
    Ar = xa_air_h2l_fx_unbox(AOp, AConst, St),
    WaOp = al_car(Ar),
    Br = xa_air_h2l_fx_unbox(BOp, BConst, al_cdr(Ar)),
    WbOp = al_car(Br),
    Cr = xa_air_h2l_fx_tag_cond(WaOp, WbOp, AFix, BFix, al_cdr(Br)),
    OkV = al_car(Cr),
    St1 = al_cdr(Cr),
    Bro = xa_air_h2l_fresh_blk(St1),
    Oblk = al_car(Bro),
    Brs = xa_air_h2l_fresh_blk(al_cdr(Bro)),
    Sblk = al_car(Brs),
    Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
    Jblk = al_car(Brj),
    St2 = case (OkV =:= nil orelse OkV =:= []) of
        true -> al_cdr(Brj);
        false ->
            Brf = xa_air_h2l_fresh_blk(al_cdr(Brj)),
            Fblk = al_car(Brf),
            S0 = xa_air_h2l_close_blk(xa_air_h2l_br_term(OkV, Fblk, nil, Sblk, nil, Src), al_cdr(Brf)),
            xa_air_h2l_open_blk(Fblk, nil, nil, S0)
    end,
    Sw = case al_truthy(IsMul) of
        true ->
            case (AConst =:= nil orelse AConst =:= []) of
                true ->
                    case (BConst =:= nil orelse BConst =:= []) of
                        true ->
                            xa_air_h2l_mul_untag_b_p(AOp, BOp, AFix, BFix, St2);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Bdr = xa_air_h2l_emit_gen_arith_body(
        OvfOp,
        IsMul,
        case al_truthy(Sw) of
            true -> WbOp;
            false -> WaOp
        end,
        case al_truthy(Sw) of
            true -> WaOp;
            false -> WbOp
        end,
        AConst,
        BConst,
        (OkV =:= nil orelse OkV =:= []),
        Oblk,
        Sblk,
        Src,
        St2
    ),
    Rw = al_car(Bdr),
    St5 = al_cdr(Bdr),
    St6 = xa_air_h2l_open_blk(Oblk, nil, nil, St5),
    Fvr = xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", [[var, Rw]], [["tag0", true]], St6),
    St7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Fvr)], Src), al_cdr(Fvr)),
    St8 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St7),
    Svr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', RtLbl], AOp, BOp], St8),
    St9 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Svr)], Src), al_cdr(Svr)),
    xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St9).

%% Lower generic numeric comparisons into an inline fixnum comparison fast path with cold runtime
%% fallback for bignums/f64.
xa_air_h2l_emit_gen_cmp(Info, AOp, BOp, Dst, AFix, BFix, AConst, BConst, St) ->
    Lcmp = al_nth(0, Info),
    RtLbl = al_nth(1, Info),
    Src = xa_air_h2l_st_src(St),
    Ar = xa_air_h2l_fx_unbox(AOp, AConst, St),
    WaOp = al_car(Ar),
    Br = xa_air_h2l_fx_unbox(BOp, BConst, al_cdr(Ar)),
    WbOp = al_car(Br),
    Cr = xa_air_h2l_fx_tag_cond(WaOp, WbOp, AFix, BFix, al_cdr(Br)),
    OkV = al_car(Cr),
    St1 = al_cdr(Cr),
    case (OkV =:= nil orelse OkV =:= []) of
        true -> xa_air_h2l_emit_dst(Dst, "b1", Lcmp, [WaOp, WbOp], nil, St1);
        false ->
            Brf = xa_air_h2l_fresh_blk(St1),
            Fblk = al_car(Brf),
            Brs = xa_air_h2l_fresh_blk(al_cdr(Brf)),
            Sblk = al_car(Brs),
            Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
            Jblk = al_car(Brj),
            St2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(OkV, Fblk, nil, Sblk, nil, Src), al_cdr(Brj)),
            St3 = xa_air_h2l_open_blk(Fblk, nil, nil, St2),
            Fcr = xa_air_h2l_emit_fresh("b1", Lcmp, [WaOp, WbOp], St3),
            St4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Fcr)], Src), al_cdr(Fcr)),
            St5 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St4),
            Srr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', RtLbl], AOp, BOp], St5),
            Swr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_car(Srr)]], al_cdr(Srr)),
            Scr = xa_air_h2l_emit_fresh("b1", "l.ne", [[var, al_car(Swr)], ['imm-i', 7]], al_cdr(Swr)),
            St6 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Scr)], Src), al_cdr(Scr)),
            xa_air_h2l_open_blk(Jblk, [[Dst, "b1", nil]], nil, St6)
    end.

%% Emit the chained fast-path guards (fixnum tags, non-zero divisor, and `INT_MIN / -1` overflow) routing
%% edge cases to the runtime fallback.
xa_air_h2l_emit_gen_divmod_guards(WaOp, WbOp, AFix, BFix, AConst, Nb, NeedTag, NeedNz, NeedOvf, Fblk, Sblk, Src, St) ->
    St1 = case (not al_truthy(NeedTag)) of
        true -> St;
        false ->
            Cr = xa_air_h2l_fx_tag_cond(WaOp, WbOp, AFix, BFix, St),
            OkV = al_car(Cr),
            case (al_truthy(NeedNz) orelse al_truthy(NeedOvf)) of
                true ->
                    Br = xa_air_h2l_fresh_blk(al_cdr(Cr)),
                    Nxblk = al_car(Br),
                    S0 = xa_air_h2l_close_blk(xa_air_h2l_br_term(OkV, Nxblk, nil, Sblk, nil, Src), al_cdr(Br)),
                    xa_air_h2l_open_blk(Nxblk, nil, nil, S0);
                false -> xa_air_h2l_close_blk(xa_air_h2l_br_term(OkV, Fblk, nil, Sblk, nil, Src), al_cdr(Cr))
            end
    end,
    St2 = case (not al_truthy(NeedNz)) of
        true -> St1;
        false ->
            Nzr = xa_air_h2l_emit_fresh("b1", "l.ne", [WbOp, ['imm-i', 0]], St1),
            case al_truthy(NeedOvf) of
                true ->
                    Br_1 = xa_air_h2l_fresh_blk(al_cdr(Nzr)),
                    Ovblk = al_car(Br_1),
                    S0_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Nzr), Ovblk, nil, Sblk, nil, Src), al_cdr(Br_1)),
                    xa_air_h2l_open_blk(Ovblk, nil, nil, S0_1);
                false -> xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Nzr), Fblk, nil, Sblk, nil, Src), al_cdr(Nzr))
            end
    end,
    case (not al_truthy(NeedOvf)) of
        true -> St2;
        false -> case ((not (Nb =:= nil orelse Nb =:= [])) andalso (Nb == -1)) of
            true -> Nminr = xa_air_h2l_emit_fresh("b1", "l.ne", [WaOp, ['imm-i', -9223372036854775808]], St2),
            xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Nminr), Fblk, nil, Sblk, nil, Src), al_cdr(Nminr));
            false -> Ism1r = xa_air_h2l_emit_fresh("b1", "l.eq", [WbOp, ['imm-i', -8]], St2),
            Brm = xa_air_h2l_fresh_blk(al_cdr(Ism1r)),
            M1blk = al_car(Brm),
            S0_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ism1r), M1blk, nil, Fblk, nil, Src), al_cdr(Brm)),
            S1 = xa_air_h2l_open_blk(M1blk, nil, ["cold"], S0_2),
            Nminr_1 = xa_air_h2l_emit_fresh("b1", "l.ne", [WaOp, ['imm-i', -9223372036854775808]], S1),
            xa_air_h2l_close_blk(
                xa_air_h2l_br_term(al_car(Nminr_1), Fblk, nil, Sblk, nil, Src),
                al_cdr(Nminr_1)
            )
        end
    end.

%% Lower generic `h.div`/`h.mod` using power-of-two or floored fixnum fast paths with cold
%% `rt_div2`/`rt_mod2` fallback for bignums, zero, or overflow.
xa_air_h2l_emit_gen_divmod(IsDiv, AOp, BOp, Dst, AFix, BFix, AConst, BConst, St) ->
    Src = xa_air_h2l_st_src(St),
    RtLbl = case al_truthy(IsDiv) of
        true -> "rt_div2";
        false -> "rt_mod2"
    end,
    Nb = case (BConst =:= nil orelse BConst =:= []) of
        true -> nil;
        false -> al_cdr(BConst)
    end,
    P2k = case (Nb =:= nil orelse Nb =:= []) of
        true -> -1;
        false -> xa_air_h2l_pow2_exp(Nb)
    end,
    IsPow2Fast = case (P2k >= 1) of
        true ->
            case IsDiv of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (P2k =< 28) end;
        false -> nil
    end,
    case ((not (Nb =:= nil orelse Nb =:= [])) andalso (Nb == 0)) of
        true -> xa_air_h2l_emit_dst(Dst, "val", "call.rt", [['imm-sym', RtLbl], AOp, BOp], nil, St);
        false -> case al_truthy(IsPow2Fast) of
            true -> Ar = xa_air_h2l_fx_unbox(AOp, AConst, St),
            WaOp = al_car(Ar),
            St1 = al_cdr(Ar),
            case al_truthy(AFix) of
                true -> xa_air_h2l_emit_pow2_divmod_body(IsDiv, WaOp, P2k, Dst, nil, St1);
                false ->
                    Andr = xa_air_h2l_emit_fresh("i64", "l.and", [WaOp, ['imm-i', 7]], St1),
                    Fxr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Andr)], ['imm-i', 0]], al_cdr(Andr)),
                    Brf = xa_air_h2l_fresh_blk(al_cdr(Fxr)),
                    Fblk = al_car(Brf),
                    Brs = xa_air_h2l_fresh_blk(al_cdr(Brf)),
                    Sblk = al_car(Brs),
                    Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
                    Jblk = al_car(Brj),
                    St2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Fxr), Fblk, nil, Sblk, nil, Src), al_cdr(Brj)),
                    St3 = xa_air_h2l_open_blk(Fblk, nil, nil, St2),
                    Rr = xa_air_h2l_emit_pow2_divmod_body(IsDiv, WaOp, P2k, nil, nil, St3),
                    St4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Rr)], Src), al_cdr(Rr)),
                    St5 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St4),
                    Svr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', RtLbl], AOp, BOp], St5),
                    St6 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Svr)], Src), al_cdr(Svr)),
                    xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St6)
            end;
            false -> Ar_1 = xa_air_h2l_fx_unbox(AOp, AConst, St),
            WaOp_1 = al_car(Ar_1),
            Br = xa_air_h2l_fx_unbox(BOp, BConst, al_cdr(Ar_1)),
            WbOp = al_car(Br),
            St1_1 = al_cdr(Br),
            NeedTag = (not (al_truthy(AFix) andalso al_truthy(BFix))),
            NeedNz = (Nb =:= nil orelse Nb =:= []),
            NeedOvf = (((Nb =:= nil orelse Nb =:= []) orelse (Nb == -1)) andalso
                ((AConst =:= nil orelse AConst =:= []) orelse (al_cdr(AConst) == -1152921504606846976))),
            case ((not al_truthy(NeedTag)) andalso (not al_truthy(NeedNz)) andalso (not al_truthy(NeedOvf))) of
                true -> xa_air_h2l_emit_floored_divmod_body(IsDiv, WaOp_1, WbOp, AConst, BConst, Dst, nil, St1_1);
                false ->
                    Brf_1 = xa_air_h2l_fresh_blk(St1_1),
                    Fblk_1 = al_car(Brf_1),
                    Brs_1 = xa_air_h2l_fresh_blk(al_cdr(Brf_1)),
                    Sblk_1 = al_car(Brs_1),
                    Brj_1 = xa_air_h2l_fresh_blk(al_cdr(Brs_1)),
                    Jblk_1 = al_car(Brj_1),
                    St2_1 = xa_air_h2l_emit_gen_divmod_guards(
                        WaOp_1,
                        WbOp,
                        AFix,
                        BFix,
                        AConst,
                        Nb,
                        NeedTag,
                        NeedNz,
                        NeedOvf,
                        Fblk_1,
                        Sblk_1,
                        Src,
                        al_cdr(Brj_1)
                    ),
                    St3_1 = xa_air_h2l_open_blk(Fblk_1, nil, nil, St2_1),
                    Rr_1 = xa_air_h2l_emit_floored_divmod_body(IsDiv, WaOp_1, WbOp, AConst, BConst, nil, nil, St3_1),
                    St4_1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk_1, [al_car(Rr_1)], Src), al_cdr(Rr_1)),
                    St5_1 = xa_air_h2l_open_blk(Sblk_1, nil, ["cold"], St4_1),
                    Svr_1 = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', RtLbl], AOp, BOp], St5_1),
                    St6_1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk_1, [al_car(Svr_1)], Src), al_cdr(Svr_1)),
                    xa_air_h2l_open_blk(Jblk_1, [[Dst, "val", nil]], nil, St6_1)
            end
        end
    end.

%% True when terminator `tm` is a B3 cold-sink terminator (`trap`, `unreachable`, or audited `tailcall.rt`).
xa_air_h2l_b3_sink_term_p(Tm) ->
    Top = al_str(xa_air_term_op(Tm)),
    Targs = xa_air_term_args(Tm),
    case ((Top =:= "trap") orelse (Top =:= "unreachable")) of
        true -> true;
        false -> case ((Top =:= "tailcall.rt") andalso
            (is_list(Targs) andalso Targs =/= []) andalso
            (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
            true -> xa_air_dual_b3_sink_p(al_str(xa_air_v_op_arg1(al_car(Targs))));
            false -> nil
        end
    end.

%% Emit AIR-L `call.rt rt_f64_box` immediately before each audited B3 sink operand whose var is mapped in `f64map`.
xa_air_h2l_b3_box_args_l(Args, F64map, St, Pre, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [Pre, lists:reverse(Acc), St];
        false ->
            Op = al_car(Args),
            case ((xa_air_v_op_tag(Op) =:= var) andalso maps:is_key(xa_air_v_op_arg1(Op), F64map)) of
                true ->
                    Rawv = maps:get(xa_air_v_op_arg1(Op), F64map, nil),
                    Fr = xa_air_h2l_fresh_val(St),
                    Bnm = al_car(Fr),
                    Bins = xa_air_mk_inst([[Bnm, "val"]], "call.rt", [['imm-sym', "rt_f64_box"], [var, Rawv]], nil, nil, nil),
                    xa_air_h2l_b3_box_args_l(
                        al_cdr(Args),
                        F64map,
                        al_cdr(Fr),
                        al_cons(Bins, Pre),
                        al_cons([var, Bnm], Acc)
                    );
                false -> xa_air_h2l_b3_box_args_l(al_cdr(Args), F64map, St, Pre, al_cons(Op, Acc))
            end
    end.

%% Rewrite an AIR-L instruction list `insts` in a cold B3 sink block, placing `rt_f64_box` directly before audited sinks.
xa_air_h2l_b3_rw_insts_l(Insts, F64map, St, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            Ins = al_car(Insts),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            IsSink = case (Op =:= "call.rt") of
                true ->
                    case (is_list(Args) andalso Args =/= []) of
                        true ->
                            case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                                true ->
                                    xa_air_dual_b3_sink_p(al_str(xa_air_v_op_arg1(al_car(Args))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(IsSink)) of
                true -> xa_air_h2l_b3_rw_insts_l(al_cdr(Insts), F64map, St, al_cons(Ins, Acc));
                false ->
                    Br = xa_air_h2l_b3_box_args_l(al_cdr(Args), F64map, St, nil, nil),
                    Nins = xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        xa_air_inst_op(Ins),
                        al_cons(al_car(Args), al_nth(1, Br)),
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    Acc1 = case al_null(al_nth(0, Br)) of
                        true -> Acc;
                        false -> xa_append_fast(al_nth(0, Br), Acc)
                    end,
                    xa_air_h2l_b3_rw_insts_l(al_cdr(Insts), F64map, al_nth(2, Br), al_cons(Nins, Acc1))
            end
    end.

%% Materialize AIR-L `rt_f64_box` directly before audited B3 sink instructions/terminators in a cold block.
xa_air_h2l_b3_box_at_sink_l(Insts, Tm, F64map, St) ->
    Ir = xa_air_h2l_b3_rw_insts_l(Insts, F64map, St, nil),
    Top = al_str(xa_air_term_op(Tm)),
    Targs = xa_air_term_args(Tm),
    IsTsink = case case (Top =:= "tailcall.rt") of
        true ->
            case (is_list(Targs) andalso Targs =/= []) of
                true ->
                    case (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym') of
                        true ->
                            xa_air_dual_b3_sink_p(al_str(xa_air_v_op_arg1(al_car(Targs))));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Top =:= "trap") andalso (is_list(Targs) andalso Targs =/= []) andalso al_pairp(al_cdr(Targs)))
    end,
    case (not al_truthy(IsTsink)) of
        true -> [al_car(Ir), Tm, al_cdr(Ir)];
        false ->
            Br = xa_air_h2l_b3_box_args_l(al_cdr(Targs), F64map, al_cdr(Ir), nil, nil),
            Ntm = xa_air_mk_term(
                xa_air_term_op(Tm),
                al_cons(al_car(Targs), al_nth(1, Br)),
                xa_air_term_src(Tm),
                xa_air_term_attrs(Tm)
            ),
            Ninsts = case al_null(al_nth(0, Br)) of
                true -> al_car(Ir);
                false -> xa_append_fast(al_car(Ir), lists:reverse(al_nth(0, Br)))
            end,
            [Ninsts, Ntm, al_nth(2, Br)]
    end.

%% True when block `blk` is a cold block ending in `trap`, `unreachable`, or a `tailcall.rt` to an audited B3 sink.
xa_air_h2l_b3_sink_blk_p(Blk) ->
    case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold")) of
        true ->
            xa_air_h2l_b3_sink_term_p(xa_air_blk_term(Blk));
        false -> nil
    end.

%% Emit `h.f64.box` immediately before each audited B3 sink operand in `args` whose var is in `f64-set`.
xa_air_h2l_b3_box_args(Args, F64Set, Uid, Pre, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [Pre, lists:reverse(Acc), Uid];
        false ->
            Op = al_car(Args),
            case ((xa_air_v_op_tag(Op) =:= var) andalso maps:is_key(xa_air_v_op_arg1(Op), F64Set)) of
                true ->
                    Bnm = ("__b3_box_" ++ al_str(Uid)),
                    Bins = xa_air_mk_inst([[Bnm, "val"]], "h.f64.box", [Op], nil, nil, nil),
                    xa_air_h2l_b3_box_args(
                        al_cdr(Args),
                        F64Set,
                        al_wrap((Uid + 1)),
                        al_cons(Bins, Pre),
                        al_cons([var, Bnm], Acc)
                    );
                false -> xa_air_h2l_b3_box_args(al_cdr(Args), F64Set, Uid, Pre, al_cons(Op, Acc))
            end
    end.

%% Rewrite instructions of cold sink block `insts` to materialize `h.f64.box` directly before audited `call.rt` sinks.
xa_air_h2l_b3_rw_insts(Insts, I, N, F64Set, Uid, Acc) ->
    case (I >= N) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Uid);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            IsSink = case (Op =:= "call.rt") of
                true ->
                    case (is_list(Args) andalso Args =/= []) of
                        true ->
                            case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                                true ->
                                    xa_air_dual_b3_sink_p(al_str(xa_air_v_op_arg1(al_car(Args))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(IsSink)) of
                true -> xa_air_h2l_b3_rw_insts(Insts, al_wrap((I + 1)), N, F64Set, Uid, al_cons(Ins, Acc));
                false ->
                    Br = xa_air_h2l_b3_box_args(al_cdr(Args), F64Set, Uid, nil, nil),
                    Nins = xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        xa_air_inst_op(Ins),
                        al_cons(al_car(Args), al_nth(1, Br)),
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    Acc1 = case al_null(al_nth(0, Br)) of
                        true -> Acc;
                        false -> xa_append_fast(al_nth(0, Br), Acc)
                    end,
                    xa_air_h2l_b3_rw_insts(Insts, al_wrap((I + 1)), N, F64Set, al_nth(2, Br), al_cons(Nins, Acc1))
            end
    end.

%% Materialize `h.f64.box` immediately before each audited B3 sink use in cold block `blk` (never lifted to block entry).
xa_air_h2l_b3_box_at_sink(Blk, F64Set) ->
    case (not al_truthy(xa_air_h2l_b3_sink_blk_p(Blk))) of
        true -> Blk;
        false ->
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_h2l_b3_rw_insts(Insts, 0, al_len(Insts), F64Set, 0, nil),
            Tm = xa_air_blk_term(Blk),
            Top = al_str(xa_air_term_op(Tm)),
            Targs = xa_air_term_args(Tm),
            IsTsink = case (Top =:= "tailcall.rt") of
                true ->
                    case (is_list(Targs) andalso Targs =/= []) of
                        true ->
                            case (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym') of
                                true ->
                                    xa_air_dual_b3_sink_p(al_str(xa_air_v_op_arg1(al_car(Targs))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(IsTsink)) of
                true ->
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_car(Ir),
                        Tm,
                        xa_air_blk_attrs(Blk)
                    );
                false ->
                    Br = xa_air_h2l_b3_box_args(al_cdr(Targs), F64Set, al_cdr(Ir), nil, nil),
                    Ntm = xa_air_mk_term(
                        xa_air_term_op(Tm),
                        al_cons(al_car(Targs), al_nth(1, Br)),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    ),
                    Ninsts = case al_null(al_nth(0, Br)) of
                        true -> al_car(Ir);
                        false ->
                            xa_air_list_to_vec(
                                xa_append_fast(
                                    xa_air_w13b_vec_to_list(al_car(Ir), 0, al_len(al_car(Ir)), nil),
                                    lists:reverse(al_nth(0, Br))
                                )
                            )
                    end,
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        Ninsts,
                        Ntm,
                        xa_air_blk_attrs(Blk)
                    )
            end
    end.

%% True when `l.load` instruction `d` reads root `r` at an immediate offset.
xa_air_wproof_load_of_p(Fi, D, R) ->
    As = xa_air_inst_args(D),
    ((al_str(xa_air_inst_op(D)) =:= "l.load") andalso
        (xa_list_len(As) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
        (xa_air_h2l_vs_root(al_nth(1, As), al_at(Fi, 3)) =:= R)).

%% Atoms on root `r` that dominating guard success edges establish at the site before instruction `i` of block `b`:
%% walking `b`'s dominator chain, every block entered only through the true edge of a guard whose witness origins
%% reach the site kill-free.
xa_air_wproof_guard_atoms(Fi, Lvl, R, C, B, I, Steps, Acc) ->
    case ((not is_number(C)) orelse (C < 0) orelse (Steps =< 0)) of
        true -> Acc;
        false ->
            Ps = maps:get(C, al_at(Fi, 5), nil),
            P = case ((is_list(Ps) andalso Ps =/= []) andalso al_null(al_cdr(Ps))) of
                true -> al_car(Ps);
                false -> -1
            end,
            Term = case (P < 0) of
                true -> nil;
                false -> xa_air_blk_term(al_at(al_at(Fi, 1), P))
            end,
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            Tr = case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "br")) of
                true -> xa_air_wproof_edge_truth(Targs, xa_air_blk_name(al_at(al_at(Fi, 1), C)));
                false -> nil
            end,
            As = case (Tr =:= true) of
                true -> xa_air_wproof_cond_atoms(Fi, al_nth(0, Targs), R, true);
                false -> nil
            end,
            Ok = case (is_list(As) andalso As =/= []) of
                true ->
                    xa_air_wproof_ops_kf_p(Fi, Lvl, [al_nth(0, Targs)], B, I);
                false -> nil
            end,
            D = maps:get(C, al_at(Fi, 7), nil),
            xa_air_wproof_guard_atoms(
                Fi,
                Lvl,
                R,
                case ((C =:= 0) orelse (D =:= nil orelse D =:= []) orelse (D == C)) of
                    true -> -1;
                    false -> D
                end,
                B,
                I,
                al_wrap((Steps - 1)),
                case al_truthy(Ok) of
                    true -> xa_air_wproof_atoms_union(Acc, As);
                    false -> Acc
                end
            )
    end.

%% Facts `acc` plus, for each argument root of `roots` (position `j` on), its raw `shape` atom set: the W1 atoms of a
%% constructor that reaches the site kill-free and the W2 guard atoms, kept when they name a struct symbol.
xa_air_wproof_shape_raw(Fi, Roots, Lvl, B, I, J, Acc) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> Acc;
        false ->
            R = al_car(Roots),
            Oa = case is_list(R) of
                true -> xa_air_wproof_obj_atoms(Fi, R);
                false -> nil
            end,
            W1 = case ((is_list(Oa) andalso Oa =/= []) andalso
                al_truthy(xa_air_wproof_ops_kf_p(Fi, Lvl, [[var, R]], B, I))) of
                true -> Oa;
                false -> nil
            end,
            As = case is_list(R) of
                true -> xa_air_wproof_guard_atoms(Fi, Lvl, R, B, B, I, 64, W1);
                false -> nil
            end,
            xa_air_wproof_shape_raw(
                Fi,
                al_cdr(Roots),
                Lvl,
                B,
                I,
                al_wrap((J + 1)),
                case is_list(xa_air_wproof_atom_tail(As, "w:")) of
                    true -> al_cons([J | ["shape" | al_cons("*", As)]], Acc);
                    false -> Acc
                end
            )
    end.

%% `shape` facts of `needs` (`(J . ("shape" S ATOM ...))`) whose atoms one `shape` fact of `have` at the same position
%% contains, consed onto `acc`.
xa_air_wproof_shape_up(Needs, Have, Acc) ->
    case (Needs =:= nil orelse Needs =:= []) of
        true -> Acc;
        false -> case (al_truthy(xa_air_wproof_shape_p(al_cdr(al_car(Needs)))) andalso
            al_truthy(xa_air_wproof_has_atoms_p(al_car(Needs), Have))) of
            true -> xa_air_wproof_shape_up(al_cdr(Needs), Have, al_cons(al_car(Needs), Acc));
            false -> xa_air_wproof_shape_up(al_cdr(Needs), Have, Acc)
        end
    end.

%% True when a `shape` fact of `have` at the position of `nd` contains every atom of `nd`.
xa_air_wproof_has_atoms_p(Nd, Have) ->
    case (Have =:= nil orelse Have =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Have)) andalso
            (al_car(al_car(Have)) =:= al_car(Nd)) andalso
            al_truthy(xa_air_wproof_shape_p(al_cdr(al_car(Have)))) andalso
            al_truthy(xa_air_wproof_atoms_sub_p(al_cdr(al_cdr(al_cdr(Nd))), al_cdr(al_cdr(al_cdr(al_car(Have))))))) of
            true -> true;
            false -> xa_air_wproof_has_atoms_p(Nd, al_cdr(Have))
        end
    end.

%% True when AIR-H function `fn` loads a struct symbol constant (`h.const (sym __struct_...)`), the only functions
%% whose guards can need a `shape` fact.
xa_air_wproof_struct_fn_p(Fn) ->
    xa_air_wproof_struct_blks_p(xa_air_fn_blocks(Fn), 0).

%% Scan of blocks `b..` for xa-air-wproof-struct-fn-p.
xa_air_wproof_struct_blks_p(Blocks, B) ->
    case (B >= al_len(Blocks)) of
        true -> nil;
        false -> case al_truthy(xa_air_wproof_struct_insts_p(xa_air_blk_insts(al_at(Blocks, B)), 0)) of
            true -> true;
            false -> xa_air_wproof_struct_blks_p(Blocks, al_wrap((B + 1)))
        end
    end.

%% Scan of instructions `i..` for a struct symbol constant.
xa_air_wproof_struct_insts_p(Insts, I) ->
    case (I >= al_len(Insts)) of
        true -> nil;
        false -> case al_truthy(begin
            X = al_at(Insts, I),
            A = al_car(xa_air_inst_args(X)),
            case (al_str(xa_air_inst_op(X)) =:= "h.const") of
                true ->
                    case (xa_air_v_op_tag(A) =:= 'imm-sym') of
                        true ->
                            string_eq_at(al_str(xa_air_v_op_arg1(A)), 0, "__struct_");
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_air_wproof_struct_insts_p(Insts, al_wrap((I + 1)))
        end
    end.

%% Map from each function of `fns` whose struct guards test a parameter to its `shape` needs.
xa_air_wproof_needs_map(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Ns = case al_truthy(xa_air_wproof_struct_fn_p(al_car(Fns))) of
                true -> xa_air_wproof_shape_needs(al_car(Fns));
                false -> nil
            end,
            xa_air_wproof_needs_map(
                al_cdr(Fns),
                case (Ns =:= nil orelse Ns =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, xa_air_fn_name(al_car(Fns)), Ns)
                end
            )
    end.

%% `shape` facts `(J . ("shape" S ATOM ...))` the struct guards of AIR-H function `fn` test on its parameters: per
%% parameter, the atoms of every guard branch the entry reaches kill-free, when they include a struct symbol word.
xa_air_wproof_shape_needs(Fn) ->
    xa_air_wproof_needs_ps(xa_air_wproof_h_info(Fn), xa_air_fn_params(Fn), 0, nil).

%% Needs of the parameters `ps` (position `j` on).
xa_air_wproof_needs_ps(Fi, Ps, J, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            As = xa_air_wproof_tested_atoms(Fi, xa_air_v_param_name(al_car(Ps)), 0, al_len(al_at(Fi, 1)), nil),
            Sy = xa_air_wproof_atom_sym(As),
            xa_air_wproof_needs_ps(
                Fi,
                al_cdr(Ps),
                al_wrap((J + 1)),
                case (Sy =:= nil orelse Sy =:= []) of
                    true -> Acc;
                    false -> al_cons([J | ["shape" | al_cons(Sy, As)]], Acc)
                end
            )
    end.

%% Struct symbol of the first `w:O:s:S` atom of `as` that names a `__struct_` symbol, else nil.
xa_air_wproof_atom_sym(As) ->
    case (As =:= nil orelse As =:= []) of
        true -> nil;
        false -> case (al_truthy(string_eq_at(al_car(As), 0, "w:")) andalso
            (string_find(al_car(As), ":s:__struct_", 0) >= 0)) of
            true -> al_sub(al_car(As), al_wrap((string_find(al_car(As), ":s:", 0) + 3)), al_len(al_car(As)));
            false -> xa_air_wproof_atom_sym(al_cdr(As))
        end
    end.

%% Atoms on root `r` of the `br` guards of blocks `c..nb-1` that the entry reaches kill-free.
xa_air_wproof_tested_atoms(Fi, R, C, Nb, Acc) ->
    case (C >= Nb) of
        true -> Acc;
        false ->
            Term = xa_air_blk_term(al_at(al_at(Fi, 1), C)),
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            As = case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "br")) of
                true -> xa_air_wproof_cond_atoms(Fi, al_nth(0, Targs), R, nil);
                false -> nil
            end,
            xa_air_wproof_tested_atoms(
                Fi,
                R,
                al_wrap((C + 1)),
                Nb,
                case ((is_list(As) andalso As =/= []) andalso al_truthy(xa_air_wproof_kf_p(Fi, #{}, 0, -1, C, -1))) of
                    true -> xa_air_wproof_atoms_union(Acc, As);
                    false -> Acc
                end
            )
    end.

%% Shared guard elision (C3), also called by hook B for `__air_lam_<name>_f64`: in an AIR-H `(wproof-body twin ...)`
%% twin, every struct guard whose atoms a kill-free certified `shape` entry fact of the tested parameter contains is
%% folded to its success edge; any other function and a scanned (certificate-free) definition come back unchanged.
xa_air_l_worker_drop_guards(Fn) ->
    Efs = case ((is_list(Fn) andalso Fn =/= []) andalso (al_car(Fn) =:= 'air-fn')) of
        true -> xa_air_wproof_shape_efs(xa_air_wproof_twin_facts(Fn), nil);
        false -> nil
    end,
    case (Efs =:= nil orelse Efs =:= []) of
        true -> Fn;
        false ->
            Fi = xa_air_wproof_h_info(Fn),
            R = xa_air_wproof_fold_blks(Fi, xa_air_fn_params(Fn), Efs, 0, nil, nil),
            case al_null(al_cdr(R)) of
                true -> Fn;
                false ->
                    xa_air_mk_fn(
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
                    )
            end
    end.

%% `shape` facts of the entry list `efs`.
xa_air_wproof_shape_efs(Efs, Acc) ->
    case (Efs =:= nil orelse Efs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Efs)) andalso al_truthy(xa_air_wproof_shape_p(al_cdr(al_car(Efs))))) of
            true -> xa_air_wproof_shape_efs(al_cdr(Efs), al_cons(al_car(Efs), Acc));
            false -> xa_air_wproof_shape_efs(al_cdr(Efs), Acc)
        end
    end.

%% `(blocks . changed)` of blocks `b..` with the certified guard branches folded.
xa_air_wproof_fold_blks(Fi, Ps, Efs, B, Acc, Ch) ->
    case (B >= al_len(al_at(Fi, 1))) of
        true -> al_cons(lists:reverse(Acc), Ch);
        false ->
            Blk = al_at(al_at(Fi, 1), B),
            Term = xa_air_blk_term(Blk),
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            Fold = case (not (Term =:= nil orelse Term =:= [])) of
                true ->
                    case (al_str(xa_air_term_op(Term)) =:= "br") of
                        true ->
                            case (xa_list_len(Targs) =:= 3) of
                                true ->
                                    case al_truthy(xa_air_wproof_fold_p(Fi, Ps, Efs, al_nth(0, Targs))) of
                                        true ->
                                            xa_air_wproof_kf_p(Fi, #{}, 0, -1, B, -1);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_wproof_fold_blks(
                Fi,
                Ps,
                Efs,
                al_wrap((B + 1)),
                al_cons(case al_truthy(Fold) of
                    true ->
                        xa_air_mk_blk(
                            xa_air_blk_id(Blk),
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            xa_air_wproof_drop_is(xa_air_blk_insts(Blk), al_nth(0, Targs), al_at(Fi, 1)),
                            xa_air_mk_term("jump", [al_nth(1, Targs)], xa_air_term_src(Term), xa_air_term_attrs(Term)),
                            xa_air_blk_attrs(Blk)
                        );
                    false -> Blk
                end, Acc),
                case Ch of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Fold end
            )
    end.

%% Instructions `insts` without the `h.is` that defines the folded condition `c-op` when nothing else of `blocks` uses
%% it (H2L lowers an `h.is` value to branches that the AIR-L cleanup would otherwise keep alive).
xa_air_wproof_drop_is(Insts, COp, Blocks) ->
    C = case (xa_air_v_op_tag(COp) =:= var) of
        true -> xa_air_v_op_arg1(COp);
        false -> nil
    end,
    K = case (C =:= nil orelse C =:= []) of
        true -> -1;
        false -> xa_air_wproof_dst_idx(Insts, 0, C)
    end,
    case ((K < 0) orelse
        (not (al_str(xa_air_inst_op(al_at(Insts, K))) =:= "h.is")) orelse
        (xa_air_wproof_var_uses(Blocks, 0, C, 0) > 1)) of
        true -> Insts;
        false -> xa_air_list_to_vec(xa_air_wproof_vec_drop(Insts, K, 0, nil))
    end.

%% Elements of `v` from `i` without index `k`, as a list.
xa_air_wproof_vec_drop(V, K, I, Acc) ->
    case (I >= al_len(V)) of
        true -> lists:reverse(Acc);
        false -> case (I =:= K) of
            true -> xa_air_wproof_vec_drop(V, K, al_wrap((I + 1)), Acc);
            false -> xa_air_wproof_vec_drop(V, K, al_wrap((I + 1)), al_cons(al_at(V, I), Acc))
        end
    end.

%% Number of operand occurrences of variable `c` in the instructions and terminators of blocks `b..` (from `n`).
xa_air_wproof_var_uses(Blocks, B, C, N) ->
    case (B >= al_len(Blocks)) of
        true -> N;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Ts = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            xa_air_wproof_var_uses(
                Blocks,
                al_wrap((B + 1)),
                C,
                xa_air_wproof_tree_uses(
                    [Ts, xa_air_wproof_triples_insts(xa_air_blk_insts(Blk), 0, nil)],
                    C,
                    100000,
                    N
                )
            )
    end.

%% Occurrences of the operand `(var c)` in the tree worklist `stk` (at most `k` nodes), added to `n`.
xa_air_wproof_tree_uses(Stk, C, K, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (K =< 0)) of
        true -> N;
        false -> case (al_pairp(al_car(Stk)) andalso
            (al_car(al_car(Stk)) =:= var) andalso
            al_pairp(al_cdr(al_car(Stk))) andalso
            (al_nth(1, al_car(Stk)) =:= C)) of
            true -> xa_air_wproof_tree_uses(al_cdr(Stk), C, al_wrap((K - 1)), al_wrap((N + 1)));
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_air_wproof_tree_uses(
                    [al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))],
                    C,
                    al_wrap((K - 1)),
                    N
                );
                false -> xa_air_wproof_tree_uses(al_cdr(Stk), C, al_wrap((K - 1)), N)
            end
        end
    end.

%% True when condition `c-op` tests atoms of one entry parameter that its `shape` fact of `efs` contains.
xa_air_wproof_fold_p(Fi, Ps, Efs, COp) ->
    case (Efs =:= nil orelse Efs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            J = al_car(al_car(Efs)),
            As = case (J < xa_list_len(Ps)) of
                true -> xa_air_wproof_cond_atoms(Fi, COp, xa_air_v_param_name(al_nth(J, Ps)), nil);
                false -> nil
            end,
            case (is_list(As) andalso As =/= []) of
                true ->
                    xa_air_wproof_atoms_sub_p(As, al_cdr(al_cdr(al_cdr(al_car(Efs)))));
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_air_wproof_fold_p(Fi, Ps, al_cdr(Efs), COp)
        end
    end.

%% True when the AST worklist `stk` holds both a length read (`len`, `vec-len`, `*-vec-len`) and a W1/W2 source
%% (`=`, `*-vec-make`), the shape of every site the certifier can accept.
xa_air_wproof_ast_scan(Stk, L, W, Steps) ->
    case (al_truthy(L) andalso al_truthy(W)) of
        true -> true;
        false -> case ((Stk =:= nil orelse Stk =:= []) orelse (Steps =< 0)) of
            true -> nil;
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_air_wproof_ast_scan(
                    [al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))],
                    L,
                    W,
                    al_wrap((Steps - 1))
                );
                false -> case (is_atom(al_car(Stk)) andalso (not al_null(al_car(Stk)))) of
                    true -> S = al_str(al_car(Stk)),
                    xa_air_wproof_ast_scan(
                        al_cdr(Stk),
                        case L of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (S =:= "len") of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case (S =:= "vec-len") of
                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                            _ ->
                                                xa_air_wproof_ends_p(S, "-vec-len")
                                        end
                                end
                        end,
                        case W of
                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                            _ ->
                                case (S =:= "=") of
                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                    _ ->
                                        xa_air_wproof_ends_p(S, "-vec-make")
                                end
                        end,
                        al_wrap((Steps - 1))
                    );
                    false -> xa_air_wproof_ast_scan(al_cdr(Stk), L, W, al_wrap((Steps - 1)))
                end
            end
        end
    end.

%% True when the AST worklist `stk` calls a struct constructor (a `make-*` symbol), the W1 source of a `shape` fact.
xa_air_wproof_ast_mk_p(Stk, Steps) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (Steps =< 0)) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> xa_air_wproof_ast_mk_p(
                [al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))],
                al_wrap((Steps - 1))
            );
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                al_truthy(string_eq_at(al_str(al_car(Stk)), 0, "make-"))) of
                true -> true;
                false -> xa_air_wproof_ast_mk_p(al_cdr(Stk), al_wrap((Steps - 1)))
            end
        end
    end.

%% True when string `s` ends with `sfx`.
xa_air_wproof_ends_p(S, Sfx) ->
    case (al_len(S) >= al_len(Sfx)) of
        true ->
            string_eq_at(S, al_wrap((al_len(S) - al_len(Sfx))), Sfx);
        false -> nil
    end.

%% True when some definition named in `names` has a body the scan accepts, or calls a struct constructor (`make-*`,
%% a `shape` W1 source).
xa_air_wproof_ast_defs_p(Names, Funs) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false ->
            H = xa_sb_get(al_car(Names), Funs),
            case ((is_list(H) andalso H =/= []) andalso
                al_pairp(al_cdr(H)) andalso
                (al_truthy(xa_air_wproof_ast_scan([al_nth(3, al_cdr(H))], nil, nil, 200000)) orelse
                    al_truthy(xa_air_wproof_ast_mk_p([al_nth(3, al_cdr(H))], 200000)))) of
                true -> true;
                false -> xa_air_wproof_ast_defs_p(al_cdr(Names), Funs)
            end
    end.

%% Sound over-approximation of "may carry W13-C proposals" that keeps certificate-blind chunk-local workers off: an
%% `-O2` module (twins are `loop-opt` kernels only) with an inter-procedural `bcetbl`, or a definition that both reads
%% a length and compares or constructs one. A false answer can only lose the optimization, never fold a guard.
xa_air_wproof_module_proposals_p(Cmod) ->
    case al_truthy(xa_cmod_o2_p(Cmod)) of
        true ->
            case (not al_null(xa_lintbl_bce(xa_cmod_lintbl(Cmod)))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_wproof_ast_defs_p(xa_cmod_xcmfunord(Cmod), xa_cmod_xcmfuns(Cmod))
            end;
        false -> nil
    end.

%% In-place `!map` predecessor accumulator matching `xa-air-v-add-preds` semantics with zero HAMT node copies.
% !unique: PredsM: !map, -> !map
% -spec xa_air_opt_add_preds_u(integer(), any(), map()) -> map().
xa_air_opt_add_preds_u(B, Succs, PredsM) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> PredsM;
        false ->
            S = al_car(Succs),
            xa_air_opt_add_preds_u(B, al_cdr(Succs), al_put(PredsM, S, al_cons(B, maps:get(S, PredsM, nil))))
    end.

%% In-place `!map` incoming-edge accumulator matching `xa-air-v-add-in-edges` semantics with zero HAMT node copies.
% !unique: InEdgesM: !map, -> !map
% -spec xa_air_opt_add_in_edges_u(integer(), any(), map()) -> map().
xa_air_opt_add_in_edges_u(B, Edges, InEdgesM) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> InEdgesM;
        false ->
            E = al_car(Edges),
            S = al_car(E),
            xa_air_opt_add_in_edges_u(
                B,
                al_cdr(Edges),
                al_put(InEdgesM, S, al_cons(al_cons(B, al_cdr(E)), maps:get(S, InEdgesM, nil)))
            )
    end.

%% True when any candidate in `cand-map` has >= 2 return values (the only case `xa-air-opt-h-inline-post-slot-facts`
%% queries `fn-fix-m`).
% -spec xa_air_opt_h_mv_cands_p(any(), any()) -> boolean().
xa_air_opt_h_mv_cands_p(Ks, CandMap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Fn = maps:get(al_car(Ks), CandMap, nil),
            ((not (Fn =:= nil orelse Fn =:= [])) andalso al_pairp(al_cdr(xa_air_fn_rets(Fn))))
        end) of
            true -> true;
            false -> xa_air_opt_h_mv_cands_p(al_cdr(Ks), CandMap)
        end
    end.

%% Filters `funcs` to multi-return functions (`nrets >= 2`); tailcalls match return arity so 1-return functions never
%% affect multi-return slot fixpoint results.
xa_air_opt_h_filter_mv_fns(Funcs, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Funcs),
            xa_air_opt_h_filter_mv_fns(
                al_cdr(Funcs),
                case al_pairp(al_cdr(xa_air_fn_rets(Fn))) of
                    true -> al_cons(Fn, Acc);
                    false -> Acc
                end
            )
    end.

%% Populates dense predecessor vector `pv` from `preds-m` over `0..nb-1`.
% local
% !unique: Pv: !vec, -> !vec
% -spec xa_air_opt_idom_pv_loop(any(), integer(), integer(), list()) -> list().
xa_air_opt_idom_pv_loop(PredsM, B, Nb, Pv) ->
    case (B >= Nb) of
        true -> Pv;
        false -> xa_air_opt_idom_pv_loop(PredsM, al_wrap((B + 1)), Nb, vec_set(Pv, B, maps:get(B, PredsM, nil)))
    end.

%% Single-function `!i64-vec` CHK dominator pass (state-machine arms keep `idv` uniquely owned without borrows).
%% Modes: `0` intersect, `1` merge remaining preds, `2` find first processed pred, `3` next RPO block (single-pred fast path).
% local
% !unique: Idv: !i64-vec, -> !i64-vec
% -spec xa_air_opt_idom_d_step(integer(), any(), list(), integer(), integer(), any(), integer(), integer(), integer(), list(integer()), list(integer())) -> list(integer()).
xa_air_opt_idom_d_step(Mode, Rpo, Pv, Nb, B, Ps, Cur, F1, F2, Idv, Rnv) ->
    case (Mode =:= 0) of
        true -> case (F1 =:= F2) of
            true -> xa_air_opt_idom_d_step(1, Rpo, Pv, Nb, B, Ps, F1, 0, 0, Idv, Rnv);
            false -> case (al_at(Rnv, F1) > al_at(Rnv, F2)) of
                true -> xa_air_opt_idom_d_step(0, Rpo, Pv, Nb, B, Ps, Cur, al_at(Idv, F1), F2, Idv, Rnv);
                false -> xa_air_opt_idom_d_step(0, Rpo, Pv, Nb, B, Ps, Cur, F1, al_at(Idv, F2), Idv, Rnv)
            end
        end;
        false -> case (Mode =:= 1) of
            true -> case (Ps =:= nil orelse Ps =:= []) of
                true ->
                    case (al_at(Idv, B) =:= Cur) of
                        true -> xa_air_opt_idom_d_step(3, Rpo, Pv, Nb, 0, nil, 0, 0, 0, Idv, Rnv);
                        false ->
                            xa_air_opt_idom_d_step(
                                3,
                                Rpo,
                                Pv,
                                Nb,
                                0,
                                nil,
                                0,
                                0,
                                0,
                                i64_vec_set(i64_vec_set(Idv, B, Cur), Nb, 1),
                                Rnv
                            )
                    end;
                false ->
                    P = al_car(Ps),
                    case (al_at(Idv, P) < 0) of
                        true -> xa_air_opt_idom_d_step(1, Rpo, Pv, Nb, B, al_cdr(Ps), Cur, 0, 0, Idv, Rnv);
                        false -> xa_air_opt_idom_d_step(0, Rpo, Pv, Nb, B, al_cdr(Ps), Cur, P, Cur, Idv, Rnv)
                    end
            end;
            false -> case (Mode =:= 2) of
                true -> case (Ps =:= nil orelse Ps =:= []) of
                    true -> xa_air_opt_idom_d_step(3, Rpo, Pv, Nb, 0, nil, 0, 0, 0, Idv, Rnv);
                    false -> case (al_at(Idv, al_car(Ps)) >= 0) of
                        true -> xa_air_opt_idom_d_step(1, Rpo, Pv, Nb, B, al_cdr(Ps), al_car(Ps), 0, 0, Idv, Rnv);
                        false -> xa_air_opt_idom_d_step(2, Rpo, Pv, Nb, B, al_cdr(Ps), 0, 0, 0, Idv, Rnv)
                    end
                end;
                false -> case (Rpo =:= nil orelse Rpo =:= []) of
                    true -> Idv;
                    false -> Nb0 = al_car(Rpo),
                    Ps0 = case (Nb0 =:= 0) of
                        true -> nil;
                        false -> al_at(Pv, Nb0)
                    end,
                    case (Ps0 =:= nil orelse Ps0 =:= []) of
                        true -> xa_air_opt_idom_d_step(3, al_cdr(Rpo), Pv, Nb, 0, nil, 0, 0, 0, Idv, Rnv);
                        false -> case al_null(al_cdr(Ps0)) of
                            true -> P0 = al_car(Ps0),
                            case ((al_at(Idv, P0) < 0) orelse (al_at(Idv, Nb0) =:= P0)) of
                                true -> xa_air_opt_idom_d_step(3, al_cdr(Rpo), Pv, Nb, 0, nil, 0, 0, 0, Idv, Rnv);
                                false ->
                                    xa_air_opt_idom_d_step(
                                        3,
                                        al_cdr(Rpo),
                                        Pv,
                                        Nb,
                                        0,
                                        nil,
                                        0,
                                        0,
                                        0,
                                        i64_vec_set(i64_vec_set(Idv, Nb0, P0), Nb, 1),
                                        Rnv
                                    )
                            end;
                            false -> xa_air_opt_idom_d_step(2, al_cdr(Rpo), Pv, Nb, Nb0, Ps0, 0, 0, 0, Idv, Rnv)
                        end
                    end
                end
            end
        end
    end.

%% Converges dense CHK dominators in place over `idv[0..nb)` (slot `nb` is the per-sweep changed flag).
% local
% !unique: Idv: !i64-vec, -> !i64-vec
% -spec xa_air_opt_idom_d_fix(any(), list(), integer(), list(integer()), list(integer())) -> list(integer()).
xa_air_opt_idom_d_fix(Rpo, Pv, Nb, Idv, Rnv) ->
    V1 = xa_air_opt_idom_d_step(3, Rpo, Pv, Nb, 0, nil, 0, 0, 0, i64_vec_set(Idv, Nb, 0), Rnv),
    case (al_at(V1, Nb) =:= 0) of
        true -> V1;
        false -> xa_air_opt_idom_d_fix(Rpo, Pv, Nb, V1, Rnv)
    end.

%% Materializes converged dense `idv` into a `!map` (`b -> idom(b)`) once at the end of dominator computation.
% local
% !unique: M: !map, -> !map
% -spec xa_air_opt_idom_d_tomap(any(), any(), map()) -> map().
xa_air_opt_idom_d_tomap(Rpo, Idv, M) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> M;
        false ->
            B = al_car(Rpo),
            D = al_at(Idv, B),
            xa_air_opt_idom_d_tomap(
                al_cdr(Rpo),
                Idv,
                case (D >= 0) of
                    true -> al_put(M, B, D);
                    false -> M
                end
            )
    end.

%% Computes the exact Cooper-Harvey-Kennedy immediate-dominator map using dense `!i64-vec` tables for `nb <= dense-cap`.
% !unique: -> !map
% -spec xa_air_opt_idom_dense(any(), any(), integer(), any()) -> map().
xa_air_opt_idom_dense(Rpo, PredsM, Nb, Rnv) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> #{};
        false -> case (al_null(al_cdr(Rpo)) andalso (al_car(Rpo) =:= 0)) of
            true -> al_put(#{}, 0, 0);
            false -> Pv = xa_air_opt_idom_pv_loop(PredsM, 0, Nb, xa_air_mk_vec_fill(Nb, nil)),
            Idv = xa_air_opt_idom_d_fix(
                Rpo,
                Pv,
                Nb,
                i64_vec_set(al_vec(lists:duplicate(al_wrap((Nb + 1)), -1)), 0, 0),
                Rnv
            ),
            xa_air_opt_idom_d_tomap(Rpo, Idv, #{})
        end
    end.

%% True when every successor in `ss` has strictly greater RPO rank than `ru`.
% local
% -spec xa_air_wproof_dag_succs_p(any(), integer(), list(integer())) -> boolean().
xa_air_wproof_dag_succs_p(Ss, Ru, Rnv) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case (al_at(Rnv, al_car(Ss)) =< Ru) of
            true -> nil;
            false -> xa_air_wproof_dag_succs_p(al_cdr(Ss), Ru, Rnv)
        end
    end.

%% True when the reachable subgraph of `sm` is a DAG under RPO rank vector `rnv`.
% -spec xa_air_wproof_dag_p(list(), list(integer()), integer(), integer()) -> boolean().
xa_air_wproof_dag_p(Sm, Rnv, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Ru = al_at(Rnv, B),
            case ((Ru >= 0) andalso (not al_truthy(xa_air_wproof_dag_succs_p(al_at(Sm, B), Ru, Rnv)))) of
                true -> nil;
                false -> xa_air_wproof_dag_p(Sm, Rnv, al_wrap((B + 1)), Nb)
            end
    end.

%% Analysis record of an AIR-H function with optional RPO and dominators plus slot 11 DAG RPO rank vector.
xa_air_wproof_h_info_opts(Fn, NeedRpo, NeedIdom) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Valtbl = xa_air_fn_valtbl(Fn),
    Subst = xa_air_wproof_subst_of(Fn),
    Lenof = xa_air_wproof_scan_lenof_blks(Blocks, 0, Nb, Valtbl, Subst, #{}),
    Blkidx = xa_air_fn_blkidx(Fn),
    case (Nb > xa_air_opt_dense_cap()) of
        true ->
            Cr = xa_air_opt_blks_cfg_rpo(Blocks, Blkidx),
            Preds = al_nth(2, al_nth(0, Cr)),
            al_vec([
                Fn,
                Blocks,
                Valtbl,
                Subst,
                Lenof,
                Preds,
                al_nth(1, Cr),
                al_nth(3, Cr),
                -1,
                #{},
                xa_air_wproof_succs_v(Preds, 0, Nb, xa_air_mk_vec_fill(Nb, nil)),
                nil
            ]);
        false ->
            HasHnd = xa_air_opt_has_handler_p(Blocks, 0, Nb),
            Sp = xa_air_opt_pri_loop(Blocks, al_wrap((Nb - 1)), Blkidx, HasHnd, nil, #{}),
            Preds_1 = al_cdr(Sp),
            Sm = al_car(Sp),
            Rpo = xa_air_opt_rpo_dense(Blocks, Blkidx, HasHnd, Sm),
            Rnv = xa_air_opt_rpo_rank(Rpo, Nb),
            Idom = case al_truthy(NeedIdom) of
                true -> xa_air_opt_idom_dense(Rpo, Preds_1, Nb, Rnv);
                false -> nil
            end,
            DagRnv = case al_truthy(xa_air_wproof_dag_p(Sm, Rnv, 0, Nb)) of
                true -> Rnv;
                false -> nil
            end,
            al_vec([
                Fn,
                Blocks,
                Valtbl,
                Subst,
                Lenof,
                Preds_1,
                case al_truthy(NeedRpo) of
                    true -> Rpo;
                    false -> nil
                end,
                Idom,
                -1,
                #{},
                Sm,
                DagRnv
            ])
    end.

%% Collect `!map` of function names that load a `__struct_*` constant.
% !unique: Acc: !map, -> !map
% -spec xa_air_wproof_struct_set(any(), map()) -> map().
xa_air_wproof_struct_set(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            xa_air_wproof_struct_set(
                al_cdr(Fns),
                case al_truthy(xa_air_wproof_struct_fn_p(Fn)) of
                    true -> al_put(Acc, xa_air_fn_name(Fn), true);
                    false -> Acc
                end
            )
    end.

%% Role bitmask over `insts[i..n)`: bit 1 call to `names`, bit 2 len-src, bit 4 shape-src, bit 8 call to `sfs-m`/clo.
% local
% -spec xa_air_wproof_role_insts(any(), integer(), integer(), any(), any(), any(), integer()) -> integer().
xa_air_wproof_role_insts(Insts, I, N, Names, SfsM, HasSt, Mask) ->
    case ((I >= N) orelse
        (Mask =:= case al_truthy(HasSt) of
            true -> 15;
            false -> 3
        end)) of
        true -> Mask;
        false ->
            Ins = al_at(Insts, I),
            Isv = (is_tuple(Ins) andalso element(1, Ins) =:= al_vec),
            Op0 = case al_truthy(Isv) of
                true -> al_at(Ins, 2);
                false -> xa_air_inst_op(Ins)
            end,
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            C0 = case (al_len(Op) > 0) of
                true -> al_at(Op, 0);
                false -> 0
            end,
            case (C0 =:= 99) of
                true -> Args = case al_truthy(Isv) of
                    true -> al_at(Ins, 3);
                    false -> xa_air_inst_args(Ins)
                end,
                IsDir = ((Op =:= "call") orelse (Op =:= "call.u")),
                IsClo = ((not al_truthy(IsDir)) andalso (Op =:= "call.clo")),
                Cn = case al_truthy(IsDir) of
                    true -> xa_air_v_callee_name(Args);
                    false -> nil
                end,
                M1 = case ((not ((Mask band 1) =:= 0)) orelse
                    al_truthy(IsClo) orelse
                    (is_list(Cn) andalso al_truthy(xa_sb_has_p(Cn, Names)))) of
                    true -> (Mask bor 1);
                    false -> Mask
                end,
                M2 = case (((M1 band 2) =:= 0) andalso
                    (not al_truthy(IsDir)) andalso
                    (not al_truthy(IsClo)) andalso
                    (Op =:= "call.rt") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                    al_truthy(xa_air_wproof_make_rt_p(al_str(xa_air_v_op_arg1(al_car(Args)))))) of
                    true -> (M1 bor 2);
                    false -> M1
                end,
                M4 = case (al_truthy(HasSt) andalso
                    ((M2 band 8) =:= 0) andalso
                    (al_truthy(IsClo) orelse (is_list(Cn) andalso maps:is_key(Cn, SfsM)))) of
                    true -> (M2 bor 8);
                    false -> M2
                end,
                xa_air_wproof_role_insts(Insts, al_wrap((I + 1)), N, Names, SfsM, HasSt, M4);
                false -> case (C0 =:= 104) of
                    true -> M2_1 = case (((Mask band 2) =:= 0) andalso ((Op =:= "h.num.eq") orelse (Op =:= "h.vec.new"))) of
                        true -> (Mask bor 2);
                        false -> Mask
                    end,
                    M3 = case (al_truthy(HasSt) andalso
                        ((M2_1 band 4) =:= 0) andalso
                        ((Op =:= "h.is") orelse (Op =:= "h.fx.eq") orelse (Op =:= "h.eq") orelse (Op =:= "h.vec.new"))) of
                        true -> (M2_1 bor 4);
                        false -> M2_1
                    end,
                    xa_air_wproof_role_insts(Insts, al_wrap((I + 1)), N, Names, SfsM, HasSt, M3);
                    false -> case (al_truthy(HasSt) andalso
                        (C0 =:= 108) andalso
                        ((Mask band 4) =:= 0) andalso
                        ((Op =:= "l.tag") orelse (Op =:= "l.eq"))) of
                        true -> xa_air_wproof_role_insts(Insts, al_wrap((I + 1)), N, Names, SfsM, HasSt, (Mask bor 4));
                        false -> xa_air_wproof_role_insts(Insts, al_wrap((I + 1)), N, Names, SfsM, HasSt, Mask)
                    end
                end
            end
    end.

%% Role bitmask over blocks `b..nb-1` for Stage-A selective finalization.
% local
% -spec xa_air_wproof_role_blks(any(), integer(), integer(), any(), any(), any(), integer()) -> integer().
xa_air_wproof_role_blks(Blocks, B, Nb, Names, SfsM, HasSt, Mask) ->
    case ((B >= Nb) orelse
        (Mask =:= case al_truthy(HasSt) of
            true -> 15;
            false -> 3
        end)) of
        true -> Mask;
        false ->
            Blk = al_at(Blocks, B),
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
            IsDir = ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")),
            Cn = case al_truthy(IsDir) of
                true -> xa_air_v_callee_name(xa_air_term_args(Term));
                false -> nil
            end,
            IsClo = (Top =:= "tailcall.clo"),
            M0 = case ((not ((Mask band 1) =:= 0)) orelse
                al_truthy(IsClo) orelse
                (is_list(Cn) andalso al_truthy(xa_sb_has_p(Cn, Names)))) of
                true -> (Mask bor 1);
                false -> Mask
            end,
            M1 = case (al_truthy(HasSt) andalso
                ((M0 band 8) =:= 0) andalso
                (al_truthy(IsClo) orelse (is_list(Cn) andalso maps:is_key(Cn, SfsM)))) of
                true -> (M0 bor 8);
                false -> M0
            end,
            Insts = xa_air_blk_insts(Blk),
            xa_air_wproof_role_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Names,
                SfsM,
                HasSt,
                xa_air_wproof_role_insts(Insts, 0, al_len(Insts), Names, SfsM, HasSt, M1)
            )
    end.

%% Partition `fns` into `(list stage-a-fns wcaller-names sfunc-names)` for Stage-A selective wproof finalization.
xa_air_wproof_stage_a_split(Fns, Names, SfsM, HasSt, Stg, Wcs, Sfs) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [lists:reverse(Stg), lists:reverse(Wcs), lists:reverse(Sfs)];
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            Blks = xa_air_fn_blocks(Fn),
            Role = xa_air_wproof_role_blks(Blks, 0, al_len(Blks), Names, SfsM, HasSt, 0),
            IsWc = (((not ((Role band 1) =:= 0)) andalso (not ((Role band 2) =:= 0))) orelse
                ((not ((Role band 8) =:= 0)) andalso (not ((Role band 4) =:= 0)))),
            IsSf = case al_truthy(HasSt) of true -> maps:is_key(Nm, SfsM); false -> nil end,
            xa_air_wproof_stage_a_split(
                al_cdr(Fns),
                Names,
                SfsM,
                HasSt,
                case (al_truthy(IsWc) orelse al_truthy(IsSf)) of
                    true -> al_cons(Fn, Stg);
                    false -> Stg
                end,
                case al_truthy(IsWc) of
                    true -> al_cons(Nm, Wcs);
                    false -> Wcs
                end,
                case al_truthy(IsSf) of
                    true -> al_cons(Nm, Sfs);
                    false -> Sfs
                end
            )
    end.

%% True when `insts[i..)` holds a direct `call` or a `call.clo` that AIR-H opt may devirtualize into `call`.
% local
% -spec xa_air_wproof_has_call_or_clo_p(any(), integer()) -> boolean().
xa_air_wproof_has_call_or_clo_p(Insts, I) ->
    case (I >= al_len(Insts)) of
        true -> nil;
        false ->
            O0 = xa_air_inst_op(al_at(Insts, I)),
            O = case is_list(O0) of
                true -> O0;
                false -> al_str(O0)
            end,
            case ((O =:= "call") orelse (O =:= "call.clo")) of
                true -> true;
                false -> xa_air_wproof_has_call_or_clo_p(Insts, al_wrap((I + 1)))
            end
    end.

%% True when `blocks[b..)` holds a `loop-header`, a direct `call`, or a devirtualizable `call.clo`.
% -spec xa_air_wproof_has_loop_or_clo_p(any(), integer()) -> boolean().
xa_air_wproof_has_loop_or_clo_p(Blocks, B) ->
    case (B >= al_len(Blocks)) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, B)), "loop-header")) of
            true -> true;
            false -> case al_truthy(xa_air_wproof_has_call_or_clo_p(xa_air_blk_insts(al_at(Blocks, B)), 0)) of
                true -> true;
                false -> xa_air_wproof_has_loop_or_clo_p(Blocks, al_wrap((B + 1)))
            end
        end
    end.

%% Map functions of `fns` by name into `!map` `acc`.
% !unique: Acc: !map, -> !map
% -spec xa_air_wproof_fn_map_u(any(), map()) -> map().
xa_air_wproof_fn_map_u(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false -> xa_air_wproof_fn_map_u(al_cdr(Fns), al_put(Acc, xa_air_fn_name(al_car(Fns)), al_car(Fns)))
    end.

%% Add functions of `fns` by name into persistent map `acc`.
xa_air_wproof_fn_map_add(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false -> xa_air_wproof_fn_map_add(al_cdr(Fns), al_put(Acc, xa_air_fn_name(al_car(Fns)), al_car(Fns)))
    end.

%% Collect functions named in `ks` from `fm` that are not yet in `fin-m`, have a free twin name in `fm`, and may satisfy `loop-kernel-p`.
xa_air_wproof_pick_cands(Ks, Fm, FinM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            Fn = case (maps:is_key(K, FinM) orelse maps:is_key(xa_air_wproof_twin_name(K), Fm)) of
                true -> nil;
                false -> maps:get(K, Fm, nil)
            end,
            xa_air_wproof_pick_cands(
                al_cdr(Ks),
                Fm,
                FinM,
                case ((not (Fn =:= nil orelse Fn =:= [])) andalso
                    al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt")) andalso
                    al_truthy(xa_air_wproof_has_loop_or_clo_p(xa_air_fn_blocks(Fn), 0))) of
                    true -> al_cons(Fn, Acc);
                    false -> Acc
                end
            )
    end.

%% Drop keys of `ks` whose twin name is already taken in module map `fm0`.
xa_air_wproof_free_keys(Ks, Fm0, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_wproof_free_keys(
                al_cdr(Ks),
                Fm0,
                case maps:is_key(xa_air_wproof_twin_name(al_car(Ks)), Fm0) of
                    true -> Acc;
                    false -> al_cons(al_car(Ks), Acc)
                end
            )
    end.

%% Replace every function in `fns` whose name appears in `fin-m` with its finalized record, preserving order.
xa_air_wproof_merge_final(Fns, FinM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Hit = maps:get(xa_air_fn_name(Fn), FinM, nil),
            xa_air_wproof_merge_final(
                al_cdr(Fns),
                FinM,
                al_cons(case (Hit =:= nil orelse Hit =:= []) of
                    true -> Fn;
                    false -> Hit
                end, Acc)
            )
    end.

%% Collect functions in `fns` not yet finalized in `fin-m`, preserving order.
xa_air_wproof_unfinalized(Fns, FinM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            xa_air_wproof_unfinalized(
                al_cdr(Fns),
                FinM,
                case maps:is_key(xa_air_fn_name(Fn), FinM) of
                    true -> Acc;
                    false -> al_cons(Fn, Acc)
                end
            )
    end.

%% Look up each name in `ks` inside `fin-m`, preserving order.
xa_air_wproof_lookup_fns(Ks, FinM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = maps:get(al_car(Ks), FinM, nil),
            xa_air_wproof_lookup_fns(
                al_cdr(Ks),
                FinM,
                case (Fn =:= nil orelse Fn =:= []) of
                    true -> Acc;
                    false -> al_cons(Fn, Acc)
                end
            )
    end.

%% Extend cached site list `sl-m` (caller -> t) with any twin in `tw` not yet analyzed, returning list `sl`.
xa_air_wproof_sl_add_twins(Ks, Fm, Nm, SlM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            case maps:is_key(K, SlM) of
                true -> xa_air_wproof_sl_add_twins(al_cdr(Ks), Fm, Nm, SlM, Acc);
                false ->
                    Fn = maps:get(K, Fm, nil),
                    xa_air_wproof_sl_add_twins(
                        al_cdr(Ks),
                        Fm,
                        Nm,
                        al_put(SlM, K, true),
                        case (Fn =:= nil orelse Fn =:= []) of
                            true -> Acc;
                            false -> al_cons(al_cons(K, xa_air_wproof_fn_sites(Fn, Fm, Nm)), Acc)
                        end
                    )
            end
    end.

%% Build `(name -> t)` set of callers already present in site list `sl`.
% !unique: M: !map, -> !map
% -spec xa_air_wproof_sl_keys(any(), map()) -> map().
xa_air_wproof_sl_keys(Sl, M) ->
    case (Sl =:= nil orelse Sl =:= []) of
        true -> M;
        false -> xa_air_wproof_sl_keys(al_cdr(Sl), al_put(M, al_car(al_car(Sl)), true))
    end.

%% Distribute `fns` across `nw` load-balanced buckets weighted by block count using uniquely owned `!i64-vec` / `!vec`;
%% `i < nw` scans for the lightest bucket `bi` with weight `bv`, `i = nw` assigns `(car fns)` to `bi` and advances.
% local
% !unique: Loads: !i64-vec, Bkts: !vec
% -spec xa_air_wproof_lpt_pack(any(), integer(), integer(), integer(), integer(), any(), list(integer()), list()) -> any().
xa_air_wproof_lpt_pack(Fns, Nw, I, Bi, Bv, Dk, Loads, Bkts) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> xa_air_wproof_lpt_wrap(Bkts, 0, Nw, Dk, nil);
        false -> case (I < Nw) of
            true -> V = al_at(Loads, I),
            case (V < Bv) of
                true -> xa_air_wproof_lpt_pack(Fns, Nw, al_wrap((I + 1)), I, V, Dk, Loads, Bkts);
                false -> xa_air_wproof_lpt_pack(Fns, Nw, al_wrap((I + 1)), Bi, Bv, Dk, Loads, Bkts)
            end;
            false -> Fn = al_car(Fns),
            W = al_wrap((al_len(xa_air_fn_blocks(Fn)) + 1)),
            Loads1 = i64_vec_set(Loads, Bi, al_wrap((al_at(Loads, Bi) + W))),
            Bkts1 = vec_set(Bkts, Bi, al_cons(Fn, al_at(Bkts, Bi))),
            Rest = al_cdr(Fns),
            case (Rest =:= nil orelse Rest =:= []) of
                true -> xa_air_wproof_lpt_wrap(Bkts1, 0, Nw, Dk, nil);
                false -> xa_air_wproof_lpt_pack(Rest, Nw, 1, 0, al_at(Loads1, 0), Dk, Loads1, Bkts1)
            end
        end
    end.

%% Wrap non-empty LPT buckets `bkts[i..nw)` into a task vector of `(fns . dk)` pairs.
% local
% -spec xa_air_wproof_lpt_wrap(any(), integer(), integer(), any(), any()) -> any().
xa_air_wproof_lpt_wrap(Bkts, I, Nw, Dk, Acc) ->
    case (I >= Nw) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B = al_at(Bkts, I),
            xa_air_wproof_lpt_wrap(
                Bkts,
                al_wrap((I + 1)),
                Nw,
                Dk,
                case (B =:= nil orelse B =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(B, Dk), Acc)
                end
            )
    end.

%% Insert finalized function lists from worker result vector `res[i..n)` into map `acc`.
% local
% -spec xa_air_wproof_merge_map_res(any(), integer(), integer(), any()) -> any().
xa_air_wproof_merge_map_res(Res, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xa_air_wproof_merge_map_res(Res, al_wrap((I + 1)), N, xa_air_wproof_fn_map_add(al_at(Res, I), Acc))
    end.

%% Finalize `fns` in parallel using up to 16 load-balanced buckets and merge results into `acc` (unordered map insert).
xa_air_wproof_final_h_map(Fns, Dk, Acc) ->
    N = xa_list_len(Fns),
    case (N < 24) of
        true -> xa_air_wproof_fn_map_add(xa_air_wproof_final_loop(Fns, Dk, nil), Acc);
        false ->
            Nw = case (N >= 128) of
                true -> 16;
                false -> 8
            end,
            Tasks = xa_air_wproof_lpt_pack(
                Fns,
                Nw,
                1,
                0,
                0,
                Dk,
                al_vec(lists:duplicate(Nw, 0)),
                case (Nw =:= 16) of
                    true -> al_vec([nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil]);
                    false -> al_vec([nil, nil, nil, nil, nil, nil, nil, nil])
                end
            ),
            Res = pmap_vec('xa-air-wproof-final-chunk', Tasks),
            xa_air_wproof_merge_map_res(Res, 0, al_len(Res), Acc)
    end.

%% Collect twin names in `ks` absent from `sfs-m` whose entry facts in `tw` carry a `shape` fact (W3-propagated shape twins).
% local
% !unique: Acc: !map, -> !map
% -spec xa_air_wproof_tw_extra_shape(any(), any(), any(), map()) -> map().
xa_air_wproof_tw_extra_shape(Ks, Tw, SfsM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xa_air_wproof_tw_extra_shape(
                al_cdr(Ks),
                Tw,
                SfsM,
                case ((not maps:is_key(K, SfsM)) andalso al_truthy(xa_air_wproof_any_shape_p(maps:get(K, Tw, nil)))) of
                    true -> al_put(Acc, K, true);
                    false -> Acc
                end
            )
    end.

%% Append site lists for finalized callers in `fns` not yet in `sl-m` that witness a shape fact for a W3 non-`sfs-m` twin in `tsh`.
% local
xa_air_wproof_sl_add_sh_loop(Fns, Fm, Nm, Tsh, SlM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            K = xa_air_fn_name(Fn),
            case maps:is_key(K, SlM) of
                true -> xa_air_wproof_sl_add_sh_loop(al_cdr(Fns), Fm, Nm, Tsh, SlM, Acc);
                false ->
                    Blks = xa_air_fn_blocks(Fn),
                    Role = xa_air_wproof_role_blks(Blks, 0, al_len(Blks), Fm, Tsh, true, 0),
                    xa_air_wproof_sl_add_sh_loop(
                        al_cdr(Fns),
                        Fm,
                        Nm,
                        Tsh,
                        SlM,
                        case ((not ((Role band 4) =:= 0)) andalso (not ((Role band 8) =:= 0))) of
                            true -> al_cons(al_cons(K, xa_air_wproof_fn_sites(Fn, Fm, Nm)), Acc);
                            false -> Acc
                        end
                    )
            end
    end.

%% Extend `sl` with any non-`wcs` shape-witness callers of W3 twins that gained a `shape` entry fact without being in `sfs-m`.
xa_air_wproof_sl_add_extra_shape(Fns, Fm, Nm, Tw, SfsM, Sl) ->
    Tsh = xa_air_wproof_tw_extra_shape(maps:keys(Tw), Tw, SfsM, #{}),
    case (al_len(Tsh) =:= 0) of
        true -> Sl;
        false -> xa_air_wproof_sl_add_sh_loop(Fns, Fm, Nm, Tsh, xa_air_wproof_sl_keys(Sl, #{}), Sl)
    end.

%% True when SSA name `nm` starts with `"l_"` (may collide with H2L fresh names).
% local
% -spec xa_air_h2l_l_pfx_p(any()) -> boolean().
xa_air_h2l_l_pfx_p(Nm) ->
    (is_list(Nm) andalso
        (al_len(Nm) >= 2) andalso
        (al_at(Nm, 0) =:= 108) andalso
        (al_at(Nm, 1) =:= 95)).

%% True when any destination in `dsts` starts with `"l_"`.
% local
% -spec xa_air_h2l_dsts_l_pfx_p(any()) -> boolean().
xa_air_h2l_dsts_l_pfx_p(Dsts) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_h2l_l_pfx_p(al_car(al_car(Dsts)))) of
            true -> true;
            false -> xa_air_h2l_dsts_l_pfx_p(al_cdr(Dsts))
        end
    end.

%% Fused in-place `!map` H2L metadata seeder over `blocks[0..nb)` (plus `fparams`): populates `subst` and `localf`
%% via `!map` with zero HAMT spine copies and tracks `has-f64` (bit 1), `has-claim` (bit 2), and `has-l-pfx` (bit 4).
% !unique: Subst: !map, Localf: !map
% -spec xa_air_h2l_seed_blks_u(any(), integer(), integer(), any(), any(), integer(), integer(), map(), any(), any(), map(), integer(), any()) -> any().
xa_air_h2l_seed_blks_u(Blocks, B, Nb, Bparams, Insts, I, Ni, Subst, KindMap, Sites, Localf, Flags, DataMap) ->
    case (is_list(Bparams) andalso Bparams =/= []) of
        true -> P = al_car(Bparams),
        Pn = al_car(P),
        Pf = al_nth(2, P),
        Pk = xa_air_h2l_extract_fact_kind(Pf),
        F1 = case (((Flags band 1) =:= 0) andalso (Pk =:= "f64")) of
            true -> (Flags bor 1);
            false -> Flags
        end,
        F2 = case (((F1 band 2) =:= 0) andalso
            (is_list(Pf) andalso Pf =/= []) andalso
            al_truthy(xa_air_wproof_facts_claim_p(Pf))) of
            true -> (F1 bor 2);
            false -> F1
        end,
        F3 = case (((F2 band 4) =:= 0) andalso al_truthy(xa_air_h2l_l_pfx_p(Pn))) of
            true -> (F2 bor 4);
            false -> F2
        end,
        xa_air_h2l_seed_blks_u(
            Blocks,
            B,
            Nb,
            al_cdr(Bparams),
            Insts,
            I,
            Ni,
            Subst,
            case (Pk =:= nil orelse Pk =:= []) of
                true -> KindMap;
                false -> al_put(KindMap, Pn, Pk)
            end,
            Sites,
            Localf,
            F3,
            DataMap
        );
        false -> case (I < Ni) of
            true -> Ins = al_at(Insts, I),
            Isv = (is_tuple(Ins) andalso element(1, Ins) =:= al_vec),
            Dsts = case al_truthy(Isv) of
                true -> al_at(Ins, 1);
                false -> xa_air_inst_dsts(Ins)
            end,
            Facts = case al_truthy(Isv) of
                true -> al_at(Ins, 4);
                false -> xa_air_inst_facts(Ins)
            end,
            F0 = case (((Flags band 2) =:= 0) andalso
                (is_list(Facts) andalso Facts =/= []) andalso
                al_truthy(xa_air_wproof_facts_claim_p(Facts))) of
                true -> (Flags bor 2);
                false -> Flags
            end,
            case ((Dsts =:= nil orelse Dsts =:= []) orelse (not al_null(al_cdr(Dsts)))) of
                true ->
                    Fl = case ((is_list(Dsts) andalso Dsts =/= []) andalso
                        ((F0 band 4) =:= 0) andalso
                        al_truthy(xa_air_h2l_dsts_l_pfx_p(Dsts))) of
                        true -> (F0 bor 4);
                        false -> F0
                    end,
                    xa_air_h2l_seed_blks_u(
                        Blocks,
                        B,
                        Nb,
                        nil,
                        Insts,
                        al_wrap((I + 1)),
                        Ni,
                        Subst,
                        KindMap,
                        Sites,
                        Localf,
                        Fl,
                        DataMap
                    );
                false ->
                    Dnm = al_car(al_car(Dsts)),
                    Op0 = case al_truthy(Isv) of
                        true -> al_at(Ins, 2);
                        false -> xa_air_inst_op(Ins)
                    end,
                    Op = case is_list(Op0) of
                        true -> Op0;
                        false -> al_str(Op0)
                    end,
                    Args = case al_truthy(Isv) of
                        true -> al_at(Ins, 3);
                        false -> xa_air_inst_args(Ins)
                    end,
                    Ns = case ((Op =:= "h.refine") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                        true -> case al_truthy(xa_air_h2l_refine_narrows_p(Args, KindMap)) of
                            true -> Subst;
                            false -> al_put(Subst, Dnm, xa_air_v_op_arg1(al_car(Args)))
                        end;
                        false -> case ((Op =:= "h.check") andalso
                            al_pairp(al_cdr(Args)) andalso
                            (xa_air_v_op_tag(al_nth(1, Args)) =:= var)) of
                            true -> al_put(Subst, Dnm, xa_air_v_op_arg1(al_nth(1, Args)));
                            false -> Subst
                        end
                    end,
                    Ik = xa_air_h2l_inst_kind(Op, Args, Facts, KindMap, DataMap),
                    Nkm = case (Ik =:= nil orelse Ik =:= []) of
                        true -> KindMap;
                        false -> al_put(KindMap, Dnm, Ik)
                    end,
                    IsUnb = (Op =:= "h.f64.unbox"),
                    Nl = case al_truthy(IsUnb) of
                        true -> al_put(Localf, Dnm, al_wrap((B - 1)));
                        false -> Localf
                    end,
                    IsFs = xa_air_h2l_f64_site_p(Op, Args),
                    Nsites = case al_truthy(IsFs) of
                        true -> al_cons(al_cons(al_wrap((B - 1)), Ins), Sites);
                        false -> Sites
                    end,
                    F1_1 = case (((F0 band 1) =:= 0) andalso (al_truthy(IsFs) orelse al_truthy(IsUnb) orelse (Ik =:= "f64"))) of
                        true -> (F0 bor 1);
                        false -> F0
                    end,
                    F2_1 = case (((F1_1 band 4) =:= 0) andalso
                        (al_len(Dnm) >= 2) andalso
                        (al_at(Dnm, 0) =:= 108) andalso
                        (al_at(Dnm, 1) =:= 95)) of
                        true -> (F1_1 bor 4);
                        false -> F1_1
                    end,
                    xa_air_h2l_seed_blks_u(
                        Blocks,
                        B,
                        Nb,
                        nil,
                        Insts,
                        al_wrap((I + 1)),
                        Ni,
                        Ns,
                        Nkm,
                        Nsites,
                        Nl,
                        F2_1,
                        DataMap
                    )
            end;
            false -> case (B >= Nb) of
                true -> [
                    Subst,
                    KindMap,
                    Sites,
                    Localf,
                    (not ((Flags band 1) =:= 0)),
                    (not ((Flags band 2) =:= 0)),
                    (not ((Flags band 4) =:= 0))
                ];
                false -> Blk = al_at(Blocks, B),
                Iv = xa_air_blk_insts(Blk),
                xa_air_h2l_seed_blks_u(
                    Blocks,
                    al_wrap((B + 1)),
                    Nb,
                    xa_air_blk_params(Blk),
                    Iv,
                    0,
                    al_len(Iv),
                    Subst,
                    KindMap,
                    Sites,
                    Localf,
                    Flags,
                    DataMap
                )
            end
        end
    end.

%% In-place `!map` terminator edge recorder matching `xa-air-h2l-rec-edge-args`.
% local
% !unique: Emap: !map, -> !map
% -spec xa_air_h2l_rec_edge_u(any(), integer(), map()) -> map().
xa_air_h2l_rec_edge_u(Ops, B, Emap) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Emap;
        false ->
            Opnd = al_car(Ops),
            case (xa_air_v_op_tag(Opnd) =:= 'blk-ref') of
                true -> Tname = al_nth(1, Opnd),
                xa_air_h2l_rec_edge_u(
                    al_cdr(Ops),
                    B,
                    al_put(Emap, Tname, al_cons(al_cons(B, al_nth(2, Opnd)), maps:get(Tname, Emap, nil)))
                );
                false -> case ((is_list(Opnd) andalso Opnd =/= []) andalso (al_car(Opnd) =:= 'sw-arm')) of
                    true -> xa_air_h2l_rec_edge_u(al_cons(al_nth(2, Opnd), al_cdr(Ops)), B, Emap);
                    false -> xa_air_h2l_rec_edge_u(al_cdr(Ops), B, Emap)
                end
            end
    end.

%% In-place `!map` instruction block-ref collector matching `xa-air-h2l-mark-inst-blkrefs`.
% local
% !unique: Acc: !map, -> !map
% -spec xa_air_h2l_mark_refs_u(any(), map()) -> map().
xa_air_h2l_mark_refs_u(Ops, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            O = al_car(Ops),
            Tag = case (is_list(O) andalso O =/= []) of
                true -> al_car(O);
                false -> nil
            end,
            case (Tag =:= 'blk-ref') of
                true -> xa_air_h2l_mark_refs_u(al_cdr(Ops), al_put(Acc, al_car(al_cdr(O)), true));
                false -> case (Tag =:= 'sw-arm') of
                    true -> xa_air_h2l_mark_refs_u(al_cons(al_nth(2, O), al_cdr(Ops)), Acc);
                    false -> xa_air_h2l_mark_refs_u(al_cdr(Ops), Acc)
                end
            end
    end.

%% Fused in-place `!map` H2L metadata scanner collecting `((emap . irefs) region cls)` with zero HAMT spine copies.
% !unique: Emap: !map, Irefs: !map
% -spec xa_air_h2l_scan_meta_u(any(), integer(), integer(), any(), integer(), integer(), any(), any(), map(), map(), any(), any()) -> any().
xa_air_h2l_scan_meta_u(Blocks, B, Nb, Insts, I, Ni, Subst, Valtbl, Emap, Irefs, Region, Cls) ->
    case (I < Ni) of
        true -> Ins = al_at(Insts, I),
        Isv = (is_tuple(Ins) andalso element(1, Ins) =:= al_vec),
        Op0 = case al_truthy(Isv) of
            true -> al_at(Ins, 2);
            false -> xa_air_inst_op(Ins)
        end,
        Op = case is_list(Op0) of
            true -> Op0;
            false -> al_str(Op0)
        end,
        Args = case al_truthy(Isv) of
            true -> al_at(Ins, 3);
            false -> xa_air_inst_args(Ins)
        end,
        NextRefs = xa_air_h2l_mark_refs_u(Args, Irefs),
        NextRegion = case Region of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                ((Op =:= "h.arena.enter") orelse
                    (Op =:= "h.arena.exit") orelse
                    (Op =:= "h.catch.enter") orelse
                    (Op =:= "h.catch.exit"))
        end,
        NextCls = case (al_truthy(NextRegion) orelse (al_len(NextRefs) > 0)) of
            true -> none;
            false -> case (Cls =:= fbip) of
                true -> Cls;
                false -> case al_truthy(xa_air_h2l_vs_fbip_p(Op, Args)) of
                    true -> fbip;
                    false -> case ((Cls =:= none) andalso
                        ((not al_null(xa_air_h2l_vs_desc(Op, Ins, Subst, Valtbl, Blocks))) orelse
                            (not al_null(xa_air_h2l_bce_var_read(Op, Ins, Subst, Valtbl, Blocks))))) of
                        true -> ok;
                        false -> Cls
                    end
                end
            end
        end,
        xa_air_h2l_scan_meta_u(
            Blocks,
            B,
            Nb,
            Insts,
            al_wrap((I + 1)),
            Ni,
            Subst,
            Valtbl,
            Emap,
            NextRefs,
            NextRegion,
            NextCls
        );
        false -> case (B >= Nb) of
            true -> [al_cons(Emap, Irefs), Region, Cls];
            false -> Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Iv = xa_air_blk_insts(Blk),
            Nemap = case (Term =:= nil orelse Term =:= []) of
                true -> Emap;
                false -> xa_air_h2l_rec_edge_u(xa_air_term_args(Term), B, Emap)
            end,
            xa_air_h2l_scan_meta_u(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Iv,
                0,
                al_len(Iv),
                Subst,
                Valtbl,
                Nemap,
                Irefs,
                case Region of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")
                end,
                Cls
            )
        end
    end.

%% Clamped fixnum interval constructor `[-10^15, 10^15]` (always safe from 61-bit fixnum overflow).
% local
% -spec xa_air_r2_mk_iv(integer(), integer()) -> any().
xa_air_r2_mk_iv(Lo, Hi) ->
    case (is_number(Lo) andalso
        is_number(Hi) andalso
        (Lo =< Hi) andalso
        (Lo >= -1000000000000000) andalso
        (Hi =< 1000000000000000)) of
        true -> al_cons(Lo, Hi);
        false -> nil
    end.

%% Intersect two half-open signed intervals `(lo . hi)` where `nil` means unbounded (`-inf` or `+inf`).
%% Returns `nil` when empty (`lo > hi`); never fabricates finite bounds on unbounded endpoints.
% local
xa_air_r2_iv_inter(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> B;
        false -> case (B =:= nil orelse B =:= []) of
            true -> A;
            false -> Alo = al_car(A),
            Ahi = al_cdr(A),
            Blo = al_car(B),
            Bhi = al_cdr(B),
            Lo = case (Alo =:= nil orelse Alo =:= []) of
                true -> Blo;
                false -> case (Blo =:= nil orelse Blo =:= []) of
                    true -> Alo;
                    false -> case (Alo > Blo) of
                        true -> Alo;
                        false -> Blo
                    end
                end
            end,
            Hi = case (Ahi =:= nil orelse Ahi =:= []) of
                true -> Bhi;
                false -> case (Bhi =:= nil orelse Bhi =:= []) of
                    true -> Ahi;
                    false -> case (Ahi < Bhi) of
                        true -> Ahi;
                        false -> Bhi
                    end
                end
            end,
            case ((not (Lo =:= nil orelse Lo =:= [])) andalso
                (not (Hi =:= nil orelse Hi =:= [])) andalso
                (Lo > Hi)) of
                true -> nil;
                false -> al_cons(Lo, Hi)
            end
        end
    end.

%% Interval of operand `opnd` under `rng-m` (or nil).
% local
xa_air_r2_op_iv(Opnd, RngM) ->
    case (xa_air_v_op_tag(Opnd) =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(Opnd),
        case al_truthy(xa_air_s3_fixnum_p(K)) of
            true -> xa_air_r2_mk_iv(K, K);
            false -> nil
        end;
        false -> case (xa_air_v_op_tag(Opnd) =:= var) of
            true -> maps:get(xa_air_v_op_arg1(Opnd), RngM, nil);
            false -> nil
        end
    end.

% local
xa_air_r2_iv_bnd_p(Iv) ->
    ((not (Iv =:= nil orelse Iv =:= [])) andalso
        (not al_null(al_car(Iv))) andalso
        (not al_null(al_cdr(Iv)))).

%% Exact interval for a single `i64` instruction under `rng-m` and `vt`.
% local
xa_air_r2_inst_iv(Op, As, RngM, Vt) ->
    Na = xa_list_len(As),
    case ((Op =:= "l.sext") andalso (Na =:= 2) andalso (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
        true -> Ty = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, As)), Vt)),
        case (Ty =:= "i32") of
            true -> al_cons(-2147483648, 2147483647);
            false -> case (Ty =:= "i16") of
                true -> al_cons(-32768, 32767);
                false -> case (Ty =:= "i8") of
                    true -> al_cons(-128, 127);
                    false -> nil
                end
            end
        end;
        false -> case ((Op =:= "l.zext") andalso (Na =:= 2) andalso (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
            true -> Ty_1 = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, As)), Vt)),
            case (Ty_1 =:= "i32") of
                true -> al_cons(0, 4294967295);
                false -> case (Ty_1 =:= "i16") of
                    true -> al_cons(0, 65535);
                    false -> case (Ty_1 =:= "i8") of
                        true -> al_cons(0, 255);
                        false -> case (Ty_1 =:= "b1") of
                            true -> al_cons(0, 1);
                            false -> nil
                        end
                    end
                end
            end;
            false -> case ((Op =:= "l.val.bits") andalso (Na =:= 1) andalso (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                true -> Vn = xa_air_v_op_arg1(al_nth(0, As)),
                Fs = xa_air_v_val_facts(Vn, Vt),
                Rg = case al_truthy(xa_air_opt_tags_has_p(Fs, "fix")) of
                    true -> xa_air_opt_bw_range_fact(Fs);
                    false -> nil
                end,
                case ((not (Rg =:= nil orelse Rg =:= [])) andalso
                    al_truthy(xa_air_s3_fixnum_p(al_car(Rg))) andalso
                    al_truthy(xa_air_s3_fixnum_p(al_cdr(Rg))) andalso
                    (al_car(Rg) >= -1000000000000) andalso
                    (al_cdr(Rg) =< 1000000000000)) of
                    true -> al_cons((al_car(Rg) * 8), (al_cdr(Rg) * 8));
                    false -> nil
                end;
                false -> case ((Op =:= "l.and") andalso
                    (Na =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                    true -> K = xa_air_v_op_arg1(al_nth(1, As)),
                    case ((K >= 0) andalso (K =< 1000000000000000)) of
                        true -> al_cons(0, K);
                        false -> nil
                    end;
                    false -> case (((Op =:= "l.rem") orelse (Op =:= "l.urem")) andalso
                        (Na =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                        true -> D = xa_air_v_op_arg1(al_nth(1, As)),
                        Ia = xa_air_r2_op_iv(al_nth(0, As), RngM),
                        case ((D >= 1) andalso (D =< 1073741823)) of
                            true ->
                                case ((Op =:= "l.urem") orelse
                                    ((not (Ia =:= nil orelse Ia =:= [])) andalso
                                        (not al_null(al_car(Ia))) andalso
                                        (al_car(Ia) >= 0))) of
                                    true -> al_cons(0, al_wrap((D - 1)));
                                    false -> al_cons(al_wrap((1 - D)), al_wrap((D - 1)))
                                end;
                            false -> nil
                        end;
                        false -> case ((Op =:= "l.shl") andalso
                            (Na =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                            true -> K_1 = xa_air_v_op_arg1(al_nth(1, As)),
                            Ia_1 = xa_air_r2_op_iv(al_nth(0, As), RngM),
                            case (al_truthy(xa_air_r2_iv_bnd_p(Ia_1)) andalso
                                (K_1 >= 1) andalso
                                (K_1 =< 10) andalso
                                (al_car(Ia_1) >= -100000000000) andalso
                                (al_cdr(Ia_1) =< 100000000000)) of
                                true ->
                                    xa_air_r2_mk_iv(
                                        al_wrap((al_car(Ia_1) bsl (K_1 band 63))),
                                        al_wrap((al_cdr(Ia_1) bsl (K_1 band 63)))
                                    );
                                false -> nil
                            end;
                            false -> case ((Op =:= "l.sar") andalso
                                (Na =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                                true -> K_2 = xa_air_v_op_arg1(al_nth(1, As)),
                                Ia_2 = xa_air_r2_op_iv(al_nth(0, As), RngM),
                                case (al_truthy(xa_air_r2_iv_bnd_p(Ia_2)) andalso (K_2 >= 1) andalso (K_2 =< 30)) of
                                    true -> al_cons(xa_air_dp_sar_exact(al_car(Ia_2), K_2), xa_air_dp_sar_exact(al_cdr(Ia_2), K_2));
                                    false -> case ((K_2 >= 33) andalso (K_2 =< 62)) of
                                        true -> H = al_wrap((1 bsl (al_wrap((63 - K_2)) band 63))),
                                        al_cons(al_wrap((0 - H)), al_wrap((H - 1)));
                                        false -> nil
                                    end
                                end;
                                false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso (Na =:= 2)) of
                                    true -> Ia_3 = xa_air_r2_op_iv(al_nth(0, As), RngM),
                                    Ib = xa_air_r2_op_iv(al_nth(1, As), RngM),
                                    case ((not al_truthy(xa_air_r2_iv_bnd_p(Ia_3))) orelse
                                        (not al_truthy(xa_air_r2_iv_bnd_p(Ib))) orelse
                                        (al_car(Ia_3) < -100000000000000) orelse
                                        (al_cdr(Ia_3) > 100000000000000) orelse
                                        (al_car(Ib) < -100000000000000) orelse
                                        (al_cdr(Ib) > 100000000000000)) of
                                        true -> nil;
                                        false ->
                                            case (Op =:= "l.add") of
                                                true -> xa_air_r2_mk_iv((al_car(Ia_3) + al_car(Ib)), (al_cdr(Ia_3) + al_cdr(Ib)));
                                                false -> xa_air_r2_mk_iv((al_car(Ia_3) - al_cdr(Ib)), (al_cdr(Ia_3) - al_car(Ib)))
                                            end
                                    end;
                                    false -> case ((Op =:= "l.select") andalso (Na =:= 3)) of
                                        true -> Ia_4 = xa_air_r2_op_iv(al_nth(1, As), RngM),
                                        Ib_1 = xa_air_r2_op_iv(al_nth(2, As), RngM),
                                        case ((not al_truthy(xa_air_r2_iv_bnd_p(Ia_4))) orelse (not al_truthy(xa_air_r2_iv_bnd_p(Ib_1)))) of
                                            true -> nil;
                                            false ->
                                                al_cons(case (al_car(Ia_4) < al_car(Ib_1)) of
    true -> al_car(Ia_4);
    false -> al_car(Ib_1)
end, case (al_cdr(Ia_4) > al_cdr(Ib_1)) of
    true -> al_cdr(Ia_4);
    false -> al_cdr(Ib_1)
end)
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

%% Build canonical upper-bound key for `(l.ult x L)` when `L < 2^56` is guaranteed (`len-m` var or small const).
% local
xa_air_r2_ult_key(Lim, LenM) ->
    case ((xa_air_v_op_tag(Lim) =:= var) andalso maps:is_key(xa_air_v_op_arg1(Lim), LenM)) of
        true -> ("v:" ++ xa_air_v_op_arg1(Lim));
        false -> case ((xa_air_v_op_tag(Lim) =:= 'imm-i') andalso
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Lim))) andalso
            (xa_air_v_op_arg1(Lim) > 0) andalso
            (xa_air_v_op_arg1(Lim) < 72057594037927936)) of
            true -> ("i:" ++ al_str(xa_air_v_op_arg1(Lim)));
            false -> nil
        end
    end.

%% Extract `(base . k)` for `v = (l.add base (i k))` with `0 <= k <= 64`, else `(v . 0)`.
% local
xa_air_r2_base_off(V, DefM) ->
    Ins = maps:get(V, DefM, nil),
    case ((not (Ins =:= nil orelse Ins =:= [])) andalso (al_str(xa_air_inst_op(Ins)) =:= "l.add")) of
        true ->
            As = xa_air_inst_args(Ins),
            case ((xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) >= 0) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =< 64)) of
                true -> al_cons(xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As)));
                false -> al_cons(V, 0)
            end;
        false -> al_cons(V, 0)
    end.

%% Record `(l.ult v L)` into `(rng-m ult-m win-m)`. Uses half-open `(0 . nil)` when `L` is var or `> 10^15`.
% local
xa_air_r2_add_ult(V, Lim, LenM, DefM, RngM, UltM, WinM) ->
    Lk = xa_air_r2_ult_key(Lim, LenM),
    case (Lk =:= nil orelse Lk =:= []) of
        true -> [RngM, UltM, WinM];
        false ->
            KHi = case (xa_air_v_op_tag(Lim) =:= 'imm-i') of
                true ->
                    Kv = xa_air_v_op_arg1(Lim),
                    case (Kv =< 1000000000000000) of
                        true -> al_wrap((Kv - 1));
                        false -> nil
                    end;
                false -> nil
            end,
            Iv1 = xa_air_r2_iv_inter(maps:get(V, RngM, nil), al_cons(0, KHi)),
            Rm1 = case (Iv1 =:= nil orelse Iv1 =:= []) of
                true -> RngM;
                false -> al_put(RngM, V, Iv1)
            end,
            Um1 = al_put(UltM, (V ++ ":" ++ Lk), true),
            Bo = xa_air_r2_base_off(V, DefM),
            Wk = (al_car(Bo) ++ ":" ++ Lk),
            Dk = al_cdr(Bo),
            Old = maps:get(Wk, WinM, nil),
            Wm1 = case (Old =:= nil orelse Old =:= []) of
                true -> al_put(WinM, Wk, al_cons(Dk, Dk));
                false -> al_put(WinM, Wk, al_cons(case (Dk < al_car(Old)) of
    true -> Dk;
    false -> al_car(Old)
end, case (Dk > al_cdr(Old)) of
    true -> Dk;
    false -> al_cdr(Old)
end))
            end,
            [Rm1, Um1, Wm1]
    end.

%% Refine `(rng-m ult-m win-m)` across a single-predecessor conditional branch edge `p -> b` using exact half-open intervals.
% local
xa_air_r2_refine_edge(Pblk, Bname, LenM, DefM, St) ->
    Rm = al_nth(0, St),
    Um = al_nth(1, St),
    Wm = al_nth(2, St),
    Tm = xa_air_blk_term(Pblk),
    case ((Tm =:= nil orelse Tm =:= []) orelse (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
        true -> St;
        false ->
            Tas = xa_air_term_args(Tm),
            case ((xa_list_len(Tas) < 3) orelse
                (not (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) orelse
                (not (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) orelse
                (not (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref'))) of
                true -> St;
                false ->
                    Tnm = al_str(xa_air_v_op_arg1(al_nth(1, Tas))),
                    Fnm = al_str(xa_air_v_op_arg1(al_nth(2, Tas))),
                    case (Tnm =:= Fnm) of
                        true -> St;
                        false ->
                            IsT = (Tnm =:= Bname),
                            IsF = (Fnm =:= Bname),
                            Cins = case (al_truthy(IsT) orelse al_truthy(IsF)) of
                                true -> maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil);
                                false -> nil
                            end,
                            Cop = case (Cins =:= nil orelse Cins =:= []) of
                                true -> "";
                                false -> al_str(xa_air_inst_op(Cins))
                            end,
                            Cas = case (Cins =:= nil orelse Cins =:= []) of
                                true -> nil;
                                false -> xa_air_inst_args(Cins)
                            end,
                            case (not (xa_list_len(Cas) =:= 2)) of
                                true -> St;
                                false -> case (al_truthy(IsT) andalso (Cop =:= "l.ult") andalso (xa_air_v_op_tag(al_nth(0, Cas)) =:= var)) of
                                    true -> xa_air_r2_add_ult(xa_air_v_op_arg1(al_nth(0, Cas)), al_nth(1, Cas), LenM, DefM, Rm, Um, Wm);
                                    false -> case (al_truthy(IsF) andalso (Cop =:= "l.ult") andalso (xa_air_v_op_tag(al_nth(0, Cas)) =:= var)) of
                                        true -> Vx = xa_air_v_op_arg1(al_nth(0, Cas)),
                                        Lim = al_nth(1, Cas),
                                        Ivx = maps:get(Vx, Rm, nil),
                                        Lk = xa_air_r2_ult_key(Lim, LenM),
                                        case ((not (Lk =:= nil orelse Lk =:= [])) andalso
                                            (not (Ivx =:= nil orelse Ivx =:= [])) andalso
                                            (not al_null(al_car(Ivx))) andalso
                                            (al_car(Ivx) >= 0)) of
                                            true ->
                                                Um1 = al_put(Um, ("ge:" ++ (Vx ++ (":" ++ Lk))), true),
                                                Rm1 = case (xa_air_v_op_tag(Lim) =:= 'imm-i') of
                                                    true ->
                                                        Ni = xa_air_r2_iv_inter(Ivx, [xa_air_v_op_arg1(Lim)]),
                                                        case (Ni =:= nil orelse Ni =:= []) of
                                                            true -> Rm;
                                                            false -> al_put(Rm, Vx, Ni)
                                                        end;
                                                    false -> Rm
                                                end,
                                                [Rm1, Um1, Wm];
                                            false -> St
                                        end;
                                        false -> case ((xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                                            (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) andalso
                                            (xa_air_v_op_arg1(al_nth(1, Cas)) >= -100000000000000) andalso
                                            (xa_air_v_op_arg1(al_nth(1, Cas)) =< 100000000000000)) of
                                            true -> X = xa_air_v_op_arg1(al_nth(0, Cas)),
                                            K = xa_air_v_op_arg1(al_nth(1, Cas)),
                                            Eff = case ((al_truthy(IsT) andalso (Cop =:= "l.ge")) orelse (al_truthy(IsF) andalso (Cop =:= "l.lt"))) of
                                                true -> [K];
                                                false -> case ((al_truthy(IsT) andalso (Cop =:= "l.gt")) orelse (al_truthy(IsF) andalso (Cop =:= "l.le"))) of
                                                    true -> [(K + 1)];
                                                    false -> case ((al_truthy(IsT) andalso (Cop =:= "l.le")) orelse (al_truthy(IsF) andalso (Cop =:= "l.gt"))) of
                                                        true -> al_cons(nil, K);
                                                        false -> case ((al_truthy(IsT) andalso (Cop =:= "l.lt")) orelse (al_truthy(IsF) andalso (Cop =:= "l.ge"))) of
                                                            true -> al_cons(nil, (K - 1));
                                                            false -> nil
                                                        end
                                                    end
                                                end
                                            end,
                                            Ni_1 = case (Eff =:= nil orelse Eff =:= []) of
                                                true -> nil;
                                                false -> xa_air_r2_iv_inter(maps:get(X, Rm, nil), Eff)
                                            end,
                                            case (Ni_1 =:= nil orelse Ni_1 =:= []) of
                                                true -> St;
                                                false -> [al_put(Rm, X, Ni_1), Um, Wm]
                                            end;
                                            false -> St
                                        end
                                    end
                                end
                            end
                    end
            end
    end.

%% Evaluate a `b1` comparison under `(rm um wm)` with half-open `nil` endpoints; returns `1`, `0`, or `-1` (unknown).
% local
% -spec xa_air_r2_eval_cmp(any(), any(), any(), any(), any(), any(), any()) -> integer().
xa_air_r2_eval_cmp(Op, As, Rm, Um, Wm, LenM, DefM) ->
    case (not (xa_list_len(As) =:= 2)) of
        true -> -1;
        false ->
            A = al_nth(0, As),
            B = al_nth(1, As),
            case (Op =:= "l.ult") of
                true -> Ia = xa_air_r2_op_iv(A, Rm),
                Lk = xa_air_r2_ult_key(B, LenM),
                case (al_truthy(xa_air_r2_iv_bnd_p(Ia)) andalso
                    (xa_air_v_op_tag(B) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(B))) andalso
                    (xa_air_v_op_arg1(B) > 0) andalso
                    (al_car(Ia) >= 0) andalso
                    (al_cdr(Ia) < xa_air_v_op_arg1(B))) of
                    true -> 1;
                    false -> case ((not (Lk =:= nil orelse Lk =:= [])) andalso (xa_air_v_op_tag(A) =:= var)) of
                        true -> Vx = xa_air_v_op_arg1(A),
                        case maps:is_key((Vx ++ ":" ++ Lk), Um) of
                            true -> 1;
                            false ->
                                Ai = maps:get(Vx, DefM, nil),
                                GeFalse = case (not (Ai =:= nil orelse Ai =:= [])) of
                                    true ->
                                        case (al_str(xa_air_inst_op(Ai)) =:= "l.add") of
                                            true ->
                                                case (xa_list_len(xa_air_inst_args(Ai)) =:= 2) of
                                                    true ->
                                                        begin
                                                            X0 = al_nth(0, xa_air_inst_args(Ai)),
                                                            X1 = al_nth(1, xa_air_inst_args(Ai)),
                                                            (((X1 =:= B) andalso
                                                                    (xa_air_v_op_tag(X0) =:= var) andalso
                                                                    maps:is_key(("ge:" ++ (xa_air_v_op_arg1(X0) ++ (":" ++ Lk))), Um)) orelse
                                                                ((X0 =:= B) andalso
                                                                    (xa_air_v_op_tag(X1) =:= var) andalso
                                                                    maps:is_key(("ge:" ++ (xa_air_v_op_arg1(X1) ++ (":" ++ Lk))), Um)))
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end,
                                case al_truthy(GeFalse) of
                                    true -> 0;
                                    false ->
                                        Bo = xa_air_r2_base_off(Vx, DefM),
                                        W = maps:get((al_car(Bo) ++ ":" ++ Lk), Wm, nil),
                                        case ((not (W =:= nil orelse W =:= [])) andalso
                                            (al_car(W) =:= 0) andalso
                                            (al_cdr(Bo) >= 0) andalso
                                            (al_cdr(Bo) =< al_cdr(W))) of
                                            true -> 1;
                                            false -> -1
                                        end
                                end
                        end;
                        false -> -1
                    end
                end;
                false -> case ((Op =:= "l.lt") orelse (Op =:= "l.le") orelse (Op =:= "l.gt") orelse (Op =:= "l.ge")) of
                    true -> Ia_1 = xa_air_r2_op_iv(A, Rm),
                    Ib = xa_air_r2_op_iv(B, Rm),
                    case ((Ia_1 =:= nil orelse Ia_1 =:= []) orelse (Ib =:= nil orelse Ib =:= [])) of
                        true -> -1;
                        false ->
                            L0 = al_car(Ia_1),
                            H0 = al_cdr(Ia_1),
                            L1 = al_car(Ib),
                            H1 = al_cdr(Ib),
                            case (Op =:= "l.lt") of
                                true -> case ((not (H0 =:= nil orelse H0 =:= [])) andalso
                                    (not (L1 =:= nil orelse L1 =:= [])) andalso
                                    (H0 < L1)) of
                                    true -> 1;
                                    false -> case ((not (L0 =:= nil orelse L0 =:= [])) andalso
                                        (not (H1 =:= nil orelse H1 =:= [])) andalso
                                        (L0 >= H1)) of
                                        true -> 0;
                                        false -> -1
                                    end
                                end;
                                false -> case (Op =:= "l.le") of
                                    true -> case ((not (H0 =:= nil orelse H0 =:= [])) andalso
                                        (not (L1 =:= nil orelse L1 =:= [])) andalso
                                        (H0 =< L1)) of
                                        true -> 1;
                                        false -> case ((not (L0 =:= nil orelse L0 =:= [])) andalso
                                            (not (H1 =:= nil orelse H1 =:= [])) andalso
                                            (L0 > H1)) of
                                            true -> 0;
                                            false -> -1
                                        end
                                    end;
                                    false -> case (Op =:= "l.gt") of
                                        true -> case ((not (L0 =:= nil orelse L0 =:= [])) andalso
                                            (not (H1 =:= nil orelse H1 =:= [])) andalso
                                            (L0 > H1)) of
                                            true -> 1;
                                            false -> case ((not (H0 =:= nil orelse H0 =:= [])) andalso
                                                (not (L1 =:= nil orelse L1 =:= [])) andalso
                                                (H0 =< L1)) of
                                                true -> 0;
                                                false -> -1
                                            end
                                        end;
                                        false -> case ((not (L0 =:= nil orelse L0 =:= [])) andalso
                                            (not (H1 =:= nil orelse H1 =:= [])) andalso
                                            (L0 >= H1)) of
                                            true -> 1;
                                            false -> case ((not (H0 =:= nil orelse H0 =:= [])) andalso
                                                (not (L1 =:= nil orelse L1 =:= [])) andalso
                                                (H0 < L1)) of
                                                true -> 0;
                                                false -> -1
                                            end
                                        end
                                    end
                                end
                            end
                    end;
                    false -> -1
                end
            end
    end.

%% Rewrite instructions of one block under `(rm um wm)`, updating `rm` with freshly defined intervals.
% local
% -spec xa_air_r2_dom_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r2_dom_insts(Insts, I, N, Rm, Um, Wm, LenM, DefM, Vt, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                Rm,
                Chg
            ];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            One = ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))),
            Dty = case al_truthy(One) of
                true -> al_str(xa_air_v_dst_type(al_car(Ds)));
                false -> ""
            end,
            Ev = case (al_truthy(One) andalso (Dty =:= "b1")) of
                true -> xa_air_r2_eval_cmp(Op, As, Rm, Um, Wm, LenM, DefM);
                false -> -1
            end,
            case (Ev >= 0) of
                true ->
                    Nins = xa_air_mk_inst(
                        Ds,
                        "l.eq",
                        case (Ev =:= 1) of
                            true -> [['imm-i', 0], ['imm-i', 0]];
                            false -> [['imm-i', 0], ['imm-i', 1]]
                        end,
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    xa_air_r2_dom_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Rm,
                        Um,
                        Wm,
                        LenM,
                        DefM,
                        Vt,
                        al_cons(Nins, Acc),
                        true
                    );
                false ->
                    Iv = case (al_truthy(One) andalso (Dty =:= "i64")) of
                        true -> xa_air_r2_inst_iv(Op, As, Rm, Vt);
                        false -> nil
                    end,
                    Rm1 = case (Iv =:= nil orelse Iv =:= []) of
                        true -> Rm;
                        false -> al_put(Rm, xa_air_v_dst_name(al_car(Ds)), Iv)
                    end,
                    xa_air_r2_dom_insts(Insts, al_wrap((I + 1)), N, Rm1, Um, Wm, LenM, DefM, Vt, al_cons(Ins, Acc), Chg)
            end
    end.

%% Multi-predecessor `l.ult` parameter intersection (covers Python-style negative-index wrap joins `els_1 + lb_3 -> lb_2(p0)`):
%% if `b` has 1 `i64` param `p0`, is not a loop-header/handler, and EVERY incoming edge `p -> b` comes from the true branch
%% of `(br (l.ult a_j L) (blk-ref b (a_j)) _)` with the exact same upper bound `L` (`len-m` or small const), then `p0 <u L`!
% local
xa_air_r2_edge_ult_lim(Pblk, Bnm, DefM, LenM) ->
    Tm = xa_air_blk_term(Pblk),
    case ((Tm =:= nil orelse Tm =:= []) orelse (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
        true -> nil;
        false ->
            Tas = xa_air_term_args(Tm),
            case ((xa_list_len(Tas) < 3) orelse
                (not (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) orelse
                (not (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) orelse
                (not (al_str(xa_air_v_op_arg1(al_nth(1, Tas))) =:= Bnm)) orelse
                ((xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(2, Tas))) =:= Bnm))) of
                true -> nil;
                false ->
                    Eargs = al_nth(2, al_nth(1, Tas)),
                    Ci = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil),
                    Cas = case ((not (Ci =:= nil orelse Ci =:= [])) andalso (al_str(xa_air_inst_op(Ci)) =:= "l.ult")) of
                        true -> xa_air_inst_args(Ci);
                        false -> nil
                    end,
                    case ((is_list(Eargs) andalso Eargs =/= []) andalso
                        al_null(al_cdr(Eargs)) andalso
                        (xa_list_len(Cas) =:= 2) andalso
                        (al_car(Eargs) =:= al_nth(0, Cas)) andalso
                        (not al_null(xa_air_r2_ult_key(al_nth(1, Cas), LenM)))) of
                        true -> al_nth(1, Cas);
                        false -> nil
                    end
            end
    end.

% local
xa_air_r2_all_preds_ult(Ps, Blocks, Bnm, DefM, LenM, Lim) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Lim;
        false ->
            L1 = xa_air_r2_edge_ult_lim(al_at(Blocks, al_car(Ps)), Bnm, DefM, LenM),
            case (L1 =:= nil orelse L1 =:= []) of
                true -> nil;
                false -> case (Lim =:= nil orelse Lim =:= []) of
                    true -> xa_air_r2_all_preds_ult(al_cdr(Ps), Blocks, Bnm, DefM, LenM, L1);
                    false -> case (L1 =:= Lim) of
                        true -> xa_air_r2_all_preds_ult(al_cdr(Ps), Blocks, Bnm, DefM, LenM, Lim);
                        false -> nil
                    end
                end
            end
    end.

% local
% -spec xa_air_r2_refine_multi(any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r2_refine_multi(Blk, B, Blocks, PredsM, DefM, LenM, St) ->
    Bps = xa_air_blk_params(Blk),
    Ps = maps:get(B, PredsM, nil),
    case ((Ps =:= nil orelse Ps =:= []) orelse
        (not (is_list(Bps) andalso Bps =/= [])) orelse
        al_pairp(al_cdr(Bps)) orelse
        (not (al_str(xa_air_v_param_type(al_car(Bps))) =:= "i64")) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "loop-header"))) of
        true -> St;
        false ->
            Lim = xa_air_r2_all_preds_ult(Ps, Blocks, al_str(xa_air_blk_name(Blk)), DefM, LenM, nil),
            case (Lim =:= nil orelse Lim =:= []) of
                true -> St;
                false ->
                    xa_air_r2_add_ult(
                        xa_air_v_param_name(al_car(Bps)),
                        Lim,
                        LenM,
                        DefM,
                        al_nth(0, St),
                        al_nth(1, St),
                        al_nth(2, St)
                    )
            end
    end.

%% RPO dominator walk for post-PTW bounds-check & interval folding (resets on handlers & instruction-edge targets).
% local
xa_air_r2_dom_walk(Rpo, Blocks, Idom, PredCnt, PredsM, InstTgts, LenM, DefM, Vt, ExM, Edits, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> al_cons(Edits, Chg);
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            IsH = case xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    maps:is_key(al_str(xa_air_blk_name(Blk)), InstTgts)
            end,
            Pid = case ((B =:= 0) orelse al_truthy(IsH)) of
                true -> nil;
                false -> maps:get(B, Idom, nil)
            end,
            Pst = case (Pid =:= nil orelse Pid =:= []) of
                true -> [#{}, #{}, #{}];
                false ->
                    S = maps:get(Pid, ExM, nil),
                    case (S =:= nil orelse S =:= []) of
                        true -> [#{}, #{}, #{}];
                        false -> S
                    end
            end,
            St0 = case ((not (Pid =:= nil orelse Pid =:= [])) andalso (maps:get(B, PredCnt, nil) =:= 1)) of
                true -> xa_air_r2_refine_edge(al_at(Blocks, Pid), al_str(xa_air_blk_name(Blk)), LenM, DefM, Pst);
                false -> case ((not (Pid =:= nil orelse Pid =:= [])) andalso (not al_truthy(IsH))) of
                    true -> xa_air_r2_refine_multi(Blk, B, Blocks, PredsM, DefM, LenM, Pst);
                    false -> Pst
                end
            end,
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_r2_dom_insts(
                Insts,
                0,
                al_len(Insts),
                al_nth(0, St0),
                al_nth(1, St0),
                al_nth(2, St0),
                LenM,
                DefM,
                Vt,
                nil,
                nil
            ),
            Ed1 = case al_truthy(al_nth(2, Ir)) of
                true ->
                    al_put(Edits, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_nth(0, Ir),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
                false -> Edits
            end,
            Ex1 = al_put(ExM, B, [al_nth(1, Ir), al_nth(1, St0), al_nth(2, St0)]),
            xa_air_r2_dom_walk(
                al_cdr(Rpo),
                Blocks,
                Idom,
                PredCnt,
                PredsM,
                InstTgts,
                LenM,
                DefM,
                Vt,
                Ex1,
                Ed1,
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> al_nth(2, Ir) end
            )
    end.

%% Public entry R2-B1: Post-PTW dominator BCE + multi-pred wrap-join BCE + window-interior BCE + s32/non-neg interval folding.
xa_air_opt_r2_post_dom_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            case (Nb < 2) of
                true -> Fn;
                false ->
                    Blkidx = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
                    LenM = xa_air_bp_objlen_def_blk(Blocks, 0, Nb, Vt, #{}),
                    Sc = xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{}),
                    PredCnt = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Blkidx, #{}),
                    PredsM = xa_air_r2u_preds(Blocks, 0, Nb, Blkidx, #{}),
                    InstTgts = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                    Wr = xa_air_r2_dom_walk(
                        al_nth(1, Pri),
                        Blocks,
                        al_nth(2, Pri),
                        PredCnt,
                        PredsM,
                        InstTgts,
                        LenM,
                        al_nth(0, Sc),
                        Vt,
                        #{},
                        #{},
                        nil
                    ),
                    case (not al_truthy(al_cdr(Wr))) of
                        true -> Fn;
                        false ->
                            Nblks = xa_air_r2_apply_edits(Blocks, 0, Nb, al_car(Wr), nil),
                            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, Nblks))
                    end
            end
    end.

% -spec xa_air_r2_apply_edits(list(), integer(), integer(), any(), any()) -> any().
xa_air_r2_apply_edits(Blocks, B, Nb, Edits, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_r2_apply_edits(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Edits,
                al_cons(case maps:is_key(B, Edits) of
                    true -> maps:get(B, Edits, nil);
                    false -> al_at(Blocks, B)
                end, Acc)
            )
    end.

%% R2-B2: Hoist metadata-free constant `(l.trunc (type i8|i16|i32) (imm-i K))` from single-preheader loop bodies into preheader.
% local
% -spec xa_air_r2_ch_strip(list(), integer(), integer(), any(), any()) -> any().
xa_air_r2_ch_strip(Insts, I, N, Kept, Hoisted) ->
    case (I >= N) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Kept)), lists:reverse(Hoisted));
        false ->
            Ins = al_at(Insts, I),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dty = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> al_str(xa_air_v_dst_type(al_car(Ds)));
                false -> ""
            end,
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.trunc") andalso
                (xa_list_len(As) =:= 2) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                ((Dty =:= "i8") orelse (Dty =:= "i16") orelse (Dty =:= "i32")) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                true -> xa_air_r2_ch_strip(Insts, al_wrap((I + 1)), N, Kept, al_cons(Ins, Hoisted));
                false -> xa_air_r2_ch_strip(Insts, al_wrap((I + 1)), N, al_cons(Ins, Kept), Hoisted)
            end
    end.

% local
% -spec xa_air_r2_ch_scan(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r2_ch_scan(Blocks, B, Nb, Idom, PreM, Edits, AppM, Chg) ->
    case (B >= Nb) of
        true -> [Edits, AppM, Chg];
        false ->
            Pid = maps:get(B, Idom, nil),
            Pre = case (Pid =:= nil orelse Pid =:= []) of
                true -> nil;
                false -> maps:get(Pid, PreM, nil)
            end,
            case (Pre =:= nil orelse Pre =:= []) of
                true -> xa_air_r2_ch_scan(Blocks, al_wrap((B + 1)), Nb, Idom, PreM, Edits, AppM, Chg);
                false ->
                    Blk = al_at(Blocks, B),
                    R = xa_air_r2_ch_strip(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), nil, nil),
                    case al_null(al_cdr(R)) of
                        true -> xa_air_r2_ch_scan(Blocks, al_wrap((B + 1)), Nb, Idom, PreM, Edits, AppM, Chg);
                        false ->
                            Nbk = xa_air_mk_blk(
                                B,
                                xa_air_blk_name(Blk),
                                xa_air_blk_params(Blk),
                                al_car(R),
                                xa_air_blk_term(Blk),
                                xa_air_blk_attrs(Blk)
                            ),
                            xa_air_r2_ch_scan(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Idom,
                                PreM,
                                al_put(Edits, B, Nbk),
                                al_put(AppM, Pre, xa_append_fast(maps:get(Pre, AppM, nil), al_cdr(R))),
                                true
                            )
                    end
            end
    end.

% local
% -spec xa_air_r2_ch_pre_map(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r2_ch_pre_map(Blocks, B, Nb, Idom, InstTgts, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blocks, B),
            Bn = al_str(xa_air_blk_name(Blk)),
            Ok = case (B > 0) of
                true ->
                    case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "loop-header")) of
                        true ->
                            ((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                                (not maps:is_key(Bn, InstTgts)));
                        false -> nil
                    end;
                false -> nil
            end,
            Pb = case al_truthy(Ok) of
                true -> maps:get(B, Idom, nil);
                false -> nil
            end,
            Ptm = case (Pb =:= nil orelse Pb =:= []) of
                true -> nil;
                false -> xa_air_blk_term(al_at(Blocks, Pb))
            end,
            POk = ((not (Ptm =:= nil orelse Ptm =:= [])) andalso
                (al_str(xa_air_term_op(Ptm)) =:= "jump") andalso
                al_pairp(xa_air_term_args(Ptm)) andalso
                (al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Ptm)))) =:= Bn)),
            xa_air_r2_ch_pre_map(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Idom,
                InstTgts,
                case al_truthy(POk) of
                    true -> al_put(M, B, Pb);
                    false -> M
                end
            )
    end.

xa_air_opt_r2_const_hoist_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            case (Nb < 3) of
                true -> Fn;
                false ->
                    Blkidx = xa_air_fn_blkidx(Fn),
                    Idom = al_nth(2, xa_air_opt_blks_pri(Blocks, Blkidx)),
                    PreM = xa_air_r2_ch_pre_map(Blocks, 1, Nb, Idom, xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}), #{}),
                    case (al_len(PreM) =:= 0) of
                        true -> Fn;
                        false ->
                            R = xa_air_r2_ch_scan(Blocks, 1, Nb, Idom, PreM, #{}, #{}, nil),
                            case (not al_truthy(al_nth(2, R))) of
                                true -> Fn;
                                false -> xa_air_opt_rebuild_fn(Fn, xa_air_r2_ch_apply(Blocks, 0, Nb, al_nth(0, R), al_nth(1, R), nil))
                            end
                    end
            end
    end.

% local
% -spec xa_air_r2_ch_apply(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r2_ch_apply(Blocks, B, Nb, Edits, AppM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B0 = case maps:is_key(B, Edits) of
                true -> maps:get(B, Edits, nil);
                false -> al_at(Blocks, B)
            end,
            Ex = maps:get(B, AppM, nil),
            B1 = case (Ex =:= nil orelse Ex =:= []) of
                true -> B0;
                false ->
                    xa_air_mk_blk(
                        B,
                        xa_air_blk_name(B0),
                        xa_air_blk_params(B0),
                        xa_air_list_to_vec(
                            xa_append_fast(
                                lists:reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(B0), 0, al_len(xa_air_blk_insts(B0)), nil)),
                                Ex
                            )
                        ),
                        xa_air_blk_term(B0),
                        xa_air_blk_attrs(B0)
                    )
            end,
            xa_air_r2_ch_apply(Blocks, al_wrap((B + 1)), Nb, Edits, AppM, al_cons(B1, Acc))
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

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

