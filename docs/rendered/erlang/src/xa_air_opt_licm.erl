% [Alien pure view (erlang) | 237 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_licm_opstr/1, xa_air_opt_licm_str_in_p/2, xa_air_opt_licm_pure_ops/0, xa_air_opt_licm_pvec_kind_p/1, xa_air_opt_licm_sandbox_tc_p/2, xa_air_opt_licm_vec_len_args_p/2, xa_air_opt_licm_str_kind_p/1, xa_air_opt_licm_op_class/1, xa_air_opt_licm_free_op_p/1, xa_air_opt_licm_var_p/1, xa_air_opt_licm_no_vars_p/1, xa_air_opt_licm_width_mask/1, xa_air_opt_licm_nonzero_imm_p/2, xa_air_opt_licm_tag_p/2, xa_air_opt_licm_facts_of/2, xa_air_opt_licm_type_of/2, xa_air_opt_licm_facts_sub_p/2, xa_air_opt_licm_nonptr_facts_p/1, xa_air_opt_licm_fresh/5, xa_air_opt_licm_fresh_blk/3, xa_air_opt_licm_nonptr_def_p/2, xa_air_opt_licm_any_le_p/2, xa_air_opt_licm_has_retreat_p/4, xa_air_opt_licm_be_succs/4, xa_air_opt_licm_backedges/5, xa_air_opt_licm_headers/3, xa_air_opt_licm_push_preds/3, xa_air_opt_licm_body_wl/4, xa_air_opt_licm_body_order/3, xa_air_opt_licm_outside_preds/3, xa_air_opt_licm_sum_op/2, xa_air_opt_licm_sum_insts/4, xa_air_opt_licm_summary/4, xa_air_opt_licm_refs_to/3, xa_air_opt_licm_edge_args/4, xa_air_opt_licm_all_pass_p/3, xa_air_opt_licm_all_same_p/3, xa_air_opt_licm_inv_params/12, xa_air_opt_licm_mk_cx_ex/13, xa_air_opt_licm_mk_cx/12, xa_air_opt_licm_resolve/3, xa_air_opt_licm_param_has_p/2, xa_air_opt_licm_site/3, xa_air_opt_licm_dblk/2, xa_air_opt_licm_outside_p/2, xa_air_opt_licm_nonptr_vn_p/2, xa_air_opt_licm_map_opnd/3, xa_air_opt_licm_map_args/4, xa_air_opt_licm_facts_ok_p/3, xa_air_opt_licm_stable_p/3, xa_air_opt_licm_all_stable_p/3, xa_air_opt_licm_class_ok_p/5, xa_air_opt_licm_cand/4, xa_air_opt_licm_cand_op/7, xa_air_opt_licm_prefix_safe_p/1, xa_air_opt_licm_sel_insts/7, xa_air_opt_licm_fconst_p/1, xa_air_opt_licm_sel_blks/6, xa_air_opt_licm_add_uses/2, xa_air_opt_licm_add_fact_uses/2, xa_air_opt_licm_keep/4, xa_air_opt_licm_drop_insts/6, xa_air_opt_licm_drop_blks/3, xa_air_opt_licm_vec_append/5, xa_air_opt_licm_loop_info/9, xa_air_opt_licm_loop_info_dom/10, xa_air_opt_licm_pre_jump_p/2, xa_air_opt_licm_one/10, xa_air_opt_licm_optional/3, xa_air_opt_licm_optional_loop/3, xa_air_opt_licm_need_set/2, xa_air_opt_licm_commit/7, xa_air_opt_licm_loops/10, xa_air_opt_licm_bm_init/4, xa_air_opt_licm_blks_from_bm/5, xa_air_opt_licm_rename_params/5, xa_air_opt_licm_param_vars/2, xa_air_opt_licm_entry_pre/4, xa_air_opt_licm_vec_to_list/3, xa_air_opt_licm_run/4, xa_air_opt_licm_fn/1, xa_air_opt_licm_iota/3, xa_air_opt_licm_mod/1, xa_air_opt_licm_fns/2, xa_air_opt_licm_dd_key/1, xa_air_opt_licm_dedupe/5, xa_air_opt_licm_dst_names/3, xa_air_opt_licm_name_set/2, xa_air_opt_licm_move_names/3, xa_air_opt_licm_merge_kept/3, xa_air_opt_licm_merge_dups/3, xa_air_opt_licm_gp_cap/0, xa_air_opt_licm_fp_cap/0, xa_air_opt_licm_rclass/1, xa_air_opt_licm_term_vars/2, xa_air_opt_licm_moved_p/2, xa_air_opt_licm_dst_list/2, xa_air_opt_licm_lv_insts/7, xa_air_opt_licm_lv_add_uses/4, xa_air_opt_licm_lv_blk/7, xa_air_opt_licm_lv_split/4, xa_air_opt_licm_lv_sums/8, xa_air_opt_licm_lv_exits/7, xa_air_opt_licm_lv_union/4, xa_air_opt_licm_lv_out/5, xa_air_opt_licm_lv_pass/4, xa_air_opt_licm_lv_fix/4, xa_air_opt_licm_pk_add/4, xa_air_opt_licm_pk_kill/3, xa_air_opt_licm_pk_mark/1, xa_air_opt_licm_pk_back/6, xa_air_opt_licm_pk_blks/10, xa_air_opt_licm_pressure/8, xa_air_opt_licm_victims/8, xa_air_opt_licm_reads_p/2, xa_air_opt_licm_facts_read_p/2, xa_air_opt_licm_uses_dropped_p/2, xa_air_opt_licm_drop_idx/5, xa_air_opt_licm_budget/7, xa_air_opt_licm_small_p/4, xa_air_opt_licm_drop_opt/4, xa_air_opt_licm_budget_measure/7, xa_air_opt_licm_loop_reads/6, xa_air_opt_licm_reads_insts/6, xa_air_opt_licm_merge_subst/2, xa_air_opt_licm_merge_subst_loop/3, xa_air_opt_licm_sink_var_is_p/2, xa_air_opt_licm_sink_imm_is_p/2, xa_air_opt_licm_sink_dst/1, xa_air_opt_licm_sink_box_at/3, xa_air_opt_licm_sink_bad_op_p/1, xa_air_opt_licm_sink_pdefs/3, xa_air_opt_licm_sink_scan_insts/5, xa_air_opt_licm_sink_alloc_op_p/1, xa_air_opt_licm_sink_has_box_insts_p/3, xa_air_opt_licm_sink_has_box_p/3, xa_air_opt_licm_sink_young_params_p/1, xa_air_opt_licm_sink_scan/4, xa_air_opt_licm_sink_fact_ops/2, xa_air_opt_licm_sink_ops/6, xa_air_opt_licm_sink_use_insts/7, xa_air_opt_licm_sink_uses/6, xa_air_opt_licm_sink_pfact_ops/2, xa_air_opt_licm_sink_nca/5, xa_air_opt_licm_sink_cyc_p/6, xa_air_opt_licm_sink_target/8, xa_air_opt_licm_sink_ptr_ok_p/2, xa_air_opt_licm_sink_entry_ok_p/2, xa_air_opt_licm_sink_avoid_p/6, xa_air_opt_licm_sink_ret_p/1, xa_air_opt_licm_sink_rm_add/4, xa_air_opt_licm_sink_targets/10, xa_air_opt_licm_sink_leaders/1, xa_air_opt_licm_sink_leaders_loop/5, xa_air_opt_licm_sink_tmaps/4, xa_air_opt_licm_sink_batch_of/4, xa_air_opt_licm_sink_batch_with_p/3, xa_air_opt_licm_sink_colder_p/4, xa_air_opt_licm_sink_batch_ok_p/6, xa_air_opt_licm_sink_plan/6, xa_air_opt_licm_sink_pfx/3, xa_air_opt_licm_sink_rw_insts/7, xa_air_opt_licm_sink_push_tris/2, xa_air_opt_licm_sink_rw_blk/3, xa_air_opt_licm_sink_apply/6, xa_air_opt_licm_sink_want/2, xa_air_opt_licm_sink_xmap/3, xa_air_opt_licm_sink_unbox_of/2, xa_air_opt_licm_sink_fwd_insts/6, xa_air_opt_licm_sink_fwd/5, xa_air_opt_licm_sink_fwd_counts/2, xa_air_opt_licm_sink_fwd_plan/5, xa_air_opt_licm_sink_clean_cands/5, xa_air_opt_licm_sink_run/5, xa_air_opt_licm_sink_finish/8, xa_air_opt_licm_sink_fn/1, xa_air_opt_licm_st_check/2, xa_air_opt_licm_st_fails/2, xa_air_opt_licm_st_find_fn_loop/2, xa_air_opt_licm_st_find_fn/2, xa_air_opt_licm_st_insts_def_p/4, xa_air_opt_licm_st_def_loop/4, xa_air_opt_licm_st_def_blk/2, xa_air_opt_licm_st_pos_src/0, xa_air_opt_licm_st_neg_src/0, xa_air_opt_licm_st_r2_src/0, xa_air_opt_licm_st_r3_src/0, xa_air_opt_licm_st_press_src/0, xa_air_opt_licm_st_r3_checks/1, xa_air_opt_licm_st_r4_src/0, xa_air_opt_licm_st_chain/3, xa_air_opt_licm_st_fdup_src/0, xa_air_opt_licm_st_r4_checks/1, xa_air_opt_licm_st_gvn_src/0, xa_air_opt_licm_gvn_selftest/0, xa_air_opt_licm_st_mod/0, xa_air_opt_licm_st_at_p/4, xa_air_opt_licm_st_r2_checks/1, xa_air_opt_licm_selftest/0, xa_air_opt_l_sbpos_try_split_hdr/8, xa_air_opt_l_norm_idx_fn/1, xa_air_opt_kd_stamp_fix_fn/2]).

%% Normalizes an AIR opcode (string or symbol) to its string spelling.
xa_air_opt_licm_opstr(Op) ->
    case is_list(Op) of
        true -> Op;
        false -> al_str(Op)
    end.

%% Linear string membership over a short constant list.
xa_air_opt_licm_str_in_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (S =:= al_car(Xs)) of
            true -> true;
            false -> xa_air_opt_licm_str_in_p(S, al_cdr(Xs))
        end
    end.

%% Total, effect-free, non-trapping opcodes whose speculative execution in a preheader is always safe.
xa_air_opt_licm_pure_ops() ->
    [
        "l.add",
        "l.sub",
        "l.mul",
        "l.and",
        "l.or",
        "l.xor",
        "l.shl",
        "l.shr",
        "l.sar",
        "l.neg",
        "l.not",
        "l.mulh",
        "l.umulh",
        "l.select",
        "l.zext",
        "l.sext",
        "l.trunc",
        "l.val.bits",
        "l.fix.word",
        "l.fadd",
        "l.fsub",
        "l.fmul",
        "l.fdiv",
        "l.fsqrt",
        "l.ffloor",
        "l.fceil",
        "l.ftrunc",
        "l.fma",
        "l.fmsub",
        "l.fmin",
        "l.fmax",
        "l.cvt.i64.f64",
        "l.cvt.f64.i64",
        "l.cvt.f32.f64",
        "l.cvt.f64.f32",
        "l.bitcast",
        "l.popcnt",
        "l.clz",
        "l.ctz",
        "l.bswap",
        "l.rotr32",
        "l.ptr.add",
        "l.ptr.from.i64",
        "l.i64.to.ptr",
        "l.ptr.to.i64",
        "l.sym.addr",
        "h.const"
    ].

%% True when an AIR fact list proves a packed typed vector kind (whose +8 length word is immutable forever).
xa_air_opt_licm_pvec_kind_p(Facts) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Facts)) andalso
            (al_car(al_car(Facts)) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Facts)))) of
            true -> K = al_nth(1, al_car(Facts)),
            case ((K =:= "i64-vec") orelse
                (K =:= "f64-vec") orelse
                (K =:= "i32-vec") orelse
                (K =:= "f32-vec") orelse
                (K =:= "u8-vec")) of
                true -> true;
                false -> xa_air_opt_licm_pvec_kind_p(al_cdr(Facts))
            end;
            false -> xa_air_opt_licm_pvec_kind_p(al_cdr(Facts))
        end
    end.

%% True when `l.tc.load` reads the immutable process-wide `sandbox` slot.
xa_air_opt_licm_sandbox_tc_p(Op, Args) ->
    ((Op =:= "l.tc.load") andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        (al_car(al_nth(1, Args)) =:= 'imm-sym') andalso
        (al_str(al_nth(1, al_nth(1, Args))) =:= "sandbox")).

%% True when `l.load` reads an immutable length word: offset 3 (+8 untagged) of a `val` with proven packed-vector
%% kind, or offset 6 (+8 under the string tag) of a `val` with proven string kind.
xa_air_opt_licm_vec_len_args_p(Args, Valtbl) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case al_pairp(al_cdr(Args)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(Args))) of
                        true ->
                            case (al_car(al_nth(0, Args)) =:= 'imm-type') of
                                true ->
                                    case (al_str(al_nth(1, al_nth(0, Args))) =:= "i64") of
                                        true ->
                                            case al_truthy(xa_air_opt_licm_var_p(al_nth(1, Args))) of
                                                true ->
                                                    case (al_car(al_nth(2, Args)) =:= 'imm-i') of
                                                        true ->
                                                            case is_number(al_nth(1, al_nth(2, Args))) of
                                                                true ->
                                                                    begin
                                                                        Off = al_nth(1, al_nth(2, Args)),
                                                                        Facts = xa_air_opt_licm_facts_of(al_nth(1, al_nth(1, Args)), Valtbl),
                                                                        case (Off =:= 3) of
                                                                            true -> xa_air_opt_licm_pvec_kind_p(Facts);
                                                                            false -> case (Off =:= 6) of
                                                                                true -> xa_air_opt_licm_str_kind_p(Facts);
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
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when an AIR fact list proves a string (whose +8 length word never changes once the object is a string).
xa_air_opt_licm_str_kind_p(Facts) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Facts)) andalso
            (al_car(al_car(Facts)) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Facts))) andalso
            (al_nth(1, al_car(Facts)) =:= "string")) of
            true -> true;
            false -> xa_air_opt_licm_str_kind_p(al_cdr(Facts))
        end
    end.

%% Classifies an opcode as 'pure, 'div (traps only on a zero divisor), 'load (may fault), 'tc-load or nil.
xa_air_opt_licm_op_class(Op) ->
    case al_truthy(xa_air_opt_licm_str_in_p(Op, xa_air_opt_licm_pure_ops())) of
        true -> pure;
        false -> case ((Op =:= "l.sdiv") orelse (Op =:= "l.udiv") orelse (Op =:= "l.srem") orelse (Op =:= "l.urem")) of
            true -> 'div';
            false -> case ((Op =:= "l.load") orelse (Op =:= "l.load.imm")) of
                true -> load;
                false -> case (Op =:= "l.tc.load") of
                    true -> 'tc-load';
                    false -> nil
                end
            end
        end
    end.

%% Free re-tags that cost no machine work; like constants they move only to feed another hoisted instruction.
xa_air_opt_licm_free_op_p(Op) ->
    ((Op =:= "h.const") orelse (Op =:= "l.val.bits") orelse (Op =:= "l.fix.word")).

%% True when an operand is an SSA variable reference.
xa_air_opt_licm_var_p(Opnd) ->
    ((is_list(Opnd) andalso Opnd =/= []) andalso (al_car(Opnd) =:= var)).

%% True when an operand list holds no SSA variable reference (an all-immediate constant computation).
xa_air_opt_licm_no_vars_p(Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_opt_licm_var_p(al_car(Args))) of
            true -> nil;
            false -> xa_air_opt_licm_no_vars_p(al_cdr(Args))
        end
    end.

%% Bit mask of an integer type narrower than 64 bits, 0 for `i64` (full width) and -1 for any other type.
xa_air_opt_licm_width_mask(Dty) ->
    case (Dty =:= "i8") of
        true -> 255;
        false -> case (Dty =:= "i16") of
            true -> 65535;
            false -> case (Dty =:= "i32") of
                true -> 4294967295;
                false -> case (Dty =:= "i64") of
                    true -> 0;
                    false -> -1
                end
            end
        end
    end.

%% True when the divisor operand of a `dty` division is an integer immediate that stays non-zero after truncation
%% to the `dty` width (so `(i 256)` divides an `i8` by zero and is rejected). Non-integer types, float immediates
%% and narrow-type immediates outside +-2^32 are conservatively rejected.
xa_air_opt_licm_nonzero_imm_p(Opnd, Dty) ->
    Mask = xa_air_opt_licm_width_mask(Dty),
    N = case ((is_list(Opnd) andalso Opnd =/= []) andalso
        (al_car(Opnd) =:= 'imm-i') andalso
        al_pairp(al_cdr(Opnd))) of
        true -> al_nth(1, Opnd);
        false -> nil
    end,
    case ((not is_number(N)) orelse is_float(N) orelse (Mask =:= -1)) of
        true -> nil;
        false -> case (Mask =:= 0) of
            true -> (not (N == 0));
            false -> case ((N < -4294967296) orelse (N > 4294967296)) of
                true -> nil;
                false -> (not ((N band Mask) =:= 0))
            end
        end
    end.

%% True when an item list (attributes, facts) contains a bare or keyed entry named `key`.
xa_air_opt_licm_tag_p(Items, Key) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> nil;
        false -> case (al_str(case al_pairp(al_car(Items)) of
            true -> al_car(al_car(Items));
            false -> al_car(Items)
        end) =:= Key) of
            true -> true;
            false -> xa_air_opt_licm_tag_p(al_cdr(Items), Key)
        end
    end.

%% Fact list of an SSA value from the value table, or nil.
xa_air_opt_licm_facts_of(Vn, Valtbl) ->
    E = case (Valtbl =:= nil orelse Valtbl =:= []) of
        true -> nil;
        false -> maps:get(Vn, Valtbl, nil)
    end,
    case (is_list(E) andalso E =/= []) of
        true -> al_nth(2, E);
        false -> nil
    end.

%% Type of an SSA value from the value table, or nil.
xa_air_opt_licm_type_of(Vn, Valtbl) ->
    E = case (Valtbl =:= nil orelse Valtbl =:= []) of
        true -> nil;
        false -> maps:get(Vn, Valtbl, nil)
    end,
    case (is_list(E) andalso E =/= []) of
        true -> al_nth(1, E);
        false -> nil
    end.

%% True when every fact of `need` also appears in `have` (structural equality).
xa_air_opt_licm_facts_sub_p(Need, Have) ->
    case (Need =:= nil orelse Need =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_opt_list_has_eq_p(Have, al_car(Need))) of
            true -> xa_air_opt_licm_facts_sub_p(al_cdr(Need), Have);
            false -> nil
        end
    end.

%% True when a fact list proves its value a non-pointer word (fixnum, or tag 0 / tag 7 immediate).
xa_air_opt_licm_nonptr_facts_p(Facts) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> case (al_car(Facts) =:= "fix") of
            true -> true;
            false -> case (al_car(Facts) =:= ["tag", 0]) of
                true -> true;
                false -> case (al_car(Facts) =:= ["tag", 7]) of
                    true -> true;
                    false -> xa_air_opt_licm_nonptr_facts_p(al_cdr(Facts))
                end
            end
        end
    end.

%% Fresh name `base` + `sfx` + n (n >= 0) not present in valtbl or the `taken` map.
% -spec xa_air_opt_licm_fresh(any(), any(), integer(), any(), any()) -> any().
xa_air_opt_licm_fresh(Base, Sfx, N, Valtbl, Taken) ->
    Cand = (Base ++ (Sfx ++ al_str(N))),
    case (maps:is_key(Cand, Valtbl) orelse maps:is_key(Cand, Taken)) of
        true -> xa_air_opt_licm_fresh(Base, Sfx, al_wrap((N + 1)), Valtbl, Taken);
        false -> Cand
    end.

%% Fresh block name `pfx` + n not present in the block-name index.
% -spec xa_air_opt_licm_fresh_blk(any(), integer(), any()) -> any().
xa_air_opt_licm_fresh_blk(Pfx, N, Blkidx) ->
    Cand = (Pfx ++ al_str(N)),
    case maps:is_key(Cand, Blkidx) of
        true -> xa_air_opt_licm_fresh_blk(Pfx, al_wrap((N + 1)), Blkidx);
        false -> Cand
    end.

%% True when an instruction defines a word that is never a heap pointer: `l.fix.word`, or `h.const` of an integer
%% or nil immediate.
xa_air_opt_licm_nonptr_def_p(Op, Args) ->
    case (Op =:= "l.fix.word") of
        true -> true;
        false -> case (Op =:= "h.const") of
            true -> A = case (is_list(Args) andalso Args =/= []) of
                true -> al_car(Args);
                false -> nil
            end,
            ((is_list(A) andalso A =/= []) andalso
                ((al_car(A) =:= 'imm-i') orelse (al_car(A) =:= 'imm-nil')));
            false -> nil
        end
    end.

%% True when some id in a successor list is at or before block `b` (every CFG cycle has such an edge).
% -spec xa_air_opt_licm_any_le_p(any(), integer()) -> any().
xa_air_opt_licm_any_le_p(Ss, B) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> nil;
        false -> case (al_car(Ss) =< B) of
            true -> true;
            false -> xa_air_opt_licm_any_le_p(al_cdr(Ss), B)
        end
    end.

%% Cheap necessary condition for a natural loop: some terminator edge retreats in block order.
% -spec xa_air_opt_licm_has_retreat_p(any(), integer(), integer(), any()) -> any().
xa_air_opt_licm_has_retreat_p(Blocks, B, Nb, Blkidx) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_licm_any_le_p(xa_air_opt_blk_succs_opt(al_at(Blocks, B), Blkidx, nil), B)) of
            true -> true;
            false -> xa_air_opt_licm_has_retreat_p(Blocks, al_wrap((B + 1)), Nb, Blkidx)
        end
    end.

%% Adds the backedges `b -> s` (s dominates b) of one block to the header -> latches map.
xa_air_opt_licm_be_succs(Ss, B, Idom, Hm) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Hm;
        false -> case al_truthy(xa_air_v_dom_p(al_car(Ss), B, Idom)) of
            true -> H = al_car(Ss),
            xa_air_opt_licm_be_succs(al_cdr(Ss), B, Idom, al_put(Hm, H, al_cons(B, maps:get(H, Hm, nil))));
            false -> xa_air_opt_licm_be_succs(al_cdr(Ss), B, Idom, Hm)
        end
    end.

%% Collects the header -> latches map over all reachable blocks in RPO.
xa_air_opt_licm_backedges(Rpo, Blocks, Blkidx, Idom, Hm) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Hm;
        false ->
            B = al_car(Rpo),
            xa_air_opt_licm_backedges(
                al_cdr(Rpo),
                Blocks,
                Blkidx,
                Idom,
                xa_air_opt_licm_be_succs(xa_air_opt_blk_succs_opt(al_at(Blocks, B), Blkidx, nil), B, Idom, Hm)
            )
    end.

%% Loop headers in reverse RPO, so inner loops are processed before the loops that contain them.
xa_air_opt_licm_headers(Rpo, Hm, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Acc;
        false -> case maps:is_key(al_car(Rpo), Hm) of
            true -> xa_air_opt_licm_headers(al_cdr(Rpo), Hm, al_cons(al_car(Rpo), Acc));
            false -> xa_air_opt_licm_headers(al_cdr(Rpo), Hm, Acc)
        end
    end.

%% Pushes the reachable predecessors of a block onto a worklist.
xa_air_opt_licm_push_preds(Ps, Rn, Wl) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Wl;
        false -> case maps:is_key(al_car(Ps), Rn) of
            true -> xa_air_opt_licm_push_preds(al_cdr(Ps), Rn, al_cons(al_car(Ps), Wl));
            false -> xa_air_opt_licm_push_preds(al_cdr(Ps), Rn, Wl)
        end
    end.

%% Grows a loop body backwards from its latches, stopping at blocks already in the body (the header first).
xa_air_opt_licm_body_wl(Wl, Body, PredsM, Rn) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Body;
        false -> case maps:is_key(al_car(Wl), Body) of
            true -> xa_air_opt_licm_body_wl(al_cdr(Wl), Body, PredsM, Rn);
            false -> B = al_car(Wl),
            xa_air_opt_licm_body_wl(
                xa_air_opt_licm_push_preds(maps:get(B, PredsM, nil), Rn, al_cdr(Wl)),
                al_put(Body, B, true),
                PredsM,
                Rn
            )
        end
    end.

%% Body blocks in RPO order.
xa_air_opt_licm_body_order(Rpo, Body, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Rpo), Body) of
            true -> xa_air_opt_licm_body_order(al_cdr(Rpo), Body, al_cons(al_car(Rpo), Acc));
            false -> xa_air_opt_licm_body_order(al_cdr(Rpo), Body, Acc)
        end
    end.

%% Predecessors of the header that lie outside the loop body (reachable or not).
xa_air_opt_licm_outside_preds(Ps, Body, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case maps:is_key(al_car(Ps), Body) of
            true -> xa_air_opt_licm_outside_preds(al_cdr(Ps), Body, Acc);
            false -> xa_air_opt_licm_outside_preds(al_cdr(Ps), Body, al_cons(al_car(Ps), Acc))
        end
    end.

%% Folds one opcode into a loop summary `(sp mem bar call)`: safepoint/alloc, memory write/call/volatile, region
%% barrier, and any call (including the safepoint-free raw C calls, which still clobber every caller-saved register).
%% A three-element summary (the counted-loop pass's) reads its missing `call` slot as nil.
xa_air_opt_licm_sum_op(Op, Sum) ->
    Info = xa_air_op_info(Op),
    Call = case al_nth(3, Sum) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((al_len(Op) >= 4) andalso
                (al_at(Op, 0) =:= 99) andalso
                (al_at(Op, 1) =:= 97) andalso
                (al_at(Op, 2) =:= 108) andalso
                (al_at(Op, 3) =:= 108))
    end,
    case (Info =:= nil orelse Info =:= []) of
        true -> [al_nth(0, Sum), al_nth(1, Sum), true, Call];
        false ->
            Eff = al_nth(4, Info),
            Fl = al_nth(5, Info),
            Sp = ((not ((Fl band 1) =:= 0)) orelse (not ((Eff band 28) =:= 0))),
            Mem = ((not ((Eff band 130) =:= 0)) orelse (not ((Fl band 514) =:= 0))),
            Bar = (not ((Fl band 480) =:= 0)),
            [
                case Sp of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> al_nth(0, Sum) end,
                case Mem of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> al_nth(1, Sum) end,
                case Bar of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> al_nth(2, Sum) end,
                Call
            ]
    end.

%% Folds every instruction of one block into a loop summary (`rt_w1d_hash_seed` is an inline pure read).
% -spec xa_air_opt_licm_sum_insts(any(), integer(), integer(), any()) -> any().
xa_air_opt_licm_sum_insts(Insts, I, N, Sum) ->
    case (I >= N) of
        true -> Sum;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            xa_air_opt_licm_sum_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((Op =:= "call.rt") andalso
                    (xa_air_v_callee_name(xa_air_inst_args(Ins)) =:= "rt_w1d_hash_seed")) of
                    true -> Sum;
                    false -> xa_air_opt_licm_sum_op(Op, Sum)
                end
            )
    end.

%% Summary `(sp mem bar call hot-call)` of all loop body blocks; a terminator with effects counts as a barrier, and
%% `hot-call` marks a call outside the `cold` blocks (whose calls save the caller-saved registers around themselves).
xa_air_opt_licm_summary(Bids, Bm, Blocks, Sum) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Sum;
        false ->
            B = al_car(Bids),
            Insts = maps:get(B, Bm, nil),
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Tinfo = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_op_info(xa_air_opt_licm_opstr(xa_air_term_op(Term)))
            end,
            Tbar = ((Tinfo =:= nil orelse Tinfo =:= []) orelse (not (al_nth(4, Tinfo) =:= 0))),
            S1 = xa_air_opt_licm_sum_insts(
                Insts,
                0,
                al_len(Insts),
                [al_nth(0, Sum), al_nth(1, Sum), al_nth(2, Sum), nil]
            ),
            Hot = case al_nth(4, Sum) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(al_nth(3, S1)) of
                        true ->
                            (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold")));
                        false -> nil
                    end
            end,
            xa_air_opt_licm_summary(
                al_cdr(Bids),
                Bm,
                Blocks,
                [
                    al_nth(0, S1),
                    al_nth(1, S1),
                    case Tbar of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> al_nth(2, S1) end,
                    case al_nth(3, Sum) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            al_nth(3, S1)
                    end,
                    Hot
                ]
            )
    end.

%% Edge-argument lists of every `blk-ref` / `sw-arm` operand of a terminator that targets block `hname`.
xa_air_opt_licm_refs_to(Args, Hname, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            A = al_car(Args),
            R = case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'blk-ref')) of
                true -> A;
                false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'sw-arm')) of
                    true -> al_nth(2, A);
                    false -> nil
                end
            end,
            case ((is_list(R) andalso R =/= []) andalso
                (al_car(R) =:= 'blk-ref') andalso
                (al_nth(1, R) =:= Hname)) of
                true -> xa_air_opt_licm_refs_to(al_cdr(Args), Hname, al_cons(al_nth(2, R), Acc));
                false -> xa_air_opt_licm_refs_to(al_cdr(Args), Hname, Acc)
            end
    end.

%% Edge-argument lists of every edge from the blocks `bids` into the header `hname`.
xa_air_opt_licm_edge_args(Bids, Blocks, Hname, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Acc;
        false ->
            Term = xa_air_blk_term(al_at(Blocks, al_car(Bids))),
            xa_air_opt_licm_edge_args(
                al_cdr(Bids),
                Blocks,
                Hname,
                case (Term =:= nil orelse Term =:= []) of
                    true -> Acc;
                    false -> xa_air_opt_licm_refs_to(xa_air_term_args(Term), Hname, Acc)
                end
            )
    end.

%% True when argument `k` of every edge-argument list is exactly the variable `pname`.
% -spec xa_air_opt_licm_all_pass_p(any(), integer(), any()) -> any().
xa_air_opt_licm_all_pass_p(ArgLists, K, Pname) ->
    case (ArgLists =:= nil orelse ArgLists =:= []) of
        true -> true;
        false -> case (al_nth(K, al_car(ArgLists)) =:= [var, Pname]) of
            true -> xa_air_opt_licm_all_pass_p(al_cdr(ArgLists), K, Pname);
            false -> nil
        end
    end.

%% True when argument `k` of every edge-argument list equals the operand `x`.
% -spec xa_air_opt_licm_all_same_p(any(), integer(), any()) -> any().
xa_air_opt_licm_all_same_p(ArgLists, K, X) ->
    case (ArgLists =:= nil orelse ArgLists =:= []) of
        true -> true;
        false -> case (al_nth(K, al_car(ArgLists)) =:= X) of
            true -> xa_air_opt_licm_all_same_p(al_cdr(ArgLists), K, X);
            false -> nil
        end
    end.

%% Maps each header parameter that every latch passes back unchanged to its preheader value: the variable on every
%% preheader edge (same type, facts holding at `pre`), or the parameter itself for a new entry preheader.
% -spec xa_air_opt_licm_inv_params(any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_licm_inv_params(Params, K, LatchArgs, PreArgs, EntryP, Pre, Blocks, Blkidx, PredsM, Idom, Valtbl, Ps) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Ps;
        false ->
            P = al_car(Params),
            Pn = al_nth(0, P),
            Pass = xa_air_opt_licm_all_pass_p(LatchArgs, K, Pn),
            X = case (not al_truthy(Pass)) of
                true -> nil;
                false -> case al_truthy(EntryP) of
                    true -> [var, Pn];
                    false -> case (PreArgs =:= nil orelse PreArgs =:= []) of
                        true -> nil;
                        false -> al_nth(K, al_car(PreArgs))
                    end
                end
            end,
            Ok = case (not (X =:= nil orelse X =:= [])) of
                true ->
                    case EntryP of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(xa_air_opt_licm_var_p(X)) of
                                true ->
                                    case al_truthy(xa_air_opt_licm_all_same_p(PreArgs, K, X)) of
                                        true ->
                                            case (xa_air_opt_licm_type_of(al_nth(1, X), Valtbl) =:= al_nth(1, P)) of
                                                true ->
                                                    xa_air_opt_licm_facts_at_pre_p(
                                                        al_nth(2, P),
                                                        al_nth(1, X),
                                                        Pre,
                                                        Blocks,
                                                        Blkidx,
                                                        PredsM,
                                                        Idom,
                                                        Valtbl
                                                    );
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            xa_air_opt_licm_inv_params(
                al_cdr(Params),
                al_wrap((K + 1)),
                LatchArgs,
                PreArgs,
                EntryP,
                Pre,
                Blocks,
                Blkidx,
                PredsM,
                Idom,
                Valtbl,
                case al_truthy(Ok) of
                    true -> al_put(Ps, Pn, X);
                    false -> Ps
                end
            )
    end.

%% Loop context: (vec body hoist-overrides param-subst valtbl blocks sp mem jump-p merged blkidx call hot-call), where
%% `merged` maps every hoisted duplicate merged so far (section 6b) to the operand of the copy that replaced it, `call`
%% marks a loop with any call and `hot-call` one with a call outside its `cold` blocks.
%% Loop context with optional immutable-string in-bounds context `cstr-cx` (`(cons ib-m slen-m)`).
xa_air_opt_licm_mk_cx_ex(Body, Ovr, Ps, Valtbl, Blocks, Sp, Mem, JumpP, Merged, Blkidx, Call, HotCall, CstrCx) ->
    al_vec([Body, Ovr, Ps, Valtbl, Blocks, Sp, Mem, JumpP, Merged, Blkidx, Call, HotCall, CstrCx]).

xa_air_opt_licm_mk_cx(Body, Ovr, Ps, Valtbl, Blocks, Sp, Mem, JumpP, Merged, Blkidx, Call, HotCall) ->
    al_vec([Body, Ovr, Ps, Valtbl, Blocks, Sp, Mem, JumpP, Merged, Blkidx, Call, HotCall, nil]).

%% Name `vn` resolved through the merged-duplicate map (at most 64 hops, as xa-air-opt-subst-resolve).
% -spec xa_air_opt_licm_resolve(any(), any(), integer()) -> any().
xa_air_opt_licm_resolve(Vn, Merged, K) ->
    case ((K >= 64) orelse (not maps:is_key(Vn, Merged))) of
        true -> Vn;
        false -> xa_air_opt_licm_resolve(al_nth(1, maps:get(Vn, Merged, nil)), Merged, al_wrap((K + 1)))
    end.

%% True when a block parameter list declares `vn`.
xa_air_opt_licm_param_has_p(Params, Vn) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> nil;
        false -> case (al_nth(0, al_car(Params)) =:= Vn) of
            true -> true;
            false -> xa_air_opt_licm_param_has_p(al_cdr(Params), Vn)
        end
    end.

%% Validated definition site `(blk inst-or-nil)` of `vn`: the value-table coordinates, accepted only when the
%% parameter list or instruction found there in the original blocks really defines `vn`; nil otherwise.
xa_air_opt_licm_site(Vn, Valtbl, Blocks) ->
    E = case (Valtbl =:= nil orelse Valtbl =:= []) of
        true -> nil;
        false -> maps:get(Vn, Valtbl, nil)
    end,
    case (not ((is_list(E) andalso E =/= []) andalso
        is_number(al_nth(3, E)) andalso
        is_number(al_nth(4, E)) andalso
        (al_nth(3, E) >= 0) andalso
        (al_nth(3, E) < al_len(Blocks)))) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, al_nth(3, E)),
            I = al_nth(4, E),
            case (I < 0) of
                true -> case al_truthy(xa_air_opt_licm_param_has_p(xa_air_blk_params(Blk), Vn)) of
                    true -> [al_nth(3, E), nil];
                    false -> nil
                end;
                false -> case (I >= al_len(xa_air_blk_insts(Blk))) of
                    true -> nil;
                    false -> Ins = al_at(xa_air_blk_insts(Blk), I),
                    case al_truthy(xa_air_opt_licm_param_has_p(xa_air_inst_dsts(Ins), Vn)) of
                        true -> [al_nth(3, E), Ins];
                        false -> nil
                    end
                end
            end
    end.

%% Defining block of `vn`: the preheader it was hoisted into, else its validated site, else nil (loop variant).
xa_air_opt_licm_dblk(Vn, Cx) ->
    case maps:is_key(Vn, al_at(Cx, 1)) of
        true -> maps:get(Vn, al_at(Cx, 1), nil);
        false ->
            Site = xa_air_opt_licm_site(Vn, al_at(Cx, 3), al_at(Cx, 4)),
            case (Site =:= nil orelse Site =:= []) of
                true -> nil;
                false -> al_nth(0, Site)
            end
    end.

%% True when `vn` is defined outside the loop body.
xa_air_opt_licm_outside_p(Vn, Cx) ->
    Db = xa_air_opt_licm_dblk(Vn, Cx),
    (is_number(Db) andalso (not maps:is_key(Db, al_at(Cx, 0)))).

%% True when the instruction defining `vn` yields a non-pointer word (see xa-air-opt-licm-nonptr-def-p).
xa_air_opt_licm_nonptr_vn_p(Vn, Cx) ->
    Site = xa_air_opt_licm_site(Vn, al_at(Cx, 3), al_at(Cx, 4)),
    Ins = case (Site =:= nil orelse Site =:= []) of
        true -> nil;
        false -> al_nth(1, Site)
    end,
    case (not (Ins =:= nil orelse Ins =:= [])) of
        true ->
            xa_air_opt_licm_nonptr_def_p(xa_air_opt_licm_opstr(xa_air_inst_op(Ins)), xa_air_inst_args(Ins));
        false -> nil
    end.

%% Rewrites one operand through the merged-duplicate and invariant-parameter maps, or returns 'no when it is not
%% loop invariant.
xa_air_opt_licm_map_opnd(A, Cx, Sel) ->
    case (not al_truthy(xa_air_opt_licm_var_p(A))) of
        true -> A;
        false ->
            Vn0 = al_nth(1, A),
            Merged = al_at(Cx, 8),
            Vn = case (al_len(Merged) =:= 0) of
                true -> Vn0;
                false -> xa_air_opt_licm_resolve(Vn0, Merged, 0)
            end,
            A1 = case (Vn =:= Vn0) of
                true -> A;
                false -> [var, Vn]
            end,
            Ps = al_at(Cx, 2),
            case maps:is_key(Vn, Ps) of
                true -> maps:get(Vn, Ps, nil);
                false -> case maps:is_key(Vn, Sel) of
                    true -> A1;
                    false -> case al_truthy(xa_air_opt_licm_outside_p(Vn, Cx)) of
                        true -> A1;
                        false -> no
                    end
                end
            end
    end.

%% Rewrites an operand list for the preheader, or returns 'no when any operand varies inside the loop.
xa_air_opt_licm_map_args(Args, Cx, Sel, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = xa_air_opt_licm_map_opnd(al_car(Args), Cx, Sel),
            case (M =:= no) of
                true -> no;
                false -> xa_air_opt_licm_map_args(al_cdr(Args), Cx, Sel, al_cons(M, Acc))
            end
    end.

%% True when every `len-of` fact names a value available in the preheader.
xa_air_opt_licm_facts_ok_p(Facts, Cx, Sel) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Facts)) andalso (al_car(al_car(Facts)) =:= "len-of")) of
            true -> Vn = al_nth(1, al_car(Facts)),
            case (maps:is_key(Vn, Sel) orelse
                (al_truthy(xa_air_opt_licm_outside_p(Vn, Cx)) andalso (not maps:is_key(Vn, al_at(Cx, 2))))) of
                true -> xa_air_opt_licm_facts_ok_p(al_cdr(Facts), Cx, Sel);
                false -> nil
            end;
            false -> xa_air_opt_licm_facts_ok_p(al_cdr(Facts), Cx, Sel)
        end
    end.

%% True when an operand of type `val` is a proven non-pointer, so its raw bits survive a moving GC.
xa_air_opt_licm_stable_p(Orig, Mapped, Cx) ->
    Valtbl = al_at(Cx, 3),
    case (not al_truthy(xa_air_opt_licm_var_p(Mapped))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not (xa_air_opt_licm_type_of(al_nth(1, Mapped), Valtbl) =:= "val")) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_opt_licm_nonptr_vn_p(al_nth(1, Mapped), Cx) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_air_opt_licm_nonptr_vn_p(al_nth(1, Orig), Cx) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(al_nth(1, Orig), Valtbl)) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(al_nth(1, Mapped), Valtbl))
                                    end
                            end
                    end
            end
    end.

%% True when every original/mapped operand pair is GC-stable (see xa-air-opt-licm-stable-p).
xa_air_opt_licm_all_stable_p(Origs, Mapped, Cx) ->
    case (Origs =:= nil orelse Origs =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_opt_licm_stable_p(al_car(Origs), al_car(Mapped), Cx)) of
            true -> xa_air_opt_licm_all_stable_p(al_cdr(Origs), al_cdr(Mapped), Cx);
            false -> nil
        end
    end.

%% True when the opcode class and loop summary allow executing the instruction once in the preheader.
xa_air_opt_licm_class_ok_p(Cls, Args, Dty, Cx, PrefixOk) ->
    case (Cls =:= pure) of
        true -> true;
        false -> case (Cls =:= 'div') of
            true -> case (is_list(Args) andalso Args =/= []) of
                true ->
                    case al_pairp(al_cdr(Args)) of
                        true ->
                            xa_air_opt_licm_nonzero_imm_p(al_nth(1, Args), Dty);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case (Cls =:= load) of
                true -> case al_truthy(PrefixOk) of
                    true ->
                        case al_truthy(al_at(Cx, 7)) of
                            true ->
                                ((not al_truthy(al_at(Cx, 5))) andalso (not al_truthy(al_at(Cx, 6))));
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% The preheader copy of a loop-invariant instruction (operands rewritten through invariant parameters), or nil.
%% The cheap destination test runs before the opcode classification.
xa_air_opt_licm_cand(Ins, Cx, Sel, PrefixOk) ->
    Dsts = xa_air_inst_dsts(Ins),
    D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
        true -> al_car(Dsts);
        false -> nil
    end,
    Dty = case (is_list(D0) andalso D0 =/= []) of
        true -> al_nth(1, D0);
        false -> nil
    end,
    case ((not is_list(Dty)) orelse
        (Dty =:= "b1") orelse
        ((Dty =:= "ptr") andalso al_truthy(al_at(Cx, 5)))) of
        true -> nil;
        false ->
            xa_air_opt_licm_cand_op(
                Ins,
                Dsts,
                Dty,
                xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
                Cx,
                Sel,
                PrefixOk
            )
    end.

%% Second half of xa-air-opt-licm-cand for a single-result, non-`b1` instruction with opcode string `op`.
%% Also hoists `(l.tc.load i64 sandbox)` when the loop has no non-nogc calls (so sandbox mode cannot toggle),
%% and immutable length words (xa-air-opt-licm-vec-len-args-p) of invariant packed vectors and strings: from the
%% header's load prefix, or from any block of a loop without calls outside its cold blocks (across a hot call the
%% moved length would only trade the load from the object for a reload of its spill slot).
xa_air_opt_licm_cand_op(Ins, Dsts, Dty, Op, Cx, Sel, PrefixOk) ->
    Cls = xa_air_opt_licm_op_class(Op),
    Args = xa_air_inst_args(Ins),
    HsP = ((Op =:= "call.rt") andalso
        (Dty =:= "i64") andalso
        (xa_list_len(Args) =:= 1) andalso
        (xa_air_v_callee_name(Args) =:= "rt_w1d_hash_seed")),
    SbP = case (not al_truthy(al_at(Cx, 5))) of
        true ->
            case (Cls =:= 'tc-load') of true -> xa_air_opt_licm_sandbox_tc_p(Op, Args); false -> nil end;
        false -> nil
    end,
    VlP = case (Op =:= "l.load") of
        true ->
            case (Dty =:= "i64") of
                true ->
                    case al_truthy(xa_air_opt_licm_vec_len_args_p(Args, al_at(Cx, 3))) of
                        true ->
                            ((not al_truthy(al_at(Cx, 11))) orelse
                                ((xa_list_len(Args) =:= 3) andalso
                                    (xa_air_v_op_tag(al_nth(2, Args)) =:= 'imm-i') andalso
                                    (xa_air_v_op_arg1(al_nth(2, Args)) =:= 6)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    ClxP = case (Op =:= "l.loadx") of
        true ->
            case (Dty =:= "i8") of
                true ->
                    case (not al_truthy(xa_air_opt_licm_tag_p(xa_air_inst_attrs(Ins), "volatile"))) of
                        true ->
                            xa_air_opt_licm_cstr_loadx_ok_p(Args, Cx);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case (((Cls =:= nil orelse Cls =:= []) andalso (not al_truthy(HsP)) andalso (not al_truthy(ClxP))) orelse
        ((not al_truthy(HsP)) andalso
            (not al_truthy(SbP)) andalso
            (not al_truthy(VlP)) andalso
            (not al_truthy(ClxP)) andalso
            (not al_truthy(xa_air_opt_licm_class_ok_p(Cls, Args, Dty, Cx, PrefixOk)))) orelse
        (not al_truthy(xa_air_opt_licm_facts_ok_p(xa_air_inst_facts(Ins), Cx, Sel)))) of
        true -> nil;
        false ->
            Nargs = xa_air_opt_licm_map_args(Args, Cx, Sel, nil),
            case (Nargs =:= no) of
                true -> nil;
                false -> case (al_truthy(VlP) andalso
                    (not al_truthy(xa_air_opt_licm_vec_len_args_p(Nargs, al_at(Cx, 3)))) andalso
                    (not maps:is_key(al_nth(1, al_nth(1, Args)), al_at(Cx, 2)))) of
                    true -> nil;
                    false -> case ((not al_truthy(HsP)) andalso
                        (not al_truthy(SbP)) andalso
                        (not al_truthy(VlP)) andalso
                        (not al_truthy(ClxP)) andalso
                        al_truthy(al_at(Cx, 5)) andalso
                        (not (Dty =:= "val")) andalso
                        (not al_truthy(xa_air_opt_licm_all_stable_p(Args, Nargs, Cx)))) of
                        true -> nil;
                        false -> xa_air_mk_inst(
                            Dsts,
                            xa_air_inst_op(Ins),
                            Nargs,
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        )
                    end
                end
            end
    end.

%% True when an instruction cannot fault or have effects, so a later header load may still be hoisted past it.
xa_air_opt_licm_prefix_safe_p(Ins) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    Info = xa_air_op_info(Op),
    ((not (Info =:= nil orelse Info =:= [])) andalso
        (al_nth(4, Info) =:= 0) andalso
        (not (xa_air_opt_licm_op_class(Op) =:= load))).

%% Walks one body block's instructions, collecting preheader copies of invariant instructions in order.
%% State `st` is (list sel-rev sel-set want-set late-set); `skip-p` marks a cold block (only constant computations
%% considered). `want-set` collects the `f64` constants that move on their own (xa-air-opt-licm-fconst-p) out of a
%% non-cold block of a loop without calls or safepoints, `late-set` the length loads moved from outside the header's
%% load prefix; both kinds are optional under the register budget (xa-air-opt-licm-budget).
% -spec xa_air_opt_licm_sel_insts(any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_licm_sel_insts(Insts, I, N, Cx, St, PrefixOk, SkipP) ->
    case (I >= N) of
        true -> St;
        false ->
            Ins = al_at(Insts, I),
            ConstP = xa_air_opt_licm_no_vars_p(xa_air_inst_args(Ins)),
            C = case (al_truthy(SkipP) andalso (not al_truthy(ConstP))) of
                true -> nil;
                false -> xa_air_opt_licm_cand(Ins, Cx, al_nth(1, St), PrefixOk)
            end,
            Dn = case (C =:= nil orelse C =:= []) of
                true -> nil;
                false -> al_nth(0, al_car(xa_air_inst_dsts(Ins)))
            end,
            Want = xa_air_opt_licm_want_p(C, SkipP, Cx),
            Late = ((not (C =:= nil orelse C =:= [])) andalso
                (not al_truthy(PrefixOk)) andalso
                (xa_air_opt_licm_op_class(xa_air_opt_licm_opstr(xa_air_inst_op(C))) =:= load)),
            St1 = case (C =:= nil orelse C =:= []) of
                true -> St;
                false ->
                    [
                        al_cons(C, al_nth(0, St)),
                        al_put(al_nth(1, St), Dn, true),
                        case al_truthy(Want) of
                            true -> al_put(al_nth(2, St), Dn, true);
                            false -> al_nth(2, St)
                        end,
                        case al_truthy(Late) of
                            true -> al_put(al_nth(3, St), Dn, true);
                            false -> al_nth(3, St)
                        end
                    ]
            end,
            Pok = case al_truthy(PrefixOk) of
                true ->
                    case (not (C =:= nil orelse C =:= [])) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_opt_licm_prefix_safe_p(Ins)
                    end;
                false -> nil
            end,
            xa_air_opt_licm_sel_insts(Insts, al_wrap((I + 1)), N, Cx, St1, Pok, SkipP)
    end.

%% True for an `f64` constant materialization `(l.bitcast (type f64) (i bits))`: a two-instruction immediate load on
%% x86-64 (`movabs` + `movq`) that a loop repeats on every iteration unless it moves to the preheader.
xa_air_opt_licm_fconst_p(Ins) ->
    Dsts = xa_air_inst_dsts(Ins),
    case (is_list(Dsts) andalso Dsts =/= []) of
        true ->
            case (al_nth(1, al_car(Dsts)) =:= "f64") of
                true ->
                    case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.bitcast") of
                        true ->
                            xa_air_opt_licm_no_vars_p(xa_air_inst_args(Ins));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Walks the loop body in RPO; only the header starts with an open load prefix.
xa_air_opt_licm_sel_blks(Bids, Hdr, Bm, Blocks, Cx, St) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> St;
        false ->
            B = al_car(Bids),
            Insts = maps:get(B, Bm, nil),
            Cold = xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, B)), "cold"),
            xa_air_opt_licm_sel_blks(
                al_cdr(Bids),
                Hdr,
                Bm,
                Blocks,
                Cx,
                xa_air_opt_licm_sel_insts(Insts, 0, al_len(Insts), Cx, St, (B =:= Hdr), Cold)
            )
    end.

%% Adds the variable operands of an instruction to a name set.
xa_air_opt_licm_add_uses(Args, Need) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Need;
        false -> case al_truthy(xa_air_opt_licm_var_p(al_car(Args))) of
            true -> xa_air_opt_licm_add_uses(al_cdr(Args), al_put(Need, al_nth(1, al_car(Args)), true));
            false -> xa_air_opt_licm_add_uses(al_cdr(Args), Need)
        end
    end.

%% Adds the variables named by `len-of` facts to a name set (a hoisted fact must keep its referent dominating it).
xa_air_opt_licm_add_fact_uses(Facts, Need) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> Need;
        false -> case (al_pairp(al_car(Facts)) andalso
            (al_car(al_car(Facts)) =:= "len-of") andalso
            al_pairp(al_cdr(al_car(Facts)))) of
            true -> xa_air_opt_licm_add_fact_uses(al_cdr(Facts), al_put(Need, al_nth(1, al_car(Facts)), true));
            false -> xa_air_opt_licm_add_fact_uses(al_cdr(Facts), Need)
        end
    end.

%% Cost filter over the selection in reverse order (users before defs): constants and free re-tags stay only when a
%% kept instruction uses them as an operand or `len-of` fact, or when they are wanted on their own (`want`, see
%% xa-air-opt-licm-sel-insts). Loads are never free, since dropping one would let a later kept load move ahead of it.
%% Returns the kept instructions in original order.
xa_air_opt_licm_keep(SelRev, Need, Acc, Want) ->
    case (SelRev =:= nil orelse SelRev =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(SelRev),
            Args = xa_air_inst_args(Ins),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Dn = al_nth(0, al_car(xa_air_inst_dsts(Ins))),
            Free = case (not (xa_air_opt_licm_op_class(Op) =:= load)) of
                true ->
                    case (not (xa_air_opt_licm_op_class(Op) =:= 'tc-load')) of
                        true ->
                            case (al_truthy(xa_air_opt_licm_no_vars_p(Args)) orelse al_truthy(xa_air_opt_licm_free_op_p(Op))) of
                                true ->
                                    (not maps:is_key(Dn, Want));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (al_truthy(Free) andalso (not maps:is_key(Dn, Need))) of
                true -> xa_air_opt_licm_keep(al_cdr(SelRev), Need, Acc, Want);
                false ->
                    xa_air_opt_licm_keep(
                        al_cdr(SelRev),
                        xa_air_opt_licm_add_fact_uses(xa_air_inst_facts(Ins), xa_air_opt_licm_add_uses(Args, Need)),
                        al_cons(Ins, Acc),
                        Want
                    )
            end
    end.

%% Copies the instructions of a block whose single destination is not in the hoisted set.
% -spec xa_air_opt_licm_drop_insts(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_licm_drop_insts(Insts, I, N, Hs, Acc, Changed) ->
    case (I >= N) of
        true ->
            case al_truthy(Changed) of
                true -> xa_air_list_to_vec(lists:reverse(Acc));
                false -> Insts
            end;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Hit = ((is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                maps:is_key(al_nth(0, al_car(Dsts)), Hs)),
            xa_air_opt_licm_drop_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Hs,
                case al_truthy(Hit) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end,
                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Hit end
            )
    end.

%% Removes hoisted instructions from every body block in the block -> instructions map.
xa_air_opt_licm_drop_blks(Bids, Bm, Hs) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Bm;
        false ->
            Insts = maps:get(al_car(Bids), Bm, nil),
            xa_air_opt_licm_drop_blks(
                al_cdr(Bids),
                al_put(Bm, al_car(Bids), xa_air_opt_licm_drop_insts(Insts, 0, al_len(Insts), Hs, nil, nil)),
                Hs
            )
    end.

%% Appends a list to the elements of a vector, returning a new vector.
% -spec xa_air_opt_licm_vec_append(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_licm_vec_append(V, I, N, Tail, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(xa_rev_prepend(Acc, Tail));
        false -> xa_air_opt_licm_vec_append(V, al_wrap((I + 1)), N, Tail, al_cons(al_at(V, I), Acc))
    end.

%% Loop analysis for header `h` (9-arg wrapper without dominator-guard fact recovery).
xa_air_opt_licm_loop_info(H, Hm, PredsM, Rn, Rpo, Bm, Blocks, Blkidx, Valtbl) ->
    xa_air_opt_licm_loop_info_dom(H, Hm, PredsM, Rn, Rpo, nil, Bm, Blocks, Blkidx, Valtbl).

%% Loop analysis for header `h` with dominator tree `idom`: `(body bids pre ps sp mem call hot-call)`.
xa_air_opt_licm_loop_info_dom(H, Hm, PredsM, Rn, Rpo, Idom, Bm, Blocks, Blkidx, Valtbl) ->
    Body = xa_air_opt_licm_body_wl(maps:get(H, Hm, nil), al_put(#{}, H, true), PredsM, Rn),
    Bids = xa_air_opt_licm_body_order(Rpo, Body, nil),
    Outs = xa_air_opt_licm_outside_preds(maps:get(H, PredsM, nil), Body, nil),
    EntryP = (H =:= 0),
    Pre = case al_truthy(EntryP) of
        true -> case (Outs =:= nil orelse Outs =:= []) of
            true -> entry;
            false -> nil
        end;
        false -> case ((is_list(Outs) andalso Outs =/= []) andalso al_null(al_cdr(Outs))) of
            true -> al_car(Outs);
            false -> nil
        end
    end,
    Sum = xa_air_opt_licm_summary(Bids, Bm, Blocks, [nil, nil, nil, nil, nil]),
    Hblk = al_at(Blocks, H),
    Hname = xa_air_blk_name(Hblk),
    LatchArgs = xa_air_opt_licm_edge_args(maps:get(H, Hm, nil), Blocks, Hname, nil),
    PreArgs = case is_number(Pre) of
        true -> xa_air_opt_licm_edge_args([Pre], Blocks, Hname, nil);
        false -> nil
    end,
    Ps = case ((Pre =:= nil orelse Pre =:= []) orelse al_truthy(al_nth(2, Sum))) of
        true -> #{};
        false ->
            xa_air_opt_licm_inv_params(
                xa_air_blk_params(Hblk),
                0,
                LatchArgs,
                PreArgs,
                EntryP,
                Pre,
                Blocks,
                Blkidx,
                PredsM,
                Idom,
                Valtbl,
                #{}
            )
    end,
    [
        Body,
        Bids,
        case al_truthy(al_nth(2, Sum)) of
            true -> nil;
            false -> Pre
        end,
        Ps,
        al_nth(0, Sum),
        al_nth(1, Sum),
        al_nth(3, Sum),
        al_nth(4, Sum)
    ].

%% True when the preheader's terminator is an unconditional `jump` (so its only successor is the header).
xa_air_opt_licm_pre_jump_p(Pre, Blocks) ->
    case (Pre =:= entry) of
        true -> true;
        false -> Term = xa_air_blk_term(al_at(Blocks, Pre)),
        ((not (Term =:= nil orelse Term =:= [])) andalso
            (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "jump"))
    end.

%% True when any instruction in list `xs` references SSA var `vn`.
% local
xa_air_opt_licm_list_uses_p(Xs, Vn) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_licm_args_use_p(xa_air_inst_args(al_car(Xs)), Vn)) of
            true -> true;
            false -> xa_air_opt_licm_list_uses_p(al_cdr(Xs), Vn)
        end
    end.

%% True when operand list `args` mentions SSA var `vn`.
% local
xa_air_opt_licm_args_use_p(Args, Vn) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_air_opt_licm_var_p(al_car(Args))) andalso (al_nth(1, al_car(Args)) =:= Vn)) of
            true -> true;
            false -> xa_air_opt_licm_args_use_p(al_cdr(Args), Vn)
        end
    end.

%% Appends `kept` to preheader vector `pv`, placing it before a final `b1` compare that feeds `blk`'s `br` so
%% backend `cmp + br` fusion is never split by hoisted instructions.
% local
xa_air_opt_licm_append_pre(Pv, Blk, Kept) ->
    N = al_len(Pv),
    Tm = xa_air_blk_term(Blk),
    BrVar = case ((N > 0) andalso
        (not (Tm =:= nil orelse Tm =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "br") andalso
        al_pairp(xa_air_term_args(Tm)) andalso
        al_truthy(xa_air_opt_licm_var_p(al_car(xa_air_term_args(Tm))))) of
        true -> al_nth(1, al_car(xa_air_term_args(Tm)));
        false -> nil
    end,
    Last = case (BrVar =:= nil orelse BrVar =:= []) of
        true -> nil;
        false -> al_at(Pv, al_wrap((N - 1)))
    end,
    Ldsts = case (Last =:= nil orelse Last =:= []) of
        true -> nil;
        false -> xa_air_inst_dsts(Last)
    end,
    KeepLast = ((not (BrVar =:= nil orelse BrVar =:= [])) andalso
        (is_list(Ldsts) andalso Ldsts =/= []) andalso
        al_null(al_cdr(Ldsts)) andalso
        (al_nth(0, al_car(Ldsts)) =:= BrVar) andalso
        (al_str(al_nth(1, al_car(Ldsts))) =:= "b1") andalso
        (not al_truthy(xa_air_opt_licm_list_uses_p(Kept, BrVar)))),
    case al_truthy(KeepLast) of
        true -> xa_air_opt_licm_vec_append(Pv, 0, al_wrap((N - 1)), xa_append_fast(Kept, [Last]), nil);
        false -> xa_air_opt_licm_vec_append(Pv, 0, N, Kept, nil)
    end.

%% Processes one loop. State `gs` is (vec bm overrides entry-hoisted count merged); returns the updated state.
xa_air_opt_licm_one(H, Hm, PredsM, Rn, Rpo, Idom, Blocks, Blkidx, Valtbl, Gs) ->
    Bm = al_at(Gs, 0),
    Dm = al_at(Gs, 1),
    Li = xa_air_opt_licm_loop_info_dom(H, Hm, PredsM, Rn, Rpo, Idom, Bm, Blocks, Blkidx, Valtbl),
    Pre = al_nth(2, Li),
    case (Pre =:= nil orelse Pre =:= []) of
        true -> Gs;
        false ->
            CstrCx = xa_air_opt_licm_cstr_ctx(Pre, al_nth(1, Li), PredsM, Blocks, Bm),
            Cx = xa_air_opt_licm_mk_cx_ex(
                al_nth(0, Li),
                Dm,
                al_nth(3, Li),
                Valtbl,
                Blocks,
                al_nth(4, Li),
                al_nth(5, Li),
                xa_air_opt_licm_pre_jump_p(Pre, Blocks),
                al_at(Gs, 4),
                Blkidx,
                al_nth(6, Li),
                al_nth(7, Li),
                CstrCx
            ),
            St = xa_air_opt_licm_sel_blks(al_nth(1, Li), H, Bm, Blocks, Cx, [nil, #{}, #{}, #{}]),
            Kept = xa_air_opt_licm_keep(al_nth(0, St), #{}, nil, al_nth(2, St)),
            case (Kept =:= nil orelse Kept =:= []) of
                true -> Gs;
                false ->
                    Dd = xa_air_opt_licm_dedupe(Kept, #{}, #{}, #{}, nil),
                    Nomv = case (al_len(Gs) > 5) of
                        true ->
                            case al_truthy(al_at(Gs, 5)) of true -> (not al_truthy(al_at(Cx, 11))); false -> nil end;
                        false -> nil
                    end,
                    Late1 = case al_truthy(Nomv) of
                        true -> xa_air_opt_licm_drop_vl_late(al_nth(0, Dd), al_nth(3, St), al_at(Cx, 3));
                        false -> al_nth(3, St)
                    end,
                    xa_air_opt_licm_commit(
                        Pre,
                        al_nth(1, Li),
                        Dd,
                        xa_air_opt_licm_optional(al_nth(0, Dd), al_nth(2, St), Late1),
                        Bm,
                        Cx,
                        Gs
                    )
            end
    end.

%% Removes immutable vector/string length loads from the optional `late` set in call-free `sv-nomv` loops.
% local
xa_air_opt_licm_drop_vl_late(Insts, Late, Valtbl) ->
    case ((Insts =:= nil orelse Insts =:= []) orelse (al_len(Late) =:= 0)) of
        true -> Late;
        false ->
            Ins = al_car(Insts),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case (is_list(Ds) andalso Ds =/= []) of
                true -> al_nth(0, al_car(Ds));
                false -> nil
            end,
            IsVl = case (not (Dn =:= nil orelse Dn =:= [])) of
                true ->
                    case maps:is_key(Dn, Late) of
                        true ->
                            case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.load") of
                                true ->
                                    xa_air_opt_licm_vec_len_args_p(xa_air_inst_args(Ins), Valtbl);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_opt_licm_drop_vl_late(
                al_cdr(Insts),
                case al_truthy(IsVl) of
                    true -> maps:remove(Dn, Late);
                    false -> Late
                end,
                Valtbl
            )
    end.

%% Names of the optional moves of a deduplicated kept list: the new-kind length loads (`late`) and the wanted `f64`
%% constants (`want`) that no other kept instruction reads (after merging, so a constant whose duplicate is read is
%% not optional), i.e. those the original cost model would have left in the loop.
xa_air_opt_licm_optional(Kept, Want, Late) ->
    Need = xa_air_opt_licm_need_set(Kept, #{}),
    xa_air_opt_licm_optional_loop(
        maps:keys(Want),
        Need,
        case (al_len(Late) =:= 0) of
            true -> #{};
            false -> xa_air_opt_licm_name_set(maps:keys(Late), #{})
        end
    ).

%% Adds every wanted constant not in `need` to the optional set.
xa_air_opt_licm_optional_loop(Ws, Need, Opt) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Opt;
        false -> case maps:is_key(al_car(Ws), Need) of
            true -> xa_air_opt_licm_optional_loop(al_cdr(Ws), Need, Opt);
            false -> xa_air_opt_licm_optional_loop(al_cdr(Ws), Need, al_put(Opt, al_car(Ws), true))
        end
    end.

%% Names read (as operands or `len-of` facts) by the instructions of a list.
xa_air_opt_licm_need_set(Insts, Need) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Need;
        false ->
            xa_air_opt_licm_need_set(
                al_cdr(Insts),
                xa_air_opt_licm_add_fact_uses(
                    xa_air_inst_facts(al_car(Insts)),
                    xa_air_opt_licm_add_uses(xa_air_inst_args(al_car(Insts)), Need)
                )
            )
    end.

%% Applies one loop's budgeted hoist (xa-air-opt-licm-budget over the merged list `dd` of xa-air-opt-licm-dedupe,
%% with the optional names `opt`): drops the moved instructions and their merged duplicates from the body, appends
%% the moved ones to the preheader (or records them for the new entry preheader), points their def-block overrides at
%% it and records the merges.
xa_air_opt_licm_commit(Pre, Bids, Dd, Opt, Bm, Cx, Gs) ->
    Groups = al_nth(2, Dd),
    Opt1 = xa_air_opt_licm_trim_opt(al_nth(0, Dd), Groups, al_nth(1, Dd), Opt, Bids, Bm, Cx),
    Us = xa_air_opt_licm_budget(al_nth(0, Dd), Groups, al_nth(1, Dd), Opt1, Bids, Bm, Cx),
    case (Us =:= nil orelse Us =:= []) of
        true -> Gs;
        false ->
            Names = xa_air_opt_licm_dst_names(Us, Groups, nil),
            Bm1 = xa_air_opt_licm_drop_blks(Bids, Bm, xa_air_opt_licm_name_set(Names, #{})),
            Merged = xa_air_opt_licm_merge_kept(Us, Groups, al_at(Gs, 4)),
            Cnt = al_wrap((al_at(Gs, 3) + xa_list_len(Names))),
            case (Pre =:= entry) of
                true ->
                    al_vec([
                        Bm1,
                        al_at(Gs, 1),
                        Us,
                        Cnt,
                        Merged,
                        case (al_len(Gs) > 5) of
                            true -> al_at(Gs, 5);
                            false -> nil
                        end
                    ]);
                false ->
                    Pv = maps:get(Pre, Bm1, nil),
                    al_vec([
                        al_put(Bm1, Pre, xa_air_opt_licm_append_pre(Pv, al_at(al_at(Cx, 4), Pre), Us)),
                        xa_air_opt_licm_move_names(Names, Pre, al_at(Gs, 1)),
                        al_at(Gs, 2),
                        Cnt,
                        Merged,
                        case (al_len(Gs) > 5) of
                            true -> al_at(Gs, 5);
                            false -> nil
                        end
                    ])
            end
    end.

%% Runs xa-air-opt-licm-one over the headers (inner loops first, the entry loop last).
xa_air_opt_licm_loops(Hdrs, Hm, PredsM, Rn, Rpo, Idom, Blocks, Blkidx, Valtbl, Gs) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> Gs;
        false ->
            xa_air_opt_licm_loops(
                al_cdr(Hdrs),
                Hm,
                PredsM,
                Rn,
                Rpo,
                Idom,
                Blocks,
                Blkidx,
                Valtbl,
                xa_air_opt_licm_one(al_car(Hdrs), Hm, PredsM, Rn, Rpo, Idom, Blocks, Blkidx, Valtbl, Gs)
            )
    end.

%% Initial block -> instructions map.
% !unique: Bm: !map, -> !map
% -spec xa_air_opt_licm_bm_init(any(), integer(), integer(), map()) -> map().
xa_air_opt_licm_bm_init(Blocks, B, Nb, Bm) ->
    case (B >= Nb) of
        true -> Bm;
        false ->
            xa_air_opt_licm_bm_init(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_put(Bm, B, xa_air_blk_insts(al_at(Blocks, B)))
            )
    end.

%% Rebuilds the block vector from the instruction map (blocks whose instructions did not change are reused).
% -spec xa_air_opt_licm_blks_from_bm(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_licm_blks_from_bm(Blocks, B, Nb, Bm, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, B),
            Insts = maps:get(B, Bm, nil),
            Nblk = case (Insts =:= xa_air_blk_insts(Blk)) of
                true -> Blk;
                false ->
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        Insts,
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    )
            end,
            xa_air_opt_licm_blks_from_bm(Blocks, al_wrap((B + 1)), Nb, Bm, al_cons(Nblk, Acc))
    end.

%% Renames the old entry parameters to fresh names: returns `(new-params subst taken)`.
xa_air_opt_licm_rename_params(Params, Valtbl, Taken, Subst, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> [lists:reverse(Acc), Subst, Taken];
        false ->
            P = al_car(Params),
            Pn = al_nth(0, P),
            Nn = xa_air_opt_licm_fresh(Pn, "_lh", 0, Valtbl, Taken),
            xa_air_opt_licm_rename_params(
                al_cdr(Params),
                Valtbl,
                al_put(Taken, Nn, true),
                al_put(Subst, Pn, [var, Nn]),
                al_cons(al_cons(Nn, al_cdr(P)), Acc)
            )
    end.

%% Variable operands passing each entry parameter unchanged (the new preheader's jump arguments).
xa_air_opt_licm_param_vars(Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_licm_param_vars(al_cdr(Params), al_cons([var, al_nth(0, al_car(Params))], Acc))
    end.

%% Creates the entry preheader holding `kept`: the new block 0 takes the function parameters and jumps to the old
%% entry, whose parameters (and every use of them) are renamed. Returns the new block list.
xa_air_opt_licm_entry_pre(Blks, Kept, Blkidx, Valtbl) ->
    Old = al_car(Blks),
    Params = xa_air_blk_params(Old),
    Rn = xa_air_opt_licm_rename_params(Params, Valtbl, #{}, #{}, nil),
    Renamed = xa_air_mk_blk(
        xa_air_blk_id(Old),
        xa_air_blk_name(Old),
        al_nth(0, Rn),
        xa_air_blk_insts(Old),
        xa_air_blk_term(Old),
        xa_air_blk_attrs(Old)
    ),
    Bv = xa_air_list_to_vec(al_cons(Renamed, al_cdr(Blks))),
    Sv = xa_air_opt_apply_subst_blks(Bv, 0, al_len(Bv), al_nth(1, Rn), nil),
    Pname = xa_air_opt_licm_fresh_blk("licm_pre", 0, Blkidx),
    Pterm = xa_air_mk_term(
        "jump",
        [['blk-ref', xa_air_blk_name(Old), xa_air_opt_licm_param_vars(Params, nil)]],
        nil,
        nil
    ),
    Pblk = xa_air_mk_blk(-1, Pname, Params, xa_air_list_to_vec(Kept), Pterm, nil),
    al_cons(Pblk, xa_air_opt_licm_vec_to_list(Sv, al_wrap((al_len(Sv) - 1)), nil)).

%% Converts a vector to a list.
% -spec xa_air_opt_licm_vec_to_list(any(), integer(), any()) -> any().
xa_air_opt_licm_vec_to_list(V, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xa_air_opt_licm_vec_to_list(V, al_wrap((I - 1)), al_cons(al_at(V, I), Acc))
    end.

%% Full analysis and rewrite of a multi-block function known to contain a retreating edge.
xa_air_opt_licm_run(Fn, Blocks, Blkidx, Valtbl) ->
    Nb = al_len(Blocks),
    Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
    PredsM = al_nth(0, Pri),
    Rpo = al_nth(1, Pri),
    Idom = al_nth(2, Pri),
    Hm = xa_air_opt_licm_backedges(Rpo, Blocks, Blkidx, Idom, #{}),
    case (al_len(Hm) =:= 0) of
        true -> Fn;
        false ->
            Rn = xa_air_opt_build_rpo_num(Rpo, 0, #{}),
            Gs = xa_air_opt_licm_loops(
                xa_air_opt_licm_headers(Rpo, Hm, nil),
                Hm,
                PredsM,
                Rn,
                Rpo,
                Idom,
                Blocks,
                Blkidx,
                Valtbl,
                al_vec([
                    xa_air_opt_licm_bm_init(Blocks, 0, Nb, #{}),
                    #{},
                    nil,
                    0,
                    #{},
                    xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "sv-nomv")
                ])
            ),
            case (al_at(Gs, 3) =:= 0) of
                true -> Fn;
                false ->
                    Blks = xa_air_opt_licm_blks_from_bm(Blocks, 0, Nb, al_at(Gs, 0), nil),
                    Blks2 = case al_null(al_at(Gs, 2)) of
                        true -> Blks;
                        false -> xa_air_opt_licm_entry_pre(Blks, al_at(Gs, 2), Blkidx, Valtbl)
                    end,
                    Bv = xa_air_list_to_vec(Blks2),
                    Merged = al_at(Gs, 4),
                    xa_air_opt_rebuild_fn(
                        Fn,
                        case (al_len(Merged) =:= 0) of
                            true -> Bv;
                            false -> xa_air_opt_apply_subst_blks(Bv, 0, al_len(Bv), Merged, nil)
                        end
                    )
            end
    end.

%% Zero-alloc scan for `h.case` in one block's instruction vector.
% local
% -spec xa_air_opt_licm_insts_hcase_p(list(), integer(), integer()) -> boolean().
xa_air_opt_licm_insts_hcase_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Op = xa_air_inst_op(al_at(Insts, I)),
            case ((Op =:= "h.case") orelse (Op =:= 'h.case')) of
                true -> true;
                false -> xa_air_opt_licm_insts_hcase_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% Zero-alloc scan for `h.case` across blocks `b..nb-1` (avoids allocating `iota` list in `xa-air-opt-licm-fn`).
% local
% -spec xa_air_opt_licm_blks_hcase_p(list(), integer(), integer()) -> boolean().
xa_air_opt_licm_blks_hcase_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(begin
            Is = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_licm_insts_hcase_p(Is, 0, al_len(Is))
        end) of
            true -> true;
            false -> xa_air_opt_licm_blks_hcase_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% Public AIR-L LICM entry point: hoists loop-invariant, speculation-safe instructions into loop preheaders.
%% Returns the input function unchanged when nothing moves; skips handler and `h.case` functions entirely.
xa_air_opt_licm_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    Blkidx = xa_air_fn_blkidx(Fn),
    case (Nb =< 1) of
        true -> Fn;
        false -> case (Blkidx =:= nil orelse Blkidx =:= []) of
            true -> Fn;
            false -> case (not al_truthy(xa_air_opt_licm_has_retreat_p(Blocks, 0, Nb, Blkidx))) of
                true -> Fn;
                false -> case al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb)) of
                    true -> Fn;
                    false -> case al_truthy(xa_air_opt_licm_blks_hcase_p(Blocks, 0, Nb)) of
                        true -> Fn;
                        false -> xa_air_opt_licm_run(Fn, Blocks, Blkidx, xa_air_fn_valtbl(Fn))
                    end
                end
            end
        end
    end.

%% Block id list `[i, n)` in descending construction order (reversed back to ascending).
% -spec xa_air_opt_licm_iota(integer(), integer(), any()) -> any().
xa_air_opt_licm_iota(I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_licm_iota(al_wrap((I + 1)), N, al_cons(I, Acc))
    end.

%% Applies xa-air-opt-licm-fn to every function of an AIR-L module record (verification is the caller's job).
xa_air_opt_licm_mod(Lmod) ->
    xa_air_mk_mod(
        xa_air_mod_name(Lmod),
        xa_air_mod_data(Lmod),
        xa_air_opt_licm_fns(xa_air_mod_funcs(Lmod), nil),
        xa_air_mod_attrs(Lmod)
    ).

%% Tail-recursive function-list loop backing xa-air-opt-licm-mod.
xa_air_opt_licm_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_licm_fns(al_cdr(Fns), al_cons(xa_air_opt_licm_fn(al_car(Fns)), Acc))
    end.

%% Merge key of a hoisted instruction: opcode, preheader operands (GVN fragments, xa-air-opt-gvn-arith-key), result
%% type, facts and attributes; nil (never merged) when an operand is neither a variable nor a plain immediate.
xa_air_opt_licm_dd_key(Ins) ->
    K = xa_air_opt_gvn_arith_key(xa_air_inst_args(Ins), (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) ++ "|")),
    Ty = al_nth(1, al_car(xa_air_inst_dsts(Ins))),
    Facts = xa_air_inst_facts(Ins),
    Attrs = xa_air_inst_attrs(Ins),
    case (K =:= nil orelse K =:= []) of
        true -> nil;
        false ->
            (K ++ "|" ++ case is_list(Ty) of
    true -> Ty;
    false -> format_sexp(Ty)
end ++ "|" ++ case (Facts =:= nil orelse Facts =:= []) of
    true -> "";
    false -> format_sexp(Facts)
end ++ "|" ++ case (Attrs =:= nil orelse Attrs =:= []) of
    true -> "";
    false -> format_sexp(Attrs)
end)
    end.

%% Merges identical instructions of the kept list in order (operands first rewritten through the merges so far):
%% returns `(unique subst groups)`, where `subst` maps each merged duplicate to `(var first-copy)` and `groups` maps a
%% first copy to its duplicates. Both copies compute the same invariant value in the same preheader.
xa_air_opt_licm_dedupe(Kept, Seen, Subst, Groups, Acc) ->
    case (Kept =:= nil orelse Kept =:= []) of
        true -> [lists:reverse(Acc), Subst, Groups];
        false ->
            Ins = case (al_len(Subst) =:= 0) of
                true -> al_car(Kept);
                false -> xa_air_opt_subst_inst(al_car(Kept), Subst)
            end,
            Dn = al_nth(0, al_car(xa_air_inst_dsts(Ins))),
            Key = xa_air_opt_licm_dd_key(Ins),
            First = case (Key =:= nil orelse Key =:= []) of
                true -> nil;
                false -> maps:get(Key, Seen, nil)
            end,
            case (First =:= nil orelse First =:= []) of
                true ->
                    xa_air_opt_licm_dedupe(
                        al_cdr(Kept),
                        case (Key =:= nil orelse Key =:= []) of
                            true -> Seen;
                            false -> al_put(Seen, Key, Dn)
                        end,
                        Subst,
                        Groups,
                        al_cons(Ins, Acc)
                    );
                false ->
                    xa_air_opt_licm_dedupe(
                        al_cdr(Kept),
                        Seen,
                        al_put(Subst, Dn, [var, First]),
                        al_put(Groups, First, al_cons(Dn, maps:get(First, Groups, nil))),
                        Acc
                    )
            end
    end.

%% Destination names of the moved instructions `us` followed by their merged duplicates (from `groups`).
xa_air_opt_licm_dst_names(Us, Groups, Acc) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> Acc;
        false ->
            Dn = al_nth(0, al_car(xa_air_inst_dsts(al_car(Us)))),
            xa_air_opt_licm_dst_names(
                al_cdr(Us),
                Groups,
                al_cons(Dn, xa_append_fast(maps:get(Dn, Groups, nil), Acc))
            )
    end.

%% Name set of a list of names.
xa_air_opt_licm_name_set(Names, M) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> M;
        false -> xa_air_opt_licm_name_set(al_cdr(Names), al_put(M, al_car(Names), true))
    end.

%% Points the def-block overrides of every name at the preheader `pre`.
xa_air_opt_licm_move_names(Names, Pre, Dm) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Dm;
        false -> xa_air_opt_licm_move_names(al_cdr(Names), Pre, al_put(Dm, al_car(Names), Pre))
    end.

%% Adds the duplicates of every moved instruction of `us` to the function-wide merge map (duplicate -> `(var copy)`).
xa_air_opt_licm_merge_kept(Us, Groups, Merged) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> Merged;
        false ->
            Dn = al_nth(0, al_car(xa_air_inst_dsts(al_car(Us)))),
            xa_air_opt_licm_merge_kept(
                al_cdr(Us),
                Groups,
                xa_air_opt_licm_merge_dups(maps:get(Dn, Groups, nil), Dn, Merged)
            )
    end.

%% Maps each duplicate name to `(var dn)`.
xa_air_opt_licm_merge_dups(Dups, Dn, Merged) ->
    case (Dups =:= nil orelse Dups =:= []) of
        true -> Merged;
        false -> xa_air_opt_licm_merge_dups(al_cdr(Dups), Dn, al_put(Merged, al_car(Dups), [var, Dn]))
    end.

%% Peak live-value caps of a loop for optional moves: x86-64 keeps hot-loop values in its 8 caller-saved GPRs (the
%% 3 callee-saved root registers serve values live across calls, and cold calls save caller-saved registers around
%% themselves), and has 15 SysV XMMs but only 6 on Win64, so both caps keep a margin on every target.
% -spec xa_air_opt_licm_gp_cap() -> integer().
xa_air_opt_licm_gp_cap() ->
    9.

%% FP register cap (see xa-air-opt-licm-gp-cap).
% -spec xa_air_opt_licm_fp_cap() -> integer().
xa_air_opt_licm_fp_cap() ->
    8.

%% Register class of a value type: 'fp for floats and SIMD vectors, nil for `b1` (flags) and unknown types, 'gp else.
xa_air_opt_licm_rclass(Ty) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true -> fp;
        false -> case (not is_list(Ty)) of
            true -> nil;
            false -> case ((Ty =:= "f64") orelse (Ty =:= "f32")) of
                true -> fp;
                false -> case (Ty =:= "b1") of
                    true -> nil;
                    false -> gp
                end
            end
        end
    end.

%% Variable names read by terminator operands: the condition and every edge argument (a worklist, so edge argument
%% lists are scanned without recursion).
xa_air_opt_licm_term_vars(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            A = al_car(Args),
            case al_truthy(xa_air_opt_licm_var_p(A)) of
                true -> xa_air_opt_licm_term_vars(al_cdr(Args), al_cons(al_nth(1, A), Acc));
                false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'blk-ref')) of
                    true -> xa_air_opt_licm_term_vars(xa_append_fast(al_nth(2, A), al_cdr(Args)), Acc);
                    false -> case ((is_list(A) andalso A =/= []) andalso
                        (al_car(A) =:= 'sw-arm') andalso
                        al_pairp(al_nth(2, A)) andalso
                        (al_car(al_nth(2, A)) =:= 'blk-ref')) of
                        true -> xa_air_opt_licm_term_vars(xa_append_fast(al_nth(2, al_nth(2, A)), al_cdr(Args)), Acc);
                        false -> xa_air_opt_licm_term_vars(al_cdr(Args), Acc)
                    end
                end
            end
    end.

%% True when an instruction moves out of the loop (its single destination is in the hoisted set `hs`).
xa_air_opt_licm_moved_p(Ins, Hs) ->
    Dsts = xa_air_inst_dsts(Ins),
    ((is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts)) andalso
        maps:is_key(al_nth(0, al_car(Dsts)), Hs)).

%% Names of a destination or parameter list.
xa_air_opt_licm_dst_list(Dsts, Acc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> Acc;
        false -> xa_air_opt_licm_dst_list(al_cdr(Dsts), al_cons(al_nth(0, al_car(Dsts)), Acc))
    end.

%% Forward scan of a block's staying instructions: names read before any definition in the block are added to
%% `uses` (resolved through the merge map `msub`), destinations to `defs`. Returns `(uses defs)`.
% -spec xa_air_opt_licm_lv_insts(any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_licm_lv_insts(Insts, I, N, Hs, Msub, Uses, Defs) ->
    case (I >= N) of
        true -> [Uses, Defs];
        false ->
            Ins = al_at(Insts, I),
            case al_truthy(xa_air_opt_licm_moved_p(Ins, Hs)) of
                true -> xa_air_opt_licm_lv_insts(Insts, al_wrap((I + 1)), N, Hs, Msub, Uses, Defs);
                false ->
                    xa_air_opt_licm_lv_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Hs,
                        Msub,
                        xa_air_opt_licm_lv_add_uses(xa_air_opt_licm_term_vars(xa_air_inst_args(Ins), nil), Msub, Uses, Defs),
                        xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_inst_dsts(Ins), nil), Defs)
                    )
            end
    end.

%% Adds the names of `vs` (resolved through `msub`) that `defs` does not define to `uses`.
xa_air_opt_licm_lv_add_uses(Vs, Msub, Uses, Defs) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Uses;
        false ->
            V = xa_air_opt_licm_resolve(al_car(Vs), Msub, 0),
            xa_air_opt_licm_lv_add_uses(
                al_cdr(Vs),
                Msub,
                case maps:is_key(V, Defs) of
                    true -> Uses;
                    false -> al_put(Uses, V, true)
                end,
                Defs
            )
    end.

%% Liveness summary `(vec uses defs succs exits)` of block `b` with the instructions of `hs` moved out: the names it
%% reads before defining them, its parameters and staying destinations, and its successor ids inside and outside the
%% loop `body`.
xa_air_opt_licm_lv_blk(B, Bm, Blocks, Blkidx, Body, Hs, Msub) ->
    Blk = al_at(Blocks, B),
    Insts = maps:get(B, Bm, nil),
    Term = xa_air_blk_term(Blk),
    R = xa_air_opt_licm_lv_insts(
        Insts,
        0,
        al_len(Insts),
        Hs,
        Msub,
        #{},
        xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_blk_params(Blk), nil), #{})
    ),
    Uses = xa_air_opt_licm_lv_add_uses(
        case (Term =:= nil orelse Term =:= []) of
            true -> nil;
            false -> xa_air_opt_licm_term_vars(xa_air_term_args(Term), nil)
        end,
        Msub,
        al_nth(0, R),
        al_nth(1, R)
    ),
    Ss = xa_air_opt_blk_succs_opt(Blk, Blkidx, nil),
    al_vec([
        Uses,
        al_nth(1, R),
        xa_air_opt_licm_lv_split(Ss, Body, true, nil),
        xa_air_opt_licm_lv_split(Ss, Body, nil, nil)
    ]).

%% Successor ids inside (`in-p`) or outside the loop body.
xa_air_opt_licm_lv_split(Ss, Body, InP, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false -> case (maps:is_key(al_car(Ss), Body) =:= InP) of
            true -> xa_air_opt_licm_lv_split(al_cdr(Ss), Body, InP, al_cons(al_car(Ss), Acc));
            false -> xa_air_opt_licm_lv_split(al_cdr(Ss), Body, InP, Acc)
        end
    end.

%% Liveness summaries of the body blocks `bids` (map id -> summary), plus the exit blocks' read-before-definition
%% sets under 'exit keys (map id -> uses), one level of the code after the loop.
xa_air_opt_licm_lv_sums(Bids, Bm, Blocks, Blkidx, Body, Hs, Msub, Sums) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Sums;
        false ->
            S = xa_air_opt_licm_lv_blk(al_car(Bids), Bm, Blocks, Blkidx, Body, Hs, Msub),
            xa_air_opt_licm_lv_sums(
                al_cdr(Bids),
                Bm,
                Blocks,
                Blkidx,
                Body,
                Hs,
                Msub,
                xa_air_opt_licm_lv_exits(al_at(S, 3), Bm, Blocks, Blkidx, Body, Msub, al_put(Sums, al_car(Bids), S))
            )
    end.

%% Records the read-before-definition set of every exit block not yet summarized (negative key -1 - id).
xa_air_opt_licm_lv_exits(Es, Bm, Blocks, Blkidx, Body, Msub, Sums) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Sums;
        false -> case maps:is_key(al_wrap((-1 - al_car(Es))), Sums) of
            true -> xa_air_opt_licm_lv_exits(al_cdr(Es), Bm, Blocks, Blkidx, Body, Msub, Sums);
            false -> xa_air_opt_licm_lv_exits(
                al_cdr(Es),
                Bm,
                Blocks,
                Blkidx,
                Body,
                Msub,
                al_put(Sums, al_wrap((-1 - al_car(Es))), al_at(xa_air_opt_licm_lv_blk(al_car(Es), Bm, Blocks, Blkidx, Body, #{}, Msub), 0))
            )
        end
    end.

%% Adds every key of `src` to the set `dst` unless `minus` holds it.
xa_air_opt_licm_lv_union(Ks, Src, Minus, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> case (maps:is_key(al_car(Ks), Minus) orelse maps:is_key(al_car(Ks), Dst)) of
            true -> xa_air_opt_licm_lv_union(al_cdr(Ks), Src, Minus, Dst);
            false -> xa_air_opt_licm_lv_union(al_cdr(Ks), Src, Minus, al_put(Dst, al_car(Ks), true))
        end
    end.

%% Live-out set of a block: the live-in sets of its body successors and the uses of its exit blocks.
xa_air_opt_licm_lv_out(Succs, Exits, Sums, Lin, Acc) ->
    case (not (Succs =:= nil orelse Succs =:= [])) of
        true -> Li = maps:get(al_car(Succs), Lin, nil),
        xa_air_opt_licm_lv_out(
            al_cdr(Succs),
            Exits,
            Sums,
            Lin,
            case (Li =:= nil orelse Li =:= []) of
                true -> Acc;
                false -> xa_air_opt_licm_lv_union(maps:keys(Li), Li, #{}, Acc)
            end
        );
        false -> case (not (Exits =:= nil orelse Exits =:= [])) of
            true -> Eu = maps:get(al_wrap((-1 - al_car(Exits))), Sums, nil),
            xa_air_opt_licm_lv_out(
                nil,
                al_cdr(Exits),
                Sums,
                Lin,
                case (Eu =:= nil orelse Eu =:= []) of
                    true -> Acc;
                    false -> xa_air_opt_licm_lv_union(maps:keys(Eu), Eu, #{}, Acc)
                end
            );
            false -> Acc
        end
    end.

%% One backward pass over the body (`rbids`, reverse RPO): live-in = uses + (live-out - defs). Returns
%% `(lin changed)`; sets only grow, so a size change is a change.
xa_air_opt_licm_lv_pass(Rbids, Sums, Lin, Chg) ->
    case (Rbids =:= nil orelse Rbids =:= []) of
        true -> [Lin, Chg];
        false ->
            B = al_car(Rbids),
            S = maps:get(B, Sums, nil),
            Old = maps:get(B, Lin, nil),
            Out = xa_air_opt_licm_lv_out(al_at(S, 2), al_at(S, 3), Sums, Lin, #{}),
            Li = xa_air_opt_licm_lv_union(
                maps:keys(Out),
                Out,
                al_at(S, 1),
                xa_air_opt_licm_lv_union(maps:keys(al_at(S, 0)), al_at(S, 0), #{}, #{})
            ),
            Grew = ((Old =:= nil orelse Old =:= []) orelse (not (al_len(Li) =:= al_len(Old)))),
            xa_air_opt_licm_lv_pass(
                al_cdr(Rbids),
                Sums,
                al_put(Lin, B, Li),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Grew end
            )
    end.

%% Iterates xa-air-opt-licm-lv-pass to a fixpoint (at most 24 passes).
% -spec xa_air_opt_licm_lv_fix(any(), any(), any(), integer()) -> any().
xa_air_opt_licm_lv_fix(Rbids, Sums, Lin, K) ->
    R = xa_air_opt_licm_lv_pass(Rbids, Sums, Lin, nil),
    case ((not al_truthy(al_nth(1, R))) orelse (K >= 24)) of
        true -> al_nth(0, R);
        false -> xa_air_opt_licm_lv_fix(Rbids, Sums, al_nth(0, R), al_wrap((K + 1)))
    end.

%% Pressure counters `(vec live gp fp gpk fpk)` after making the names `vs` (resolved through `msub`) live.
xa_air_opt_licm_pk_add(Vs, Msub, Valtbl, Pk) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Pk;
        false ->
            V = xa_air_opt_licm_resolve(al_car(Vs), Msub, 0),
            xa_air_opt_licm_pk_add(
                al_cdr(Vs),
                Msub,
                Valtbl,
                case maps:is_key(V, al_at(Pk, 0)) of
                    true -> Pk;
                    false ->
                        C = xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(V, Valtbl)),
                        al_vec([
                            al_put(al_at(Pk, 0), V, true),
                            case (C =:= gp) of
                                true -> al_wrap((al_at(Pk, 1) + 1));
                                false -> al_at(Pk, 1)
                            end,
                            case (C =:= fp) of
                                true -> al_wrap((al_at(Pk, 2) + 1));
                                false -> al_at(Pk, 2)
                            end,
                            al_at(Pk, 3),
                            al_at(Pk, 4)
                        ])
                end
            )
    end.

%% Pressure counters after killing the destinations `ds` (not live above their definition).
xa_air_opt_licm_pk_kill(Ds, Valtbl, Pk) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Pk;
        false ->
            xa_air_opt_licm_pk_kill(
                al_cdr(Ds),
                Valtbl,
                case (not maps:is_key(al_car(Ds), al_at(Pk, 0))) of
                    true -> Pk;
                    false ->
                        C = xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(al_car(Ds), Valtbl)),
                        al_vec([
                            maps:remove(al_car(Ds), al_at(Pk, 0)),
                            case (C =:= gp) of
                                true -> al_wrap((al_at(Pk, 1) - 1));
                                false -> al_at(Pk, 1)
                            end,
                            case (C =:= fp) of
                                true -> al_wrap((al_at(Pk, 2) - 1));
                                false -> al_at(Pk, 2)
                            end,
                            al_at(Pk, 3),
                            al_at(Pk, 4)
                        ])
                end
            )
    end.

%% Records the current counts in the peaks.
xa_air_opt_licm_pk_mark(Pk) ->
    al_vec([
        al_at(Pk, 0),
        al_at(Pk, 1),
        al_at(Pk, 2),
        case (al_at(Pk, 1) > al_at(Pk, 3)) of
            true -> al_at(Pk, 1);
            false -> al_at(Pk, 3)
        end,
        case (al_at(Pk, 2) > al_at(Pk, 4)) of
            true -> al_at(Pk, 2);
            false -> al_at(Pk, 4)
        end
    ]).

%% Backward walk over a block's staying instructions from index `i`, measuring the live counts above each one.
% -spec xa_air_opt_licm_pk_back(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_licm_pk_back(Insts, I, Hs, Msub, Valtbl, Pk) ->
    case (I < 0) of
        true -> Pk;
        false ->
            Ins = al_at(Insts, I),
            xa_air_opt_licm_pk_back(
                Insts,
                al_wrap((I - 1)),
                Hs,
                Msub,
                Valtbl,
                case al_truthy(xa_air_opt_licm_moved_p(Ins, Hs)) of
                    true -> Pk;
                    false ->
                        xa_air_opt_licm_pk_mark(
                            xa_air_opt_licm_pk_add(
                                xa_air_opt_licm_term_vars(xa_air_inst_args(Ins), nil),
                                Msub,
                                Valtbl,
                                xa_air_opt_licm_pk_kill(xa_air_opt_licm_dst_list(xa_air_inst_dsts(Ins), nil), Valtbl, Pk)
                            )
                        )
                end
            )
    end.

%% Peak GP/FP live counts `(gp . fp)` over the non-cold body blocks, from each block's live-out set backwards.
% -spec xa_air_opt_licm_pk_blks(any(), any(), any(), any(), any(), any(), any(), any(), integer(), integer()) -> any().
xa_air_opt_licm_pk_blks(Bids, Bm, Blocks, Sums, Lin, Hs, Msub, Valtbl, Gpk, Fpk) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> al_cons(Gpk, Fpk);
        false ->
            B = al_car(Bids),
            Blk = al_at(Blocks, B),
            case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold")) of
                true -> xa_air_opt_licm_pk_blks(al_cdr(Bids), Bm, Blocks, Sums, Lin, Hs, Msub, Valtbl, Gpk, Fpk);
                false ->
                    S = maps:get(B, Sums, nil),
                    Out = xa_air_opt_licm_lv_out(al_at(S, 2), al_at(S, 3), Sums, Lin, #{}),
                    Term = xa_air_blk_term(Blk),
                    Pk0 = xa_air_opt_licm_pk_mark(
                        xa_air_opt_licm_pk_add(
                            maps:keys(Out),
                            #{},
                            Valtbl,
                            xa_air_opt_licm_pk_add(
                                case (Term =:= nil orelse Term =:= []) of
                                    true -> nil;
                                    false -> xa_air_opt_licm_term_vars(xa_air_term_args(Term), nil)
                                end,
                                Msub,
                                Valtbl,
                                al_vec([#{}, 0, 0, 0, 0])
                            )
                        )
                    ),
                    Insts = maps:get(B, Bm, nil),
                    Pk = xa_air_opt_licm_pk_back(Insts, al_wrap((al_len(Insts) - 1)), Hs, Msub, Valtbl, Pk0),
                    xa_air_opt_licm_pk_blks(
                        al_cdr(Bids),
                        Bm,
                        Blocks,
                        Sums,
                        Lin,
                        Hs,
                        Msub,
                        Valtbl,
                        case (al_at(Pk, 3) > Gpk) of
                            true -> al_at(Pk, 3);
                            false -> Gpk
                        end,
                        case (al_at(Pk, 4) > Fpk) of
                            true -> al_at(Pk, 4);
                            false -> Fpk
                        end
                    )
            end
    end.

%% Peak register pressure `(gp . fp)` of a loop whose instructions named in `hs` move out: a backward liveness
%% fixpoint over the body (an invariant read anywhere in the loop is live around the whole cycle) and the largest
%% number of simultaneously live GP and FP values at any point of a non-cold block.
xa_air_opt_licm_pressure(Bids, Bm, Blocks, Blkidx, Body, Hs, Msub, Valtbl) ->
    Amap = xa_air_opt_licm_alias_map(Bids, Bm, Blocks, Hs, Msub),
    Sums = xa_air_opt_licm_lv_sums(Bids, Bm, Blocks, Blkidx, Body, Hs, Amap, #{}),
    Lin = xa_air_opt_licm_lv_fix(lists:reverse(Bids), Sums, #{}, 0),
    xa_air_opt_licm_pk_blks(Bids, Bm, Blocks, Sums, Lin, Hs, Amap, Valtbl, 0, 0).

%% Indices (from the front) of the last `want` optional instructions of `rev` (the moved list reversed, `i` the index
%% of its head) whose register class is `cls` and whose value the loop still reads (`need`), latest first.
% -spec xa_air_opt_licm_victims(any(), integer(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_licm_victims(Rev, I, Cls, Want, Opt, Need, Valtbl, Acc) ->
    case ((Rev =:= nil orelse Rev =:= []) orelse (Want =< 0)) of
        true -> Acc;
        false ->
            Dn = al_nth(0, al_car(xa_air_inst_dsts(al_car(Rev)))),
            Hit = (maps:is_key(Dn, Opt) andalso
                maps:is_key(Dn, Need) andalso
                (xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(Dn, Valtbl)) =:= Cls)),
            xa_air_opt_licm_victims(
                al_cdr(Rev),
                al_wrap((I - 1)),
                Cls,
                case al_truthy(Hit) of
                    true -> al_wrap((Want - 1));
                    false -> Want
                end,
                Opt,
                Need,
                Valtbl,
                case al_truthy(Hit) of
                    true -> al_put(Acc, I, true);
                    false -> Acc
                end
            )
    end.

%% True when an instruction reads a name of the set `dropped`.
xa_air_opt_licm_reads_p(Args, Dropped) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_air_opt_licm_var_p(al_car(Args))) andalso
            maps:is_key(al_nth(1, al_car(Args)), Dropped)) of
            true -> true;
            false -> xa_air_opt_licm_reads_p(al_cdr(Args), Dropped)
        end
    end.

%% True when a fact list carries a `(len-of vn)` naming a value in `dropped`.
xa_air_opt_licm_facts_read_p(Facts, Dropped) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Facts)) andalso
            (al_car(al_car(Facts)) =:= "len-of") andalso
            al_pairp(al_cdr(al_car(Facts))) andalso
            maps:is_key(al_nth(1, al_car(Facts)), Dropped)) of
            true -> true;
            false -> xa_air_opt_licm_facts_read_p(al_cdr(Facts), Dropped)
        end
    end.

%% True when an instruction names a value in `dropped` as an operand or through a `len-of` fact: a moved
%% instruction must never name a value that stays in the loop, which would not dominate it.
xa_air_opt_licm_uses_dropped_p(Ins, Dropped) ->
    case xa_air_opt_licm_reads_p(xa_air_inst_args(Ins), Dropped) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_opt_licm_facts_read_p(xa_air_inst_facts(Ins), Dropped)
    end.

%% The moved list without the instructions whose index is in `idx` and every later instruction that reads a dropped
%% value (an instruction can move only with all its moved operands).
% -spec xa_air_opt_licm_drop_idx(any(), integer(), any(), any(), any()) -> any().
xa_air_opt_licm_drop_idx(Us, I, Idx, Dropped, Acc) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Us),
            Drop = case maps:is_key(I, Idx) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_opt_licm_uses_dropped_p(Ins, Dropped)
            end,
            xa_air_opt_licm_drop_idx(
                al_cdr(Us),
                al_wrap((I + 1)),
                Idx,
                case al_truthy(Drop) of
                    true -> al_put(Dropped, al_nth(0, al_car(xa_air_inst_dsts(Ins))), true);
                    false -> Dropped
                end,
                case al_truthy(Drop) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

%% Register-pressure budget over the merged hoist list `us`: the loop's peak GP and FP pressure with `us` and its
%% duplicates moved out (xa-air-opt-licm-pressure) is compared with the caps, and for each register over a cap the
%% latest optional move (`opt`: a new-kind length load or a constant moved on its own) of that class whose value the
%% loop reads stays in the loop instead (each one moved back frees a register around the whole cycle), together with
%% every later move reading it. The other moves always happen: an invariant chain moved out saves its work on every
%% iteration even when its result is spilled (one reload per use). Loops over the size bound
%% (xa-air-opt-licm-small-p) drop every optional move without measuring: their pressure is high and one saved load
%% is little next to their body. Returns the instructions to move, in order.
xa_air_opt_licm_budget(Us, Groups, Subst, Opt, Bids, Bm, Cx) ->
    case ((Us =:= nil orelse Us =:= []) orelse (al_len(Opt) =:= 0)) of
        true -> Us;
        false -> case (not al_truthy(xa_air_opt_licm_small_hot_p(Bids, Bm, al_at(Cx, 4), 0, 0))) of
            true -> xa_air_opt_licm_drop_opt(Us, Opt, #{}, nil);
            false -> xa_air_opt_licm_budget_measure(Us, Groups, Subst, Opt, Bids, Bm, Cx)
        end
    end.

%% True for a loop of at most 32 blocks and 320 instructions, the size the pressure liveness is computed for.
% -spec xa_air_opt_licm_small_p(any(), any(), integer(), integer()) -> any().
xa_air_opt_licm_small_p(Bids, Bm, Nb, Ni) ->
    case ((Nb > 32) orelse (Ni > 320)) of
        true -> nil;
        false -> case (Bids =:= nil orelse Bids =:= []) of
            true -> true;
            false -> xa_air_opt_licm_small_p(
                al_cdr(Bids),
                Bm,
                al_wrap((Nb + 1)),
                al_wrap((Ni + al_len(maps:get(al_car(Bids), Bm, nil))))
            )
        end
    end.

%% The moved list without optional instructions (retaining immutable `(kind string)` length loads) and their dependents.
xa_air_opt_licm_drop_opt(Us, Opt, Dropped, Acc) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Us),
            Dn = al_nth(0, al_car(xa_air_inst_dsts(Ins))),
            SlenP = case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.load") of
                true ->
                    begin
                        As = xa_air_inst_args(Ins),
                        ((xa_list_len(As) =:= 3) andalso
                            (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(2, As)) =:= 6))
                    end;
                false -> nil
            end,
            Drop = case (maps:is_key(Dn, Opt) andalso (not al_truthy(SlenP))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_opt_licm_uses_dropped_p(Ins, Dropped)
            end,
            xa_air_opt_licm_drop_opt(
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

%% Measuring half of xa-air-opt-licm-budget for a small loop.
xa_air_opt_licm_budget_measure(Us, Groups, Subst, Opt, Bids, Bm, Cx) ->
    Us0 = case (al_truthy(al_at(Cx, 5)) andalso (xa_air_opt_licm_cnt_opt_dconst(Us, Opt, #{}) > 2)) of
        true -> xa_air_opt_licm_drop_opt_dconst(Us, Opt, #{}, nil);
        false -> Us
    end,
    Valtbl = al_at(Cx, 3),
    Msub = xa_air_opt_licm_merge_subst(Subst, al_at(Cx, 8)),
    Hs = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_names(Us0, Groups, nil), #{}),
    Pk = xa_air_opt_licm_pressure(Bids, Bm, al_at(Cx, 4), al_at(Cx, 9), al_at(Cx, 0), Hs, Msub, Valtbl),
    Gpx = al_wrap((al_car(Pk) - xa_air_opt_licm_gp_cap())),
    Fpx = al_wrap((al_cdr(Pk) - xa_air_opt_licm_fp_cap())),
    case ((Gpx =< 0) andalso (Fpx =< 0)) of
        true -> Us0;
        false ->
            Need = xa_air_opt_licm_loop_reads(Bids, Bm, Hs, Msub, al_at(Cx, 4), #{}),
            Rev = lists:reverse(Us0),
            Top = al_wrap((xa_list_len(Us0) - 1)),
            Vi = xa_air_opt_licm_victims(
                Rev,
                Top,
                fp,
                Fpx,
                Opt,
                Need,
                Valtbl,
                xa_air_opt_licm_victims(Rev, Top, gp, Gpx, Opt, Need, Valtbl, #{})
            ),
            case (al_len(Vi) =:= 0) of
                true -> Us0;
                false -> xa_air_opt_licm_drop_idx(Us0, 0, Vi, #{}, nil)
            end
    end.

%% Names read (resolved through `msub`) by the staying instructions and terminators of the non-cold body blocks.
xa_air_opt_licm_loop_reads(Bids, Bm, Hs, Msub, Blocks, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, al_car(Bids)),
            Insts = maps:get(al_car(Bids), Bm, nil),
            Term = xa_air_blk_term(Blk),
            xa_air_opt_licm_loop_reads(
                al_cdr(Bids),
                Bm,
                Hs,
                Msub,
                Blocks,
                case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold")) of
                    true -> Acc;
                    false ->
                        xa_air_opt_licm_lv_add_uses(
                            case (Term =:= nil orelse Term =:= []) of
                                true -> nil;
                                false -> xa_air_opt_licm_term_vars(xa_air_term_args(Term), nil)
                            end,
                            Msub,
                            xa_air_opt_licm_reads_insts(Insts, 0, al_len(Insts), Hs, Msub, Acc),
                            #{}
                        )
                end
            )
    end.

%% Adds the names read by a block's staying instructions to `acc`.
% -spec xa_air_opt_licm_reads_insts(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_licm_reads_insts(Insts, I, N, Hs, Msub, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            xa_air_opt_licm_reads_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Hs,
                Msub,
                case al_truthy(xa_air_opt_licm_moved_p(Ins, Hs)) of
                    true -> Acc;
                    false -> xa_air_opt_licm_lv_add_uses(xa_air_opt_licm_term_vars(xa_air_inst_args(Ins), nil), Msub, Acc, #{})
                end
            )
    end.

%% The merge map of this loop's duplicates (`subst`) layered over the function-wide one.
xa_air_opt_licm_merge_subst(Subst, Merged) ->
    case (al_len(Subst) =:= 0) of
        true -> Merged;
        false -> xa_air_opt_licm_merge_subst_loop(maps:keys(Subst), Subst, Merged)
    end.

%% Tail-recursive key loop backing xa-air-opt-licm-merge-subst.
xa_air_opt_licm_merge_subst_loop(Ks, Subst, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            xa_air_opt_licm_merge_subst_loop(
                al_cdr(Ks),
                Subst,
                al_put(M, al_car(Ks), maps:get(al_car(Ks), Subst, nil))
            )
    end.

%% True when an operand is `(var name)`.
xa_air_opt_licm_sink_var_is_p(Op, Name) ->
    ((xa_air_v_op_tag(Op) =:= var) andalso (xa_air_v_op_arg1(Op) =:= Name)).

%% True when an operand is the integer immediate `(i k)`.
xa_air_opt_licm_sink_imm_is_p(Op, K) ->
    ((xa_air_v_op_tag(Op) =:= 'imm-i') andalso (xa_air_v_op_arg1(Op) =:= K)).

%% Single destination `(name type ...)` of an instruction, or nil.
xa_air_opt_licm_sink_dst(Ins) ->
    Ds = xa_air_inst_dsts(Ins),
    case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
        true -> al_car(Ds);
        false -> nil
    end.

%% Box triple starting at insts[j] (see the section header): returns `(R . P)`, the box and its raw pointer, or nil.
% -spec xa_air_opt_licm_sink_box_at(list(), integer(), integer()) -> any().
xa_air_opt_licm_sink_box_at(Insts, J, N) ->
    A = case (al_wrap((J + 3)) > N) of
        true -> nil;
        false -> al_at(Insts, J)
    end,
    Ad = case (A =:= nil orelse A =:= []) of
        true -> nil;
        false -> xa_air_opt_licm_sink_dst(A)
    end,
    Aa = case (Ad =:= nil orelse Ad =:= []) of
        true -> nil;
        false -> xa_air_inst_args(A)
    end,
    case (not ((not (Ad =:= nil orelse Ad =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_inst_op(A)) =:= "l.alloc") andalso
        (al_str(xa_air_v_dst_type(Ad)) =:= "ptr") andalso
        al_null(xa_air_inst_facts(A)) andalso
        (xa_list_len(Aa) =:= 2) andalso
        al_truthy(xa_air_opt_licm_sink_imm_is_p(al_car(Aa), 16)) andalso
        al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(1, Aa), 4312)))) of
        true -> nil;
        false ->
            P = xa_air_v_dst_name(Ad),
            S = al_at(Insts, al_wrap((J + 1))),
            Sa = xa_air_inst_args(S),
            Tg = al_at(Insts, al_wrap((J + 2))),
            Td = xa_air_opt_licm_sink_dst(Tg),
            Ta = xa_air_inst_args(Tg),
            case ((xa_air_opt_licm_opstr(xa_air_inst_op(S)) =:= "l.store") andalso
                al_null(xa_air_inst_dsts(S)) andalso
                (xa_list_len(Sa) =:= 4) andalso
                (xa_air_v_op_tag(al_car(Sa)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_car(Sa))) =:= "f64") andalso
                al_truthy(xa_air_opt_licm_sink_var_is_p(al_nth(1, Sa), P)) andalso
                al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(2, Sa), 8)) andalso
                (not (Td =:= nil orelse Td =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(Tg)) =:= "l.tag") andalso
                (al_str(xa_air_v_dst_type(Td)) =:= "val") andalso
                (xa_list_len(Ta) =:= 2) andalso
                al_truthy(xa_air_opt_licm_sink_var_is_p(al_car(Ta), P)) andalso
                al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(1, Ta), 5))) of
                true -> al_cons(xa_air_v_dst_name(Td), P);
                false -> nil
            end
    end.

%% True for an op that opens, closes or dispatches a region the sinking pass must not cross (`h.case`, catch, arena).
xa_air_opt_licm_sink_bad_op_p(Opstr) ->
    case string_eq_at(Opstr, 0, "h.case") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case string_eq_at(Opstr, 0, "h.catch") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    string_eq_at(Opstr, 0, "h.arena")
            end
    end.

%% Adds every `ptr`-typed destination of dsts to pm (name -> defining block b).
% -spec xa_air_opt_licm_sink_pdefs(any(), integer(), any()) -> any().
xa_air_opt_licm_sink_pdefs(Dsts, B, Pm) ->
    case (not (is_list(Dsts) andalso Dsts =/= [])) of
        true -> Pm;
        false -> case (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "ptr") of
            true -> xa_air_opt_licm_sink_pdefs(al_cdr(Dsts), B, al_put(Pm, xa_air_v_dst_name(al_car(Dsts)), B));
            false -> xa_air_opt_licm_sink_pdefs(al_cdr(Dsts), B, Pm)
        end
    end.

%% Scan of insts[i..n) of block b; st = `(cands bad pm)`: prepends `(R P b j)` for each box triple to cands, records
%% `ptr` definitions in pm, and sets bad on a region op or a `young` fact.
% -spec xa_air_opt_licm_sink_scan_insts(list(), integer(), integer(), integer(), any()) -> any().
xa_air_opt_licm_sink_scan_insts(Insts, I, N, B, St) ->
    case ((I >= N) orelse al_truthy(al_nth(1, St))) of
        true -> St;
        false ->
            Ins = al_at(Insts, I),
            Opstr = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Bx = case al_truthy(xa_air_opt_licm_sink_alloc_op_p(Opstr)) of
                true -> xa_air_opt_licm_sink_box_at(Insts, I, N);
                false -> nil
            end,
            xa_air_opt_licm_sink_scan_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                [
                    case (Bx =:= nil orelse Bx =:= []) of
                        true -> al_nth(0, St);
                        false -> al_cons([al_car(Bx), al_cdr(Bx), B, I], al_nth(0, St))
                    end,
                    case case (al_len(Opstr) > 2) of
                        true ->
                            case (al_at(Opstr, 0) =:= 104) of true -> xa_air_opt_licm_sink_bad_op_p(Opstr); false -> nil end;
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_opt_licm_tag_p(xa_air_inst_facts(Ins), "young")
                    end,
                    xa_air_opt_licm_sink_pdefs(xa_air_inst_dsts(Ins), B, al_nth(2, St))
                ]
            )
    end.

%% True for the `l.alloc` opcode, tested by length and third character before the string comparison.
xa_air_opt_licm_sink_alloc_op_p(Opstr) ->
    ((al_len(Opstr) =:= 7) andalso (al_at(Opstr, 2) =:= 97) andalso (Opstr =:= "l.alloc")).

%% True when insts[i..n) hold a box triple (see xa-air-opt-licm-sink-box-at).
% -spec xa_air_opt_licm_sink_has_box_insts_p(list(), integer(), integer()) -> any().
xa_air_opt_licm_sink_has_box_insts_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_truthy(xa_air_opt_licm_sink_alloc_op_p(xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Insts, I))))) andalso
            (not al_null(xa_air_opt_licm_sink_box_at(Insts, I, N)))) of
            true -> true;
            false -> xa_air_opt_licm_sink_has_box_insts_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% True when some block of blocks[b..nb) holds a box triple: the cheap gate before the full scan.
% -spec xa_air_opt_licm_sink_has_box_p(list(), integer(), integer()) -> any().
xa_air_opt_licm_sink_has_box_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(begin
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_licm_sink_has_box_insts_p(Insts, 0, al_len(Insts))
        end) of
            true -> true;
            false -> xa_air_opt_licm_sink_has_box_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% True when a parameter list carries a `young` fact.
xa_air_opt_licm_sink_young_params_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_licm_tag_p(xa_air_v_param_facts(al_car(Ps)), "young")) of
            true -> true;
            false -> xa_air_opt_licm_sink_young_params_p(al_cdr(Ps))
        end
    end.

%% Function-wide scan of blocks[b..nb) (see xa-air-opt-licm-sink-scan-insts); block parameters add `ptr`
%% definitions and `young` facts.
% -spec xa_air_opt_licm_sink_scan(list(), integer(), integer(), any()) -> any().
xa_air_opt_licm_sink_scan(Blocks, B, Nb, St) ->
    case ((B >= Nb) orelse al_truthy(al_nth(1, St))) of
        true -> St;
        false ->
            Blk = al_at(Blocks, B),
            Ps = xa_air_blk_params(Blk),
            Insts = xa_air_blk_insts(Blk),
            St1 = [
                al_nth(0, St),
                xa_air_opt_licm_sink_young_params_p(Ps),
                xa_air_opt_licm_sink_pdefs(Ps, B, al_nth(2, St))
            ],
            xa_air_opt_licm_sink_scan(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_opt_licm_sink_scan_insts(Insts, 0, al_len(Insts), B, St1)
            )
    end.

%% Operands naming the referents of the `len-of` facts of a fact list, prepended to acc.
xa_air_opt_licm_sink_fact_ops(Facts, Acc) ->
    case (not (is_list(Facts) andalso Facts =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Facts)) andalso
            (al_str(al_car(al_car(Facts))) =:= "len-of") andalso
            al_pairp(al_cdr(al_car(Facts)))) of
            true -> xa_air_opt_licm_sink_fact_ops(al_cdr(Facts), al_cons([var, al_nth(1, al_car(Facts))], Acc));
            false -> xa_air_opt_licm_sink_fact_ops(al_cdr(Facts), Acc)
        end
    end.

%% Records the reads in block b of the names of `want` among operands ops (nested `blk-ref` and `sw-arm` arguments
%% included) into um (name -> list of reading blocks), and flags a `ptr` of pm read outside its defining block.
%% Returns `(um . bad)`.
% -spec xa_air_opt_licm_sink_ops(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_licm_sink_ops(Ops, B, Want, Pm, Um, Bad) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(Um, Bad);
        false ->
            Op = al_car(Ops),
            case (not (is_list(Op) andalso Op =/= [])) of
                true -> xa_air_opt_licm_sink_ops(al_cdr(Ops), B, Want, Pm, Um, Bad);
                false -> case (al_car(Op) =:= var) of
                    true -> V = al_nth(1, Op),
                    xa_air_opt_licm_sink_ops(
                        al_cdr(Ops),
                        B,
                        Want,
                        Pm,
                        case maps:is_key(V, Want) of
                            true -> al_put(Um, V, al_cons(B, maps:get(V, Um, nil)));
                            false -> Um
                        end,
                        case Bad of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                (maps:is_key(V, Pm) andalso (not (maps:get(V, Pm, nil) =:= B)))
                        end
                    );
                    false -> case (al_car(Op) =:= 'blk-ref') of
                        true -> xa_air_opt_licm_sink_ops(xa_rev_prepend(al_nth(2, Op), al_cdr(Ops)), B, Want, Pm, Um, Bad);
                        false -> case (al_car(Op) =:= 'sw-arm') of
                            true -> xa_air_opt_licm_sink_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), B, Want, Pm, Um, Bad);
                            false -> xa_air_opt_licm_sink_ops(al_cdr(Ops), B, Want, Pm, Um, Bad)
                        end
                    end
                end
            end
    end.

%% xa-air-opt-licm-sink-ops over the operands and `len-of` facts of insts[i..n) of block b; st = `(um . bad)`.
% -spec xa_air_opt_licm_sink_use_insts(list(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_licm_sink_use_insts(Insts, I, N, B, Want, Pm, St) ->
    case ((I >= N) orelse al_truthy(al_cdr(St))) of
        true -> St;
        false ->
            Ins = al_at(Insts, I),
            xa_air_opt_licm_sink_use_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Want,
                Pm,
                xa_air_opt_licm_sink_ops(
                    xa_air_opt_licm_sink_fact_ops(xa_air_inst_facts(Ins), xa_air_inst_args(Ins)),
                    B,
                    Want,
                    Pm,
                    al_car(St),
                    nil
                )
            )
    end.

%% Reads of the `want` names over every block's parameter facts, instructions and terminator; st = `(um . bad)`.
% -spec xa_air_opt_licm_sink_uses(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_licm_sink_uses(Blocks, B, Nb, Want, Pm, St) ->
    case ((B >= Nb) orelse al_truthy(al_cdr(St))) of
        true -> St;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            St1 = xa_air_opt_licm_sink_use_insts(
                Insts,
                0,
                al_len(Insts),
                B,
                Want,
                Pm,
                xa_air_opt_licm_sink_ops(
                    xa_air_opt_licm_sink_pfact_ops(xa_air_blk_params(Blk), nil),
                    B,
                    Want,
                    Pm,
                    al_car(St),
                    nil
                )
            ),
            St2 = case (al_truthy(al_cdr(St1)) orelse (Term =:= nil orelse Term =:= [])) of
                true -> St1;
                false -> xa_air_opt_licm_sink_ops(xa_air_term_args(Term), B, Want, Pm, al_car(St1), nil)
            end,
            xa_air_opt_licm_sink_uses(Blocks, al_wrap((B + 1)), Nb, Want, Pm, St2)
    end.

%% Operands naming the `len-of` referents of a parameter list's facts, prepended to acc.
xa_air_opt_licm_sink_pfact_ops(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            xa_air_opt_licm_sink_pfact_ops(
                al_cdr(Ps),
                xa_air_opt_licm_sink_fact_ops(xa_air_v_param_facts(al_car(Ps)), Acc)
            )
    end.

%% Nearest common dominator of block d and the blocks of us (all reachable), or -1.
% -spec xa_air_opt_licm_sink_nca(integer(), any(), any(), any(), integer()) -> integer().
xa_air_opt_licm_sink_nca(D, Us, Idom, Rn, Fuel) ->
    case ((Us =:= nil orelse Us =:= []) orelse (D < 0)) of
        true -> D;
        false -> case al_null(xa_air_opt_rn_get(Rn, al_car(Us))) of
            true -> -1;
            false -> xa_air_opt_licm_sink_nca(
                xa_air_opt_jt_isect(D, al_car(Us), Idom, Rn, Fuel),
                al_cdr(Us),
                Idom,
                Rn,
                Fuel
            )
        end
    end.

%% True when a worklist walk over successors from wl reaches block d without entering block b: some cycle through d
%% avoids b.
% -spec xa_air_opt_licm_sink_cyc_p(any(), integer(), integer(), any(), list(), any()) -> any().
xa_air_opt_licm_sink_cyc_p(Wl, D, B, Seen, Blocks, Blkidx) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false -> case (al_car(Wl) =:= D) of
            true -> true;
            false -> case ((al_car(Wl) =:= B) orelse maps:is_key(al_car(Wl), Seen)) of
                true -> xa_air_opt_licm_sink_cyc_p(al_cdr(Wl), D, B, Seen, Blocks, Blkidx);
                false -> xa_air_opt_licm_sink_cyc_p(
                    xa_rev_prepend(xa_air_opt_blk_succs_opt(al_at(Blocks, al_car(Wl)), Blkidx, nil), al_cdr(Wl)),
                    D,
                    B,
                    al_put(Seen, al_car(Wl), true),
                    Blocks,
                    Blkidx
                )
            end
        end
    end.

%% Sink target of box candidate c = `(R P b j)` under the use map um: the nearest common dominator D of R's reading
%% blocks when P has exactly its store and tag reads, D lies strictly below b, D can take the box at its top (no raw
%% pointer bits live there: D is not in the set unsafe, see xa-air-pwf-gc-unsafe), some hot path from b avoids
%% D, and every cycle through D passes through b; else -1.
% -spec xa_air_opt_licm_sink_target(any(), any(), any(), any(), list(), any(), integer(), any()) -> integer().
xa_air_opt_licm_sink_target(C, Um, Idom, Rn, Blocks, Blkidx, Fuel, Unsafe) ->
    Us = maps:get(al_nth(0, C), Um, nil),
    B = al_nth(2, C),
    D = case ((Us =:= nil orelse Us =:= []) orelse
        (not al_truthy(xa_air_opt_licm_sink_ptr_ok_p(C, Um))) orelse
        al_null(xa_air_opt_rn_get(Rn, al_car(Us)))) of
        true -> -1;
        false -> xa_air_opt_licm_sink_nca(al_car(Us), al_cdr(Us), Idom, Rn, Fuel)
    end,
    case ((D < 0) orelse
        (D =:= B) orelse
        al_null(xa_air_opt_rn_get(Rn, B)) orelse
        maps:is_key(D, Unsafe)) of
        true -> -1;
        false -> case (not al_truthy(xa_air_opt_jt_dom_p(B, D, Idom, Fuel))) of
            true -> -1;
            false -> case (not al_truthy(xa_air_opt_licm_sink_entry_ok_p(al_at(Blocks, D), al_nth(0, C)))) of
                true -> -1;
                false -> case (not al_truthy(xa_air_opt_licm_sink_avoid_p(
                    xa_air_opt_blk_succs_opt(al_at(Blocks, B), Blkidx, nil),
                    D,
                    B,
                    #{},
                    Blocks,
                    Blkidx
                ))) of
                    true -> -1;
                    false -> case al_truthy(xa_air_opt_licm_sink_cyc_p(
                        xa_air_opt_blk_succs_opt(al_at(Blocks, D), Blkidx, nil),
                        D,
                        B,
                        #{},
                        Blocks,
                        Blkidx
                    )) of
                        true -> -1;
                        false -> D
                    end
                end
            end
        end
    end.

%% True when the raw pointer of candidate c has exactly its two reads (the store and the tag), both in c's block.
xa_air_opt_licm_sink_ptr_ok_p(C, Um) ->
    Pu = maps:get(al_nth(1, C), Um, nil),
    ((xa_list_len(Pu) =:= 2) andalso
        (al_car(Pu) =:= al_nth(2, C)) andalso
        (al_nth(1, Pu) =:= al_nth(2, C))).

%% True when block blk can receive box r at its top: no parameter fact and no instruction of its pinned `h.refine`
%% prefix reads r (the triple goes after that prefix).
xa_air_opt_licm_sink_entry_ok_p(Blk, R) ->
    Insts = xa_air_blk_insts(Blk),
    K = xa_air_opt_licm_sink_pfx(Insts, 0, al_len(Insts)),
    W = al_put(#{}, R, true),
    (al_null(maps:get(R, al_car(xa_air_opt_licm_sink_ops(
            xa_air_opt_licm_sink_pfact_ops(xa_air_blk_params(Blk), nil),
            0,
            W,
            #{},
            #{},
            nil
        )), nil)) andalso
        al_null(maps:get(R, al_car(xa_air_opt_licm_sink_use_insts(Insts, 0, K, 0, W, #{}, [#{}])), nil))).

%% True when some hot path from the successors wl of block b avoids block d and either returns to b or leaves the
%% function through a `ret` or tail call: only then does moving b's box into d save allocations. `cold` blocks and
%% paths ending in a trap do not count, since they rarely run; when every hot path from b passes through d, the box
%% is still made on (nearly) every run of b, and moving it would only reorder the code.
% -spec xa_air_opt_licm_sink_avoid_p(any(), integer(), integer(), any(), list(), any()) -> any().
xa_air_opt_licm_sink_avoid_p(Wl, D, B, Seen, Blocks, Blkidx) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false -> case (al_car(Wl) =:= B) of
            true -> true;
            false -> case ((al_car(Wl) =:= D) orelse maps:is_key(al_car(Wl), Seen)) of
                true -> xa_air_opt_licm_sink_avoid_p(al_cdr(Wl), D, B, Seen, Blocks, Blkidx);
                false -> Blk = al_at(Blocks, al_car(Wl)),
                Ss = case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold")) of
                    true -> nil;
                    false -> xa_air_opt_blk_succs_opt(Blk, Blkidx, nil)
                end,
                case ((Ss =:= nil orelse Ss =:= []) andalso
                    (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold"))) andalso
                    al_truthy(xa_air_opt_licm_sink_ret_p(Blk))) of
                    true -> true;
                    false -> xa_air_opt_licm_sink_avoid_p(
                        xa_rev_prepend(Ss, al_cdr(Wl)),
                        D,
                        B,
                        al_put(Seen, al_car(Wl), true),
                        Blocks,
                        Blkidx
                    )
                end
            end
        end
    end.

%% True when a block leaves the function normally (`ret` or a tail call), not through a trap.
xa_air_opt_licm_sink_ret_p(Blk) ->
    Term = xa_air_blk_term(Blk),
    Top = case (Term =:= nil orelse Term =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Term))
    end,
    case (Top =:= "ret") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            string_eq_at(Top, 0, "tailcall")
    end.

%% rm (block -> index -> count of instructions removed from that index) with n instructions removed at block b, index i.
% -spec xa_air_opt_licm_sink_rm_add(any(), integer(), integer(), integer()) -> any().
xa_air_opt_licm_sink_rm_add(Rm, B, I, N) ->
    al_put(Rm, B, al_put(begin
    Bm = maps:get(B, Rm, nil),
    case (Bm =:= nil orelse Bm =:= []) of
        true -> #{};
        false -> Bm
    end
end, I, N)).

%% Targets of the candidates, in order: `(c . d)` with d the block c's box moves to, -2 when the box is deleted (each
%% of its reads is a forwarded unboxing read, set fw, or it has none) and -1 when it stays.
% -spec xa_air_opt_licm_sink_targets(any(), any(), any(), any(), any(), list(), any(), integer(), any(), any()) -> any().
xa_air_opt_licm_sink_targets(Cands, Um, Fw, Idom, Rn, Blocks, Blkidx, Fuel, Unsafe, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cands),
            R = al_nth(0, C),
            D = case ((maps:is_key(R, Fw) orelse al_null(maps:get(R, Um, nil))) andalso
                al_truthy(xa_air_opt_licm_sink_ptr_ok_p(C, Um))) of
                true -> -2;
                false -> case maps:is_key(R, Fw) of
                    true -> -1;
                    false -> xa_air_opt_licm_sink_target(C, Um, Idom, Rn, Blocks, Blkidx, Fuel, Unsafe)
                end
            end,
            xa_air_opt_licm_sink_targets(
                al_cdr(Cands),
                Um,
                Fw,
                Idom,
                Rn,
                Blocks,
                Blkidx,
                Fuel,
                Unsafe,
                al_cons(al_cons(C, D), Acc)
            )
    end.

%% Allocation index -> batch leader index of the coalesced allocation runs of insts (xa-air-opt-l-scan-coalesce): the
%% allocations of one batch share one heap-limit check. An allocation outside every batch has no entry.
% -spec xa_air_opt_licm_sink_leaders(list()) -> any().
xa_air_opt_licm_sink_leaders(Insts) ->
    N = al_len(Insts),
    xa_air_opt_licm_sink_leaders_loop(
        0,
        N,
        xa_air_opt_l_scan_coalesce(Insts, 0, N, -1, nil, 0, nil),
        -1,
        #{}
    ).

%% Tail-recursive walk backing xa-air-opt-licm-sink-leaders over the batch map bm (leader -> size, follower -> member).
% -spec xa_air_opt_licm_sink_leaders_loop(integer(), integer(), any(), integer(), any()) -> any().
xa_air_opt_licm_sink_leaders_loop(I, N, Bm, Ld, Acc) ->
    V = case ((Bm =:= nil orelse Bm =:= []) orelse (I >= N)) of
        true -> nil;
        false -> maps:get(I, Bm, nil)
    end,
    case (I >= N) of
        true -> Acc;
        false -> case (V =:= nil orelse V =:= []) of
            true -> xa_air_opt_licm_sink_leaders_loop(al_wrap((I + 1)), N, Bm, Ld, Acc);
            false -> case (V =:= member) of
                true -> xa_air_opt_licm_sink_leaders_loop(al_wrap((I + 1)), N, Bm, Ld, al_put(Acc, I, Ld));
                false -> xa_air_opt_licm_sink_leaders_loop(al_wrap((I + 1)), N, Bm, I, al_put(Acc, I, I))
            end
        end
    end.

%% Per-block maps of the targets tg: `(tm . lms)`, tm block -> allocation index -> target and lms block -> batch
%% leaders (xa-air-opt-licm-sink-leaders).
% -spec xa_air_opt_licm_sink_tmaps(any(), list(), any(), any()) -> any().
xa_air_opt_licm_sink_tmaps(Tg, Blocks, Tm, Lms) ->
    case (Tg =:= nil orelse Tg =:= []) of
        true -> al_cons(Tm, Lms);
        false ->
            C = al_car(al_car(Tg)),
            B = al_nth(2, C),
            Bm = maps:get(B, Tm, nil),
            xa_air_opt_licm_sink_tmaps(
                al_cdr(Tg),
                Blocks,
                al_put(Tm, B, al_put(case (Bm =:= nil orelse Bm =:= []) of
                    true -> #{};
                    false -> Bm
                end, al_nth(3, C), al_cdr(al_car(Tg)))),
                case maps:is_key(B, Lms) of
                    true -> Lms;
                    false -> al_put(Lms, B, xa_air_opt_licm_sink_leaders(xa_air_blk_insts(al_at(Blocks, B))))
                end
            )
    end.

%% Allocation indices among ks whose batch leader in lm is ld, prepended to acc.
% -spec xa_air_opt_licm_sink_batch_of(any(), any(), integer(), any()) -> any().
xa_air_opt_licm_sink_batch_of(Ks, Lm, Ld, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case (maps:get(al_car(Ks), Lm, nil) =:= Ld) of
            true -> xa_air_opt_licm_sink_batch_of(al_cdr(Ks), Lm, Ld, al_cons(al_car(Ks), Acc));
            false -> xa_air_opt_licm_sink_batch_of(al_cdr(Ks), Lm, Ld, Acc)
        end
    end.

%% True when every allocation index of ks is a candidate box that is deleted or also moves to d (index -> target map bt).
% -spec xa_air_opt_licm_sink_batch_with_p(any(), integer(), any()) -> any().
xa_air_opt_licm_sink_batch_with_p(Ks, D, Bt) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case al_truthy(begin
            X = maps:get(al_car(Ks), Bt, nil),
            ((not (X =:= nil orelse X =:= [])) andalso ((X =:= D) orelse (X =:= -2)))
        end) of
            true -> xa_air_opt_licm_sink_batch_with_p(al_cdr(Ks), D, Bt);
            false -> nil
        end
    end.

%% True when block d surely runs less often than block b: d is `cold`, ends in a trap, or lies off every cycle while b
%% is on one (a loop exit; every cycle through d would pass through b).
% -spec xa_air_opt_licm_sink_colder_p(integer(), integer(), list(), any()) -> any().
xa_air_opt_licm_sink_colder_p(B, D, Blocks, Blkidx) ->
    Blk = al_at(Blocks, D),
    case xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_null(xa_air_opt_blk_succs_opt(Blk, Blkidx, nil)) andalso
                (not al_truthy(xa_air_opt_licm_sink_ret_p(Blk)))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_truthy(xa_air_opt_licm_sink_cyc_p(
                        xa_air_opt_blk_succs_opt(al_at(Blocks, B), Blkidx, nil),
                        B,
                        -1,
                        #{},
                        Blocks,
                        Blkidx
                    )) of
                        true ->
                            (not al_truthy(xa_air_opt_licm_sink_cyc_p(xa_air_opt_blk_succs_opt(Blk, Blkidx, nil), D, -1, #{}, Blocks, Blkidx)));
                        false -> nil
                    end
            end
    end.

%% Batch rule for moving candidate c's box to d: kept when the box is not coalesced with another allocation of its
%% block (leaders lm), when d surely runs less often (xa-air-opt-licm-sink-colder-p), or when its whole batch is deleted
%% or moves to d (block target map bt). Otherwise the move would split the batch: the block keeps its heap-limit check
%% and d pays a second one on each run that still takes it.
% -spec xa_air_opt_licm_sink_batch_ok_p(any(), integer(), any(), any(), list(), any()) -> any().
xa_air_opt_licm_sink_batch_ok_p(C, D, Lm, Bt, Blocks, Blkidx) ->
    Ld = maps:get(al_nth(3, C), Lm, nil),
    Ks = case (Ld =:= nil orelse Ld =:= []) of
        true -> nil;
        false -> xa_air_opt_licm_sink_batch_of(maps:keys(Lm), Lm, Ld, nil)
    end,
    case al_null(al_cdr(Ks)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_opt_licm_sink_colder_p(al_nth(2, C), D, Blocks, Blkidx) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_air_opt_licm_sink_batch_with_p(Ks, D, Bt)
            end
    end.

%% Plan of the moves and deletions over the targets tg: `(rm . ins)`, rm removing each moved or deleted triple (see
%% xa-air-opt-licm-sink-rm-add) and ins mapping each target block to its reversed list of arriving triples (allocation
%% marks stripped), in candidate order; tms = `(tm . lms)` from xa-air-opt-licm-sink-tmaps.
% -spec xa_air_opt_licm_sink_plan(any(), any(), list(), any(), any(), any()) -> any().
xa_air_opt_licm_sink_plan(Tg, Tms, Blocks, Blkidx, Rm, Ins) ->
    case (Tg =:= nil orelse Tg =:= []) of
        true -> al_cons(Rm, Ins);
        false ->
            C = al_car(al_car(Tg)),
            D = al_cdr(al_car(Tg)),
            B = al_nth(2, C),
            J = al_nth(3, C),
            case (D =:= -2) of
                true -> xa_air_opt_licm_sink_plan(
                    al_cdr(Tg),
                    Tms,
                    Blocks,
                    Blkidx,
                    xa_air_opt_licm_sink_rm_add(Rm, B, J, 3),
                    Ins
                );
                false -> case ((D < 0) orelse
                    (not al_truthy(xa_air_opt_licm_sink_batch_ok_p(
                        C,
                        D,
                        maps:get(B, al_cdr(Tms), nil),
                        maps:get(B, al_car(Tms), nil),
                        Blocks,
                        Blkidx
                    )))) of
                    true -> xa_air_opt_licm_sink_plan(al_cdr(Tg), Tms, Blocks, Blkidx, Rm, Ins);
                    false -> Insts = xa_air_blk_insts(al_at(Blocks, B)),
                    Tri = [
                        xa_air_opt_l_clear_batch_inst(al_at(Insts, J)),
                        al_at(Insts, al_wrap((J + 1))),
                        al_at(Insts, al_wrap((J + 2)))
                    ],
                    xa_air_opt_licm_sink_plan(
                        al_cdr(Tg),
                        Tms,
                        Blocks,
                        Blkidx,
                        xa_air_opt_licm_sink_rm_add(Rm, B, J, 3),
                        al_put(Ins, D, al_cons(Tri, maps:get(D, Ins, nil)))
                    )
                end
            end
    end.

%% Number of leading pinned instructions (such as `h.refine`) of insts[i..n).
% -spec xa_air_opt_licm_sink_pfx(list(), integer(), integer()) -> integer().
xa_air_opt_licm_sink_pfx(Insts, I, N) ->
    case ((I < N) andalso al_truthy(xa_air_r1_pinned_inst_p(al_at(Insts, I)))) of
        true -> xa_air_opt_licm_sink_pfx(Insts, al_wrap((I + 1)), N);
        false -> I
    end.

%% insts[i..n), reversed onto acc, without the instructions bm (index -> count) removes and with the triples tris (in
%% order) placed at index k (after the refinement prefix). Allocation marks are stripped for recoalescing.
% -spec xa_air_opt_licm_sink_rw_insts(list(), integer(), integer(), any(), integer(), any(), any()) -> any().
xa_air_opt_licm_sink_rw_insts(Insts, I, N, Bm, K, Tris, Acc) ->
    Cnt = case ((Bm =:= nil orelse Bm =:= []) orelse (I >= N)) of
        true -> nil;
        false -> maps:get(I, Bm, nil)
    end,
    case (I =:= K) of
        true -> xa_air_opt_licm_sink_rw_insts(Insts, I, N, Bm, -1, nil, xa_air_opt_licm_sink_push_tris(Tris, Acc));
        false -> case (I >= N) of
            true -> Acc;
            false -> case (not (Cnt =:= nil orelse Cnt =:= [])) of
                true -> xa_air_opt_licm_sink_rw_insts(Insts, al_wrap((I + Cnt)), N, Bm, K, Tris, Acc);
                false -> xa_air_opt_licm_sink_rw_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Bm,
                    K,
                    Tris,
                    al_cons(xa_air_opt_l_clear_batch_inst(al_at(Insts, I)), Acc)
                )
            end
        end
    end.

%% Prepends the instructions of the triples tris, in order, to the reversed list acc.
xa_air_opt_licm_sink_push_tris(Tris, Acc) ->
    case (Tris =:= nil orelse Tris =:= []) of
        true -> Acc;
        false ->
            T3 = al_car(Tris),
            xa_air_opt_licm_sink_push_tris(
                al_cdr(Tris),
                [al_nth(2, T3) | [al_nth(1, T3) | al_cons(al_nth(0, T3), Acc)]]
            )
    end.

%% Rewritten block: the instructions bm removes dropped, arriving triples placed after its refinement prefix, and its
%% allocation batches recomputed.
xa_air_opt_licm_sink_rw_blk(Blk, Bm, Tris) ->
    Insts = xa_air_blk_insts(Blk),
    N = al_len(Insts),
    K = case (Tris =:= nil orelse Tris =:= []) of
        true -> -1;
        false -> xa_air_opt_licm_sink_pfx(Insts, 0, N)
    end,
    Ni = xa_air_list_to_vec(lists:reverse(xa_air_opt_licm_sink_rw_insts(Insts, 0, N, Bm, K, Tris, nil))),
    al_car(xa_air_opt_l_coalesce_blk(
    xa_air_mk_blk(
        xa_air_blk_id(Blk),
        xa_air_blk_name(Blk),
        xa_air_blk_params(Blk),
        Ni,
        xa_air_blk_term(Blk),
        xa_air_blk_attrs(Blk)
    )
)).

%% Applies `(rm . ins)` to blocks[b..nb): only the blocks losing or gaining instructions change.
% -spec xa_air_opt_licm_sink_apply(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_licm_sink_apply(Blocks, B, Nb, Rm, Ins, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Bm = maps:get(B, Rm, nil),
            Tris = lists:reverse(maps:get(B, Ins, nil)),
            xa_air_opt_licm_sink_apply(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Rm,
                Ins,
                al_cons(case ((not (Bm =:= nil orelse Bm =:= [])) orelse (not (Tris =:= nil orelse Tris =:= []))) of
                    true -> xa_air_opt_licm_sink_rw_blk(Blk, Bm, Tris);
                    false -> Blk
                end, Acc)
            )
    end.

%% Name set of the boxes and raw pointers of the candidates.
xa_air_opt_licm_sink_want(Cands, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> Acc;
        false ->
            xa_air_opt_licm_sink_want(
                al_cdr(Cands),
                al_put(al_put(Acc, al_nth(0, al_car(Cands)), true), al_nth(1, al_car(Cands)), true)
            )
    end.

%% Box -> raw payload operand map of the candidates whose stored value is an SSA variable.
% -spec xa_air_opt_licm_sink_xmap(any(), list(), any()) -> any().
xa_air_opt_licm_sink_xmap(Cands, Blocks, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> Acc;
        false ->
            C = al_car(Cands),
            X = al_nth(3, xa_air_inst_args(al_at(xa_air_blk_insts(al_at(Blocks, al_nth(2, C))), al_wrap((al_nth(3, C) + 1))))),
            xa_air_opt_licm_sink_xmap(
                al_cdr(Cands),
                Blocks,
                case (xa_air_v_op_tag(X) =:= var) of
                    true -> al_put(Acc, al_nth(0, C), X);
                    false -> Acc
                end
            )
    end.

%% Box R of xm an instruction unboxes, `(= (U f64) (l.load (type f64) R (i 3)))` (or `l.load.imm`), or nil.
xa_air_opt_licm_sink_unbox_of(Ins, Xm) ->
    Ds = xa_air_opt_licm_sink_dst(Ins),
    Args = case (Ds =:= nil orelse Ds =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    Op = case (Ds =:= nil orelse Ds =:= []) of
        true -> "";
        false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins))
    end,
    case (((Op =:= "l.load") orelse (Op =:= "l.load.imm")) andalso
        (al_str(xa_air_v_dst_type(Ds)) =:= "f64") andalso
        (xa_list_len(Args) =:= 3) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') andalso
        (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "f64") andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
        al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(2, Args), 3)) andalso
        maps:is_key(xa_air_v_op_arg1(al_nth(1, Args)), Xm)) of
        true -> xa_air_v_op_arg1(al_nth(1, Args));
        false -> nil
    end.

%% Unboxing-read scan of insts[i..n) of block b: prepends `(R U b i)` to acc for each read U of a box R of xm.
% -spec xa_air_opt_licm_sink_fwd_insts(list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_opt_licm_sink_fwd_insts(Insts, I, N, B, Xm, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            R = xa_air_opt_licm_sink_unbox_of(Ins, Xm),
            xa_air_opt_licm_sink_fwd_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Xm,
                case (R =:= nil orelse R =:= []) of
                    true -> Acc;
                    false -> al_cons([R, xa_air_v_dst_name(xa_air_opt_licm_sink_dst(Ins)), B, I], Acc)
                end
            )
    end.

%% xa-air-opt-licm-sink-fwd-insts over blocks[b..nb).
% -spec xa_air_opt_licm_sink_fwd(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_licm_sink_fwd(Blocks, B, Nb, Xm, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_licm_sink_fwd(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Xm,
                xa_air_opt_licm_sink_fwd_insts(Insts, 0, al_len(Insts), B, Xm, Acc)
            )
    end.

%% Number of reads of each box among the unboxing reads rs, as a box -> count map.
xa_air_opt_licm_sink_fwd_counts(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false ->
            xa_air_opt_licm_sink_fwd_counts(
                al_cdr(Rs),
                al_put(Acc, al_car(al_car(Rs)), begin
                    K = maps:get(al_car(al_car(Rs)), Acc, nil),
                    case (K =:= nil orelse K =:= []) of
                        true -> 1;
                        false -> al_wrap((K + 1))
                    end
                end)
            )
    end.

%% Forwarding plan over the unboxing reads rs: `(fw subst rm)`. A box every read of which (per the use map um) is an
%% unboxing read joins fw; each of its reads is removed in rm and its result maps to the raw payload in subst (exact:
%% the box is immutable and holds those very bits), so the box itself becomes dead. A box with any other read keeps its
%% reads: forwarding them would only stretch the raw value's live range, across calls included.
xa_air_opt_licm_sink_fwd_plan(Rs, Cnt, Um, Xm, St) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> St;
        false ->
            R = al_car(Rs),
            Box = al_nth(0, R),
            xa_air_opt_licm_sink_fwd_plan(
                al_cdr(Rs),
                Cnt,
                Um,
                Xm,
                case (maps:get(Box, Cnt, nil) =:= xa_list_len(maps:get(Box, Um, nil))) of
                    true ->
                        [
                            al_put(al_nth(0, St), Box, true),
                            al_put(al_nth(1, St), al_nth(1, R), maps:get(Box, Xm, nil)),
                            xa_air_opt_licm_sink_rm_add(al_nth(2, St), al_nth(2, R), al_nth(3, R), 1)
                        ];
                    false -> St
                end
            )
    end.

%% Candidates whose raw pointer has exactly its store and tag reads (xa-air-opt-licm-sink-ptr-ok-p) and whose payload
%% is not tainted: only such a box holds its payload for good and has no alias, so it may move, die or be forwarded.
% -spec xa_air_opt_licm_sink_clean_cands(any(), any(), any(), list(), any()) -> any().
xa_air_opt_licm_sink_clean_cands(Cands, Um, Tm, Blocks, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cands),
            X = al_nth(3, xa_air_inst_args(al_at(xa_air_blk_insts(al_at(Blocks, al_nth(2, C))), al_wrap((al_nth(3, C) + 1))))),
            xa_air_opt_licm_sink_clean_cands(
                al_cdr(Cands),
                Um,
                Tm,
                Blocks,
                case (al_truthy(xa_air_opt_licm_sink_ptr_ok_p(C, Um)) andalso
                    (not al_truthy(xa_air_pwf_gc_tainted_opnd_p(X, Tm)))) of
                    true -> al_cons(C, Acc);
                    false -> Acc
                end
            )
    end.

%% Analysis and rewrite of a function with box candidates (see the section header). Only clean candidates count
%% (xa-air-opt-licm-sink-clean-cands); memo edges that need not carry a box pass nil (xa-air-pwf-memo-run), then
%% xa-air-opt-licm-sink-finish forwards, deletes and moves boxes. No new allocation lands where raw pointer bits are
%% live (xa-air-pwf-gc-unsafe).
% -spec xa_air_opt_licm_sink_run(any(), list(), integer(), any(), any()) -> any().
xa_air_opt_licm_sink_run(Fn, Blocks0, Nb, Cands0, Pm) ->
    Blkidx = xa_air_fn_blkidx(Fn),
    Us0 = xa_air_opt_licm_sink_uses(Blocks0, 0, Nb, xa_air_opt_licm_sink_want(Cands0, #{}), Pm, [#{}]),
    case al_truthy(al_cdr(Us0)) of
        true -> Fn;
        false ->
            Valtbl = xa_air_fn_valtbl(Fn),
            Pri = xa_air_opt_blks_pri(Blocks0, Blkidx),
            Tm = xa_air_pwf_gc_taint(Blocks0, Nb, xa_air_pwf_gc_np_blks(Blocks0, 0, Nb, #{}), Valtbl, Blkidx, #{}),
            Unsafe = case (al_len(Tm) =:= 0) of
                true -> #{};
                false -> xa_air_pwf_gc_unsafe(al_nth(1, Pri), Blocks0, Blkidx, Tm)
            end,
            Cands = xa_air_opt_licm_sink_clean_cands(Cands0, al_car(Us0), Tm, Blocks0, nil),
            Blocks = case (Cands =:= nil orelse Cands =:= []) of
                true -> Blocks0;
                false -> xa_air_pwf_memo_run(Blocks0, Nb, Cands, Blkidx, Valtbl, Unsafe)
            end,
            Us = case (Blocks =:= Blocks0) of
                true -> Us0;
                false -> xa_air_opt_licm_sink_uses(Blocks, 0, Nb, xa_air_opt_licm_sink_want(Cands, #{}), Pm, [#{}])
            end,
            case ((Cands =:= nil orelse Cands =:= []) orelse al_truthy(al_cdr(Us))) of
                true -> Fn;
                false ->
                    xa_air_opt_licm_sink_finish(
                        Fn,
                        Blocks,
                        (not (Blocks =:= Blocks0)),
                        Nb,
                        Cands,
                        al_car(Us),
                        Pri,
                        Unsafe
                    )
            end
    end.

%% Rewrite stage of xa-air-opt-licm-sink-run over blocks (memo edges already applied, memo-p when that changed
%% them) and the use map um: a box read only by unboxing reads is deleted with its reads forwarded to the raw payload
%% (xa-air-opt-licm-sink-fwd-plan), then the other boxes are deleted (no read) or moved. The rewrite is kept only when
%% every reachable use is still dominated by its definition (xa-air-opt-loop-fn-ok-p, a structural net).
% -spec xa_air_opt_licm_sink_finish(any(), list(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_licm_sink_finish(Fn, Blocks, MemoP, Nb, Cands, Um, Pri, Unsafe) ->
    Blkidx = xa_air_fn_blkidx(Fn),
    Xm = xa_air_opt_licm_sink_xmap(Cands, Blocks, #{}),
    Rs = xa_air_opt_licm_sink_fwd(Blocks, 0, Nb, Xm, nil),
    Fp = xa_air_opt_licm_sink_fwd_plan(Rs, xa_air_opt_licm_sink_fwd_counts(Rs, #{}), Um, Xm, [#{}, #{}, #{}]),
    Rn = xa_air_opt_build_rpo_num(al_nth(1, Pri), 0, #{}),
    Tg = xa_air_opt_licm_sink_targets(
        Cands,
        Um,
        al_nth(0, Fp),
        al_nth(2, Pri),
        Rn,
        Blocks,
        Blkidx,
        al_wrap((Nb + 2)),
        Unsafe,
        nil
    ),
    Pl = xa_air_opt_licm_sink_plan(
        Tg,
        xa_air_opt_licm_sink_tmaps(Tg, Blocks, #{}, #{}),
        Blocks,
        Blkidx,
        al_nth(2, Fp),
        #{}
    ),
    case ((al_len(al_car(Pl)) =:= 0) andalso (not al_truthy(MemoP))) of
        true -> Fn;
        false ->
            Nfn = xa_air_opt_rebuild_fn_bi(
                Fn,
                xa_air_opt_apply_subst_blks(
                    xa_air_opt_licm_sink_apply(Blocks, 0, Nb, al_car(Pl), al_cdr(Pl), nil),
                    0,
                    Nb,
                    al_nth(1, Fp),
                    nil
                ),
                Blkidx
            ),
            case al_truthy(xa_air_opt_loop_fn_ok_p(Nfn)) of
                true -> Nfn;
                false -> Fn
            end
    end.

%% Public cold-path `f64` box sinking over one function (see the section header): returns the rewritten function,
%% or fn itself when it is not `loop-opt`, has no box triple, or nothing changes.
xa_air_opt_licm_sink_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    St = case ((Nb =< 1) orelse
        al_null(xa_air_fn_blkidx(Fn)) orelse
        (not al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt"))) orelse
        (not al_truthy(xa_air_opt_licm_sink_has_box_p(Blocks, 0, Nb)))) of
        true -> nil;
        false -> xa_air_opt_licm_sink_scan(Blocks, 0, Nb, [nil, nil, #{}])
    end,
    case ((St =:= nil orelse St =:= []) orelse
        al_null(al_nth(0, St)) orelse
        al_truthy(al_nth(1, St)) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Fn;
        false -> xa_air_opt_licm_sink_run(Fn, Blocks, Nb, lists:reverse(al_nth(0, St)), al_nth(2, St))
    end.

%% Self-test assertion: nil on pass, the check name on failure.
xa_air_opt_licm_st_check(Ok, Name) ->
    case al_truthy(Ok) of
        true -> nil;
        false -> Name
    end.

%% Failing check names of a self-test result list, in order.
xa_air_opt_licm_st_fails(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_car(Xs)) of
            true -> xa_air_opt_licm_st_fails(al_cdr(Xs), Acc);
            false -> xa_air_opt_licm_st_fails(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Function record named `fname` in a module's function list, or nil.
xa_air_opt_licm_st_find_fn_loop(Fns, Fname) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case (xa_air_fn_name(al_car(Fns)) =:= Fname) of
            true -> al_car(Fns);
            false -> xa_air_opt_licm_st_find_fn_loop(al_cdr(Fns), Fname)
        end
    end.

%% Function record named `fname` in an AIR module, or nil.
xa_air_opt_licm_st_find_fn(Mod, Fname) ->
    xa_air_opt_licm_st_find_fn_loop(xa_air_mod_funcs(Mod), Fname).

%% True when an instruction vector defines `dn`.
% -spec xa_air_opt_licm_st_insts_def_p(any(), integer(), integer(), any()) -> any().
xa_air_opt_licm_st_insts_def_p(Insts, I, N, Dn) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_licm_param_has_p(xa_air_inst_dsts(al_at(Insts, I)), Dn)) of
            true -> true;
            false -> xa_air_opt_licm_st_insts_def_p(Insts, al_wrap((I + 1)), N, Dn)
        end
    end.

%% Name of the block defining SSA value `dn` (parameter or instruction) among blocks `b..nb-1`, or nil.
% -spec xa_air_opt_licm_st_def_loop(any(), integer(), integer(), any()) -> any().
xa_air_opt_licm_st_def_loop(Blocks, B, Nb, Dn) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            case (al_truthy(xa_air_opt_licm_param_has_p(xa_air_blk_params(Blk), Dn)) orelse
                al_truthy(xa_air_opt_licm_st_insts_def_p(Insts, 0, al_len(Insts), Dn))) of
                true -> xa_air_blk_name(Blk);
                false -> xa_air_opt_licm_st_def_loop(Blocks, al_wrap((B + 1)), Nb, Dn)
            end
    end.

%% Name of the block defining SSA value `dn` in a function, or nil.
xa_air_opt_licm_st_def_blk(Fn, Dn) ->
    Blocks = xa_air_fn_blocks(Fn),
    xa_air_opt_licm_st_def_loop(Blocks, 0, al_len(Blocks), Dn).

%% Positive fixtures: simple, entry-header, nested, constant-divisor, header-load and fixnum-bits hoisting.
xa_air_opt_licm_st_pos_src() ->
    ("  (func licm_simple ((n i64) (k i64)) -> (i64)\n" ++ "    (attrs (effects trap div))\n" ++ "    (block entry ((n i64) (k i64))\n" ++ "      (= (k3 i64) (l.mul k (i 3)))\n" ++ "      (jump (hdr (i 0) (i 0))))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" ++ "      (= (kk i64) (l.mul k (i 7)))\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (t1 i64) (l.add kk k3))\n" ++ "      (= (q5 i64) (l.sdiv t1 (i 5)))\n" ++ "      (= (t2 i64) (l.add acc q5))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 t2)))\n" ++ "    (block done ()\n" ++ "      (ret acc)))\n" ++ "  (func licm_entry ((i i64) (n i64) (a i64) (acc i64)) -> (i64)\n" ++ "    (attrs (effects div))\n" ++ "    (block entry ((i i64) (n i64) (a i64) (acc i64)) (attrs loop-header)\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (a2 i64) (l.mul a a))\n" ++ "      (= (a3 i64) (l.add a2 (i 5)))\n" ++ "      (= (s i64) (l.add acc a3))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (entry i2 n a s)))\n" ++ "    (block done ()\n" ++ "      (ret acc)))\n" ++ "  (func licm_nested ((n i64) (m i64) (k i64)) -> (i64)\n" ++ "    (attrs (effects div))\n" ++ "    (block entry ((n i64) (m i64) (k i64))\n" ++ "      (jump (oh (i 0) (i 0))))\n" ++ "    (block oh ((i i64) (acc i64)) (attrs loop-header)\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c opre done))\n" ++ "    (block opre ()\n" ++ "      (jump (ih (i 0) acc)))\n" ++ "    (block ih ((j i64) (acc2 i64)) (attrs loop-header)\n" ++ "      (= (c2 b1) (l.lt j m))\n" ++ "      (br c2 ibody olatch))\n" ++ "    (block ibody ()\n" ++ "      (= (kk i64) (l.mul k (i 9)))\n" ++ "      (= (ik i64) (l.mul i kk))\n" ++ "      (= (s i64) (l.add acc2 ik))\n" ++ "      (= (j2 i64) (l.add j (i 1)))\n" ++ "      (jump (ih j2 s)))\n" ++ "    (block olatch ()\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (oh i2 acc2)))\n" ++ "    (block done ()\n" ++ "      (ret acc)))\n" ++ "  (func licm_load ((p ptr) (n i64)) -> (i64)\n" ++ "    (attrs (effects read div))\n" ++ "    (block entry ((p ptr) (n i64))\n" ++ "      (jump (hdr (i 0) (i 0))))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" ++ "      (= (ln i64) (l.load (type i64) p (i 8)))\n" ++ "      (= (q ptr) (l.ptr.add p (i 16)))\n" ++ "      (= (c b1) (l.lt i ln))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (w i64) (l.load (type i64) q (i 0)))\n" ++ "      (= (s i64) (l.add acc w))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 s)))\n" ++ "    (block done ()\n" ++ "      (ret acc)))\n").

%% Negative fixtures: guarded/zero division, loads across a store or call, missing preheader, GC-moved pointer bits.
xa_air_opt_licm_st_neg_src() ->
    ("  (func helper ((x val)) -> (val) (attrs (effects alloc move hp) (caps))\n" ++ "    (block entry ((x val)) (= (c val) (h.cons x x)) (ret c)))\n" ++ "  (func licm_div ((n i64) (d i64)) -> (i64)\n" ++ "    (attrs (effects trap div))\n" ++ "    (block entry ((n i64) (d i64))\n" ++ "      (jump (hdr (i 0) (i 0))))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c chk done))\n" ++ "    (block chk ()\n" ++ "      (= (nz b1) (l.ne d (i 0)))\n" ++ "      (br nz dv skip))\n" ++ "    (block dv ()\n" ++ "      (= (qd i64) (l.sdiv n d))\n" ++ "      (= (q0 i64) (l.sdiv n (i 0)))\n" ++ "      (= (s i64) (l.add qd q0))\n" ++ "      (jump (lt s)))\n" ++ "    (block skip ()\n" ++ "      (jump (lt acc)))\n" ++ "    (block lt ((a2 i64))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 a2)))\n" ++ "    (block done ()\n" ++ "      (ret acc)))\n" ++ "  (func licm_store ((p ptr) (n i64)) -> (i64)\n" ++ "    (attrs (effects read write div))\n" ++ "    (block entry ((p ptr) (n i64))\n" ++ "      (jump (hdr (i 0))))\n" ++ "    (block hdr ((i i64)) (attrs loop-header)\n" ++ "      (= (ln i64) (l.load (type i64) p (i 8)))\n" ++ "      (= (c b1) (l.lt i ln))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (l.store (type i64) p (i 8) i)\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2)))\n" ++ "    (block done ()\n" ++ "      (ret i)))\n" ++ "  (func licm_call ((x val) (fx val (fix)) (n i64)) -> (i64)\n" ++ "    (attrs (effects read alloc move hp trap div))\n" ++ "    (block entry ((x val) (fx val (fix)) (n i64))\n" ++ "      (jump (hdr (i 0) (i 0))))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" ++ "      (= (ln i64) (l.load (type i64) x (i 7)))\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (xb i64) (l.val.bits x))\n" ++ "      (= (xm i64) (l.and xb (i 4095)))\n" ++ "      (= (fb i64) (l.val.bits fx))\n" ++ "      (= (fm i64) (l.sar fb (i 3)))\n" ++ "      (= (r val) (call helper x))\n" ++ "      (= (s1 i64) (l.add acc xm))\n" ++ "      (= (s2 i64) (l.add s1 fm))\n" ++ "      (= (s i64) (l.add s2 ln))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 s)))\n" ++ "    (block done ()\n" ++ "      (ret acc)))\n" ++ "  (func licm_nopre ((n i64) (k i64) (f b1)) -> (i64)\n" ++ "    (attrs (effects div))\n" ++ "    (block entry ((n i64) (k i64) (f b1))\n" ++ "      (br f a b))\n" ++ "    (block a ()\n" ++ "      (jump (hdr (i 0))))\n" ++ "    (block b ()\n" ++ "      (jump (hdr (i 1))))\n" ++ "    (block hdr ((i i64)) (attrs loop-header)\n" ++ "      (= (kk i64) (l.mul k (i 7)))\n" ++ "      (= (i2 i64) (l.add i kk))\n" ++ "      (= (c b1) (l.lt i2 n))\n" ++ "      (br c (hdr i2) done))\n" ++ "    (block done ()\n" ++ "      (ret i)))\n").

%% Round-2 regression fixtures: narrow divisors that truncate to zero, a hoisted `len-of` fact whose referent is a
%% free re-tag, and an all-immediate header load ahead of a variable header load.
xa_air_opt_licm_st_r2_src() ->
    ("  (func licm_divw ((x8 i8) (x16 i16) (x32 i32) (x64 i64) (n i64)) -> (i64)\n" ++ "    (attrs (effects trap div))\n" ++ "    (block entry ((x8 i8) (x16 i16) (x32 i32) (x64 i64) (n i64))\n" ++ "      (jump (hdr (i 0))))\n" ++ "    (block hdr ((i i64)) (attrs loop-header)\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (q8 i8) (l.sdiv x8 (i 256)))\n" ++ "      (= (q16 i16) (l.udiv x16 (i 65536)))\n" ++ "      (= (q32 i32) (l.srem x32 (i 4294967296)))\n" ++ "      (= (q8n i8) (l.urem x8 (i -256)))\n" ++ "      (= (q8ok i8) (l.sdiv x8 (i 3)))\n" ++ "      (= (q64ok i64) (l.sdiv x64 (i 4294967296)))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2)))\n" ++ "    (block done ()\n" ++ "      (ret i)))\n" ++ "  (func licm_lenof ((x val) (k i64) (n i64)) -> (i64)\n" ++ "    (attrs (effects div))\n" ++ "    (block entry ((x val) (k i64) (n i64))\n" ++ "      (jump (hdr (i 0))))\n" ++ "    (block hdr ((i i64)) (attrs loop-header)\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (xb i64) (l.val.bits x))\n" ++ "      (= (y i64) (l.and k (i 7)) (facts (len-of xb)))\n" ++ "      (= (i2 i64) (l.add i y))\n" ++ "      (jump (hdr i2)))\n" ++ "    (block done ()\n" ++ "      (ret i)))\n" ++ "  (func licm_ldimm ((p ptr) (n i64)) -> (i64)\n" ++ "    (attrs (effects read div))\n" ++ "    (block entry ((p ptr) (n i64))\n" ++ "      (jump (hdr (i 0))))\n" ++ "    (block hdr ((i i64)) (attrs loop-header)\n" ++ "      (= (g i64) (l.load (type i64) (data licm_d) (i 0)))\n" ++ "      (= (ln i64) (l.load (type i64) p (i 8)))\n" ++ "      (= (c b1) (l.lt i ln))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2)))\n" ++ "    (block done ()\n" ++ "      (ret i)))\n").

%% Round-3 fixtures: `f64` constants moved on their own (and kept in loops with calls), merged duplicates, length
%% words of packed vectors and strings moved from body blocks (kept across hot calls and for non-length offsets), and
%% a register-pressure-bound loop whose optional length load stays.
xa_air_opt_licm_st_r3_src() ->
    ("  (func licm_fc ((n i64) (x f64)) -> (f64)\n" ++ "    (attrs (effects div))\n" ++ "    (block entry ((n i64) (x f64))\n" ++ "      (jump (hdr (i 0) x)))\n" ++ "    (block hdr ((i i64) (acc f64)) (attrs loop-header)\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (k1 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" ++ "      (= (a1 f64) (l.fmul acc k1))\n" ++ "      (= (c2 b1) (l.lt i (i 7)))\n" ++ "      (br c2 two (lt a1)))\n" ++ "    (block two ()\n" ++ "      (= (k2 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" ++ "      (= (a2 f64) (l.fadd a1 k2))\n" ++ "      (jump (lt a2)))\n" ++ "    (block lt ((a3 f64))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 a3)))\n" ++ "    (block done ()\n" ++ "      (ret acc)))\n" ++ "  (func licm_fc_call ((n i64) (v val) (x f64)) -> (f64)\n" ++ "    (attrs (effects read alloc move hp trap div))\n" ++ "    (block entry ((n i64) (v val) (x f64))\n" ++ "      (jump (hdr (i 0) x)))\n" ++ "    (block hdr ((i i64) (acc f64)) (attrs loop-header)\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (kc f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" ++ "      (= (a1 f64) (l.fmul acc kc))\n" ++ "      (= (r val) (call helper v))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 a1)))\n" ++ "    (block done ()\n" ++ "      (ret acc)))\n" ++ "  (func licm_len ((v val ((kind f64-vec))) (s val ((kind string))) (w val ((kind f64-vec))) (n i64)) -> (i64)\n" ++ "    (attrs (effects read div))\n" ++ "    (block entry ((v val ((kind f64-vec))) (s val ((kind string))) (w val ((kind f64-vec))) (n i64))\n" ++ "      (jump (hdr (i 0) (i 0))))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (lv i64) (l.load (type i64) v (i 3)))\n" ++ "      (= (ls i64) (l.load (type i64) s (i 6)))\n" ++ "      (= (dw i64) (l.load (type i64) w (i 11)))\n" ++ "      (= (t1 i64) (l.add lv ls))\n" ++ "      (= (t2 i64) (l.add t1 dw))\n" ++ "      (= (a2 i64) (l.add acc t2))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 a2)))\n" ++ "    (block done ()\n" ++ "      (ret acc)))\n" ++ "  (func licm_len_call ((v val ((kind f64-vec))) (n i64)) -> (i64)\n" ++ "    (attrs (effects read alloc move hp trap div))\n" ++ "    (block entry ((v val ((kind f64-vec))) (n i64))\n" ++ "      (jump (hdr (i 0) (i 0))))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (lc i64) (l.load (type i64) v (i 3)))\n" ++ "      (= (r val) (call helper v))\n" ++ "      (= (a2 i64) (l.add acc lc))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 a2)))\n" ++ "    (block done ()\n" ++ "      (ret acc)))\n" ++ xa_air_opt_licm_st_press_src()).

%% A loop carrying nine `i64` values next to an invariant vector: its optional length load would push the GP pressure
%% past the cap (xa-air-opt-licm-gp-cap), so it stays in the body.
xa_air_opt_licm_st_press_src() ->
    ("  (func licm_press ((v val ((kind f64-vec))) (n i64)) -> (i64)\n" ++ "    (attrs (effects read div))\n" ++ "    (block entry ((v val ((kind f64-vec))) (n i64))\n" ++ "      (jump (hdr (i 0) (i 1) (i 2) (i 3) (i 4) (i 5) (i 6) (i 7) (i 8))))\n" ++ "    (block hdr ((i i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64) (h i64) (j i64)) (attrs loop-header)\n" ++ "      (= (cc b1) (l.lt i n))\n" ++ "      (br cc body done))\n" ++ "    (block body ()\n" ++ "      (= (lp i64) (l.load (type i64) v (i 3)))\n" ++ "      (= (b2 i64) (l.add b lp))\n" ++ "      (= (c2 i64) (l.add c b))\n" ++ "      (= (d2 i64) (l.add d c))\n" ++ "      (= (e2 i64) (l.add e d))\n" ++ "      (= (f2 i64) (l.add f e))\n" ++ "      (= (g2 i64) (l.add g f))\n" ++ "      (= (h2 i64) (l.add h g))\n" ++ "      (= (j2 i64) (l.add j h))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 b2 c2 d2 e2 f2 g2 h2 j2)))\n" ++ "    (block done ()\n" ++ "      (ret j)))\n").

%% Round-3 checks over the transformed module `m`.
xa_air_opt_licm_st_r3_checks(M) ->
    Fc = xa_air_opt_licm_st_find_fn(M, "licm_fc"),
    [
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_fc", "k1", "entry"),
            "licm-fconst-hoisted"
        ),
        xa_air_opt_licm_st_check(
            ((not (Fc =:= nil orelse Fc =:= [])) andalso al_null(xa_air_opt_licm_st_def_blk(Fc, "k2"))),
            "licm-fconst-merged"
        ),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_fc_call", "kc", "body"),
            "licm-fconst-call-stays"
        ),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_len", "lv", "entry"), "licm-vlen-late"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_len", "ls", "entry"), "licm-slen-late"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_len", "dw", "body"), "licm-vdata-stays"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_len", "t1", "entry"), "licm-vlen-user"),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_len_call", "lc", "body"),
            "licm-vlen-hot-call"
        ),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_press", "lp", "body"),
            "licm-budget-keeps"
        )
    ].

%% Round-4 fixtures (budget drops and `len-of` facts): a moved instruction whose only link to a length load the
%% budget leaves in the loop is a `(len-of ..)` fact, once under register pressure and once in a loop over the size
%% bound; and an `f64` constant whose merged duplicate a moved addition reads, under FP pressure.
xa_air_opt_licm_st_r4_src() ->
    ("  (func licm_press_lenof ((v val ((kind string))) (k i64) (n i64)) -> (i64)\n" ++ "    (attrs (effects read div))\n" ++ "    (block entry ((v val ((kind string))) (k i64) (n i64))\n" ++ "      (jump (hdr (i 0) (i 1) (i 2) (i 3) (i 4) (i 5) (i 6) (i 7) (i 8))))\n" ++ "    (block hdr ((i i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64) (h i64) (j i64)) (attrs loop-header)\n" ++ "      (= (cc b1) (l.lt i n))\n" ++ "      (br cc body done))\n" ++ "    (block body ()\n" ++ "      (= (lp i64) (l.load (type i64) v (i 6)))\n" ++ "      (= (y i64) (l.add k (i 7)) (facts (len-of lp)))\n" ++ "      (= (b2 i64) (l.add b lp))\n" ++ "      (= (c2 i64) (l.add c y))\n" ++ "      (= (d2 i64) (l.add d c))\n" ++ "      (= (e2 i64) (l.add e d))\n" ++ "      (= (f2 i64) (l.add f e))\n" ++ "      (= (g2 i64) (l.add g f))\n" ++ "      (= (h2 i64) (l.add h g))\n" ++ "      (= (j2 i64) (l.add j h))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 b2 c2 d2 e2 f2 g2 h2 j2)))\n" ++ "    (block done ()\n" ++ "      (ret j)))\n" ++ "  (func licm_big_lenof ((v val ((kind f64-vec))) (k i64) (n i64)) -> (i64)\n" ++ "    (attrs (effects read div))\n" ++ "    (block entry ((v val ((kind f64-vec))) (k i64) (n i64))\n" ++ "      (jump (hdr (i 0) (i 0))))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" ++ "      (= (cc b1) (l.lt i n))\n" ++ "      (br cc body done))\n" ++ "    (block body ()\n" ++ "      (= (lq i64) (l.load (type i64) v (i 3)))\n" ++ "      (= (yq i64) (l.add k (i 7)) (facts (len-of lq)))\n" ++ "      (= (a2 i64) (l.add acc yq))\n" ++ "      (jump (c0)))\n" ++ xa_air_opt_licm_st_chain(0, 65, "") ++ "    (block c65 ()\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 a2)))\n" ++ "    (block done ()\n" ++ "      (ret acc)))\n" ++ xa_air_opt_licm_st_fdup_src()).

%% Blocks `c<k>` .. `c<n-1>` of a straight chain, each jumping to the next (so `c<n>` closes it).
% -spec xa_air_opt_licm_st_chain(integer(), integer(), any()) -> any().
xa_air_opt_licm_st_chain(K, N, Acc) ->
    case (K >= N) of
        true -> Acc;
        false ->
            xa_air_opt_licm_st_chain(
                al_wrap((K + 1)),
                N,
                (Acc ++ "    (block c" ++ al_str(K) ++ " ()\n      (jump (c" ++ al_str(al_wrap((K + 1))) ++ ")))\n")
            )
    end.

%% Nine `f64` values carried around a loop that reads a constant twice: once by itself, once through an invariant
%% addition; the merged constant is read by a moved instruction, so it is not an optional move.
xa_air_opt_licm_st_fdup_src() ->
    ("  (func licm_fdup ((x f64) (n i64)) -> (f64)\n" ++ "    (attrs (effects div))\n" ++ "    (block entry ((x f64) (n i64))\n" ++ "      (jump (hdr (i 0) x x x x x x x x x)))\n" ++ "    (block hdr ((i i64) (p0 f64) (p1 f64) (p2 f64) (p3 f64) (p4 f64) (p5 f64) (p6 f64) (p7 f64) (p8 f64))\n" ++ "      (attrs loop-header)\n" ++ "      (= (cc b1) (l.lt i n))\n" ++ "      (br cc body done))\n" ++ "    (block body ()\n" ++ "      (= (k1 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" ++ "      (= (q0 f64) (l.fmul p0 k1))\n" ++ "      (= (k2 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" ++ "      (= (fa f64) (l.fadd x k2))\n" ++ "      (= (q1 f64) (l.fadd p1 fa))\n" ++ "      (= (q2 f64) (l.fadd p2 p1))\n" ++ "      (= (q3 f64) (l.fadd p3 p2))\n" ++ "      (= (q4 f64) (l.fadd p4 p3))\n" ++ "      (= (q5 f64) (l.fadd p5 p4))\n" ++ "      (= (q6 f64) (l.fadd p6 p5))\n" ++ "      (= (q7 f64) (l.fadd p7 p6))\n" ++ "      (= (q8 f64) (l.fadd p8 p7))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 q0 q1 q2 q3 q4 q5 q6 q7 q8)))\n" ++ "    (block done ()\n" ++ "      (ret p8)))\n" ++ xa_air_opt_licm_st_cstr_src()).

%% Round-4 checks over the transformed module `m`.
xa_air_opt_licm_st_r4_checks(M) ->
    [
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_press_lenof", "lp", "body"),
            "licm-press-lenof-victim"
        ),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_press_lenof", "y", "body"),
            "licm-press-lenof-fact"
        ),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_big_lenof", "lq", "body"),
            "licm-big-lenof-stays"
        ),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_big_lenof", "yq", "body"),
            "licm-big-lenof-fact"
        ),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_fdup", "fa", "entry"),
            "licm-fdup-merged-need"
        ),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_cstr_ok", "b", "pre"),
            "licm-cstr-ok-hoists"
        ),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_cstr_both", "b", "body"),
            "licm-cstr-both-arms-stays"
        ),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_cstr_pre0", "b", "body"),
            "licm-cstr-pre0-stays"
        )
    ].

%% AIR-L GVN fixtures for arithmetic: a duplicate untag in one block, a dominating add reused by a later block, a
%% duplicate kept across a call (raw bits die at a barrier), a pre-loop untag recomputed inside a loop and an untag a
%% `cold` block recomputes rather than stretching the hot one across the hot path.
xa_air_opt_licm_st_gvn_src() ->
    ("(air-module licm_gvn_st (attrs privileged)\n" ++ "  (func helper ((x val)) -> (val) (attrs (effects alloc move hp) (caps))\n" ++ "    (block entry ((x val)) (= (c val) (h.cons x x)) (ret c)))\n" ++ "  (func g_dup ((x i64) (f b1)) -> (i64)\n" ++ "    (block entry ((x i64) (f b1))\n" ++ "      (= (s1 i64) (l.sar x (i 3)))\n" ++ "      (= (s2 i64) (l.sar x (i 3)))\n" ++ "      (= (a1 i64) (l.add x (i 8)))\n" ++ "      (= (m i64) (l.mul s1 s2))\n" ++ "      (br f yes no))\n" ++ "    (block yes ()\n" ++ "      (= (a2 i64) (l.add x (i 8)))\n" ++ "      (= (r1 i64) (l.add a2 m))\n" ++ "      (ret r1))\n" ++ "    (block no ()\n" ++ "      (= (r2 i64) (l.add a1 m))\n" ++ "      (ret r2)))\n" ++ "  (func g_call ((x i64) (v val)) -> (i64)\n" ++ "    (attrs (effects alloc move hp trap))\n" ++ "    (block entry ((x i64) (v val))\n" ++ "      (= (s1 i64) (l.shl x (i 3)))\n" ++ "      (= (r val) (call helper v))\n" ++ "      (= (s2 i64) (l.shl x (i 3)))\n" ++ "      (= (tt i64) (l.add s1 s2))\n" ++ "      (ret tt)))\n" ++ "  (func g_loop ((x i64) (n i64)) -> (i64)\n" ++ "    (attrs (effects div))\n" ++ "    (block entry ((x i64) (n i64))\n" ++ "      (= (s0 i64) (l.sar x (i 2)))\n" ++ "      (jump (hdr (i 0) s0)))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (s3 i64) (l.sar x (i 2)))\n" ++ "      (= (a2 i64) (l.xor acc s3))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 a2)))\n" ++ "    (block done ()\n" ++ "      (ret acc)))\n" ++ "  (func g_cold ((x i64) (f b1)) -> (i64)\n" ++ "    (block entry ((x i64) (f b1))\n" ++ "      (= (s1 i64) (l.sar x (i 3)))\n" ++ "      (= (n1 i64) (l.neg x))\n" ++ "      (= (f1 f64) (l.cvt.f64.i64 x))\n" ++ "      (br f hot slow))\n" ++ "    (block hot ()\n" ++ "      (= (h1 i64) (l.cvt.i64.f64 f1))\n" ++ "      (= (h2 i64) (l.add s1 n1))\n" ++ "      (= (h3 i64) (l.add h2 h1))\n" ++ "      (ret h3))\n" ++ "    (block slow () (attrs cold)\n" ++ "      (= (s2 i64) (l.sar x (i 3)))\n" ++ "      (= (n2 i64) (l.neg x))\n" ++ "      (= (f2 f64) (l.cvt.f64.i64 x))\n" ++ "      (= (k2 i64) (l.cvt.i64.f64 f2))\n" ++ "      (= (r1 i64) (l.add s2 n2))\n" ++ "      (= (r i64) (l.add r1 k2))\n" ++ "      (ret r))))\n").

%% Runs the GVN fixtures through the AIR-L pipeline: returns failing check names (nil on success).
xa_air_opt_licm_gvn_selftest() ->
    Pr = xa_air_parse_str(xa_air_opt_licm_st_gvn_src()),
    Lr = case al_truthy(xa_air_err_p(Pr)) of
        true -> Pr;
        false -> xa_air_opt_l_mod(al_cdr(Pr))
    end,
    M = case al_truthy(xa_air_err_p(Lr)) of
        true -> nil;
        false -> al_cdr(Lr)
    end,
    V = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> al_car(xa_air_verify_mod_opts(M, true))
    end,
    Fd = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_licm_st_find_fn(M, "g_dup")
    end,
    Fc = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_licm_st_find_fn(M, "g_call")
    end,
    Fl = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_licm_st_find_fn(M, "g_loop")
    end,
    Fk = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_licm_st_find_fn(M, "g_cold")
    end,
    case (M =:= nil orelse M =:= []) of
        true -> ["gvn-arith-parse"];
        false ->
            xa_air_opt_licm_st_fails(
                [
                    xa_air_opt_licm_st_check((not (V =:= nil orelse V =:= [])), "gvn-arith-verify"),
                    xa_air_opt_licm_st_check(
                        ((not (Fd =:= nil orelse Fd =:= [])) andalso (xa_air_opt_st_count_op(Fd, "l.sar") =:= 1)),
                        "gvn-arith-same-blk"
                    ),
                    xa_air_opt_licm_st_check(
                        ((not (Fd =:= nil orelse Fd =:= [])) andalso al_null(xa_air_opt_licm_st_def_blk(Fd, "a2"))),
                        "gvn-arith-dom"
                    ),
                    xa_air_opt_licm_st_check(
                        ((not (Fc =:= nil orelse Fc =:= [])) andalso (xa_air_opt_st_count_op(Fc, "l.shl") =:= 2)),
                        "gvn-arith-barrier"
                    ),
                    xa_air_opt_licm_st_check(
                        ((not (Fl =:= nil orelse Fl =:= [])) andalso (xa_air_opt_st_count_op(Fl, "l.sar") =:= 2)),
                        "gvn-arith-loop-hdr"
                    ),
                    xa_air_opt_licm_st_check(
                        ((not (Fk =:= nil orelse Fk =:= [])) andalso (xa_air_opt_st_count_op(Fk, "l.sar") =:= 2)),
                        "gvn-arith-cold"
                    ),
                    xa_air_opt_licm_st_check(
                        ((not (Fk =:= nil orelse Fk =:= [])) andalso
                            (xa_air_opt_st_count_op(Fk, "l.neg") =:= 2) andalso
                            (xa_air_opt_st_count_op(Fk, "l.cvt.f64.i64") =:= 2)),
                        "gvn-arith-cold-1arg"
                    )
                ],
                nil
            )
    end.

%% Parses, hoists and verifies the privileged fixture module, returning `(fn-or-nil verify-ok)` lookups by name.
xa_air_opt_licm_st_mod() ->
    Src = ("(air-module licm_st (attrs privileged) (data licm_d string \"abcdefgh\")\n" ++ (xa_air_opt_licm_st_pos_src() ++ (xa_air_opt_licm_st_neg_src() ++ (xa_air_opt_licm_st_r2_src() ++ (xa_air_opt_licm_st_r3_src() ++ (xa_air_opt_licm_st_r4_src() ++ ")\n")))))),
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> nil;
        false ->
            M = xa_air_opt_licm_mod(al_cdr(Pr)),
            V0 = xa_air_verify_mod_opts(al_cdr(Pr), true),
            V1 = xa_air_verify_mod_opts(M, true),
            [M, (not al_null(al_car(V0))), (not al_null(al_car(V1)))]
    end.

%% True when SSA value `dn` of function `fname` is defined in a block named `bname` (nil `bname`: any block 0).
xa_air_opt_licm_st_at_p(M, Fname, Dn, Bname) ->
    Fn = xa_air_opt_licm_st_find_fn(M, Fname),
    ((not (Fn =:= nil orelse Fn =:= [])) andalso
        (xa_air_opt_licm_st_def_blk(Fn, Dn) =:= case (Bname =:= nil orelse Bname =:= []) of
            true -> xa_air_blk_name(al_at(xa_air_fn_blocks(Fn), 0));
            false -> Bname
        end)).

%% Round-2 checks over the transformed module `m`: truncated-zero divisors stay, non-zero ones move, a `len-of`
%% referent moves with its user, and an immediate header load stays ordered before the variable load it precedes.
xa_air_opt_licm_st_r2_checks(M) ->
    [
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_divw", "q8", "body"), "licm-div-i8-256"),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_divw", "q16", "body"),
            "licm-div-i16-65536"
        ),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_divw", "q32", "body"),
            "licm-div-i32-2^32"
        ),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_divw", "q8n", "body"),
            "licm-div-i8-neg256"
        ),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_divw", "q8ok", "entry"), "licm-div-i8-3"),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_divw", "q64ok", "entry"),
            "licm-div-i64-2^32"
        ),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_lenof", "y", "entry"), "licm-lenof-user"),
        xa_air_opt_licm_st_check(
            xa_air_opt_licm_st_at_p(M, "licm_lenof", "xb", "entry"),
            "licm-lenof-referent"
        ),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_ldimm", "g", "entry"), "licm-ldimm-kept"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_ldimm", "ln", "entry"), "licm-ldimm-next")
    ].

%% Runs the LICM self-test: positive hoists land in the expected preheaders, every negative stays put, and the
%% transformed module passes the privileged AIR verifier. Returns nil on success or a list of failing check names.
xa_air_opt_licm_selftest() ->
    R = xa_air_opt_licm_st_mod(),
    case (R =:= nil orelse R =:= []) of
        true -> ["licm-parse"];
        false ->
            M = al_nth(0, R),
            EntryFn = xa_air_opt_licm_st_find_fn(M, "licm_entry"),
            Checks = [
                xa_air_opt_licm_st_check(al_nth(1, R), "licm-fixture-verify"),
                xa_air_opt_licm_st_check(al_nth(2, R), "licm-out-verify"),
                xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_simple", "kk", "entry"), "licm-simple-kk"),
                xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_simple", "t1", "entry"), "licm-simple-t1"),
                xa_air_opt_licm_st_check(
                    xa_air_opt_licm_st_at_p(M, "licm_simple", "q5", "entry"),
                    "licm-simple-div5"
                ),
                xa_air_opt_licm_st_check(
                    xa_air_opt_licm_st_at_p(M, "licm_simple", "c", "hdr"),
                    "licm-simple-b1-stays"
                ),
                xa_air_opt_licm_st_check(
                    xa_air_opt_licm_st_at_p(M, "licm_simple", "i2", "body"),
                    "licm-simple-iv-stays"
                ),
                xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_entry", "a3", nil), "licm-entry-a3"),
                xa_air_opt_licm_st_check(
                    ((not (EntryFn =:= nil orelse EntryFn =:= [])) andalso
                        (not (xa_air_blk_name(al_at(xa_air_fn_blocks(EntryFn), 0)) =:= "entry"))),
                    "licm-entry-preheader"
                ),
                xa_air_opt_licm_st_check(
                    xa_air_opt_licm_st_at_p(M, "licm_nested", "kk", "entry"),
                    "licm-nested-outer"
                ),
                xa_air_opt_licm_st_check(
                    xa_air_opt_licm_st_at_p(M, "licm_nested", "ik", "opre"),
                    "licm-nested-inner"
                ),
                xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_load", "ln", "entry"), "licm-load-hdr"),
                xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_load", "q", "entry"), "licm-ptr-add"),
                xa_air_opt_licm_st_check(
                    xa_air_opt_licm_st_at_p(M, "licm_load", "w", "body"),
                    "licm-load-body-stays"
                ),
                xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_div", "qd", "dv"), "licm-div-guarded"),
                xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_div", "q0", "dv"), "licm-div-zero"),
                xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_store", "ln", "hdr"), "licm-load-store"),
                xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_call", "ln", "hdr"), "licm-load-call"),
                xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_call", "xm", "body"), "licm-gc-ptr-bits"),
                xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_call", "fm", "entry"), "licm-gc-fix-bits"),
                xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(M, "licm_nopre", "kk", "hdr"), "licm-no-preheader")
            ],
            (xa_air_opt_licm_st_fails(
    (Checks ++ (xa_air_opt_licm_st_r2_checks(M) ++ (xa_air_opt_licm_st_r3_checks(M) ++ xa_air_opt_licm_st_r4_checks(M)))),
    nil
) ++ (xa_air_opt_licm_gvn_selftest() ++ xa_air_opt_licm_sink_selftest()))
    end.

%% True if every instruction in pure header `insts` is a single-dst trap-free scalar op safe to duplicate on entry.
% local
xa_air_opt_l_hdr_pure_insts_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                ((Op =:= "l.val.bits") orelse
                    (Op =:= "l.fix.word") orelse
                    (Op =:= "h.const") orelse
                    (Op =:= "l.add") orelse
                    (Op =:= "l.sub") orelse
                    (Op =:= "l.and") orelse
                    (Op =:= "l.or") orelse
                    (Op =:= "l.xor") orelse
                    (Op =:= "l.shl") orelse
                    (Op =:= "l.shr") orelse
                    (Op =:= "l.sar") orelse
                    (Op =:= "l.lt") orelse
                    (Op =:= "l.le") orelse
                    (Op =:= "l.gt") orelse
                    (Op =:= "l.ge") orelse
                    (Op =:= "l.eq") orelse
                    (Op =:= "l.ne") orelse
                    (Op =:= "l.ult") orelse
                    (Op =:= "l.ule") orelse
                    (Op =:= "l.ugt") orelse
                    (Op =:= "l.uge"))) of
                true -> xa_air_opt_l_hdr_pure_insts_p(Insts, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Clones pure header instructions with fresh SSA dst names and param/def substitution `sm`, returning `(vec . sm)`.
% local
xa_air_opt_l_hdr_clone_insts(Insts, I, N, Dpfx, Sm, Acc) ->
    case (I >= N) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Sm);
        false ->
            Ins = al_at(Insts, I),
            D0 = al_car(xa_air_inst_dsts(Ins)),
            Onm = xa_air_v_dst_name(D0),
            Nnm = (Dpfx ++ al_str(I)),
            Nargs = xa_air_opt_l_fd_subst_ops(xa_air_inst_args(Ins), Sm, nil),
            Nins = xa_air_mk_inst(
                [[Nnm, xa_air_v_dst_type(D0)]],
                xa_air_inst_op(Ins),
                Nargs,
                nil,
                xa_air_inst_src(Ins),
                xa_air_inst_attrs(Ins)
            ),
            xa_air_opt_l_hdr_clone_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Dpfx,
                al_put(Sm, Onm, [var, Nnm]),
                al_cons(Nins, Acc)
            )
    end.

%% Checks if block `b-body` (with 0 params) ends with a Tier-1 sandbox guard `(tc.load sandbox == 2) -> trap`
%% preceded only by pure trap-free scalar ops (`xa-air-opt-l-hdr-pure-insts-p`).
% local
xa_air_opt_l_hdr_sb_body_p(Blocks, Blkidx, BBody) ->
    case ((BBody =:= nil orelse BBody =:= []) orelse (BBody =< 0)) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, BBody),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            Term = xa_air_blk_term(Blk),
            case ((not al_null(xa_air_blk_params(Blk))) orelse
                (Ni < 2) orelse
                (Ni > 8) orelse
                (Term =:= nil orelse Term =:= []) orelse
                (not (al_str(xa_air_term_op(Term)) =:= "br")) orelse
                (not al_truthy(xa_air_opt_l_hdr_pure_insts_p(Insts, 0, al_wrap((Ni - 2)))))) of
                true -> nil;
                false ->
                    I0 = al_at(Insts, al_wrap((Ni - 2))),
                    I1 = al_at(Insts, al_wrap((Ni - 1))),
                    D0s = xa_air_inst_dsts(I0),
                    D1s = xa_air_inst_dsts(I1),
                    Vsb = case ((is_list(D0s) andalso D0s =/= []) andalso al_null(al_cdr(D0s))) of
                        true -> xa_air_v_dst_name(al_car(D0s));
                        false -> nil
                    end,
                    Veq = case ((is_list(D1s) andalso D1s =/= []) andalso al_null(al_cdr(D1s))) of
                        true -> xa_air_v_dst_name(al_car(D1s));
                        false -> nil
                    end,
                    Ta = xa_air_term_args(Term),
                    C0 = al_nth(0, Ta),
                    Bt = al_nth(1, Ta),
                    Bf = al_nth(2, Ta),
                    case (not (Vsb =:= nil orelse Vsb =:= [])) of
                        true ->
                            case (not (Veq =:= nil orelse Veq =:= [])) of
                                true ->
                                    case al_truthy(xa_air_opt_l_sbpos_tc_sb_p(al_str(xa_air_inst_op(I0)), xa_air_inst_args(I0), xa_air_inst_attrs(I0))) of
                                        true ->
                                            case (al_str(xa_air_inst_op(I1)) =:= "l.eq") of
                                                true ->
                                                    case (xa_air_opt_l_sbpos_var_imm(xa_air_inst_args(I1), 2) =:= Vsb) of
                                                        true ->
                                                            case (xa_air_v_op_tag(C0) =:= var) of
                                                                true ->
                                                                    case (xa_air_v_op_arg1(C0) =:= Veq) of
                                                                        true ->
                                                                            case (xa_air_v_op_tag(Bt) =:= 'blk-ref') of
                                                                                true ->
                                                                                    case (xa_air_v_op_tag(Bf) =:= 'blk-ref') of
                                                                                        true ->
                                                                                            xa_air_opt_l_sbpos_is_sbtrap_blk_p(Blocks, maps:get(xa_air_v_op_arg1(Bt), Blkidx, nil));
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
                    end
            end
    end.

%% True if `b-exit` is a 0-inst 0-param `(ret v)` block safe to clone onto the peeled 0-trip exit edge.
% local
xa_air_opt_l_hdr_simple_ret_p(Blocks, BExit) ->
    case ((BExit =:= nil orelse BExit =:= []) orelse (BExit =< 0)) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, BExit),
            Tm = xa_air_blk_term(Blk),
            (al_null(xa_air_blk_params(Blk)) andalso
                (al_len(xa_air_blk_insts(Blk)) =:= 0) andalso
                (not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "ret") andalso
                (xa_list_len(xa_air_term_args(Tm)) =:= 1))
    end.

%% W13B: 0-trip-safe 1-hop counted-loop sandbox peeling: when pure loop header `B_hdr` has mixed `sb=nil`/`sb=t`
%% preds and branches to a 0-inst `ret` exit vs a sandbox-checked loop body, peel `B_pre_hdr -> (ret | B_pre_sb -> B_hdr)`.
xa_air_opt_l_sbpos_try_split_hdr(Rpo, Blocks, Preds, InM, OutM, Blkidx, Info, Nb) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> nil;
        false ->
            B = al_car(Rpo),
            St = maps:get(B, InM, nil),
            Ps = maps:get(B, Preds, nil),
            case ((B =:= 0) orelse
                (St =:= nil orelse St =:= []) orelse
                al_truthy(al_nth(0, St)) orelse
                (Ps =:= handler) orelse
                (not (is_list(Ps) andalso Ps =/= [])) orelse
                (not al_pairp(al_cdr(Ps)))) of
                true -> xa_air_opt_l_sbpos_try_split_hdr(al_cdr(Rpo), Blocks, Preds, InM, OutM, Blkidx, Info, Nb);
                false ->
                    Blk = al_at(Blocks, B),
                    Bn = xa_air_blk_name(Blk),
                    Insts = xa_air_blk_insts(Blk),
                    Ni = al_len(Insts),
                    Term = xa_air_blk_term(Blk),
                    Hnm = ("__sbhdr_" ++ al_str(Nb)),
                    Pnm = ("__sbpre_" ++ al_str(Nb)),
                    Tnm = ("__sbtrp_" ++ al_str(Nb)),
                    Enm = ("__sbex_" ++ al_str(Nb)),
                    Hpfx = ("__sbh_" ++ al_str(Nb) ++ "_"),
                    Ppfx = ("__sbp_" ++ al_str(Nb) ++ "_"),
                    Dpfx = ("__sbd_" ++ al_str(Nb) ++ "_"),
                    Vsb = ("__sbv_" ++ al_str(Nb)),
                    Veq = ("__sbe_" ++ al_str(Nb)),
                    case ((Ni > 8) orelse
                        (Term =:= nil orelse Term =:= []) orelse
                        (not (al_str(xa_air_term_op(Term)) =:= "br")) orelse
                        maps:is_key(Hnm, Blkidx) orelse
                        maps:is_key(Pnm, Blkidx) orelse
                        maps:is_key(Tnm, Blkidx) orelse
                        maps:is_key(Enm, Blkidx) orelse
                        al_truthy(xa_air_opt_l_sbpos_ssa_clash_p(Blocks, 0, Nb, Hpfx, al_len(Hpfx), Vsb, Veq)) orelse
                        al_truthy(xa_air_opt_l_sbpos_ssa_clash_p(Blocks, 0, Nb, Ppfx, al_len(Ppfx), Vsb, Veq)) orelse
                        al_truthy(xa_air_opt_l_sbpos_ssa_clash_p(Blocks, 0, Nb, Dpfx, al_len(Dpfx), Vsb, Veq)) orelse
                        (not al_truthy(xa_air_opt_l_hdr_pure_insts_p(Insts, 0, Ni))) orelse
                        al_null(xa_air_opt_l_sbpos_pred_sb_mix(Ps, B, Blocks, OutM, Blkidx, Info, nil, nil))) of
                        true -> xa_air_opt_l_sbpos_try_split_hdr(al_cdr(Rpo), Blocks, Preds, InM, OutM, Blkidx, Info, Nb);
                        false ->
                            Ta = xa_air_term_args(Term),
                            COp = al_nth(0, Ta),
                            BtOp = al_nth(1, Ta),
                            BfOp = al_nth(2, Ta),
                            Bt = case (xa_air_v_op_tag(BtOp) =:= 'blk-ref') of
                                true -> maps:get(xa_air_v_op_arg1(BtOp), Blkidx, nil);
                                false -> nil
                            end,
                            Bf = case (xa_air_v_op_tag(BfOp) =:= 'blk-ref') of
                                true -> maps:get(xa_air_v_op_arg1(BfOp), Blkidx, nil);
                                false -> nil
                            end,
                            BodyT = case (not (Bt =:= B)) of
                                true ->
                                    case (not (Bf =:= B)) of
                                        true ->
                                            case (not (Bt =:= Bf)) of
                                                true ->
                                                    case al_null(xa_air_v_op_arg2(BtOp)) of
                                                        true ->
                                                            case al_null(xa_air_v_op_arg2(BfOp)) of
                                                                true ->
                                                                    case al_truthy(xa_air_opt_l_hdr_sb_body_p(Blocks, Blkidx, Bt)) of
                                                                        true ->
                                                                            xa_air_opt_l_hdr_simple_ret_p(Blocks, Bf);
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
                            BodyF = case (not al_truthy(BodyT)) of
                                true ->
                                    case (not (Bt =:= B)) of
                                        true ->
                                            case (not (Bf =:= B)) of
                                                true ->
                                                    case (not (Bt =:= Bf)) of
                                                        true ->
                                                            case al_null(xa_air_v_op_arg2(BtOp)) of
                                                                true ->
                                                                    case al_null(xa_air_v_op_arg2(BfOp)) of
                                                                        true ->
                                                                            case al_truthy(xa_air_opt_l_hdr_sb_body_p(Blocks, Blkidx, Bf)) of
                                                                                true ->
                                                                                    xa_air_opt_l_hdr_simple_ret_p(Blocks, Bt);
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
                            case (not (al_truthy(BodyT) orelse al_truthy(BodyF))) of
                                true -> xa_air_opt_l_sbpos_try_split_hdr(al_cdr(Rpo), Blocks, Preds, InM, OutM, Blkidx, Info, Nb);
                                false ->
                                    BEx = case al_truthy(BodyT) of
                                        true -> Bf;
                                        false -> Bt
                                    end,
                                    Bps = xa_air_blk_params(Blk),
                                    Hp = xa_air_opt_l_sbpos_mk_pre_params(Bps, Hpfx, 0, nil, nil),
                                    Pp = xa_air_opt_l_sbpos_mk_pre_params(Bps, Ppfx, 0, nil, nil),
                                    Sm0 = xa_air_opt_l_fd_subst_map(Bps, al_cdr(Hp), #{}),
                                    Cl = xa_air_opt_l_hdr_clone_insts(Insts, 0, Ni, Dpfx, Sm0, nil),
                                    CPre = xa_air_opt_subst_op(COp, al_cdr(Cl)),
                                    ExTm = xa_air_blk_term(al_at(Blocks, BEx)),
                                    ExRet = xa_air_opt_subst_op(al_car(xa_air_term_args(ExTm)), al_cdr(Cl)),
                                    RefSb = ['blk-ref', Pnm, al_cdr(Hp)],
                                    RefEx = ['blk-ref', Enm, nil],
                                    BPhdr = xa_air_mk_blk(
                                        Nb,
                                        Hnm,
                                        al_car(Hp),
                                        al_car(Cl),
                                        xa_air_mk_term(
                                            "br",
                                            [
                                                CPre,
                                                case al_truthy(BodyT) of
                                                    true -> RefSb;
                                                    false -> RefEx
                                                end,
                                                case al_truthy(BodyT) of
                                                    true -> RefEx;
                                                    false -> RefSb
                                                end
                                            ],
                                            nil,
                                            nil
                                        ),
                                        nil
                                    ),
                                    BPsb = xa_air_mk_blk(
                                        al_wrap((Nb + 1)),
                                        Pnm,
                                        al_car(Pp),
                                        xa_air_list_to_vec(
                                            [
                                                xa_air_mk_inst(
                                                    [[Vsb, "i64"]],
                                                    "l.tc.load",
                                                    [['imm-type', "i64"], ['imm-sym', "sandbox"]],
                                                    nil,
                                                    nil,
                                                    nil
                                                ),
                                                xa_air_mk_inst([[Veq, "b1"]], "l.eq", [[var, Vsb], ['imm-i', 2]], nil, nil, nil)
                                            ]
                                        ),
                                        xa_air_mk_term("br", [[var, Veq], ['blk-ref', Tnm, nil], ['blk-ref', Bn, al_cdr(Pp)]], nil, nil),
                                        nil
                                    ),
                                    BTrp = xa_air_mk_blk(
                                        al_wrap((Nb + 2)),
                                        Tnm,
                                        nil,
                                        xa_air_list_to_vec(nil),
                                        xa_air_mk_term("trap", [['imm-sym', "cap"]], nil, nil),
                                        ["cold"]
                                    ),
                                    BPex = xa_air_mk_blk(
                                        al_wrap((Nb + 3)),
                                        Enm,
                                        nil,
                                        xa_air_list_to_vec(nil),
                                        xa_air_mk_term("ret", [ExRet], xa_air_term_src(ExTm), xa_air_term_attrs(ExTm)),
                                        nil
                                    ),
                                    Bm0 = xa_air_opt_l_sbpos_redir_preds(Ps, B, Hnm, Blocks, OutM, Blkidx, Info, #{}),
                                    Merged = xa_air_opt_h_merge_blks(Blocks, 0, Nb, Bm0, nil),
                                    xa_air_opt_l_append_blks(Merged, 0, Nb, [BPhdr, BPsb, BTrp, BPex], nil)
                            end
                    end
            end
    end.

%% Return `(idx . ln)` when variable `cn` is defined as `(l.ult (var idx) (var ln))`, else nil.
% local
xa_air_ni_ult_pair(Cn, Valtbl, Blocks) ->
    Site = xa_air_opt_licm_site(Cn, Valtbl, Blocks),
    case ((Site =:= nil orelse Site =:= []) orelse al_null(al_nth(1, Site))) of
        true -> nil;
        false ->
            Ins = al_nth(1, Site),
            As = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.ult") andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                al_null(al_cdr(al_cdr(As))) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                true -> al_cons(xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As)));
                false -> nil
            end
    end.

%% True when `v` is defined in `blk` as `(l.add (var a) (var b))` (either order).
% local
xa_air_ni_def_add_in_p(V, A, B, Blk) ->
    Insts = xa_air_blk_insts(Blk),
    N = al_len(Insts),
    xa_air_ni_def_add_loop(Insts, 0, N, V, A, B).

% local
% -spec xa_air_ni_def_add_loop(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ni_def_add_loop(Insts, I, N, V, A, B) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_dst_name(al_car(Ds)) =:= V) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.add") andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                al_null(al_cdr(al_cdr(As))) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                al_truthy(begin
                    X = xa_air_v_op_arg1(al_nth(0, As)),
                    Y = xa_air_v_op_arg1(al_nth(1, As)),
                    (((X =:= A) andalso (Y =:= B)) orelse ((X =:= B) andalso (Y =:= A)))
                end)) of
                true -> true;
                false -> xa_air_ni_def_add_loop(Insts, al_wrap((I + 1)), N, V, A, B)
            end
    end.

%% True when block `p1` contains ONLY `idx2 = l.add idx ln` and `c1 = l.ult idx2 ln` (zero side effects)
%% and ends with `br c1 (jnm idx2) oob` (`oob != jnm`).
% local
xa_air_ni_neg_step_p(P1, Idx, Ln, Jnm, Valtbl, Blocks) ->
    Tm = xa_air_blk_term(P1),
    Insts = xa_air_blk_insts(P1),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (not (al_len(Insts) =:= 2))) of
        true -> nil;
        false ->
            As = xa_air_term_args(Tm),
            case ((not (is_list(As) andalso As =/= [])) orelse
                (not al_pairp(al_cdr(As))) orelse
                (not al_pairp(al_cdr(al_cdr(As)))) orelse
                (not (xa_air_v_op_tag(al_nth(0, As)) =:= var))) of
                true -> nil;
                false ->
                    Cn = xa_air_v_op_arg1(al_nth(0, As)),
                    Up = xa_air_ni_ult_pair(Cn, Valtbl, Blocks),
                    Tr = al_nth(1, As),
                    Fr = al_nth(2, As),
                    Ta = case (xa_air_v_op_tag(Tr) =:= 'blk-ref') of
                        true -> xa_air_v_op_arg2(Tr);
                        false -> nil
                    end,
                    I0 = al_at(Insts, 0),
                    I1 = al_at(Insts, 1),
                    D0 = begin
                        Ds = xa_air_inst_dsts(I0),
                        case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                            true -> xa_air_v_dst_name(al_car(Ds));
                            false -> nil
                        end
                    end,
                    D1 = begin
                        Ds_1 = xa_air_inst_dsts(I1),
                        case ((is_list(Ds_1) andalso Ds_1 =/= []) andalso al_null(al_cdr(Ds_1))) of
                            true -> xa_air_v_dst_name(al_car(Ds_1));
                            false -> nil
                        end
                    end,
                    case (not (Up =:= nil orelse Up =:= [])) of
                        true ->
                            case (al_cdr(Up) =:= Ln) of
                                true ->
                                    case (xa_air_v_op_tag(Tr) =:= 'blk-ref') of
                                        true ->
                                            case (xa_air_v_op_arg1(Tr) =:= Jnm) of
                                                true ->
                                                    case (is_list(Ta) andalso Ta =/= []) of
                                                        true ->
                                                            case al_null(al_cdr(Ta)) of
                                                                true ->
                                                                    case (xa_air_v_op_tag(al_car(Ta)) =:= var) of
                                                                        true ->
                                                                            case (xa_air_v_op_arg1(al_car(Ta)) =:= al_car(Up)) of
                                                                                true ->
                                                                                    case (xa_air_v_op_tag(Fr) =:= 'blk-ref') of
                                                                                        true ->
                                                                                            case (not (xa_air_v_op_arg1(Fr) =:= Jnm)) of
                                                                                                true ->
                                                                                                    case (((D0 =:= al_car(Up)) andalso (D1 =:= Cn)) orelse ((D1 =:= al_car(Up)) andalso (D0 =:= Cn))) of
                                                                                                        true ->
                                                                                                            xa_air_ni_def_add_in_p(al_car(Up), Idx, Ln, P1);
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
                    end
            end
    end.

%% Check if `(p0, p1)` forms a normalized-index join into `jblk` (`((jidx i64))`); returns `(list idx ln jidx)` or nil.
% local
xa_air_ni_try_join_pair(P0Id, P1Id, Jblk, PredCnt, Blocks, Blkidx, Valtbl) ->
    P0 = al_at(Blocks, P0Id),
    P1 = al_at(Blocks, P1Id),
    Tm0 = xa_air_blk_term(P0),
    Jnm = xa_air_blk_name(Jblk),
    P1nm = xa_air_blk_name(P1),
    case ((Tm0 =:= nil orelse Tm0 =:= []) orelse
        (not (al_str(xa_air_term_op(Tm0)) =:= "br")) orelse
        (not (maps:get(P1Id, PredCnt, nil) =:= 1))) of
        true -> nil;
        false ->
            As = xa_air_term_args(Tm0),
            case ((not (is_list(As) andalso As =/= [])) orelse
                (not al_pairp(al_cdr(As))) orelse
                (not al_pairp(al_cdr(al_cdr(As)))) orelse
                (not (xa_air_v_op_tag(al_nth(0, As)) =:= var))) of
                true -> nil;
                false ->
                    Up = xa_air_ni_ult_pair(xa_air_v_op_arg1(al_nth(0, As)), Valtbl, Blocks),
                    Tr = al_nth(1, As),
                    Fr = al_nth(2, As),
                    Ta = case (xa_air_v_op_tag(Tr) =:= 'blk-ref') of
                        true -> xa_air_v_op_arg2(Tr);
                        false -> nil
                    end,
                    case ((not (Up =:= nil orelse Up =:= [])) andalso
                        (xa_air_v_op_tag(Tr) =:= 'blk-ref') andalso
                        (xa_air_v_op_arg1(Tr) =:= Jnm) andalso
                        (is_list(Ta) andalso Ta =/= []) andalso
                        al_null(al_cdr(Ta)) andalso
                        (xa_air_v_op_tag(al_car(Ta)) =:= var) andalso
                        (xa_air_v_op_arg1(al_car(Ta)) =:= al_car(Up)) andalso
                        (xa_air_v_op_tag(Fr) =:= 'blk-ref') andalso
                        (xa_air_v_op_arg1(Fr) =:= P1nm) andalso
                        al_null(xa_air_v_op_arg2(Fr)) andalso
                        al_truthy(xa_air_ni_neg_step_p(P1, al_car(Up), al_cdr(Up), Jnm, Valtbl, Blocks))) of
                        true -> [al_car(Up), al_cdr(Up), xa_air_v_dst_name(al_car(xa_air_blk_params(Jblk)))];
                        false -> nil
                    end
            end
    end.

%% Scan all blocks for 2-pred normalized-index joins `bid -> (list idx ln jidx)`.
% local
% -spec xa_air_ni_scan_joins(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_ni_scan_joins(Blocks, B, Nb, PredsM, PredCnt, Blkidx, Valtbl, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Ps = xa_air_blk_params(Blk),
            Pr = case ((is_list(Ps) andalso Ps =/= []) andalso
                al_null(al_cdr(Ps)) andalso
                (al_str(xa_air_v_dst_type(al_car(Ps))) =:= "i64") andalso
                (maps:get(B, PredCnt, nil) =:= 2)) of
                true -> maps:get(B, PredsM, nil);
                false -> nil
            end,
            Hit = case ((is_list(Pr) andalso Pr =/= []) andalso
                al_pairp(al_cdr(Pr)) andalso
                al_null(al_cdr(al_cdr(Pr)))) of
                true ->
                    H0 = xa_air_ni_try_join_pair(al_nth(0, Pr), al_nth(1, Pr), Blk, PredCnt, Blocks, Blkidx, Valtbl),
                    case (not (H0 =:= nil orelse H0 =:= [])) of
                        true -> H0;
                        false -> xa_air_ni_try_join_pair(al_nth(1, Pr), al_nth(0, Pr), Blk, PredCnt, Blocks, Blkidx, Valtbl)
                    end;
                false -> nil
            end,
            xa_air_ni_scan_joins(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                PredsM,
                PredCnt,
                Blkidx,
                Valtbl,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, B, Hit)
                end
            )
    end.

%% Return `(sar-src)` when `v` is defined as `(l.sar (var x) (i 3))`, else nil.
% local
xa_air_ni_sar3_src(V, Valtbl, Blocks) ->
    Site = xa_air_opt_licm_site(V, Valtbl, Blocks),
    case ((Site =:= nil orelse Site =:= []) orelse al_null(al_nth(1, Site))) of
        true -> nil;
        false ->
            Ins = al_nth(1, Site),
            As = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.sar") andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                al_null(al_cdr(al_cdr(As))) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                true -> xa_air_v_op_arg1(al_nth(0, As));
                false -> nil
            end
    end.

%% True when `v` of type `T` (`"i32"`) is mathematically guaranteed to fit signed `i32`.
% local
xa_air_ni_val_fits_p(V, Ty, Valtbl, Blocks) ->
    Site = xa_air_opt_licm_site(V, Valtbl, Blocks),
    case ((Site =:= nil orelse Site =:= []) orelse al_null(al_nth(1, Site))) of
        true -> nil;
        false ->
            Ins = al_nth(1, Site),
            As = xa_air_inst_args(Ins),
            case (not ((al_str(xa_air_inst_op(Ins)) =:= "l.trunc") andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var))) of
                true -> nil;
                false ->
                    Src = xa_air_v_op_arg1(al_nth(1, As)),
                    Ss = xa_air_opt_licm_site(Src, Valtbl, Blocks),
                    Sins = case (is_list(Ss) andalso Ss =/= []) of
                        true -> al_nth(1, Ss);
                        false -> nil
                    end,
                    case (Sins =:= nil orelse Sins =:= []) of
                        true -> nil;
                        false ->
                            Sop = al_str(xa_air_inst_op(Sins)),
                            Sas = xa_air_inst_args(Sins),
                            case (Ty =:= "i32") of
                                true -> case case (Sop =:= "l.sext") of
                                    true ->
                                        case (is_list(Sas) andalso Sas =/= []) of
                                            true ->
                                                case al_pairp(al_cdr(Sas)) of
                                                    true ->
                                                        case (xa_air_v_op_tag(al_nth(1, Sas)) =:= var) of
                                                            true ->
                                                                begin
                                                                    St = xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, Sas)), Valtbl),
                                                                    case xa_air_v_type_is_p(St, "i32") of
                                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                        _ ->
                                                                            case xa_air_v_type_is_p(St, "i16") of
                                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                _ ->
                                                                                    xa_air_v_type_is_p(St, "i8")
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
                                end of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case case (Sop =:= "l.zext") of
                                            true ->
                                                case (is_list(Sas) andalso Sas =/= []) of
                                                    true ->
                                                        case al_pairp(al_cdr(Sas)) of
                                                            true ->
                                                                case (xa_air_v_op_tag(al_nth(1, Sas)) =:= var) of
                                                                    true ->
                                                                        begin
                                                                            St_1 = xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, Sas)), Valtbl),
                                                                            case xa_air_v_type_is_p(St_1, "i16") of
                                                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                                _ ->
                                                                                    xa_air_v_type_is_p(St_1, "i8")
                                                                            end
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end of
                                            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                            _ ->
                                                case (Sop =:= "l.sar") of
                                                    true ->
                                                        case (is_list(Sas) andalso Sas =/= []) of
                                                            true ->
                                                                case al_pairp(al_cdr(Sas)) of
                                                                    true ->
                                                                        case (xa_air_v_op_tag(al_nth(0, Sas)) =:= var) of
                                                                            true ->
                                                                                case (xa_air_v_op_tag(al_nth(1, Sas)) =:= 'imm-i') of
                                                                                    true ->
                                                                                        case (xa_air_v_op_arg1(al_nth(1, Sas)) =:= 3) of
                                                                                            true ->
                                                                                                begin
                                                                                                    Ms = xa_air_opt_licm_site(xa_air_v_op_arg1(al_nth(0, Sas)), Valtbl, Blocks),
                                                                                                    Mi = case (is_list(Ms) andalso Ms =/= []) of
                                                                                                        true -> al_nth(1, Ms);
                                                                                                        false -> nil
                                                                                                    end,
                                                                                                    case (not (Mi =:= nil orelse Mi =:= [])) of
                                                                                                        true ->
                                                                                                            case (al_str(xa_air_inst_op(Mi)) =:= "l.and") of
                                                                                                                true ->
                                                                                                                    case al_pairp(xa_air_inst_args(Mi)) of
                                                                                                                        true ->
                                                                                                                            case al_pairp(al_cdr(xa_air_inst_args(Mi))) of
                                                                                                                                true ->
                                                                                                                                    case (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Mi))) =:= 'imm-i') of
                                                                                                                                        true ->
                                                                                                                                            begin
                                                                                                                                                M = xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Mi))),
                                                                                                                                                (is_number(M) andalso (not is_float(M)) andalso (M >= 0) andalso (M =< 2147483640))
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
                                                end
                                        end
                                end;
                                false -> nil
                            end
                    end
            end
    end.

%% Canonical source key for a truncated value `v` (used to verify `B_fast` and `ptw_cv` store the exact same value).
% local
xa_air_ni_trunc_key(V, Valtbl, Blocks) ->
    Site = xa_air_opt_licm_site(V, Valtbl, Blocks),
    case ((Site =:= nil orelse Site =:= []) orelse al_null(al_nth(1, Site))) of
        true -> ("v:" ++ V);
        false ->
            Ins = al_nth(1, Site),
            As = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.trunc") andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                true ->
                    Src = xa_air_v_op_arg1(al_nth(1, As)),
                    S3 = xa_air_ni_sar3_src(Src, Valtbl, Blocks),
                    case (S3 =:= nil orelse S3 =:= []) of
                        true -> ("t:" ++ Src);
                        false -> ("s3:" ++ S3)
                    end;
                false -> ("v:" ++ V)
            end
    end.

%% Extract `(base . k)` if `v` is defined by `(l.add (var base) (imm-i k))`, else nil.
% local
xa_air_ni_addk(V, Valtbl, Blocks) ->
    Site = xa_air_opt_licm_site(V, Valtbl, Blocks),
    case ((Site =:= nil orelse Site =:= []) orelse al_null(al_nth(1, Site))) of
        true -> nil;
        false ->
            Ins = al_nth(1, Site),
            As = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.add") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                true -> al_cons(xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As)));
                false -> nil
            end
    end.

%% True when `ci` and `idx` denote the exact same i64 index expression (same var, same `sar3`, or same `l.add base k`).
% local
xa_air_ni_same_idx_p(Ci, Idx, Valtbl, Blocks) ->
    case (Ci =:= Idx) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case begin
                S1 = xa_air_ni_sar3_src(Ci, Valtbl, Blocks),
                S2 = xa_air_ni_sar3_src(Idx, Valtbl, Blocks),
                ((not (S1 =:= nil orelse S1 =:= [])) andalso (S1 =:= S2))
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    begin
                        A1 = xa_air_ni_addk(Ci, Valtbl, Blocks),
                        A2 = xa_air_ni_addk(Idx, Valtbl, Blocks),
                        ((not (A1 =:= nil orelse A1 =:= [])) andalso (A1 =:= A2))
                    end
            end
    end.

%% Inspect `B_fast` for a single pure `l.storex` using `idx` (or `idx = base + k` folded into `disp = disp0 + k*sc`).
% local
xa_air_ni_fast_store(Blk, Idx, Valtbl, Blocks) ->
    Insts = xa_air_blk_insts(Blk),
    Ak = xa_air_ni_addk(Idx, Valtbl, Blocks),
    xa_air_ni_fast_store_loop(Insts, 0, al_len(Insts), Idx, Ak, nil).

% local
% -spec xa_air_ni_fast_store_loop(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ni_fast_store_loop(Insts, I, N, Idx, Ak, Found) ->
    case (I >= N) of
        true -> Found;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case (Op =:= "l.storex") of
                true -> case ((not (Found =:= nil orelse Found =:= [])) orelse
                    (not (xa_list_len(As) =:= 6)) orelse
                    (not (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type')) orelse
                    (not (xa_air_v_op_tag(al_nth(1, As)) =:= var)) orelse
                    (not (xa_air_v_op_tag(al_nth(2, As)) =:= var)) orelse
                    (not (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i')) orelse
                    (not (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i')) orelse
                    (not (xa_air_v_op_tag(al_nth(5, As)) =:= var))) of
                    true -> nil;
                    false ->
                        Iv = xa_air_v_op_arg1(al_nth(2, As)),
                        Sc = xa_air_v_op_arg1(al_nth(3, As)),
                        Dp = xa_air_v_op_arg1(al_nth(4, As)),
                        Ndp = case (Iv =:= Idx) of
                            true -> Dp;
                            false -> case ((is_list(Ak) andalso Ak =/= []) andalso
                                (Iv =:= al_car(Ak)) andalso
                                is_number(Sc) andalso
                                is_number(Dp) andalso
                                is_number(al_cdr(Ak))) of
                                true -> (Dp - (al_cdr(Ak) * Sc));
                                false -> nil
                            end
                        end,
                        case (Ndp =:= nil orelse Ndp =:= []) of
                            true -> nil;
                            false ->
                                xa_air_ni_fast_store_loop(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Idx,
                                    Ak,
                                    [
                                        I,
                                        al_str(xa_air_v_op_arg1(al_nth(0, As))),
                                        xa_air_v_op_arg1(al_nth(1, As)),
                                        Sc,
                                        Ndp,
                                        xa_air_v_op_arg1(al_nth(5, As))
                                    ]
                                )
                        end
                end;
                false -> case ((Op =:= "l.sar") orelse
                    (Op =:= "l.trunc") orelse
                    (Op =:= "l.and") orelse
                    (Op =:= "l.val.bits")) of
                    true -> case al_truthy(xa_air_ni_ops_has_var_p(As, Idx)) of
                        true -> nil;
                        false -> xa_air_ni_fast_store_loop(Insts, al_wrap((I + 1)), N, Idx, Ak, Found)
                    end;
                    false -> nil
                end
            end
    end.

% local
xa_air_ni_ops_has_var_p(As, V) ->
    case (As =:= nil orelse As =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(As)) =:= var) andalso (xa_air_v_op_arg1(al_car(As)) =:= V)) of
            true -> true;
            false -> xa_air_ni_ops_has_var_p(al_cdr(As), V)
        end
    end.

%% Verify `ptw_st` matches `B_fast`'s `(ty base sc disp val)` store and exact same terminator.
% local
xa_air_ni_check_ptw_st(StBlk, BiNm, FInfo, FTerm, Valtbl, Blocks) ->
    Insts = xa_air_blk_insts(StBlk),
    Tm = xa_air_blk_term(StBlk),
    case (al_len(Insts) =:= 1) of
        true ->
            case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    case (not (FTerm =:= nil orelse FTerm =:= [])) of
                        true ->
                            case (al_str(xa_air_term_op(Tm)) =:= al_str(xa_air_term_op(FTerm))) of
                                true ->
                                    case (xa_air_term_args(Tm) =:= xa_air_term_args(FTerm)) of
                                        true ->
                                            begin
                                                Ins = al_at(Insts, 0),
                                                As = xa_air_inst_args(Ins),
                                                ((al_str(xa_air_inst_op(Ins)) =:= "l.storex") andalso
                                                    (xa_list_len(As) =:= 6) andalso
                                                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                                                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= al_nth(1, FInfo)) andalso
                                                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                                    (xa_air_v_op_arg1(al_nth(1, As)) =:= al_nth(2, FInfo)) andalso
                                                    (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                                                    (xa_air_v_op_arg1(al_nth(2, As)) =:= BiNm) andalso
                                                    (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                                                    (xa_air_v_op_arg1(al_nth(3, As)) =:= al_nth(3, FInfo)) andalso
                                                    (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                                                    (xa_air_v_op_arg1(al_nth(4, As)) =:= al_nth(4, FInfo)) andalso
                                                    (xa_air_v_op_tag(al_nth(5, As)) =:= var) andalso
                                                    (xa_air_ni_trunc_key(xa_air_v_op_arg1(al_nth(5, As)), Valtbl, Blocks) =:= xa_air_ni_trunc_key(al_nth(5, FInfo), Valtbl, Blocks)))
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

%% True when every instruction in `blk` is strictly pure (zero memory/call/trap side effects).
% local
xa_air_ni_blk_pure_p(Blk) ->
    Insts = xa_air_blk_insts(Blk),
    xa_air_ni_blk_pure_loop(Insts, 0, al_len(Insts)).

% local
% -spec xa_air_ni_blk_pure_loop(list(), integer(), integer()) -> any().
xa_air_ni_blk_pure_loop(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Insts, I))),
            case ((Op =:= "l.sar") orelse
                (Op =:= "l.ult") orelse
                (Op =:= "l.lt") orelse
                (Op =:= "l.add") orelse
                (Op =:= "l.val.bits") orelse
                (Op =:= "l.trunc") orelse
                (Op =:= "l.sext") orelse
                (Op =:= "l.zext") orelse
                (Op =:= "l.eq")) of
                true -> xa_air_ni_blk_pure_loop(Insts, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% True when `ng-blk`'s branch condition `cn` is literally `(l.lt (var ci) (i 0))`.
% local
xa_air_ni_lt0_p(Cn, Ci, Valtbl, Blocks) ->
    Site = xa_air_opt_licm_site(Cn, Valtbl, Blocks),
    case ((Site =:= nil orelse Site =:= []) orelse al_null(al_nth(1, Site))) of
        true -> nil;
        false ->
            Ins = al_nth(1, Site),
            As = xa_air_inst_args(Ins),
            ((al_str(xa_air_inst_op(Ins)) =:= "l.lt") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= Ci) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 0))
    end.

%% True when `cv-blk`'s branch condition `cn` is literally `(l.eq sx iv)` where `sx = (l.sext i64 tr)` and
%% `tr = (l.trunc i32 iv)` (exact i32 roundtrip range check on the stored value `st-val`).
% local
xa_air_ni_i32_rok_p(Cn, StVal, Valtbl, Blocks) ->
    Site = xa_air_opt_licm_site(Cn, Valtbl, Blocks),
    case ((Site =:= nil orelse Site =:= []) orelse al_null(al_nth(1, Site))) of
        true -> nil;
        false ->
            Ins = al_nth(1, Site),
            As = xa_air_inst_args(Ins),
            case (not ((al_str(xa_air_inst_op(Ins)) =:= "l.eq") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var))) of
                true -> nil;
                false ->
                    V0 = xa_air_v_op_arg1(al_nth(0, As)),
                    V1 = xa_air_v_op_arg1(al_nth(1, As)),
                    S0 = xa_air_opt_licm_site(V0, Valtbl, Blocks),
                    I0 = case (is_list(S0) andalso S0 =/= []) of
                        true -> al_nth(1, S0);
                        false -> nil
                    end,
                    S1 = xa_air_opt_licm_site(V1, Valtbl, Blocks),
                    I1 = case (is_list(S1) andalso S1 =/= []) of
                        true -> al_nth(1, S1);
                        false -> nil
                    end,
                    Sxi = case ((not (I0 =:= nil orelse I0 =:= [])) andalso (al_str(xa_air_inst_op(I0)) =:= "l.sext")) of
                        true -> al_cons(I0, V1);
                        false -> case ((not (I1 =:= nil orelse I1 =:= [])) andalso (al_str(xa_air_inst_op(I1)) =:= "l.sext")) of
                            true -> al_cons(I1, V0);
                            false -> nil
                        end
                    end,
                    SxAs = case (Sxi =:= nil orelse Sxi =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(al_car(Sxi))
                    end,
                    TrNm = case ((is_list(SxAs) andalso SxAs =/= []) andalso
                        al_pairp(al_cdr(SxAs)) andalso
                        (xa_air_v_op_tag(al_nth(1, SxAs)) =:= var)) of
                        true -> xa_air_v_op_arg1(al_nth(1, SxAs));
                        false -> nil
                    end,
                    Ts = case (TrNm =:= nil orelse TrNm =:= []) of
                        true -> nil;
                        false -> xa_air_opt_licm_site(TrNm, Valtbl, Blocks)
                    end,
                    Ti = case (is_list(Ts) andalso Ts =/= []) of
                        true -> al_nth(1, Ts);
                        false -> nil
                    end,
                    Tas = case (Ti =:= nil orelse Ti =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Ti)
                    end,
                    ((not (TrNm =:= nil orelse TrNm =:= [])) andalso
                        (TrNm =:= StVal) andalso
                        (not (Ti =:= nil orelse Ti =:= [])) andalso
                        (al_str(xa_air_inst_op(Ti)) =:= "l.trunc") andalso
                        (xa_list_len(Tas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(1, Tas)) =:= al_cdr(Sxi)))
            end
    end.

%% Verify `ptw_neg -> ptw_ng2 -> ptw_cv -> ptw_st` tail matches `B_fast` (shared by 2-hop `B_cold` and direct `ptw_neg`).
% local
xa_air_ni_ptw_neg_tail_ok_p(NgBlk, Ci, Ln, CvId0, FInfo, FTerm, Blocks, Blkidx, Valtbl) ->
    NgTm = xa_air_blk_term(NgBlk),
    NgAs = case (NgTm =:= nil orelse NgTm =:= []) of
        true -> nil;
        false -> xa_air_term_args(NgTm)
    end,
    Ng2Id = case (al_truthy(xa_air_ni_blk_pure_p(NgBlk)) andalso
        (not (NgTm =:= nil orelse NgTm =:= [])) andalso
        (al_str(xa_air_term_op(NgTm)) =:= "br") andalso
        (is_list(NgAs) andalso NgAs =/= []) andalso
        al_pairp(al_cdr(NgAs)) andalso
        (xa_air_v_op_tag(al_nth(0, NgAs)) =:= var) andalso
        al_truthy(xa_air_ni_lt0_p(xa_air_v_op_arg1(al_nth(0, NgAs)), Ci, Valtbl, Blocks)) andalso
        (xa_air_v_op_tag(al_nth(1, NgAs)) =:= 'blk-ref')) of
        true -> maps:get(xa_air_v_op_arg1(al_nth(1, NgAs)), Blkidx, nil);
        false -> nil
    end,
    Ng2Blk = case (Ng2Id =:= nil orelse Ng2Id =:= []) of
        true -> nil;
        false -> al_at(Blocks, Ng2Id)
    end,
    Ng2Tm = case (Ng2Blk =:= nil orelse Ng2Blk =:= []) of
        true -> nil;
        false -> xa_air_blk_term(Ng2Blk)
    end,
    Ng2As = case (Ng2Tm =:= nil orelse Ng2Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Ng2Tm)
    end,
    CvId = case (not (CvId0 =:= nil orelse CvId0 =:= [])) of
        true -> CvId0;
        false -> case ((not (Ng2Tm =:= nil orelse Ng2Tm =:= [])) andalso
            (al_str(xa_air_term_op(Ng2Tm)) =:= "br") andalso
            (is_list(Ng2As) andalso Ng2As =/= []) andalso
            al_pairp(al_cdr(Ng2As)) andalso
            (xa_air_v_op_tag(al_nth(1, Ng2As)) =:= 'blk-ref')) of
            true -> maps:get(xa_air_v_op_arg1(al_nth(1, Ng2As)), Blkidx, nil);
            false -> nil
        end
    end,
    case ((Ng2Blk =:= nil orelse Ng2Blk =:= []) orelse (CvId =:= nil orelse CvId =:= [])) of
        true -> nil;
        false ->
            CvBlk = al_at(Blocks, CvId),
            CvPs = xa_air_blk_params(CvBlk),
            BiNm = case ((is_list(CvPs) andalso CvPs =/= []) andalso al_null(al_cdr(CvPs))) of
                true -> xa_air_v_dst_name(al_car(CvPs));
                false -> nil
            end,
            CvTm = xa_air_blk_term(CvBlk),
            CvOp = case (CvTm =:= nil orelse CvTm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(CvTm))
            end,
            CvAs = case (CvTm =:= nil orelse CvTm =:= []) of
                true -> nil;
                false -> xa_air_term_args(CvTm)
            end,
            StId = case ((CvOp =:= "br") andalso
                (is_list(CvAs) andalso CvAs =/= []) andalso
                al_pairp(al_cdr(CvAs)) andalso
                (xa_air_v_op_tag(al_nth(0, CvAs)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, CvAs)) =:= 'blk-ref') andalso
                al_truthy(xa_air_ni_val_fits_p(al_nth(5, FInfo), al_nth(1, FInfo), Valtbl, Blocks))) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(1, CvAs)), Blkidx, nil);
                false -> case ((CvOp =:= "jump") andalso
                    (is_list(CvAs) andalso CvAs =/= []) andalso
                    (xa_air_v_op_tag(al_nth(0, CvAs)) =:= 'blk-ref')) of
                    true -> maps:get(xa_air_v_op_arg1(al_nth(0, CvAs)), Blkidx, nil);
                    false -> nil
                end
            end,
            StBlk = case (StId =:= nil orelse StId =:= []) of
                true -> nil;
                false -> al_at(Blocks, StId)
            end,
            case (not (StBlk =:= nil orelse StBlk =:= [])) of
                true ->
                    case (not (BiNm =:= nil orelse BiNm =:= [])) of
                        true ->
                            case al_truthy(xa_air_ni_blk_pure_p(CvBlk)) of
                                true ->
                                    case al_truthy(xa_air_ni_neg_step_p(Ng2Blk, Ci, Ln, xa_air_blk_name(CvBlk), Valtbl, Blocks)) of
                                        true ->
                                            case al_truthy(xa_air_ni_check_ptw_st(StBlk, BiNm, FInfo, FTerm, Valtbl, Blocks)) of
                                                true ->
                                                    case (CvOp =:= "jump") of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            begin
                                                                StAs = xa_air_inst_args(al_at(xa_air_blk_insts(StBlk), 0)),
                                                                xa_air_ni_i32_rok_p(
                                                                    xa_air_v_op_arg1(al_nth(0, CvAs)),
                                                                    xa_air_v_op_arg1(al_nth(5, StAs)),
                                                                    Valtbl,
                                                                    Blocks
                                                                )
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
            end
    end.

%% Verify cold PTW fallback chain (`B_cold -> ptw_neg -> ...` OR direct `ptw_neg -> ...`) is strictly pure & matches `B_fast`.
% local
xa_air_ni_ptw_cold_ok_p(CBlk, Idx, Ln, FInfo, FTerm, Blocks, Blkidx, Valtbl) ->
    Tm = xa_air_blk_term(CBlk),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
        (not al_truthy(xa_air_ni_blk_pure_p(CBlk)))) of
        true -> nil;
        false ->
            As = xa_air_term_args(Tm),
            case ((not (is_list(As) andalso As =/= [])) orelse
                (not al_pairp(al_cdr(As))) orelse
                (not al_pairp(al_cdr(al_cdr(As)))) orelse
                (not (xa_air_v_op_tag(al_nth(0, As)) =:= var))) of
                true -> nil;
                false ->
                    Cn = xa_air_v_op_arg1(al_nth(0, As)),
                    Up = xa_air_ni_ult_pair(Cn, Valtbl, Blocks),
                    case ((not (Up =:= nil orelse Up =:= [])) andalso
                        (al_cdr(Up) =:= Ln) andalso
                        al_truthy(xa_air_ni_same_idx_p(al_car(Up), Idx, Valtbl, Blocks)) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'blk-ref') andalso
                        (xa_air_v_op_tag(al_nth(2, As)) =:= 'blk-ref')) of
                        true -> CvId = maps:get(xa_air_v_op_arg1(al_nth(1, As)), Blkidx, nil),
                        NgId = maps:get(xa_air_v_op_arg1(al_nth(2, As)), Blkidx, nil),
                        case (not (CvId =:= nil orelse CvId =:= [])) of
                            true ->
                                case (not (NgId =:= nil orelse NgId =:= [])) of
                                    true ->
                                        xa_air_ni_ptw_neg_tail_ok_p(
                                            al_at(Blocks, NgId),
                                            al_car(Up),
                                            Ln,
                                            CvId,
                                            FInfo,
                                            FTerm,
                                            Blocks,
                                            Blkidx,
                                            Valtbl
                                        );
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case al_truthy(xa_air_ni_lt0_p(Cn, Idx, Valtbl, Blocks)) of
                            true -> xa_air_ni_ptw_neg_tail_ok_p(CBlk, Idx, Ln, nil, FInfo, FTerm, Blocks, Blkidx, Valtbl);
                            false -> nil
                        end
                    end
            end
    end.

%% Rewrite index (and canonical `disp`) of `l.storex` at `si` in `blk` to `jidx`.
% local
% -spec xa_air_ni_rw_fast_blk(any(), integer(), any(), any()) -> any().
xa_air_ni_rw_fast_blk(Blk, Si, Jidx, Disp) ->
    Insts = xa_air_blk_insts(Blk),
    Ins = al_at(Insts, Si),
    As = xa_air_inst_args(Ins),
    Nas = [al_nth(0, As), al_nth(1, As), [var, Jidx], al_nth(3, As), ['imm-i', Disp], al_nth(5, As)],
    Nins = xa_air_mk_inst(
        nil,
        "l.storex",
        Nas,
        xa_air_inst_facts(Ins),
        xa_air_inst_src(Ins),
        xa_air_inst_attrs(Ins)
    ),
    Ninsts = xa_air_list_to_vec(xa_air_ni_vec_set_list(Insts, 0, al_len(Insts), Si, Nins, nil)),
    xa_air_mk_blk(
        xa_air_blk_id(Blk),
        xa_air_blk_name(Blk),
        xa_air_blk_params(Blk),
        Ninsts,
        xa_air_blk_term(Blk),
        xa_air_blk_attrs(Blk)
    ).

% local
% -spec xa_air_ni_vec_set_list(list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_ni_vec_set_list(V, I, N, Si, Nv, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_ni_vec_set_list(
                V,
                al_wrap((I + 1)),
                N,
                Si,
                Nv,
                al_cons(case (I =:= Si) of
                    true -> Nv;
                    false -> al_at(V, I)
                end, Acc)
            )
    end.

%% RPO dominator walk rewriting dominated `*-vec-ref` diamonds and `*-vec-set` fast+ptw_neg pairs.
% local
xa_air_ni_rpo(Rpo, Blocks, Blkidx, PredCnt, Idom, Valtbl, JoinM, EnvM, Edits) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Edits;
        false ->
            B = al_car(Rpo),
            Blk = case maps:is_key(B, Edits) of
                true -> maps:get(B, Edits, nil);
                false -> al_at(Blocks, B)
            end,
            Id = case (B > 0) of
                true -> maps:get(B, Idom, nil);
                false -> nil
            end,
            Env0 = case (Id =:= nil orelse Id =:= []) of
                true -> #{};
                false ->
                    Ev = maps:get(Id, EnvM, nil),
                    case (Ev =:= nil orelse Ev =:= []) of
                        true -> #{};
                        false -> Ev
                    end
            end,
            Jh = maps:get(B, JoinM, nil),
            Env = case (Jh =:= nil orelse Jh =:= []) of
                true -> Env0;
                false -> al_put(Env0, (al_str(al_len(al_nth(0, Jh))) ++ ":" ++ al_nth(0, Jh) ++ ":" ++ al_nth(1, Jh)), al_nth(2, Jh))
            end,
            Tm = xa_air_blk_term(Blk),
            Nedits = case ((al_len(Env) =:= 0) orelse
                (Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
                true -> Edits;
                false ->
                    As = xa_air_term_args(Tm),
                    case ((not (is_list(As) andalso As =/= [])) orelse
                        (not al_pairp(al_cdr(As))) orelse
                        (not al_pairp(al_cdr(al_cdr(As)))) orelse
                        (not (xa_air_v_op_tag(al_nth(0, As)) =:= var))) of
                        true -> Edits;
                        false ->
                            Up = xa_air_ni_ult_pair(xa_air_v_op_arg1(al_nth(0, As)), Valtbl, Blocks),
                            Jidx = case (Up =:= nil orelse Up =:= []) of
                                true -> nil;
                                false -> maps:get((al_str(al_len(al_car(Up))) ++ ":" ++ al_car(Up) ++ ":" ++ al_cdr(Up)), Env, nil)
                            end,
                            Tr = al_nth(1, As),
                            Fr = al_nth(2, As),
                            case (Jidx =:= nil orelse Jidx =:= []) of
                                true -> Edits;
                                false -> case ((xa_air_v_op_tag(Tr) =:= 'blk-ref') andalso
                                    (xa_air_v_op_tag(Fr) =:= 'blk-ref') andalso
                                    al_null(xa_air_v_op_arg2(Fr)) andalso
                                    al_truthy(begin
                                        Ta = xa_air_v_op_arg2(Tr),
                                        Fid = maps:get(xa_air_v_op_arg1(Fr), Blkidx, nil),
                                        case (is_list(Ta) andalso Ta =/= []) of
                                            true ->
                                                case al_null(al_cdr(Ta)) of
                                                    true ->
                                                        case (xa_air_v_op_tag(al_car(Ta)) =:= var) of
                                                            true ->
                                                                case (xa_air_v_op_arg1(al_car(Ta)) =:= al_car(Up)) of
                                                                    true ->
                                                                        case (not (Fid =:= nil orelse Fid =:= [])) of
                                                                            true ->
                                                                                case (maps:get(Fid, PredCnt, nil) =:= 1) of
                                                                                    true ->
                                                                                        xa_air_ni_neg_step_p(
                                                                                            al_at(Blocks, Fid),
                                                                                            al_car(Up),
                                                                                            al_cdr(Up),
                                                                                            xa_air_v_op_arg1(Tr),
                                                                                            Valtbl,
                                                                                            Blocks
                                                                                        );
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
                                        end
                                    end)) of
                                    true -> Nt = xa_air_mk_term(
                                        "jump",
                                        [['blk-ref', xa_air_v_op_arg1(Tr), [[var, Jidx]]]],
                                        xa_air_term_src(Tm),
                                        xa_air_term_attrs(Tm)
                                    ),
                                    al_put(Edits, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    xa_air_blk_insts(Blk),
    Nt,
    xa_air_blk_attrs(Blk)
));
                                    false -> case ((xa_air_v_op_tag(Tr) =:= 'blk-ref') andalso
                                        al_null(xa_air_v_op_arg2(Tr)) andalso
                                        (xa_air_v_op_tag(Fr) =:= 'blk-ref') andalso
                                        al_null(xa_air_v_op_arg2(Fr))) of
                                        true -> Tid = maps:get(xa_air_v_op_arg1(Tr), Blkidx, nil),
                                        Fid_1 = maps:get(xa_air_v_op_arg1(Fr), Blkidx, nil),
                                        Fblk = case ((not (Tid =:= nil orelse Tid =:= [])) andalso
                                            (maps:get(Tid, PredCnt, nil) =:= 1) andalso
                                            (not maps:is_key(Tid, Edits))) of
                                            true -> al_at(Blocks, Tid);
                                            false -> nil
                                        end,
                                        Cblk = case ((not (Fid_1 =:= nil orelse Fid_1 =:= [])) andalso (maps:get(Fid_1, PredCnt, nil) =:= 1)) of
                                            true -> al_at(Blocks, Fid_1);
                                            false -> nil
                                        end,
                                        Finfo = case ((not (Fblk =:= nil orelse Fblk =:= [])) andalso (not (Cblk =:= nil orelse Cblk =:= []))) of
                                            true -> xa_air_ni_fast_store(Fblk, al_car(Up), Valtbl, Blocks);
                                            false -> nil
                                        end,
                                        case ((not (Finfo =:= nil orelse Finfo =:= [])) andalso
                                            al_truthy(xa_air_ni_ptw_cold_ok_p(
                                                Cblk,
                                                al_car(Up),
                                                al_cdr(Up),
                                                Finfo,
                                                xa_air_blk_term(Fblk),
                                                Blocks,
                                                Blkidx,
                                                Valtbl
                                            ))) of
                                            true ->
                                                Nt_1 = xa_air_mk_term(
                                                    "jump",
                                                    [['blk-ref', xa_air_v_op_arg1(Tr), nil]],
                                                    xa_air_term_src(Tm),
                                                    xa_air_term_attrs(Tm)
                                                ),
                                                al_put(al_put(Edits, Tid, xa_air_ni_rw_fast_blk(Fblk, al_nth(0, Finfo), Jidx, al_nth(4, Finfo))), B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    xa_air_blk_insts(Blk),
    Nt_1,
    xa_air_blk_attrs(Blk)
));
                                            false -> Edits
                                        end;
                                        false -> Edits
                                    end
                                end
                            end
                    end
            end,
            xa_air_ni_rpo(
                al_cdr(Rpo),
                Blocks,
                Blkidx,
                PredCnt,
                Idom,
                Valtbl,
                JoinM,
                al_put(EnvM, B, Env),
                Nedits
            )
    end.

%% Public entry: Normalized-index domination over `-O2` functions.
xa_air_opt_l_norm_idx_fn(Fn) ->
    Attrs = xa_air_fn_attrs(Fn),
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((Nb < 4) orelse
        (not (al_truthy(xa_air_v_has_attr_p(Attrs, "loop-opt")) orelse
            al_truthy(xa_air_v_has_attr_p(Attrs, "no-tc")) orelse
            al_truthy(xa_air_v_has_attr_p(Attrs, "noguard"))))) of
        true -> Fn;
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Valtbl = xa_air_fn_valtbl(Fn),
            Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            PredCnt = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Blkidx, #{}),
            JoinM = xa_air_ni_scan_joins(Blocks, 0, Nb, PredsM, PredCnt, Blkidx, Valtbl, #{}),
            case (al_len(JoinM) =:= 0) of
                true -> Fn;
                false ->
                    Edits = xa_air_ni_rpo(Rpo, Blocks, Blkidx, PredCnt, Idom, Valtbl, JoinM, #{}, #{}),
                    case (al_len(Edits) =:= 0) of
                        true -> Fn;
                        false -> xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn_bi(Fn, xa_air_opt_h_merge_blks(Blocks, 0, Nb, Edits, nil), Blkidx))
                    end
            end
    end.

%% Stamp `"fix"` onto any `val` param whose closed-world KD seed is a singleton tagged-fixnum constant `(w . w)` with `(w & 7) == 0`.
% local
xa_air_opt_kd_stamp_fix_ps(Ps, Tup, Acc, Chg) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Tup =:= nil orelse Tup =:= [])) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            P = al_car(Ps),
            Iv = al_car(Tup),
            Fs = xa_air_v_param_facts(P),
            AddP = ((is_list(Iv) andalso Iv =/= []) andalso
                (al_str(xa_air_v_param_type(P)) =:= "val") andalso
                (al_car(Iv) == al_cdr(Iv)) andalso
                (xa_air_opt_kb_and(al_car(Iv), 7) == 0) andalso
                (not al_truthy(xa_air_v_has_fact_p(Fs, "fix")))),
            Np = case al_truthy(AddP) of
                true -> [xa_air_v_param_name(P), xa_air_v_param_type(P), al_cons("fix", Fs)];
                false -> P
            end,
            xa_air_opt_kd_stamp_fix_ps(
                al_cdr(Ps),
                al_cdr(Tup),
                al_cons(Np, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> AddP end
            )
    end.

%% Sync proven singleton-fixnum KD entry seeds onto `fn` and entry-block params when entry has no internal predecessors.
xa_air_opt_kd_stamp_fix_fn(Fn, Tup) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case ((Nb =:= 0) orelse
        al_truthy(xa_air_opt_h_inline_entry_has_pred_p(Blks, 0, Nb, xa_air_fn_blkidx(Fn)))) of
        true -> Fn;
        false ->
            B0 = al_at(Blks, 0),
            Fp = xa_air_opt_kd_stamp_fix_ps(xa_air_fn_params(Fn), Tup, nil, nil),
            Bp = xa_air_opt_kd_stamp_fix_ps(xa_air_blk_params(B0), Tup, nil, nil),
            case ((not al_truthy(al_cdr(Fp))) andalso (not al_truthy(al_cdr(Bp)))) of
                true -> Fn;
                false ->
                    Nb0 = xa_air_mk_blk(
                        0,
                        xa_air_blk_name(B0),
                        al_car(Bp),
                        xa_air_blk_insts(B0),
                        xa_air_blk_term(B0),
                        xa_air_blk_attrs(B0)
                    ),
                    Nblks = xa_air_opt_h_merge_blks(Blks, 0, Nb, al_put(#{}, 0, Nb0), nil),
                    Fn1 = xa_air_mk_fn(
                        xa_air_fn_name(Fn),
                        al_car(Fp),
                        xa_air_fn_rets(Fn),
                        xa_air_fn_effects(Fn),
                        xa_air_fn_caps(Fn),
                        Nblks,
                        #{},
                        nil,
                        #{},
                        xa_air_fn_attrs(Fn)
                    ),
                    xa_air_opt_rebuild_fn(Fn1, Nblks)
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

