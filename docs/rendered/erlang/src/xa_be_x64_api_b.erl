% [Alien pure view (erlang) | 224 fns, 0 structs | 3 effectful]
-module(alien_mod).
-export([xa_be_x64_sv_scan_blks/5, xa_be_x64_sv_init_loop/4, xa_be_x64_sv_prune_pass/4, xa_be_x64_sv_fixpoint/2, xa_be_x64_compute_sv_lbls/2, xa_be_x64_compute_nogc_fns/1, xa_be_x64_rt_nhr_p/1, xa_be_x64_leaf_fns/2, xa_be_x64_leaf_call_p/4, xa_be_x64_compute_nhr_fns/1, xa_be_x64_mk_nhr_ctx/2, xa_be_x64_fn_local_nhr_p/1, xa_be_x64_ipra_init/2, xa_be_x64_ipra_callees/3, xa_be_x64_ipra_callees_blks/5, xa_be_x64_ipra_callees_insts/5, xa_cmod_map_p/1, xa_be_x64_ipra_leaf_set/3, xa_be_x64_ipra_int_ty_p/1, xa_be_x64_ipra_int_tys_p/1, xa_be_x64_ipra_int_params_p/1, xa_be_x64_ipra_int_args_p/2, xa_be_x64_ipra_int_dsts_p/1, xa_be_x64_ipra_record/3, xa_be_x64_ipra_own_lbls/2, xa_be_x64_ipra_put_lbls/3, xa_be_x64_ipra_tgt_mask/3, xa_be_x64_ipra_ins_mask/3, xa_be_x64_ipra_ir_mask/4, xa_be_x64_ipra_gpr_name/1, xa_be_x64_ipra_mask_names/3, xa_be_x64_ipra_apply/3, xa_be_x64_ipra_apply_blks/6, xa_be_x64_ipra_apply_insts/6, xa_be_x64_ipra_site_mask/4, xa_air_ipa_svnm_tag_one_x64/2, xa_air_ipa_svnm_tag_clean_x64/1, xa_be_x64_compile_fn_with_facts_nhr/10, xa_be_x64_compile_fn_with_facts_ipra/11, xa_be_x64_compile_fn_with_tgt/7, xa_be_x64_map_or_nil/1, xa_be_x64_ra_remat_ipra/7, xa_be_x64_r1w_fix_params/2, xa_be_x64_r1w_pneed_insts/4, xa_be_x64_r1w_pneed_p/4, xa_be_x64_r1w_pt_insts/5, xa_be_x64_r1w_pt_params/4, xa_be_x64_r1w_pt_edges/4, xa_be_x64_r1w_pt_blks/6, xa_be_x64_r1w_pt_fix/5, xa_be_x64_r1w_param_ra_fn/6, xa_be_x64_ra_remat_core/7, xa_be_x64_compile_fn_ra_sv_td_nhr/11, xa_be_x64_fpx_label_map/1, xa_be_x64_compile_fn_ra_sv_td_ipra/12, xa_be_x64_compile_fn_legalized/12, xa_be_x64_final_ir_err/3, xa_be_x64_compile_fn_ra_sv_td/10, xa_be_x64_compile_fn_ra_sv/8, xa_be_x64_compile_fn_ra/7, xa_be_x64_compile_fn_opts/6, xa_be_x64_compile_fn/5, xa_be_x64_build_data_map_loop/2, xa_be_x64_data_quote/4, xa_be_x64_ipra_align/3, xa_be_x64_compile_mod_loop_tgt_sv/9, xa_be_x64_compile_mod_loop_opts/7, xa_be_x64_compile_mod_full_opts_ex/8, xa_be_x64_compile_mod_full_opts/7, xa_be_x64_compile_mod_opts/5, xa_be_x64_jit_lookup_ext/2, xa_be_x64_jit_rel32_safe_p/2, xa_be_x64_jit_collect_lbls/2, xa_be_x64_jit_collect_irs_lbls/2, xa_be_x64_jit_need_lbls/3, xa_be_x64_jit_need_irs/3, xa_be_x64_jit_ext_need/3, xa_be_x64_jit_norm_irs/2, xa_be_x64_jit_ext_target/2, xa_be_x64_cmod_reset_code/1, xa_be_x64_cmod_reset_hot/1, xa_be_x64_cmod_set_pure_o2/2, xa_be_x64_jit_free_ven_id/3, xa_be_x64_jit_add_veneer/5, xa_be_x64_jit_rw_branch/8, xa_be_x64_jit_rw_ins/6, xa_be_x64_jit_rw_loop/6, xa_be_x64_jit_rewrite_data/4, xa_be_x64_jit_stream_irs/6, xa_be_x64_emit_jit/6, xa_be_x64_jit_init_program_ir/3, xa_be_x64_jit_compile_irs_seq/11, xa_be_x64_jit_par_span/0, xa_be_x64_jit_par_cmod/2, xa_be_x64_jit_par_chunk/1, xa_be_x64_jit_par_tasks/12, xa_be_x64_jit_fn_weight_loop/4, xa_be_x64_jit_fn_weights/2, xa_be_x64_jit_par_next_j/4, xa_be_x64_jit_par_split/8, xa_be_x64_jit_sum/2, xa_be_x64_jit_par_merge_ord/6, xa_be_x64_jit_par_ren_lbl/2, xa_be_x64_jit_par_ren_hit_p/2, xa_be_x64_jit_par_ren_insts/3, xa_be_x64_jit_par_ren_irs/3, xa_be_x64_jit_par_merge/13, xa_be_x64_jit_par_compile_irs/8, xa_be_x64_jit_par_nchunks/1, xa_be_x64_jit_compile_irs/9, xa_be_x64_compile_jit_from_cmod/3, xa_be_x64_jit_frontend/1, xa_be_x64_compile_jit/3, xa_be_x64_compile_jit_sandbox/4, xa_be_x64_dedup_lea_r11/1, xa_be_x64_r11_dead_cfg_p/3, xa_be_x64_tc_ovf_lbl_tails/1, xa_be_x64_r3_drop_id/3, xa_be_x64_ir_has_op_p/2]).

%% Scan one AIR-L function's block terminators for single-value return eligibility, returning `(cons ok-p tail-dep-lbls)`.
xa_be_x64_sv_scan_blks(Blks, I, N, FnLblMap, Deps) ->
    case (I >= N) of
        true -> al_cons(true, Deps);
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Tm = xa_air_blk_term(Blk),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_be_x64_sv_scan_blks(Blks, al_wrap((I + 1)), N, FnLblMap, Deps);
                false ->
                    Top0 = xa_air_term_op(Tm),
                    Top = case is_list(Top0) of
                        true -> Top0;
                        false -> case is_atom(Top0) of
                            true -> al_str(Top0);
                            false -> al_str(Top0)
                        end
                    end,
                    Targs = xa_air_term_args(Tm),
                    case (Top =:= "ret") of
                        true -> case (xa_list_len(Targs) > 1) of
                            true -> [nil];
                            false -> xa_be_x64_sv_scan_blks(Blks, al_wrap((I + 1)), N, FnLblMap, Deps)
                        end;
                        false -> case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) of
                            true -> Flbl = xa_be_x64_fn_lbl(xa_air_v_callee_name(Targs), FnLblMap),
                            xa_be_x64_sv_scan_blks(Blks, al_wrap((I + 1)), N, FnLblMap, al_cons(Flbl, Deps));
                            false -> case (Top =:= "tailcall.rt") of
                                true -> Rnm = xa_air_v_callee_name(Targs),
                                case al_truthy(xa_be_x64_peep_rt_sv_p(Rnm)) of
                                    true -> xa_be_x64_sv_scan_blks(Blks, al_wrap((I + 1)), N, FnLblMap, Deps);
                                    false -> [nil]
                                end;
                                false -> case ((Top =:= "tailcall.clo") orelse (Top =:= "h.catch-ret")) of
                                    true -> [nil];
                                    false -> xa_be_x64_sv_scan_blks(Blks, al_wrap((I + 1)), N, FnLblMap, Deps)
                                end
                            end
                        end
                    end
            end
    end.

%% Initial optimistic scan over `funcs`, returning `(cons sv-map dep-alist)` for greatest-fixpoint single-value pruning.
xa_be_x64_sv_init_loop(Funcs, FnLblMap, SvM, Deps) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(SvM, Deps);
        false ->
            Fn = al_car(Funcs),
            Blks = xa_air_fn_blocks(Fn),
            Flbl = xa_be_x64_fn_lbl(xa_air_fn_name(Fn), FnLblMap),
            Sr = case al_truthy(xa_air_fn_no_sv_clear_p(Fn)) of
                true -> [nil];
                false -> xa_be_x64_sv_scan_blks(Blks, 0, xa_air_v_nblks(Blks), FnLblMap, nil)
            end,
            case al_truthy(al_car(Sr)) of
                true ->
                    xa_be_x64_sv_init_loop(
                        al_cdr(Funcs),
                        FnLblMap,
                        al_put(SvM, Flbl, true),
                        case al_null(al_cdr(Sr)) of
                            true -> Deps;
                            false -> al_cons(al_cons(Flbl, al_cdr(Sr)), Deps)
                        end
                    );
                false -> xa_be_x64_sv_init_loop(al_cdr(Funcs), FnLblMap, SvM, Deps)
            end
    end.

%% One pruning pass of greatest-fixpoint single-value analysis over `deps`, returning `(list sv-m1 next-deps changed-p)`.
xa_be_x64_sv_prune_pass(Deps, SvM, Keep, Chg) ->
    case (Deps =:= nil orelse Deps =:= []) of
        true -> [SvM, Keep, Chg];
        false ->
            Ent = al_car(Deps),
            Flbl = al_car(Ent),
            case (not maps:is_key(Flbl, SvM)) of
                true -> xa_be_x64_sv_prune_pass(al_cdr(Deps), SvM, Keep, Chg);
                false -> case al_truthy(xa_air_pwf_ro_cs_in_p(al_cdr(Ent), SvM)) of
                    true -> xa_be_x64_sv_prune_pass(al_cdr(Deps), SvM, al_cons(Ent, Keep), Chg);
                    false -> xa_be_x64_sv_prune_pass(al_cdr(Deps), maps:remove(Flbl, SvM), Keep, true)
                end
            end
    end.

%% Iterate single-value tailcall pruning to a fixed point.
xa_be_x64_sv_fixpoint(Deps, SvM) ->
    Pr = xa_be_x64_sv_prune_pass(Deps, SvM, nil, nil),
    case al_truthy(al_nth(2, Pr)) of
        true -> xa_be_x64_sv_fixpoint(al_nth(1, Pr), al_nth(0, Pr));
        false -> al_nth(0, Pr)
    end.

%% Compute the exact set of module function labels guaranteed to return with `gs:[224] == 0`.
xa_be_x64_compute_sv_lbls(Funcs, FnLblMap) ->
    Ir = xa_be_x64_sv_init_loop(Funcs, FnLblMap, #{}, nil),
    case al_null(al_cdr(Ir)) of
        true -> al_car(Ir);
        false -> xa_be_x64_sv_fixpoint(al_cdr(Ir), al_car(Ir))
    end.

%% Classify a call for transitive GC analysis. Only explicit, audited runtime
%% entries qualify; an instruction-level `nogc` hint is not a transitive proof.
%% Tail calls carrying `(attr ret-guard ...)` lower through `rt_tail_guard`, so
%% they are excluded to stay aligned with MIR verification.
% local
xa_be_x64_nogc_call_deps(Op, Args, Attrs, Deps) ->
    Callee = xa_air_v_callee_name(Args),
    case ((Callee =:= nil orelse Callee =:= []) orelse
        al_truthy(xa_air_v_has_attr_p(Attrs, "safepoint")) orelse
        al_truthy(xa_air_v_has_attr_p(Attrs, "ret-guard"))) of
        true -> nil;
        false -> case al_truthy(xa_air_v_call_op_p(Op)) of
            true -> al_cons(Callee, case (Deps =:= true) of
    true -> nil;
    false -> Deps
end);
            false -> case (al_truthy(xa_be_x64_rt_nogc_p(Callee)) andalso
                (not al_truthy(string_eq_at(Callee, 0, "rt_arena_"))) andalso
                (not ((Op =:= "tailcall.rt") andalso al_truthy(xa_be_x64_rt_variadic_p(Callee))))) of
                true -> Deps;
                false -> nil
            end
        end
    end.

%% Scan one block's instructions. Dependencies are t (none yet), a nonempty
%% list of callees, or nil for a locally unproved function.
% local
xa_be_x64_nogc_inst_deps(Insts, I, N, Deps) ->
    case ((Deps =:= nil orelse Deps =:= []) orelse (I >= N)) of
        true -> Deps;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            D1 = case (al_truthy(xa_air_v_call_op_p(Op)) orelse (Op =:= "call.rt")) of
                true -> xa_be_x64_nogc_call_deps(Op, xa_air_inst_args(Ins), xa_air_inst_attrs(Ins), Deps);
                false -> case ((Op =:= "h.const") orelse (Op =:= "h.refine")) of
                    true -> Deps;
                    false -> case al_truthy(string_eq_at(Op, 0, "v.")) of
                        true -> Deps;
                        false -> case (al_truthy(string_eq_at(Op, 0, "l.")) andalso
                            (not ((Op =:= "l.alloc") orelse
                                (Op =:= "l.alloc.fill") orelse
                                (Op =:= "l.gc.poll") orelse
                                (Op =:= "l.sys") orelse
                                (Op =:= "l.store.wb")))) of
                            true -> Deps;
                            false -> nil
                        end
                    end
                end
            end,
            xa_be_x64_nogc_inst_deps(Insts, al_wrap((I + 1)), N, D1)
    end.

%% Scan every block, including cold overflow paths and tail jumps that leave
%% no MIR safepoint in this frame but can still allocate in the destination.
% local
xa_be_x64_nogc_blk_deps(Blocks, I, N, Deps) ->
    case ((Deps =:= nil orelse Deps =:= []) orelse (I >= N)) of
        true -> Deps;
        false ->
            Blk = xa_air_v_blk_at(Blocks, I),
            Ins = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Op = al_str(xa_air_term_op(Tm)),
            Args = xa_air_term_args(Tm),
            D1 = case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) of
                true -> nil;
                false -> case (al_truthy(xa_air_v_call_op_p(Op)) orelse (Op =:= "tailcall.rt")) of
                    true -> xa_be_x64_nogc_call_deps(Op, Args, xa_air_term_attrs(Tm), Deps);
                    false -> case ((Op =:= "ret") orelse
                        (Op =:= "jump") orelse
                        (Op =:= "br") orelse
                        (Op =:= "switch") orelse
                        (Op =:= "unreachable")) of
                        true -> Deps;
                        false -> case ((Op =:= "trap") andalso (not (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "user"))) of
                            true -> Deps;
                            false -> nil
                        end
                    end
                end
            end,
            xa_be_x64_nogc_blk_deps(
                Blocks,
                al_wrap((I + 1)),
                N,
                xa_be_x64_nogc_inst_deps(Ins, 0, xa_air_v_ninsts(Ins), D1)
            )
    end.

%% Collect optimistic candidates and edges. Calls to missing or GC-capable
%% functions are rejected by pruning, while closed recursive cycles survive.
% local
xa_be_x64_nogc_init(Funcs, Candidates, Edges) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(Candidates, Edges);
        false ->
            Fn = al_car(Funcs),
            Nm = xa_air_fn_name(Fn),
            Blocks = xa_air_fn_blocks(Fn),
            Deps = xa_be_x64_nogc_blk_deps(Blocks, 0, xa_air_v_nblks(Blocks), true),
            xa_be_x64_nogc_init(
                al_cdr(Funcs),
                case al_truthy(Deps) of
                    true -> al_put(Candidates, Nm, true);
                    false -> Candidates
                end,
                case (is_list(Deps) andalso Deps =/= []) of
                    true -> al_cons(al_cons(Nm, Deps), Edges);
                    false -> Edges
                end
            )
    end.

%% Prove transitive no-GC over the functions actually supplied to this backend
%% invocation. External callees (including other XAO shards) remain unknown.
xa_be_x64_compute_nogc_fns(Funcs) ->
    Init = xa_be_x64_nogc_init(Funcs, #{}, nil),
    xa_be_x64_map_or_nil(xa_be_x64_sv_fixpoint(al_cdr(Init), al_car(Init))).

%% Whitelist non-allocating runtime entries that never read/write `r12`/`r13` (neither inline nor out-of-line)
%% and never require GC-rooted argv staging.
xa_be_x64_rt_nhr_p(Callee) ->
    case al_truthy(xa_be_x64_rt_nogc_p(Callee)) of
        true ->
            ((not al_truthy(string_eq_at(Callee, 0, "rt_arena_"))) andalso
                (not al_truthy(xa_be_x64_rt_variadic_p(Callee))) andalso
                (not (Callee =:= "rt_rem_slot")) andalso
                (not (Callee =:= "rt_b_recv_stash_put")) andalso
                (not (Callee =:= "rt_ffi_memset")) andalso
                (not (Callee =:= "rt_fatal_str")) andalso
                (not (Callee =:= "rt_w1d_in_nursery")) andalso
                (not (Callee =:= "rt_w1d_vec_writable")) andalso
                (not (Callee =:= "rt_w1d_hash_seed")) andalso
                (not (Callee =:= "rt_w1d_strbuf_writable")) andalso
                (not (Callee =:= "rt_b_equal")) andalso
                (not (Callee =:= "rt_equal_bool")) andalso
                (not (Callee =:= "rt_b_map_get")) andalso
                (not (Callee =:= "rt_b_map_has")) andalso
                (not (Callee =:= "rt_b_map_get_raw")) andalso
                (not (Callee =:= "rt_b_map_get_id_sub")) andalso
                (not (Callee =:= "rt_b_map_has_raw")) andalso
                (not (Callee =:= "rt_b_map_get_str_sub")) andalso
                (not (Callee =:= "rt_b_map_get_sym_raw")) andalso
                (not (Callee =:= "rt_b_map_has_sym_raw")) andalso
                (not (Callee =:= "rt_map_get_str_range")) andalso
                (not (Callee =:= "rt_b_fx_add")) andalso
                (not (Callee =:= "rt_b_fx_sub")) andalso
                (not (Callee =:= "rt_b_fx_mul")) andalso
                (not (Callee =:= "rt_b_fx_div")) andalso
                (not (Callee =:= "rt_b_fx_mod")));
        false -> nil
    end.

%% Names of the raw-ABI module leaves (`no-tc`, such as Alien-S `call-leaf` targets) among the functions being compiled.
xa_be_x64_leaf_fns(Funcs, M) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> M;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_car(Funcs)), "no-tc")) of
            true -> xa_be_x64_leaf_fns(al_cdr(Funcs), al_put(M, xa_air_fn_name(al_car(Funcs)), true));
            false -> xa_be_x64_leaf_fns(al_cdr(Funcs), M)
        end
    end.

%% A non-safepoint `call.rt` (site `nogc` hint, no GC/alloc/io effects) to a `no-tc` leaf compiled in the same module:
%% the callee runs without an Alien thread context, so it cannot reach the collector, and the caller's analysis may
%% treat the site as an ordinary call-graph edge whose callee body is then checked transitively.
xa_be_x64_leaf_call_p(Op, Callee, Attrs, LeafM) ->
    case (not (LeafM =:= nil orelse LeafM =:= [])) of
        true ->
            case (Op =:= "call.rt") of
                true ->
                    case maps:is_key(Callee, LeafM) of
                        true ->
                            case (is_list(Attrs) andalso Attrs =/= []) of
                                true ->
                                    begin
                                        Ng = xa_air_v_get_attr(Attrs, "nogc"),
                                        ((not (Ng =:= nil orelse Ng =:= [])) andalso
                                            (not al_null(al_cdr(Ng))) andalso
                                            ((al_cdr(xa_air_v_attr_eff_mask(Attrs, 0, nil)) band 28) =:= 0))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Classify a call for transitive no-heap-regs analysis (strictly stronger than `nogc`: rejects heap-reg RT helpers,
%% variadic staging calls, and `ret-guard` tail calls lowered through `rt_tail_guard`, so `r12`/`r13` can be
%% unlocked as callee-saved GPRs in uncounted frames).
% local
xa_be_x64_nhr_call_deps(Op, Args, Attrs, Deps, LeafM) ->
    Callee = xa_air_v_callee_name(Args),
    case ((Callee =:= nil orelse Callee =:= []) orelse
        al_truthy(xa_air_v_has_attr_p(Attrs, "safepoint")) orelse
        al_truthy(xa_air_v_has_attr_p(Attrs, "ret-guard"))) of
        true -> nil;
        false -> case al_truthy(xa_air_v_call_op_p(Op)) of
            true -> al_cons(Callee, case (Deps =:= true) of
    true -> nil;
    false -> Deps
end);
            false -> case al_truthy(xa_be_x64_rt_nhr_p(Callee)) of
                true -> Deps;
                false -> case al_truthy(xa_be_x64_leaf_call_p(Op, Callee, Attrs, LeafM)) of
                    true -> al_cons(Callee, case (Deps =:= true) of
    true -> nil;
    false -> Deps
end);
                    false -> nil
                end
            end
        end
    end.

%% Scan one block's instructions for no-heap-regs eligibility (excluding alloc, GC, WB, syscall, hp/hl, and fp.get).
% local
xa_be_x64_nhr_inst_deps(Insts, I, N, Deps, LeafM) ->
    case ((Deps =:= nil orelse Deps =:= []) orelse (I >= N)) of
        true -> Deps;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            D1 = case (al_truthy(xa_air_v_call_op_p(Op)) orelse (Op =:= "call.rt")) of
                true -> xa_be_x64_nhr_call_deps(Op, xa_air_inst_args(Ins), xa_air_inst_attrs(Ins), Deps, LeafM);
                false -> case ((Op =:= "h.const") orelse (Op =:= "h.refine")) of
                    true -> Deps;
                    false -> case al_truthy(string_eq_at(Op, 0, "v.")) of
                        true -> Deps;
                        false -> case (al_truthy(string_eq_at(Op, 0, "l.")) andalso
                            (not ((Op =:= "l.alloc") orelse
                                (Op =:= "l.alloc.fill") orelse
                                (Op =:= "l.gc.poll") orelse
                                (Op =:= "l.sys") orelse
                                (Op =:= "l.store.wb") orelse
                                (Op =:= "l.fp.get") orelse
                                (Op =:= "l.arena.enter") orelse
                                (Op =:= "l.arena.exit") orelse
                                (Op =:= "l.hp.get") orelse
                                (Op =:= "l.hp.set") orelse
                                (Op =:= "l.hl.get") orelse
                                (Op =:= "l.hl.set")))) of
                            true -> Deps;
                            false -> nil
                        end
                    end
                end
            end,
            xa_be_x64_nhr_inst_deps(Insts, al_wrap((I + 1)), N, D1, LeafM)
    end.

%% Scan all blocks of one function for no-heap-regs eligibility (rejecting handlers, user traps, and non-nhr calls).
% local
xa_be_x64_nhr_blk_deps(Blocks, I, N, Deps, LeafM) ->
    case ((Deps =:= nil orelse Deps =:= []) orelse (I >= N)) of
        true -> Deps;
        false ->
            Blk = xa_air_v_blk_at(Blocks, I),
            Ins = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Op = al_str(xa_air_term_op(Tm)),
            Args = xa_air_term_args(Tm),
            D1 = case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) of
                true -> nil;
                false -> case (al_truthy(xa_air_v_call_op_p(Op)) orelse (Op =:= "tailcall.rt")) of
                    true -> xa_be_x64_nhr_call_deps(Op, Args, xa_air_term_attrs(Tm), Deps, LeafM);
                    false -> case ((Op =:= "ret") orelse
                        (Op =:= "jump") orelse
                        (Op =:= "br") orelse
                        (Op =:= "switch") orelse
                        (Op =:= "unreachable")) of
                        true -> Deps;
                        false -> case ((Op =:= "trap") andalso (not (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "user"))) of
                            true -> Deps;
                            false -> nil
                        end
                    end
                end
            end,
            xa_be_x64_nhr_blk_deps(
                Blocks,
                al_wrap((I + 1)),
                N,
                xa_be_x64_nhr_inst_deps(Ins, 0, xa_air_v_ninsts(Ins), D1, LeafM),
                LeafM
            )
    end.

%% Collect optimistic no-heap-regs candidates and call-graph edges across `funcs` for GFP pruning.
% local
xa_be_x64_nhr_init(Funcs, Candidates, Edges, LeafM) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(Candidates, Edges);
        false ->
            Fn = al_car(Funcs),
            Nm = xa_air_fn_name(Fn),
            Blocks = xa_air_fn_blocks(Fn),
            Deps = xa_be_x64_nhr_blk_deps(Blocks, 0, xa_air_v_nblks(Blocks), true, LeafM),
            xa_be_x64_nhr_init(
                al_cdr(Funcs),
                case al_truthy(Deps) of
                    true -> al_put(Candidates, Nm, true);
                    false -> Candidates
                end,
                case (is_list(Deps) andalso Deps =/= []) of
                    true -> al_cons(al_cons(Nm, Deps), Edges);
                    false -> Edges
                end,
                LeafM
            )
    end.

%% Prove transitive no-heap-regs over `funcs`: functions in the returned map never read/write `r12`/`r13`
%% directly or transitively (even across mutual recursion) and can unlock `r12`/`r13` as callee-saved GPRs.
xa_be_x64_compute_nhr_fns(Funcs) ->
    Init = xa_be_x64_nhr_init(Funcs, #{}, nil, xa_be_x64_leaf_fns(Funcs, #{})),
    xa_be_x64_map_or_nil(xa_be_x64_sv_fixpoint(al_cdr(Init), al_car(Init))).

%% Build a hoisted `(nhr-fns . nhr-target)` context once per module/chunk (or nil when no function qualifies).
xa_be_x64_mk_nhr_ctx(Funcs, Target) ->
    case ((Target =:= nil orelse Target =:= []) orelse (not (xa_air_ra_tgt_name(Target) =:= "x86-64"))) of
        true -> nil;
        false ->
            Nhr = xa_be_x64_compute_nhr_fns(Funcs),
            case (Nhr =:= nil orelse Nhr =:= []) of
                true -> nil;
                false -> al_cons(Nhr, xa_air_ra_target_x64_for_nhr(Target))
            end
    end.

%% Single-function no-heap-regs check for callers without module-wide facts: succeeds on leaf, RT-nhr-only,
%% or purely self-recursive functions.
xa_be_x64_fn_local_nhr_p(AirFn) ->
    Blocks = xa_air_fn_blocks(AirFn),
    Deps = xa_be_x64_nhr_blk_deps(Blocks, 0, xa_air_v_nblks(Blocks), true, nil),
    case (Deps =:= nil orelse Deps =:= []) of
        true -> nil;
        false -> case (Deps =:= true) of
            true -> true;
            false -> xa_be_x64_jrf_all_p(Deps, xa_air_fn_name(AirFn))
        end
    end.

%% Initial IPRA state `(vec leaf-m name-m lbl-m callee-m)` (no-tc no-heap-regs leaves; callee name and label -> mask;
%% leaves called from inside the module), or nil.
xa_be_x64_ipra_init(Funcs, NhrCtx) ->
    Nhr = case (is_list(NhrCtx) andalso NhrCtx =/= []) of
        true -> al_car(NhrCtx);
        false -> nil
    end,
    case (not al_truthy(xa_cmod_map_p(Nhr))) of
        true -> nil;
        false ->
            LeafM = xa_be_x64_ipra_leaf_set(Funcs, Nhr, #{}),
            case (al_len(LeafM) =:= 0) of
                true -> nil;
                false -> al_vec([LeafM, #{}, #{}, xa_be_x64_ipra_callees(Funcs, LeafM, #{})])
            end
    end.

%% Leaves in `leaf-m` that some function in `funcs` reaches through a raw leaf call (xa-be-x64-leaf-call-p).
xa_be_x64_ipra_callees(Funcs, LeafM, M) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> M;
        false ->
            Blocks = xa_air_fn_blocks(al_car(Funcs)),
            xa_be_x64_ipra_callees(
                al_cdr(Funcs),
                LeafM,
                xa_be_x64_ipra_callees_blks(Blocks, 0, xa_air_v_nblks(Blocks), LeafM, M)
            )
    end.

%% Block walk of xa-be-x64-ipra-callees.
xa_be_x64_ipra_callees_blks(Blocks, I, N, LeafM, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blocks, I)),
            xa_be_x64_ipra_callees_blks(
                Blocks,
                al_wrap((I + 1)),
                N,
                LeafM,
                xa_be_x64_ipra_callees_insts(Insts, 0, xa_air_v_ninsts(Insts), LeafM, M)
            )
    end.

%% Instruction walk of xa-be-x64-ipra-callees.
xa_be_x64_ipra_callees_insts(Insts, J, N, LeafM, M) ->
    case (J >= N) of
        true -> M;
        false ->
            Ins = xa_air_v_inst_at(Insts, J),
            Args = xa_air_inst_args(Ins),
            Callee = case (is_list(Args) andalso Args =/= []) of
                true -> xa_air_v_callee_name(Args);
                false -> nil
            end,
            xa_be_x64_ipra_callees_insts(
                Insts,
                al_wrap((J + 1)),
                N,
                LeafM,
                case (is_list(Callee) andalso
                    al_truthy(xa_be_x64_leaf_call_p(al_str(xa_air_inst_op(Ins)), Callee, xa_air_inst_attrs(Ins), LeafM))) of
                    true -> al_put(M, Callee, true);
                    false -> M
                end
            )
    end.

%% True when `m` is a non-empty map (a module-wide fact set rather than a tag like 'local).
xa_cmod_map_p(M) ->
    ((not (M =:= nil orelse M =:= [])) andalso
        (not is_atom(M)) andalso
        (not (is_list(M) andalso M =/= [])) andalso
        (al_len(M) > 0)).

%% Names of the `no-tc` functions in `funcs` that the no-heap-regs analysis proved (their r12/r13 are saved) and
%% whose parameters and results are all integers or raw pointers (an FP/SIMD value crosses the call in XMM registers,
%% which the narrowed clobbers never list).
xa_be_x64_ipra_leaf_set(Funcs, Nhr, M) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> M;
        false -> case (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_car(Funcs)), "no-tc")) andalso
            maps:is_key(xa_air_fn_name(al_car(Funcs)), Nhr) andalso
            al_truthy(xa_be_x64_ipra_int_params_p(xa_air_fn_params(al_car(Funcs)))) andalso
            al_truthy(xa_be_x64_ipra_int_tys_p(xa_air_fn_rets(al_car(Funcs))))) of
            true -> xa_be_x64_ipra_leaf_set(al_cdr(Funcs), Nhr, al_put(M, xa_air_fn_name(al_car(Funcs)), true));
            false -> xa_be_x64_ipra_leaf_set(al_cdr(Funcs), Nhr, M)
        end
    end.

%% True for the integer and raw-pointer AIR types that travel in GPRs only.
xa_be_x64_ipra_int_ty_p(Ty) ->
    T0 = case is_list(Ty) of
        true -> Ty;
        false -> al_str(Ty)
    end,
    ((T0 =:= "i64") orelse
        (T0 =:= "i32") orelse
        (T0 =:= "i16") orelse
        (T0 =:= "i8") orelse
        (T0 =:= "b1") orelse
        (T0 =:= "ptr")).

%% True when every type in the list is an integer or raw pointer type.
xa_be_x64_ipra_int_tys_p(Tys) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_x64_ipra_int_ty_p(al_car(Tys))) of
            true -> xa_be_x64_ipra_int_tys_p(al_cdr(Tys));
            false -> nil
        end
    end.

%% True when every `(name type)` parameter has an integer or raw pointer type.
xa_be_x64_ipra_int_params_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            al_truthy(xa_be_x64_ipra_int_ty_p(al_nth(1, al_car(Ps))))) of
            true -> xa_be_x64_ipra_int_params_p(al_cdr(Ps));
            false -> nil
        end
    end.

%% True when every call argument is an integer literal or an integer/pointer variable.
xa_be_x64_ipra_int_args_p(Args, Valtbl) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i') of
            true -> xa_be_x64_ipra_int_args_p(al_cdr(Args), Valtbl);
            false -> case ((xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                al_truthy(xa_be_x64_ipra_int_ty_p(xa_air_v_op_type(al_car(Args), Valtbl)))) of
                true -> xa_be_x64_ipra_int_args_p(al_cdr(Args), Valtbl);
                false -> nil
            end
        end
    end.

%% True when every `(name type)` destination has an integer or raw pointer type.
xa_be_x64_ipra_int_dsts_p(Ds) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_x64_ipra_int_ty_p(xa_air_v_param_type(al_car(Ds)))) of
            true -> xa_be_x64_ipra_int_dsts_p(al_cdr(Ds));
            false -> nil
        end
    end.

%% Records the clobber mask of a just-compiled leaf under its name and every entry label of its IR.
xa_be_x64_ipra_record(Ipra, Fn, Ir) ->
    case ((Ipra =:= nil orelse Ipra =:= []) orelse (not maps:is_key(xa_air_fn_name(Fn), al_at(Ipra, 0)))) of
        true -> Ipra;
        false ->
            Mask = xa_be_x64_ipra_ir_mask(Ir, xa_be_x64_ipra_own_lbls(Ir, #{}), al_at(Ipra, 2), 0),
            case (Mask < 0) of
                true -> Ipra;
                false ->
                    al_vec([
                        al_at(Ipra, 0),
                        al_put(al_at(Ipra, 1), xa_air_fn_name(Fn), Mask),
                        xa_be_x64_ipra_put_lbls(Ir, Mask, al_at(Ipra, 2)),
                        al_at(Ipra, 3)
                    ])
            end
    end.

%% String labels defined in a function's IR (its entry label and aliases).
xa_be_x64_ipra_own_lbls(Ir, M) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> M;
        false -> case ((al_car(al_car(Ir)) =:= 0) andalso is_list(al_nth(1, al_car(Ir)))) of
            true -> xa_be_x64_ipra_own_lbls(al_cdr(Ir), al_put(M, al_nth(1, al_car(Ir)), true));
            false -> xa_be_x64_ipra_own_lbls(al_cdr(Ir), M)
        end
    end.

%% Maps every string label defined in `ir` to `mask`.
xa_be_x64_ipra_put_lbls(Ir, Mask, M) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> M;
        false -> case ((al_car(al_car(Ir)) =:= 0) andalso is_list(al_nth(1, al_car(Ir)))) of
            true -> xa_be_x64_ipra_put_lbls(al_cdr(Ir), Mask, al_put(M, al_nth(1, al_car(Ir)), Mask));
            false -> xa_be_x64_ipra_put_lbls(al_cdr(Ir), Mask, M)
        end
    end.

%% Mask contribution of a call or jump target: local numeric labels and the function's own labels add nothing, a
%% no-return runtime error entry never comes back, a recorded leaf adds its mask, anything else is unknown (-1).
xa_be_x64_ipra_tgt_mask(Tgt, Own, LblM) ->
    case is_number(Tgt) of
        true -> 0;
        false -> case (not is_list(Tgt)) of
            true -> -1;
            false -> case maps:is_key(Tgt, Own) of
                true -> 0;
                false -> case al_truthy(xa_be_x64_noreturn_rt_p(Tgt)) of
                    true -> 0;
                    false -> case maps:is_key(Tgt, LblM) of
                        true -> maps:get(Tgt, LblM, nil);
                        false -> -1
                    end
                end
            end
        end
    end.

%% GPRs (read or) written by one final IR instruction for IPRA, or -1 when it is outside the audited set or writes
%% an FP/SIMD register.
xa_be_x64_ipra_ins_mask(Ins, Own, LblM) ->
    Op = al_car(Ins),
    case Op of
        9 -> xa_be_x64_ipra_tgt_mask(al_nth(1, Ins), Own, LblM);
        AlCase_1 when AlCase_1 =:= 5; AlCase_1 =:= 6 -> xa_be_x64_ipra_tgt_mask(al_nth(2, Ins), Own, LblM);
        AlCase_2 when AlCase_2 =:= 7; AlCase_2 =:= 8 -> xa_be_x64_ipra_tgt_mask(al_nth(1, Ins), Own, LblM);
        AlCase_3 when AlCase_3 =:= 20; AlCase_3 =:= 21; AlCase_3 =:= 75 -> 0;
        AlCase_4 when AlCase_4 =:= 18; AlCase_4 =:= 19; AlCase_4 =:= 57 -> al_wrap((1 bsl (al_nth(1, Ins) band 63)));
        AlCase_5 when AlCase_5 =:= 79; AlCase_5 =:= 92 -> -1;
        _ -> xa_be_x64_ccw_ins_gpr_mask(Ins)
    end.

%% Union of the instruction masks of `ir` restricted to the caller-saved GPRs (callee-saved ones are restored by
%% every function's own frame), or -1 as soon as one instruction is unknown.
xa_be_x64_ipra_ir_mask(Ir, Own, LblM, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> (Acc band 4039);
        false ->
            M = xa_be_x64_ipra_ins_mask(al_car(Ir), Own, LblM),
            case (M < 0) of
                true -> -1;
                false -> xa_be_x64_ipra_ir_mask(al_cdr(Ir), Own, LblM, (Acc bor M))
            end
    end.

%% Caller-saved allocatable GPR names by register number (r11 is the reserved scratch and never allocated).
xa_be_x64_ipra_gpr_name(R) ->
    case R of
        0 -> "rax";
        1 -> "rcx";
        2 -> "rdx";
        6 -> "rsi";
        7 -> "rdi";
        8 -> "r8";
        9 -> "r9";
        10 -> "r10";
        _ -> nil
    end.

%% Register names for the bits of `mask` among `regs`.
xa_be_x64_ipra_mask_names(Regs, Mask, Acc) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((Mask band al_wrap((1 bsl (al_car(Regs) band 63)))) =:= 0) of
            true -> xa_be_x64_ipra_mask_names(al_cdr(Regs), Mask, Acc);
            false -> xa_be_x64_ipra_mask_names(al_cdr(Regs), Mask, al_cons(xa_be_x64_ipra_gpr_name(al_car(Regs)), Acc))
        end
    end.

%% Narrow the MIR clobbers of every eligible raw leaf call (see xa-be-x64-ipra-site-mask) in `mir` (the
%% xa-be-x64-build-mir-nogc result). MIR block i and instruction j mirror AIR block i, instruction j.
xa_be_x64_ipra_apply(Mir, AirFn, IpraM) ->
    Blocks = xa_air_fn_blocks(AirFn),
    case ((IpraM =:= nil orelse IpraM =:= []) orelse
        (al_len(IpraM) =:= 0) orelse
        al_truthy(xa_air_ra_blocks_have_handler_p(Blocks, 0, xa_air_v_nblks(Blocks)))) of
        true -> Mir;
        false ->
            Mfn = al_nth(0, Mir),
            al_cons(vec_set(
    Mfn,
    3,
    xa_be_x64_ipra_apply_blks(
        Blocks,
        0,
        xa_air_v_nblks(Blocks),
        xa_air_ra_mfn_blks(Mfn),
        IpraM,
        xa_air_fn_valtbl(AirFn)
    )
), al_cdr(Mir))
    end.

%% Rewrites the MIR blocks for xa-be-x64-ipra-apply, returning the updated block vector.
xa_be_x64_ipra_apply_blks(Blocks, I, N, Mblks, IpraM, Valtbl) ->
    case (I >= N) of
        true -> Mblks;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blocks, I)),
            Mb = al_at(Mblks, I),
            Ms = xa_air_ra_mblk_minsts(Mb),
            Ms1 = xa_be_x64_ipra_apply_insts(Insts, 0, xa_air_v_ninsts(Insts), Ms, IpraM, Valtbl),
            xa_be_x64_ipra_apply_blks(
                Blocks,
                al_wrap((I + 1)),
                N,
                case (Ms1 =:= Ms) of
                    true -> Mblks;
                    false -> vec_set(Mblks, I, vec_set(Mb, 4, Ms1))
                end,
                IpraM,
                Valtbl
            )
    end.

%% Replaces each eligible call minst by a plain (non-call) instruction with the narrowed explicit clobbers, returning
%% the updated instruction vector.
xa_be_x64_ipra_apply_insts(Insts, J, N, Minsts, IpraM, Valtbl) ->
    case (J >= N) of
        true -> Minsts;
        false ->
            Mi = al_at(Minsts, J),
            Mask = xa_be_x64_ipra_site_mask(xa_air_v_inst_at(Insts, J), Mi, IpraM, Valtbl),
            xa_be_x64_ipra_apply_insts(
                Insts,
                al_wrap((J + 1)),
                N,
                case (Mask >= 0) of
                    true ->
                        vec_set(
                            Minsts,
                            J,
                            xa_air_ra_mk_minst(
                                al_at(Mi, 0),
                                al_at(Mi, 1),
                                al_at(Mi, 2),
                                al_cons("flags", xa_be_x64_ipra_mask_names([0, 1, 2, 6, 7, 8, 9, 10], Mask, nil)),
                                0
                            )
                        );
                    false -> Minsts
                end,
                IpraM,
                Valtbl
            )
    end.

%% Clobbered GPR mask of an eligible site, or -1: a `nogc` call.rt (no GC/alloc/io effects) with at most six
%% integer/pointer arguments and results to a recorded leaf, whose MIR is a plain call (flag 2 only: no safepoint,
%% cold-call or other bits). Clearing that flag only changes the allocator's crossing and clobber sets: frame layout,
%% stack alignment and frameless decisions come from the AIR scan (xa-be-x64-scan-fn-frame), which still sees the call.
xa_be_x64_ipra_site_mask(Ins, Mi, IpraM, Valtbl) ->
    Args = xa_air_inst_args(Ins),
    Callee = case (is_list(Args) andalso Args =/= []) of
        true -> xa_air_v_callee_name(Args);
        false -> nil
    end,
    case (is_list(Callee) andalso
        maps:is_key(Callee, IpraM) andalso
        (al_at(Mi, 4) =:= 2) andalso
        (xa_list_len(al_cdr(Args)) =< 6) andalso
        al_truthy(xa_be_x64_ipra_int_args_p(al_cdr(Args), Valtbl)) andalso
        al_truthy(xa_be_x64_ipra_int_dsts_p(xa_air_inst_dsts(Ins))) andalso
        al_truthy(xa_be_x64_leaf_call_p(al_str(xa_air_inst_op(Ins)), Callee, xa_air_inst_attrs(Ins), IpraM))) of
        true -> (maps:get(Callee, IpraM, nil) bor (1 bor xa_be_x64_ccw_entry_mask(xa_list_len(al_cdr(Args)))));
        false -> -1
    end.

%% True when `insts[i..n)` uses ONLY strictly audited single-value ops, direct calls outside `mv-m`, and
%% positive-allowlisted runtime entries in `rt-m` (rejects all closure/HOF/JIT/try/parallel/unwind/MV entries).
% local
% -spec xa_air_ipa_svnm_local_insts_ok_p(any(), integer(), integer(), any(), any()) -> boolean().
xa_air_ipa_svnm_local_insts_ok_p(Insts, I, N, MvM, RtM) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso al_pairp(al_cdr(Ds))) of
                true -> nil;
                false -> case ((Op =:= "call") orelse (Op =:= "call.u")) of
                    true -> Cnm = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                        true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                        false -> ""
                    end,
                    case ((Cnm =:= "") orelse maps:is_key(Cnm, MvM)) of
                        true -> nil;
                        false -> xa_air_ipa_svnm_local_insts_ok_p(Insts, al_wrap((I + 1)), N, MvM, RtM)
                    end;
                    false -> case (Op =:= "call.rt") of
                        true -> Rtn = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                            true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                            false -> ""
                        end,
                        case ((not (Rtn =:= "")) andalso
                            (al_truthy(xa_be_x64_peep_rt_sv_p(Rtn)) orelse maps:is_key(Rtn, RtM))) of
                            true -> xa_air_ipa_svnm_local_insts_ok_p(Insts, al_wrap((I + 1)), N, MvM, RtM);
                            false -> nil
                        end;
                        false -> case ((Op =:= "h.const") orelse
                            (Op =:= "h.refine") orelse
                            al_truthy(string_eq_at(Op, 0, "v.")) orelse
                            al_truthy(begin
                                Info = xa_air_op_info(Op),
                                ((not (Info =:= nil orelse Info =:= [])) andalso
                                    (al_nth(0, Info) =:= "l") andalso
                                    (not (Op =:= "l.tc.store")) andalso
                                    (not (Op =:= "l.sys")) andalso
                                    (not (Op =:= "l.arena.exit")))
                            end)) of
                            true -> xa_air_ipa_svnm_local_insts_ok_p(Insts, al_wrap((I + 1)), N, MvM, RtM);
                            false -> nil
                        end
                    end
                end
            end
    end.

%% True when every block in `blks[b..nb)` has only single-value returns/calls, no `mv-m` calls/tailcalls, and no `handler`.
% local
% -spec xa_air_ipa_svnm_local_blks_ok_p(any(), integer(), integer(), any(), any()) -> boolean().
xa_air_ipa_svnm_local_blks_ok_p(Blks, B, Nb, MvM, RtM) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blks, B),
            Ins = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) of
                true -> nil;
                false -> case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) of
                    true -> case ((is_list(Targs) andalso Targs =/= []) andalso
                        (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym') andalso
                        (not maps:is_key(al_str(xa_air_v_op_arg1(al_car(Targs))), MvM)) andalso
                        al_truthy(xa_air_ipa_svnm_local_insts_ok_p(Ins, 0, al_len(Ins), MvM, RtM))) of
                        true -> xa_air_ipa_svnm_local_blks_ok_p(Blks, al_wrap((B + 1)), Nb, MvM, RtM);
                        false -> nil
                    end;
                    false -> case (((Top =:= "ret") andalso (xa_list_len(Targs) =< 1)) orelse
                        (Top =:= "jump") orelse
                        (Top =:= "br") orelse
                        (Top =:= "switch") orelse
                        (Top =:= "trap") orelse
                        (Top =:= "unreachable")) of
                        true -> case al_truthy(xa_air_ipa_svnm_local_insts_ok_p(Ins, 0, al_len(Ins), MvM, RtM)) of
                            true -> xa_air_ipa_svnm_local_blks_ok_p(Blks, al_wrap((B + 1)), Nb, MvM, RtM);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% True when any `".lambda"` prefix of `nm` starting at `pos` appears in `mv-m`.
% local
% -spec xa_air_m4b_in_mvm_dot(string(), integer(), any()) -> boolean().
xa_air_m4b_in_mvm_dot(Nm, Pos, MvM) ->
    P = string_find(Nm, ".lambda", Pos),
    case (P < 0) of
        true -> nil;
        false -> case ((P > 0) andalso maps:is_key(al_sub(Nm, 0, P), MvM)) of
            true -> true;
            false -> xa_air_m4b_in_mvm_dot(Nm, al_wrap((P + 1)), MvM)
        end
    end.

%% True when any `"_"`-delimited owner prefix of `"__air_lam_<owner>_..."` starting at `pos` appears in `mv-m`.
% local
% -spec xa_air_m4b_in_mvm_airlam(string(), integer(), any()) -> boolean().
xa_air_m4b_in_mvm_airlam(Nm, Pos, MvM) ->
    P = string_find(Nm, "_", Pos),
    case (P < 0) of
        true -> nil;
        false -> case ((P > 10) andalso maps:is_key(al_sub(Nm, 10, P), MvM)) of
            true -> true;
            false -> xa_air_m4b_in_mvm_airlam(Nm, al_wrap((P + 1)), MvM)
        end
    end.

%% True when `nm` or any lifted-lambda owner prefix (`<owner>.lambda*` or `__air_lam_<owner>_*`) appears in `mv-m`.
% local
% -spec xa_air_m4b_in_mvm_p(string(), any()) -> boolean().
xa_air_m4b_in_mvm_p(Nm, MvM) ->
    case maps:is_key(Nm, MvM) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_m4b_in_mvm_dot(Nm, 0, MvM) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (al_len(Nm) > 10) of
                        true ->
                            case al_truthy(string_eq_at(Nm, 0, "__air_lam_")) of
                                true ->
                                    xa_air_m4b_in_mvm_airlam(Nm, 10, MvM);
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Tag one AIR-L function with `"sv-clean-x64"` inside a closed-world standalone ELF when outside `mv-m` (which holds
%% every MV producer, every MV caller, every transitive tail-callee of any MV caller, and every non-clean callee when
%% closures could be called by an MV caller) and locally proven single-value clean under positive allowlist `rt-m`.
xa_air_ipa_svnm_tag_one_x64(Fn, MvCtx) ->
    MvM = al_car(MvCtx),
    RtM = al_cdr(MvCtx),
    Nm = al_str(xa_air_fn_name(Fn)),
    At = xa_air_fn_attrs(Fn),
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case ((Nb > 0) andalso
        (not al_truthy(xa_air_m4b_in_mvm_p(Nm, MvM))) andalso
        (xa_list_len(xa_air_fn_rets(Fn)) =< 1) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "sv-nomv"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "sv-clean-x64"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "entry"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "no-tc"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "raw-mv"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "var-results"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "isr"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "noguard"))) andalso
        al_truthy(xa_air_ipa_svnm_local_blks_ok_p(Blks, 0, Nb, MvM, RtM))) of
        true ->
            xa_air_mk_fn(
                xa_air_fn_name(Fn),
                xa_air_fn_params(Fn),
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                Blks,
                xa_air_fn_valtbl(Fn),
                xa_air_fn_valord(Fn),
                xa_air_fn_blkidx(Fn),
                al_cons("sv-clean-x64", At)
            );
        false -> Fn
    end.

%% True when any instruction in `insts[i..n)` invokes `rt_ffi_f64_dot_norm_ptr` or has >1 destinations.
% local
% -spec xa_air_ipa_svnm_insts_mv_p(any(), integer(), integer()) -> boolean().
xa_air_ipa_svnm_insts_mv_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso al_pairp(al_cdr(Ds))) of
                true -> true;
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    Args = xa_air_inst_args(Ins),
                    case ((Op =:= "call.rt") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                        (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "rt_ffi_f64_dot_norm_ptr")) of
                        true -> true;
                        false -> xa_air_ipa_svnm_insts_mv_p(Insts, al_wrap((I + 1)), N)
                    end
            end
    end.

%% True when any block of `blks[b..nb)` returns >1 values or executes a multi-value call.
% local
% -spec xa_air_ipa_svnm_blks_mv_p(any(), integer(), integer()) -> boolean().
xa_air_ipa_svnm_blks_mv_p(Blks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            case ((Top =:= "ret") andalso (xa_list_len(xa_air_term_args(Tm)) > 1)) of
                true -> true;
                false ->
                    Ins = xa_air_blk_insts(Blk),
                    case al_truthy(xa_air_ipa_svnm_insts_mv_p(Ins, 0, al_len(Ins))) of
                        true -> true;
                        false -> xa_air_ipa_svnm_blks_mv_p(Blks, al_wrap((B + 1)), Nb)
                    end
            end
    end.

%% True when any function in `fns` declares or emits multi-value returns or multi-result calls.
% local
% -spec xa_air_ipa_svnm_any_mv_p(any()) -> boolean().
xa_air_ipa_svnm_any_mv_p(Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false ->
            Fn = al_car(Fns),
            At = xa_air_fn_attrs(Fn),
            Blks = xa_air_fn_blocks(Fn),
            case ((xa_list_len(xa_air_fn_rets(Fn)) > 1) orelse
                al_truthy(xa_air_v_has_attr_p(At, "raw-mv")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "var-results")) orelse
                al_truthy(xa_air_ipa_svnm_blks_mv_p(Blks, 0, al_len(Blks)))) of
                true -> true;
                false -> xa_air_ipa_svnm_any_mv_p(al_cdr(Fns))
            end
    end.

%% Record direct tailcall targets of one non-clean function's blocks into `bad-tc`.
% local
% -spec xa_air_ipa_svnm_dirty_tc_blks(any(), integer(), integer(), any()) -> any().
xa_air_ipa_svnm_dirty_tc_blks(Blks, B, Nb, BadTc) ->
    case (B >= Nb) of
        true -> BadTc;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            M1 = case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                true -> al_put(BadTc, al_str(xa_air_v_op_arg1(al_car(Targs))), true);
                false -> BadTc
            end,
            xa_air_ipa_svnm_dirty_tc_blks(Blks, al_wrap((B + 1)), Nb, M1)
    end.

%% Collect direct tailcall targets of every function in `fns` outside `clean-m`.
% local
xa_air_ipa_svnm_dirty_tc(Fns, CleanM, BadTc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> BadTc;
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            xa_air_ipa_svnm_dirty_tc(
                al_cdr(Fns),
                CleanM,
                case maps:is_key(Nm, CleanM) of
                    true -> BadTc;
                    false ->
                        Blks = xa_air_fn_blocks(Fn),
                        xa_air_ipa_svnm_dirty_tc_blks(Blks, 0, al_len(Blks), BadTc)
                end
            )
    end.

%% Attach `"sv-clean-x64"` to eligible callee-clean functions not tailcalled from non-clean callers.
% local
xa_air_ipa_svnm_tag_clean_loop(Fns, CleanM, BadTc, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            At = xa_air_fn_attrs(Fn),
            Ok = (maps:is_key(Nm, CleanM) andalso
                (not maps:is_key(Nm, BadTc)) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "sv-nomv"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "sv-clean-x64"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "entry"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "no-tc"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "raw-mv"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "var-results"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "isr"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "noguard")))),
            xa_air_ipa_svnm_tag_clean_loop(
                al_cdr(Fns),
                CleanM,
                BadTc,
                al_cons(case al_truthy(Ok) of
                    true ->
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
                            al_cons("sv-clean-x64", At)
                        );
                    false -> Fn
                end, Acc)
            )
    end.

%% Whole-module `-O1`/`-O2` x86-64 `"sv-clean-x64"` tagger: in single-value modules with zero multi-value returns or
%% multi-result calls, tags every callee-clean function (not tailcalled from a non-clean caller) so `xa-be-x64` elides
%% dead 13-byte `mov qword gs:[224], 0` epilogue clears without changing optimizer attributes.
xa_air_ipa_svnm_tag_clean_x64(Fns) ->
    case ((Fns =:= nil orelse Fns =:= []) orelse al_truthy(xa_air_ipa_svnm_any_mv_p(Fns))) of
        true -> Fns;
        false ->
            CleanM = xa_air_ipa_svnm_x64_clean_map(Fns),
            case (al_len(CleanM) =:= 0) of
                true -> Fns;
                false -> xa_air_ipa_svnm_tag_clean_loop(Fns, CleanM, xa_air_ipa_svnm_dirty_tc(Fns, CleanM, #{}), nil)
            end
    end.

%% Compile one AIR-L function with optional module-wide single-value, GC, and no-heap-regs facts.
xa_be_x64_compile_fn_with_facts_nhr(AirLFn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, SvM, NogcFns, NhrCtx) ->
    xa_be_x64_compile_fn_with_facts_ipra(
        AirLFn,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        Target,
        SvM,
        NogcFns,
        NhrCtx,
        nil
    ).

%% As xa-be-x64-compile-fn-with-facts-nhr, also narrowing the clobbers of raw leaf calls to the callee masks in `ipra-m`.
xa_be_x64_compile_fn_with_facts_ipra(AirLFn0, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, SvM, NogcFns, NhrCtx, IpraM) ->
    MvM = case ((not (FnLblMap =:= nil orelse FnLblMap =:= [])) andalso
        maps:is_key('xa-mv-excl-map', FnLblMap)) of
        true -> maps:get('xa-mv-excl-map', FnLblMap, nil);
        false -> nil
    end,
    AirLFn = case (not (MvM =:= nil orelse MvM =:= [])) of
        true -> xa_air_ipa_svnm_tag_one_x64(AirLFn0, MvM);
        false -> AirLFn0
    end,
    WideSite = xa_be_x64_wide_abi_site(AirLFn),
    case (WideSite =:= nil orelse WideSite =:= []) of
        true ->
            xa_be_x64_compile_fn_ra_sv_td_ipra(
                AirLFn,
                FnLblMap,
                DataMap,
                Cmod,
                FastRaP,
                CheckP,
                Target,
                SvM,
                nil,
                NogcFns,
                NhrCtx,
                IpraM
            );
        false -> xa_air_err(("x64 SIMD: 256-bit vector crosses a function boundary as " ++ (WideSite ++ (" in " ++ al_str(xa_air_fn_name(AirLFn))))))
    end.

%% Compile one AIR-L function with optional module-wide single-value and GC facts (using local no-heap-regs check).
% local
xa_be_x64_compile_fn_with_facts(AirLFn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, SvM, NogcFns) ->
    xa_be_x64_compile_fn_with_facts_nhr(
        AirLFn,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        Target,
        SvM,
        NogcFns,
        local
    ).

%% Compile one AIR-L function to x86-64 IR, returning an error value (fail closed) when a 256-bit vector would cross
%% a function boundary, which the SysV lowering cannot carry; otherwise `xa-be-x64-compile-fn-ra` does the work.
xa_be_x64_compile_fn_with_tgt(AirLFn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target) ->
    xa_be_x64_compile_fn_with_facts(AirLFn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, nil, nil).

%% An empty map as nil, so the boolean-join consumers (all nil-guarded) skip their per-branch lookups.
xa_be_x64_map_or_nil(M) ->
    case (al_len(M) =:= 0) of
        true -> nil;
        false -> M
    end.

%% xa-be-x64-ra-remat with the raw leaf call clobbers narrowed by `ipra-m` (callee name -> clobbered GPR mask) and
%% optional `fn-lbl-map` for exact self-tailcall label resolution. A function holding a dual-width AVX2 select
%% (xa-air-opt-lv-avx2-p) whose allocation leaves a 256-bit instruction without a register-resident lowering (the fast
%% allocator, or xa-be-x64-wide-unlowered-p: a spilled vector, or a load / store whose base and offset both spilled) is
%% allocated again with every select sent to its 128-bit arm (xa-air-opt-lv-avx2-strip-fn), so it never fails to
%% compile.
xa_be_x64_ra_remat_ipra(AirFn00, FastRaP, CheckP, Target, NogcFns, IpraM, FnLblMap) ->
    Dual = xa_air_opt_lv_avx2_p(AirFn00),
    R = case (al_truthy(Dual) andalso al_truthy(FastRaP)) of
        true -> nil;
        false -> xa_be_x64_ra_remat_core(AirFn00, FastRaP, CheckP, Target, NogcFns, IpraM, FnLblMap)
    end,
    case (al_truthy(Dual) andalso
        ((R =:= nil orelse R =:= []) orelse
            al_truthy(xa_be_x64_wide_unlowered_p(
                al_nth(0, R),
                al_nth(1, al_nth(1, R)),
                xa_air_ra_res_loc_map(al_nth(2, R))
            )))) of
        true ->
            xa_be_x64_ra_remat_core(
                xa_air_opt_lv_avx2_strip_fn(AirFn00),
                FastRaP,
                CheckP,
                Target,
                NogcFns,
                IpraM,
                FnLblMap
            );
        false -> R
    end.

%% Collect all `val` function parameter names of `params` (candidates whose tag witness may be elided or split).
xa_be_x64_r1w_fix_params(Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            P = al_car(Params),
            Nm = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            xa_be_x64_r1w_fix_params(
                al_cdr(Params),
                case (Ty =:= "val") of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

%% Scan `blocks[b..nb)` for bit 1 = any call/alloc/wb (`xa-air-l-r1w-calls-p`), bit 2 = any `tag0` `l.fix.word`.
xa_be_x64_r1w_pneed_insts(Insts, I, N, Mask) ->
    case ((I >= N) orelse (Mask =:= 3)) of
        true -> Mask;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            M1 = case al_truthy(xa_air_l_r1w_call_ins_p(Ins)) of
                true -> (Mask bor 1);
                false -> Mask
            end,
            M2 = case ((Op =:= "l.fix.word") andalso al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(Ins), "tag0"))) of
                true -> (M1 bor 2);
                false -> M1
            end,
            xa_be_x64_r1w_pneed_insts(Insts, al_wrap((I + 1)), N, M2)
    end.

%% True when `blocks[b..nb)` contains both a call/alloc safepoint and a `tag0` `l.fix.word`.
xa_be_x64_r1w_pneed_p(Blocks, B, Nb, Mask) ->
    case (Mask =:= 3) of
        true -> true;
        false -> case (B >= Nb) of
            true -> nil;
            false -> Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_be_x64_r1w_pneed_p(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_be_x64_r1w_pneed_insts(Insts, 0, al_len(Insts), Mask)
            )
        end
    end.

%% True when `op` is a pure non-branching op that cannot split a MIR basic block between `l.val.bits` and `l.and`.
% local
xa_be_x64_r1w_guard_safe_op_p(Op) ->
    ((Op =:= "l.val.bits") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge") orelse
        (Op =:= "l.ult") orelse
        (Op =:= "l.ule") orelse
        (Op =:= "l.ugt") orelse
        (Op =:= "l.uge") orelse
        (Op =:= "l.load") orelse
        (Op =:= "l.loadx") orelse
        (Op =:= "l.store") orelse
        (Op =:= "l.storex") orelse
        (Op =:= "h.const")).

%% Extract variable name `v` from 2-arg commutative `(op (var v) (imm-i k))` or `(op (imm-i k) (var v))`, else nil.
% local
xa_be_x64_r1w_var_imm_eq(As, K) ->
    case (not ((is_list(As) andalso As =/= []) andalso
        al_pairp(al_cdr(As)) andalso
        al_null(al_cdr(al_cdr(As))))) of
        true -> nil;
        false ->
            A0 = al_nth(0, As),
            A1 = al_nth(1, As),
            case ((xa_air_v_op_tag(A0) =:= var) andalso
                (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(A1) =:= K)) of
                true -> xa_air_v_op_arg1(A0);
                false -> case ((xa_air_v_op_tag(A1) =:= var) andalso
                    (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(A0) =:= K)) of
                    true -> xa_air_v_op_arg1(A1);
                    false -> nil
                end
            end
    end.

%% Scan `insts[i..end)` collecting in-block `(l.val.bits v)` definitions for any `val` variable `v`,
%% resetting whenever a MIR-block-splitting or unsafe op intervenes.
% local
xa_be_x64_r1w_blk_bits(Insts, I, End, BitsM) ->
    case (I >= End) of
        true -> BitsM;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case (not al_truthy(xa_be_x64_r1w_guard_safe_op_p(Op))) of
                true -> xa_be_x64_r1w_blk_bits(Insts, al_wrap((I + 1)), End, #{});
                false -> case ((Op =:= "l.val.bits") andalso
                    (is_list(Ds) andalso Ds =/= []) andalso
                    al_null(al_cdr(Ds)) andalso
                    (is_list(As) andalso As =/= []) andalso
                    al_null(al_cdr(As)) andalso
                    (xa_air_v_op_tag(al_car(As)) =:= var)) of
                    true -> xa_be_x64_r1w_blk_bits(
                        Insts,
                        al_wrap((I + 1)),
                        End,
                        al_put(BitsM, xa_air_v_dst_name(al_car(Ds)), xa_air_v_op_arg1(al_car(As)))
                    );
                    false -> xa_be_x64_r1w_blk_bits(Insts, al_wrap((I + 1)), End, BitsM)
                end
            end
    end.

%% Record `pos` under every GPR register saved to a non-GC raw slot in one CSP save pair list.
% local
xa_be_x64_r1w_csp_raw_pairs(Pos, Pairs, M) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> M;
        false ->
            Sv = al_car(Pairs),
            Rl = al_nth(0, Sv),
            Sl = al_nth(1, Sv),
            xa_be_x64_r1w_csp_raw_pairs(
                Pos,
                al_cdr(Pairs),
                case (al_truthy(xa_air_ra_raw_slot_p(Sl)) andalso is_list(Rl)) of
                    true -> al_put(M, Rl, al_cons(Pos, maps:get(Rl, M, nil)));
                    false -> M
                end
            )
    end.

%% Build `reg -> descending raw-CSP pos list` across RA `save-plan` (which is in ascending pos order).
% local
xa_be_x64_r1w_csp_raw_pos(Plan, M) ->
    case (Plan =:= nil orelse Plan =:= []) of
        true -> M;
        false ->
            Ent = al_car(Plan),
            xa_be_x64_r1w_csp_raw_pos(al_cdr(Plan), xa_be_x64_r1w_csp_raw_pairs(al_car(Ent), al_cdr(Ent), M))
    end.

%% Reverse every position list in `reg -> pos-list` map `m` so each list is ascending for `xa-air-ra-ranges-keep-across`.
% local
xa_be_x64_r1w_rev_pos_m(Ks, M, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_be_x64_r1w_rev_pos_m(
                al_cdr(Ks),
                M,
                al_put(Acc, al_car(Ks), lists:reverse(maps:get(al_car(Ks), M, nil)))
            )
    end.

%% Collect exact vreg IDs whose live ranges actually cross a CSP position where their assigned GPR is raw-saved.
% local
xa_be_x64_r1w_csp_raw_vids_loop(Ivs, LocMap, RposM, Acc) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> Acc;
        false ->
            Iv = al_car(Ivs),
            Vid = al_at(Iv, 0),
            Loc = maps:get(Vid, LocMap, nil),
            Ps = case is_list(Loc) of
                true -> maps:get(Loc, RposM, nil);
                false -> nil
            end,
            Hit = ((is_list(Ps) andalso Ps =/= []) andalso
                al_pairp(xa_air_ra_ranges_keep_across(Ps, xa_air_ra_iv_ranges(Iv), nil))),
            xa_be_x64_r1w_csp_raw_vids_loop(
                al_cdr(Ivs),
                LocMap,
                RposM,
                case al_truthy(Hit) of
                    true -> al_put(Acc, Vid, true);
                    false -> Acc
                end
            )
    end.

%% Compute the set of vreg IDs live across at least one CSP raw-slot save of their assigned GPR.
% local
xa_be_x64_r1w_csp_raw_vids(Ra, LocMap) ->
    Plan = xa_air_ra_res_save_plan(Ra),
    case (Plan =:= nil orelse Plan =:= []) of
        true -> #{};
        false ->
            Rpm0 = xa_be_x64_r1w_csp_raw_pos(Plan, #{}),
            case (al_len(Rpm0) =:= 0) of
                true -> #{};
                false ->
                    Rpm = xa_be_x64_r1w_rev_pos_m(maps:keys(Rpm0), Rpm0, #{}),
                    Ivi = xa_air_ra_res_ivinfo(Ra),
                    case (Ivi =:= nil orelse Ivi =:= []) of
                        true -> #{};
                        false -> xa_be_x64_r1w_csp_raw_vids_loop(xa_air_ra_ivinfo_ivs(Ivi), LocMap, Rpm, #{})
                    end
            end
    end.

%% True when SSA name `vn` is spilled to a non-GC raw stack slot (which can become raw `vkind = 2` via slot sharing/merges).
%% Note: paired straight-line CSP raw save/restore of a non-raw `vkind in {1, 3}, nfx = 0` GPR clears `rslots[off]` before
%% the cold call and reloads `vkind = 3, nfx = 0` (still R1-safe), losing only `aux.dec` (blocked via `raw-vids` below).
% local
xa_be_x64_r1w_raw_spilled_p(Vn, Vmap, LocMap) ->
    Vid = xa_air_ra_vmap_get(Vmap, Vn),
    Loc = case (Vid =:= nil orelse Vid =:= []) of
        true -> nil;
        false -> maps:get(Vid, LocMap, nil)
    end,
    case (not (Loc =:= nil orelse Loc =:= [])) of
        true ->
            xa_air_ra_raw_slot_p(Loc);
        false -> nil
    end.

%% True when SSA name `vn` is assigned a GPR (not a stack slot).
% local
xa_be_x64_r1w_gpr_clean_p(Vn, Vmap, LocMap) ->
    Vid = xa_air_ra_vmap_get(Vmap, Vn),
    Loc = case (Vid =:= nil orelse Vid =:= []) of
        true -> nil;
        false -> maps:get(Vid, LocMap, nil)
    end,
    is_list(Loc).

%% True when SSA name `vn` is assigned a GPR in `rax..r11` (tracked by MIR `aux.dec`, bits 48..59) and not live across
%% any CSP raw-slot save (which clobbers `aux.dec` across the cold call).
% local
xa_be_x64_r1w_dec_reg_p(Vn, Vmap, LocMap, RawVids) ->
    Vid = xa_air_ra_vmap_get(Vmap, Vn),
    Loc = case (Vid =:= nil orelse Vid =:= []) of
        true -> nil;
        false -> maps:get(Vid, LocMap, nil)
    end,
    (is_list(Loc) andalso
        (not maps:is_key(Vid, RawVids)) andalso
        (not (Loc =:= "r12")) andalso
        (not (Loc =:= "r13")) andalso
        (not (Loc =:= "r14")) andalso
        (not (Loc =:= "r15")) andalso
        (not (Loc =:= "rsp")) andalso
        (not (Loc =:= "rbp"))).

%% Match a block's fused MIR fixnum tag-guard exit (`[(l.or b0 b1)] (l.and x 7) (l.eq/l.ne m 0) (br c T F)`),
%% returning `(cons checked-succ-bid guarded-ssa-names)` bound strictly to the checked branch polarity, else nil.
%% Credits `xname` (in GPR, always refined to `vkind=1, aux.fx=1, nfx=0` by `xav-fx-guard-mask`), and credits its
%% `val` source `p` only when `p` is an immutable entry param (block 0 has no back-edge, so `nfx=0` even in a
%% `gc-slot`) or GPR-resident (`vid(r_x)==vid(r_p)`).
% local
xa_be_x64_r1w_blk_guard(Blk, Blocks, Blkidx, Pm0, Ucm, Vmap, LocMap) ->
    Tm = xa_air_blk_term(Blk),
    Ta = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    Insts = xa_air_blk_insts(Blk),
    Ni = al_len(Insts),
    case (not ((Ni >= 2) andalso
        (not (Tm =:= nil orelse Tm =:= [])) andalso
        (al_str(xa_air_term_op(Tm)) =:= "br") andalso
        al_null(xa_air_term_attrs(Tm)) andalso
        (xa_list_len(Ta) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, Ta)) =:= 'blk-ref') andalso
        (xa_air_v_op_tag(al_nth(2, Ta)) =:= 'blk-ref'))) of
        true -> nil;
        false ->
            Cname = xa_air_v_op_arg1(al_nth(0, Ta)),
            Tref = al_nth(1, Ta),
            Fref = al_nth(2, Ta),
            Tnm = xa_air_v_op_arg1(Tref),
            Fnm = xa_air_v_op_arg1(Fref),
            Tid = maps:get(Tnm, Blkidx, nil),
            Fid = maps:get(Fnm, Blkidx, nil),
            LastIns = al_at(Insts, al_wrap((Ni - 1))),
            Lop = al_str(xa_air_inst_op(LastIns)),
            Lds = xa_air_inst_dsts(LastIns),
            Mname = case (((Lop =:= "l.eq") orelse (Lop =:= "l.ne")) andalso
                (is_list(Lds) andalso Lds =/= []) andalso
                al_null(al_cdr(Lds)) andalso
                (xa_air_v_dst_name(al_car(Lds)) =:= Cname) andalso
                (xa_be_x64_use_cnt(Ucm, Cname) =:= 1)) of
                true -> xa_be_x64_r1w_var_imm_eq(xa_air_inst_args(LastIns), 0);
                false -> nil
            end,
            SuccId = case (Mname =:= nil orelse Mname =:= []) of
                true -> -1;
                false -> case (Lop =:= "l.eq") of
                    true -> Tid;
                    false -> Fid
                end
            end,
            SuccRef = case (Lop =:= "l.eq") of
                true -> Tref;
                false -> Fref
            end,
            case ((Mname =:= nil orelse Mname =:= []) orelse
                (not is_number(Tid)) orelse
                (not is_number(Fid)) orelse
                (Tid =:= Fid) orelse
                (not is_number(SuccId)) orelse
                (SuccId =< 0) orelse
                (not al_null(al_nth(2, SuccRef))) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, SuccId)), "handler")) orelse
                (not (xa_be_x64_use_cnt(Ucm, Mname) =:= 1))) of
                true -> nil;
                false ->
                    PrevIns = al_at(Insts, al_wrap((Ni - 2))),
                    Pop = al_str(xa_air_inst_op(PrevIns)),
                    Pds = xa_air_inst_dsts(PrevIns),
                    Xname = case ((Pop =:= "l.and") andalso
                        (is_list(Pds) andalso Pds =/= []) andalso
                        al_null(al_cdr(Pds)) andalso
                        (xa_air_v_dst_name(al_car(Pds)) =:= Mname) andalso
                        (al_str(xa_air_v_param_type(al_car(Pds))) =:= "i64")) of
                        true -> xa_be_x64_r1w_var_imm_eq(xa_air_inst_args(PrevIns), 7);
                        false -> nil
                    end,
                    case (Xname =:= nil orelse Xname =:= []) of
                        true -> nil;
                        false ->
                            Bm2 = xa_be_x64_r1w_blk_bits(Insts, 0, al_wrap((Ni - 2)), #{}),
                            case maps:is_key(Xname, Bm2) of
                                true -> P = maps:get(Xname, Bm2, nil),
                                case al_truthy(xa_be_x64_r1w_gpr_clean_p(Xname, Vmap, LocMap)) of
                                    true ->
                                        POk = case (not al_truthy(xa_be_x64_r1w_raw_spilled_p(P, Vmap, LocMap))) of
                                            true ->
                                                case maps:is_key(P, Pm0) of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        xa_be_x64_r1w_gpr_clean_p(P, Vmap, LocMap)
                                                end;
                                            false -> nil
                                        end,
                                        al_cons(SuccId, case al_truthy(POk) of
    true -> [P, Xname];
    false -> [Xname]
end);
                                    false -> nil
                                end;
                                false -> case (Ni < 3) of
                                    true -> nil;
                                    false -> Ins3 = al_at(Insts, al_wrap((Ni - 3))),
                                    Op3 = al_str(xa_air_inst_op(Ins3)),
                                    Ds3 = xa_air_inst_dsts(Ins3),
                                    As3 = xa_air_inst_args(Ins3),
                                    case (not ((Op3 =:= "l.or") andalso
                                        (is_list(Ds3) andalso Ds3 =/= []) andalso
                                        al_null(al_cdr(Ds3)) andalso
                                        (xa_air_v_dst_name(al_car(Ds3)) =:= Xname) andalso
                                        (xa_be_x64_use_cnt(Ucm, Xname) =:= 1) andalso
                                        (is_list(As3) andalso As3 =/= []) andalso
                                        al_pairp(al_cdr(As3)) andalso
                                        al_null(al_cdr(al_cdr(As3))) andalso
                                        (xa_air_v_op_tag(al_nth(0, As3)) =:= var) andalso
                                        (xa_air_v_op_tag(al_nth(1, As3)) =:= var))) of
                                        true -> nil;
                                        false ->
                                            B0 = xa_air_v_op_arg1(al_nth(0, As3)),
                                            B1 = xa_air_v_op_arg1(al_nth(1, As3)),
                                            Bm3 = xa_be_x64_r1w_blk_bits(Insts, 0, al_wrap((Ni - 3)), #{}),
                                            case (maps:is_key(B0, Bm3) andalso
                                                maps:is_key(B1, Bm3) andalso
                                                al_truthy(xa_be_x64_r1w_gpr_clean_p(Xname, Vmap, LocMap)) andalso
                                                al_truthy(xa_be_x64_r1w_gpr_clean_p(B0, Vmap, LocMap)) andalso
                                                al_truthy(xa_be_x64_r1w_gpr_clean_p(B1, Vmap, LocMap))) of
                                                true ->
                                                    P0 = maps:get(B0, Bm3, nil),
                                                    P1 = maps:get(B1, Bm3, nil),
                                                    G0 = [B0, B1],
                                                    G1 = case ((not al_truthy(xa_be_x64_r1w_raw_spilled_p(P0, Vmap, LocMap))) andalso
                                                        (maps:is_key(P0, Pm0) orelse al_truthy(xa_be_x64_r1w_gpr_clean_p(P0, Vmap, LocMap)))) of
                                                        true -> al_cons(P0, G0);
                                                        false -> G0
                                                    end,
                                                    G2 = case ((not al_truthy(xa_be_x64_r1w_raw_spilled_p(P1, Vmap, LocMap))) andalso
                                                        (maps:is_key(P1, Pm0) orelse al_truthy(xa_be_x64_r1w_gpr_clean_p(P1, Vmap, LocMap)))) of
                                                        true -> al_cons(P1, G1);
                                                        false -> G1
                                                    end,
                                                    al_cons(SuccId, G2);
                                                false -> nil
                                            end
                                    end
                                end
                            end
                    end
            end
    end.

%% Precompute `xa-be-x64-r1w-blk-guard` for every block `0..nb-1` into a vector.
% local
xa_be_x64_r1w_all_guards(Blocks, B, Nb, Blkidx, Pm0, Ucm, Vmap, LocMap, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_be_x64_r1w_all_guards(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                Pm0,
                Ucm,
                Vmap,
                LocMap,
                al_cons(xa_be_x64_r1w_blk_guard(al_at(Blocks, B), Blocks, Blkidx, Pm0, Ucm, Vmap, LocMap), Acc)
            )
    end.

%% Intersect map `m1` (whose keys are `ks`) with map `m2`.
% local
xa_be_x64_r1w_map_inter(Ks, M1, M2, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case maps:is_key(al_car(Ks), M2) of
            true -> xa_be_x64_r1w_map_inter(al_cdr(Ks), M1, M2, al_put(Acc, al_car(Ks), true));
            false -> xa_be_x64_r1w_map_inter(al_cdr(Ks), M1, M2, Acc)
        end
    end.

%% Guard fact map holding along edge `src -> dst` given `g-in` (`bid -> guard-map`) and `guards`.
% local
xa_be_x64_r1w_edge_guards(Src, Dst, GIn, Guards) ->
    Gb0 = maps:get(Src, GIn, nil),
    Gb = case (Gb0 =:= nil orelse Gb0 =:= []) of
        true -> #{};
        false -> Gb0
    end,
    Gd = al_at(Guards, Src),
    case ((not (Gd =:= nil orelse Gd =:= [])) andalso (Dst =:= al_car(Gd))) of
        true -> xa_obj_x64_str_set(al_cdr(Gd), Gb);
        false -> Gb
    end.

%% Propagate guard facts from block `b` across its terminator target operands `ops` into `g-in`, returning `(g-in . chg)`.
% local
xa_be_x64_r1w_gf_edges(B, Ops, Blocks, Blkidx, Guards, GIn, Chg) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(GIn, Chg);
        false ->
            A = al_car(Ops),
            Br = case (xa_air_v_op_tag(A) =:= 'blk-ref') of
                true -> A;
                false -> case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                    true -> al_nth(2, A);
                    false -> nil
                end
            end,
            Sid = case (Br =:= nil orelse Br =:= []) of
                true -> nil;
                false -> maps:get(xa_air_v_op_arg1(Br), Blkidx, nil)
            end,
            case ((not is_number(Sid)) orelse
                (Sid =< 0) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, Sid)), "handler"))) of
                true -> xa_be_x64_r1w_gf_edges(B, al_cdr(Ops), Blocks, Blkidx, Guards, GIn, Chg);
                false ->
                    Eg = xa_be_x64_r1w_edge_guards(B, Sid, GIn, Guards),
                    Cur = maps:get(Sid, GIn, nil),
                    case (Cur =:= nil orelse Cur =:= []) of
                        true -> xa_be_x64_r1w_gf_edges(B, al_cdr(Ops), Blocks, Blkidx, Guards, al_put(GIn, Sid, Eg), true);
                        false ->
                            Inter = xa_be_x64_r1w_map_inter(maps:keys(Cur), Cur, Eg, #{}),
                            case (al_len(Inter) < al_len(Cur)) of
                                true -> xa_be_x64_r1w_gf_edges(B, al_cdr(Ops), Blocks, Blkidx, Guards, al_put(GIn, Sid, Inter), true);
                                false -> xa_be_x64_r1w_gf_edges(B, al_cdr(Ops), Blocks, Blkidx, Guards, GIn, Chg)
                            end
                    end
            end
    end.

%% One forward intersection sweep of guard facts across `blocks[b..nb)`.
% local
xa_be_x64_r1w_gf_sweep(Blocks, B, Nb, Blkidx, Guards, GIn, Chg) ->
    case (B >= Nb) of
        true -> al_cons(GIn, Chg);
        false -> case (not maps:is_key(B, GIn)) of
            true -> xa_be_x64_r1w_gf_sweep(Blocks, al_wrap((B + 1)), Nb, Blkidx, Guards, GIn, Chg);
            false -> Tm = xa_air_blk_term(al_at(Blocks, B)),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_be_x64_r1w_gf_sweep(Blocks, al_wrap((B + 1)), Nb, Blkidx, Guards, GIn, Chg);
                false ->
                    R = xa_be_x64_r1w_gf_edges(B, xa_air_term_args(Tm), Blocks, Blkidx, Guards, GIn, Chg),
                    xa_be_x64_r1w_gf_sweep(Blocks, al_wrap((B + 1)), Nb, Blkidx, Guards, al_car(R), al_cdr(R))
            end
        end
    end.

%% Compute greatest-fixpoint forward intersection guard facts `g-in` (`bid -> guard-map`; empty on block 0, handlers,
%% and unreachable/unguarded paths).
% local
xa_be_x64_r1w_guard_flow_loop(Blocks, Nb, Blkidx, Guards, GIn) ->
    R = xa_be_x64_r1w_gf_sweep(Blocks, 0, Nb, Blkidx, Guards, GIn, nil),
    case al_truthy(al_cdr(R)) of
        true -> xa_be_x64_r1w_guard_flow_loop(Blocks, Nb, Blkidx, Guards, al_car(R));
        false -> al_car(R)
    end.

%% Seed empty guard facts for every `handler` block in `blocks[b..nb)` (entered by implicit `h.catch.enter` edges).
% local
xa_be_x64_r1w_gf_seed_handlers(Blocks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, B)), "handler")) of
            true -> xa_be_x64_r1w_gf_seed_handlers(Blocks, al_wrap((B + 1)), Nb, al_put(M, B, #{}));
            false -> xa_be_x64_r1w_gf_seed_handlers(Blocks, al_wrap((B + 1)), Nb, M)
        end
    end.

%% Initialize `g-in` (block 0 and every handler -> `(map)`) and solve forward intersection guard flow.
% local
xa_be_x64_r1w_guard_flow(Blocks, Nb, Blkidx, Guards) ->
    xa_be_x64_r1w_guard_flow_loop(
        Blocks,
        Nb,
        Blkidx,
        Guards,
        xa_be_x64_r1w_gf_seed_handlers(Blocks, 0, Nb, al_put(#{}, 0, #{}))
    ).

%% True when `op` is `l.mul`/`l.mul.ovf` with an immediate multiple of 8 (proves `aux.fx = 1` in MIR `imul-rri`/`imul-rr`).
% local
xa_be_x64_r1w_mul8_p(Op, Args) ->
    (((Op =:= "l.mul") orelse (Op =:= "l.mul.ovf")) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        (((xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-i') andalso
                is_number(xa_air_v_op_arg1(al_nth(0, Args))) andalso
                (not is_float(xa_air_v_op_arg1(al_nth(0, Args)))) andalso
                (al_mod(xa_air_v_op_arg1(al_nth(0, Args)), 8) == 0)) orelse
            ((xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                is_number(xa_air_v_op_arg1(al_nth(1, Args))) andalso
                (not is_float(xa_air_v_op_arg1(al_nth(1, Args)))) andalso
                (al_mod(xa_air_v_op_arg1(al_nth(1, Args)), 8) == 0)))).

%% True when `ins` proves low-3-bits-zero `aux.fx = 1` unconditionally in x86-64 MIR (`l.and %8==0`, `l.shl >=3`,
%% or `l.mul`/`l.mul.ovf` by an immediate multiple of 8).
% local
xa_be_x64_r1w_clears_x64_p(Ins) ->
    case xa_air_l_r1w_clears_p(Ins) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_x64_r1w_mul8_p(al_str(xa_air_inst_op(Ins)), xa_air_inst_args(Ins))
    end.

%% True when operand `a` is an immediate multiple of 8 or a var proven `vkind = 1, nfx = 0` in `ok-i64` or block guard `gb`.
% local
xa_be_x64_r1w_vk1_arg_p(A, OkI64, Gb) ->
    Tg = xa_air_v_op_tag(A),
    case (Tg =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(A),
        (is_number(K) andalso (not is_float(K)) andalso (al_mod(K, 8) == 0));
        false -> case (Tg =:= var) of
            true -> V = xa_air_v_op_arg1(A),
            (maps:is_key(V, OkI64) orelse maps:is_key(V, Gb));
            false -> nil
        end
    end.

%% Collect `val` function parameter names whose ABI entry `vkind` is `1` (strictly the first 6 GPR ABI slots, excluding
%% `f64`/`f32` XMM params; params 7+ load from `gs:[512..]` with `vkind = 3` and require a bound dominated fixnum guard).
% local
xa_be_x64_r1w_entry_vk1_vals(Params, GprI, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            P = al_car(Params),
            Nm = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            IsFp = ((Ty =:= "f64") orelse (Ty =:= "f32")),
            NextG = case al_truthy(IsFp) of
                true -> GprI;
                false -> al_wrap((GprI + 1))
            end,
            Ok = ((Ty =:= "val") andalso (GprI < 6)),
            xa_be_x64_r1w_entry_vk1_vals(
                al_cdr(Params),
                NextG,
                case al_truthy(Ok) of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

%% True when `a` is an `'imm-i` operand fitting in a signed 32-bit x86-64 `imm32` (for `imul-rri` op 77).
% local
xa_be_x64_r1w_imm32_p(A) ->
    case (xa_air_v_op_tag(A) =:= 'imm-i') of
        true ->
            begin
                K = xa_air_v_op_arg1(A),
                (is_number(K) andalso (not is_float(K)) andalso (K >= -2147483648) andalso (K =< 2147483647))
            end;
        false -> nil
    end.

%% True when `i64` instruction `ins` preserves `vkind = 1, nfx = 0` in x86-64 MIR (`xav-amir-update-vkind`) given
%% `ok-val`, `ok-i64`, block guard map `gb`, and in-block decoded-fixnum (`sar 3` in `rax..r11`) map `dec-m`.
% local
xa_be_x64_r1w_preserves_vk1_p(Ins, OkVal, OkI64, Gb, DecM) ->
    Op = al_str(xa_air_inst_op(Ins)),
    As = xa_air_inst_args(Ins),
    case al_truthy(xa_be_x64_r1w_clears_x64_p(Ins)) of
        true -> true;
        false -> case (Op =:= "l.val.bits") of
            true -> case (is_list(As) andalso As =/= []) of
                true ->
                    case (xa_air_v_op_tag(al_car(As)) =:= var) of
                        true ->
                            begin
                                V = xa_air_v_op_arg1(al_car(As)),
                                (maps:is_key(V, OkVal) orelse maps:is_key(V, Gb))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case ((Op =:= "l.add") orelse
                (Op =:= "l.sub") orelse
                (Op =:= "l.or") orelse
                (Op =:= "l.xor") orelse
                (Op =:= "l.and") orelse
                (Op =:= "l.add.ovf") orelse
                (Op =:= "l.sub.ovf")) of
                true -> case (is_list(As) andalso As =/= []) of
                    true ->
                        case al_pairp(al_cdr(As)) of
                            true ->
                                case al_truthy(xa_be_x64_r1w_vk1_arg_p(al_nth(0, As), OkI64, Gb)) of
                                    true ->
                                        xa_be_x64_r1w_vk1_arg_p(al_nth(1, As), OkI64, Gb);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case ((Op =:= "l.shl") andalso
                    (is_list(As) andalso As =/= []) andalso
                    al_pairp(al_cdr(As)) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    al_truthy(xa_be_x64_r1w_vk1_arg_p(al_nth(0, As), OkI64, Gb))) of
                    true -> true;
                    false -> case (((Op =:= "l.mul") orelse (Op =:= "l.mul.ovf")) andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_pairp(al_cdr(As))) of
                        true -> A0 = al_nth(0, As),
                        A1 = al_nth(1, As),
                        case case al_truthy(xa_be_x64_r1w_vk1_arg_p(A0, OkI64, Gb)) of
                            true ->
                                xa_be_x64_r1w_vk1_arg_p(A1, OkI64, Gb);
                            false -> nil
                        end of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case case al_truthy(xa_be_x64_r1w_vk1_arg_p(A0, OkI64, Gb)) of
                                    true ->
                                        xa_be_x64_r1w_imm32_p(A1);
                                    false -> nil
                                end of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case case (Op =:= "l.mul") of
                                            true ->
                                                case al_truthy(xa_be_x64_r1w_vk1_arg_p(A1, OkI64, Gb)) of
                                                    true ->
                                                        xa_be_x64_r1w_imm32_p(A0);
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end of
                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                            _ ->
                                                case case al_truthy(xa_be_x64_r1w_vk1_arg_p(A0, OkI64, Gb)) of
                                                    true ->
                                                        ((xa_air_v_op_tag(A1) =:= var) andalso maps:is_key(xa_air_v_op_arg1(A1), DecM));
                                                    false -> nil
                                                end of
                                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                    _ ->
                                                        case al_truthy(xa_be_x64_r1w_vk1_arg_p(A1, OkI64, Gb)) of
                                                            true ->
                                                                ((xa_air_v_op_tag(A0) =:= var) andalso maps:is_key(xa_air_v_op_arg1(A0), DecM));
                                                            false -> nil
                                                        end
                                                end
                                        end
                                end
                        end;
                        false -> case ((Op =:= "l.select") andalso (xa_list_len(As) >= 3)) of
                            true -> case al_truthy(xa_be_x64_r1w_vk1_arg_p(al_nth(1, As), OkI64, Gb)) of
                                true ->
                                    xa_be_x64_r1w_vk1_arg_p(al_nth(2, As), OkI64, Gb);
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Strict positive allowlist of runtime helpers proven disjoint from both `xav-rt-i64-unbox-p` and `xav-rt-nonfx-ret-p`
%% AND never inline-expanded by `xa-be-x64-emit-call-rt` (`src/xa_be_x64_isel_a2.aln`, which only inlines
%% `rt_w1d_{in_nursery,vec_writable,hash_seed}`), so every allowlisted site emits `(9 rt-name)` and `xav-amir-call-post-st`
%% unconditionally assigns `vkind = 1, nfx = 0` to its `"val"` return in `rax`.
% local
xa_be_x64_r1w_rt_vk1_p(Tgt) ->
    case is_list(Tgt) of
        true ->
            case Tgt of
                AlCase_1 when AlCase_1 =:= "rt_b_bytes_skip_ws"; AlCase_1 =:= "rt_b_bytes_scan_atom"; AlCase_1 =:= "rt_b_bytes_find_byte"; AlCase_1 =:= "rt_b_bytes_find_byte_in"; AlCase_1 =:= "rt_b_bytes_find_html_special"; AlCase_1 =:= "rt_b_len"; AlCase_1 =:= "rt_b_vec_len"; AlCase_1 =:= "rt_b_str_len"; AlCase_1 =:= "rt_b_map_len"; AlCase_1 =:= "rt_b_at"; AlCase_1 =:= "rt_b_vec_ref"; AlCase_1 =:= "rt_b_car"; AlCase_1 =:= "rt_b_cdr"; AlCase_1 =:= "rt_b_nth"; AlCase_1 =:= "rt_b_map_get"; AlCase_1 =:= "rt_b_map_get_id_sub"; AlCase_1 =:= "rt_b_map_get_sym_raw"; AlCase_1 =:= "rt_b_map_has_sym_raw"; AlCase_1 =:= "rt_b_map_get_str_sub"; AlCase_1 =:= "rt_add2"; AlCase_1 =:= "rt_sub2"; AlCase_1 =:= "rt_mul2"; AlCase_1 =:= "rt_div2"; AlCase_1 =:= "rt_mod2"; AlCase_1 =:= "rt_neg"; AlCase_1 =:= "rt_add2_fold"; AlCase_1 =:= "rt_sub2_fold"; AlCase_1 =:= "rt_mul2_fold"; AlCase_1 =:= "rt_i64_to_val"; AlCase_1 =:= "rt_u64_to_val"; AlCase_1 =:= "rt_str_range_to_sym"; AlCase_1 =:= "rt_str_range_to_str" -> true;
                _ -> nil
            end;
        false -> nil
    end.

%% True when string `s` ends with `"$f64"` (f64-ABI callee whose `ret-vk` is raw `2` in `xav-amir-call-post-st`).
% local
xa_be_x64_r1w_f64abi_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) >= 4) of
                true ->
                    string_eq_at(S, al_wrap((al_len(S) - 4)), "$f64");
                false -> nil
            end;
        false -> nil
    end.

%% True when `tgt` is in the caller's `ipra-m` map (IPRA call where `rdx/rcx/r8` do not receive `vkind = 1` in IRV).
% local
xa_be_x64_r1w_ipra_tgt_p(Tgt, IpraM) ->
    (is_list(Tgt) andalso (not (IpraM =:= nil orelse IpraM =:= [])) andalso maps:is_key(Tgt, IpraM)).

%% Seed all leading `"val"` destinations `0..3` of a non-IPRA, non-`$f64` `mv-exact` direct user call into `ok-val`
%% (`rax/rdx/rcx/r8` all receive `vkind = 1, nfx = 0` in `xav-amir-call-post-st` without `mov $7` / `cmovge`).
% local
xa_be_x64_r1w_seed_mv_vals(Ds, Idx, OkVal) ->
    case ((Ds =:= nil orelse Ds =:= []) orelse (Idx >= 4)) of
        true -> OkVal;
        false ->
            D = al_car(Ds),
            case (al_str(xa_air_v_param_type(D)) =:= "val") of
                true ->
                    xa_be_x64_r1w_seed_mv_vals(
                        al_cdr(Ds),
                        al_wrap((Idx + 1)),
                        al_put(OkVal, xa_air_v_dst_name(D), true)
                    );
                false -> OkVal
            end
    end.

%% True when `ins` is a `call`/`call.u`/`call.clo`/`call.rt` whose `"val"` dst in `rax` unconditionally gets `vkind = 1, nfx = 0`.
% local
xa_be_x64_r1w_call_vk1_p(Op, As, IpraM) ->
    case (Op =:= "call.clo") of
        true -> true;
        false -> case ((Op =:= "call") orelse (Op =:= "call.u")) of
            true -> Tgt = case (is_list(As) andalso As =/= []) of
                true -> xa_air_v_callee_name(As);
                false -> nil
            end,
            (is_list(Tgt) andalso
                (not al_truthy(xa_be_x64_r1w_f64abi_p(Tgt))) andalso
                ((not al_truthy(xa_be_x64_r1w_ipra_tgt_p(Tgt, IpraM))) orelse
                    (not ((maps:get(Tgt, IpraM, nil) band 1) =:= 0))));
            false -> case (Op =:= "call.rt") of
                true -> Tgt_1 = case (is_list(As) andalso As =/= []) of
                    true -> xa_air_v_callee_name(As);
                    false -> nil
                end,
                case al_truthy(xa_be_x64_r1w_rt_vk1_p(Tgt_1)) of
                    true ->
                        ((not al_truthy(xa_be_x64_r1w_ipra_tgt_p(Tgt_1, IpraM))) orelse
                            (not ((maps:get(Tgt_1, IpraM, nil) band 1) =:= 0)));
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% True when a multi-dst `mv-exact` direct call guarantees `vkind = 1, nfx = 0` on `rax/rdx/rcx/r8` in `xav-amir-call-post-st`.
% local
xa_be_x64_r1w_mv_call_vk1_p(Op, As, Attrs, IpraM) ->
    case ((Op =:= "call") orelse (Op =:= "call.u")) of
        true ->
            case (not al_null(xa_air_v_get_attr(Attrs, "mv-exact"))) of
                true ->
                    case (is_list(As) andalso As =/= []) of
                        true ->
                            begin
                                Tgt = xa_air_v_callee_name(As),
                                (is_list(Tgt) andalso
                                    (not (Tgt =:= "rt_b_funcall")) andalso
                                    (not al_truthy(xa_be_x64_r1w_f64abi_p(Tgt))) andalso
                                    (not al_truthy(xa_be_x64_r1w_ipra_tgt_p(Tgt, IpraM))))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Initialize optimistic greatest-fixpoint sets `(ok-val . ok-i64)` across `blocks[b..nb)` (excluding raw-spilled `i64`s
%% and BigInt `h.const` immediates outside 61-bit fixnum range, which lower to static `xbig_*` loads with `nfx = 1`).
% local
xa_be_x64_r1w_vk1_seed_insts(Insts, J, N, Vmap, LocMap, IpraM, OkVal, OkI64) ->
    case (J >= N) of
        true -> al_cons(OkVal, OkI64);
        false ->
            Ins = al_at(Insts, J),
            Ds = xa_air_inst_dsts(Ins),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D0 = case (is_list(Ds) andalso Ds =/= []) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Dt = case (is_list(Ds) andalso Ds =/= []) of
                true -> al_str(xa_air_v_param_type(al_car(Ds)));
                false -> ""
            end,
            Ov1 = case ((is_list(Ds) andalso Ds =/= []) andalso
                al_pairp(al_cdr(Ds)) andalso
                al_truthy(xa_be_x64_r1w_mv_call_vk1_p(Op, As, xa_air_inst_attrs(Ins), IpraM))) of
                true -> xa_be_x64_r1w_seed_mv_vals(Ds, 0, OkVal);
                false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                    (Dt =:= "val") andalso
                    (((Op =:= "h.const") andalso
                            (is_list(As) andalso As =/= []) andalso
                            (xa_air_v_op_tag(al_car(As)) =:= 'imm-i') andalso
                            al_truthy(begin
                                K = xa_air_v_op_arg1(al_car(As)),
                                case is_number(K) of
                                    true ->
                                        case (not is_float(K)) of true -> xa_be_x64_fixnum_fits(K); false -> nil end;
                                    false -> nil
                                end
                            end)) orelse
                        (Op =:= "l.fix.word") orelse
                        (Op =:= "l.select") orelse
                        (Op =:= "h.refine") orelse
                        (Op =:= "l.copy") orelse
                        al_truthy(xa_be_x64_r1w_call_vk1_p(Op, As, IpraM)))) of
                    true -> al_put(OkVal, D0, true);
                    false -> OkVal
                end
            end,
            Oi1 = case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (Dt =:= "i64") andalso
                (not al_truthy(xa_be_x64_r1w_raw_spilled_p(D0, Vmap, LocMap)))) of
                true -> al_put(OkI64, D0, true);
                false -> OkI64
            end,
            xa_be_x64_r1w_vk1_seed_insts(Insts, al_wrap((J + 1)), N, Vmap, LocMap, IpraM, Ov1, Oi1)
    end.

%% Seed non-entry block parameters into optimistic `(ok-val . ok-i64)` (excluding raw-spilled `i64` params).
% local
xa_be_x64_r1w_vk1_seed_ps(Ps, Vmap, LocMap, OkVal, OkI64) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(OkVal, OkI64);
        false ->
            P = al_car(Ps),
            Nm = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            Ov1 = case (Ty =:= "val") of
                true -> al_put(OkVal, Nm, true);
                false -> OkVal
            end,
            Oi1 = case ((Ty =:= "i64") andalso (not al_truthy(xa_be_x64_r1w_raw_spilled_p(Nm, Vmap, LocMap)))) of
                true -> al_put(OkI64, Nm, true);
                false -> OkI64
            end,
            xa_be_x64_r1w_vk1_seed_ps(al_cdr(Ps), Vmap, LocMap, Ov1, Oi1)
    end.

%% Seed optimistic `(ok-val . ok-i64)` across all `blocks[b..nb)` (never seeding entry or `handler` block params).
% local
xa_be_x64_r1w_vk1_seed_blks(Blocks, B, Nb, Vmap, LocMap, IpraM, OkVal, OkI64) ->
    case (B >= Nb) of
        true -> al_cons(OkVal, OkI64);
        false ->
            Blk = al_at(Blocks, B),
            R0 = case ((B > 0) andalso (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")))) of
                true -> xa_be_x64_r1w_vk1_seed_ps(xa_air_blk_params(Blk), Vmap, LocMap, OkVal, OkI64);
                false -> al_cons(OkVal, OkI64)
            end,
            Insts = xa_air_blk_insts(Blk),
            R1 = xa_be_x64_r1w_vk1_seed_insts(Insts, 0, al_len(Insts), Vmap, LocMap, IpraM, al_car(R0), al_cdr(R0)),
            xa_be_x64_r1w_vk1_seed_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Vmap,
                LocMap,
                IpraM,
                al_car(R1),
                al_cdr(R1)
            )
    end.

%% Prune any `ok-val` / `ok-i64` destination in `insts[j..n)` whose op no longer proves `vkind = 1, nfx = 0`.
%% Any `tag0` `l.fix.word` whose operand is in `tm0` always produces `vkind = 1, nfx = 0` in the emitted MIR: if its
%% operand stays in `ok-i64`/`gb` it inherits `vkind = 1, nfx = 0`, otherwise `strip-blks` strips `tag0` so it emits
%% `and -8` (which unconditionally produces `vkind = 1, nfx = 0`), preventing one cold raw spill from poisoning a loop.
% local
xa_be_x64_r1w_vk1_insts(Insts, J, N, Gb, Vmap, LocMap, RawRegs, Tm0, DecM, OkVal, OkI64) ->
    case (J >= N) of
        true -> al_cons(OkVal, OkI64);
        false ->
            Ins = al_at(Insts, J),
            Ds = xa_air_inst_dsts(Ins),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D0 = case (is_list(Ds) andalso Ds =/= []) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Dt = case (is_list(Ds) andalso Ds =/= []) of
                true -> al_str(xa_air_v_param_type(al_car(Ds)));
                false -> ""
            end,
            Ov1 = case ((D0 =:= nil orelse D0 =:= []) orelse (not (Dt =:= "val")) orelse (not maps:is_key(D0, OkVal))) of
                true -> OkVal;
                false -> case ((Op =:= "h.const") orelse
                    (Op =:= "call") orelse
                    (Op =:= "call.u") orelse
                    (Op =:= "call.clo") orelse
                    (Op =:= "call.rt")) of
                    true -> OkVal;
                    false -> case (Op =:= "l.fix.word") of
                        true -> case ((not al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(Ins), "tag0"))) orelse
                            ((is_list(As) andalso As =/= []) andalso
                                (al_truthy(xa_be_x64_r1w_vk1_arg_p(al_car(As), OkI64, Gb)) orelse
                                    ((xa_air_v_op_tag(al_car(As)) =:= var) andalso maps:is_key(xa_air_v_op_arg1(al_car(As)), Tm0))))) of
                            true -> OkVal;
                            false -> maps:remove(D0, OkVal)
                        end;
                        false -> case ((Op =:= "l.select") andalso (xa_list_len(As) >= 3)) of
                            true -> A1 = al_nth(1, As),
                            A2 = al_nth(2, As),
                            case ((xa_air_v_op_tag(A1) =:= var) andalso
                                al_truthy(begin
                                    V1 = xa_air_v_op_arg1(A1),
                                    (maps:is_key(V1, OkVal) orelse maps:is_key(V1, Gb))
                                end) andalso
                                (xa_air_v_op_tag(A2) =:= var) andalso
                                al_truthy(begin
                                    V2 = xa_air_v_op_arg1(A2),
                                    (maps:is_key(V2, OkVal) orelse maps:is_key(V2, Gb))
                                end)) of
                                true -> OkVal;
                                false -> maps:remove(D0, OkVal)
                            end;
                            false -> case ((Op =:= "h.refine") orelse (Op =:= "l.copy")) of
                                true -> case ((is_list(As) andalso As =/= []) andalso
                                    (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                                    al_truthy(begin
                                        V0 = xa_air_v_op_arg1(al_car(As)),
                                        (maps:is_key(V0, OkVal) orelse maps:is_key(V0, Gb))
                                    end)) of
                                    true -> OkVal;
                                    false -> maps:remove(D0, OkVal)
                                end;
                                false -> maps:remove(D0, OkVal)
                            end
                        end
                    end
                end
            end,
            Oi1 = case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (Dt =:= "i64") andalso
                maps:is_key(D0, OkI64) andalso
                (not al_truthy(xa_be_x64_r1w_preserves_vk1_p(Ins, Ov1, OkI64, Gb, DecM)))) of
                true -> maps:remove(D0, OkI64);
                false -> OkI64
            end,
            Dec1 = case ((Op =:= "l.select") orelse al_truthy(xa_air_l_r1w_call_ins_p(Ins))) of
                true -> #{};
                false -> case ((Op =:= "l.sar") andalso
                    (not (D0 =:= nil orelse D0 =:= [])) andalso
                    (Dt =:= "i64") andalso
                    (is_list(As) andalso As =/= []) andalso
                    al_pairp(al_cdr(As)) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= 3) andalso
                    al_truthy(xa_be_x64_r1w_vk1_arg_p(al_nth(0, As), Oi1, Gb)) andalso
                    al_truthy(xa_be_x64_r1w_dec_reg_p(D0, Vmap, LocMap, RawRegs))) of
                    true -> al_put(DecM, D0, true);
                    false -> DecM
                end
            end,
            xa_be_x64_r1w_vk1_insts(Insts, al_wrap((J + 1)), N, Gb, Vmap, LocMap, RawRegs, Tm0, Dec1, Ov1, Oi1)
    end.

%% Collect incoming edge `(src-bid . arg-list)` pairs per block name into `inc-m`.
% local
xa_be_x64_r1w_inc_edges_ops(Src, Ops, IncM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> IncM;
        false ->
            A = al_car(Ops),
            Br = case (xa_air_v_op_tag(A) =:= 'blk-ref') of
                true -> A;
                false -> case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                    true -> al_nth(2, A);
                    false -> nil
                end
            end,
            xa_be_x64_r1w_inc_edges_ops(
                Src,
                al_cdr(Ops),
                case (Br =:= nil orelse Br =:= []) of
                    true -> IncM;
                    false ->
                        Nm = xa_air_v_op_arg1(Br),
                        al_put(IncM, Nm, al_cons(al_cons(Src, al_nth(2, Br)), maps:get(Nm, IncM, nil)))
                end
            )
    end.

%% Collect all incoming edge `(src-bid . arg-list)` lists across `blocks[b..nb)`.
% local
xa_be_x64_r1w_inc_edges(Blocks, B, Nb, IncM) ->
    case (B >= Nb) of
        true -> IncM;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            xa_be_x64_r1w_inc_edges(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> IncM;
                    false -> xa_be_x64_r1w_inc_edges_ops(B, xa_air_term_args(Tm), IncM)
                end
            )
    end.

%% True when terminator `(op . ta)` is a direct self-tailcall (`tailcall`/`tailcall.u` resolved via `xa-be-x64-fn-lbl`,
%% or non-variadic `tailcall.rt` targeting its raw symbol) whose emitted jump label matches `fn-lbl` or an `(entry ...)`
%% alias in `aliases`.
% local
xa_be_x64_r1w_self_tc_p(Op, Ta, FnLbl, Aliases, FnLblMap) ->
    case (is_list(Ta) andalso Ta =/= []) of
        true ->
            begin
                Cn = xa_air_v_callee_name(Ta),
                case is_list(Cn) of
                    true ->
                        begin
                            Tgt = case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u")) of
                                true -> xa_be_x64_fn_lbl(Cn, FnLblMap);
                                false -> case ((Op =:= "tailcall.rt") andalso (not al_truthy(xa_be_x64_rt_variadic_p(Cn)))) of
                                    true -> Cn;
                                    false -> nil
                                end
                            end,
                            ((not (Tgt =:= nil orelse Tgt =:= [])) andalso
                                ((Tgt =:= FnLbl) orelse
                                    ((is_list(Aliases) andalso Aliases =/= []) andalso (not al_null(member(Tgt, Aliases))))))
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Add every direct self-tailcall in `blocks[b..nb)` to `inc-m` as an incoming edge `(src-bid . arg-list)` of block 0
%% (`b0nm`): a self tail call re-enters the entry, so alien-ir-verify joins its arguments into the entry parameter state.
% local
xa_be_x64_r1w_self_tc_edges(Blocks, B, Nb, FnLbl, Aliases, FnLblMap, B0nm, IncM) ->
    case (B >= Nb) of
        true -> IncM;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            Op = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Ta = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            xa_be_x64_r1w_self_tc_edges(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                FnLbl,
                Aliases,
                FnLblMap,
                B0nm,
                case al_truthy(xa_be_x64_r1w_self_tc_p(Op, Ta, FnLbl, Aliases, FnLblMap)) of
                    true -> al_put(IncM, B0nm, al_cons(al_cons(B, al_cdr(Ta)), maps:get(B0nm, IncM, nil)));
                    false -> IncM
                end
            )
    end.

%% True when every incoming edge `(src-bid . arg-list)` in `edges` passes an `ok` operand (or self `pnm`) at index `idx`.
% local
xa_be_x64_r1w_phi_all_ok_p(Edges, Dst, Idx, Pnm, IsVal, GIn, Guards, OkVal, OkI64) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> true;
        false ->
            Ed = al_car(Edges),
            Src = al_car(Ed),
            Args = al_cdr(Ed),
            Eg = xa_be_x64_r1w_edge_guards(Src, Dst, GIn, Guards),
            A = case (Idx < xa_list_len(Args)) of
                true -> al_nth(Idx, Args);
                false -> nil
            end,
            case ((not (A =:= nil orelse A =:= [])) andalso
                (((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= Pnm)) orelse
                    al_truthy(case al_truthy(IsVal) of
                        true ->
                            case (xa_air_v_op_tag(A) =:= var) of
                                true ->
                                    begin
                                        V = xa_air_v_op_arg1(A),
                                        (maps:is_key(V, OkVal) orelse maps:is_key(V, Eg))
                                    end;
                                false -> nil
                            end;
                        false -> xa_be_x64_r1w_vk1_arg_p(A, OkI64, Eg)
                    end))) of
                true -> xa_be_x64_r1w_phi_all_ok_p(al_cdr(Edges), Dst, Idx, Pnm, IsVal, GIn, Guards, OkVal, OkI64);
                false -> nil
            end
    end.

%% Prune any block param in `ok-val`/`ok-i64` that has a non-`ok` incoming edge.
% local
xa_be_x64_r1w_vk1_phis(Ps, Idx, Dst, Edges, GIn, Guards, OkVal, OkI64) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(OkVal, OkI64);
        false ->
            P = al_car(Ps),
            Nm = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            Ov1 = case ((Ty =:= "val") andalso
                maps:is_key(Nm, OkVal) andalso
                ((Edges =:= nil orelse Edges =:= []) orelse
                    (not al_truthy(xa_be_x64_r1w_phi_all_ok_p(Edges, Dst, Idx, Nm, true, GIn, Guards, OkVal, OkI64))))) of
                true -> maps:remove(Nm, OkVal);
                false -> OkVal
            end,
            Oi1 = case ((Ty =:= "i64") andalso
                maps:is_key(Nm, OkI64) andalso
                ((Edges =:= nil orelse Edges =:= []) orelse
                    (not al_truthy(xa_be_x64_r1w_phi_all_ok_p(Edges, Dst, Idx, Nm, nil, GIn, Guards, Ov1, OkI64))))) of
                true -> maps:remove(Nm, OkI64);
                false -> OkI64
            end,
            xa_be_x64_r1w_vk1_phis(al_cdr(Ps), al_wrap((Idx + 1)), Dst, Edges, GIn, Guards, Ov1, Oi1)
    end.

%% One greatest-fixpoint prune sweep over `blocks[b..nb)` (enforcing back-edge soundness on loop-header block 0 too).
% local
xa_be_x64_r1w_vk1_blks(Blocks, B, Nb, IncM, GIn, Guards, Vmap, LocMap, RawVids, Tm0, OkVal, OkI64) ->
    case (B >= Nb) of
        true -> al_cons(OkVal, OkI64);
        false ->
            Blk = al_at(Blocks, B),
            Ps = xa_air_blk_params(Blk),
            Edges = maps:get(xa_air_blk_name(Blk), IncM, nil),
            R0 = case (Ps =:= nil orelse Ps =:= []) of
                true -> al_cons(OkVal, OkI64);
                false -> case ((B =:= 0) andalso (Edges =:= nil orelse Edges =:= [])) of
                    true -> al_cons(OkVal, OkI64);
                    false -> xa_be_x64_r1w_vk1_phis(Ps, 0, B, Edges, GIn, Guards, OkVal, OkI64)
                end
            end,
            Gb0 = maps:get(B, GIn, nil),
            Gb = case (Gb0 =:= nil orelse Gb0 =:= []) of
                true -> #{};
                false -> Gb0
            end,
            Insts = xa_air_blk_insts(Blk),
            R1 = xa_be_x64_r1w_vk1_insts(
                Insts,
                0,
                al_len(Insts),
                Gb,
                Vmap,
                LocMap,
                RawVids,
                Tm0,
                #{},
                al_car(R0),
                al_cdr(R0)
            ),
            xa_be_x64_r1w_vk1_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                IncM,
                GIn,
                Guards,
                Vmap,
                LocMap,
                RawVids,
                Tm0,
                al_car(R1),
                al_cdr(R1)
            )
    end.

%% Greatest fixpoint computing `ok-i64` (values proven `vkind = 1, nfx = 0` without raw spill loss or unproven ops).
% local
xa_be_x64_r1w_vk1_fix(Blocks, Nb, IncM, GIn, Guards, Vmap, LocMap, RawVids, Tm0, OkVal, OkI64) ->
    R = xa_be_x64_r1w_vk1_blks(Blocks, 0, Nb, IncM, GIn, Guards, Vmap, LocMap, RawVids, Tm0, OkVal, OkI64),
    case ((al_len(al_car(R)) =:= al_len(OkVal)) andalso (al_len(al_cdr(R)) =:= al_len(OkI64))) of
        true -> al_cdr(R);
        false ->
            xa_be_x64_r1w_vk1_fix(
                Blocks,
                Nb,
                IncM,
                GIn,
                Guards,
                Vmap,
                LocMap,
                RawVids,
                Tm0,
                al_car(R),
                al_cdr(R)
            )
    end.

%% True when `ins` is a `tag0` `l.fix.word` whose input is in `tm0` and unproven by both `ok-i64` and block guard `gb`.
% local
xa_be_x64_r1w_strip_one_p(Ins, Tm0, OkI64, Gb) ->
    case (al_str(xa_air_inst_op(Ins)) =:= "l.fix.word") of
        true ->
            case al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(Ins), "tag0")) of
                true ->
                    case al_pairp(xa_air_inst_args(Ins)) of
                        true ->
                            begin
                                A0 = al_car(xa_air_inst_args(Ins)),
                                case (xa_air_v_op_tag(A0) =:= var) of
                                    true ->
                                        begin
                                            V = xa_air_v_op_arg1(A0),
                                            (maps:is_key(V, Tm0) andalso
                                                (not maps:is_key(V, OkI64)) andalso
                                                ((Gb =:= nil orelse Gb =:= []) orelse (not maps:is_key(V, Gb))))
                                        end;
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Strip `tag0` from unproven `l.fix.word` sites in `insts[i..n)` of one block, or return nil if unchanged.
% local
xa_be_x64_r1w_strip_insts(Insts, I, N, Tm0, OkI64, Gb, Acc, Chg) ->
    case (I >= N) of
        true ->
            case al_truthy(Chg) of
                true -> xa_air_list_to_vec(lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Ins = al_at(Insts, I),
            case al_truthy(xa_be_x64_r1w_strip_one_p(Ins, Tm0, OkI64, Gb)) of
                true ->
                    xa_be_x64_r1w_strip_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Tm0,
                        OkI64,
                        Gb,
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
                false -> xa_be_x64_r1w_strip_insts(Insts, al_wrap((I + 1)), N, Tm0, OkI64, Gb, al_cons(Ins, Acc), Chg)
            end
    end.

%% Strip `tag0` per block across `blocks[b..nb)` using `g-in` (or unconditionally for `tm0` when `g-in` is nil).
% local
xa_be_x64_r1w_strip_blks(Blocks, B, Nb, Tm0, OkI64, GIn, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            case al_truthy(Chg) of
                true -> xa_air_list_to_vec(lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Gb = case (GIn =:= nil orelse GIn =:= []) of
                true -> nil;
                false -> maps:get(B, GIn, nil)
            end,
            Ni = xa_be_x64_r1w_strip_insts(Insts, 0, al_len(Insts), Tm0, OkI64, Gb, nil, nil),
            xa_be_x64_r1w_strip_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Tm0,
                OkI64,
                GIn,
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

%% Propagate `val`-param taint through `val` select/refine/copy/tag0-fixword and `i64` ops in `insts[j..n)` into
%% `(vtm . tm)`. Skips memory loads (`l.load`/`l.loadx`, which never propagate index low-bits) and `aux.fx`-proving ops.
xa_be_x64_r1w_pt_insts(Insts, J, N, Vtm, Tm) ->
    case (J >= N) of
        true -> al_cons(Vtm, Tm);
        false ->
            Ins = al_at(Insts, J),
            Ds = xa_air_inst_dsts(Ins),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            D0 = case (is_list(Ds) andalso Ds =/= []) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Dty = case (is_list(Ds) andalso Ds =/= []) of
                true -> al_str(xa_air_v_param_type(al_car(Ds)));
                false -> ""
            end,
            VtaintP = case (not (D0 =:= nil orelse D0 =:= [])) of
                true ->
                    case (Dty =:= "val") of
                        true ->
                            case ((Op =:= "l.select") andalso (xa_list_len(As) >= 3)) of
                                true -> case xa_air_l_r1w_tainted_op_p(al_nth(1, As), Vtm) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_air_l_r1w_tainted_op_p(al_nth(2, As), Vtm)
                                end;
                                false -> case ((Op =:= "h.refine") orelse (Op =:= "l.copy")) of
                                    true -> case (is_list(As) andalso As =/= []) of
                                        true ->
                                            xa_air_l_r1w_tainted_op_p(al_car(As), Vtm);
                                        false -> nil
                                    end;
                                    false -> case ((Op =:= "l.fix.word") andalso al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(Ins), "tag0"))) of
                                        true -> case (is_list(As) andalso As =/= []) of
                                            true ->
                                                xa_air_l_r1w_tainted_op_p(al_car(As), Tm);
                                            false -> nil
                                        end;
                                        false -> nil
                                    end
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Vtm1 = case al_truthy(VtaintP) of
                true -> al_put(Vtm, D0, true);
                false -> Vtm
            end,
            TaintP = case (not (D0 =:= nil orelse D0 =:= [])) of
                true ->
                    case (Dty =:= "i64") of
                        true ->
                            case (Op =:= "l.val.bits") of
                                true -> ((is_list(As) andalso As =/= []) andalso
                                    (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(al_car(As)), Vtm1));
                                false -> case al_truthy(xa_be_x64_r1w_clears_x64_p(Ins)) of
                                    true -> nil;
                                    false -> case ((Op =:= "l.load") orelse (Op =:= "l.loadx")) of
                                        true -> nil;
                                        false -> case al_truthy(string_eq_at(Op, 0, "l.")) of
                                            true -> xa_air_l_r1w_any_tainted_p(As, Tm);
                                            false -> nil
                                        end
                                    end
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_x64_r1w_pt_insts(
                Insts,
                al_wrap((J + 1)),
                N,
                Vtm1,
                case al_truthy(TaintP) of
                    true -> al_put(Tm, D0, true);
                    false -> Tm
                end
            )
    end.

%% Propagate `val` and `i64` param taint along one edge `(params, vals)`.
xa_be_x64_r1w_pt_params(Params, Vals, Vtm, Tm) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
        true -> al_cons(Vtm, Tm);
        false ->
            P = al_car(Params),
            Ty = al_str(xa_air_v_param_type(P)),
            Nm = xa_air_v_param_name(P),
            V = al_car(Vals),
            xa_be_x64_r1w_pt_params(
                al_cdr(Params),
                al_cdr(Vals),
                case ((Ty =:= "val") andalso al_truthy(xa_air_l_r1w_tainted_op_p(V, Vtm))) of
                    true -> al_put(Vtm, Nm, true);
                    false -> Vtm
                end,
                case ((Ty =:= "i64") andalso al_truthy(xa_air_l_r1w_tainted_op_p(V, Tm))) of
                    true -> al_put(Tm, Nm, true);
                    false -> Tm
                end
            )
    end.

%% Propagate `(vtm . tm)` across all outgoing terminator edges `args` of a block.
xa_be_x64_r1w_pt_edges(Args, Fn, Vtm, Tm) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(Vtm, Tm);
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
            case is_number(Bi) of
                true ->
                    R = xa_be_x64_r1w_pt_params(xa_air_blk_params(al_at(xa_air_fn_blocks(Fn), Bi)), al_nth(2, Br), Vtm, Tm),
                    xa_be_x64_r1w_pt_edges(al_cdr(Args), Fn, al_car(R), al_cdr(R));
                false -> xa_be_x64_r1w_pt_edges(al_cdr(Args), Fn, Vtm, Tm)
            end
    end.

%% One pass of `val`-param taint over `blocks[b..nb)`.
xa_be_x64_r1w_pt_blks(Blocks, B, Nb, Fn, Vtm, Tm) ->
    case (B >= Nb) of
        true -> al_cons(Vtm, Tm);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ri = xa_be_x64_r1w_pt_insts(Insts, 0, al_len(Insts), Vtm, Tm),
            Vtm1 = al_car(Ri),
            Tm1 = al_cdr(Ri),
            Term = xa_air_blk_term(Blk),
            case (not (Term =:= nil orelse Term =:= [])) of
                true ->
                    R = xa_be_x64_r1w_pt_edges(xa_air_term_args(Term), Fn, Vtm1, Tm1),
                    xa_be_x64_r1w_pt_blks(Blocks, al_wrap((B + 1)), Nb, Fn, al_car(R), al_cdr(R));
                false -> xa_be_x64_r1w_pt_blks(Blocks, al_wrap((B + 1)), Nb, Fn, Vtm1, Tm1)
            end
    end.

%% Fixpoint of `val`-param taint returning the candidate tainted `i64` map.
xa_be_x64_r1w_pt_fix(Blocks, Nb, Fn, Vtm, Tm) ->
    R = xa_be_x64_r1w_pt_blks(Blocks, 0, Nb, Fn, Vtm, Tm),
    case ((al_len(al_car(R)) =:= al_len(Vtm)) andalso (al_len(al_cdr(R)) =:= al_len(Tm))) of
        true -> al_cdr(R);
        false -> xa_be_x64_r1w_pt_fix(Blocks, Nb, Fn, al_car(R), al_cdr(R))
    end.

%% Post-RA R1 legalization for `val`-param-derived `l.fix.word (attr tag0 t)` sites: collects ALL `val`-param
%% candidates (never globally exempting guarded params), solves path-sensitive forward-intersection guard facts bound
%% strictly to fused `l.and 7 + l.eq/ne 0 + br` edges, and runs a greatest-fixpoint `vkind = 1, nfx = 0` proof over
%% RA's `loc-map`, CSP `save-plan`, instructions, and phi/back-edge joins (including loop-header block 0).
xa_be_x64_r1w_param_ra_fn(Fn, Mfn, Vmap, Ra, FnLblMap, IpraM) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blocks),
    case ((Nb =:= 0) orelse (not al_truthy(xa_be_x64_r1w_pneed_p(Blocks, 0, Nb, 0)))) of
        true -> nil;
        false ->
            Pm0 = xa_be_x64_r1w_fix_params(xa_air_fn_params(Fn), #{}),
            case (al_len(Pm0) =:= 0) of
                true -> nil;
                false ->
                    Tm0 = xa_be_x64_r1w_pt_fix(Blocks, Nb, Fn, Pm0, #{}),
                    case (al_len(Tm0) =:= 0) of
                        true -> nil;
                        false ->
                            Blkidx = xa_air_fn_blkidx(Fn),
                            LocMap = xa_air_ra_res_loc_map(Ra),
                            RawVids = xa_be_x64_r1w_csp_raw_vids(Ra, LocMap),
                            Ucm = xa_be_x64_count_fn_uses(Blocks, Nb, Vmap, al_len(xa_air_ra_mfn_vregs(Mfn))),
                            FnLbl = xa_be_x64_fn_lbl(al_str(xa_air_fn_name(Fn)), FnLblMap),
                            IncM = xa_be_x64_r1w_self_tc_edges(
                                Blocks,
                                0,
                                Nb,
                                FnLbl,
                                xa_be_x64_fn_entry_aliases(xa_air_fn_attrs(Fn), nil),
                                FnLblMap,
                                xa_air_blk_name(al_at(Blocks, 0)),
                                xa_be_x64_r1w_inc_edges(Blocks, 0, Nb, #{})
                            ),
                            ImmPm0 = case al_null(maps:get(xa_air_blk_name(al_at(Blocks, 0)), IncM, nil)) of
                                true -> Pm0;
                                false -> #{}
                            end,
                            Guards = xa_be_x64_r1w_all_guards(Blocks, 0, Nb, Blkidx, ImmPm0, Ucm, Vmap, LocMap, nil),
                            GIn = xa_be_x64_r1w_guard_flow(Blocks, Nb, Blkidx, Guards),
                            OkV0 = xa_be_x64_r1w_entry_vk1_vals(xa_air_fn_params(Fn), 0, #{}),
                            Seed = xa_be_x64_r1w_vk1_seed_blks(Blocks, 0, Nb, Vmap, LocMap, IpraM, OkV0, #{}),
                            OkI64 = xa_be_x64_r1w_vk1_fix(
                                Blocks,
                                Nb,
                                IncM,
                                GIn,
                                Guards,
                                Vmap,
                                LocMap,
                                RawVids,
                                Tm0,
                                al_car(Seed),
                                al_cdr(Seed)
                            ),
                            Nbs = xa_be_x64_r1w_strip_blks(Blocks, 0, Nb, Tm0, OkI64, GIn, nil, nil),
                            case (Nbs =:= nil orelse Nbs =:= []) of
                                true -> nil;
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
                                        Blkidx,
                                        xa_air_fn_attrs(Fn)
                                    )
                            end
                    end
            end
    end.

%% Fail-closed conservative strip: drop `tag0` from every `val`-param-derived `l.fix.word` in `fn`, or nil if none.
% local
xa_be_x64_r1w_strip_all_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blocks),
    case ((Nb =:= 0) orelse (not al_truthy(xa_be_x64_r1w_pneed_p(Blocks, 0, Nb, 0)))) of
        true -> nil;
        false ->
            Pm0 = xa_be_x64_r1w_fix_params(xa_air_fn_params(Fn), #{}),
            case (al_len(Pm0) =:= 0) of
                true -> nil;
                false ->
                    Tm0 = xa_be_x64_r1w_pt_fix(Blocks, Nb, Fn, Pm0, #{}),
                    Nbs = case (al_len(Tm0) =:= 0) of
                        true -> nil;
                        false -> xa_be_x64_r1w_strip_blks(Blocks, 0, Nb, Tm0, #{}, nil, nil, nil)
                    end,
                    case (Nbs =:= nil orelse Nbs =:= []) of
                        true -> nil;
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
            end
    end.

%% Single RA (+ optional remat) pass returning `(list air-fn mir ra)`.
% local
xa_be_x64_ra_remat_once(AirFn, FastRaP, CheckP, Target, NogcFns, IpraM) ->
    Mir0 = xa_be_x64_ipra_apply(xa_be_x64_build_mir_nogc(AirFn, Target, NogcFns), AirFn, IpraM),
    Ra0 = case al_truthy(FastRaP) of
        true -> xa_air_ra_allocate_fast_opts(al_nth(0, Mir0), Target, CheckP);
        false -> xa_air_ra_allocate_opts(al_nth(0, Mir0), Target, CheckP)
    end,
    Fn1 = case al_truthy(FastRaP) of
        true -> nil;
        false -> xa_air_ra_remat_fn(AirFn, al_nth(0, Mir0), Ra0, Target)
    end,
    case (Fn1 =:= nil orelse Fn1 =:= []) of
        true -> [AirFn, Mir0, Ra0];
        false ->
            Mir1 = xa_be_x64_ipra_apply(xa_be_x64_build_mir_nogc(Fn1, Target, NogcFns), Fn1, IpraM),
            Ra1 = xa_air_ra_allocate_opts(al_nth(0, Mir1), Target, CheckP),
            case al_truthy(xa_air_ra_remat_better_p(Ra0, Ra1)) of
                true -> [Fn1, Mir1, Ra1];
                false -> [AirFn, Mir0, Ra0]
            end
    end.

%% Bounded post-RA fixpoint applying `xa-be-x64-r1w-param-ra-fn` until verified clean; fails closed by stripping all
%% remaining `val`-param-derived `tag0` sites and re-allocating once if the iteration bound `rem` is exhausted.
% local
xa_be_x64_r1w_post_ra_fix(AirFn, Mir, Ra, FastRaP, CheckP, Target, NogcFns, IpraM, FnLblMap, Rem) ->
    Nfn = xa_be_x64_r1w_param_ra_fn(AirFn, al_nth(0, Mir), al_nth(1, Mir), Ra, FnLblMap, IpraM),
    case (Nfn =:= nil orelse Nfn =:= []) of
        true -> [AirFn, Mir, Ra];
        false -> case (Rem =< 0) of
            true -> Ffn = xa_be_x64_r1w_strip_all_fn(AirFn),
            case (Ffn =:= nil orelse Ffn =:= []) of
                true -> [AirFn, Mir, Ra];
                false -> xa_be_x64_ra_remat_once(Ffn, FastRaP, CheckP, Target, NogcFns, IpraM)
            end;
            false -> R = xa_be_x64_ra_remat_once(Nfn, FastRaP, CheckP, Target, NogcFns, IpraM),
            xa_be_x64_r1w_post_ra_fix(
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                FastRaP,
                CheckP,
                Target,
                NogcFns,
                IpraM,
                FnLblMap,
                al_wrap((Rem - 1))
            )
        end
    end.

%% xa-be-x64-ra-remat-ipra without the AVX2 retry: product tags are legalized for GC-root rule R1 first
%% (xa-air-l-r1w-fn), vector offsets fold into SIB displacements (xa-be-x64-vsib-fold-fn), RA runs, and post-RA
%% unguarded-param R1 legalization fires only if an unguarded-param `i64` actually lost `vkind = 1` via raw spill.
xa_be_x64_ra_remat_core(AirFn00, FastRaP, CheckP, Target, NogcFns, IpraM, FnLblMap) ->
    AirFn0 = xa_be_x64_vsib_fold_fn(xa_air_l_r1w_fn(AirFn00)),
    AirFn = case al_truthy(FastRaP) of
        true -> AirFn0;
        false -> xa_air_ra_remat_presplit(AirFn0, Target)
    end,
    R0 = xa_be_x64_ra_remat_once(AirFn, FastRaP, CheckP, Target, NogcFns, IpraM),
    xa_be_x64_r1w_post_ra_fix(
        al_nth(0, R0),
        al_nth(1, R0),
        al_nth(2, R0),
        FastRaP,
        CheckP,
        Target,
        NogcFns,
        IpraM,
        FnLblMap,
        3
    ).

%% Lower one ABI-checked AIR-L function with optional module-wide `sv-m`, target descriptor `td`, `nogc-fns`, and
%% `nhr-ctx` (`(nhr-fns . nhr-target)`, `('local . nhr-target)` / `'local` for self-only check, or `nil`).
xa_be_x64_compile_fn_ra_sv_td_nhr(AirLFn0, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target0, SvM, Td, NogcFns, NhrCtx) ->
    xa_be_x64_compile_fn_ra_sv_td_ipra(
        AirLFn0,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        Target0,
        SvM,
        Td,
        NogcFns,
        NhrCtx,
        nil
    ).

%% Attach internal proof metadata once per module compilation, never under a user function's string key.
xa_be_x64_fpx_label_map(Labels) ->
    M = case (Labels =:= nil orelse Labels =:= []) of
        true -> #{};
        false -> Labels
    end,
    case maps:is_key('xa-fpx-preconditions', M) of
        true -> M;
        false -> al_put(M, 'xa-fpx-preconditions', xa_be_x64_fpx_user_table())
    end.

%% Legalize before RA. Only the private full-runtime XAO label map carries the trusted proof key.
xa_be_x64_compile_fn_ra_sv_td_ipra(AirLFn0, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target0, SvM, Td, NogcFns, NhrCtx, IpraM) ->
    Rt = case al_truthy(FnLblMap) of
        true ->
            maps:get('xa-fpx-runtime-preconditions', FnLblMap, nil);
        false -> nil
    end,
    P = case Rt of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(FnLblMap) of
                true ->
                    maps:get('xa-fpx-preconditions', FnLblMap, nil);
                false -> nil
            end
    end,
    xa_be_x64_compile_fn_legalized(
        xa_be_x64_legalize_fpx(AirLFn0, P, (not (Rt =:= nil orelse Rt =:= []))),
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        Target0,
        SvM,
        Td,
        NogcFns,
        NhrCtx,
        IpraM
    ).

%% True when x86-64 MIR op `op` reads or writes the thread context (`gs:` / pinned-`r15` TC slot, `rd/wrgsbase`).
% local
% -spec xa_be_x64_r15b_tc_op_p(integer()) -> boolean().
xa_be_x64_r15b_tc_op_p(Op) ->
    ((Op =:= 70) orelse (Op =:= 71) orelse (Op =:= 150) orelse (Op =:= 177) orelse (Op =:= 178)).

%% True when MIR `ins` may sit in a borrowing function's entry prefix (`r15` still the caller's TC): a label, `align32`,
%% the stack guard's own `r11` forms and jumps, or the multi-value marker reset; none of them writes `r15`.
% local
xa_be_x64_r15b_pfx_ins_p(Ins) ->
    Op = al_car(Ins),
    ((Op =:= 0) orelse
        (Op =:= 191) orelse
        (Op =:= 267) orelse
        (Op =:= 5) orelse
        (Op =:= 7) orelse
        (Ins =:= [150, 224, 0]) orelse
        ((Op =:= 70) andalso (al_nth(1, Ins) =:= 11)) orelse
        ((Op =:= 22) andalso (al_nth(1, Ins) =:= 4) andalso (al_nth(2, Ins) =:= 11)) orelse
        ((Op =:= 28) andalso (al_nth(1, Ins) =:= 11) andalso (al_nth(2, Ins) =:= 11)) orelse
        ((Op =:= 11) andalso (al_nth(1, Ins) =:= 11))).

%% Jump target label of a `jcc`/`jmp` MIR instruction (ops 5 to 8), or nil for any other op.
% local
xa_be_x64_r15b_jmp_lbl(Ins) ->
    Op = al_car(Ins),
    case ((Op =:= 5) orelse (Op =:= 6)) of
        true -> al_nth(2, Ins);
        false -> case ((Op =:= 7) orelse (Op =:= 8)) of
            true -> al_nth(1, Ins);
            false -> nil
        end
    end.

%% True when `ir` saves `r15` (a raw `(3 5 off 15)` store or a `(18 15)` push), so the function borrows it.
% local
xa_be_x64_r15b_uses_r15_p(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case ((al_car(Ir) =:= [18, 15]) orelse
            ((al_car(al_car(Ir)) =:= 3) andalso
                (al_nth(1, al_car(Ir)) =:= 5) andalso
                (al_nth(3, al_car(Ir)) =:= 15))) of
            true -> true;
            false -> xa_be_x64_r15b_uses_r15_p(al_cdr(Ir))
        end
    end.

%% Set of the labels `ir` defines (`(0 lbl)`), added to map `m`.
% local
xa_be_x64_r15b_lbls(Ir, M) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> M;
        false -> case (al_car(al_car(Ir)) =:= 0) of
            true -> xa_be_x64_r15b_lbls(al_cdr(Ir), al_put(M, al_nth(1, al_car(Ir)), true));
            false -> xa_be_x64_r15b_lbls(al_cdr(Ir), M)
        end
    end.

%% Safety net for an `r15` borrower: no call, `syscall` or indirect jump; TC ops only in the entry prefix (whose jumps
%% reach `rt_sb_stack_err` or `defs`); later jumps only to `defs` labels no prefix TC op or guard jump follows.
% local
xa_be_x64_r15b_ir_ok_p(Ir, Pfx, Defs, Bad, Pend) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> true;
        false ->
            Ins = al_car(Ir),
            Op = al_car(Ins),
            L = xa_be_x64_r15b_jmp_lbl(Ins),
            case ((Op =:= 9) orelse (Op =:= 59) orelse (Op =:= 53) orelse (Op =:= 60)) of
                true -> nil;
                false -> case (al_truthy(Pfx) andalso
                    al_truthy(xa_be_x64_r15b_pfx_ins_p(Ins)) andalso
                    ((L =:= nil orelse L =:= []) orelse
                        (L =:= "rt_sb_stack_err") orelse
                        (maps:is_key(L, Defs) andalso
                            (not al_truthy(member(L, Bad))) andalso
                            (not al_truthy(member(L, Pend)))))) of
                    true -> case (Op =:= 0) of
                        true -> xa_be_x64_r15b_ir_ok_p(al_cdr(Ir), true, Defs, Bad, al_cons(al_nth(1, Ins), Pend));
                        false -> case (al_truthy(xa_be_x64_r15b_tc_op_p(Op)) orelse (L =:= "rt_sb_stack_err")) of
                            true -> xa_be_x64_r15b_ir_ok_p(al_cdr(Ir), true, Defs, (Pend ++ Bad), nil);
                            false -> xa_be_x64_r15b_ir_ok_p(al_cdr(Ir), true, Defs, Bad, Pend)
                        end
                    end;
                    false -> case al_truthy(xa_be_x64_r15b_tc_op_p(Op)) of
                        true -> nil;
                        false -> case ((not (L =:= nil orelse L =:= [])) andalso
                            ((not maps:is_key(L, Defs)) orelse al_truthy(member(L, Bad)))) of
                            true -> nil;
                            false -> xa_be_x64_r15b_ir_ok_p(al_cdr(Ir), nil, Defs, Bad, Pend)
                        end
                    end
                end
            end
    end.

%% True when `ir`, past its entry prefix, opens exactly the raw `rbp` frame the `-g` CFI walker describes (`push rbp;
%% mov rbp, rsp; [push hdr]; sub rsp, k`) and saves `r15` in the run of distinct aligned stores that follows it.
% local
xa_be_x64_r15b_frame_ok_p(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_r15b_pfx_ins_p(al_car(Ir))) of
            true -> xa_be_x64_r15b_frame_ok_p(al_cdr(Ir));
            false -> case ((al_car(Ir) =:= [18, 5]) andalso
                al_pairp(al_cdr(Ir)) andalso
                (al_car(al_cdr(Ir)) =:= [1, 5, 4])) of
                true -> R = al_cdr(al_cdr(Ir)),
                Hdr = ((is_list(R) andalso R =/= []) andalso (al_car(al_car(R)) =:= 20)),
                R2 = case al_truthy(Hdr) of
                    true -> al_cdr(R);
                    false -> R
                end,
                case (is_list(R2) andalso R2 =/= []) of
                    true ->
                        case (al_car(al_car(R2)) =:= 12) of
                            true ->
                                case (al_nth(1, al_car(R2)) =:= 4) of
                                    true ->
                                        case is_number(al_nth(2, al_car(R2))) of
                                            true ->
                                                xa_be_x64_r15b_saves_r15_p(
                                                    al_cdr(R2),
                                                    al_wrap((al_nth(2, al_car(R2)) + case al_truthy(Hdr) of
                                                        true -> 8;
                                                        false -> 0
                                                    end)),
                                                    case al_truthy(Hdr) of
                                                        true -> -16;
                                                        false -> -8
                                                    end,
                                                    nil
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
            end
        end
    end.

%% True when the leading `(3 5 off reg)` stores of `ir` (callee-saved `reg`, distinct, 8-aligned `off` in
%% `[-lim, top]`, `lim` the frame bytes below `rbp`) include `r15`; `seen` holds the registers and offsets so far.
% local
xa_be_x64_r15b_saves_r15_p(Ir, Lim, Top, Seen) ->
    Ins = case (is_list(Ir) andalso Ir =/= []) of
        true -> al_car(Ir);
        false -> nil
    end,
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case (al_car(Ins) =:= 3) of
                true ->
                    case (al_nth(1, Ins) =:= 5) of
                        true ->
                            case is_number(al_nth(2, Ins)) of
                                true ->
                                    case (al_nth(2, Ins) =< Top) of
                                        true ->
                                            case (al_nth(2, Ins) >= al_wrap((0 - Lim))) of
                                                true ->
                                                    case ((al_nth(2, Ins) band 7) =:= 0) of
                                                        true ->
                                                            case al_truthy(xa_dwc_cs_reg_p(al_nth(3, Ins))) of
                                                                true ->
                                                                    case (not al_truthy(member(al_nth(3, Ins), Seen))) of
                                                                        true ->
                                                                            case (not al_truthy(member(al_nth(2, Ins), Seen))) of
                                                                                true ->
                                                                                    case (al_nth(3, Ins) =:= 15) of
                                                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                        _ ->
                                                                                            xa_be_x64_r15b_saves_r15_p(al_cdr(Ir), Lim, Top, [al_nth(3, Ins) | al_cons(al_nth(2, Ins), Seen)])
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

%% True when `ir` contains a `(150 224 0)` multi-value marker reset; a `no-tc` routine has none and may run before
%% its thread has a TC, so it must never gain one.
% local
xa_be_x64_r15b_has_mv_reset_p(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_car(Ir) =:= [150, 224, 0]) of
            true -> true;
            false -> xa_be_x64_r15b_has_mv_reset_p(al_cdr(Ir))
        end
    end.

%% True when `ir` starts with a string entry label `(0 "name")`, or an `align16`/`align32` (`51`/`191`) before one.
% local
xa_be_x64_r15b_entry_lead_p(Ir) ->
    Op = al_car(al_car(Ir)),
    case (Op =:= 0) of
        true -> is_list(al_nth(1, al_car(Ir)));
        false -> case ((Op =:= 51) orelse (Op =:= 191) orelse (Op =:= 267)) of
            true -> case al_pairp(al_cdr(Ir)) of true -> xa_be_x64_r15b_entry_lead_p(al_cdr(Ir)); false -> nil end;
            false -> nil
        end
    end.

%% Moves every `(150 224 0)` reset of `ir` to one right after the leading entry labels: a call-free function never sets
%% the marker, so clearing it on entry (while `r15` is still the TC) equals clearing it on every return.
% local
xa_be_x64_r15b_move_mv_reset(Ir, Lead, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Ir) =:= [150, 224, 0]) of
            true -> xa_be_x64_r15b_move_mv_reset(al_cdr(Ir), Lead, Acc);
            false -> case (al_truthy(Lead) andalso al_truthy(xa_be_x64_r15b_entry_lead_p(Ir))) of
                true -> xa_be_x64_r15b_move_mv_reset(al_cdr(Ir), true, al_cons(al_car(Ir), Acc));
                false -> case al_truthy(Lead) of
                    true -> xa_be_x64_r15b_move_mv_reset(Ir, nil, al_cons([150, 224, 0], Acc));
                    false -> xa_be_x64_r15b_move_mv_reset(al_cdr(Ir), nil, al_cons(al_car(Ir), Acc))
                end
            end
        end
    end.

%% True when no instruction of `insts[i..n)` may reach a call, safepoint, heap allocation, barrier or the TC; the
%% code-free `h.const`, `h.refine` and stack `l.alloca` pass (a lazily built quote is caught after emission).
% local
% -spec xa_be_x64_r15b_insts_ok_p(any(), integer(), integer()) -> boolean().
xa_be_x64_r15b_insts_ok_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            Ins = xa_air_v_inst_at(Insts, I),
            O = al_str(xa_air_inst_op(Ins)),
            case al_truthy(xa_air_l_r1w_call_ins_p(Ins)) of
                true ->
                    ((not (O =:= "h.const")) andalso (not (O =:= "h.refine")) andalso (not (O =:= "l.alloca")));
                false -> nil
            end
        end) of
            true -> nil;
            false -> case al_truthy(begin
                O_1 = al_str(xa_air_inst_op(xa_air_v_inst_at(Insts, I))),
                case string_eq_at(O_1, 0, "l.tc.") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (O_1 =:= "l.sys")
                end
            end) of
                true -> nil;
                false -> xa_be_x64_r15b_insts_ok_p(Insts, al_wrap((I + 1)), N)
            end
        end
    end.

%% True when every block of `blocks[b..nb)` is call- and TC-free and ends in `jump`, `br` or a single-value `ret`
%% (no trap, tail call, jump-table `switch` or multi-value return).
% local
% -spec xa_be_x64_r15b_blks_ok_p(any(), integer(), integer()) -> boolean().
xa_be_x64_r15b_blks_ok_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = xa_air_v_blk_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Op = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            case al_truthy(xa_be_x64_r15b_insts_ok_p(Insts, 0, xa_air_v_ninsts(Insts))) of
                true ->
                    case ((Op =:= "jump") orelse
                        (Op =:= "br") orelse
                        ((Op =:= "ret") andalso (xa_list_len(xa_air_term_args(Tm)) =< 1))) of
                        true ->
                            xa_be_x64_r15b_blks_ok_p(Blocks, al_wrap((B + 1)), Nb);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when root-register `target` pins `r15` for a Linux/Android `tc-r15` TC and AIR-L `fn` may borrow it: not a
%% leaf C-ABI clone or sandbox, at most 6 params (no TC staging); `-g` changes nothing, keeping images byte-identical.
% local
xa_be_x64_r15b_cand_p(Fn, Target, Td, Cmod, DataMap) ->
    case (not (Td =:= nil orelse Td =:= [])) of
        true ->
            case al_truthy(xa_tgt_tc_r15_p(Td)) of
                true ->
                    case (not al_truthy(xa_tgt_win64_abi_p(Td))) of
                        true ->
                            case (not al_truthy(xa_cmod_sandbox_p(Cmod))) of
                                true ->
                                    case al_null(xa_be_leaf_ctx_of(DataMap)) of
                                        true ->
                                            case (xa_air_ra_tgt_name(Target) =:= "x86-64") of
                                                true ->
                                                    case al_truthy(xa_air_ra_tgt_is_pinned_p(Target, "r15")) of
                                                        true ->
                                                            case (not al_truthy(xa_air_ra_tgt_is_pinned_p(Target, "rbx"))) of
                                                                true ->
                                                                    case (xa_list_len(xa_air_fn_rets(Fn)) =< 1) of
                                                                        true ->
                                                                            case (xa_list_len(xa_air_fn_params(Fn)) =< 6) of
                                                                                true ->
                                                                                    begin
                                                                                        Blocks = xa_air_fn_blocks(Fn),
                                                                                        xa_be_x64_r15b_blks_ok_p(Blocks, 0, xa_air_v_nblks(Blocks))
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

%% The `r15`-unpinned twin of a pinned-TC x86-64 RA target: the no-heap-regs one when `r12`/`r13` are free.
% local
xa_be_x64_r15b_target(Target) ->
    case al_truthy(xa_air_ra_tgt_is_pinned_p(Target, "r12")) of
        true -> xa_air_ra_target_x64();
        false -> xa_air_ra_target_x64_nhr()
    end.

%% Shared post-legalization backend; runtime callers apply their trusted whole-module context first. A call-free
%% `tc-r15` function may borrow `r15` (xa-be-x64-r15b-cand-p), recompiled with it pinned if its IR fails the check.
xa_be_x64_compile_fn_legalized(AirLFn0, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target0, SvM, Td, NogcFns, NhrCtx, IpraM) ->
    xa_be_x64_compile_fn_legalized_b(
        AirLFn0,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        Target0,
        SvM,
        Td,
        NogcFns,
        NhrCtx,
        IpraM,
        (not al_truthy(FastRaP))
    ).

%% xa-be-x64-compile-fn-legalized with `r15` borrowing allowed only when `r15b-ok`.
% local
xa_be_x64_compile_fn_legalized_b(AirLFn0, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target0, SvM, Td, NogcFns, NhrCtx, IpraM, R15bOk) ->
    case (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(AirLFn0), "x64-hw-leaf")) andalso
        ((Td =:= nil orelse Td =:= []) orelse (not al_truthy(xa_tgt_windows_p(Td))))) of
        true -> xa_x64_compile_media_leaf(xa_air_fn_name(AirLFn0), Cmod);
        false -> case ((xa_air_fn_name(AirLFn0) =:= "rt_sha1_blocks_shani") andalso
            al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(AirLFn0), "hw-sha1")) andalso
            al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(AirLFn0), "noguard")) andalso
            ((Td =:= nil orelse Td =:= []) orelse (not al_truthy(xa_tgt_windows_p(Td))))) of
            true -> Bl = xa_be_x64_reserve_blk_lbls(2, Cmod),
            xa_air_ok(
                [
                    xa_be_x64_sha1_hw_ir(
                        xa_be_x64_fn_lbl("rt_sha1_blocks_shani", FnLblMap),
                        al_car(Bl),
                        al_wrap((al_car(Bl) + 1))
                    ),
                    al_cdr(Bl),
                    [
                        0,
                        0,
                        0,
                        fast,
                        case al_truthy(CheckP) of
                            true -> [nil, 0, true, 0];
                            false -> nil
                        end
                    ]
                ]
            );
            false -> Fn0Name = xa_air_fn_name(AirLFn0),
            NhrTag = case (is_list(NhrCtx) andalso NhrCtx =/= []) of
                true -> al_car(NhrCtx);
                false -> NhrCtx
            end,
            NhrTgt = case (is_list(NhrCtx) andalso NhrCtx =/= []) of
                true -> al_cdr(NhrCtx);
                false -> nil
            end,
            IsNhr = case (not al_truthy(FastRaP)) of
                true ->
                    case (not al_truthy(xa_cmod_sandbox_p(Cmod))) of
                        true ->
                            case (xa_air_ra_tgt_name(Target0) =:= "x86-64") of
                                true ->
                                    case (NhrTag =:= local) of
                                        true -> xa_be_x64_fn_local_nhr_p(AirLFn0);
                                        false -> case (NhrTag =:= nil orelse NhrTag =:= []) of
                                            true -> nil;
                                            false -> maps:is_key(Fn0Name, NhrTag)
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Target1 = case al_truthy(IsNhr) of
                true ->
                    case (NhrTgt =:= nil orelse NhrTgt =:= []) of
                        true -> xa_air_ra_target_x64_for_nhr(Target0);
                        false -> NhrTgt
                    end;
                false -> Target0
            end,
            R15bP = case al_truthy(R15bOk) of
                true ->
                    xa_be_x64_r15b_cand_p(AirLFn0, Target1, Td, Cmod, DataMap);
                false -> nil
            end,
            Target = case al_truthy(R15bP) of
                true -> xa_be_x64_r15b_target(Target1);
                false -> Target1
            end,
            EffNogc = case (not al_truthy(IsNhr)) of
                true -> NogcFns;
                false -> case (NogcFns =:= nil orelse NogcFns =:= []) of
                    true -> case al_truthy(xa_cmod_map_p(NhrTag)) of
                        true -> NhrTag;
                        false -> al_put(#{}, Fn0Name, true)
                    end;
                    false -> case al_truthy(xa_cmod_map_p(NhrTag)) of
                        true -> xa_obj_x64_str_set(maps:keys(NhrTag), NogcFns);
                        false -> case maps:is_key(Fn0Name, NogcFns) of
                            true -> NogcFns;
                            false -> al_put(NogcFns, Fn0Name, true)
                        end
                    end
                end
            end,
            Rm = xa_be_x64_ra_remat_ipra(AirLFn0, FastRaP, CheckP, Target, EffNogc, IpraM, FnLblMap),
            AirLFn = al_nth(0, Rm),
            MirRes = al_nth(1, Rm),
            Mfn = al_nth(0, MirRes),
            Vmap = al_nth(1, MirRes),
            VrepM = al_nth(2, MirRes),
            Bmap = al_nth(3, MirRes),
            CloSelfVids = al_nth(4, MirRes),
            RaRes = al_nth(2, Rm),
            RaChk = case al_truthy(CheckP) of
                true -> xa_air_ra_check_result(Mfn, Target, RaRes);
                false -> [true, nil]
            end,
            case al_null(al_nth(0, RaChk)) of
                true -> xa_air_err(("Post-RA check failed in " ++ (xa_air_fn_name(AirLFn) ++ (": " ++ xa_be_x64_join_errs(al_nth(1, RaChk))))));
                false ->
                    Fname = xa_air_fn_name(AirLFn),
                    FnLbl = xa_be_x64_fn_lbl(Fname, FnLblMap),
                    Fattrs = xa_air_fn_attrs(AirLFn),
                    NoguardP = xa_air_v_has_attr_p(Fattrs, "noguard"),
                    EntryAliases = xa_be_x64_fn_entry_aliases(Fattrs, nil),
                    Blks = xa_air_fn_blocks(AirLFn),
                    Nblks = xa_air_v_nblks(Blks),
                    BlRes = xa_be_x64_reserve_blk_lbls(Nblks, Cmod),
                    BlkLblMap = al_car(BlRes),
                    Cmod1 = al_cdr(BlRes),
                    LocMap = xa_air_ra_res_loc_map(RaRes),
                    UseCntM = xa_be_x64_count_fn_uses(Blks, Nblks, Vmap, al_len(xa_air_ra_mfn_vregs(Mfn))),
                    BjoinM = xa_be_x64_map_or_nil(xa_be_x64_build_bool_joins(Blks, 0, Nblks, UseCntM, #{})),
                    EmitOrd0 = xa_be_x64_partition_cold_order_ex(xa_air_ra_res_order(RaRes), Blks, BjoinM, nil, nil),
                    EmitOrd = xa_be_x64_r3_latch_fallthrough(EmitOrd0, Blks, AirLFn),
                    LeafPlan = xa_be_leaf_c_abi_plan(DataMap),
                    Xcands = case ((not (Td =:= nil orelse Td =:= [])) andalso
                        al_truthy(xa_tgt_win64_abi_p(Td)) andalso
                        (not al_null(xa_be_leaf_ctx_of(DataMap)))) of
                        true -> [5, 4, 3, 2, 1, 0];
                        false -> nil
                    end,
                    Fmode0 = case (not (LeafPlan =:= nil orelse LeafPlan =:= [])) of
                        true -> 'force-frame';
                        false -> 'try-frameless'
                    end,
                    Fr0 = xa_be_x64_fr_with_xmm_cands(
                        xa_be_x64_fr_with_scratch(xa_be_x64_build_frame_opts(AirLFn, Mfn, RaRes, VrepM, Fmode0), Target),
                        Xcands
                    ),
                    Res0 = xa_be_x64_emit_fn_body_sv_td(
                        AirLFn,
                        RaRes,
                        LocMap,
                        Vmap,
                        Fr0,
                        FnLblMap,
                        DataMap,
                        FnLbl,
                        EntryAliases,
                        NoguardP,
                        BlkLblMap,
                        Bmap,
                        UseCntM,
                        BjoinM,
                        EmitOrd,
                        Target,
                        CloSelfVids,
                        Cmod1,
                        SvM,
                        Td
                    ),
                    NeedRetry = case al_truthy(xa_be_x64_fr_frameless_p(Fr0)) of
                        true ->
                            xa_be_x64_ir_uses_neg_rbp_p(al_car(Res0));
                        false -> nil
                    end,
                    Fr = case al_truthy(NeedRetry) of
                        true ->
                            xa_be_x64_fr_with_xmm_cands(
                                xa_be_x64_fr_with_scratch(
                                    xa_be_x64_build_frame_opts(AirLFn, Mfn, RaRes, VrepM, 'force-frame'),
                                    Target
                                ),
                                Xcands
                            );
                        false -> Fr0
                    end,
                    Res1 = case al_truthy(NeedRetry) of
                        true ->
                            xa_be_x64_emit_fn_body_sv_td(
                                AirLFn,
                                RaRes,
                                LocMap,
                                Vmap,
                                Fr,
                                FnLblMap,
                                DataMap,
                                FnLbl,
                                EntryAliases,
                                NoguardP,
                                BlkLblMap,
                                Bmap,
                                UseCntM,
                                BjoinM,
                                EmitOrd,
                                Target,
                                CloSelfVids,
                                Cmod1,
                                SvM,
                                Td
                            );
                        false -> Res0
                    end,
                    IrList = case (al_truthy(R15bP) andalso al_truthy(xa_be_x64_r15b_has_mv_reset_p(al_car(Res1)))) of
                        true -> xa_be_x64_r15b_move_mv_reset(al_car(Res1), true, nil);
                        false -> al_car(Res1)
                    end,
                    NewCmod = al_cdr(Res1),
                    NVregs = al_len(xa_air_ra_mfn_vregs(Mfn)),
                    NGcSlots = xa_be_x64_fr_n_tot(Fr),
                    TotBytes = xa_be_x64_fr_tot_bytes(Fr),
                    Pushi0 = xa_be_x64_ir_first_pushi(IrList),
                    NGcMin = case (is_number(Pushi0) andalso (Pushi0 < NGcSlots) andalso al_truthy(xa_cmod_o2_p(Cmod1))) of
                        true -> xa_list_len(xa_be_x64_fr_saved_roots(Fr));
                        false -> NGcSlots
                    end,
                    MinGuard = case al_truthy(xa_be_x64_fr_frameless_p(Fr)) of
                        true -> 0;
                        false -> al_wrap((TotBytes + 16))
                    end,
                    Chk = case al_truthy(CheckP) of
                        true -> xa_be_x64_check_ir_full(IrList, xa_be_x64_fr_counted_p(Fr), NGcMin, NoguardP, MinGuard);
                        false -> [true]
                    end,
                    case (al_truthy(R15bP) andalso
                        ((not al_truthy(xa_be_x64_r15b_ir_ok_p(IrList, true, xa_be_x64_r15b_lbls(IrList, #{}), nil, nil))) orelse
                            (al_truthy(xa_be_x64_r15b_uses_r15_p(IrList)) andalso
                                (not al_truthy(xa_be_x64_r15b_frame_ok_p(IrList)))) orelse
                            (not (xa_cmod_xcmquos(NewCmod) =:= xa_cmod_xcmquos(Cmod))))) of
                        true -> xa_be_x64_compile_fn_legalized_b(
                            AirLFn0,
                            FnLblMap,
                            DataMap,
                            Cmod,
                            FastRaP,
                            CheckP,
                            Target0,
                            SvM,
                            Td,
                            NogcFns,
                            NhrCtx,
                            IpraM,
                            nil
                        );
                        false -> case al_null(al_car(Chk)) of
                            true -> xa_air_err(("Post-emission IR check failed in " ++ (Fname ++ (": " ++ xa_be_x64_join_errs(al_cdr(Chk))))));
                            false -> xa_air_ok(
                                [
                                    IrList,
                                    NewCmod,
                                    [
                                        NVregs,
                                        NGcSlots,
                                        TotBytes,
                                        xa_air_ra_res_mode(RaRes),
                                        case al_truthy(CheckP) of
                                            true -> [xa_be_x64_fr_counted_p(Fr), NGcMin, NoguardP, MinGuard];
                                            false -> nil
                                        end,
                                        case (not (LeafPlan =:= nil orelse LeafPlan =:= [])) of
                                            true -> xa_be_x64_leaf_param_homes(AirLFn, LeafPlan, LocMap, Vmap, Fr);
                                            false -> nil
                                        end
                                    ]
                                ]
                            )
                        end
                    end
            end
        end
    end.

%% Re-run the post-emission check on a checked function's peepholed IR, the instructions the assembler encodes, with
%% the frame facts its compile meta carries; nil when it passes, else the diagnostic (also when the facts are absent).
xa_be_x64_final_ir_err(Fname, Ir, Meta) ->
    Ca = xa_nth_safe(4, Meta),
    Chk = case (is_list(Ca) andalso Ca =/= []) of
        true -> xa_be_x64_check_ir_full(Ir, al_nth(0, Ca), al_nth(1, Ca), al_nth(2, Ca), al_nth(3, Ca));
        false -> [nil | ["no post-emission frame facts"]]
    end,
    case al_truthy(al_car(Chk)) of
        true -> nil;
        false -> ("Post-peephole IR check failed in " ++ (Fname ++ (": " ++ xa_be_x64_join_errs(al_cdr(Chk)))))
    end.

%% Lower one ABI-checked AIR-L function with optional module-wide single-value map `sv-m` and target descriptor `td`.
xa_be_x64_compile_fn_ra_sv_td(AirLFn0, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, SvM, Td, NogcFns) ->
    xa_be_x64_compile_fn_ra_sv_td_nhr(
        AirLFn0,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        Target,
        SvM,
        Td,
        NogcFns,
        local
    ).

%% Lower one ABI-checked AIR-L function with optional module-wide single-value map `sv-m`.
xa_be_x64_compile_fn_ra_sv(AirLFn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, SvM) ->
    xa_be_x64_compile_fn_ra_sv_td(
        AirLFn,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        Target,
        SvM,
        nil,
        nil
    ).

%% Lower one ABI-checked AIR-L function: MIR build, full or fast RA, optional post-RA check, optimistic frameless
%% emission with automatic framed retry on negative-rbp access, and IR check.
xa_be_x64_compile_fn_ra(AirLFn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target) ->
    xa_be_x64_compile_fn_ra_sv(AirLFn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, nil).

%% Compile one AIR-L function to x86-64 IR using the default x86-64 RA target descriptor and caller-chosen check flags.
xa_be_x64_compile_fn_opts(AirLFn, FnLblMap, DataMap, Cmod, FastRaP, CheckP) ->
    xa_be_x64_compile_fn_with_tgt(
        AirLFn,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        xa_air_ra_target_x64()
    ).

%% Compile one AIR-L function to x86-64 IR with post-RA and post-emission checks enabled.
xa_be_x64_compile_fn(AirLFn, FnLblMap, DataMap, Cmod, FastRaP) ->
    xa_be_x64_compile_fn_opts(AirLFn, FnLblMap, DataMap, Cmod, FastRaP, true).

%% Build a lookup map from AIR module `(data name kind payload)` entries for constant lowering.
xa_be_x64_build_data_map_loop(Entries, Dm) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> Dm;
        false ->
            D = al_car(Entries),
            xa_be_x64_build_data_map_loop(
                al_cdr(Entries),
                al_put(Dm, al_str(al_nth(0, D)), [al_str(al_nth(1, D)), al_nth(2, D)])
            )
    end.

%% `(qid . cm)` for the quote of data label `lbl`: one shared quote per `vec` or finite `f64` label so out-of-line
%% and every inlined `h.const` load the same `eq`-identical object; `pair`/`map` data get one per reference.
xa_be_x64_data_quote(Kind, Lbl, Payload, Cm) ->
    case ((Kind =:= "vec") orelse
        ((Kind =:= "f64") andalso
            is_float(Payload) andalso
            al_null(xa_be_x64_float_special_bits(al_str(Payload))))) of
        true ->
            Hit = xa_cmod_quote_lbl_get(Lbl, Payload, Cm),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_cmod_add_quote_lbl(Lbl, Payload, xa_be_x64_norm_qval(Payload), Cm);
                false -> al_cons(Hit, Cm)
            end;
        false -> xa_cmod_add_quote(xa_be_x64_norm_qval(Payload), Cm)
    end.

%% Compile each function with the same module facts, while threading updated intern tables and, for raw-ABI leaves,
%% the interprocedural clobber facts (`ipra`, see xa-be-x64-ipra-init) that later call sites in the module reuse. The
%% caller peepholes the returned IR, so checked builds also check that peepholed form (xa-be-x64-final-ir-err).
%% Optional `keep-call-trap-p` (default `nil`) enforces direct call-trap preservation for `"rt_prim_oob"`.
% local
xa_be_x64_compile_mod_loop_facts_ex(Funcs, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, SvM, NogcFns, NhrCtx, Ipra, KeepCallTrapP, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> xa_air_ok([lists:reverse(Acc), Cmod]);
        false ->
            Res = xa_be_x64_compile_fn_with_facts_ipra(
                al_car(Funcs),
                FnLblMap,
                DataMap,
                Cmod,
                FastRaP,
                CheckP,
                Target,
                SvM,
                NogcFns,
                NhrCtx,
                case (Ipra =:= nil orelse Ipra =:= []) of
                    true -> nil;
                    false -> al_at(Ipra, 1)
                end
            ),
            case al_truthy(xa_air_err_p(Res)) of
                true -> Res;
                false ->
                    Payload = al_cdr(Res),
                    FnIr = xa_be_x64_peep_keep_call_trap(al_nth(0, Payload), KeepCallTrapP),
                    Cmod1 = al_nth(1, Payload),
                    E = case al_truthy(CheckP) of
                        true ->
                            xa_be_x64_final_ir_err(
                                xa_air_fn_name(al_car(Funcs)),
                                xa_be_x64_peep_keep_call_trap(xa_peephole_for_mod(FnIr, Cmod1), KeepCallTrapP),
                                al_nth(2, Payload)
                            );
                        false -> nil
                    end,
                    case al_truthy(E) of
                        true -> xa_air_err(E);
                        false ->
                            xa_be_x64_compile_mod_loop_facts_ex(
                                al_cdr(Funcs),
                                FnLblMap,
                                DataMap,
                                Cmod1,
                                FastRaP,
                                CheckP,
                                Target,
                                SvM,
                                NogcFns,
                                NhrCtx,
                                xa_be_x64_ipra_record(Ipra, al_car(Funcs), FnIr),
                                KeepCallTrapP,
                                al_cons(xa_be_x64_ipra_align(Ipra, al_car(Funcs), FnIr), Acc)
                            )
                    end
            end
    end.

%% Default module-compilation loop with `keep-call-trap-p = nil` for hosted builds and preassembled templates.
% local
xa_be_x64_compile_mod_loop_facts(Funcs, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, SvM, NogcFns, NhrCtx, Ipra, Acc) ->
    xa_be_x64_compile_mod_loop_facts_ex(
        Funcs,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        Target,
        SvM,
        NogcFns,
        NhrCtx,
        Ipra,
        nil,
        Acc
    ).

%% Starts each raw module leaf that other module functions call on a 32-byte boundary (`align32`, op 191): small hot
%% leaves at a 48 mod 64 start measurably starve the front end; entry points called only from outside stay packed.
xa_be_x64_ipra_align(Ipra, Fn, Ir) ->
    case ((Ipra =:= nil orelse Ipra =:= []) orelse (not maps:is_key(xa_air_fn_name(Fn), al_at(Ipra, 3)))) of
        true -> Ir;
        false -> al_cons([191], Ir)
    end.

%% Compute the GC and no-heap-regs facts once for all functions supplied to the module backend.
xa_be_x64_compile_mod_loop_tgt_sv(Funcs, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, SvM, Acc) ->
    NhrCtx = xa_be_x64_mk_nhr_ctx(Funcs, Target),
    xa_be_x64_compile_mod_loop_facts(
        Funcs,
        xa_be_x64_fpx_label_map(FnLblMap),
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        Target,
        SvM,
        xa_be_x64_compute_nogc_fns(Funcs),
        NhrCtx,
        case al_truthy(FastRaP) of
            true -> nil;
            false -> xa_be_x64_ipra_init(Funcs, NhrCtx)
        end,
        Acc
    ).

%% Compile every function in an AIR-L module sequentially while threading updated cmod intern tables.
xa_be_x64_compile_mod_loop_opts(Funcs, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Acc) ->
    xa_be_x64_compile_mod_loop_tgt_sv(
        Funcs,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        xa_air_ra_target_x64(),
        xa_be_x64_compute_sv_lbls(Funcs, FnLblMap),
        Acc
    ).

%% Verify and compile an entire AIR-L module to x86-64 IR lists with explicit privilege, check, and `keep-call-trap-p` flags.
xa_be_x64_compile_mod_full_opts_ex(AirLMod, FnLblMap, Cmod, FastRaP, AllowPrivP, VerifyP, CheckP, KeepCallTrapP) ->
    Vres = case al_truthy(VerifyP) of
        true -> xa_air_verify_mod_opts(AirLMod, AllowPrivP);
        false -> [true, nil]
    end,
    case al_null(al_nth(0, Vres)) of
        true -> xa_air_err(("AIR module verification failed: " ++ xa_be_x64_join_errs(al_nth(1, Vres))));
        false ->
            Dm = xa_be_x64_build_data_map_loop(xa_air_mod_data(AirLMod), #{}),
            Funcs = xa_air_mod_funcs(AirLMod),
            Target = xa_air_ra_target_x64(),
            SvM = xa_be_x64_compute_sv_lbls(Funcs, FnLblMap),
            NhrCtx = xa_be_x64_mk_nhr_ctx(Funcs, Target),
            xa_be_x64_compile_mod_loop_facts_ex(
                Funcs,
                xa_be_x64_fpx_label_map(FnLblMap),
                Dm,
                Cmod,
                FastRaP,
                CheckP,
                Target,
                SvM,
                xa_be_x64_compute_nogc_fns(Funcs),
                NhrCtx,
                case al_truthy(FastRaP) of
                    true -> nil;
                    false -> xa_be_x64_ipra_init(Funcs, NhrCtx)
                end,
                KeepCallTrapP,
                nil
            )
    end.

%% Verify and compile an entire AIR-L module to x86-64 IR lists with explicit privilege and check flags.
xa_be_x64_compile_mod_full_opts(AirLMod, FnLblMap, Cmod, FastRaP, AllowPrivP, VerifyP, CheckP) ->
    xa_be_x64_compile_mod_full_opts_ex(
        AirLMod,
        FnLblMap,
        Cmod,
        FastRaP,
        AllowPrivP,
        VerifyP,
        CheckP,
        nil
    ).

%% Verify and compile an AIR-L module with checks enabled and configurable privileged-op permission.
xa_be_x64_compile_mod_opts(AirLMod, FnLblMap, Cmod, FastRaP, AllowPrivP) ->
    xa_be_x64_compile_mod_full_opts(AirLMod, FnLblMap, Cmod, FastRaP, AllowPrivP, true, true).

%% Look up an external host symbol address, failing closed on names missing from `rt_jit_symtab`.
xa_be_x64_jit_lookup_ext(Sym, ExtTbl) ->
    Hit = maps:get(Sym, ExtTbl, nil),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> error(("Unknown x86-64 JIT symbol: " ++ al_str(Sym)));
        false -> Hit
    end.

%% True iff a rel32/RIP-relative reference from anywhere inside the 32 MiB (+64 KiB) JIT buffer at `jitvbase`
%% reaches `addr` without signed 32-bit displacement overflow.
xa_be_x64_jit_rel32_safe_p(Addr, Jitvbase) ->
    (((Addr - (Jitvbase + 33619968)) >= -2147483648) andalso ((Addr - Jitvbase) =< 2147483647)).

%% Record every string label defined in a normalized IR/data list (numeric labels stay function-local).
xa_be_x64_jit_collect_lbls(Insts, Tbl) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Tbl;
        false ->
            Ins = al_car(Insts),
            case ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= 0) andalso is_list(al_nth(1, Ins))) of
                true -> xa_be_x64_jit_collect_lbls(al_cdr(Insts), al_put(Tbl, al_nth(1, Ins), true));
                false -> xa_be_x64_jit_collect_lbls(al_cdr(Insts), Tbl)
            end
    end.

%% Record the string labels of every normalized function IR in `irs`.
xa_be_x64_jit_collect_irs_lbls(Irs, Tbl) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> Tbl;
        false -> xa_be_x64_jit_collect_irs_lbls(al_cdr(Irs), xa_be_x64_jit_collect_lbls(al_car(Irs), Tbl))
    end.

%% Add to `need` every string label that a label-referencing opcode in the normalized list `insts` names and the unit
%% does not define: `jmp`/`jmps`/`call`/`mov-ripr`/`quad-label` keep it in slot 1, `jcc`/`jccs`/`lea-rip`/`mov-rrip`
%% in slot 2 (exactly the forms `xa-be-x64-jit-rw-ins` and `xa-be-x64-jit-rewrite-data` resolve against the host).
xa_be_x64_jit_need_lbls(Insts, LocalLbls, Need) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Need;
        false ->
            Ins = al_car(Insts),
            Lbl = case al_car(Ins) of
                AlCase_1 when AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 17; AlCase_1 =:= 47 -> al_nth(1, Ins);
                AlCase_2 when AlCase_2 =:= 5; AlCase_2 =:= 6; AlCase_2 =:= 15; AlCase_2 =:= 16; AlCase_2 =:= 180 -> al_nth(2, Ins);
                _ -> nil
            end,
            xa_be_x64_jit_need_lbls(
                al_cdr(Insts),
                LocalLbls,
                case (is_list(Lbl) andalso (not maps:is_key(Lbl, LocalLbls)) andalso (not maps:is_key(Lbl, Need))) of
                    true -> al_put(Need, Lbl, true);
                    false -> Need
                end
            )
    end.

%% Collect the external labels referenced by every normalized function IR in `irs`.
xa_be_x64_jit_need_irs(Irs, LocalLbls, Need) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> Need;
        false ->
            xa_be_x64_jit_need_irs(
                al_cdr(Irs),
                LocalLbls,
                xa_be_x64_jit_need_lbls(al_car(Irs), LocalLbls, Need)
            )
    end.

%% Bind the host symbols a unit references to their `rt_jit_symtab` addresses in one pass over the alist. Only names in
%% `need` are inserted (a later duplicate wins, as in a full-table build), so a unit pays one hash probe per host
%% symbol instead of two full 1,100+ entry map builds; the result is both the external table and the assembler seed.
xa_be_x64_jit_ext_need(Symalist, Need, Tbl) ->
    case (Symalist =:= nil orelse Symalist =:= []) of
        true -> Tbl;
        false ->
            Ent = al_car(Symalist),
            xa_be_x64_jit_ext_need(
                al_cdr(Symalist),
                Need,
                case maps:is_key(al_car(Ent), Need) of
                    true -> al_put(Tbl, al_car(Ent), al_cdr(Ent));
                    false -> Tbl
                end
            )
    end.

%% Normalize every function IR in `irs` to numeric opcodes, preserving order.
xa_be_x64_jit_norm_irs(Irs, Acc) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_x64_jit_norm_irs(al_cdr(Irs), al_cons(xa_norm_insts(al_car(Irs)), Acc))
    end.

%% External target of a label operand: a string label not defined by the unit itself, else nil.
xa_be_x64_jit_ext_target(Lbl, LocalLbls) ->
    case (is_list(Lbl) andalso (not maps:is_key(Lbl, LocalLbls))) of
        true -> Lbl;
        false -> nil
    end.

%% Clear the hot and cold code accumulators of an xa-cmod. Plain functions stand in for `xa-cmod-upd` here: that
%% macro is defined in a later module, which the single-pass Stage-0 VM cannot expand inside this file.
xa_be_x64_cmod_reset_code(Mod) ->
    [nil | al_cons(nil, al_cdr(al_cdr(Mod)))].

%% Clear only the hot code accumulator of an xa-cmod, keeping its cold code, id counter, and metadata.
xa_be_x64_cmod_reset_hot(Mod) ->
    al_cons(nil, al_cdr(Mod)).

%% Set the pure flag (metadata slot 20) and `xcmo2` (slot 21) of an xa-cmod, as for sandboxed JIT modules.
xa_be_x64_cmod_set_pure_o2(Mod, O2val) ->
    xa_cmod_with_v(Mod, al_put(al_put(al_cdr(al_cdr(al_cdr(Mod))), 20, true), 21, O2val)).

%% First veneer id at or after `id` whose `.Ljit_ven_<id>` label collides with no unit-local or external label.
xa_be_x64_jit_free_ven_id(Id, LocalLbls, ExtTbl) ->
    Vlbl = (".Ljit_ven_" ++ al_str(Id)),
    case (maps:is_key(Vlbl, LocalLbls) orelse maps:is_key(Vlbl, ExtTbl)) of
        true -> xa_be_x64_jit_free_ven_id(al_wrap((Id + 1)), LocalLbls, ExtTbl);
        false -> Id
    end.

%% Return (label next-id ven-map ven-rev) for the deduplicated register-free far veneer
%% `jmp qword ptr [rip + 2]; ud2; .quad addr` (`FF 25 02 00 00 00 0F 0B` = 796855659068007935 LE + 8-byte addr).
%% Preserves every GPR (including r11 live into rt_tail_guard / rt_tail_guard_chk), flags, and stack.
xa_be_x64_jit_add_veneer(Sym, Jc, NextId, VenMap, VenRev) ->
    Hit = maps:get(Sym, VenMap, nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> [Hit, NextId, VenMap, VenRev];
        false ->
            Addr = xa_be_x64_jit_lookup_ext(Sym, al_nth(1, Jc)),
            Vid = xa_be_x64_jit_free_ven_id(NextId, al_nth(0, Jc), al_nth(1, Jc)),
            Vlbl = (".Ljit_ven_" ++ al_str(Vid)),
            VenRev2 = [[46, Addr] | [[46, 796855659068007935] | al_cons([0, Vlbl], VenRev)]],
            [Vlbl, al_wrap((Vid + 1)), al_put(VenMap, Sym, Vlbl), VenRev2]
    end.

%% Rewrite one branch (`op`/`cc` prefix + external `ext`) as a rel32 form when near, else through a far veneer;
%% short rel8 forms are widened since external targets are never within rel8 range.
xa_be_x64_jit_rw_branch(Wop, Cc, Ext, Jc, NextId, VenMap, VenRev, Acc) ->
    Addr = xa_be_x64_jit_lookup_ext(Ext, al_nth(1, Jc)),
    case al_truthy(xa_be_x64_jit_rel32_safe_p(Addr, al_nth(2, Jc))) of
        true ->
            [
                al_cons(case (Cc =:= nil orelse Cc =:= []) of
                    true -> [Wop, Ext];
                    false -> [Wop, Cc, Ext]
                end, Acc),
                NextId,
                VenMap,
                VenRev
            ];
        false ->
            Vr = xa_be_x64_jit_add_veneer(Ext, Jc, NextId, VenMap, VenRev),
            Vlbl = al_nth(0, Vr),
            [
                al_cons(case (Cc =:= nil orelse Cc =:= []) of
                    true -> [Wop, Vlbl];
                    false -> [Wop, Cc, Vlbl]
                end, Acc),
                al_nth(1, Vr),
                al_nth(2, Vr),
                al_nth(3, Vr)
            ]
    end.

%% Rewrite one normalized instruction against the JIT link context `jc` = (local-lbls ext-tbl jitvbase), returning
%% (acc next-id ven-map ven-rev): far `lea-rip`/`mov-rrip` become `movabs` (+ load), far `mov-ripr` stores go
%% through r11, and external `quad-label` words become absolute quads.
xa_be_x64_jit_rw_ins(Ins, Jc, NextId, VenMap, VenRev, Acc) ->
    Op = al_car(Ins),
    LocalLbls = al_nth(0, Jc),
    ExtTbl = al_nth(1, Jc),
    Jitvbase = al_nth(2, Jc),
    case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9)) of
        true -> Ext = xa_be_x64_jit_ext_target(al_nth(1, Ins), LocalLbls),
        case (Ext =:= nil orelse Ext =:= []) of
            true -> [al_cons(Ins, Acc), NextId, VenMap, VenRev];
            false ->
                xa_be_x64_jit_rw_branch(
                    case (Op =:= 9) of
                        true -> 9;
                        false -> 7
                    end,
                    nil,
                    Ext,
                    Jc,
                    NextId,
                    VenMap,
                    VenRev,
                    Acc
                )
        end;
        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
            true -> Ext_1 = xa_be_x64_jit_ext_target(al_nth(2, Ins), LocalLbls),
            case (Ext_1 =:= nil orelse Ext_1 =:= []) of
                true -> [al_cons(Ins, Acc), NextId, VenMap, VenRev];
                false -> xa_be_x64_jit_rw_branch(5, al_nth(1, Ins), Ext_1, Jc, NextId, VenMap, VenRev, Acc)
            end;
            false -> case ((Op =:= 15) orelse (Op =:= 16)) of
                true -> Ext_2 = xa_be_x64_jit_ext_target(al_nth(2, Ins), LocalLbls),
                case (Ext_2 =:= nil orelse Ext_2 =:= []) of
                    true -> [al_cons(Ins, Acc), NextId, VenMap, VenRev];
                    false ->
                        Addr = xa_be_x64_jit_lookup_ext(Ext_2, ExtTbl),
                        Reg = al_nth(1, Ins),
                        case al_truthy(xa_be_x64_jit_rel32_safe_p(Addr, Jitvbase)) of
                            true -> [al_cons(Ins, Acc), NextId, VenMap, VenRev];
                            false -> case (Op =:= 15) of
                                true -> [al_cons([4, Reg, Addr], Acc), NextId, VenMap, VenRev];
                                false -> [[[2, Reg, Reg, 0] | al_cons([4, Reg, Addr], Acc)], NextId, VenMap, VenRev]
                            end
                        end
                end;
                false -> case (Op =:= 17) of
                    true -> Ext_3 = xa_be_x64_jit_ext_target(al_nth(1, Ins), LocalLbls),
                    case (Ext_3 =:= nil orelse Ext_3 =:= []) of
                        true -> [al_cons(Ins, Acc), NextId, VenMap, VenRev];
                        false ->
                            Addr_1 = xa_be_x64_jit_lookup_ext(Ext_3, ExtTbl),
                            Reg_1 = al_nth(2, Ins),
                            case al_truthy(xa_be_x64_jit_rel32_safe_p(Addr_1, Jitvbase)) of
                                true -> [al_cons(Ins, Acc), NextId, VenMap, VenRev];
                                false -> case (Reg_1 =:= 11) of
                                    true -> error("x86-64 JIT far mov-ripr from r11 unsupported");
                                    false -> [[[3, 11, 0, Reg_1] | al_cons([4, 11, Addr_1], Acc)], NextId, VenMap, VenRev]
                                end
                            end
                    end;
                    false -> case (Op =:= 180) of
                        true -> Ext_4 = xa_be_x64_jit_ext_target(al_nth(2, Ins), LocalLbls),
                        case (Ext_4 =:= nil orelse Ext_4 =:= []) of
                            true -> [al_cons(Ins, Acc), NextId, VenMap, VenRev];
                            false ->
                                Addr_2 = xa_be_x64_jit_lookup_ext(Ext_4, ExtTbl),
                                Reg_2 = al_nth(1, Ins),
                                case al_truthy(xa_be_x64_jit_rel32_safe_p(Addr_2, Jitvbase)) of
                                    true -> [al_cons(Ins, Acc), NextId, VenMap, VenRev];
                                    false -> [[[81, Reg_2, 11, 0] | al_cons([4, 11, Addr_2], Acc)], NextId, VenMap, VenRev]
                                end
                        end;
                        false -> case (Op =:= 47) of
                            true -> Ext_5 = xa_be_x64_jit_ext_target(al_nth(1, Ins), LocalLbls),
                            case (Ext_5 =:= nil orelse Ext_5 =:= []) of
                                true -> [al_cons(Ins, Acc), NextId, VenMap, VenRev];
                                false -> [al_cons([46, xa_be_x64_jit_lookup_ext(Ext_5, ExtTbl)], Acc), NextId, VenMap, VenRev]
                            end;
                            false -> [al_cons(Ins, Acc), NextId, VenMap, VenRev]
                        end
                    end
                end
            end
        end
    end.

%% Rewrite normalized function IR, threading veneer state only for opcodes with possible external references.
xa_be_x64_jit_rw_loop(Insts, Jc, NextId, VenMap, VenRev, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> [lists:reverse(Acc), NextId, VenMap, VenRev];
        false ->
            Ins = al_car(Insts),
            case al_car(Ins) of
                AlCase_1 when AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 17; AlCase_1 =:= 47; AlCase_1 =:= 180 -> R = xa_be_x64_jit_rw_ins(Ins, Jc, NextId, VenMap, VenRev, Acc),
                xa_be_x64_jit_rw_loop(al_cdr(Insts), Jc, al_nth(1, R), al_nth(2, R), al_nth(3, R), al_nth(0, R));
                _ -> xa_be_x64_jit_rw_loop(al_cdr(Insts), Jc, NextId, VenMap, VenRev, al_cons(Ins, Acc))
            end
    end.

%% Resolve external `quad-label` words in JIT data to absolute host addresses (all data references are absolute).
xa_be_x64_jit_rewrite_data(Dforms, LocalLbls, ExtTbl, Acc) ->
    case (Dforms =:= nil orelse Dforms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Dforms),
            Ext = case (al_car(Ins) =:= 47) of
                true -> xa_be_x64_jit_ext_target(al_nth(1, Ins), LocalLbls);
                false -> nil
            end,
            xa_be_x64_jit_rewrite_data(
                al_cdr(Dforms),
                LocalLbls,
                ExtTbl,
                al_cons(case (Ext =:= nil orelse Ext =:= []) of
                    true -> Ins;
                    false -> [46, xa_be_x64_jit_lookup_ext(Ext, ExtTbl)]
                end, Acc)
            )
    end.

%% Rewrite and stream each function IR into `sst` (per-function numeric label scopes), threading veneer state;
%% returns (sst next-id ven-map ven-rev).
xa_be_x64_jit_stream_irs(Irs, Jc, NextId, VenMap, VenRev, Sst) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> [Sst, NextId, VenMap, VenRev];
        false ->
            Rw = xa_be_x64_jit_rw_loop(al_car(Irs), Jc, NextId, VenMap, VenRev, nil),
            xa_be_x64_jit_stream_irs(
                al_cdr(Irs),
                Jc,
                al_nth(1, Rw),
                al_nth(2, Rw),
                al_nth(3, Rw),
                xa_stream_add_fn_ir(al_nth(0, Rw), al_nth(2, Jc), Sst)
            )
    end.

%% Link user, init, and top-level IR plus data into a W^X JIT package at `jitvbase`: user functions precede
%% `xa_init_program` (the backtrace symbolization bound), top-level code and far veneers follow it. The host-symbol
%% table holds only the externals the unit references (per call, so nothing is shared or stale across threads or
%% units); it doubles as the assembler seed since no referenced external is a unit-local label.
xa_be_x64_emit_jit(UIrs, InitIr, TopIrs, Udata, Symalist, Jitvbase) ->
    UN = xa_be_x64_jit_norm_irs(UIrs, nil),
    InitN = xa_norm_insts(InitIr),
    TopN = xa_be_x64_jit_norm_irs(TopIrs, nil),
    UdataN = xa_norm_insts(Udata),
    LocalLbls = begin
        _Th1 = #{},
        _Th2 = xa_be_x64_jit_collect_irs_lbls(UN, _Th1),
        _Th3 = xa_be_x64_jit_collect_lbls(InitN, _Th2),
        _Th4 = xa_be_x64_jit_collect_irs_lbls(TopN, _Th3),
        xa_be_x64_jit_collect_lbls(UdataN, _Th4)
    end,
    Need = begin
        _Th1_1 = #{},
        _Th2_1 = xa_be_x64_jit_need_irs(UN, LocalLbls, _Th1_1),
        _Th3_1 = xa_be_x64_jit_need_lbls(InitN, LocalLbls, _Th2_1),
        _Th4_1 = xa_be_x64_jit_need_irs(TopN, LocalLbls, _Th3_1),
        xa_be_x64_jit_need_lbls(UdataN, LocalLbls, _Th4_1)
    end,
    ExtTbl = case (al_len(Need) =:= 0) of
        true -> #{};
        false -> xa_be_x64_jit_ext_need(Symalist, Need, #{})
    end,
    Jc = [LocalLbls, ExtTbl, Jitvbase],
    Sst0 = xa_stream_new(0, ExtTbl),
    R1 = xa_be_x64_jit_stream_irs(UN, Jc, 0, #{}, nil, Sst0),
    R2 = xa_be_x64_jit_stream_irs([InitN], Jc, al_nth(1, R1), al_nth(2, R1), al_nth(3, R1), al_nth(0, R1)),
    R3 = xa_be_x64_jit_stream_irs(TopN, Jc, al_nth(1, R2), al_nth(2, R2), al_nth(3, R2), al_nth(0, R2)),
    VenRev = al_nth(3, R3),
    Sst4 = case (VenRev =:= nil orelse VenRev =:= []) of
        true -> al_nth(0, R3);
        false -> xa_stream_add_ir(lists:reverse(VenRev), Jitvbase, al_nth(0, R3))
    end,
    xa_stream_finish_jit(Sst4, xa_be_x64_jit_rewrite_data(UdataN, LocalLbls, ExtTbl, nil), Jitvbase).

%% Synthesize the JIT unit's `xa_init_program`: frame-sized gs:[504] stack check, sandbox fuel tick, counted frame,
%% symbol/bigint/quote init, the rt_w2s_jit_init_freeze hook (non-sandbox units: a multicore CLI unit's constants go
%% to the perm heap before any top-level form runs), then a call to the post-init top-level function (no standalone
%% const freeze or sandbox-worker skip: those belong to the host binary); returns (cmod . peepholed-ir).
xa_be_x64_jit_init_program_ir(Cmod, TopFn, FnLblMap) ->
    Initregs = [3, 14, 15],
    Ctx0 = make_xa_fnctx("", "", nil, nil, 0, 0, nil, nil, nil, nil, nil, Initregs, 0, nil),
    Qmod0 = xa_be_x64_cmod_reset_code(Cmod),
    Rq = xa_init_quotes_loop(lists:reverse(xa_cmod_xcmquos(Qmod0)), Ctx0, Qmod0),
    Qmod1 = al_cdr(Rq),
    Quocode = lists:reverse(xa_cmod_xcmcode(Qmod1)),
    Smod2 = xa_be_x64_cmod_reset_hot(Qmod1),
    Objpfx = xa_cmod_xcmobjpfx(Smod2),
    Nslots0 = al_wrap((3 + xa_fnctx_xfcmaxslot(al_car(Rq)))),
    Nslots = case ((Nslots0 band 1) =:= 0) of
        true -> al_wrap((Nslots0 + 1));
        false -> Nslots0
    end,
    SbP = xa_cmod_sandbox_p(Smod2),
    _SbFchk = case (al_truthy(SbP) andalso (Nslots > 4096)) of
        true -> error("Sandbox frame size limit exceeded");
        false -> true
    end,
    SgSt = xa_be_x64_emit_stack_guard(
        al_wrap((8 * al_wrap((Nslots + 4)))),
        [[[0, "xa_init_program"]], nil, Smod2]
    ),
    B0 = al_nth(0, SgSt),
    Smod3 = al_nth(2, SgSt),
    B1 = case al_truthy(SbP) of
        true -> xa_asm(B0, mov_rgs(11, 328), sub_ri(11, 1), mov_gsr(328, 11), jcc("l", "rt_sandbox_fuel_err"));
        false -> B0
    end,
    B2 = xa_rt_pro_with(Nslots, 0, B1),
    B3 = xa_init_syms_buf(lists:reverse(xa_cmod_xcmsymord(Smod3)), Objpfx, B2),
    B4 = xa_init_bigs_buf(lists:reverse(xa_cmod_xcmbigord(Smod3)), Objpfx, B3),
    B5 = xa_rev_prepend(Quocode, B4),
    B5f = case al_truthy(SbP) of
        true -> B5;
        false -> xa_asm(B5, call("rt_w2s_jit_init_freeze"))
    end,
    B6 = case al_null(xa_cmod_xcmtops(Smod3)) of
        true -> B5f;
        false -> xa_asm(B5f, call(xa_be_x64_fn_lbl(TopFn, FnLblMap)))
    end,
    B7 = xa_rt_epi_onto(B6),
    al_cons(Smod3, xa_peephole_for_mod(lists:reverse(B7), Smod3)).

%% Compile AIR-L functions to peepholed x86-64 IR lists one after another (`o2-peep-p`: the AOT O2 peephole used for
%% non-sandbox user code, else the module peephole), threading cmod intern tables; returns (irs . cmod).
xa_be_x64_jit_compile_irs_seq(Funcs, FnLblMap, DataMap, Cmod, FastRaP, CheckP, O2PeepP, Target, NogcFns, NhrCtx, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(lists:reverse(Acc), Cmod);
        false ->
            Res = xa_be_x64_compile_fn_with_facts_nhr(
                al_car(Funcs),
                FnLblMap,
                DataMap,
                Cmod,
                FastRaP,
                CheckP,
                Target,
                nil,
                NogcFns,
                NhrCtx
            ),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    Cmod1 = xa_be_x64_cmod_reset_hot(al_nth(1, Payload)),
                    Ir = al_nth(0, Payload),
                    Opt = case al_truthy(O2PeepP) of
                        true -> xa_peephole_o2(Ir);
                        false -> xa_peephole_for_mod(Ir, Cmod1)
                    end,
                    xa_be_x64_jit_compile_irs_seq(
                        al_cdr(Funcs),
                        FnLblMap,
                        DataMap,
                        Cmod1,
                        FastRaP,
                        CheckP,
                        O2PeepP,
                        Target,
                        NogcFns,
                        NhrCtx,
                        al_cons(Opt, Acc)
                    )
            end
    end.

%% Label-id span reserved for each parallel JIT codegen chunk (chunk k counts up from `id0 + (k+1) * span`), so worker
%% labels never collide; a chunk that would outgrow it fails closed in `xa-be-x64-jit-par-merge`.
xa_be_x64_jit_par_span() ->
    10000000.

%% Worker cmod for one chunk: the fork-time module (its intern maps resolve what earlier code interned) with empty code,
%% cold code, intern order lists, quotes and data, and the chunk's private label-id base.
xa_be_x64_jit_par_cmod(Mod, BaseId) ->
    V = al_cdr(al_cdr(al_cdr(Mod))),
    [nil | [nil | al_cons(BaseId, al_put(al_put(al_put(al_put(al_put(V, 7, nil), 9, nil), 11, nil), 12, nil), 13, nil))]].

%% `pmap-vec` worker: compile one contiguous chunk of functions in order, exactly as the sequential loop would from the
%% fork-time module; returns #(irs symord strord bigord quos data cold base-id final-id), the lists holding only
%% what the chunk added (newest first).
xa_be_x64_jit_par_chunk(Task) ->
    R = xa_be_x64_jit_compile_irs_seq(
        al_at(Task, 1),
        al_at(Task, 3),
        al_at(Task, 4),
        al_at(Task, 2),
        al_at(Task, 5),
        al_at(Task, 6),
        al_at(Task, 7),
        xa_air_ra_target_x64(),
        al_at(Task, 8),
        al_at(Task, 9),
        nil
    ),
    Cm = al_cdr(R),
    al_vec([
        al_car(R),
        xa_cmod_xcmsymord(Cm),
        xa_cmod_xcmstrord(Cm),
        xa_cmod_xcmbigord(Cm),
        xa_cmod_xcmquos(Cm),
        xa_cmod_xcmdata(Cm),
        xa_cmod_xcmcold(Cm),
        al_at(Task, 0),
        xa_cmod_xcmid(Cm)
    ]).

%% Build the contiguous, order-preserving chunk tasks from the chunk lists of `xa-be-x64-jit-par-split`.
xa_be_x64_jit_par_tasks(Chunks, K, Id0, Cmod, FnLblMap, DataMap, FastRaP, CheckP, O2PeepP, NogcFns, NhrCtx, Acc) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Base = al_wrap((Id0 + al_wrap((al_wrap((K + 1)) * xa_be_x64_jit_par_span())))),
            xa_be_x64_jit_par_tasks(
                al_cdr(Chunks),
                al_wrap((K + 1)),
                Id0,
                Cmod,
                FnLblMap,
                DataMap,
                FastRaP,
                CheckP,
                O2PeepP,
                NogcFns,
                NhrCtx,
                al_cons(al_vec([
                    Base,
                    al_car(Chunks),
                    xa_be_x64_jit_par_cmod(Cmod, Base),
                    FnLblMap,
                    DataMap,
                    FastRaP,
                    CheckP,
                    O2PeepP,
                    NogcFns,
                    NhrCtx
                ]), Acc)
            )
    end.

%% Codegen cost proxy of one AIR-L function: its instruction count plus one per block.
xa_be_x64_jit_fn_weight_loop(Blks, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_be_x64_jit_fn_weight_loop(
                Blks,
                al_wrap((I + 1)),
                N,
                al_wrap((Acc + al_wrap((1 + xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(Blks, I)))))))
            )
    end.

%% Weights of `funcs` in order.
xa_be_x64_jit_fn_weights(Funcs, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Blks = xa_air_fn_blocks(al_car(Funcs)),
            xa_be_x64_jit_fn_weights(
                al_cdr(Funcs),
                al_cons(xa_be_x64_jit_fn_weight_loop(Blks, 0, xa_air_v_nblks(Blks), 0), Acc)
            )
    end.

%% Index of the first chunk boundary `j*wt/k` (j <= k) that cumulative weight `c` has not reached.
xa_be_x64_jit_par_next_j(C, K, Wt, J) ->
    case ((J < K) andalso (al_wrap((C * K)) >= al_wrap((J * Wt)))) of
        true -> xa_be_x64_jit_par_next_j(C, K, Wt, al_wrap((J + 1)));
        false -> J
    end.

%% Cut `funcs` (weights `ws`, total `wt`) into at most `k` contiguous non-empty chunks of about `wt/k` weight each,
%% closing a chunk once the running weight `c` passes the next boundary; deterministic in the input alone.
xa_be_x64_jit_par_split(Funcs, Ws, K, Wt, C, J, Cur, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true ->
            lists:reverse(case (Cur =:= nil orelse Cur =:= []) of
    true -> Acc;
    false -> al_cons(lists:reverse(Cur), Acc)
end);
        false ->
            C1 = al_wrap((C + al_car(Ws))),
            Cur1 = al_cons(al_car(Funcs), Cur),
            case ((J < K) andalso (al_wrap((C1 * K)) >= al_wrap((J * Wt)))) of
                true ->
                    xa_be_x64_jit_par_split(
                        al_cdr(Funcs),
                        al_cdr(Ws),
                        K,
                        Wt,
                        C1,
                        xa_be_x64_jit_par_next_j(C1, K, Wt, J),
                        nil,
                        al_cons(lists:reverse(Cur1), Acc)
                    );
                false -> xa_be_x64_jit_par_split(al_cdr(Funcs), al_cdr(Ws), K, Wt, C1, J, Cur1, Acc)
            end
    end.

%% Sum of a weight list.
xa_be_x64_jit_sum(Ws, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Acc;
        false -> xa_be_x64_jit_sum(al_cdr(Ws), al_wrap((Acc + al_car(Ws))))
    end.

%% Fold one chunk's new intern entries (`fwd`, oldest first) into the module table `tbl` and order list `mord`: a key
%% that an earlier chunk already interned keeps the module's id, and the chunk's label (`pfx` + id) for it is mapped to
%% the module label in `ren`, exactly the dedup a sequential compile performs; returns (tbl mord ren).
xa_be_x64_jit_par_merge_ord(Fwd, Pfx, Mod, Tbl, Mord, Ren) ->
    case (Fwd =:= nil orelse Fwd =:= []) of
        true -> [Tbl, Mord, Ren];
        false ->
            It = al_car(Fwd),
            Hit = xa_sb_get_val(al_cdr(It), Tbl),
            case (Hit =:= nil orelse Hit =:= []) of
                true ->
                    xa_be_x64_jit_par_merge_ord(
                        al_cdr(Fwd),
                        Pfx,
                        Mod,
                        xa_sb_put(al_cdr(It), al_car(It), Tbl),
                        al_cons(It, Mord),
                        Ren
                    );
                false ->
                    xa_be_x64_jit_par_merge_ord(
                        al_cdr(Fwd),
                        Pfx,
                        Mod,
                        Tbl,
                        Mord,
                        al_put(Ren, xa_obj_sym(Pfx, al_car(It), Mod), xa_obj_sym(Pfx, Hit, Mod))
                    )
            end
    end.

%% The renamed label operand of one IR instruction (label-bearing opcodes as in `xa-be-x64-jit-need-lbls`, symbolic or
%% numeric), or nil when it carries no label from `ren`.
xa_be_x64_jit_par_ren_lbl(Ins, Ren) ->
    Op = case is_number(al_car(Ins)) of
        true -> al_car(Ins);
        false -> xa_op_id(al_car(Ins))
    end,
    case Op of
        AlCase_1 when AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 17; AlCase_1 =:= 47 -> maps:get(al_nth(1, Ins), Ren, nil);
        AlCase_2 when AlCase_2 =:= 5; AlCase_2 =:= 6; AlCase_2 =:= 15; AlCase_2 =:= 16 -> maps:get(al_nth(2, Ins), Ren, nil);
        _ -> nil
    end.

%% True when some instruction of `insts` references a label renamed in `ren`.
xa_be_x64_jit_par_ren_hit_p(Insts, Ren) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> nil;
        false -> case al_null(xa_be_x64_jit_par_ren_lbl(al_car(Insts), Ren)) of
            true -> xa_be_x64_jit_par_ren_hit_p(al_cdr(Insts), Ren);
            false -> true
        end
    end.

%% Rewrite the label operands of `insts` through `ren` (renamed instructions come out in numeric-opcode form).
xa_be_x64_jit_par_ren_insts(Insts, Ren, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Insts),
            Nl = xa_be_x64_jit_par_ren_lbl(Ins, Ren),
            Op = case is_number(al_car(Ins)) of
                true -> al_car(Ins);
                false -> xa_op_id(al_car(Ins))
            end,
            xa_be_x64_jit_par_ren_insts(
                al_cdr(Insts),
                Ren,
                al_cons(case (Nl =:= nil orelse Nl =:= []) of
                    true -> Ins;
                    false -> case al_truthy(case Op of
                        AlCase_1 when AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 17; AlCase_1 =:= 47 -> true;
                        _ -> nil
                    end) of
                        true -> [Op | al_cons(Nl, al_cdr(al_cdr(Ins)))];
                        false -> [Op | [al_nth(1, Ins) | al_cons(Nl, al_cdr(al_cdr(al_cdr(Ins))))]]
                    end
                end, Acc)
            )
    end.

%% Apply `ren` to each function IR of a chunk, copying only the IRs that reference a renamed label.
xa_be_x64_jit_par_ren_irs(Irs, Ren, Acc) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_x64_jit_par_ren_irs(
                al_cdr(Irs),
                Ren,
                al_cons(case al_truthy(xa_be_x64_jit_par_ren_hit_p(al_car(Irs), Ren)) of
                    true -> xa_be_x64_jit_par_ren_insts(al_car(Irs), Ren, nil);
                    false -> al_car(Irs)
                end, Acc)
            )
    end.

%% Merge chunk results in chunk order into the fork-time module `mod`: intern entries are deduplicated and renamed as
%% above, quotes, data and cold code are prepended chunk by chunk, so the module and every IR match what the
%% sequential loop produces up to label names; returns (irs . cmod) with the id counter past every chunk's span.
xa_be_x64_jit_par_merge(ResVec, Idx, Mod, Syms, Symord, Strs, Strord, Bigs, Bigord, Quos, Data, Cold, IrsRev) ->
    case (Idx >= al_len(ResVec)) of
        true ->
            V = al_cdr(al_cdr(al_cdr(Mod))),
            [lists:reverse(IrsRev) | [nil | [Cold | al_cons(al_wrap((xa_cmod_xcmid(Mod) + al_wrap((al_wrap((Idx + 1)) * xa_be_x64_jit_par_span())))), al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(V, 6, Syms), 7, Symord), 8, Strs), 9, Strord), 10, Bigs), 11, Bigord), 12, Quos), 13, Data))]]];
        false ->
            Res = al_at(ResVec, Idx),
            case (al_at(Res, 8) >= al_wrap((al_at(Res, 7) + xa_be_x64_jit_par_span()))) of
                true -> error("x86-64 JIT parallel codegen: chunk label-id span exhausted");
                false ->
                    Ms = xa_be_x64_jit_par_merge_ord(lists:reverse(al_at(Res, 1)), "xsym_", Mod, Syms, Symord, #{}),
                    Mt = xa_be_x64_jit_par_merge_ord(lists:reverse(al_at(Res, 2)), "xstr_", Mod, Strs, Strord, al_nth(2, Ms)),
                    Mb = xa_be_x64_jit_par_merge_ord(lists:reverse(al_at(Res, 3)), "xbig_", Mod, Bigs, Bigord, al_nth(2, Mt)),
                    Ren = al_nth(2, Mb),
                    DupP = (al_len(Ren) > 0),
                    Cirs = case al_truthy(DupP) of
                        true -> xa_be_x64_jit_par_ren_irs(al_at(Res, 0), Ren, nil);
                        false -> al_at(Res, 0)
                    end,
                    Cdata = case al_truthy(DupP) of
                        true -> xa_be_x64_jit_par_ren_insts(al_at(Res, 5), Ren, nil);
                        false -> al_at(Res, 5)
                    end,
                    xa_be_x64_jit_par_merge(
                        ResVec,
                        al_wrap((Idx + 1)),
                        Mod,
                        al_nth(0, Ms),
                        al_nth(1, Ms),
                        al_nth(0, Mt),
                        al_nth(1, Mt),
                        al_nth(0, Mb),
                        al_nth(1, Mb),
                        xa_append_fast(al_at(Res, 4), Quos),
                        xa_append_fast(Cdata, Data),
                        xa_append_fast(al_at(Res, 6), Cold),
                        xa_rev_prepend(Cirs, IrsRev)
                    )
            end
    end.

%% Compile `n` (>= the parallel threshold) non-sandbox functions as up to `k` weight-balanced contiguous chunks over
%% `pmap-vec` (the pool claims chunks dynamically; the runtime runs them inline inside an `xa-jit-call`, a sandbox or a
%% non-main thread), then merge them deterministically. Quoted data labels are registered on the parent module first,
%% so chunks never build a second quote object for a label another chunk also references.
xa_be_x64_jit_par_compile_irs(Funcs, N, FnLblMap, DataMap, Cmod0, FastRaP, CheckP, O2PeepP) ->
    Cmod = xa_cmod_prereg_quote_dm(DataMap, Cmod0),
    Ws = xa_be_x64_jit_fn_weights(Funcs, nil),
    K = xa_be_x64_jit_par_nchunks(N),
    Chunks = xa_be_x64_jit_par_split(Funcs, Ws, K, xa_be_x64_jit_sum(Ws, 0), 0, 1, nil, nil),
    Tasks = xa_be_x64_jit_par_tasks(
        Chunks,
        0,
        xa_cmod_xcmid(Cmod),
        Cmod,
        FnLblMap,
        DataMap,
        FastRaP,
        CheckP,
        O2PeepP,
        xa_be_x64_compute_nogc_fns(Funcs),
        xa_be_x64_mk_nhr_ctx(Funcs, xa_air_ra_target_x64()),
        nil
    ),
    ResVec = pmap_vec(fun xa_be_x64_jit_par_chunk/1, Tasks),
    xa_be_x64_jit_par_merge(
        ResVec,
        0,
        Cmod,
        xa_cmod_xcmsyms(Cmod),
        xa_cmod_xcmsymord(Cmod),
        xa_cmod_xcmstrs(Cmod),
        xa_cmod_xcmstrord(Cmod),
        xa_cmod_xcmbigs(Cmod),
        xa_cmod_xcmbigord(Cmod),
        xa_cmod_xcmquos(Cmod),
        xa_cmod_xcmdata(Cmod),
        xa_cmod_xcmcold(Cmod),
        nil
    ).

%% Chunk count for `n` functions: about three functions per chunk, between 8 and 24, so the 8-thread pool can balance.
xa_be_x64_jit_par_nchunks(N) ->
    K = al_wrap(al_div(N, 3)),
    case (K < 8) of
        true -> 8;
        false -> case (K > 24) of
            true -> 24;
            false -> K
        end
    end.

%% Compile AIR-L functions to peepholed x86-64 IR lists, returning (irs . cmod). From 24 functions, non-sandbox units
%% fan out over parallel chunk workers whose deterministic merge yields the sequential loop's IRs and module tables up
%% to label names (so the linked package bytes are identical); sandbox units and smaller lists stay sequential.
xa_be_x64_jit_compile_irs(Funcs, FnLblMap, DataMap, Cmod, FastRaP, CheckP, O2PeepP, Target, Acc) ->
    N = case ((Acc =:= nil orelse Acc =:= []) andalso al_null(xa_cmod_sandbox_p(Cmod))) of
        true -> xa_list_len(Funcs);
        false -> 0
    end,
    case (N >= 24) of
        true -> xa_be_x64_jit_par_compile_irs(Funcs, N, FnLblMap, DataMap, Cmod, FastRaP, CheckP, O2PeepP);
        false ->
            xa_be_x64_jit_compile_irs_seq(
                Funcs,
                FnLblMap,
                DataMap,
                Cmod,
                FastRaP,
                CheckP,
                O2PeepP,
                Target,
                xa_be_x64_compute_nogc_fns(Funcs),
                xa_be_x64_mk_nhr_ctx(Funcs, Target),
                Acc
            )
    end.

%% Lower a prepared cmod through AIR (full H/L optimization, or verify-only with fast RA and post-RA checks for
%% sandboxes) to x86-64 and link a W^X JIT package; the top-level function and its lifted lambdas are split past
%% `xa_init_program` exactly like the AOT layout so top-level quotes and backtraces behave identically.
xa_be_x64_compile_jit_from_cmod(Cmod0, Symalist, Jitvbase) ->
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod0), 0),
    FnLblMap0 = xa_air_build_fn_lbl_map(Cmod0, TopFn),
    Lr = xa_air_l_lower_mod_cmod_opts(Cmod0, TopFn, ["jit", true, nil]),
    Hmod = case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false -> al_cdr(Lr)
    end,
    DataMap = xa_air_build_data_map_loop(xa_air_mod_data(Hmod), #{}),
    Sb = (not al_null(xa_cmod_sandbox_p(Cmod0))),
    Lmod = case al_truthy(Sb) of
        true -> xa_air_opt_verify_hmod(true, Hmod);
        false -> xa_air_opt_compile_hmod(nil, Hmod)
    end,
    Lfuncs = xa_air_mod_funcs(Lmod),
    FnLblMap = xa_air_reg_lifted_lams_loop(Lfuncs, FnLblMap0, 0),
    Cmod0b = xa_air_emit_lam_clos(Lfuncs, FnLblMap, TopFn, Cmod0),
    Target = xa_air_ra_target_x64(),
    FSp = xa_air_split_top_fn(Lfuncs, TopFn, xa_cmod_xcmfuns(Cmod0b), nil, nil),
    Upr = xa_be_x64_jit_compile_irs(
        al_car(FSp),
        FnLblMap,
        DataMap,
        Cmod0b,
        Sb,
        Sb,
        (not al_truthy(Sb)),
        Target,
        nil
    ),
    Tpr = xa_be_x64_jit_compile_irs(al_cdr(FSp), FnLblMap, DataMap, al_cdr(Upr), Sb, Sb, nil, Target, nil),
    Ipr = xa_be_x64_jit_init_program_ir(al_cdr(Tpr), TopFn, FnLblMap),
    xa_be_x64_emit_jit(
        al_car(Upr),
        al_cdr(Ipr),
        al_car(Tpr),
        xa_build_user_data(al_car(Ipr)),
        Symalist,
        Jitvbase
    ).

%% Run the x86-64 JIT front end over raw Alien forms on the whole program (user macros, std prelude, scan, &rest
%% lowering, export uniqueness, function caps, uniqueness, shake, fixparams and type inference), so every checked
%% error is raised before any codegen; returns `(cmod . uforms)` with the user-macro-expanded forms.
% !caps: (!jit !io !try)
xa_be_x64_jit_frontend(Forms) ->
    Upm = xa_expand_user_macros_pm(Forms, nil, nil),
    Uforms = al_car(Upm),
    Mforms = xa_mod_localize_gen_privs(
        xa_prep_forms_with(
            Uforms,
            case xa_forms_use_std_p([Uforms]) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_rest_apply_plp_p(Uforms)
            end
        ),
        al_cdr(Upm)
    ),
    NoTc = xa_cli_no_typecheck_p(),
    StrictTc = xa_cli_strict_types_p(),
    Mod0a = xa_cmod_new(),
    Mod0 = case (al_truthy(NoTc) orelse al_truthy(StrictTc)) of
        true -> xa_cmod_set_o2(Mod0a, [nil, nil, nil, xa_cflags_with_tc(nil, NoTc, StrictTc)]);
        false -> Mod0a
    end,
    Mod1r = xa_scan_top_loop_pre(Mforms, Mod0),
    _Ffi = xa_ffi_validate_mod(Mod1r),
    Mod1 = xa_rstl_lower_cmod(Mod1r),
    Mod1s = xa_shake_mod(xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(Mod1), nil)), nil),
    Mod1f = xa_infer_fixparams(Mod1s),
    Mod1ty = xa_infer_types_mod(Mod1f),
    al_cons(Mod1ty, Uforms).

%% Compile raw Alien forms (user macros, std prelude, scan, shake, fixparam and type inference) into an x86-64
%% AIR W^X JIT package linked against the host runtime symbols in `symalist`.
% !caps: (!jit !io !try)
xa_be_x64_compile_jit(Forms, Symalist, Jitvbase) ->
    xa_be_x64_compile_jit_from_cmod(al_car(xa_be_x64_jit_frontend(Forms)), Symalist, Jitvbase).

%% Hardened sandbox front end (AST shape/cost budget, purity, no defmacro, no std redefinition, static caps) that
%% compiles untrusted forms into a fuel-ticked x86-64 AIR W^X JIT package. Macros expand once, under the node
%% budget, and the scan takes that output as is: a second expansion would rerun trait Pass A over its own
%% `__xat_` helpers and reject them. The defmacro expander's scratch unit compiles only the functions its walker and
%% user macros reach (`xa-umac-scratch-shake`), and when its helpers shadow builtins its generated code calls them by
%% their `__xa_b_` aliases (`xa-umac-shield-forms`).
% !caps: !io
xa_be_x64_compile_jit_sandbox(Forms0, Symalist, Jitvbase, Caps) ->
    Forms = xa_norm_vec_lits(Forms0),
    Mscratch = xa_macro_scratch_caps_p(Caps),
    _Dchk = case al_truthy(Mscratch) of
        true -> true;
        false -> xa_sbx_check_depth(Forms)
    end,
    _Chk = xa_check_no_internal_ops(Forms),
    _Pchk = xa_check_pure_syntax(Forms),
    _Sbok = case al_truthy(Mscratch) of
        true -> true;
        false -> xa_sb_validate_ast(Forms)
    end,
    _Nchk = xa_mod_chk_nested_modimp(Forms),
    Mforms = case al_truthy(xa_mod_has_forms_p(Forms)) of
        true -> xa_expand_modules(Forms);
        false -> Forms
    end,
    _Nomac = case al_truthy(xa_umac_has_defmacro_p(Mforms)) of
        true -> error("defmacro is not supported inside xa-jit-sandbox; pre-expand macros first");
        false -> true
    end,
    Expanded = xa_expand_macros_lim(
        Mforms,
        case al_truthy(Mscratch) of
            true -> 0;
            false -> 20000
        end
    ),
    _Dchk2 = case al_truthy(Mscratch) of
        true -> true;
        false -> xa_sbx_check_depth(Expanded)
    end,
    _Nstd = xa_sb_check_no_std_redef(Expanded),
    Snames = xa_prep_shadow_names(Expanded, nil),
    Uforms = case (al_truthy(Mscratch) andalso (not (Snames =:= nil orelse Snames =:= []))) of
        true -> xa_umac_shield_forms(Expanded, Snames);
        false -> Expanded
    end,
    Stdforms = xa_prep_std_forms_sn(Snames),
    Pforms = xa_append_fast(Stdforms, Uforms),
    Cspec = xa_sandbox_caps_spec(Caps),
    Cf = xa_cflags_with_tc(
        [nil, Cspec, true],
        xa_cli_no_typecheck_direct_p(),
        xa_cli_strict_types_direct_p()
    ),
    Mod0a = xa_cmod_new(),
    Mod0 = xa_be_x64_cmod_set_pure_o2(Mod0a, [nil, nil, nil, Cf]),
    Mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(Pforms, Mod0)),
    Mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(Mod1), true)),
    Mod1s = case al_truthy(Mscratch) of
        true -> xa_umac_scratch_shake(Mod1u, Uforms, Stdforms);
        false -> xa_shake_mod(Mod1u, nil)
    end,
    Mod1c = xa_check_caps_mod(xa_check_fn_caps_mod(Mod1s, true)),
    Mod1f = xa_infer_fixparams(Mod1c),
    Mod1ty = xa_infer_types_mod(Mod1f),
    xa_be_x64_compile_jit_from_cmod(Mod1ty, Symalist, Jitvbase).

%% Strictly audited x86-64 pure XMM-to-memory store opcodes (`movsd`/`movupd`/`movss [base+disp], xmm`)
%% proven against `xa-enc-pfx-xmem-raw` to never write any GPR (`r11`, `b`, `i`) or alter control flow.
% local
xa_be_x64_lea11_safe_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 96; AlCase_1 =:= 98; AlCase_1 =:= 115 -> true;
        _ -> nil
    end.

%% Eliminate back-to-back identical `(148 11 b i sc d)` (`lea r11, [b + i*2^sc + d]`) across non-GPR stores/FP ops.
% local
xa_be_x64_dedup_lea11_loop(Xs, Cur, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 148) andalso
                (xa_list_len(Ins) >= 4) andalso
                (al_nth(1, Ins) =:= 11) andalso
                (not (al_nth(2, Ins) =:= 11)) andalso
                (not (al_nth(3, Ins) =:= 11))) of
                true -> case (Ins =:= Cur) of
                    true -> xa_be_x64_dedup_lea11_loop(al_cdr(Xs), Cur, Acc);
                    false -> xa_be_x64_dedup_lea11_loop(al_cdr(Xs), Ins, al_cons(Ins, Acc))
                end;
                false -> case ((not (Cur =:= nil orelse Cur =:= [])) andalso al_truthy(xa_be_x64_lea11_safe_op_p(Op))) of
                    true -> xa_be_x64_dedup_lea11_loop(al_cdr(Xs), Cur, al_cons(Ins, Acc));
                    false -> xa_be_x64_dedup_lea11_loop(al_cdr(Xs), nil, al_cons(Ins, Acc))
                end
            end
    end.

%% Drop redundant duplicate `lea r11, [base + idx*sc + disp]` instructions emitted across consecutive scalar FP stores.
xa_be_x64_dedup_lea_r11(Ir) ->
    case (is_list(Ir) andalso Ir =/= []) of
        true -> xa_be_x64_dedup_lea11_loop(Ir, nil, nil);
        false -> Ir
    end.

%% Build a map from each local label `(0 lbl)` to its instruction-list tail in `xs`.
% local
xa_be_x64_lbl_tail_map(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            xa_be_x64_lbl_tail_map(
                al_cdr(Xs),
                case (al_car(Ins) =:= 0) of
                    true -> al_put(M, al_nth(1, Ins), al_cdr(Xs));
                    false -> M
                end
            )
    end.

%% Walk worklist `wl` of acyclic instruction tails confirming `r11` (bit 11 = 2048) is killed before any read on every path.
%% Uses `'done` for cleanly terminated paths; falling off end-of-IR (`(null cur)`) fails closed (`nil`).
% local
% -spec xa_be_x64_r11_dead_wl(any(), any(), any(), any(), any(), integer()) -> any().
xa_be_x64_r11_dead_wl(Cur, Wl, LblM, Defs, Seen, Budget) ->
    case (Budget =< 0) of
        true -> nil;
        false -> case (Cur =:= done) of
            true -> case (Wl =:= nil orelse Wl =:= []) of
                true -> true;
                false -> xa_be_x64_r11_dead_wl(al_car(Wl), al_cdr(Wl), LblM, Defs, Seen, al_wrap((Budget - 1)))
            end;
            false -> case (Cur =:= nil orelse Cur =:= []) of
                true -> nil;
                false -> Ins = al_car(Cur),
                Op = al_car(Ins),
                B1 = al_wrap((Budget - 1)),
                case (Op =:= 0) of
                    true -> Lbl = al_nth(1, Ins),
                    case maps:is_key(Lbl, Seen) of
                        true -> xa_be_x64_r11_dead_wl(done, Wl, LblM, Defs, Seen, B1);
                        false -> xa_be_x64_r11_dead_wl(al_cdr(Cur), Wl, LblM, Defs, al_put(Seen, Lbl, true), B1)
                    end;
                    false -> case (Op =:= 21) of
                        true -> xa_be_x64_r11_dead_wl(done, Wl, LblM, Defs, Seen, B1);
                        false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                            true -> Tgt = al_nth(1, Ins),
                            case maps:is_key(Tgt, LblM) of
                                true -> case maps:is_key(Tgt, Seen) of
                                    true -> xa_be_x64_r11_dead_wl(done, Wl, LblM, Defs, Seen, B1);
                                    false -> xa_be_x64_r11_dead_wl(maps:get(Tgt, LblM, nil), Wl, LblM, Defs, al_put(Seen, Tgt, true), B1)
                                end;
                                false -> case al_truthy(xa_be_x64_r11_ext_clobber_p(Tgt, Defs)) of
                                    true -> xa_be_x64_r11_dead_wl(done, Wl, LblM, Defs, Seen, B1);
                                    false -> nil
                                end
                            end;
                            false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                                true -> Tgt_1 = al_nth(2, Ins),
                                case maps:is_key(Tgt_1, LblM) of
                                    true -> Wl1 = case maps:is_key(Tgt_1, Seen) of
                                        true -> Wl;
                                        false -> al_cons(maps:get(Tgt_1, LblM, nil), Wl)
                                    end,
                                    S1 = case maps:is_key(Tgt_1, Seen) of
                                        true -> Seen;
                                        false -> al_put(Seen, Tgt_1, true)
                                    end,
                                    xa_be_x64_r11_dead_wl(al_cdr(Cur), Wl1, LblM, Defs, S1, B1);
                                    false -> case al_truthy(xa_be_x64_r11_ext_clobber_p(Tgt_1, Defs)) of
                                        true -> xa_be_x64_r11_dead_wl(al_cdr(Cur), Wl, LblM, Defs, Seen, B1);
                                        false -> nil
                                    end
                                end;
                                false -> case (Op =:= 9) of
                                    true -> case al_truthy(xa_be_x64_r11_ext_clobber_p(al_nth(1, Ins), Defs)) of
                                        true -> xa_be_x64_r11_dead_wl(done, Wl, LblM, Defs, Seen, B1);
                                        false -> nil
                                    end;
                                    false -> case ((Op =:= 78) orelse (Op =:= 139)) of
                                        true -> case (al_nth(2, Ins) =:= 11) of
                                            true -> nil;
                                            false -> xa_be_x64_r11_dead_wl(al_cdr(Cur), Wl, LblM, Defs, Seen, B1)
                                        end;
                                        false -> U = xa_be_x64_lv_step(Ins, 0, nil, nil, nil, 61759),
                                        A = xa_be_x64_lv_step(Ins, 131071, nil, nil, nil, 61759),
                                        case (not ((U band 2048) =:= 0)) of
                                            true -> nil;
                                            false -> case ((A band 2048) =:= 0) of
                                                true -> xa_be_x64_r11_dead_wl(done, Wl, LblM, Defs, Seen, B1);
                                                false -> xa_be_x64_r11_dead_wl(al_cdr(Cur), Wl, LblM, Defs, Seen, B1)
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

%% True when `r11` is provably dead on every path forward from `xs` in acyclic function IR `ir` (fails closed).
xa_be_x64_r11_dead_cfg_p(Xs, LblM, Defs) ->
    xa_be_x64_r11_dead_wl(Xs, nil, LblM, Defs, #{}, 96).

%% Build local label-to-tail lookup map for `xa-be-x64-r11-dead-cfg-p`.
xa_be_x64_tc_ovf_lbl_tails(Ir) ->
    xa_be_x64_lbl_tail_map(Ir, #{}).

%% Reorder `emit-ord` so any hot tiny (<= 5 insts, 0-param, pred-cnt <= 2, non-cold) loop-latch target `F` of a
%% hot `br` block `b` (or a 2-hop chain `b -> g -> F` where `g` is a 1-inst pure guard) falls straight through after `b`.
% local
% -spec xa_be_x64_r3_latch_insts_ok(list(), integer(), integer()) -> any().
xa_be_x64_r3_latch_insts_ok(Iv, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Iv, I))),
            case ((Op =:= "l.add") orelse
                (Op =:= "l.sub") orelse
                (Op =:= "l.loadx") orelse
                (Op =:= "l.storex") orelse
                (Op =:= "l.trunc") orelse
                (Op =:= "l.sext") orelse
                (Op =:= "l.zext") orelse
                (Op =:= "l.shl") orelse
                (Op =:= "l.fix.word")) of
                true -> xa_be_x64_r3_latch_insts_ok(Iv, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

% local
xa_be_x64_r3_tiny_latch_p(Blk, Blks, Blkidx) ->
    Tm = xa_air_blk_term(Blk),
    At = xa_air_blk_attrs(Blk),
    Iv = xa_air_blk_insts(Blk),
    case al_null(xa_air_blk_params(Blk)) of
        true ->
            case (al_len(Iv) =< 5) of
                true ->
                    case al_truthy(xa_be_x64_r3_latch_insts_ok(Iv, 0, al_len(Iv))) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(At, "cold"))) of
                                true ->
                                    case (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_attr_p(At, "loop-header"))) of
                                                true ->
                                                    case (not (Tm =:= nil orelse Tm =:= [])) of
                                                        true ->
                                                            case (al_str(xa_air_term_op(Tm)) =:= "jump") of
                                                                true ->
                                                                    begin
                                                                        As = xa_air_term_args(Tm),
                                                                        Tid = case ((is_list(As) andalso As =/= []) andalso (xa_air_v_op_tag(al_car(As)) =:= 'blk-ref')) of
                                                                            true -> maps:get(al_str(xa_air_v_op_arg1(al_car(As))), Blkidx, nil);
                                                                            false -> nil
                                                                        end,
                                                                        case (not (Tid =:= nil orelse Tid =:= [])) of
                                                                            true ->
                                                                                xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blks, Tid)), "loop-header");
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
    end.

% local
% -spec xa_be_x64_r4_guard_cmp_p(string()) -> any().
xa_be_x64_r4_guard_cmp_p(Op) ->
    ((Op =:= "l.ule") orelse
        (Op =:= "l.ult") orelse
        (Op =:= "l.uge") orelse
        (Op =:= "l.ugt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.ge") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.eq") orelse
        (Op =:= "l.ne")).

%% If non-cold 0-param single-pred block `gid` holds <= 1 pure cmp inst ending in `br` to a tiny latch `L`, return `L` else nil.
% local
% -spec xa_be_x64_r4_fast_guard_latch(integer(), integer(), any(), any(), any()) -> any().
xa_be_x64_r4_fast_guard_latch(Gid, B, Blks, Blkidx, PredCnt) ->
    case ((Gid =< 0) orelse (Gid =:= B) orelse (not (maps:get(Gid, PredCnt, nil) =:= 1))) of
        true -> nil;
        false ->
            Gblk = al_at(Blks, Gid),
            Gt = xa_air_blk_term(Gblk),
            Gat = xa_air_blk_attrs(Gblk),
            Giv = xa_air_blk_insts(Gblk),
            case (al_pairp(xa_air_blk_params(Gblk)) orelse
                (al_len(Giv) > 1) orelse
                ((al_len(Giv) =:= 1) andalso
                    (not al_truthy(xa_be_x64_r4_guard_cmp_p(al_str(xa_air_inst_op(al_at(Giv, 0))))))) orelse
                al_truthy(xa_air_v_has_attr_p(Gat, "cold")) orelse
                al_truthy(xa_air_v_has_attr_p(Gat, "handler")) orelse
                al_truthy(xa_air_v_has_attr_p(Gat, "loop-header")) orelse
                (Gt =:= nil orelse Gt =:= []) orelse
                (not (al_str(xa_air_term_op(Gt)) =:= "br"))) of
                true -> nil;
                false ->
                    Tas = xa_air_term_args(Gt),
                    T2 = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) of
                        true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Blkidx, nil);
                        false -> nil
                    end,
                    F2 = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) of
                        true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Blkidx, nil);
                        false -> nil
                    end,
                    T2Ok = case (not (T2 =:= nil orelse T2 =:= [])) of
                        true ->
                            case (T2 > 0) of
                                true ->
                                    case (not (T2 =:= B)) of
                                        true ->
                                            case (not (T2 =:= Gid)) of
                                                true ->
                                                    case al_truthy(begin
                                                        Pc = maps:get(T2, PredCnt, nil),
                                                        ((not (Pc =:= nil orelse Pc =:= [])) andalso (Pc =< 2))
                                                    end) of
                                                        true ->
                                                            xa_be_x64_r3_tiny_latch_p(al_at(Blks, T2), Blks, Blkidx);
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
                    F2Ok = case (not (F2 =:= nil orelse F2 =:= [])) of
                        true ->
                            case (F2 > 0) of
                                true ->
                                    case (not (F2 =:= B)) of
                                        true ->
                                            case (not (F2 =:= Gid)) of
                                                true ->
                                                    case al_truthy(begin
                                                        Pc_1 = maps:get(F2, PredCnt, nil),
                                                        ((not (Pc_1 =:= nil orelse Pc_1 =:= [])) andalso (Pc_1 =< 2))
                                                    end) of
                                                        true ->
                                                            xa_be_x64_r3_tiny_latch_p(al_at(Blks, F2), Blks, Blkidx);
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
                    case (al_truthy(T2Ok) andalso (not al_truthy(F2Ok))) of
                        true -> T2;
                        false -> case (al_truthy(F2Ok) andalso (not al_truthy(T2Ok))) of
                            true -> F2;
                            false -> nil
                        end
                    end
            end
    end.

% -spec xa_be_x64_r3_drop_id(any(), integer(), any()) -> any().
xa_be_x64_r3_drop_id(Ord, Mv, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Ord) =:= Mv) of
            true -> xa_be_x64_r3_drop_id(al_cdr(Ord), Mv, Acc);
            false -> xa_be_x64_r3_drop_id(al_cdr(Ord), Mv, al_cons(al_car(Ord), Acc))
        end
    end.

% local
% -spec xa_be_x64_r3_ins_after(any(), integer(), integer(), any()) -> any().
xa_be_x64_r3_ins_after(Ord, Aft, Mv, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Ord) =:= Aft) of
            true -> xa_be_x64_r3_ins_after(al_cdr(Ord), Aft, Mv, [Mv | al_cons(al_car(Ord), Acc)]);
            false -> xa_be_x64_r3_ins_after(al_cdr(Ord), Aft, Mv, al_cons(al_car(Ord), Acc))
        end
    end.

% local
xa_be_x64_r3_latch_find(Ord, Blks, Blkidx, PredCnt) ->
    case ((Ord =:= nil orelse Ord =:= []) orelse al_null(al_cdr(Ord))) of
        true -> nil;
        false ->
            B = al_car(Ord),
            Nx = al_car(al_cdr(Ord)),
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            case ((Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold"))) of
                true -> xa_be_x64_r3_latch_find(al_cdr(Ord), Blks, Blkidx, PredCnt);
                false ->
                    Tas = xa_air_term_args(Tm),
                    Tid = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) of
                        true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Blkidx, nil);
                        false -> nil
                    end,
                    Fid = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) of
                        true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Blkidx, nil);
                        false -> nil
                    end,
                    Ft = case (not (Fid =:= nil orelse Fid =:= [])) of
                        true ->
                            case (Fid > 0) of
                                true ->
                                    case (not (Fid =:= Nx)) of
                                        true ->
                                            case al_truthy(begin
                                                Pc = maps:get(Fid, PredCnt, nil),
                                                ((not (Pc =:= nil orelse Pc =:= [])) andalso (Pc =< 2))
                                            end) of
                                                true ->
                                                    xa_be_x64_r3_tiny_latch_p(al_at(Blks, Fid), Blks, Blkidx);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Tt = case (not (Tid =:= nil orelse Tid =:= [])) of
                        true ->
                            case (Tid > 0) of
                                true ->
                                    case (not (Tid =:= Nx)) of
                                        true ->
                                            case al_truthy(begin
                                                Pc_1 = maps:get(Tid, PredCnt, nil),
                                                ((not (Pc_1 =:= nil orelse Pc_1 =:= [])) andalso (Pc_1 =< 2))
                                            end) of
                                                true ->
                                                    xa_be_x64_r3_tiny_latch_p(al_at(Blks, Tid), Blks, Blkidx);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Tg = case (al_truthy(Ft) orelse al_truthy(Tt) orelse (Tid =:= nil orelse Tid =:= [])) of
                        true -> nil;
                        false -> xa_be_x64_r4_fast_guard_latch(Tid, B, Blks, Blkidx, PredCnt)
                    end,
                    Fg = case (al_truthy(Ft) orelse
                        al_truthy(Tt) orelse
                        (not (Tg =:= nil orelse Tg =:= [])) orelse
                        (Fid =:= nil orelse Fid =:= [])) of
                        true -> nil;
                        false -> xa_be_x64_r4_fast_guard_latch(Fid, B, Blks, Blkidx, PredCnt)
                    end,
                    case (al_truthy(Ft) andalso (not al_truthy(Tt))) of
                        true -> [B, Fid];
                        false -> case (al_truthy(Tt) andalso (not al_truthy(Ft))) of
                            true -> [B, Tid];
                            false -> case (not (Tg =:= nil orelse Tg =:= [])) of
                                true -> [B, Tid, Tg];
                                false -> case (not (Fg =:= nil orelse Fg =:= [])) of
                                    true -> [B, Fid, Fg];
                                    false -> xa_be_x64_r3_latch_find(al_cdr(Ord), Blks, Blkidx, PredCnt)
                                end
                            end
                        end
                    end
            end
    end.

%% Returns `'yes` if reachable subgraph calls `fname`, `'no` if exhausted without calling `fname`, `'unk` on fuel limit.
% local
% -spec xa_be_x64_r4_has_self_call_p(any(), any(), any(), any(), any(), integer()) -> any().
xa_be_x64_r4_has_self_call_p(Wl, Blks, Bi, Fname, Seen, Fuel) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> no;
        false -> case (Fuel =< 0) of
            true -> unk;
            false -> case maps:is_key(al_car(Wl), Seen) of
                true -> xa_be_x64_r4_has_self_call_p(al_cdr(Wl), Blks, Bi, Fname, Seen, Fuel);
                false -> B = al_car(Wl),
                Blk = al_at(Blks, B),
                Iv = xa_air_blk_insts(Blk),
                Tm = xa_air_blk_term(Blk),
                case al_truthy(xa_be_x64_r4_iv_calls_fn(Iv, 0, al_len(Iv), Fname)) of
                    true -> yes;
                    false ->
                        Tgs = case (Tm =:= nil orelse Tm =:= []) of
                            true -> nil;
                            false -> xa_air_r2eq_targs(xa_air_term_args(Tm), Bi, nil)
                        end,
                        xa_be_x64_r4_has_self_call_p(
                            xa_rev_prepend(Tgs, al_cdr(Wl)),
                            Blks,
                            Bi,
                            Fname,
                            al_put(Seen, B, true),
                            al_wrap((Fuel - 1))
                        )
                end
            end
        end
    end.

% local
% -spec xa_be_x64_r4_iv_calls_fn(list(), integer(), integer(), any()) -> any().
xa_be_x64_r4_iv_calls_fn(Iv, I, N, Fname) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            As = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "call") andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(As))) =:= Fname)) of
                true -> true;
                false -> xa_be_x64_r4_iv_calls_fn(Iv, al_wrap((I + 1)), N, Fname)
            end
    end.

% local
% -spec xa_be_x64_r4_reach_blks(any(), any(), any(), any(), integer()) -> any().
xa_be_x64_r4_reach_blks(Wl, Blks, Bi, Seen, Fuel) ->
    case ((Wl =:= nil orelse Wl =:= []) orelse (Fuel =< 0)) of
        true -> Seen;
        false -> case maps:is_key(al_car(Wl), Seen) of
            true -> xa_be_x64_r4_reach_blks(al_cdr(Wl), Blks, Bi, Seen, Fuel);
            false -> B = al_car(Wl),
            Tm = xa_air_blk_term(al_at(Blks, B)),
            Tgs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_r2eq_targs(xa_air_term_args(Tm), Bi, nil)
            end,
            xa_be_x64_r4_reach_blks(
                xa_rev_prepend(Tgs, al_cdr(Wl)),
                Blks,
                Bi,
                al_put(Seen, B, true),
                al_wrap((Fuel - 1))
            )
        end
    end.

% local
xa_be_x64_r4_part_ord(Ord, Lset, KeepA, TailA) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> xa_append_fast(lists:reverse(KeepA), lists:reverse(TailA));
        false ->
            B = al_car(Ord),
            case maps:is_key(B, Lset) of
                true -> xa_be_x64_r4_part_ord(al_cdr(Ord), Lset, KeepA, al_cons(B, TailA));
                false -> xa_be_x64_r4_part_ord(al_cdr(Ord), Lset, al_cons(B, KeepA), TailA)
            end
    end.

% local
xa_be_x64_r4_set_diff(Ks, Rset, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_be_x64_r4_set_diff(
                al_cdr(Ks),
                Rset,
                case maps:is_key(al_car(Ks), Rset) of
                    true -> Acc;
                    false -> al_put(Acc, al_car(Ks), true)
                end
            )
    end.

% local
xa_be_x64_r4_entry_rec_fallthrough(Ord, Blks, AirFn, Bi) ->
    case ((Ord =:= nil orelse Ord =:= []) orelse al_null(al_cdr(Ord)) orelse (not (al_car(Ord) =:= 0))) of
        true -> Ord;
        false ->
            B0 = al_at(Blks, 0),
            Tm = xa_air_blk_term(B0),
            Nx = al_car(al_cdr(Ord)),
            case ((Tm =:= nil orelse Tm =:= []) orelse (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
                true -> Ord;
                false ->
                    Tas = xa_air_term_args(Tm),
                    Tid = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) of
                        true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil);
                        false -> nil
                    end,
                    Fid = case ((xa_list_len(Tas) >= 3) andalso (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) of
                        true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil);
                        false -> nil
                    end,
                    Fnm = al_str(xa_air_fn_name(AirFn)),
                    case ((not (Tid =:= nil orelse Tid =:= [])) andalso
                        (not (Fid =:= nil orelse Fid =:= [])) andalso
                        (Tid =:= Nx) andalso
                        (not (Fid =:= Nx)) andalso
                        (Fid > 0) andalso
                        (xa_be_x64_r4_has_self_call_p([Tid], Blks, Bi, Fnm, #{}, 128) =:= no) andalso
                        (xa_be_x64_r4_has_self_call_p([Fid], Blks, Bi, Fnm, #{}, 128) =:= yes)) of
                        true -> L0 = xa_be_x64_r4_reach_blks([Tid], Blks, Bi, #{}, 256),
                        R0 = xa_be_x64_r4_reach_blks([Fid], Blks, Bi, #{}, 256),
                        Lonly = maps:remove(0, xa_be_x64_r4_set_diff(maps:keys(L0), R0, #{})),
                        case maps:is_key(Fid, Lonly) of
                            true -> Ord;
                            false -> xa_be_x64_r4_part_ord(Ord, Lonly, nil, nil)
                        end;
                        false -> Ord
                    end
            end
    end.

% local
xa_be_x64_r3_latch_fallthrough(Ord, Blks, AirFn) ->
    Bi = xa_air_fn_blkidx(AirFn),
    Nb = al_len(Blks),
    Ord0 = xa_be_x64_r4_entry_rec_fallthrough(Ord, Blks, AirFn, Bi),
    Pc = case (Nb < 4) of
        true -> nil;
        false -> xa_air_opt_l_dp_pred_counts(Blks, 0, Nb, Bi, #{})
    end,
    Hit = case (Pc =:= nil orelse Pc =:= []) of
        true -> nil;
        false -> xa_be_x64_r3_latch_find(Ord0, Blks, Bi, Pc)
    end,
    case (Hit =:= nil orelse Hit =:= []) of
        true -> Ord0;
        false -> case (xa_list_len(Hit) =:= 2) of
            true -> xa_be_x64_r3_ins_after(
                xa_be_x64_r3_drop_id(Ord0, al_nth(1, Hit), nil),
                al_nth(0, Hit),
                al_nth(1, Hit),
                nil
            );
            false -> B = al_nth(0, Hit),
            G = al_nth(1, Hit),
            L = al_nth(2, Hit),
            O1 = xa_be_x64_r3_ins_after(xa_be_x64_r3_drop_id(Ord0, G, nil), B, G, nil),
            xa_be_x64_r3_ins_after(xa_be_x64_r3_drop_id(O1, L, nil), G, L, nil)
        end
    end.

%% Selftest helper: check whether an IR list contains any instruction with the given opcode number.
xa_be_x64_ir_has_op_p(Ir, Op) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso (al_car(al_car(Ir)) =:= Op)) of
            true -> true;
            false -> xa_be_x64_ir_has_op_p(al_cdr(Ir), Op)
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

