% [Alien pure view (erlang) | 148 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_leaf_bail_lbl/1, xa_be_leaf_fast_lbl/1, xa_be_leaf_slow_lbl/1, xa_be_leaf_ctx_data_map/2, xa_be_leaf_nojt_fn/2, xa_be_leaf_nojt_arms/5, xa_be_leaf_nojt_bmap/3, xa_be_leaf_nojt_succs/1, xa_be_leaf_nojt_reach_p/5, xa_be_leaf_nojt_p/1, xa_be_leaf_nojt_max_arms/0, xa_be_leaf_nojt_jinfo/2, xa_be_leaf_ctx_of/1, xa_be_x64_leaf_bail_lower/2, xa_be_a64_leaf_bail_lower/2, xa_be_leaf_tag_div/7, xa_be_leaf_tag_seg/4, xa_be_leaf_tag_seg_acc/5, xa_be_leaf_op_tag_loc/2, xa_be_x64_leaf_tag_div/9, xa_be_a64_leaf_tag_div/9, xa_be_leaf_div_tag_p/1, xa_be_leaf_keep_div_tag/2, xa_be_leaf_strip_div_tags/2, xa_be_leaf_last/1, xa_be_leaf_butlast/1, xa_be_leaf_mk_desc/7, xa_be_leaf_desc_isa/1, xa_be_leaf_desc_abi/1, xa_be_leaf_desc_framed_p/1, xa_be_leaf_desc_raw_p/1, xa_be_leaf_desc_cs/1, xa_be_leaf_desc_n/1, xa_be_leaf_desc_saves/1, xa_be_leaf_frameless_desc/2, xa_be_leaf_align16/1, xa_be_leaf_save_slots/3, xa_be_leaf_c_abi_plan/1, xa_be_leaf_cls_has_stack_p/1, xa_be_leaf_cls_reg_counts/3, xa_be_x64_leaf_mk_desc_ex/6, xa_be_a64_leaf_mk_desc_ex/5, xa_be_leaf_uniq_p/2, xa_be_leaf_saves_ok_p/5, xa_be_leaf_cs_allowed/2, xa_be_leaf_subset_p/2, xa_be_leaf_desc_ok_p/2, xa_be_x64_leaf_arg_regs/6, xa_be_x64_leaf_slot_moves/3, xa_be_x64_leaf_prologue/1, xa_be_x64_leaf_push_list/2, xa_be_x64_leaf_epilogue/2, xa_be_x64_leaf_pop_rev/2, xa_be_x64_leaf_bail_stub/2, xa_be_x64_leaf_frame_rets/3, xa_be_x64_leaf_fast_body/5, xa_be_x64_leaf_rmask/2, xa_be_x64_leaf_rbit/2, xa_be_x64_leaf_rbits/4, xa_be_x64_leaf_xmms_ok_p/3, xa_be_x64_leaf_i32_p/1, xa_be_x64_leaf_idx_disp/1, xa_be_x64_leaf_idx_ok_p/1, xa_be_x64_leaf_mir_regs/5, xa_be_x64_leaf_spill_p/2, xa_be_x64_leaf_stk_p/3, xa_be_x64_leaf_mir_mem_regs/4, xa_be_x64_leaf_u_succs/4, xa_be_x64_leaf_u_reach/6, xa_be_x64_leaf_u_emit_insts/8, xa_be_x64_leaf_u_emit_blks/8, xa_be_leaf_bail_refs/3, xa_be_leaf_used_cs/3, xa_be_x64_leaf_ra_unframe/1, xa_be_x64_leaf_unframe_exits/2, xa_be_x64_leaf_remap_spills/3, xa_be_x64_leaf_min_neg_rbp/2, xa_be_x64_leaf_uses_rbp_off_p/2, xa_be_leaf_stk_desc_matches_cls_p/3, xa_be_leaf_stk_has_gpr_p/2, xa_be_leaf_promo_find_load/6, xa_be_leaf_promo_skip_conv/4, xa_be_leaf_promo_fp_load_p/2, xa_be_leaf_promo_priv_store_p/2, xa_be_leaf_promo_step/3, xa_be_leaf_promo_walk/8, xa_be_leaf_promo_forwarded_p/7, xa_be_leaf_remap_stk_desc_body_ex/6, xa_be_leaf_remap_stk_desc_loop/10, xa_be_x64_leaf_clone_u_ex/9, xa_be_leaf_c_params_ok_p/1, xa_be_x64_leaf_u_sig_p/3, xa_be_x64_leaf_cabi_split/9, xa_be_x64_leaf_cabi_load_stk/3, xa_be_x64_emit_entry_params_leaf_c_abi/9, xa_be_x64_leaf_param_homes/5, xa_be_x64_leaf_param_homes_loop/8, xa_be_x64_leaf_arg_regs_cls/3, xa_be_x64_leaf_fix_regs_cls/4, xa_be_leaf_cnt_tag61/2, xa_be_x64_leaf_chk_cls/5, xa_be_x64_leaf_chk_cls_loop/6, xa_be_x64_leaf_tag_cls/4, xa_be_x64_leaf_ra_tgt_cs/1, xa_be_x64_leaf_u_compile_plan/6, xa_be_leaf_fn_has_op_p/2, xa_be_leaf_has_op_blks/3, xa_be_leaf_has_op_insts/3, xa_be_leaf_mem_ok_p/2, xa_be_leaf_addr_tag_p/1, xa_be_x64_leaf_u_clone_checked_ex/9, xa_be_x64_leaf_u_try/4, xa_be_x64_leaf_u_try_plain/1, xa_be_x64_leaf_u_try_opt/5, xa_be_leaf_win64_t2_p/1, xa_be_x64_leaf_u_assemble/6, xa_be_x64_leaf_final_ok_p/4, xa_be_leaf_mir_max/0, xa_be_leaf_mir_cap_ok_p/2, xa_be_leaf_prefix_eq_p/3, xa_be_x64_leaf_final_scan/7, xa_be_x64_leaf_emit_tramp3/8, xa_be_x64_leaf_g_early/3, xa_obj_x64_leaf_fast_p/1, xa_obj_x64_unw_has_alloc_p/1, xa_obj_x64_leaf_unw_close/6, xa_be_x64_leaf_code_pushes/3, xa_be_x64_leaf_code_alloc/1, xa_be_x64_leaf_code_alloc_at/2, xa_be_x64_leaf_epi_indep_p/4, xa_be_x64_leaf_epi_pops_p/4, xa_be_leaf_zc_rt_target/2, xa_be_leaf_zc_crypto_match/3, xa_be_x64_leaf_zc_tramp_try/4]).

%% Private bailout label of export c-sym (a dot label: never a symbol).
xa_be_leaf_bail_lbl(CSym) ->
    (".Lleaf_bail_" ++ CSym).

%% Local non-dot fast-body symbol of export c-sym.
xa_be_leaf_fast_lbl(CSym) ->
    ("xa_lf_fast_" ++ CSym).

%% Local non-dot general-trampoline symbol of export c-sym.
xa_be_leaf_slow_lbl(CSym) ->
    ("xa_lf_slow_" ++ CSym).

%% The data map handed to the backend by the clone compilers only: a symbol key no user data label can spell, so the
%% `no-tc` attribute alone (privileged runtime routines carry it too) never enables `leaf_bail` lowering.
xa_be_leaf_ctx_data_map(CSym, Plan) ->
    al_put(#{}, 'xa-leaf-clone-ctx', al_vec(['leaf-ctx', CSym, xa_be_leaf_bail_lbl(CSym), Plan])).

%% lfn with the codegen-only `leaf-nojt` function attribute, added at the clone compile after the translation validator
%% and the `("no-tc" "noguard")` attribute check: the backends lower its switches of at most xa-be-leaf-nojt-max-arms
%% arms as compare chains instead of a jump table (whose table is cmod data the clone compile declines, and whose
%% indirect branch the clone MIR checks reject), so a small dense `case` still compiles to a register-only clone.
%% The attribute is added only while the jump-table switches of lfn total at most that many arms and none of them lies
%% on a CFG cycle, so the converted switches add at most one maximal switch's worth of chained compares per call (switches
%% that were compare chains already are unchanged); larger, more numerous or
%% looping switches keep their jump tables (and so the general path), where the chains would cost more than the entry
%% saves. a64-p picks the AArch64 jump-table rule. The clone stays subject to every independent MIR check.
xa_be_leaf_nojt_fn(Lfn, A64P) ->
    case (xa_be_leaf_nojt_arms(xa_air_fn_blocks(Lfn), 0, xa_air_fn_valtbl(Lfn), A64P, 0) > xa_be_leaf_nojt_max_arms()) of
        true -> Lfn;
        false ->
            xa_air_mk_fn(
                xa_air_fn_name(Lfn),
                xa_air_fn_params(Lfn),
                xa_air_fn_rets(Lfn),
                xa_air_fn_effects(Lfn),
                xa_air_fn_caps(Lfn),
                xa_air_fn_blocks(Lfn),
                xa_air_fn_valtbl(Lfn),
                xa_air_fn_valord(Lfn),
                xa_air_fn_blkidx(Lfn),
                al_cons("leaf-nojt", xa_air_fn_attrs(Lfn))
            )
    end.

%% Total arms of the jump-table switches in blocks i.. of bs (acc running), under the x86-64 or AArch64 rule; a
%% jump-table switch on a CFG cycle counts as over budget. Stops at the first excess, so at most 4 cycle walks run
%% (every jump-table switch has at least 4 arms).
xa_be_leaf_nojt_arms(Bs, I, Valtbl, A64P, Acc) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> Acc;
        false ->
            Blk = xa_air_v_blk_at(Bs, I),
            Tm = xa_air_blk_term(Blk),
            Ji = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "switch")) of
                true ->
                    case al_truthy(A64P) of
                        true -> xa_be_a64_switch_jtbl_info(xa_air_term_args(Tm), Valtbl);
                        false -> xa_be_x64_switch_jtbl_info(xa_air_term_args(Tm), Valtbl)
                    end;
                false -> nil
            end,
            Nacc = case (Ji =:= nil orelse Ji =:= []) of
                true -> Acc;
                false -> al_wrap((Acc + xa_list_len(al_nth(4, Ji))))
            end,
            case (Nacc > xa_be_leaf_nojt_max_arms()) of
                true -> Nacc;
                false -> case ((not (Ji =:= nil orelse Ji =:= [])) andalso
                    al_truthy(xa_be_leaf_nojt_reach_p(
                        Bs,
                        xa_be_leaf_nojt_bmap(Bs, 0, #{}),
                        xa_be_leaf_nojt_succs(Tm),
                        #{},
                        xa_air_blk_name(Blk)
                    ))) of
                    true -> al_wrap((xa_be_leaf_nojt_max_arms() + 1));
                    false -> xa_be_leaf_nojt_arms(Bs, al_wrap((I + 1)), Valtbl, A64P, Nacc)
                end
            end
    end.

%% Map block name -> index for blocks i.. of bs.
xa_be_leaf_nojt_bmap(Bs, I, M) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> M;
        false -> xa_be_leaf_nojt_bmap(Bs, al_wrap((I + 1)), al_put(M, xa_air_blk_name(xa_air_v_blk_at(Bs, I)), I))
    end.

%% Successor block names of terminator tm (every jump, br and switch target; none for ret, trap or a missing term).
xa_be_leaf_nojt_succs(Tm) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_ipa_fwd_names(xa_be_leaf_iv_term_refs(Tm), nil)
    end.

%% True when block target is reachable from the worklist of block names (seen: names already expanded). An unknown
%% name counts as reaching target, so a malformed CFG keeps the jump tables.
xa_be_leaf_nojt_reach_p(Bs, Bmap, Work, Seen, Target) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> nil;
        false -> case (al_car(Work) =:= Target) of
            true -> true;
            false -> case maps:is_key(al_car(Work), Seen) of
                true -> xa_be_leaf_nojt_reach_p(Bs, Bmap, al_cdr(Work), Seen, Target);
                false -> case (not maps:is_key(al_car(Work), Bmap)) of
                    true -> true;
                    false -> xa_be_leaf_nojt_reach_p(
                        Bs,
                        Bmap,
                        xa_append_fast(
                            xa_be_leaf_nojt_succs(xa_air_blk_term(xa_air_v_blk_at(Bs, maps:get(al_car(Work), Bmap, nil)))),
                            al_cdr(Work)
                        ),
                        al_put(Seen, al_car(Work), true),
                        Target
                    )
                end
            end
        end
    end.

%% True when air-fn carries the `leaf-nojt` attribute set by xa-be-leaf-nojt-fn.
xa_be_leaf_nojt_p(AirFn) ->
    xa_air_v_has_attr_p(xa_air_fn_attrs(AirFn), "leaf-nojt").

%% Most arms a `leaf-nojt` switch lowers as a compare chain, and most jump-table arms a clone may convert in total.
xa_be_leaf_nojt_max_arms() ->
    16.

%% Jump-table metadata ji (arms in slot 4) as a `leaf-nojt` fn sees it: nil (compare chain) for small switches.
xa_be_leaf_nojt_jinfo(Nojt, Ji) ->
    case (al_truthy(Nojt) andalso
        (not (Ji =:= nil orelse Ji =:= [])) andalso
        (xa_list_len(al_nth(4, Ji)) =< xa_be_leaf_nojt_max_arms())) of
        true -> nil;
        false -> Ji
    end.

%% The clone context `#(leaf-ctx c-sym bail-lbl plan)` carried by data-map, or nil outside a clone compile.
xa_be_leaf_ctx_of(DataMap) ->
    case (is_map(DataMap) andalso maps:is_key('xa-leaf-clone-ctx', DataMap)) of
        true ->
            C = maps:get('xa-leaf-clone-ctx', DataMap, nil),
            case ((is_tuple(C) andalso element(1, C) =:= al_vec) andalso
                (al_len(C) =:= 4) andalso
                (al_at(C, 0) =:= 'leaf-ctx') andalso
                is_list(al_at(C, 2))) of
                true -> C;
                false -> nil
            end;
        false -> nil
    end.

%% Lower `(trap "leaf_bail")` on x86-64: an unconditional `jmp .Lleaf_bail_<c-sym>` inside a clone context, else the
%% hard compiler error.
xa_be_x64_leaf_bail_lower(DataMap, St) ->
    C = xa_be_leaf_ctx_of(DataMap),
    case (C =:= nil orelse C =:= []) of
        true -> error("x86-64: (trap \"leaf_bail\") lowered outside an explicit internal leaf clone context");
        false -> xa_be_x64_emit([7, al_at(C, 2)], St)
    end.

%% Lower `(trap "leaf_bail")` on AArch64: `b .Lleaf_bail_<c-sym>` inside a clone context, else the hard error.
xa_be_a64_leaf_bail_lower(DataMap, St) ->
    C = xa_be_leaf_ctx_of(DataMap),
    case (C =:= nil orelse C =:= []) of
        true -> error("aarch64: (trap \"leaf_bail\") lowered outside an explicit internal leaf clone context");
        false -> xa_be_a64_emit([b, al_at(C, 2)], St)
    end.

%% Per-division identity tags (Section 3.4 (a)-(d); Sol R2-H1). Inside an explicit clone context ONLY, the selector tags
%% the division it just emitted (the newest `div-r`/`idiv-r`, resp. `sdiv`/`udiv`, between the code accumulator of st1
%% and the shared tail of st0) with `(xa-div name aloc bloc)`: the AIR division's SSA destination name, which keys the
%% validator's per-division witness record, and the resolved locations of its dividend and divisor operands
%% (`(gpr . r)`, `(mem . off)`, `(imm . word)`, or `(unk)`). The MIR verifier matches each MIR division to its own record
%% and binds the divisor and dividend registers to those locations; the clone drivers strip every tag before encoding,
%% and outside a clone context st1 is returned unchanged (ordinary codegen is byte-identical).
xa_be_leaf_tag_div(DataMap, Ops, D0, Aloc, Bloc, St0, St1) ->
    case (al_null(xa_be_leaf_ctx_of(DataMap)) orelse (D0 =:= nil orelse D0 =:= [])) of
        true -> St1;
        false -> al_cons(xa_be_leaf_tag_seg(al_car(St1), al_car(St0), Ops, ['xa-div', xa_air_v_dst_name(D0), Aloc, Bloc]), al_cdr(St1))
    end.

%% Copy of the newest-first accumulator segment xs down to the shared tail old, the newest instruction whose opcode is
%% in ops gaining the trailing tag.
xa_be_leaf_tag_seg(Xs, Old, Ops, Tag) ->
    xa_be_leaf_tag_seg_acc(Xs, Old, Ops, Tag, nil).

xa_be_leaf_tag_seg_acc(Xs, Old, Ops, Tag, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Xs =:= Old)) of
        true -> xa_rev_prepend(Acc, Xs);
        false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xa_be_x64_leaf_in_p(al_car(al_car(Xs)), Ops))) of
            true -> xa_rev_prepend(Acc, al_cons(xa_append_fast(al_car(Xs), [Tag]), al_cdr(Xs)));
            false -> xa_be_leaf_tag_seg_acc(al_cdr(Xs), Old, Ops, Tag, al_cons(al_car(Xs), Acc))
        end
    end.

%% Tag location of AIR operand op whose register / slot resolution is xloc (nil for an immediate).
xa_be_leaf_op_tag_loc(Op, Xloc) ->
    case ((xa_air_v_op_tag(Op) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(Op)) andalso
        (not is_float(xa_air_v_op_arg1(Op)))) of
        true -> al_cons(imm, al_cdr(xa_be_leaf_iv_word(xa_air_v_op_arg1(Op))));
        false -> case ((is_list(Xloc) andalso Xloc =/= []) andalso
            al_truthy(xa_be_x64_leaf_in_p(al_car(Xloc), [gpr, mem])) andalso
            is_number(al_cdr(Xloc))) of
            true -> al_cons(al_car(Xloc), al_cdr(Xloc));
            false -> [unk]
        end
    end.

%% x86-64 selector hook: tag the division just emitted for AIR operands op-a (dividend) and op-b (divisor).
xa_be_x64_leaf_tag_div(DataMap, D0, OpA, OpB, LocMap, Vmap, Fr, St0, St1) ->
    case al_null(xa_be_leaf_ctx_of(DataMap)) of
        true -> St1;
        false ->
            xa_be_leaf_tag_div(
                DataMap,
                [65, 66, 238],
                D0,
                xa_be_leaf_op_tag_loc(
                    OpA,
                    case (xa_air_v_op_tag(OpA) =:= var) of
                        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr);
                        false -> nil
                    end
                ),
                xa_be_leaf_op_tag_loc(
                    OpB,
                    case (xa_air_v_op_tag(OpB) =:= var) of
                        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpB), LocMap, Vmap, Fr);
                        false -> nil
                    end
                ),
                St0,
                St1
            )
    end.

%% AArch64 selector hook: tag the division just emitted for AIR operands op-a (dividend) and op-b (divisor).
xa_be_a64_leaf_tag_div(DataMap, D0, OpA, OpB, LocMap, Vmap, Fr, St0, St1) ->
    case al_null(xa_be_leaf_ctx_of(DataMap)) of
        true -> St1;
        false ->
            xa_be_leaf_tag_div(
                DataMap,
                [sdiv, udiv, udiv32],
                D0,
                xa_be_leaf_op_tag_loc(
                    OpA,
                    case (xa_air_v_op_tag(OpA) =:= var) of
                        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr);
                        false -> nil
                    end
                ),
                xa_be_leaf_op_tag_loc(
                    OpB,
                    case (xa_air_v_op_tag(OpB) =:= var) of
                        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpB), LocMap, Vmap, Fr);
                        false -> nil
                    end
                ),
                St0,
                St1
            )
    end.

%% True when x is a division identity tag `(xa-div name aloc bloc)`.
xa_be_leaf_div_tag_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        (al_car(X) =:= 'xa-div') andalso
        (xa_list_len(X) =:= 4) andalso
        is_list(al_nth(1, X)) andalso
        al_pairp(al_nth(2, X)) andalso
        al_pairp(al_nth(3, X))).

%% Rebuilt AArch64 3-register instruction new keeping the division identity tag of the instruction old it replaces, so a
%% copy-propagation or move fold carries the identity to the MIR verifier (which re-proves the operand binding).
xa_be_leaf_keep_div_tag(Old, New) ->
    case ((xa_list_len(Old) =:= 5) andalso al_truthy(xa_be_leaf_div_tag_p(al_nth(4, Old)))) of
        true -> xa_append_fast(New, [al_nth(4, Old)]);
        false -> New
    end.

%% MIR list xs with every division identity tag removed (the instruction's last element), for final encoding.
xa_be_leaf_strip_div_tags(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xa_be_leaf_div_tag_p(xa_be_leaf_last(al_car(Xs))))) of
            true -> xa_be_leaf_strip_div_tags(al_cdr(Xs), al_cons(xa_be_leaf_butlast(al_car(Xs)), Acc));
            false -> xa_be_leaf_strip_div_tags(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

xa_be_leaf_last(Xs) ->
    case al_null(al_cdr(Xs)) of
        true -> al_car(Xs);
        false -> xa_be_leaf_last(al_cdr(Xs))
    end.

xa_be_leaf_butlast(Xs) ->
    lists:reverse(al_cdr(lists:reverse(Xs))).

%% Build a descriptor (see the file header).
xa_be_leaf_mk_desc(Isa, Abi, FramedP, RawP, Cs, N, Saves) ->
    al_vec(['leaf-frame', Isa, Abi, FramedP, RawP, Cs, N, Saves]).

%% Descriptor accessors.
xa_be_leaf_desc_isa(D) ->
    al_at(D, 1).

xa_be_leaf_desc_abi(D) ->
    al_at(D, 2).

xa_be_leaf_desc_framed_p(D) ->
    al_at(D, 3).

xa_be_leaf_desc_raw_p(D) ->
    al_at(D, 4).

xa_be_leaf_desc_cs(D) ->
    al_at(D, 5).

xa_be_leaf_desc_n(D) ->
    al_at(D, 6).

xa_be_leaf_desc_saves(D) ->
    al_at(D, 7).

%% The frameless Tier-1 descriptor (no frame, packed entry).
xa_be_leaf_frameless_desc(Isa, Abi) ->
    xa_be_leaf_mk_desc(Isa, Abi, nil, nil, nil, 0, nil).

%% Round n up to a multiple of 16.
xa_be_leaf_align16(N) ->
    (al_wrap((N + 15)) band -16).

%% Raw-argument save slots `(kind reg off)` for the argument registers `args` (`(kind . reg)` in ABI order), the
%% first at offset `top - 8` and each next 8 bytes lower.
xa_be_leaf_save_slots(Args, Top, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_save_slots(
                al_cdr(Args),
                al_wrap((Top - 8)),
                al_cons([al_car(al_car(Args)), al_cdr(al_car(Args)), al_wrap((Top - 8))], Acc)
            )
    end.

%% Extract the Wave 4A-3 `"leaf-c-abi"` plan `#(leaf-c-abi cls-list tags td)` from data-map, or nil.
xa_be_leaf_c_abi_plan(DataMap) ->
    C = xa_be_leaf_ctx_of(DataMap),
    P = case (C =:= nil orelse C =:= []) of
        true -> nil;
        false -> al_at(C, 3)
    end,
    case ((is_tuple(P) andalso element(1, P) =:= al_vec) andalso
        (al_len(P) =:= 4) andalso
        (al_at(P, 0) =:= 'leaf-c-abi')) of
        true -> P;
        false -> nil
    end.

%% True when any entry `(idx class slot sz)` of `cls-list` is passed on the caller stack (`"stack"`).
xa_be_leaf_cls_has_stack_p(ClsList) ->
    case (ClsList =:= nil orelse ClsList =:= []) of
        true -> nil;
        false -> case (al_nth(1, al_car(ClsList)) =:= "stack") of
            true -> true;
            false -> xa_be_leaf_cls_has_stack_p(al_cdr(ClsList))
        end
    end.

%% Count `(ngpr . nfpr)` register-passed arguments in `cls-list` (never counts `"stack"` entries).
xa_be_leaf_cls_reg_counts(ClsList, Ng, Nf) ->
    case (ClsList =:= nil orelse ClsList =:= []) of
        true -> al_cons(Ng, Nf);
        false ->
            Cls = al_nth(1, al_car(ClsList)),
            xa_be_leaf_cls_reg_counts(
                al_cdr(ClsList),
                case (Cls =:= "gpr") of
                    true -> al_wrap((Ng + 1));
                    false -> Ng
                end,
                case (Cls =:= "fpr") of
                    true -> al_wrap((Nf + 1));
                    false -> Nf
                end
            )
    end.

%% x86-64 descriptor with explicit `force-frame-p` (mandatory for Wave 4A-3 stack-arg leaves): pushes `cs` after
%% `push rbp`, then `sub rsp, n` holding the raw-argument slots right below the pushed registers and the `spill`
%% bytes of private RA spill slots below them, with `(8 + 8k + n) % 16 == 8` so the body runs with `rsp % 16 == 0`.
xa_be_x64_leaf_mk_desc_ex(Abi, Cs, RawP, Args, Spill, ForceFrameP) ->
    K = xa_list_len(Cs),
    Saves = case al_truthy(RawP) of
        true -> xa_be_leaf_save_slots(Args, al_wrap((0 - al_wrap((8 * K)))), nil);
        false -> nil
    end,
    Base = al_wrap((Spill + al_wrap((8 * xa_list_len(Saves))))),
    Pad = (al_wrap((16 - (al_wrap((al_wrap((8 * K)) + Base)) band 15))) band 15),
    xa_be_leaf_mk_desc(
        "x86-64",
        Abi,
        case RawP of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case (is_list(Cs) andalso Cs =/= []) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case (Spill > 0) of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> ForceFrameP end
                end
        end,
        RawP,
        Cs,
        al_wrap((Base + Pad)),
        Saves
    ).

%% AArch64 descriptor with explicit `spill` and `force-frame-p`: `n` (16-aligned) holds the `<cs>` pair slots at
%% `[x29, #-16]`, ..., the raw-argument slots right below them, and the `spill` bytes of private RA spill slots below.
xa_be_a64_leaf_mk_desc_ex(Cs, RawP, Args, Spill, ForceFrameP) ->
    CsBytes = al_wrap((16 * (al_wrap((xa_list_len(Cs) + 1)) bsr 1))),
    Saves = case al_truthy(RawP) of
        true -> xa_be_leaf_save_slots(Args, al_wrap((0 - CsBytes)), nil);
        false -> nil
    end,
    N = xa_be_leaf_align16(al_wrap((CsBytes + al_wrap((al_wrap((8 * xa_list_len(Saves))) + Spill))))),
    xa_be_leaf_mk_desc(
        "aarch64",
        "aapcs64",
        case RawP of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case (is_list(Cs) andalso Cs =/= []) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case (Spill > 0) of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> ForceFrameP end
                end
        end,
        RawP,
        Cs,
        N,
        Saves
    ).

%% True when register r appears at most once in xs.
xa_be_leaf_uniq_p(Xs, Seen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Xs), Seen) of
            true -> nil;
            false -> xa_be_leaf_uniq_p(al_cdr(Xs), al_put(Seen, al_car(Xs), true))
        end
    end.

%% True when every save slot of `saves` is 8-byte aligned, inside `[lo, hi)`, and pairwise disjoint (distinct
%% offsets of 8-byte slots), and names each `(kind . reg)` once.
xa_be_leaf_saves_ok_p(Saves, Lo, Hi, Offs, Regs) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> true;
        false ->
            S = al_car(Saves),
            Off = al_nth(2, S),
            Key = (al_str(al_nth(0, S)) ++ ":" ++ al_str(al_nth(1, S))),
            case is_number(Off) of
                true ->
                    case ((Off band 7) =:= 0) of
                        true ->
                            case (Off >= Lo) of
                                true ->
                                    case (al_wrap((Off + 8)) =< Hi) of
                                        true ->
                                            case (not maps:is_key(Off, Offs)) of
                                                true ->
                                                    case (not maps:is_key(Key, Regs)) of
                                                        true ->
                                                            case ((al_nth(0, S) =:= g) orelse (al_nth(0, S) =:= f)) of
                                                                true ->
                                                                    xa_be_leaf_saves_ok_p(al_cdr(Saves), Lo, Hi, al_put(Offs, Off, true), al_put(Regs, Key, true));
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
    end.

%% Allowed callee-saved GPRs of a framed leaf: SysV rbx/r12..r15, Win64 also rdi/rsi, AArch64 x19..x27 ONLY.
xa_be_leaf_cs_allowed(Isa, Abi) ->
    case (Isa =:= "aarch64") of
        true -> [19, 20, 21, 22, 23, 24, 25, 26, 27];
        false -> case (Abi =:= "win64") of
            true -> [3, 6, 7, 12, 13, 14, 15];
            false -> [3, 12, 13, 14, 15]
        end
    end.

%% True when every element of xs is in ys.
xa_be_leaf_subset_p(Xs, Ys) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(Xs), Ys)) of
            true -> xa_be_leaf_subset_p(al_cdr(Xs), Ys);
            false -> nil
        end
    end.

%% Check a descriptor (Section 3.6): allowed unique callee-saved set, `n` within 4096 B (Win64 Tier 2 within
%% 1024 B, its live-qualified cap, swept natively up to N = 1016 B; Section 7.7), ISA alignment (x86-64 `(8k + n) % 16 == 0`; AArch64 `n % 16 == 0`), save slots disjoint and inside the
%% private allocation below the callee-saved area, a frameless descriptor carrying nothing.
xa_be_leaf_desc_ok_p(D, Tier) ->
    Isa = xa_be_leaf_desc_isa(D),
    Abi = xa_be_leaf_desc_abi(D),
    Cs = xa_be_leaf_desc_cs(D),
    N = xa_be_leaf_desc_n(D),
    K = xa_list_len(Cs),
    CsBytes = case (Isa =:= "aarch64") of
        true -> al_wrap((16 * (al_wrap((K + 1)) bsr 1)));
        false -> al_wrap((8 * K))
    end,
    case (not ((is_tuple(D) andalso element(1, D) =:= al_vec) andalso
        (al_at(D, 0) =:= 'leaf-frame') andalso
        is_number(N) andalso
        (N >= 0))) of
        true -> nil;
        false -> case (not al_truthy(xa_be_leaf_desc_framed_p(D))) of
            true -> ((Cs =:= nil orelse Cs =:= []) andalso
                (N =:= 0) andalso
                al_null(xa_be_leaf_desc_saves(D)) andalso
                (not al_truthy(xa_be_leaf_desc_raw_p(D))));
            false -> case al_truthy(xa_be_leaf_subset_p(Cs, xa_be_leaf_cs_allowed(Isa, Abi))) of
                true ->
                    case al_truthy(xa_be_leaf_uniq_p(Cs, #{})) of
                        true ->
                            case (N =< case ((Abi =:= "win64") andalso (Tier =:= 2)) of
                                true -> 1024;
                                false -> 4096
                            end) of
                                true ->
                                    case al_truthy(case (Isa =:= "aarch64") of
                                        true -> ((N band 15) =:= 0);
                                        false -> ((al_wrap((al_wrap((8 * K)) + N)) band 15) =:= 0)
                                    end) of
                                        true ->
                                            case al_truthy(case (Isa =:= "aarch64") of
                                                true -> (N >= CsBytes);
                                                false -> true
                                            end) of
                                                true ->
                                                    case (al_truthy(xa_be_leaf_desc_raw_p(D)) orelse al_null(xa_be_leaf_desc_saves(D))) of
                                                        true ->
                                                            xa_be_leaf_saves_ok_p(
                                                                xa_be_leaf_desc_saves(D),
                                                                case (Isa =:= "aarch64") of
                                                                    true -> al_wrap((0 - N));
                                                                    false -> al_wrap((0 - al_wrap((CsBytes + N))))
                                                                end,
                                                                al_wrap((0 - CsBytes)),
                                                                #{},
                                                                #{}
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
        end
    end.

%% Raw-argument registers `(kind . reg)` of params on x86-64 in ABI order: SysV GPRs rdi..r9 and xmm0..7; Win64
%% positional slots rcx/rdx/r8/r9 or xmm<pos>.
xa_be_x64_leaf_arg_regs(Params, Win64P, Pos, Gi, Fi, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F64P = (xa_be_x64_param_fty(al_car(Params)) =:= "f64"),
            xa_be_x64_leaf_arg_regs(
                al_cdr(Params),
                Win64P,
                al_wrap((Pos + 1)),
                case al_truthy(F64P) of
                    true -> Gi;
                    false -> al_wrap((Gi + 1))
                end,
                case al_truthy(F64P) of
                    true -> al_wrap((Fi + 1));
                    false -> Fi
                end,
                al_cons(case (al_truthy(F64P) andalso al_truthy(Win64P)) of
                    true -> al_cons(f, Pos);
                    false -> case al_truthy(F64P) of
                        true -> al_cons(f, Fi);
                        false -> case al_truthy(Win64P) of
                            true -> al_cons(g, al_nth(Pos, [1, 2, 8, 9]));
                            false -> al_cons(g, al_nth(Gi, [7, 6, 2, 1, 8, 9]))
                        end
                    end
                end, Acc)
            )
    end.

%% Store (`store-p`) or reload every raw-argument slot of saves (base rbp): `mov [rbp+off], r` / `movsd [rbp+off], x`.
xa_be_x64_leaf_slot_moves(Saves, StoreP, Acc) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Saves),
            GP = (al_nth(0, S) =:= g),
            R = al_nth(1, S),
            Off = al_nth(2, S),
            xa_be_x64_leaf_slot_moves(
                al_cdr(Saves),
                StoreP,
                al_cons(case (al_truthy(StoreP) andalso al_truthy(GP)) of
                    true -> [3, 5, Off, R];
                    false -> case al_truthy(StoreP) of
                        true -> [96, 5, Off, R];
                        false -> case al_truthy(GP) of
                            true -> [2, R, 5, Off];
                            false -> [95, R, 5, Off]
                        end
                    end
                end, Acc)
            )
    end.

%% Framed prologue: `push rbp; mov rbp, rsp; push <cs_1..k>; [sub rsp, n]` then the Tier-2 raw-argument saves.
xa_be_x64_leaf_prologue(D) ->
    xa_append_fast(
        xa_append_fast([[18, 5], [1, 5, 4]], xa_be_x64_leaf_push_list(xa_be_leaf_desc_cs(D), nil)),
        xa_append_fast(
            case (xa_be_leaf_desc_n(D) > 0) of
                true -> [[12, 4, xa_be_leaf_desc_n(D)]];
                false -> nil
            end,
            case al_truthy(xa_be_leaf_desc_raw_p(D)) of
                true -> xa_be_x64_leaf_slot_moves(xa_be_leaf_desc_saves(D), true, nil);
                false -> nil
            end
        )
    ).

%% `push r` for each register of cs, in order.
xa_be_x64_leaf_push_list(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_x64_leaf_push_list(al_cdr(Cs), al_cons([18, al_car(Cs)], Acc))
    end.

%% Framed epilogue ending in `tail`: `[add rsp, n;] pop <cs_k..1>; pop rbp; tail`, with nothing after the last pop.
xa_be_x64_leaf_epilogue(D, Tail) ->
    xa_append_fast(
        case (xa_be_leaf_desc_n(D) > 0) of
            true -> [[11, 4, xa_be_leaf_desc_n(D)]];
            false -> nil
        end,
        xa_append_fast(xa_be_x64_leaf_pop_rev(xa_be_leaf_desc_cs(D), nil), [[19, 5], Tail])
    ).

%% `pop r` for each register of cs, in reverse push order (the last pushed register is popped first).
xa_be_x64_leaf_pop_rev(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false -> xa_be_x64_leaf_pop_rev(al_cdr(Cs), al_cons([19, al_car(Cs)], Acc))
    end.

%% The Tier-2 bailout stub: restore every raw argument, tear the frame down, and `jmp xa_lf_slow_<c-sym>`.
xa_be_x64_leaf_bail_stub(D, CSym) ->
    al_cons([0, xa_be_leaf_bail_lbl(CSym)], xa_append_fast(
    xa_be_x64_leaf_slot_moves(xa_be_leaf_desc_saves(D), nil, nil),
    xa_be_x64_leaf_epilogue(D, [7, xa_be_leaf_slow_lbl(CSym)])
)).

%% Replace every `ret` of the swept clone body with the framed epilogue (frameless bodies are returned unchanged).
xa_be_x64_leaf_frame_rets(Body, D, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(xa_be_leaf_desc_framed_p(D)) andalso (al_car(Body) =:= [21])) of
            true -> xa_be_x64_leaf_frame_rets(al_cdr(Body), D, xa_rev_prepend(xa_be_x64_leaf_epilogue(D, [21]), Acc));
            false -> xa_be_x64_leaf_frame_rets(al_cdr(Body), D, al_cons(al_car(Body), Acc))
        end
    end.

%% The complete `xa_lf_fast_<c-sym>` body: label, prologue (framed), the raw-entry packing `pack` (Tier-2 raw
%% convention), the clone with framed returns, and the bailout stub for Tier 2 only.
xa_be_x64_leaf_fast_body(CSym, Body, D, Tier, Pack) ->
    al_cons([0, xa_be_leaf_fast_lbl(CSym)], xa_append_fast(
    case al_truthy(xa_be_leaf_desc_framed_p(D)) of
        true -> xa_be_x64_leaf_prologue(D);
        false -> nil
    end,
    xa_append_fast(
        Pack,
        xa_append_fast(
            xa_be_x64_leaf_frame_rets(Body, D, nil),
            case (Tier =:= 2) of
                true -> xa_be_x64_leaf_bail_stub(D, CSym);
                false -> nil
            end
        )
    )
)).

%% GPR mask a leaf may touch: SysV rax/rcx/rdx/rsi/rdi/r8..r11, Win64 rax/rcx/rdx/r8..r11, plus the allowed
%% callee-saved set when cs-p (a framed leaf saves exactly the ones it uses).
xa_be_x64_leaf_rmask(Win64P, CsP) ->
    (case al_truthy(Win64P) of
    true -> 3847;
    false -> 4039
end bor case al_truthy(CsP) of
    true ->
        case al_truthy(Win64P) of
            true -> 61640;
            false -> 61448
        end;
    false -> 0
end).

%% Bit of GPR r when allowed by rmask, else -1.
xa_be_x64_leaf_rbit(R, Rmask) ->
    case (is_number(R) andalso
        (R >= 0) andalso
        (R =< 15) andalso
        (not ((Rmask band al_wrap((1 bsl (R band 63)))) =:= 0))) of
        true -> al_wrap((1 bsl (R band 63)));
        false -> -1
    end.

%% OR of the bits of the GPR operands of ins at positions ps (all allowed), or -1.
xa_be_x64_leaf_rbits(Ins, Ps, Rmask, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            B = xa_be_x64_leaf_rbit(al_nth(al_car(Ps), Ins), Rmask),
            case (B < 0) of
                true -> -1;
                false -> xa_be_x64_leaf_rbits(Ins, al_cdr(Ps), Rmask, (Acc bor B))
            end
    end.

%% True when every XMM operand of ins at positions ps passes `xa-be-x64-leaf-xmm-ok-p` (xmm0..5 only on Win64).
xa_be_x64_leaf_xmms_ok_p(Ins, Ps, Win64P) ->
    case (Ps =:= nil orelse Ps =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_be_x64_leaf_xmm_ok_p(al_nth(al_car(Ps), Ins), Win64P)) of
                true ->
                    xa_be_x64_leaf_xmms_ok_p(Ins, al_cdr(Ps), Win64P);
                false -> nil
            end
    end.

%% True when x is an int32 displacement or immediate.
xa_be_x64_leaf_i32_p(X) ->
    (is_number(X) andalso (not is_float(X)) andalso (X >= -2147483648) andalso (X =< 2147483647)).

%% Displacement of an indexed SIB form (optional 5th field, default 0).
xa_be_x64_leaf_idx_disp(Ins) ->
    case (xa_list_len(Ins) > 4) of
        true -> al_nth(4, Ins);
        false -> 0
    end.

%% True when r may be a SIB index (never rsp = 4; r12 = 12 is valid with REX.X = 1 per Intel SDM Vol 2 Table 2-3).
xa_be_x64_leaf_idx_ok_p(R) ->
    (is_number(R) andalso (not (R =:= 4))).

%% Audited x86-64 leaf MIR allowlist (Section 3.3): return the mask of GPRs ins names, or -1 to fail closed.
%% Register-only integer and scalar SSE2 forms over the allowed GPRs and XMMs; with mem-p the base+disp, indexed SIB
%% and scalar SSE foreign loads/stores of the catalogue (int32 displacements, index never rsp (r12 allowed via
%% REX.X=1), no gs:/fs:, no RIP-relative write); multiply / divide forms (`cqo`, `mul`, `imul`, `div`, `idiv`; never
%% `div r32` 238); branches only to clone labels (keys of lm, the bailout label included).
xa_be_x64_leaf_mir_regs(Ins, Lm, Rmask, Win64P, Mo) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    MemP = case (is_tuple(Mo) andalso element(1, Mo) =:= al_vec) of
        true -> al_at(Mo, 0);
        false -> Mo
    end,
    case (not is_number(Op)) of
        true -> -1;
        false -> case al_truthy(xa_be_x64_leaf_spill_p(Ins, Mo)) of
            true -> case al_truthy(xa_be_x64_leaf_in_p(Op, [2, 3])) of
                true -> xa_be_x64_leaf_rbits(
                    Ins,
                    case (Op =:= 2) of
                        true -> [1];
                        false -> [3]
                    end,
                    Rmask,
                    0
                );
                false -> case (Op =:= 142) of
                    true -> case is_number(al_nth(3, Ins)) of
                        true -> 0;
                        false -> -1
                    end;
                    false -> case al_truthy(xa_be_x64_leaf_xmms_ok_p(
                        Ins,
                        case (Op =:= 95) of
                            true -> [1];
                            false -> [3]
                        end,
                        Win64P
                    )) of
                        true -> 0;
                        false -> -1
                    end
                end
            end;
            false -> case al_truthy(xa_be_x64_leaf_stk_p(Ins, Mo, Win64P)) of
                true -> case al_truthy(xa_be_x64_leaf_in_p(Op, [2, 38, 135])) of
                    true -> xa_be_x64_leaf_rbits(Ins, [1], Rmask, 0);
                    false -> case al_truthy(xa_be_x64_leaf_xmms_ok_p(Ins, [1], Win64P)) of
                        true -> 0;
                        false -> -1
                    end
                end;
                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [0, 21, 51, 191, 267, 52])) of
                    true -> 0;
                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> case (is_list(al_nth(1, Ins)) andalso maps:is_key(al_nth(2, Ins), Lm)) of
                            true -> 0;
                            false -> -1
                        end;
                        false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                            true -> case maps:is_key(al_nth(1, Ins), Lm) of
                                true -> 0;
                                false -> -1
                            end;
                            false -> case (Op =:= 14) of
                                true -> case al_truthy(xa_be_x64_leaf_i32_p(al_nth(3, Ins))) of
                                    true -> xa_be_x64_leaf_rbits(Ins, [1, 2], Rmask, 0);
                                    false -> -1
                                end;
                                false -> case al_truthy(xa_be_x64_leaf_in_p(
                                    Op,
                                    [1, 22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 56, 69, 77, 78, 189, 139, 163, 263]
                                )) of
                                    true -> xa_be_x64_leaf_rbits(Ins, [1, 2], Rmask, 0);
                                    false -> case al_truthy(xa_be_x64_leaf_in_p(
                                        Op,
                                        [
                                            4,
                                            10,
                                            11,
                                            12,
                                            13,
                                            31,
                                            32,
                                            33,
                                            34,
                                            35,
                                            36,
                                            57,
                                            58,
                                            61,
                                            62,
                                            67,
                                            137,
                                            183,
                                            138,
                                            207,
                                            141,
                                            63,
                                            64,
                                            65,
                                            66,
                                            266
                                        ]
                                    )) of
                                        true -> xa_be_x64_leaf_rbits(
                                            Ins,
                                            [1],
                                            Rmask,
                                            case al_truthy(xa_be_x64_leaf_in_p(Op, [57, 58, 67, 63, 64, 65, 66])) of
                                                true -> 7;
                                                false -> 0
                                            end
                                        );
                                        false -> case (Op =:= 148) of
                                            true -> xa_be_x64_leaf_rbits(Ins, [1, 2, 3], Rmask, 0);
                                            false -> case (Op =:= 76) of
                                                true -> xa_be_x64_leaf_rbits(Ins, [2, 3], Rmask, 0);
                                                false -> case (Op =:= 140) of
                                                    true -> xa_be_x64_leaf_rbits(Ins, [2], Rmask, 0);
                                                    false -> case (Op =:= 145) of
                                                        true -> case al_truthy(xa_be_x64_leaf_in_p(al_nth(1, Ins), [8, 16, 32])) of
                                                            true -> xa_be_x64_leaf_rbits(Ins, [2, 3], Rmask, 0);
                                                            false -> -1
                                                        end;
                                                        false -> case (Op =:= 16) of
                                                            true -> case (al_nth(2, Ins) =:= "rt_val_t") of
                                                                true -> xa_be_x64_leaf_rbits(Ins, [1], Rmask, 0);
                                                                false -> -1
                                                            end;
                                                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [79, 92])) of
                                                                true -> case al_truthy(xa_be_x64_leaf_xmms_ok_p(Ins, [1], Win64P)) of
                                                                    true -> xa_be_x64_leaf_rbits(Ins, [2], Rmask, 0);
                                                                    false -> -1
                                                                end;
                                                                false -> case (Op =:= 80) of
                                                                    true -> case al_truthy(xa_be_x64_leaf_xmms_ok_p(Ins, [2], Win64P)) of
                                                                        true -> xa_be_x64_leaf_rbits(Ins, [1], Rmask, 0);
                                                                        false -> -1
                                                                    end;
                                                                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [83, 86, 87, 88, 89, 90, 91, 94, 152, 168, 184, 185, 195, 116, 117])) of
                                                                        true -> case al_truthy(xa_be_x64_leaf_xmms_ok_p(Ins, [1, 2], Win64P)) of
                                                                            true -> 0;
                                                                            false -> -1
                                                                        end;
                                                                        false -> case (not al_truthy(MemP)) of
                                                                            true -> -1;
                                                                            false -> xa_be_x64_leaf_mir_mem_regs(Ins, Op, Rmask, Win64P)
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

%% True when ins is a private RA spill or reload in the clone's own frame: `mov r, [rbp+off]` (2), `mov [rbp+off], r`
%% (3), `mov qword [rbp+off], imm32` (142), `movsd x, [rbp+off]` (95) or `movsd [rbp+off], x` (96) with off an 8-aligned
%% negative slot of the RA spill range `[lo, hi)` carried by mode mo `#(mem-p lo hi [stk-desc])`.
xa_be_x64_leaf_spill_p(Ins, Mo) ->
    case (is_tuple(Mo) andalso element(1, Mo) =:= al_vec) of
        true ->
            case (is_list(Ins) andalso Ins =/= []) of
                true ->
                    begin
                        Op = al_car(Ins),
                        Base = case al_truthy(xa_be_x64_leaf_in_p(Op, [2, 95])) of
                            true -> al_nth(2, Ins);
                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [3, 96, 142])) of
                                true -> al_nth(1, Ins);
                                false -> -1
                            end
                        end,
                        Off = case al_truthy(xa_be_x64_leaf_in_p(Op, [2, 95])) of
                            true -> al_nth(3, Ins);
                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [3, 96, 142])) of
                                true -> al_nth(2, Ins);
                                false -> nil
                            end
                        end,
                        ((Base =:= 5) andalso
                            is_number(Off) andalso
                            (Off < 0) andalso
                            ((Off band 7) =:= 0) andalso
                            (Off >= al_at(Mo, 1)) andalso
                            (al_wrap((Off + 8)) =< al_at(Mo, 2)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when ins is a read-only Wave 4A-3 caller-stack load `[rbp + 16 + slot]` matching an entry of `stk-desc`
%% carried in slot 3 of mode mo (never a store; pair adjacency and exact home/bounds are checked by
%% `xa-be-leaf-prefix-ok-ex-p`).
xa_be_x64_leaf_stk_p(Ins, Mo, Win64P) ->
    case (is_tuple(Mo) andalso element(1, Mo) =:= al_vec) of
        true ->
            case (al_len(Mo) > 3) of
                true ->
                    case al_pairp(al_at(Mo, 3)) of
                        true ->
                            case (is_list(Ins) andalso Ins =/= []) of
                                true ->
                                    begin
                                        Op = al_car(Ins),
                                        Base = case al_truthy(xa_be_x64_leaf_in_p(Op, [2, 38, 95, 135])) of
                                            true -> al_nth(2, Ins);
                                            false -> -1
                                        end,
                                        Disp = case (Base =:= 5) of
                                            true -> al_nth(3, Ins);
                                            false -> -1
                                        end,
                                        E = case (is_number(Disp) andalso (Disp >= 16)) of
                                            true -> xa_be_leaf_stk_entry(al_at(Mo, 3), Disp);
                                            false -> nil
                                        end,
                                        case (not (E =:= nil orelse E =:= [])) of
                                            true ->
                                                case (not (al_nth(3, E) =:= dead)) of
                                                    true ->
                                                        begin
                                                            Tag = al_nth(1, E),
                                                            Home = al_nth(3, E),
                                                            case (Tag =:= "raw-f64") of
                                                                true -> case ((is_list(Home) andalso Home =/= []) andalso (al_car(Home) =:= mem)) of
                                                                    true -> ((Op =:= 2) andalso (al_nth(1, Ins) =:= 11));
                                                                    false -> case (Op =:= 95) of true -> xa_be_x64_leaf_xmm_ok_p(al_nth(1, Ins), Win64P); false -> nil end
                                                                end;
                                                                false -> case ((Tag =:= "raw-i32") orelse (Tag =:= "raw-u32")) of
                                                                    true -> (Op =:= 135);
                                                                    false -> case (Tag =:= "raw-bool") of
                                                                        true -> (Op =:= 38);
                                                                        false -> (Op =:= 2)
                                                                    end
                                                                end
                                                            end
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
    end.

%% Foreign-memory half of `xa-be-x64-leaf-mir-regs` (Section 3.3 MIR catalogue).
xa_be_x64_leaf_mir_mem_regs(Ins, Op, Rmask, Win64P) ->
    case al_truthy(xa_be_x64_leaf_in_p(Op, [2, 38, 135, 143, 245])) of
        true -> case al_truthy(xa_be_x64_leaf_i32_p(al_nth(3, Ins))) of
            true -> xa_be_x64_leaf_rbits(Ins, [1, 2], Rmask, 0);
            false -> -1
        end;
        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [3, 39, 136, 144])) of
            true -> case al_truthy(xa_be_x64_leaf_i32_p(al_nth(2, Ins))) of
                true -> xa_be_x64_leaf_rbits(Ins, [1, 3], Rmask, 0);
                false -> -1
            end;
            false -> case (Op =:= 142) of
                true -> case (al_truthy(xa_be_x64_leaf_i32_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_x64_leaf_i32_p(al_nth(3, Ins)))) of
                    true -> xa_be_x64_leaf_rbits(Ins, [1], Rmask, 0);
                    false -> -1
                end;
                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [40, 42, 44, 120, 187, 246, 247])) of
                    true -> case (al_truthy(xa_be_x64_leaf_idx_ok_p(al_nth(3, Ins))) andalso
                        al_truthy(xa_be_x64_leaf_i32_p(xa_be_x64_leaf_idx_disp(Ins)))) of
                        true -> xa_be_x64_leaf_rbits(Ins, [1, 2, 3], Rmask, 0);
                        false -> -1
                    end;
                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [41, 43, 45, 188, 248])) of
                        true -> case (al_truthy(xa_be_x64_leaf_idx_ok_p(al_nth(2, Ins))) andalso
                            al_truthy(xa_be_x64_leaf_i32_p(xa_be_x64_leaf_idx_disp(Ins)))) of
                            true -> xa_be_x64_leaf_rbits(Ins, [1, 2, 3], Rmask, 0);
                            false -> -1
                        end;
                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [95, 114])) of
                            true -> case (al_truthy(xa_be_x64_leaf_i32_p(al_nth(3, Ins))) andalso
                                al_truthy(xa_be_x64_leaf_xmms_ok_p(Ins, [1], Win64P))) of
                                true -> xa_be_x64_leaf_rbits(Ins, [2], Rmask, 0);
                                false -> -1
                            end;
                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [96, 115])) of
                                true -> case (al_truthy(xa_be_x64_leaf_i32_p(al_nth(2, Ins))) andalso
                                    al_truthy(xa_be_x64_leaf_xmms_ok_p(Ins, [3], Win64P))) of
                                    true -> xa_be_x64_leaf_rbits(Ins, [1], Rmask, 0);
                                    false -> -1
                                end;
                                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [196, 197])) of
                                    true -> case (al_truthy(xa_be_x64_leaf_idx_ok_p(al_nth(3, Ins))) andalso
                                        al_truthy(xa_be_x64_leaf_i32_p(al_nth(4, Ins))) andalso
                                        al_truthy(xa_be_x64_leaf_in_p(al_nth(5, Ins), [0, 1, 2, 3])) andalso
                                        al_truthy(xa_be_x64_leaf_xmms_ok_p(Ins, [1], Win64P))) of
                                        true -> xa_be_x64_leaf_rbits(Ins, [2, 3], Rmask, 0);
                                        false -> -1
                                    end;
                                    false -> -1
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Scan one block up to its first ret/jmp: `(successors . falls-through-p)`, 'fail on a branch outside lm. A branch
%% to the bailout label `bail` is an exit (the stub is appended later, only for Tier 2).
xa_be_x64_leaf_u_succs(Xs, Lm, Bail, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Acc, true);
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case (Op =:= 21) of
                true -> [Acc];
                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                    true -> case (al_nth(1, Ins) =:= Bail) of
                        true -> [Acc];
                        false -> case maps:is_key(al_nth(1, Ins), Lm) of
                            true -> [al_cons(al_nth(1, Ins), Acc)];
                            false -> fail
                        end
                    end;
                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> case (al_nth(2, Ins) =:= Bail) of
                            true -> xa_be_x64_leaf_u_succs(al_cdr(Xs), Lm, Bail, Acc);
                            false -> case maps:is_key(al_nth(2, Ins), Lm) of
                                true -> xa_be_x64_leaf_u_succs(al_cdr(Xs), Lm, Bail, al_cons(al_nth(2, Ins), Acc));
                                false -> fail
                            end
                        end;
                        false -> xa_be_x64_leaf_u_succs(al_cdr(Xs), Lm, Bail, Acc)
                    end
                end
            end
    end.

%% Unreachable-MIR sweep: mark every block reachable from wl (branches and fallthrough; bailout jumps are exits);
%% 'fail when a reachable block falls off the end or branches outside the clone.
xa_be_x64_leaf_u_reach(Wl, Bm, Nxt, Lm, Bail, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false -> case al_truthy(maps:get(al_car(Wl), Seen, nil)) of
            true -> xa_be_x64_leaf_u_reach(al_cdr(Wl), Bm, Nxt, Lm, Bail, Seen);
            false -> case (not maps:is_key(al_car(Wl), Bm)) of
                true -> fail;
                false -> Sr = xa_be_x64_leaf_u_succs(maps:get(al_car(Wl), Bm, nil), Lm, Bail, nil),
                case (Sr =:= fail) of
                    true -> fail;
                    false -> case (al_truthy(al_cdr(Sr)) andalso (not maps:is_key(al_car(Wl), Nxt))) of
                        true -> fail;
                        false -> xa_be_x64_leaf_u_reach(
                            xa_rev_prepend(
                                al_car(Sr),
                                case al_truthy(al_cdr(Sr)) of
                                    true -> al_cons(maps:get(al_car(Wl), Nxt, nil), al_cdr(Wl));
                                    false -> al_cdr(Wl)
                                end
                            ),
                            Bm,
                            Nxt,
                            Lm,
                            Bail,
                            al_put(Seen, al_car(Wl), true)
                        )
                    end
                end
            end
        end
    end.

%% Copy one reachable block up to its first ret/jmp (align16 padding kept after it), renaming branch targets through
%% lm (short branches widened), each instruction checked by `xa-be-x64-leaf-mir-regs`. Returns
%% `(rev-acc . used-mask)` or 'fail.
xa_be_x64_leaf_u_emit_insts(Xs, Lm, Rmask, Win64P, MemP, Dead, Acc, Used) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Acc, Used);
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case al_truthy(Dead) of
                true -> xa_be_x64_leaf_u_emit_insts(
                    al_cdr(Xs),
                    Lm,
                    Rmask,
                    Win64P,
                    MemP,
                    true,
                    case ((Ins =:= [51]) orelse (Ins =:= [191]) orelse (Ins =:= [267])) of
                        true -> al_cons(Ins, Acc);
                        false -> Acc
                    end,
                    Used
                );
                false -> M = xa_be_x64_leaf_mir_regs(Ins, Lm, Rmask, Win64P, MemP),
                case (M < 0) of
                    true -> fail;
                    false -> case (Op =:= 21) of
                        true -> xa_be_x64_leaf_u_emit_insts(
                            al_cdr(Xs),
                            Lm,
                            Rmask,
                            Win64P,
                            MemP,
                            true,
                            al_cons(Ins, Acc),
                            (Used bor M)
                        );
                        false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                            true -> xa_be_x64_leaf_u_emit_insts(
                                al_cdr(Xs),
                                Lm,
                                Rmask,
                                Win64P,
                                MemP,
                                true,
                                al_cons([7, maps:get(al_nth(1, Ins), Lm, nil)], Acc),
                                Used
                            );
                            false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                                true -> xa_be_x64_leaf_u_emit_insts(
                                    al_cdr(Xs),
                                    Lm,
                                    Rmask,
                                    Win64P,
                                    MemP,
                                    nil,
                                    al_cons([5, al_nth(1, Ins), maps:get(al_nth(2, Ins), Lm, nil)], Acc),
                                    Used
                                );
                                false -> xa_be_x64_leaf_u_emit_insts(
                                    al_cdr(Xs),
                                    Lm,
                                    Rmask,
                                    Win64P,
                                    MemP,
                                    nil,
                                    al_cons(Ins, Acc),
                                    (Used bor M)
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Emit the swept blocks in layout order under their clone labels: `(rev-acc . used-mask)` or 'fail.
xa_be_x64_leaf_u_emit_blks(Blks, Seen, Lm, Rmask, Win64P, MemP, Acc, Used) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> al_cons(Acc, Used);
        false -> case al_null(maps:get(al_car(al_car(Blks)), Seen, nil)) of
            true -> xa_be_x64_leaf_u_emit_blks(al_cdr(Blks), Seen, Lm, Rmask, Win64P, MemP, Acc, Used);
            false -> R = xa_be_x64_leaf_u_emit_insts(
                al_cdr(al_car(Blks)),
                Lm,
                Rmask,
                Win64P,
                MemP,
                nil,
                al_cons([0, maps:get(al_car(al_car(Blks)), Lm, nil)], Acc),
                Used
            ),
            case (R =:= fail) of
                true -> fail;
                false -> xa_be_x64_leaf_u_emit_blks(al_cdr(Blks), Seen, Lm, Rmask, Win64P, MemP, al_car(R), al_cdr(R))
            end
        end
    end.

%% Number of branches to the bailout label left in the swept stream (Tier 2 iff positive).
xa_be_leaf_bail_refs(Xs, Bail, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> N;
        false -> case (al_pairp(al_car(Xs)) andalso
            ((al_truthy(xa_be_x64_leaf_in_p(al_car(al_car(Xs)), [5, 6])) andalso
                    (al_nth(2, al_car(Xs)) =:= Bail)) orelse
                (al_truthy(xa_be_x64_leaf_in_p(al_car(al_car(Xs)), [7, 8])) andalso
                    (al_nth(1, al_car(Xs)) =:= Bail)))) of
            true -> xa_be_leaf_bail_refs(al_cdr(Xs), Bail, al_wrap((N + 1)));
            false -> xa_be_leaf_bail_refs(al_cdr(Xs), Bail, N)
        end
    end.

%% Callee-saved registers (in cs-order) whose bit is set in used.
xa_be_leaf_used_cs(Order, Used, Acc) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not ((Used band al_wrap((1 bsl (al_car(Order) band 63)))) =:= 0)) of
            true -> xa_be_leaf_used_cs(al_cdr(Order), Used, al_cons(al_car(Order), Acc));
            false -> xa_be_leaf_used_cs(al_cdr(Order), Used, Acc)
        end
    end.

%% Strip the RA-emitted frame of a spilling clone body: `push rbp; mov rbp, rsp; [push imm;] [sub rsp, S]` at entry and
%% `mov rsp, rbp; pop rbp; ret` at every exit (the canonical leaf template replaces both). Returns `#(body h s)` with
%% the RA spill slots in `[-(h + s), -h)` (h = 8 with the header push), `#(xs 0 0)` for a frameless body, or 'fail.
xa_be_x64_leaf_ra_unframe(Xs) ->
    case (not ((is_list(Xs) andalso Xs =/= []) andalso (al_car(Xs) =:= [18, 5]))) of
        true -> al_vec([Xs, 0, 0]);
        false -> case (not (al_pairp(al_cdr(Xs)) andalso (al_nth(1, Xs) =:= [1, 5, 4]))) of
            true -> fail;
            false -> R1 = al_cdr(al_cdr(Xs)),
            H = case ((is_list(R1) andalso R1 =/= []) andalso
                al_pairp(al_car(R1)) andalso
                (al_car(al_car(R1)) =:= 20)) of
                true -> 8;
                false -> 0
            end,
            R2 = case (H =:= 8) of
                true -> al_cdr(R1);
                false -> R1
            end,
            S = case ((is_list(R2) andalso R2 =/= []) andalso
                al_pairp(al_car(R2)) andalso
                (al_car(al_car(R2)) =:= 12) andalso
                (al_nth(1, al_car(R2)) =:= 4) andalso
                is_number(al_nth(2, al_car(R2)))) of
                true -> al_nth(2, al_car(R2));
                false -> 0
            end,
            R3 = case (S > 0) of
                true -> al_cdr(R2);
                false -> R2
            end,
            case ((not ((S band 7) =:= 0)) orelse (S > 2048)) of
                true -> fail;
                false -> al_vec([xa_be_x64_leaf_unframe_exits(R3, nil), H, S])
            end
        end
    end.

%% Replace every `mov rsp, rbp; pop rbp; ret` exit with a plain `ret`.
xa_be_x64_leaf_unframe_exits(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(Xs) =:= [1, 4, 5]) andalso
            al_pairp(al_cdr(Xs)) andalso
            (al_nth(1, Xs) =:= [19, 5]) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            (al_nth(2, Xs) =:= [21])) of
            true -> xa_be_x64_leaf_unframe_exits(al_cdr(al_cdr(al_cdr(Xs))), al_cons([21], Acc));
            false -> xa_be_x64_leaf_unframe_exits(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Remap the private negative RA spill slot offsets of a clone body into the descriptor's private spill area: a slot
%% `off < 0` of the RA frame (header h) moves to `off + h - 8k - 8 * nsaves` below the callee-saved pushes and the
%% raw-argument slots. Positive `[rbp + 16 + slot]` caller-stack argument loads are NEVER modified.
xa_be_x64_leaf_remap_spills(Xs, Delta, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            xa_be_x64_leaf_remap_spills(
                al_cdr(Xs),
                Delta,
                al_cons(case (al_truthy(xa_be_x64_leaf_in_p(Op, [2, 95])) andalso
                    (al_nth(2, Ins) =:= 5) andalso
                    is_number(al_nth(3, Ins)) andalso
                    (al_nth(3, Ins) < 0)) of
                    true -> [Op, al_nth(1, Ins), 5, al_wrap((al_nth(3, Ins) + Delta))];
                    false -> case (al_truthy(xa_be_x64_leaf_in_p(Op, [3, 96, 142])) andalso
                        (al_nth(1, Ins) =:= 5) andalso
                        is_number(al_nth(2, Ins)) andalso
                        (al_nth(2, Ins) < 0)) of
                        true -> [Op, 5, al_wrap((al_nth(2, Ins) + Delta)), al_nth(3, Ins)];
                        false -> Ins
                    end
                end, Acc)
            )
    end.

%% Minimum negative `[rbp + off]` spill offset used in xs (0 if none).
xa_be_x64_leaf_min_neg_rbp(Xs, Mn) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Mn;
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            Off = case (al_truthy(xa_be_x64_leaf_in_p(Op, [2, 95])) andalso
                (al_nth(2, Ins) =:= 5) andalso
                is_number(al_nth(3, Ins)) andalso
                (al_nth(3, Ins) < 0)) of
                true -> al_nth(3, Ins);
                false -> case (al_truthy(xa_be_x64_leaf_in_p(Op, [3, 96, 142])) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    is_number(al_nth(2, Ins)) andalso
                    (al_nth(2, Ins) < 0)) of
                    true -> al_nth(2, Ins);
                    false -> 0
                end
            end,
            xa_be_x64_leaf_min_neg_rbp(
                al_cdr(Xs),
                case (Off < Mn) of
                    true -> Off;
                    false -> Mn
                end
            )
    end.

%% True when x86-64 MIR list xs references private slot `[rbp + off]`.
xa_be_x64_leaf_uses_rbp_off_p(Xs, Off) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case case al_truthy(xa_be_x64_leaf_in_p(Op, [2, 95])) of
                true ->
                    ((al_nth(2, Ins) =:= 5) andalso (al_nth(3, Ins) =:= Off));
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(xa_be_x64_leaf_in_p(Op, [3, 96, 142])) of
                        true ->
                            ((al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) =:= Off));
                        false -> nil
                    end
            end
        end) of
            true -> true;
            false -> xa_be_x64_leaf_uses_rbp_off_p(al_cdr(Xs), Off)
        end
    end.

%% Verify `stk-desc` matches every `"stack"` entry of canonical classifier `cls-list` paired with `tags` in exact order.
xa_be_leaf_stk_desc_matches_cls_p(StkDesc, ClsList, Tags) ->
    case ((ClsList =:= nil orelse ClsList =:= []) orelse (Tags =:= nil orelse Tags =:= [])) of
        true -> (StkDesc =:= nil orelse StkDesc =:= []);
        false -> case (not (al_nth(1, al_car(ClsList)) =:= "stack")) of
            true -> xa_be_leaf_stk_desc_matches_cls_p(StkDesc, al_cdr(ClsList), al_cdr(Tags));
            false -> case (StkDesc =:= nil orelse StkDesc =:= []) of
                true -> nil;
                false -> C = al_car(ClsList),
                E = al_car(StkDesc),
                case (is_list(E) andalso E =/= []) of
                    true ->
                        case (xa_list_len(E) =:= 4) of
                            true ->
                                case (al_nth(0, E) =:= al_wrap((16 + al_nth(2, C)))) of
                                    true ->
                                        case (al_nth(1, E) =:= al_car(Tags)) of
                                            true ->
                                                case (al_nth(2, E) =:= al_nth(3, C)) of
                                                    true ->
                                                        xa_be_leaf_stk_desc_matches_cls_p(al_cdr(StkDesc), al_cdr(ClsList), al_cdr(Tags));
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
        end
    end.

%% True when any entry of `stk-desc` already has register home `(gpr . r)`.
xa_be_leaf_stk_has_gpr_p(StkDesc, R) ->
    case (StkDesc =:= nil orelse StkDesc =:= []) of
        true -> nil;
        false -> case (al_nth(3, al_car(StkDesc)) =:= al_cons(gpr, R)) of
            true -> true;
            false -> xa_be_leaf_stk_has_gpr_p(al_cdr(StkDesc), R)
        end
    end.

%% Locate the exact straight-line entry caller-stack load of `disp` for `tg` into scratch register `scratch`:
%% returns the index right after the load (or `raw-i32` pair), or -1 if absent before any branch/label/terminator.
xa_be_leaf_promo_find_load(Code, I, Disp, Tg, Isa, Scratch) ->
    case (I >= al_len(Code)) of
        true -> -1;
        false ->
            Ins = al_at(Code, I),
            X64P = (Isa =:= "x86-64"),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case (not (is_list(Ins) andalso Ins =/= [])) of
                true -> -1;
                false -> case ((I > 0) andalso
                    (Op =:= case al_truthy(X64P) of
                        true -> 0;
                        false -> lbl
                    end)) of
                    true -> -1;
                    false -> case (al_truthy(X64P) andalso (Tg =:= "raw-i32") andalso (Ins =:= [135, Scratch, 5, Disp])) of
                        true -> case ((al_wrap((I + 1)) < al_len(Code)) andalso
                            (al_at(Code, al_wrap((I + 1))) =:= [145, 32, Scratch, Scratch])) of
                            true -> al_wrap((I + 2));
                            false -> -1
                        end;
                        false -> case (al_truthy(X64P) andalso (Tg =:= "raw-u32") andalso (Ins =:= [135, Scratch, 5, Disp])) of
                            true -> al_wrap((I + 1));
                            false -> case (al_truthy(X64P) andalso (Tg =:= "raw-bool") andalso (Ins =:= [38, Scratch, 5, Disp])) of
                                true -> al_wrap((I + 1));
                                false -> case (al_truthy(X64P) andalso
                                    (not (Tg =:= "raw-i32")) andalso
                                    (not (Tg =:= "raw-u32")) andalso
                                    (not (Tg =:= "raw-bool")) andalso
                                    (Ins =:= [2, Scratch, 5, Disp])) of
                                    true -> al_wrap((I + 1));
                                    false -> case ((not al_truthy(X64P)) andalso
                                        (Tg =:= "raw-i32") andalso
                                        (Ins =:= ['ldrsw-x', Scratch, 29, Disp])) of
                                        true -> al_wrap((I + 1));
                                        false -> case ((not al_truthy(X64P)) andalso
                                            (Tg =:= "raw-u32") andalso
                                            (Ins =:= ['ldr-w', Scratch, 29, Disp])) of
                                            true -> al_wrap((I + 1));
                                            false -> case ((not al_truthy(X64P)) andalso
                                                (Tg =:= "raw-bool") andalso
                                                (Ins =:= ['ldr-b', Scratch, 29, Disp])) of
                                                true -> al_wrap((I + 1));
                                                false -> case ((not al_truthy(X64P)) andalso
                                                    (not (Tg =:= "raw-i32")) andalso
                                                    (not (Tg =:= "raw-u32")) andalso
                                                    (not (Tg =:= "raw-bool")) andalso
                                                    (Ins =:= ['ldr-x', Scratch, 29, Disp])) of
                                                    true -> al_wrap((I + 1));
                                                    false -> case (al_truthy(xa_be_leaf_mir_term_p(Ins, Isa)) orelse
                                                        (not al_null(xa_be_leaf_mir_br_lbl(Ins, Isa)))) of
                                                        true -> -1;
                                                        false -> xa_be_leaf_promo_find_load(Code, al_wrap((I + 1)), Disp, Tg, Isa, Scratch)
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

%% Skip 0..fuel straight-line in-place scratch tag-conversion ops starting at index j.
xa_be_leaf_promo_skip_conv(Code, J, Isa, Fuel) ->
    case ((J >= al_len(Code)) orelse (Fuel =< 0)) of
        true -> J;
        false -> case al_truthy(case (Isa =:= "x86-64") of
            true -> xa_be_leaf_x64_r11_conv_p(al_at(Code, J));
            false -> xa_be_leaf_a64_x16_conv_p(al_at(Code, J))
        end) of
            true -> xa_be_leaf_promo_skip_conv(Code, al_wrap((J + 1)), Isa, al_wrap((Fuel - 1)));
            false -> J
        end
    end.

%% True when `ins` is a read-only frame-pointer load (`[rbp + disp]` on x86-64, `[x29, #disp]` on AArch64) into a
%% non-frame register. Every other instruction touching `rbp`/`rsp` (x86-64) or `x29`/`x30`/`sp` (AArch64), including
%% ANY private stack store (GPR, FPR, vector, narrow, wide, pair, immediate, indexed, push, RMW, or address-taking
%% `lea`/`add` of `rbp`/`x29`/`sp`), is rejected by `xa-be-leaf-promo-priv-store-p`.
xa_be_leaf_promo_fp_load_p(Ins, Isa) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            begin
                Op = al_car(Ins),
                case (Isa =:= "x86-64") of
                    true ->
                        case al_truthy(xa_be_x64_leaf_in_p(Op, [2, 38, 95, 135])) of
                            true ->
                                ((al_nth(2, Ins) =:= 5) andalso
                                    is_number(al_nth(3, Ins)) andalso
                                    ((Op =:= 95) orelse (not al_truthy(xa_be_leaf_x64_fp_sp_p(al_nth(1, Ins))))));
                            false -> nil
                        end;
                    false ->
                        case al_truthy(xa_be_x64_leaf_in_p(Op, ['ldr-x', 'ldr-w', 'ldrsw-x', 'ldr-b', 'ldr-d', 'ldur-x', 'ldur-d'])) of
                            true ->
                                case (al_nth(2, Ins) =:= 29) of
                                    true ->
                                        case is_number(al_nth(3, Ins)) of
                                            true ->
                                                case xa_be_x64_leaf_in_p(Op, ['ldr-d', 'ldur-d']) of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        (not al_truthy(xa_be_leaf_a64_fp_sp_p(al_nth(1, Ins))))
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
    end.

%% True when `ins` is ANY private stack store or other forbidden frame/stack-pointer access (GPR, FPR, vector,
%% narrow, wide, pair, immediate, indexed, push/pop/call/probe, RMW, or address-taking `lea`/`add` of `rbp`/`rsp`/
%% `x29`/`x30`/`sp`): rejects promotion unconditionally with zero copy-tracking heuristics (Sol-R3-H1 / Opus-R3-L1).
xa_be_leaf_promo_priv_store_p(Ins, Isa) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_promo_fp_load_p(Ins, Isa)) of
            true -> nil;
            false -> case (Isa =:= "x86-64") of
                true -> xa_be_leaf_x64_touches_fp_sp_p(Ins);
                false -> xa_be_leaf_a64_touches_fp_sp_p(Ins)
            end
        end
    end.

%% Update scratch-liveness across known leaf MIR instruction `ins`: returns `'keep`, `'kill` (writes `scratch`),
%% or `'bad` on any unknown opcode (fail closed). No copy-alias heuristics are needed because ANY reachable private
%% stack store after the promoted load rejects promotion unconditionally.
xa_be_leaf_promo_step(Ins, Isa, Scratch) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> bad;
        false ->
            Op = al_car(Ins),
            case (Isa =:= "x86-64") of
                true -> case (not is_number(Op)) of
                    true -> bad;
                    false -> case al_truthy(xa_be_x64_leaf_in_p(
                        Op,
                        [
                            0,
                            5,
                            6,
                            7,
                            8,
                            21,
                            51,
                            191,
                            267,
                            10,
                            13,
                            22,
                            28,
                            91,
                            3,
                            39,
                            136,
                            144,
                            142,
                            41,
                            43,
                            45,
                            188,
                            248,
                            96,
                            115,
                            83,
                            86,
                            87,
                            88,
                            89,
                            90,
                            94,
                            95,
                            114,
                            116,
                            117,
                            152,
                            168,
                            184,
                            185,
                            195,
                            196,
                            197,
                            79,
                            92
                        ]
                    )) of
                        true -> keep;
                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [63, 64, 65, 66])) of
                            true -> case ((Scratch =:= 0) orelse (Scratch =:= 2)) of
                                true -> kill;
                                false -> keep
                            end;
                            false -> case (Op =:= 52) of
                                true -> case (Scratch =:= 2) of
                                    true -> kill;
                                    false -> keep
                                end;
                                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [76, 140, 145])) of
                                    true -> case (al_nth(2, Ins) =:= Scratch) of
                                        true -> kill;
                                        false -> keep
                                    end;
                                    false -> case al_truthy(xa_be_x64_leaf_in_p(
                                        Op,
                                        [
                                            1,
                                            2,
                                            4,
                                            11,
                                            12,
                                            14,
                                            16,
                                            23,
                                            24,
                                            25,
                                            26,
                                            27,
                                            29,
                                            30,
                                            31,
                                            32,
                                            33,
                                            34,
                                            35,
                                            36,
                                            37,
                                            38,
                                            40,
                                            42,
                                            44,
                                            56,
                                            57,
                                            58,
                                            61,
                                            62,
                                            67,
                                            69,
                                            77,
                                            78,
                                            80,
                                            120,
                                            135,
                                            137,
                                            138,
                                            139,
                                            141,
                                            143,
                                            148,
                                            163,
                                            183,
                                            187,
                                            189,
                                            207,
                                            245,
                                            246,
                                            247,
                                            266
                                        ]
                                    )) of
                                        true -> case (al_nth(1, Ins) =:= Scratch) of
                                            true -> kill;
                                            false -> keep
                                        end;
                                        false -> bad
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case (not is_atom(Op)) of
                    true -> bad;
                    false -> case al_truthy(xa_be_x64_leaf_in_p(
                        Op,
                        [
                            lbl,
                            nop,
                            ret,
                            b,
                            bcond,
                            cbz,
                            cbnz,
                            tbz,
                            tbnz,
                            'cmp-i',
                            'cmn-i',
                            'cmp-i12',
                            'cmn-i12',
                            'tst-bm',
                            'tst-bm0',
                            'ccmp-i',
                            'cmp-r',
                            'cmp-r-asr63',
                            'tst-r',
                            'cmp-r-lsl',
                            'cmp-r-lsr',
                            'cmp-r-asr',
                            'tst-r-lsl',
                            'tst-r-lsr',
                            'tst-r-asr',
                            'str-x',
                            'str-w',
                            'str-h',
                            'str-b',
                            'stur-x',
                            'stur-w',
                            'stur-h',
                            'stur-b',
                            'str-rx',
                            'str-rw',
                            'str-rh',
                            'str-rb',
                            'stp-off',
                            'ldr-d',
                            'ldr-s',
                            'ldur-d',
                            'ldur-s',
                            'str-d',
                            'str-s',
                            'stur-d',
                            'stur-s',
                            'ldr-rd',
                            'ldr-rs',
                            'str-rd',
                            'str-rs',
                            'fadd-d',
                            'fsub-d',
                            'fmul-d',
                            'fdiv-d',
                            'fsqrt-d',
                            'frintm-d',
                            'frintp-d',
                            'frintz-d',
                            'fmov-dd',
                            'fcvt-ds',
                            'fcvt-sd',
                            'fmadd-d',
                            'fmsub-d',
                            'fcmp-d',
                            'fcsel-d',
                            'fmov-dx',
                            'scvtf-dx'
                        ]
                    )) of
                        true -> keep;
                        false -> case (Op =:= 'ldp-off') of
                            true -> case ((al_nth(1, Ins) =:= Scratch) orelse (al_nth(2, Ins) =:= Scratch)) of
                                true -> kill;
                                false -> keep
                            end;
                            false -> case al_truthy(xa_be_x64_leaf_in_p(
                                Op,
                                [
                                    'mov-rr',
                                    movz,
                                    movn,
                                    movk,
                                    'neg-r',
                                    'mvn-r',
                                    clz,
                                    rbit,
                                    rev,
                                    rev32,
                                    'add-i',
                                    'sub-i',
                                    'add-i12',
                                    'sub-i12',
                                    'ror-i32',
                                    'ror-i64',
                                    ubfm,
                                    sbfm,
                                    'and-bm',
                                    'orr-bm',
                                    'eor-bm',
                                    'and-bm0',
                                    'orr-bm0',
                                    'eor-bm0',
                                    'add-r',
                                    'sub-r',
                                    'and-r',
                                    'bic-r',
                                    'orr-r',
                                    'orn-r',
                                    'eor-r',
                                    mul,
                                    smulh,
                                    umulh,
                                    lslv,
                                    lsrv,
                                    asrv,
                                    rorv,
                                    rorv32,
                                    sdiv,
                                    udiv,
                                    madd,
                                    msub,
                                    'add-r-lsl',
                                    'add-r-lsr',
                                    'add-r-asr',
                                    'sub-r-lsl',
                                    'sub-r-lsr',
                                    'sub-r-asr',
                                    'and-r-lsl',
                                    'and-r-lsr',
                                    'and-r-asr',
                                    'orr-r-lsl',
                                    'orr-r-lsr',
                                    'orr-r-asr',
                                    'eor-r-lsl',
                                    'eor-r-lsr',
                                    'eor-r-asr',
                                    'adds-r',
                                    'subs-r',
                                    'adds-i',
                                    'subs-i',
                                    'adds-i12',
                                    'subs-i12',
                                    csel,
                                    csinc,
                                    csinv,
                                    csneg,
                                    cset,
                                    'adr-ldr-x',
                                    'fmov-xd',
                                    'ldr-x',
                                    'ldr-w',
                                    'ldrsw-x',
                                    'ldr-h',
                                    'ldrsh-x',
                                    'ldr-b',
                                    'ldrsb-x',
                                    'ldur-x',
                                    'ldur-w',
                                    'ldursw-x',
                                    'ldur-h',
                                    'ldursh-x',
                                    'ldur-b',
                                    'ldursb-x',
                                    'ldr-rx',
                                    'ldr-rw',
                                    'ldr-rh',
                                    'ldr-rb',
                                    'ldrsw-rx',
                                    'ldrsh-rx',
                                    'ldrsb-rx'
                                ]
                            )) of
                                true -> case (al_nth(1, Ins) =:= Scratch) of
                                    true -> kill;
                                    false -> keep
                                end;
                                false -> bad
                            end
                        end
                    end
                end
            end
    end.

%% Forward CFG walk from `j1` (right after a promoted candidate load + in-place conversions): visits EVERY instruction
%% reachable from `j1` (never stopping on scratch kill), rejects immediately on ANY private stack store (GPR, FPR,
%% vector, narrow, wide, pair, immediate, indexed, push, RMW, or any non-load access to `rbp`/`rsp`/`x29`/`x30`/`sp`)
%% or any unknown opcode / bad branch / fall-off, and requires `scratch` to actually be read before overwrite on at
%% least one path (blocking omitted/dead stores).
xa_be_leaf_promo_walk(Code, Wl, Isa, Scratch, Lbls, Bail, Seen, AnyRead) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> AnyRead;
        false ->
            I = al_car(al_car(Wl)),
            Live = al_cdr(al_car(Wl)),
            Rest = al_cdr(Wl),
            Bit = case al_truthy(Live) of
                true -> 2;
                false -> 1
            end,
            case ((I < 0) orelse (I >= al_len(Code))) of
                true -> nil;
                false -> Old = case maps:is_key(I, Seen) of
                    true -> maps:get(I, Seen, nil);
                    false -> 0
                end,
                case (not ((Old band Bit) =:= 0)) of
                    true -> xa_be_leaf_promo_walk(Code, Rest, Isa, Scratch, Lbls, Bail, Seen, AnyRead);
                    false ->
                        Seen1 = al_put(Seen, I, (Old bor Bit)),
                        Ins = al_at(Code, I),
                        X64P = (Isa =:= "x86-64"),
                        Op = case (is_list(Ins) andalso Ins =/= []) of
                            true -> al_car(Ins);
                            false -> nil
                        end,
                        case (not (is_list(Ins) andalso Ins =/= [])) of
                            true -> nil;
                            false -> case (Op =:= case al_truthy(X64P) of
                                true -> 0;
                                false -> lbl
                            end) of
                                true -> xa_be_leaf_promo_walk(
                                    Code,
                                    al_cons(al_cons(al_wrap((I + 1)), Live), Rest),
                                    Isa,
                                    Scratch,
                                    Lbls,
                                    Bail,
                                    Seen1,
                                    AnyRead
                                );
                                false -> case al_truthy(xa_be_leaf_promo_priv_store_p(Ins, Isa)) of
                                    true -> nil;
                                    false -> RdHit = case al_truthy(Live) of
                                        true ->
                                            case al_truthy(X64P) of
                                                true -> xa_be_x64_leaf_reads_reg_p(Ins, Scratch);
                                                false -> xa_be_a64_leaf_reads_gpr_p(Ins, Scratch)
                                            end;
                                        false -> nil
                                    end,
                                    Ar1 = case AnyRead of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> RdHit end,
                                    St = xa_be_leaf_promo_step(Ins, Isa, Scratch),
                                    Live1 = case al_truthy(Live) of true -> (St =:= keep); false -> nil end,
                                    L = xa_be_leaf_mir_br_lbl(Ins, Isa),
                                    BailP = ((not (Bail =:= nil orelse Bail =:= [])) andalso (L =:= Bail)),
                                    case (St =:= bad) of
                                        true -> nil;
                                        false -> case al_truthy(xa_be_leaf_mir_term_p(Ins, Isa)) of
                                            true -> case ((L =:= nil orelse L =:= []) orelse al_truthy(BailP)) of
                                                true -> xa_be_leaf_promo_walk(Code, Rest, Isa, Scratch, Lbls, Bail, Seen1, Ar1);
                                                false -> case maps:is_key(L, Lbls) of
                                                    true -> xa_be_leaf_promo_walk(
                                                        Code,
                                                        al_cons(al_cons(maps:get(L, Lbls, nil), Live1), Rest),
                                                        Isa,
                                                        Scratch,
                                                        Lbls,
                                                        Bail,
                                                        Seen1,
                                                        Ar1
                                                    );
                                                    false -> nil
                                                end
                                            end;
                                            false -> case (not (L =:= nil orelse L =:= [])) of
                                                true -> case al_truthy(BailP) of
                                                    true -> xa_be_leaf_promo_walk(
                                                        Code,
                                                        al_cons(al_cons(al_wrap((I + 1)), Live1), Rest),
                                                        Isa,
                                                        Scratch,
                                                        Lbls,
                                                        Bail,
                                                        Seen1,
                                                        Ar1
                                                    );
                                                    false -> case maps:is_key(L, Lbls) of
                                                        true -> xa_be_leaf_promo_walk(
                                                            Code,
                                                            [al_cons(al_wrap((I + 1)), Live1) | al_cons(al_cons(maps:get(L, Lbls, nil), Live1), Rest)],
                                                            Isa,
                                                            Scratch,
                                                            Lbls,
                                                            Bail,
                                                            Seen1,
                                                            Ar1
                                                        );
                                                        false -> nil
                                                    end
                                                end;
                                                false -> xa_be_leaf_promo_walk(
                                                    Code,
                                                    al_cons(al_cons(al_wrap((I + 1)), Live1), Rest),
                                                    Isa,
                                                    Scratch,
                                                    Lbls,
                                                    Bail,
                                                    Seen1,
                                                    Ar1
                                                )
                                            end
                                        end
                                    end
                                end
                            end
                        end
                end
            end
    end.

%% True iff a non-`raw-f64` spilled parameter whose RA slot disappeared from `code` is a genuine peephole-forwarded
%% scratch home: its exact caller-stack load into `scratch` sits in the straight-line entry prefix, NO private stack
%% store of any kind is reachable after the promoted load, and `scratch` is actually read before kill.
xa_be_leaf_promo_forwarded_p(Code, Disp, Tg, Isa, Scratch, Lbls, Bail) ->
    X64P = (Isa =:= "x86-64"),
    Lbl0P = ((al_len(Code) > 0) andalso
        al_pairp(al_at(Code, 0)) andalso
        (al_car(al_at(Code, 0)) =:= case al_truthy(X64P) of
            true -> 0;
            false -> lbl
        end)),
    J0 = xa_be_leaf_promo_find_load(
        Code,
        case al_truthy(Lbl0P) of
            true -> 1;
            false -> 0
        end,
        Disp,
        Tg,
        Isa,
        Scratch
    ),
    case (J0 < 0) of
        true -> nil;
        false ->
            J1 = xa_be_leaf_promo_skip_conv(
                Code,
                J0,
                Isa,
                case al_truthy(X64P) of
                    true -> 4;
                    false -> 3
                end
            ),
            xa_be_leaf_promo_walk(Code, [al_cons(J1, true)], Isa, Scratch, Lbls, Bail, #{}, nil)
    end.

%% Remap any `(mem . ra-off)` spill homes in `stk-desc` by `delta` into final descriptor offsets; when a non-`raw-f64`
%% integer/bool/ptr RA spill slot was genuinely eliminated by peephole forwarding into scratch register `scratch`
%% (at most ONE promoted home per scratch register, ZERO reachable private stack stores after the promoted load, and
%% scratch actually read before kill), promote its exact home to `(gpr . scratch)`. Never promotes `raw-f64`.
xa_be_leaf_remap_stk_desc_body_ex(StkDesc, Delta, Body, Isa, Scratch, Bail) ->
    Code = xa_air_list_to_vec(Body),
    Lbls = xa_be_leaf_mir_labels(
        Code,
        0,
        case (Isa =:= "x86-64") of
            true -> 0;
            false -> lbl
        end,
        #{}
    ),
    Pused = xa_be_leaf_stk_has_gpr_p(StkDesc, Scratch),
    xa_be_leaf_remap_stk_desc_loop(StkDesc, Delta, Body, Code, Isa, Scratch, Lbls, Bail, Pused, nil).

xa_be_leaf_remap_stk_desc_loop(StkDesc, Delta, Body, Code, Isa, Scratch, Lbls, Bail, Pused, Acc) ->
    case (StkDesc =:= nil orelse StkDesc =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(StkDesc),
            Disp = al_nth(0, E),
            Tg = al_nth(1, E),
            H = al_nth(3, E),
            Promo = case (not al_truthy(Pused)) of
                true ->
                    case (is_list(H) andalso H =/= []) of
                        true ->
                            case (al_car(H) =:= mem) of
                                true ->
                                    case (not (Tg =:= "raw-f64")) of
                                        true ->
                                            case (not al_truthy(case (Isa =:= "x86-64") of
                                                true -> xa_be_x64_leaf_uses_rbp_off_p(Body, al_cdr(H));
                                                false -> xa_be_a64_leaf_uses_fp_off_p(Body, al_cdr(H))
                                            end)) of
                                                true ->
                                                    xa_be_leaf_promo_forwarded_p(Code, Disp, Tg, Isa, Scratch, Lbls, Bail);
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
            H1 = case (not ((is_list(H) andalso H =/= []) andalso (al_car(H) =:= mem))) of
                true -> H;
                false -> case al_truthy(Promo) of
                    true -> al_cons(gpr, Scratch);
                    false -> al_cons(mem, al_wrap((al_cdr(H) + Delta)))
                end
            end,
            xa_be_leaf_remap_stk_desc_loop(
                al_cdr(StkDesc),
                Delta,
                Body,
                Code,
                Isa,
                Scratch,
                Lbls,
                Bail,
                case Pused of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Promo end,
                al_cons([Disp, Tg, al_nth(2, E), H1], Acc)
            )
    end.

%% x86-64 MIR clone of a unified leaf body with optional Wave 4A-3 caller-stack descriptor `stk-desc`.
xa_be_x64_leaf_clone_u_ex(UIr, Flbl, CSym, Fixr, Win64P, CsP, MemP, SpillP, StkDesc) ->
    Ir = xa_norm_insts(UIr),
    Bail = xa_be_leaf_bail_lbl(CSym),
    StkP = (is_list(StkDesc) andalso StkDesc =/= []),
    Uf = case ((is_list(Ir) andalso Ir =/= []) andalso (al_car(Ir) =:= [0, Flbl])) of
        true -> xa_be_x64_leaf_ra_unframe(xa_be_x64_leaf_strip_gs224(xa_be_x64_leaf_strip_dbg(al_cdr(Ir), nil), nil));
        false -> fail
    end,
    Body0 = case ((Uf =:= fail) orelse
        ((not al_truthy(SpillP)) andalso (not al_truthy(StkP)) andalso (al_at(Uf, 2) > 0))) of
        true -> fail;
        false -> al_at(Uf, 0)
    end,
    Mo = case (Uf =:= fail) of
        true -> MemP;
        false -> case ((al_at(Uf, 2) > 0) orelse al_truthy(StkP)) of
            true -> al_vec([
                MemP,
                al_wrap((0 - al_wrap((al_at(Uf, 1) + al_at(Uf, 2))))),
                al_wrap((0 - al_at(Uf, 1))),
                StkDesc
            ]);
            false -> MemP
        end
    end,
    Lm0 = case (Body0 =:= fail) of
        true -> fail;
        false -> xa_be_x64_leaf_label_map(Body0, Flbl, (".Llf_" ++ (CSym ++ "_")), #{}, #{})
    end,
    Lm = case ((Lm0 =:= fail) orelse maps:is_key(Bail, Lm0)) of
        true -> fail;
        false -> al_put(Lm0, Bail, Bail)
    end,
    Tails = case (Lm =:= fail) of
        true -> nil;
        false -> al_put(xa_be_x64_leaf_label_tails(Body0, #{}), Bail, [[21]])
    end,
    Sh = case ((Lm =:= fail) orelse al_truthy(xa_be_x64_leaf_refs_p(Body0, Flbl))) of
        true -> fail;
        false -> xa_be_x64_leaf_strip_head(Body0, Fixr, nil, nil, Tails)
    end,
    Body = case (Sh =:= fail) of
        true -> fail;
        false -> al_cdr(Sh)
    end,
    Blks = case (Body =:= fail) of
        true -> nil;
        false -> xa_be_x64_leaf_split(Body, Flbl, nil, nil)
    end,
    Seen = case (Body =:= fail) of
        true -> fail;
        false ->
            xa_be_x64_leaf_u_reach(
                [Flbl],
                xa_be_x64_leaf_blk_map(Blks, #{}),
                xa_be_x64_leaf_next_map(Blks, #{}),
                Lm,
                Bail,
                #{}
            )
    end,
    Rmask = xa_be_x64_leaf_rmask(Win64P, CsP),
    R = case (Seen =:= fail) of
        true -> fail;
        false ->
            xa_be_x64_leaf_u_emit_blks(
                Blks,
                Seen,
                al_put(Lm, Flbl, (".Lleaf_" ++ CSym)),
                Rmask,
                Win64P,
                Mo,
                nil,
                0
            )
    end,
    Fwd = case (R =:= fail) of
        true -> nil;
        false -> lists:reverse(al_car(R))
    end,
    Mneg = case (al_truthy(StkP) andalso (not (R =:= fail))) of
        true -> xa_be_x64_leaf_min_neg_rbp(Fwd, 0);
        false -> 0
    end,
    Spill1 = case (not al_truthy(StkP)) of
        true -> case (Uf =:= fail) of
            true -> 0;
            false -> al_at(Uf, 2)
        end;
        false -> case (Mneg < 0) of
            true -> al_wrap((al_wrap((0 - al_at(Uf, 1))) - Mneg));
            false -> 0
        end
    end,
    H1 = case (not al_truthy(StkP)) of
        true -> case (Uf =:= fail) of
            true -> 0;
            false -> al_at(Uf, 1)
        end;
        false -> case (Mneg < 0) of
            true -> al_at(Uf, 1);
            false -> 0
        end
    end,
    case ((not (R =:= fail)) andalso
        (al_truthy(SpillP) orelse (Spill1 =:= 0)) andalso
        al_truthy(xa_be_x64_leaf_ends_p(al_car(R))) andalso
        ((not al_truthy(al_car(Sh))) orelse
            al_truthy(xa_be_x64_leaf_r11_dead_p(Fwd, 11, al_put(xa_be_x64_leaf_label_tails(Fwd, #{}), Bail, [[21]]), #{})))) of
        true ->
            al_vec([
                Fwd,
                case (xa_be_leaf_bail_refs(Fwd, Bail, 0) > 0) of
                    true -> 2;
                    false -> 1
                end,
                xa_be_leaf_used_cs(
                    case al_truthy(Win64P) of
                        true -> [3, 6, 7, 12, 13, 14, 15];
                        false -> [3, 12, 13, 14, 15]
                    end,
                    al_cdr(R),
                    nil
                ),
                Spill1,
                H1
            ]);
        false -> nil
    end.

%% True when every parameter has an admitted leaf C type (`i64`/`int`/`u64`/`c-ptr`/`i32`/`u32`/`bool`/`f64`).
xa_be_leaf_c_params_ok_p(Params) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Fty = xa_be_x64_param_fty(al_car(Params)),
            case (Fty =:= "f64") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Fty =:= "bool") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_be_x64_leaf_int_fty_p(Fty)
                    end
            end
        end) of
            true -> xa_be_leaf_c_params_ok_p(al_cdr(Params));
            false -> nil
        end
    end.

%% Unified x86-64 signature gate (Sections 3.1, 3.8): admits register-only signatures AND framed C-stack
%% signatures up to 16 total parameters via `xa-ffi-classify-args`.
xa_be_x64_leaf_u_sig_p(Params, RetTy, Win64P) ->
    case al_truthy(xa_be_x64_leaf_in_p(RetTy, ["i64", "int", "u64", "i32", "u32", "bool", "void", "f64"])) of
        true ->
            case al_truthy(xa_be_leaf_c_params_ok_p(Params)) of
                true ->
                    case xa_be_x64_leaf_sig_ok_td_p(Params, "i64", Win64P, 0, 0) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (xa_list_len(Params) =< 16)
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Wave 4A-3 `"leaf-c-abi"` entry parameter split on x86-64 driven by `xa-ffi-classify-args`:
%% returns `(list reg-pairs stk-loads)` where each `stk-loads` item is `(list slot sz tag loc)`.
xa_be_x64_leaf_cabi_split(Params, ClsList, Tags, LocMap, Vmap, LiveM, Win64P, RegPairs, StkLoads) ->
    case ((Params =:= nil orelse Params =:= []) orelse
        (ClsList =:= nil orelse ClsList =:= []) orelse
        (Tags =:= nil orelse Tags =:= [])) of
        true -> [lists:reverse(RegPairs), lists:reverse(StkLoads)];
        false ->
            P = al_car(Params),
            E = al_car(ClsList),
            Tg = al_car(Tags),
            Cls = al_nth(1, E),
            Slot = al_nth(2, E),
            Sz = al_nth(3, E),
            Vid0 = xa_air_ra_vmap_get(Vmap, xa_air_v_param_name(P)),
            Vid = case (Vid0 =:= nil orelse Vid0 =:= []) of
                true -> -1;
                false -> Vid0
            end,
            LiveP = case (Vid >= 0) of true -> xa_be_x64_live_vid_p(LiveM, Vid); false -> nil end,
            Loc = case al_truthy(LiveP) of
                true -> maps:get(Vid, LocMap, nil);
                false -> nil
            end,
            case (Cls =:= "gpr") of
                true -> Src = al_nth(Slot, case al_truthy(Win64P) of
    true -> ["rcx", "rdx", "r8", "r9"];
    false -> ["rdi", "rsi", "rdx", "rcx", "r8", "r9"]
end),
                xa_be_x64_leaf_cabi_split(
                    al_cdr(Params),
                    al_cdr(ClsList),
                    al_cdr(Tags),
                    LocMap,
                    Vmap,
                    LiveM,
                    Win64P,
                    case (Loc =:= nil orelse Loc =:= []) of
                        true -> RegPairs;
                        false -> al_cons(al_cons(Loc, Src), RegPairs)
                    end,
                    StkLoads
                );
                false -> case (Cls =:= "fpr") of
                    true -> Src_1 = al_nth(Slot, ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"]),
                    xa_be_x64_leaf_cabi_split(
                        al_cdr(Params),
                        al_cdr(ClsList),
                        al_cdr(Tags),
                        LocMap,
                        Vmap,
                        LiveM,
                        Win64P,
                        case (Loc =:= nil orelse Loc =:= []) of
                            true -> RegPairs;
                            false -> al_cons(al_cons(Loc, Src_1), RegPairs)
                        end,
                        StkLoads
                    );
                    false -> case (Cls =:= "stack") of
                        true -> xa_be_x64_leaf_cabi_split(
                            al_cdr(Params),
                            al_cdr(ClsList),
                            al_cdr(Tags),
                            LocMap,
                            Vmap,
                            LiveM,
                            Win64P,
                            RegPairs,
                            case (Loc =:= nil orelse Loc =:= []) of
                                true -> StkLoads;
                                false -> al_cons([Slot, Sz, Tg, Loc], StkLoads)
                            end
                        );
                        false -> error(("x64 leaf-c-abi: unexpected arg class: " ++ al_str(Cls)))
                    end
                end
            end
    end.

%% Emit read-only per-tag caller-stack loads `[rbp + 16 + slot]` for Wave 4A-3 `"leaf-c-abi"` (Sections 3.4, 3.5, 3.8).
xa_be_x64_leaf_cabi_load_stk(StkLoads, Fr, St) ->
    case (StkLoads =:= nil orelse StkLoads =:= []) of
        true -> St;
        false ->
            It = al_car(StkLoads),
            Slot = al_nth(0, It),
            Tg = al_nth(2, It),
            Xloc = xa_be_x64_resolve_loc(al_nth(3, It), Fr),
            Disp = al_wrap((16 + Slot)),
            GprP = (al_car(Xloc) =:= gpr),
            XmmP = (al_car(Xloc) =:= xmm),
            R = case al_truthy(GprP) of
                true -> al_cdr(Xloc);
                false -> 11
            end,
            St1 = case (Tg =:= "raw-f64") of
                true -> case al_truthy(XmmP) of
                    true -> xa_be_x64_emit([95, al_cdr(Xloc), 5, Disp], St);
                    false ->
                        _Th1 = St,
                        _Th2 = xa_be_x64_emit([2, 11, 5, Disp], _Th1),
                        xa_be_x64_store_gpr(Xloc, 11, _Th2)
                end;
                false -> case (Tg =:= "raw-i32") of
                    true -> S0 = begin
                        _Th1_1 = St,
                        _Th2_1 = xa_be_x64_emit([135, 11, 5, Disp], _Th1_1),
                        _Th3 = xa_be_x64_emit([145, 32, R, 11], _Th2_1),
                        xa_be_x64_emit([34, R, 3], _Th3)
                    end,
                    case al_truthy(GprP) of
                        true -> S0;
                        false -> xa_be_x64_store_gpr(Xloc, 11, S0)
                    end;
                    false -> case (Tg =:= "raw-u32") of
                        true -> S0_1 = begin
                            _Th1_2 = St,
                            _Th2_2 = xa_be_x64_emit([135, R, 5, Disp], _Th1_2),
                            xa_be_x64_emit([34, R, 3], _Th2_2)
                        end,
                        case al_truthy(GprP) of
                            true -> S0_1;
                            false -> xa_be_x64_store_gpr(Xloc, 11, S0_1)
                        end;
                        false -> case (Tg =:= "raw-bool") of
                            true -> S0_2 = begin
                                _Th1_3 = St,
                                _Th2_3 = xa_be_x64_emit([38, R, 5, Disp], _Th1_3),
                                _Th3_1 = xa_be_x64_emit([28, R, R], _Th2_3),
                                _Th4 = xa_be_x64_emit([140, "ne", R], _Th3_1),
                                xa_be_x64_emit([141, R], _Th4)
                            end,
                            case al_truthy(GprP) of
                                true -> S0_2;
                                false -> xa_be_x64_store_gpr(Xloc, 11, S0_2)
                            end;
                            false -> case ((Tg =:= "raw-u64-mod") orelse (Tg =:= "raw-ptr56")) of
                                true -> S0_3 = xa_be_x64_emit([2, R, 5, Disp], St),
                                case al_truthy(GprP) of
                                    true -> S0_3;
                                    false -> xa_be_x64_store_gpr(Xloc, 11, S0_3)
                                end;
                                false -> S0_4 = begin
                                    _Th1_4 = St,
                                    _Th2_4 = xa_be_x64_emit([2, R, 5, Disp], _Th1_4),
                                    xa_be_x64_emit([34, R, 3], _Th2_4)
                                end,
                                case al_truthy(GprP) of
                                    true -> S0_4;
                                    false -> xa_be_x64_store_gpr(Xloc, 11, S0_4)
                                end
                            end
                        end
                    end
                end
            end,
            xa_be_x64_leaf_cabi_load_stk(al_cdr(StkLoads), Fr, St1)
    end.

%% Emit x86-64 `"leaf-c-abi"` entry parameter copies: register parcopy first, then read-only `[rbp + 16 + slot]` loads.
xa_be_x64_emit_entry_params_leaf_c_abi(AirFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, Plan, St) ->
    Params = xa_air_fn_params(AirFn),
    LiveM = xa_be_x64_fr_live_m(Fr),
    Win64P = xa_tgt_win64_abi_p(al_at(Plan, 3)),
    Sp = xa_be_x64_leaf_cabi_split(
        Params,
        al_at(Plan, 1),
        al_at(Plan, 2),
        LocMap,
        Vmap,
        LiveM,
        Win64P,
        nil,
        nil
    ),
    RegPairs = xa_append_fast(al_nth(0, Sp), xa_be_x64_clo_self_pairs(CloSelfVids, LocMap, LiveM, nil)),
    Movs = case (RegPairs =:= nil orelse RegPairs =:= []) of
        true -> nil;
        false -> xa_be_x64_resolve_parcopy_fr(RegPairs, Fr)
    end,
    case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
        true -> error(("x64 leaf-c-abi parcopy error: " ++ al_nth(1, Movs)));
        false ->
            _Th1 = St,
            _Th2 = xa_be_x64_emit_parcopy_movs(Movs, Fr, _Th1),
            xa_be_x64_leaf_cabi_load_stk(al_nth(1, Sp), Fr, _Th2)
    end.

%% Build the initial caller-stack descriptor `(disp tag sz home)` from exact RA locations for a `"leaf-c-abi"` clone:
%% `'dead`, `(gpr . id)`, `(fpr . id)`, or `(mem . ra-off)` (never erased to `'reg`).
xa_be_x64_leaf_param_homes(AirFn, Plan, LocMap, Vmap, Fr) ->
    xa_be_x64_leaf_param_homes_loop(
        xa_air_fn_params(AirFn),
        al_at(Plan, 1),
        al_at(Plan, 2),
        LocMap,
        Vmap,
        xa_be_x64_fr_live_m(Fr),
        Fr,
        nil
    ).

xa_be_x64_leaf_param_homes_loop(Params, ClsList, Tags, LocMap, Vmap, LiveM, Fr, Acc) ->
    case ((Params =:= nil orelse Params =:= []) orelse
        (ClsList =:= nil orelse ClsList =:= []) orelse
        (Tags =:= nil orelse Tags =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(ClsList),
            Tg = al_car(Tags),
            case (not (al_nth(1, E) =:= "stack")) of
                true ->
                    xa_be_x64_leaf_param_homes_loop(
                        al_cdr(Params),
                        al_cdr(ClsList),
                        al_cdr(Tags),
                        LocMap,
                        Vmap,
                        LiveM,
                        Fr,
                        Acc
                    );
                false ->
                    Vid0 = xa_air_ra_vmap_get(Vmap, xa_air_v_param_name(al_car(Params))),
                    Vid = case (Vid0 =:= nil orelse Vid0 =:= []) of
                        true -> -1;
                        false -> Vid0
                    end,
                    Loc = case ((Vid >= 0) andalso al_truthy(xa_be_x64_live_vid_p(LiveM, Vid))) of
                        true -> maps:get(Vid, LocMap, nil);
                        false -> nil
                    end,
                    Xloc = case (Loc =:= nil orelse Loc =:= []) of
                        true -> nil;
                        false -> xa_be_x64_resolve_loc(Loc, Fr)
                    end,
                    Home = case (Xloc =:= nil orelse Xloc =:= []) of
                        true -> dead;
                        false -> case (al_car(Xloc) =:= mem) of
                            true -> al_cons(mem, al_cdr(Xloc));
                            false -> case (al_car(Xloc) =:= gpr) of
                                true -> al_cons(gpr, al_cdr(Xloc));
                                false -> case (al_car(Xloc) =:= xmm) of
                                    true -> al_cons(fpr, al_cdr(Xloc));
                                    false -> bad
                                end
                            end
                        end
                    end,
                    xa_be_x64_leaf_param_homes_loop(
                        al_cdr(Params),
                        al_cdr(ClsList),
                        al_cdr(Tags),
                        LocMap,
                        Vmap,
                        LiveM,
                        Fr,
                        al_cons([al_wrap((16 + al_nth(2, E))), Tg, al_nth(3, E), Home], Acc)
                    )
            end
    end.

%% Raw-argument register list `(kind . reg)` for Tier-2 `arg_save`, driven by `cls-list` (never saves `"stack"` slots).
xa_be_x64_leaf_arg_regs_cls(ClsList, Win64P, Acc) ->
    case (ClsList =:= nil orelse ClsList =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(ClsList),
            Cls = al_nth(1, E),
            Slot = al_nth(2, E),
            xa_be_x64_leaf_arg_regs_cls(
                al_cdr(ClsList),
                Win64P,
                case (Cls =:= "gpr") of
                    true -> al_cons(al_cons(g, al_nth(Slot, case al_truthy(Win64P) of
                    true -> [1, 2, 8, 9];
                    false -> [7, 6, 2, 1, 8, 9]
                end)), Acc);
                    false -> case (Cls =:= "fpr") of
                        true -> al_cons(al_cons(f, Slot), Acc);
                        false -> Acc
                    end
                end
            )
    end.

%% Register-passed tagged fixnum GPRs from `cls-list` and `tags` (excludes `"fpr"` and `"stack"` entries).
xa_be_x64_leaf_fix_regs_cls(ClsList, Tags, Win64P, Acc) ->
    case ((ClsList =:= nil orelse ClsList =:= []) orelse (Tags =:= nil orelse Tags =:= [])) of
        true -> Acc;
        false ->
            E = al_car(ClsList),
            Tg = al_car(Tags),
            Regs = case al_truthy(Win64P) of
                true -> [1, 2, 8, 9];
                false -> [7, 6, 2, 1, 8, 9]
            end,
            xa_be_x64_leaf_fix_regs_cls(
                al_cdr(ClsList),
                al_cdr(Tags),
                Win64P,
                case ((al_nth(1, E) =:= "gpr") andalso
                    al_truthy(member(Tg, ["tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"]))) of
                    true -> al_cons(al_nth(al_nth(2, E), Regs), Acc);
                    false -> Acc
                end
            )
    end.

%% Count `tagged-61-signed` parameters in `tags` (for 2^60 bias amortization).
xa_be_leaf_cnt_tag61(Tags, N) ->
    case (Tags =:= nil orelse Tags =:= []) of
        true -> N;
        false -> case (al_car(Tags) =:= "tagged-61-signed") of
            true -> xa_be_leaf_cnt_tag61(al_cdr(Tags), al_wrap((N + 1)));
            false -> xa_be_leaf_cnt_tag61(al_cdr(Tags), N)
        end
    end.

%% Classifier-driven x86-64 `c-sym` entry checks (register GPRs and read-only `[rsp + 8 + slot]` stack args) onto
%% reversed `acc`, branching `jne l-slow` immediately on failure while preserving `r11`, `rsp`, and all arg regs.
xa_be_x64_leaf_chk_cls(ClsList, Tags, Win64P, LSlow, Acc) ->
    UseBias = (xa_be_leaf_cnt_tag61(Tags, 0) >= 2),
    A0 = case al_truthy(UseBias) of
        true -> al_cons([4, 10, 1152921504606846976], Acc);
        false -> Acc
    end,
    xa_be_x64_leaf_chk_cls_loop(ClsList, Tags, Win64P, LSlow, UseBias, A0).

xa_be_x64_leaf_chk_cls_loop(ClsList, Tags, Win64P, LSlow, UseBias, Acc) ->
    case ((ClsList =:= nil orelse ClsList =:= []) orelse (Tags =:= nil orelse Tags =:= [])) of
        true -> Acc;
        false ->
            E = al_car(ClsList),
            Cls = al_nth(1, E),
            Slot = al_nth(2, E),
            Tg = al_car(Tags),
            Regs = case al_truthy(Win64P) of
                true -> [1, 2, 8, 9];
                false -> [7, 6, 2, 1, 8, 9]
            end,
            A1 = case (Cls =:= "gpr") of
                true -> Reg = al_nth(Slot, Regs),
                case (al_truthy(UseBias) andalso (Tg =:= "tagged-61-signed")) of
                    true -> _Th1 = Acc,
                    _Th2 = al_cons([148, 0, Reg, 10, 0, 0], _Th1),
                    _Th3 = al_cons([35, 0, 61], _Th2),
                    al_cons([5, "ne", LSlow], _Th3);
                    false -> case (Tg =:= "tagged-61-signed") of
                        true -> _Th1_1 = Acc,
                        _Th2_1 = al_cons([1, 0, Reg], _Th1_1),
                        _Th3_1 = al_cons([34, 0, 3], _Th2_1),
                        _Th4 = al_cons([36, 0, 3], _Th3_1),
                        _Th5 = al_cons([27, 0, Reg], _Th4),
                        al_cons([5, "ne", LSlow], _Th5);
                        false -> case ((Tg =:= "tagged-60-unsigned") orelse (Tg =:= "tagged-56-ptr") orelse (Tg =:= "raw-ptr56")) of
                            true -> _Th1_2 = Acc,
                            _Th2_2 = al_cons([1, 0, Reg], _Th1_2),
                            _Th3_2 = al_cons([
    35,
    0,
    case (Tg =:= "tagged-60-unsigned") of
        true -> 60;
        false -> 56
    end
], _Th2_2),
                            al_cons([5, "ne", LSlow], _Th3_2);
                            false -> Acc
                        end
                    end
                end;
                false -> case (Cls =:= "stack") of
                    true -> Disp = al_wrap((8 + Slot)),
                    case (al_truthy(UseBias) andalso (Tg =:= "tagged-61-signed")) of
                        true -> _Th1_3 = Acc,
                        _Th2_3 = al_cons([2, 0, 4, Disp], _Th1_3),
                        _Th3_3 = al_cons([148, 0, 0, 10, 0, 0], _Th2_3),
                        _Th4_1 = al_cons([35, 0, 61], _Th3_3),
                        al_cons([5, "ne", LSlow], _Th4_1);
                        false -> case (Tg =:= "tagged-61-signed") of
                            true -> _Th1_4 = Acc,
                            _Th2_4 = al_cons([2, 0, 4, Disp], _Th1_4),
                            _Th3_4 = al_cons([1, 10, 0], _Th2_4),
                            _Th4_2 = al_cons([34, 10, 3], _Th3_4),
                            _Th5_1 = al_cons([36, 10, 3], _Th4_2),
                            _Th6 = al_cons([27, 10, 0], _Th5_1),
                            al_cons([5, "ne", LSlow], _Th6);
                            false -> case ((Tg =:= "tagged-60-unsigned") orelse (Tg =:= "tagged-56-ptr") orelse (Tg =:= "raw-ptr56")) of
                                true -> _Th1_5 = Acc,
                                _Th2_5 = al_cons([2, 0, 4, Disp], _Th1_5),
                                _Th3_5 = al_cons([
    35,
    0,
    case (Tg =:= "tagged-60-unsigned") of
        true -> 60;
        false -> 56
    end
], _Th2_5),
                                al_cons([5, "ne", LSlow], _Th3_5);
                                false -> Acc
                            end
                        end
                    end;
                    false -> Acc
                end
            end,
            xa_be_x64_leaf_chk_cls_loop(al_cdr(ClsList), al_cdr(Tags), Win64P, LSlow, UseBias, A1)
    end.

%% Classifier-driven in-place register tagging for x86-64 `"leaf-c-abi"` (tags `"gpr"` regs in place; `"fpr"` and
%% `"stack"` entries are untouched).
xa_be_x64_leaf_tag_cls(ClsList, Tags, Win64P, Acc) ->
    case ((ClsList =:= nil orelse ClsList =:= []) orelse (Tags =:= nil orelse Tags =:= [])) of
        true -> Acc;
        false ->
            E = al_car(ClsList),
            Tg = al_car(Tags),
            Regs = case al_truthy(Win64P) of
                true -> [1, 2, 8, 9];
                false -> [7, 6, 2, 1, 8, 9]
            end,
            A1 = case (not (al_nth(1, E) =:= "gpr")) of
                true -> Acc;
                false ->
                    Reg = al_nth(al_nth(2, E), Regs),
                    case ((Tg =:= "tagged-61-signed") orelse
                        (Tg =:= "tagged-60-unsigned") orelse
                        (Tg =:= "tagged-56-ptr")) of
                        true -> al_cons([34, Reg, 3], Acc);
                        false -> case ((Tg =:= "raw-u64-mod") orelse (Tg =:= "raw-ptr56")) of
                            true -> Acc;
                            false -> case (Tg =:= "raw-bool") of
                                true -> _Th1 = Acc,
                                _Th2 = al_cons([141, Reg], _Th1),
                                _Th3 = al_cons([28, Reg, Reg], _Th2),
                                _Th4 = al_cons([140, "ne", Reg], _Th3),
                                al_cons([141, Reg], _Th4);
                                false -> case (Tg =:= "raw-i32") of
                                    true -> [[34, Reg, 3] | al_cons([145, 32, Reg, Reg], Acc)];
                                    false -> case (Tg =:= "raw-u32") of
                                        true -> [[34, Reg, 3] | al_cons([56, Reg, Reg], Acc)];
                                        false -> Acc
                                    end
                                end
                            end
                        end
                    end
            end,
            xa_be_x64_leaf_tag_cls(al_cdr(ClsList), al_cdr(Tags), Win64P, A1)
    end.

%% Framed-leaf RA target: the volatile set first, then the allowed callee-saved GPRs as allocatable scratch (the leaf
%% template saves exactly the ones the body uses), rbp/rsp pinned; Win64 keeps xmm0..5 only.
xa_be_x64_leaf_ra_tgt_cs(Win64P) ->
    case al_truthy(Win64P) of
        true ->
            xa_air_ra_mk_target(
                "x86-64",
                nil,
                nil,
                ["rax", "rcx", "rdx", "r8", "r9", "r10", "rbx", "rsi", "rdi", "r12", "r13", "r14", "r15"],
                ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"],
                nil,
                ["rbp", "rsp"],
                ["r11"],
                8,
                ["rcx", "rdx", "r8", "r9"],
                ["rax", "rdx", "rcx", "r8"]
            );
        false ->
            xa_air_ra_mk_target(
                "x86-64",
                nil,
                nil,
                ["rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "rbx", "r12", "r13", "r14", "r15"],
                [
                    "xmm0",
                    "xmm1",
                    "xmm2",
                    "xmm3",
                    "xmm4",
                    "xmm5",
                    "xmm6",
                    "xmm7",
                    "xmm8",
                    "xmm9",
                    "xmm10",
                    "xmm11",
                    "xmm12",
                    "xmm13",
                    "xmm14"
                ],
                nil,
                ["rbp", "rsp"],
                ["r11", "xmm15"],
                8,
                ["rdi", "rsi", "rdx", "rcx", "r8", "r9"],
                ["rax", "rdx", "rcx", "r8"]
            )
    end.

%% Compile lfn under the explicit clone context of c-sym with optional `"leaf-c-abi"` plan: returns `(cons ir homes)`
%% or nil (any compile error or `.rodata` cmod data declines).
xa_be_x64_leaf_u_compile_plan(Lfn, Flbl, CSym, RaTgt, Td, Plan) ->
    Fm = al_put(#{}, xa_air_fn_name(Lfn), [Flbl, ""]),
    Cr = xa_be_x64_compile_fn_ra_sv_td_nhr(
        xa_be_leaf_nojt_fn(Lfn, nil),
        Fm,
        xa_be_leaf_ctx_data_map(CSym, Plan),
        xa_cmod_new(),
        nil,
        true,
        RaTgt,
        #{},
        Td,
        nil,
        nil
    ),
    case (al_truthy(xa_air_err_p(Cr)) orelse (not al_null(xa_cmod_xcmdata(al_nth(1, al_cdr(Cr)))))) of
        true -> nil;
        false ->
            Meta = al_nth(2, al_cdr(Cr)),
            Homes = case ((is_list(Meta) andalso Meta =/= []) andalso (xa_list_len(Meta) > 5)) of
                true -> al_nth(5, Meta);
                false -> nil
            end,
            al_cons(al_nth(0, al_cdr(Cr)), Homes)
    end.

%% True when some AIR instruction of f has an opcode in ops.
xa_be_leaf_fn_has_op_p(F, Ops) ->
    xa_be_leaf_has_op_blks(xa_air_fn_blocks(F), 0, Ops).

xa_be_leaf_has_op_blks(Bs, I, Ops) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_has_op_insts(xa_air_blk_insts(xa_air_v_blk_at(Bs, I)), 0, Ops)) of
            true -> true;
            false -> xa_be_leaf_has_op_blks(Bs, al_wrap((I + 1)), Ops)
        end
    end.

xa_be_leaf_has_op_insts(Xs, I, Ops) ->
    case (I >= xa_air_v_ninsts(Xs)) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_leaf_in_p(al_str(xa_air_inst_op(xa_air_v_inst_at(Xs, I))), Ops)) of
            true -> true;
            false -> xa_be_leaf_has_op_insts(Xs, al_wrap((I + 1)), Ops)
        end
    end.

%% Foreign-memory admission for the MIR allowlist (Section 3.3): the clone performs `l.load*`/`l.store*`/`l.memcpy`
%% only through `l.i64.to.ptr` under the `ffi` capability, and some C parameter carries an address-capable
%% representation tag (`tagged-56-ptr`, `raw-ptr56`, `tagged-61-signed`, `tagged-60-unsigned`, `raw-u64-mod`). Otherwise every
%% memory instruction in the clone MIR fails closed.
xa_be_leaf_mem_ok_p(Lfn, Tags) ->
    case al_truthy(xa_be_leaf_fn_has_op_p(Lfn, ["l.i64.to.ptr"])) of
        true ->
            case al_truthy(xa_air_cap_allowed_p(xa_air_cap_bit("ffi"), xa_air_fn_caps(Lfn))) of
                true ->
                    xa_be_leaf_addr_tag_p(Tags);
                false -> nil
            end;
        false -> nil
    end.

xa_be_leaf_addr_tag_p(Tags) ->
    case (Tags =:= nil orelse Tags =:= []) of
        true -> nil;
        false -> case al_truthy(member(
            al_car(Tags),
            ["tagged-56-ptr", "raw-ptr56", "tagged-61-signed", "tagged-60-unsigned", "raw-u64-mod"]
        )) of
            true -> true;
            false -> xa_be_leaf_addr_tag_p(al_cdr(Tags))
        end
    end.

%% Clone the compiled body and run the independent MIR checks: division reaching-definition / reaching-flag proof FIRST
%% (matching each division by its identity tag to the validator's per-division witness record in wits, proving zero
%% `#DE` on every path), then prefix classification for Tier 2 (verified non-trapping divisions are replayable in PRE).
%% Returns `#(body tier cs spill h stk-desc div-ok)` with every division identity tag stripped for encoding, or nil.
xa_be_x64_leaf_u_clone_checked_ex(IrH, Flbl, CSym, Fixr, Win64P, CsP, MemP, SpillP, Wits) ->
    Ir = case (is_list(IrH) andalso IrH =/= []) of
        true -> al_car(IrH);
        false -> nil
    end,
    Homes = case (is_list(IrH) andalso IrH =/= []) of
        true -> al_cdr(IrH);
        false -> nil
    end,
    R = case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> xa_be_x64_leaf_clone_u_ex(Ir, Flbl, CSym, Fixr, Win64P, CsP, MemP, SpillP, Homes)
    end,
    DivOk = case (not (R =:= nil orelse R =:= [])) of
        true ->
            xa_be_x64_leaf_div_ok_p(al_at(R, 0), Wits, Fixr);
        false -> nil
    end,
    case (al_truthy(DivOk) andalso
        ((is_list(Homes) andalso Homes =/= []) orelse
            (al_at(R, 1) =:= 1) orelse
            al_truthy(xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec(al_at(R, 0)),
                "x86-64",
                xa_be_leaf_bail_lbl(CSym),
                nil,
                -4096,
                0,
                nil,
                true
            )))) of
        true ->
            al_vec([
                xa_be_leaf_strip_div_tags(al_at(R, 0), nil),
                al_at(R, 1),
                al_at(R, 2),
                al_at(R, 3),
                al_at(R, 4),
                Homes,
                true
            ]);
        false -> nil
    end.

%% Unified x86-64 leaf of export d (target label flbl) for target td: `#(leaf-clone fast desc tier tags cls-list)`
%% where fast is the complete `xa_lf_fast_<c-sym>` instruction list, or nil to keep the general trampoline.
%% Wave 4A-3 stack-arg signatures compile strictly framed under `"leaf-c-abi"` (volatile target first, then cs).
%% Win64 Tier 2 is opt-in through `--win64-leaf-tier2` (Section 7.7, qualified live on Windows 11 build 22631); without
%% it a Win64 Tier-2 outcome declines. Its `N <= 1024 B` cap (swept live up to 1016 B) is enforced by
%% `xa-be-leaf-desc-ok-p`. A backend decline of a clone with untagging steps is retried without them; a Win64-default
%% Tier-2 refusal is retried only for an R9g-carrying untag script, as a backstop to the AIR-level strictly-better-tier
%% fallback in `xa-be-leaf-ub-finish-pick`.
xa_be_x64_leaf_u_try(D, Flbl, Idx, Td) ->
    R = xa_be_x64_leaf_u_try_opt(D, Flbl, Idx, Td, true),
    case (al_car(R) =:= 't2-refused') of
        true -> case (al_cdr(R) =:= r9g) of
            true -> xa_be_x64_leaf_u_try_plain(al_car(xa_be_x64_leaf_u_try_opt(D, Flbl, Idx, Td, nil)));
            false -> nil
        end;
        false -> case (al_null(al_car(R)) andalso al_truthy(al_cdr(R))) of
            true -> xa_be_x64_leaf_u_try_plain(al_car(xa_be_x64_leaf_u_try_opt(D, Flbl, Idx, Td, nil)));
            false -> al_car(R)
        end
    end.

%% A no-untag attempt's clone, with the Win64 Tier-2 refusal marker mapped to nil.
xa_be_x64_leaf_u_try_plain(C) ->
    case (C =:= 't2-refused') of
        true -> nil;
        false -> C
    end.

%% One driver attempt with the untagging passes enabled only when untag-p: `(clone . retry)`, clone nil on a backend
%% decline or 't2-refused when only the Win64 Tier-2 opt-in refused it, retry from
%% `xa-be-leaf-unbox-air-wits-mod-data-opt`. Declines of an untagged clone are retried without the untagging passes;
%% a Win64 Tier-2 refusal only when untagging also added an R9g bailout (otherwise the clone without it is Tier 2 too).
xa_be_x64_leaf_u_try_opt(D, Flbl, Idx, Td, UntagP) ->
    Params = xa_ffi_exp_params(D),
    RetTy = al_str(xa_ffi_exp_ret(D)),
    CSym = xa_ffi_exp_c_sym(D),
    Td0 = case (Td =:= nil orelse Td =:= []) of
        true -> xa_tgt_lookup("x86-64-linux");
        false -> Td
    end,
    Win64P = xa_tgt_win64_abi_p(Td0),
    Hit = case (Idx =:= nil orelse Idx =:= []) of
        true -> nil;
        false -> maps:get(Flbl, Idx, nil)
    end,
    Ok = case (is_list(Hit) andalso Hit =/= []) of
        true ->
            case al_truthy(xa_be_x64_leaf_u_sig_p(Params, RetTy, Win64P)) of
                true ->
                    (string:lowercase(al_str(xa_air_fn_name(al_car(Hit)))) =:= string:lowercase(al_str(xa_ffi_exp_alien_fn(D))));
                false -> nil
            end;
        false -> nil
    end,
    ClsList = case al_truthy(Ok) of
        true -> xa_ffi_classify_args(Params, Td0, 0);
        false -> nil
    end,
    HasStkP = case al_truthy(Ok) of true -> xa_be_leaf_cls_has_stack_p(ClsList); false -> nil end,
    U = case (al_truthy(Ok) andalso ((not al_truthy(HasStkP)) orelse (xa_list_len(Params) =< 16))) of
        true ->
            xa_be_leaf_unbox_air_wits_mod_data_opt(
                al_car(Hit),
                case al_truthy(xa_be_leaf_fn_has_calls_p(al_car(Hit))) of
                    true -> xa_be_leaf_idx_fn_map(Idx);
                    false -> nil
                end,
                Params,
                RetTy,
                xa_be_leaf_idx_mod_data(Idx),
                UntagP
            );
        false -> nil
    end,
    al_cons(case (U =:= nil orelse U =:= []) of
    true -> nil;
    false ->
        Lfn = al_nth(0, U),
        Tags = al_nth(1, U),
        Wits = al_nth(2, U),
        Plan = case al_truthy(HasStkP) of
            true -> al_vec(['leaf-c-abi', ClsList, Tags, Td0]);
            false -> nil
        end,
        Eps = xa_be_leaf_entry_params(Params, Tags),
        Fixr = case al_truthy(HasStkP) of
            true -> xa_be_x64_leaf_fix_regs_cls(ClsList, Tags, Win64P, nil);
            false ->
                xa_be_x64_leaf_fix_regs_tags(
                    Eps,
                    case al_truthy(Win64P) of
                        true -> [1, 2, 8, 9];
                        false -> [7, 6, 2, 1, 8, 9]
                    end,
                    0,
                    nil
                )
        end,
        MemP = xa_be_leaf_mem_ok_p(Lfn, Tags),
        Vtgt = case al_truthy(Win64P) of
            true -> xa_be_x64_leaf_ra_tgt_win64();
            false -> xa_be_x64_leaf_ra_tgt_sysv()
        end,
        R0 = xa_be_x64_leaf_u_clone_checked_ex(
            xa_be_x64_leaf_u_compile_plan(Lfn, Flbl, CSym, Vtgt, Td, Plan),
            Flbl,
            CSym,
            Fixr,
            Win64P,
            nil,
            MemP,
            nil,
            Wits
        ),
        R1 = case (R0 =:= nil orelse R0 =:= []) of
            true ->
                xa_be_x64_leaf_u_clone_checked_ex(
                    xa_be_x64_leaf_u_compile_plan(Lfn, Flbl, CSym, xa_be_x64_leaf_ra_tgt_cs(Win64P), Td, Plan),
                    Flbl,
                    CSym,
                    Fixr,
                    Win64P,
                    true,
                    MemP,
                    true,
                    Wits
                );
            false -> R0
        end,
        R2 = case (R1 =:= nil orelse R1 =:= []) of
            true ->
                xa_be_x64_leaf_u_clone_checked_ex(
                    xa_be_x64_leaf_u_compile_plan(Lfn, Flbl, CSym, Vtgt, Td, Plan),
                    Flbl,
                    CSym,
                    Fixr,
                    Win64P,
                    nil,
                    MemP,
                    true,
                    Wits
                );
            false -> R1
        end,
        case (R2 =:= nil orelse R2 =:= []) of
            true -> nil;
            false -> case (al_truthy(Win64P) andalso
                (al_at(R2, 1) =:= 2) andalso
                (not al_truthy(xa_be_leaf_win64_t2_p(Td0)))) of
                true -> 't2-refused';
                false -> xa_be_x64_leaf_u_assemble(
                    CSym,
                    Params,
                    R2,
                    Td0,
                    Tags,
                    case al_truthy(HasStkP) of
                        true -> ClsList;
                        false -> nil
                    end
                )
            end
        end
end, case (is_list(U) andalso U =/= []) of true -> al_nth(3, U); false -> nil end).

%% Win64 Tier-2 bailout leaves are opt-in (Section 7.7): true when the target descriptor's implementation chain carries
%% `"win64-leaf-tier2"`, which the object CLI adds for `--win64-leaf-tier2` (`xa-tgt-with-win64-leaf-tier2`).
xa_be_leaf_win64_t2_p(Td) ->
    case (is_list(Td) andalso Td =/= []) of
        true ->
            xa_tgt_impl_has_p(al_nth(7, Td), "win64-leaf-tier2");
        false -> nil
    end.

%% Build the descriptor and the `xa_lf_fast_<c-sym>` body from a checked clone result r, verify the caller-stack
%% prefix exception on the final remapped stream (Section 3.5) and the final-stream structural check;
%% returns `#(leaf-clone fast desc tier tags cls-list)` or nil.
xa_be_x64_leaf_u_assemble(CSym, Params, R, Td, Tags, StkCls) ->
    Win64P = case (not (Td =:= nil orelse Td =:= [])) of true -> xa_tgt_win64_abi_p(Td); false -> nil end,
    Abi = case al_truthy(Win64P) of
        true -> "win64";
        false -> "sysv"
    end,
    Tier = al_at(R, 1),
    RawP = (Tier =:= 2),
    HasStkP = (not (StkCls =:= nil orelse StkCls =:= [])),
    Eps = xa_be_leaf_entry_params(Params, Tags),
    Args = case al_truthy(HasStkP) of
        true -> xa_be_x64_leaf_arg_regs_cls(StkCls, Win64P, nil);
        false -> xa_be_x64_leaf_arg_regs(Params, Win64P, 0, 0, 0, nil)
    end,
    Desc = xa_be_x64_leaf_mk_desc_ex(Abi, al_at(R, 2), RawP, Args, al_at(R, 3), HasStkP),
    K = xa_list_len(al_at(R, 2)),
    Ns = xa_list_len(xa_be_leaf_desc_saves(Desc)),
    Delta = al_wrap((al_at(R, 4) - al_wrap((8 * al_wrap((K + Ns)))))),
    Body0 = al_at(R, 0),
    Body1 = case (al_at(R, 3) > 0) of
        true -> xa_be_x64_leaf_remap_spills(Body0, Delta, nil);
        false -> Body0
    end,
    StkDesc = case al_truthy(HasStkP) of
        true ->
            xa_be_leaf_remap_stk_desc_body_ex(
                al_at(R, 5),
                Delta,
                Body0,
                "x86-64",
                11,
                case al_truthy(RawP) of
                    true -> xa_be_leaf_bail_lbl(CSym);
                    false -> nil
                end
            );
        false -> nil
    end,
    Flo = al_wrap((0 - al_wrap((al_wrap((8 * K)) + xa_be_leaf_desc_n(Desc))))),
    Fhi = al_wrap((0 - al_wrap((8 * al_wrap((K + Ns)))))),
    DivOk = case (al_len(R) > 6) of true -> al_at(R, 6); false -> nil end,
    StkOk = case (not al_truthy(HasStkP)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_be_leaf_desc_framed_p(Desc)) of
                true ->
                    case al_truthy(xa_be_leaf_stk_desc_matches_cls_p(StkDesc, StkCls, Tags)) of
                        true ->
                            xa_be_leaf_prefix_ok_ex2_p(
                                xa_air_list_to_vec(Body1),
                                "x86-64",
                                case al_truthy(RawP) of
                                    true -> xa_be_leaf_bail_lbl(CSym);
                                    false -> nil
                                end,
                                StkDesc,
                                Flo,
                                Fhi,
                                Win64P,
                                DivOk
                            );
                        false -> nil
                    end;
                false -> nil
            end
    end,
    Pack = case (not al_truthy(RawP)) of
        true -> nil;
        false -> case al_truthy(HasStkP) of
            true -> lists:reverse(xa_be_x64_leaf_tag_cls(StkCls, Tags, Win64P, nil));
            false -> lists:reverse(xa_be_x64_leaf_tag_args_td(Eps, 0, 0, 0, Win64P, nil))
        end
    end,
    Fast = xa_be_x64_leaf_fast_body(CSym, Body1, Desc, Tier, Pack),
    case (al_truthy(StkOk) andalso
        al_truthy(xa_be_leaf_desc_ok_p(Desc, Tier)) andalso
        al_truthy(xa_be_x64_leaf_final_ok_p(Fast, Desc, Tier, CSym))) of
        true -> al_vec(['leaf-clone', Fast, Desc, Tier, Tags, StkCls]);
        false -> nil
    end.

%% Final-stream structural check of `xa_lf_fast_<c-sym>` (Section 3.6): the exact prologue for a framed body, every
%% `ret` and the bailout `jmp xa_lf_slow_<c-sym>` IMMEDIATELY preceded by the exact epilogue (zero instructions in
%% between), the bailout label defined exactly once iff Tier 2 and named only by in-clone branches, no stack probe
%% (op 182), no branch to an undefined label, and nothing but the frame code touching rsp/rbp (the allowlist already
%% excluded both from the clone body).
xa_be_x64_leaf_final_ok_p(Fast, D, Tier, CSym) ->
    Code = xa_air_list_to_vec(Fast),
    Lbls = xa_be_leaf_mir_labels(Code, 0, 0, #{}),
    Bail = xa_be_leaf_bail_lbl(CSym),
    Slow = xa_be_leaf_slow_lbl(CSym),
    Pro = case al_truthy(xa_be_leaf_desc_framed_p(D)) of
        true -> xa_be_x64_leaf_prologue(D);
        false -> nil
    end,
    EpiN = al_wrap((xa_list_len(xa_be_leaf_desc_cs(D)) + case (xa_be_leaf_desc_n(D) > 0) of
    true -> 2;
    false -> 1
end)),
    case (al_at(Code, 0) =:= [0, xa_be_leaf_fast_lbl(CSym)]) of
        true ->
            case al_truthy(xa_be_leaf_mir_cap_ok_p(Fast, 0)) of
                true ->
                    case al_truthy(xa_be_leaf_prefix_eq_p(Code, 1, Pro)) of
                        true ->
                            case al_truthy(case (Tier =:= 2) of
                                true -> maps:is_key(Bail, Lbls);
                                false -> (not maps:is_key(Bail, Lbls))
                            end) of
                                true ->
                                    xa_be_x64_leaf_final_scan(Code, 0, Lbls, D, EpiN, Bail, Slow);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Section 6.3 per-export MIR cap (Sol R1 C4): the complete `xa_lf_fast_<c-sym>` body AFTER frame expansion (prologue,
%% Tier-2 raw saves and packing, clone, epilogues, bailout stub) holds at most 2048 MIR instructions, labels excluded
%% (alignment padding counts). Separate from the 2048-byte RA spill bound.
xa_be_leaf_mir_max() ->
    2048.

xa_be_leaf_mir_cap_ok_p(Fast, N) ->
    case (N > xa_be_leaf_mir_max()) of
        true -> nil;
        false -> case (Fast =:= nil orelse Fast =:= []) of
            true -> true;
            false -> case (al_pairp(al_car(Fast)) andalso
                ((al_car(al_car(Fast)) =:= 0) orelse (al_car(al_car(Fast)) =:= lbl))) of
                true -> xa_be_leaf_mir_cap_ok_p(al_cdr(Fast), N);
                false -> xa_be_leaf_mir_cap_ok_p(al_cdr(Fast), al_wrap((N + 1)))
            end
        end
    end.

%% True when the instructions of code from index i begin with the list xs.
xa_be_leaf_prefix_eq_p(Code, I, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (I >= al_len(Code)) of
            true -> nil;
            false -> case (al_at(Code, I) =:= al_car(Xs)) of
                true -> xa_be_leaf_prefix_eq_p(Code, al_wrap((I + 1)), al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Walk the fast body: branches resolve to defined labels (or the slow symbol from the stub), no op 182, and each
%% `ret` / `jmp slow` of a framed body sits right after the exact epilogue of length epi-n.
xa_be_x64_leaf_final_scan(Code, I, Lbls, D, EpiN, Bail, Slow) ->
    case (I >= al_len(Code)) of
        true -> true;
        false ->
            Ins = al_at(Code, I),
            Op = al_car(Ins),
            L = xa_be_leaf_mir_br_lbl(Ins, "x86-64"),
            case (not (Op =:= 182)) of
                true ->
                    case ((L =:= nil orelse L =:= []) orelse
                        maps:is_key(L, Lbls) orelse
                        ((L =:= Slow) andalso (Op =:= 7))) of
                        true ->
                            case al_truthy(case (al_truthy(xa_be_leaf_desc_framed_p(D)) andalso
                                ((Op =:= 21) orelse ((Op =:= 7) andalso (L =:= Slow)))) of
                                true ->
                                    case (I >= EpiN) of
                                        true ->
                                            case al_truthy(xa_be_leaf_prefix_eq_p(Code, al_wrap((I - EpiN)), xa_be_x64_leaf_epilogue(D, Ins))) of
                                                true ->
                                                    xa_be_x64_leaf_epi_indep_p(
                                                        Code,
                                                        al_wrap((I - 1)),
                                                        xa_be_x64_leaf_code_pushes(Code, 3, nil),
                                                        xa_be_x64_leaf_code_alloc(Code)
                                                    );
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> (not ((Op =:= 7) andalso (L =:= Slow)))
                            end) of
                                true ->
                                    xa_be_x64_leaf_final_scan(Code, al_wrap((I + 1)), Lbls, D, EpiN, Bail, Slow);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Assemble the three-symbol x86-64 leaf of export c-sym (Section 3.6): `c-sym` (frameless guard: the RIP-relative
%% `rt_lib_init_state` load first, then each per-tag entry check ending in its own flag-setting op and `jne
%% xa_lf_slow_<c-sym>`, so an argument that fails its entry check leaves after that check alone (the Section 6.3
%% forced-slow no-regression rule), then `init_state ^ 1`, `rt_lib_err_active`, and the `rt_lib_init_errbuf` byte OR-ed
%% into r11 with the final `jne`; the checks use r11/r10/rax/r9 (r9 only on SysV) and never touch an argument register;
%% Tier 1 then packs the arguments), `xa_lf_fast_<c-sym>` (the clone record's fast body), and `xa_lf_slow_<c-sym>` (the
%% general trampoline), contiguous and in that order.
xa_be_x64_leaf_emit_tramp3(CSym, AlienFn, Params, RetTy, OnErr, Cl, Td, Tags) ->
    Eps = xa_be_leaf_entry_params(Params, Tags),
    Win64P = case (not (Td =:= nil orelse Td =:= [])) of true -> xa_tgt_win64_abi_p(Td); false -> nil end,
    TcR15P = case (not (Td =:= nil orelse Td =:= [])) of true -> xa_tgt_tc_r15_p(Td); false -> nil end,
    LSlow = xa_be_leaf_slow_lbl(CSym),
    RawP = xa_be_leaf_desc_raw_p(al_at(Cl, 2)),
    StkCls = case (al_len(Cl) > 5) of
        true -> al_at(Cl, 5);
        false -> nil
    end,
    Slow0 = case al_truthy(Win64P) of
        true -> xa_be_x64_emit_export_c_tramp_win64_err(CSym, AlienFn, Params, RetTy, OnErr);
        false -> xa_be_x64_emit_export_c_tramp_sysv_v2_err(CSym, AlienFn, Params, RetTy, TcR15P, OnErr)
    end,
    G0 = begin
        _Th1 = [[0, CSym], [51]],
        al_cons([16, 11, "rt_lib_init_state"], _Th1)
    end,
    Ga = case (not (StkCls =:= nil orelse StkCls =:= [])) of
        true -> xa_be_x64_leaf_chk_cls(StkCls, Tags, Win64P, LSlow, G0);
        false -> xa_append_fast(xa_be_x64_leaf_g_early(xa_be_x64_leaf_chk_args_td(Eps, Win64P, nil), LSlow, nil), G0)
    end,
    G1 = begin
        _Th1_1 = Ga,
        _Th2 = al_cons([33, 11, 1], _Th1_1),
        _Th3 = al_cons([16, 0, "rt_lib_err_active"], _Th2),
        _Th4 = al_cons([25, 11, 0], _Th3),
        _Th5 = al_cons([16, 10, "rt_lib_init_errbuf"], _Th4),
        _Th6 = al_cons([31, 10, 255], _Th5),
        _Th7 = al_cons([25, 11, 10], _Th6),
        al_cons([5, "ne", LSlow], _Th7)
    end,
    G2 = case al_truthy(RawP) of
        true -> G1;
        false -> case (not (StkCls =:= nil orelse StkCls =:= [])) of
            true -> xa_be_x64_leaf_tag_cls(StkCls, Tags, Win64P, G1);
            false -> xa_be_x64_leaf_tag_args_td(Eps, 0, 0, 0, Win64P, G1)
        end
    end,
    case (al_car(Slow0) =:= [0, CSym]) of
        true ->
            xa_rev_prepend(
                G2,
                al_cons([51], xa_append_fast(al_at(Cl, 1), [[51] | al_cons([0, LSlow], al_cdr(Slow0))]))
            );
        false -> error(("xa-be-x64-leaf-emit-tramp3: general trampoline must start at its C symbol: " ++ CSym))
    end.

%% The reversed entry-check stream rcode with every check's final `or r11, rax` / `or r11, r9` (each check's result is
%% zero iff its argument passes, and the op before it sets ZF from that result: `shr`, or the `xor` of the 61-bit
%% round trip) replaced by `jne slow`, in the same reversed order.
xa_be_x64_leaf_g_early(Rcode, Slow, Acc) ->
    case (Rcode =:= nil orelse Rcode =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(Rcode) =:= [25, 11, 0]) orelse (al_car(Rcode) =:= [25, 11, 9])) of
            true -> xa_be_x64_leaf_g_early(al_cdr(Rcode), Slow, al_cons([5, "ne", Slow], Acc));
            false -> xa_be_x64_leaf_g_early(al_cdr(Rcode), Slow, al_cons(al_car(Rcode), Acc))
        end
    end.

%% True when fn names a framed leaf fast body (`xa_lf_fast_*`).
xa_obj_x64_leaf_fast_p(Fn) ->
    case is_list(Fn) of
        true ->
            case (al_len(Fn) > 11) of true -> string_eq_at(Fn, 0, "xa_lf_fast_"); false -> nil end;
        false -> nil
    end.

%% True when the reversed unwind op list holds an 8-byte alloc (a `push imm`, op 20, in the prologue).
xa_obj_x64_unw_has_alloc_p(Ops) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Ops)) =:= alloc) of
            true -> true;
            false -> xa_obj_x64_unw_has_alloc_p(al_cdr(Ops))
        end
    end.

%% Close an rbp frame at its first non-push instruction ins (ending at prolog offset rel): for an `xa_lf_fast_*`
%% leaf whose prologue holds no `push imm` and whose first non-push is `sub rsp, N` (N > 0), the record is exactly
%% `PUSH_NONVOL rbp`, `PUSH_NONVOL <cs_1..k>`, `ALLOC N` with the prolog ending after `sub rsp, N`, a fixed
%% RSP-relative frame (FrameRegister = 0) and NO `SET_FPREG` (rsp never moves between prolog and epilogue); every other
%% frame (and a leaf with N = 0) keeps `xa-obj-x64-unw-fp-close`. Returns `(prolog-end . reversed-ops)`.
xa_obj_x64_leaf_unw_close(Fn, Ins, Ops, Pro, Rel, Nk) ->
    case (al_truthy(xa_obj_x64_leaf_fast_p(Fn)) andalso
        (al_car(Ins) =:= 12) andalso
        (al_nth(1, Ins) =:= 4) andalso
        is_number(al_nth(2, Ins)) andalso
        (al_nth(2, Ins) > 0) andalso
        ((al_nth(2, Ins) band 7) =:= 0) andalso
        (not al_truthy(xa_obj_x64_unw_has_alloc_p(Ops)))) of
        true -> [Rel | al_cons([alloc, Rel, al_nth(2, Ins)], Ops)];
        false -> al_cons(Pro, xa_obj_x64_unw_fp_close(Fn, Ops, Pro, Nk))
    end.

%% Pushes `(r ...)` of a framed fast body read back from its code (after `push rbp; mov rbp, rsp`, from index i).
xa_be_x64_leaf_code_pushes(Code, I, Acc) ->
    case ((I < al_len(Code)) andalso (al_car(al_at(Code, I)) =:= 18)) of
        true -> xa_be_x64_leaf_code_pushes(Code, al_wrap((I + 1)), al_cons(al_nth(1, al_at(Code, I)), Acc));
        false -> Acc
    end.

%% The `sub rsp, N` allocation of a framed fast body read back from its code (0 when absent).
xa_be_x64_leaf_code_alloc(Code) ->
    xa_be_x64_leaf_code_alloc_at(
        Code,
        al_wrap((3 + xa_list_len(xa_be_x64_leaf_code_pushes(Code, 3, nil))))
    ).

xa_be_x64_leaf_code_alloc_at(Code, I) ->
    Ins = case (I < al_len(Code)) of
        true -> al_at(Code, I);
        false -> nil
    end,
    case ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= 12) andalso (al_nth(1, Ins) =:= 4)) of
        true -> al_nth(2, Ins);
        false -> 0
    end.

%% Independent epilogue check ending at index p (the instruction right before `ret` / `jmp slow`): `pop rbp`, then the
%% pops of rpushes (the pushes in reverse push order, last pushed first, as read from the prologue), then
%% `add rsp, alloc` when the prologue allocated.
xa_be_x64_leaf_epi_indep_p(Code, P, Rpushes, Alloc) ->
    case (P >= 0) of
        true ->
            case (al_at(Code, P) =:= [19, 5]) of
                true ->
                    xa_be_x64_leaf_epi_pops_p(Code, al_wrap((P - 1)), lists:reverse(Rpushes), Alloc);
                false -> nil
            end;
        false -> nil
    end.

xa_be_x64_leaf_epi_pops_p(Code, P, Pushes, Alloc) ->
    case (Pushes =:= nil orelse Pushes =:= []) of
        true -> ((Alloc =:= 0) orelse ((P >= 0) andalso (al_at(Code, P) =:= [11, 4, Alloc])));
        false -> case ((P >= 0) andalso (al_at(Code, P) =:= [19, al_car(Pushes)])) of
            true -> xa_be_x64_leaf_epi_pops_p(Code, al_wrap((P - 1)), al_cdr(Pushes), Alloc);
            false -> nil
        end
    end.

%% Map boxed `!ffi` zero-copy crypto runtime label `rtn` (with exact arity `n`) to its `no-tc` kernel label, or nil.
xa_be_leaf_zc_rt_target(Rtn, N) ->
    case ((N =:= 4) andalso (Rtn =:= "rt_ffi_zc_sha256")) of
        true -> "rt_zc_sha256_raw";
        false -> case ((N =:= 6) andalso (Rtn =:= "rt_ffi_zc_hmac_sha256")) of
            true -> "rt_zc_hmac_sha256_raw";
            false -> case ((N =:= 12) andalso (Rtn =:= "rt_ffi_zc_aes128_gcm_seal")) of
                true -> "rt_zc_aes128_gcm_seal_ctx";
                false -> case ((N =:= 12) andalso (Rtn =:= "rt_ffi_zc_aes128_gcm_open")) of
                    true -> "rt_zc_aes128_gcm_open_ctx";
                    false -> case ((N =:= 12) andalso (Rtn =:= "rt_ffi_zc_aes256_gcm_seal")) of
                        true -> "rt_zc_aes256_gcm_seal_ctx";
                        false -> case ((N =:= 12) andalso (Rtn =:= "rt_ffi_zc_aes256_gcm_open")) of
                            true -> "rt_zc_aes256_gcm_open_ctx";
                            false -> case ((N =:= 12) andalso (Rtn =:= "rt_ffi_zc_chacha20_poly1305_seal")) of
                                true -> "rt_zc_chacha20_poly1305_seal_ctx";
                                false -> case ((N =:= 12) andalso (Rtn =:= "rt_ffi_zc_chacha20_poly1305_open")) of
                                    true -> "rt_zc_chacha20_poly1305_open_ctx";
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `params` is a non-empty list of alternating `(c-ptr, i64)` pairs.
% local
xa_be_leaf_zc_params_ok_p(Params) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> true;
        false -> case al_null(al_cdr(Params)) of
            true -> nil;
            false -> case ((xa_be_x64_param_fty(al_car(Params)) =:= "c-ptr") andalso
                (xa_be_x64_param_fty(al_car(al_cdr(Params))) =:= "i64")) of
                true -> xa_be_leaf_zc_params_ok_p(al_cdr(al_cdr(Params)));
                false -> nil
            end
        end
    end.

%% Build name -> block map for AIR-L function blocks `blks` from index `i` to `nb`.
% local
xa_be_leaf_zc_blk_map(Blks, I, Nb, Acc) ->
    case (I >= Nb) of
        true -> Acc;
        false ->
            B = xa_air_v_blk_at(Blks, I),
            xa_be_leaf_zc_blk_map(Blks, al_wrap((I + 1)), Nb, al_put(Acc, al_str(xa_air_blk_name(B)), B))
    end.

%% Extract SSA variable name from AIR operand `o` (resolved through `alias`), or nil.
% local
xa_be_leaf_zc_var(O, Alias) ->
    case ((is_list(O) andalso O =/= []) andalso (xa_air_v_op_tag(O) =:= var)) of
        true ->
            Nm = al_str(xa_air_v_op_arg1(O)),
            Hit = maps:get(Nm, Alias, nil),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Nm;
                false -> Hit
            end;
        false -> nil
    end.

%% Extract integer immediate from AIR operand `o`, or nil.
% local
xa_be_leaf_zc_immi(O) ->
    case ((is_list(O) andalso O =/= []) andalso
        (xa_air_v_op_tag(O) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(O))) of
        true -> xa_air_v_op_arg1(O);
        false -> nil
    end.

%% Extract symbol string from an `imm-sym` AIR operand, or nil.
% local
xa_be_leaf_zc_sym(O) ->
    case ((is_list(O) andalso O =/= []) andalso (xa_air_v_op_tag(O) =:= 'imm-sym')) of
        true -> al_str(xa_air_v_op_arg1(O));
        false -> nil
    end.

%% Extract target block name from a zero-arg `(blk-ref name nil)` terminator operand, or nil.
% local
xa_be_leaf_zc_bref(R) ->
    case ((is_list(R) andalso R =/= []) andalso (al_car(R) =:= 'blk-ref') andalso al_null(al_nth(2, R))) of
        true -> al_str(al_nth(1, R));
        false -> nil
    end.

%% Extract single destination variable name of AIR instruction `ins`, or nil.
% local
xa_be_leaf_zc_dst1(Ins) ->
    Ds = xa_air_inst_dsts(Ins),
    case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
        true -> al_str(xa_air_v_param_name(al_car(Ds)));
        false -> nil
    end.

%% True when `cargs` match entry parameter names `pnames` in exact order through `alias`.
% local
xa_be_leaf_zc_args_ok_p(Cargs, Pnames, Alias) ->
    case ((Cargs =:= nil orelse Cargs =:= []) andalso (Pnames =:= nil orelse Pnames =:= [])) of
        true -> true;
        false -> case ((Cargs =:= nil orelse Cargs =:= []) orelse (Pnames =:= nil orelse Pnames =:= [])) of
            true -> nil;
            false -> case (xa_be_leaf_zc_var(al_car(Cargs), Alias) =:= al_car(Pnames)) of
                true -> xa_be_leaf_zc_args_ok_p(al_cdr(Cargs), al_cdr(Pnames), Alias);
                false -> nil
            end
        end
    end.

%% Consume leading pure alias instructions (`h.refine`/`l.copy`) in `insts` from `i` to `n`; returns `(next-i . alias)`.
% local
xa_be_leaf_zc_skip_alias(Insts, I, N, Alias) ->
    case (I >= N) of
        true -> al_cons(I, Alias);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            D = xa_be_leaf_zc_dst1(Ins),
            Sv = case ((is_list(Args) andalso Args =/= []) andalso ((Op =:= "h.refine") orelse (Op =:= "l.copy"))) of
                true -> xa_be_leaf_zc_var(al_car(Args), Alias);
                false -> nil
            end,
            case ((not (D =:= nil orelse D =:= [])) andalso (not (Sv =:= nil orelse Sv =:= []))) of
                true -> xa_be_leaf_zc_skip_alias(Insts, al_wrap((I + 1)), N, al_put(Alias, D, Sv));
                false -> al_cons(I, Alias)
            end
    end.

%% True when `big-b` is the exact BigInt (`tag == 6`) companion block of an `int` guard diamond targeting `ok-nm`.
% local
xa_be_leaf_zc_int_big_ok_p(Bmap, BigNm, OkNm, TgNm) ->
    Bb = maps:get(BigNm, Bmap, nil),
    case ((Bb =:= nil orelse Bb =:= []) orelse (not al_null(xa_air_blk_params(Bb)))) of
        true -> nil;
        false ->
            Is = xa_air_blk_insts(Bb),
            Tm = xa_air_blk_term(Bb),
            Targs = xa_air_term_args(Tm),
            case (not ((xa_air_v_ninsts(Is) =:= 1) andalso
                (al_str(xa_air_term_op(Tm)) =:= "br") andalso
                (xa_list_len(Targs) =:= 3))) of
                true -> nil;
                false ->
                    I0 = xa_air_v_inst_at(Is, 0),
                    D0 = xa_be_leaf_zc_dst1(I0),
                    A0 = xa_air_inst_args(I0),
                    Tb = xa_be_leaf_zc_bref(al_nth(1, Targs)),
                    Fb = xa_be_leaf_zc_bref(al_nth(2, Targs)),
                    Trp = case (Fb =:= nil orelse Fb =:= []) of
                        true -> nil;
                        false -> maps:get(Fb, Bmap, nil)
                    end,
                    ((not (D0 =:= nil orelse D0 =:= [])) andalso
                        (al_str(xa_air_inst_op(I0)) =:= "l.eq") andalso
                        (xa_list_len(A0) =:= 2) andalso
                        (xa_be_leaf_zc_var(al_nth(0, A0), #{}) =:= TgNm) andalso
                        (xa_be_leaf_zc_immi(al_nth(1, A0)) =:= 6) andalso
                        (xa_be_leaf_zc_var(al_nth(0, Targs), #{}) =:= D0) andalso
                        (Tb =:= OkNm) andalso
                        (not (Trp =:= nil orelse Trp =:= [])) andalso
                        al_null(xa_air_blk_params(Trp)) andalso
                        (xa_air_v_ninsts(xa_air_blk_insts(Trp)) =:= 0) andalso
                        (al_str(xa_air_term_op(xa_air_blk_term(Trp))) =:= "trap"))
            end
    end.

%% Check whether block `blk` starting at instruction `i` is a sound `int` (`tag == 0 || tag == 6`) parameter guard
%% diamond on a member of `pset`; returns the next block name `ok-nm` or nil.
% local
xa_be_leaf_zc_int_guard_next(Bmap, Blk, I, N, Pset, Alias) ->
    Is = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    Targs = xa_air_term_args(Tm),
    case (not ((al_wrap((N - I)) =:= 3) andalso
        (al_str(xa_air_term_op(Tm)) =:= "br") andalso
        (xa_list_len(Targs) =:= 3))) of
        true -> nil;
        false ->
            I0 = xa_air_v_inst_at(Is, I),
            I1 = xa_air_v_inst_at(Is, al_wrap((I + 1))),
            I2 = xa_air_v_inst_at(Is, al_wrap((I + 2))),
            D0 = xa_be_leaf_zc_dst1(I0),
            D1 = xa_be_leaf_zc_dst1(I1),
            D2 = xa_be_leaf_zc_dst1(I2),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            A2 = xa_air_inst_args(I2),
            Pv = case ((al_str(xa_air_inst_op(I0)) =:= "l.val.bits") andalso (xa_list_len(A0) =:= 1)) of
                true -> xa_be_leaf_zc_var(al_nth(0, A0), Alias);
                false -> nil
            end,
            OkNm = xa_be_leaf_zc_bref(al_nth(1, Targs)),
            BigNm = xa_be_leaf_zc_bref(al_nth(2, Targs)),
            case ((not (Pv =:= nil orelse Pv =:= [])) andalso
                (not al_null(maps:get(Pv, Pset, nil))) andalso
                (not (D0 =:= nil orelse D0 =:= [])) andalso
                (not (D1 =:= nil orelse D1 =:= [])) andalso
                (not (D2 =:= nil orelse D2 =:= [])) andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.and") andalso
                (xa_list_len(A1) =:= 2) andalso
                (xa_be_leaf_zc_var(al_nth(0, A1), #{}) =:= D0) andalso
                (xa_be_leaf_zc_immi(al_nth(1, A1)) =:= 7) andalso
                (al_str(xa_air_inst_op(I2)) =:= "l.eq") andalso
                (xa_list_len(A2) =:= 2) andalso
                (xa_be_leaf_zc_var(al_nth(0, A2), #{}) =:= D1) andalso
                (xa_be_leaf_zc_immi(al_nth(1, A2)) =:= 0) andalso
                (xa_be_leaf_zc_var(al_nth(0, Targs), #{}) =:= D2) andalso
                (not (OkNm =:= nil orelse OkNm =:= [])) andalso
                (not (BigNm =:= nil orelse BigNm =:= [])) andalso
                al_truthy(xa_be_leaf_zc_int_big_ok_p(Bmap, BigNm, OkNm, D1))) of
                true -> OkNm;
                false -> nil
            end
    end.

%% Walk `lfn` blocks from `blk` verifying only sound `int` param guards + exact forwarding `call.rt`/`tailcall.rt`
%% to a `rt_ffi_zc_*` kernel; returns `(rt-zc-sym . nparams)` or nil.
% local
xa_be_leaf_zc_walk(Bmap, Blk, Pnames, Pset, Nparams, Alias, Fuel) ->
    case ((Blk =:= nil orelse Blk =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Is = xa_air_blk_insts(Blk),
            N = xa_air_v_ninsts(Is),
            Sk = xa_be_leaf_zc_skip_alias(Is, 0, N, Alias),
            I = al_car(Sk),
            Al1 = al_cdr(Sk),
            Tm = xa_air_blk_term(Blk),
            Top = al_str(xa_air_term_op(Tm)),
            Targs = xa_air_term_args(Tm),
            case ((I =:= N) andalso (Top =:= "jmp") andalso (xa_list_len(Targs) =:= 1)) of
                true -> Nx = xa_be_leaf_zc_bref(al_nth(0, Targs)),
                Nb = case (Nx =:= nil orelse Nx =:= []) of
                    true -> nil;
                    false -> maps:get(Nx, Bmap, nil)
                end,
                case ((not (Nb =:= nil orelse Nb =:= [])) andalso al_null(xa_air_blk_params(Nb))) of
                    true -> xa_be_leaf_zc_walk(Bmap, Nb, Pnames, Pset, Nparams, Al1, al_wrap((Fuel - 1)));
                    false -> nil
                end;
                false -> case ((I =:= N) andalso (Top =:= "tailcall.rt") andalso (is_list(Targs) andalso Targs =/= [])) of
                    true -> Tgt = xa_be_leaf_zc_rt_target(xa_be_leaf_zc_sym(al_car(Targs)), Nparams),
                    case ((not (Tgt =:= nil orelse Tgt =:= [])) andalso
                        al_truthy(xa_be_leaf_zc_args_ok_p(al_cdr(Targs), Pnames, Al1))) of
                        true -> al_cons(Tgt, Nparams);
                        false -> nil
                    end;
                    false -> case (I < N) of
                        true -> Ins = xa_air_v_inst_at(Is, I),
                        Iop = al_str(xa_air_inst_op(Ins)),
                        case (Iop =:= "call.rt") of
                            true ->
                                Ia = xa_air_inst_args(Ins),
                                Rd = xa_be_leaf_zc_dst1(Ins),
                                Tgt_1 = case (is_list(Ia) andalso Ia =/= []) of
                                    true -> xa_be_leaf_zc_rt_target(xa_be_leaf_zc_sym(al_car(Ia)), Nparams);
                                    false -> nil
                                end,
                                Sk2 = xa_be_leaf_zc_skip_alias(Is, al_wrap((I + 1)), N, Al1),
                                case ((not (Rd =:= nil orelse Rd =:= [])) andalso
                                    (not (Tgt_1 =:= nil orelse Tgt_1 =:= [])) andalso
                                    (al_car(Sk2) =:= N) andalso
                                    (Top =:= "ret") andalso
                                    (xa_list_len(Targs) =:= 1) andalso
                                    (xa_be_leaf_zc_var(al_nth(0, Targs), al_cdr(Sk2)) =:= Rd) andalso
                                    al_truthy(xa_be_leaf_zc_args_ok_p(al_cdr(Ia), Pnames, Al1))) of
                                    true -> al_cons(Tgt_1, Nparams);
                                    false -> nil
                                end;
                            false ->
                                Nx_1 = xa_be_leaf_zc_int_guard_next(Bmap, Blk, I, N, Pset, Al1),
                                Nb_1 = case (Nx_1 =:= nil orelse Nx_1 =:= []) of
                                    true -> nil;
                                    false -> maps:get(Nx_1, Bmap, nil)
                                end,
                                case ((not (Nb_1 =:= nil orelse Nb_1 =:= [])) andalso al_null(xa_air_blk_params(Nb_1))) of
                                    true -> xa_be_leaf_zc_walk(Bmap, Nb_1, Pnames, Pset, Nparams, Al1, al_wrap((Fuel - 1)));
                                    false -> nil
                                end
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Collect string names of AIR parameter list `ps` into a list and membership map `(pnames . pset)`.
% local
xa_be_leaf_zc_pnames(Ps, Nacc, Macc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Nacc), Macc);
        false ->
            Nm = al_str(xa_air_v_param_name(al_car(Ps))),
            xa_be_leaf_zc_pnames(al_cdr(Ps), al_cons(Nm, Nacc), al_put(Macc, Nm, true))
    end.

%% Match an `export-c` descriptor `d` whose AIR-L target `flbl` in `idx` is an exact zero-copy crypto forwarder
%% with alternating `(c-ptr, i64)` params returning `i64`; returns `(rt-zc-sym . nparams)` or nil.
xa_be_leaf_zc_crypto_match(D, Flbl, Idx) ->
    Hit = case (Idx =:= nil orelse Idx =:= []) of
        true -> nil;
        false -> maps:get(Flbl, Idx, nil)
    end,
    Params = xa_ffi_exp_params(D),
    Nparams = xa_list_len(Params),
    RetTy = al_str(xa_ffi_exp_ret(D)),
    case (not ((is_list(Hit) andalso Hit =/= []) andalso
        ((Nparams =:= 4) orelse (Nparams =:= 6) orelse (Nparams =:= 12)) andalso
        ((RetTy =:= "i64") orelse (RetTy =:= "int")) andalso
        al_truthy(xa_be_leaf_zc_params_ok_p(Params)) andalso
        (string:lowercase(al_str(xa_air_fn_name(al_car(Hit)))) =:= string:lowercase(al_str(xa_ffi_exp_alien_fn(D)))))) of
        true -> nil;
        false ->
            Lfn = al_car(Hit),
            Blks = xa_air_fn_blocks(Lfn),
            Nb = xa_air_v_nblks(Blks),
            Eblk = case (Nb > 0) of
                true -> xa_air_v_blk_at(Blks, 0);
                false -> nil
            end,
            Ep = case (Eblk =:= nil orelse Eblk =:= []) of
                true -> nil;
                false -> xa_air_blk_params(Eblk)
            end,
            Pm = xa_be_leaf_zc_pnames(Ep, nil, #{}),
            case (not (xa_list_len(al_car(Pm)) =:= Nparams)) of
                true -> nil;
                false ->
                    xa_be_leaf_zc_walk(
                        xa_be_leaf_zc_blk_map(Blks, 0, Nb, #{}),
                        Eblk,
                        al_car(Pm),
                        al_cdr(Pm),
                        Nparams,
                        #{},
                        64
                    )
            end
    end.

%% Build the SysV x86-64 `xa_lf_fast_<c-sym>` MIR body for a zero-copy crypto leaf (`rt-zc-sym`, `nparams` 4/6/12):
%% frameless 1-instruction tail jump for 4/6-arg hashes; canonical 96B framed stack-arg packer for 12-arg AEAD.
% local
xa_be_x64_leaf_zc_fast_body(CSym, RtZcSym, Nparams) ->
    case (Nparams =< 6) of
        true -> [[0, xa_be_leaf_fast_lbl(CSym)], [7, RtZcSym]];
        false ->
            D = xa_be_leaf_mk_desc("x86-64", "sysv", true, nil, nil, 96, nil),
            al_cons([0, xa_be_leaf_fast_lbl(CSym)], xa_append_fast(
    xa_be_x64_leaf_prologue(D),
    xa_append_fast(
        [
            [3, 5, -96, 7],
            [3, 5, -88, 6],
            [3, 5, -80, 2],
            [3, 5, -72, 1],
            [3, 5, -64, 8],
            [3, 5, -56, 9],
            [2, 0, 5, 16],
            [2, 10, 5, 24],
            [3, 5, -48, 0],
            [3, 5, -40, 10],
            [2, 0, 5, 32],
            [2, 10, 5, 40],
            [3, 5, -32, 0],
            [3, 5, -24, 10],
            [2, 0, 5, 48],
            [2, 10, 5, 56],
            [3, 5, -16, 0],
            [3, 5, -8, 10],
            [1, 7, 4],
            [9, RtZcSym]
        ],
        xa_be_x64_leaf_epilogue(D, [21])
    )
))
    end.

%% Emit the 3-symbol TC-free x86-64 SysV leaf trampoline (`--lib-tc=gs` and `--lib-tc=r15`) for a zero-copy crypto
%% forwarder export `d`, or nil on Win64 / non-matching exports (preserving general trampoline fallback).
xa_be_x64_leaf_zc_tramp_try(D, Flbl, Idx, Td) ->
    Td0 = case (Td =:= nil orelse Td =:= []) of
        true -> xa_tgt_lookup("x86-64-linux");
        false -> Td
    end,
    M = case al_truthy(xa_tgt_win64_abi_p(Td0)) of
        true -> nil;
        false -> xa_be_leaf_zc_crypto_match(D, Flbl, Idx)
    end,
    case (M =:= nil orelse M =:= []) of
        true -> nil;
        false ->
            CSym = xa_ffi_exp_c_sym(D),
            Params = xa_ffi_exp_params(D),
            RetTy = al_str(xa_ffi_exp_ret(D)),
            OnErr = xa_ffi_exp_on_error(D),
            TcR15P = xa_tgt_tc_r15_p(Td0),
            LSlow = xa_be_leaf_slow_lbl(CSym),
            Slow0 = xa_be_x64_emit_export_c_tramp_sysv_v2_err(CSym, Flbl, Params, RetTy, TcR15P, OnErr),
            G1 = begin
                _Th1 = [[0, CSym], [51]],
                _Th2 = al_cons([16, 11, "rt_lib_init_state"], _Th1),
                _Th3 = al_cons([33, 11, 1], _Th2),
                _Th4 = al_cons([16, 0, "rt_lib_err_active"], _Th3),
                _Th5 = al_cons([25, 11, 0], _Th4),
                _Th6 = al_cons([16, 10, "rt_lib_init_errbuf"], _Th5),
                _Th7 = al_cons([31, 10, 255], _Th6),
                _Th8 = al_cons([25, 11, 10], _Th7),
                al_cons([5, "ne", LSlow], _Th8)
            end,
            Fast = xa_be_x64_leaf_zc_fast_body(CSym, al_car(M), al_cdr(M)),
            case (al_car(Slow0) =:= [0, CSym]) of
                true -> xa_rev_prepend(G1, al_cons([51], xa_append_fast(Fast, [[51] | al_cons([0, LSlow], al_cdr(Slow0))])));
                false -> error(("xa-be-x64-leaf-zc-tramp-try: general trampoline must start at its C symbol: " ++ CSym))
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

