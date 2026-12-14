% [Alien pure view (erlang) | 239 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_a64_fmov_imm8/1, xa_be_a64_imm_f_bits/1, xa_be_a64_emit_f64_bits_fpr/4, xa_be_a64_load_const_fpr/5, xa_be_a64_f64_imm_to_fpr_p/2, xa_be_a64_emit_f64_imm_to_fpr/3, xa_be_a64_rt_nhr_p/1, xa_be_a64_nhr_l_op_ok_p/1, xa_be_a64_nhr_call_deps/4, xa_be_a64_nhr_inst_deps/4, xa_be_a64_nhr_blk_deps/4, xa_be_a64_nhr_fn_deps/1, xa_be_a64_nhr_init/3, xa_be_a64_compute_nhr_fns/1, xa_be_a64_nhr_all_self_p/2, xa_be_a64_fn_local_nhr_p/1, xa_be_a64_nhr_resolve/4, xa_be_a64_user_nhr_fns/2, xa_be_a64_par_tasks_add_nhr/4, xa_be_a64_nhr_demote_call/5, xa_be_a64_peep_cset_neutral_p/2, xa_be_a64_peep_cset_sink_scan/4, xa_be_a64_peep_pre_loop/2, xa_be_a64_peep_has_op_p/2, xa_be_a64_peep_pre/1, xa_be_a64_peep_frame_base_p/1, xa_be_a64_peep_st_ld_rep/2, xa_be_a64_peep_dead_mov_p/2, xa_be_a64_peep_cmp0_br/4, xa_be_a64_peep_post_loop/3, xa_be_a64_peep_has_cmp0_br_p/1, xa_be_a64_peep_has_mov_st_p/1, xa_be_a64_peep_post/1, xa_be_a64_peep_fold_csel_op/2, xa_be_a64_elide_pure_leaf_frame/5, xa_be_a64_nhr_st_src/0, xa_be_a64_nhr_selftest/0, xa_be_a64_nhr_st_find/2, xa_be_a64_fconst_selftest/0, xa_be_a64_post_peep_selftest/0, xa_be_a64_scalar_peep_selftest/0, xa_be_a64_p9_peep_selftest/0, xa_be_a64_hoist_loop_consts/1, xa_be_a64_own_chain/3, xa_be_a64_own_step/3, xa_be_a64_own_match/7, xa_be_a64_own_used/4, xa_be_a64_own_runs/9, xa_be_a64_own_new_run/11, xa_be_a64_own_all_lbls_p/3, xa_be_a64_own_br_owner/4, xa_be_a64_own_last_br_blk/5, xa_be_a64_own_uniq_br/6, xa_be_a64_ev_scratch_only_p/1, xa_be_a64_own_op_count/5, xa_be_a64_own_unused/4, xa_be_a64_own_source/4, xa_be_a64_own_same_tail/4, xa_be_a64_own_same_imm/4, xa_be_a64_own_nth_op/5, xa_be_a64_own_last_op/4, xa_be_a64_own_last_writes/4, xa_be_a64_own_run_end/3, xa_be_a64_own_next_fwd/5, xa_be_a64_own_uniq/4, xa_be_a64_ev_split/7, xa_be_a64_ev_strip_em/2, xa_be_a64_ev_payload/5, xa_be_a64_ev_find/4, xa_be_a64_ev_reg_op_p/1, xa_be_a64_ev_sw_prefix/4, xa_be_a64_ev_exit_in_p/3, xa_be_a64_ev_push_at/3, xa_be_a64_ev_first_owned/3, xa_be_a64_ev_sw_loop/8, xa_be_a64_ev_same_op/5, xa_be_a64_ev_key/2, xa_be_a64_ev_hot_key/2, xa_be_a64_ev_pos_of/2, xa_be_a64_ev_fill/5, xa_be_a64_ev_br_p/1, xa_be_a64_ev_cold_lbl/4, xa_be_a64_ev_stubs/6, xa_be_a64_ev_br_owners/3, xa_be_a64_ev_call_own/6, xa_be_a64_ev_prev_blk_call/6, xa_be_a64_ev_prev_blk_call_k/6, xa_be_a64_ev_reown_range/4, xa_be_a64_ev_reown_stubs/6, xa_be_a64_ev_reown_stub_lbl/6, xa_be_a64_ev_run_start/3, xa_be_a64_ev_next_call/5, xa_be_a64_ev_prev_call/5, xa_be_a64_ev_reown/4, xa_be_a64_ev_blk_lbls/3, xa_be_a64_ev_force_lbls/4, xa_be_a64_ev_late_pro/3, xa_be_a64_ev_fill_fwd/3, xa_be_a64_ev_mono/6, xa_be_a64_ev_dup_p/1, xa_be_a64_ev_mark_dups/2, xa_be_a64_ev_sw_push/1, xa_be_a64_ev_stub_after_p/3, xa_be_a64_ev_after_runs/3, xa_be_a64_ev_runs_after/3, xa_be_a64_ev_pos_key/1, xa_be_a64_ev_pos_runs/7, xa_be_a64_ev_run_close/4, xa_be_a64_ev_main_run/3, xa_be_a64_ev_call_run/2, xa_be_a64_ev_best_run/5, xa_be_a64_ev_run_score/3, xa_be_a64_ev_prev_owned/3, xa_be_a64_ev_next_owned/4, xa_be_a64_ev_dup_apply/9, xa_be_a64_ev_copy_like_p/4, xa_be_a64_ev_ops_of/4, xa_be_a64_ev_ops_prefix_p/2, xa_be_a64_ev_br_in_p/3, xa_be_a64_own_op_in/4, xa_be_a64_ev_dup_ext/5, xa_be_a64_ev_dup_overlay/7, xa_be_a64_ev_dup_check/5, xa_be_a64_ev_owner_at/4, xa_be_a64_ev_final_owners/4, xa_be_a64_ev_cold_set/4, xa_be_a64_ev_br_tgt/1, xa_be_a64_ev_hot_br_map/5, xa_be_a64_ev_owners_has_p/3, xa_be_a64_ev_fix_cold_owners/7, xa_be_a64_ev_prefix_twins/7, xa_be_a64_ev_twins_loop/8, xa_be_a64_ev_twin_at/5, xa_be_a64_ev_twin_p/2, xa_be_a64_ev_twin_ops_p/3, xa_be_a64_ev_drop/2, xa_be_a64_ev_nils/2, xa_be_a64_ev_reps/3, xa_be_a64_ev_hot_keys/5, xa_be_a64_ev_prefix_dups/9, xa_be_a64_ev_region_end/4, xa_be_a64_ev_same_run/4, xa_be_a64_ev_nonlbl_owner/4, xa_be_a64_ev_push_range/4, xa_be_a64_ev_pro_before_p/3, xa_be_a64_ev_run_of_idx/2, xa_be_a64_ev_run_first/2, xa_be_a64_ev_runs/6, xa_be_a64_ev_pos_map/3, xa_be_a64_ev_air_ins/3, xa_be_a64_ev_call_match_p/4, xa_be_a64_ev_mflags/3, xa_be_a64_ev_path/2, xa_be_a64_ev_keys/5, xa_be_a64_ev_has_cold_p/3, xa_be_a64_ev_two_p/4, xa_be_a64_ev_rng_text/5, xa_be_a64_ev_seq/7, xa_be_a64_ev_empties/5, xa_be_a64_ev_close/5, xa_be_a64_ev_seq_rest/5, xa_be_a64_ev_seq_text/4, xa_be_a64_ev_sel_runs/3, xa_be_a64_ev_calls/12, xa_be_a64_ev_sites/6, xa_be_a64_ev_ordinary/2, xa_be_a64_ev_first_def/4, xa_be_a64_ev_last_def/4, xa_be_a64_ev_last_def_bl/4, xa_be_a64_ev_ra_reg/2, xa_be_a64_ev_loc_p/2, xa_be_a64_ev_anchor/6, xa_be_a64_ev_lbls_only_p/3, xa_be_a64_ev_spill_def/3, xa_be_a64_ev_last_store/3, xa_be_a64_ev_last_nonaddr/3, xa_be_a64_ev_owner_reg/3, xa_be_a64_ev_run_of/2, xa_be_a64_ev_claim_key/3, xa_be_a64_ev_last_free/4, xa_be_a64_ev_prev_run/4, xa_be_a64_ev_next_run/3, xa_be_a64_ev_writes_p/2, xa_be_a64_ev_dst_regs/1, xa_be_a64_ev_gprs_below_29/2, xa_be_a64_ev_anchor_reg/2, xa_be_a64_ev_dst_reg/1, xa_be_a64_ev_call_op_p/1, xa_be_a64_ev_call_anchors/4, xa_be_a64_ev_defs/6, xa_be_a64_ev_defs_loop/9, xa_be_a64_ev_dup_texts/2, xa_be_a64_ev_dup_anchors/6, xa_be_a64_ev_hot_call/3, xa_be_a64_ev_recv_csel/4, xa_be_a64_ev_mv_defs/10, xa_be_a64_ev_param_defs/4, xa_be_a64_ev_param_defs_loop/3, xa_be_a64_ev_fused_next_p/7, xa_be_a64_ev_has_call_p/3, xa_be_a64_ev_fused_prev/5, xa_be_a64_ev_run_at/3, xa_be_a64_ev_copy_src/1, xa_be_a64_ev_term_p/3, xa_be_a64_csp_bind_ev/3]).

%% Encode an f64 bit pattern as the 8-bit VFP immediate of `fmov Dd, #imm`, or return -1 when it is not representable
%% (the low 48 bits must be zero and the exponent must be `!b:bbbbbbbb:cd`).
xa_be_a64_fmov_imm8(Bits) ->
    Cs = xa_be_a64_u64_chunks(Bits),
    W3 = al_nth(3, Cs),
    case (not ((al_nth(0, Cs) =:= 0) andalso (al_nth(1, Cs) =:= 0) andalso (al_nth(2, Cs) =:= 0))) of
        true -> -1;
        false ->
            B = ((W3 bsr 13) band 1),
            Mid = ((W3 bsr 6) band 255),
            Nb = ((W3 bsr 14) band 1),
            case ((Mid =:= case (B =:= 1) of
                    true -> 255;
                    false -> 0
                end) andalso
                (Nb =:= al_wrap((1 - B)))) of
                true -> (al_wrap(((W3 bsr 15) bsl 7)) bor (al_wrap((B bsl 6)) bor (al_wrap((((W3 bsr 4) band 3) bsl 4)) bor (W3 band 15))));
                false -> -1
            end
    end.

%% Decode the raw IEEE-754 bit pattern of an `imm-f` AIR operand payload (special names, `#x` hex, or decimal).
xa_be_a64_imm_f_bits(A1) ->
    Spbits = xa_be_a64_float_special_bits(A1),
    case (not (Spbits =:= nil orelse Spbits =:= [])) of
        true -> Spbits;
        false -> case al_truthy(xa_air_hex_imm_p(A1)) of
            true -> xa_be_a64_parse_hex_i64(A1);
            false -> xa_be_a64_f64_to_bits(al_f64(A1))
        end
    end.

%% Scan reversed cmod data list `xs` (up to `lim` items) for an immutable 8B `xba_dfk_` pool entry matching `bits`.
% local
xa_be_a64_find_f64_pool_lbl(Xs, Bits, Lim) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Lim =< 0)) of
        true -> nil;
        false ->
            D0 = al_car(Xs),
            R1 = al_cdr(Xs),
            case ((is_list(D0) andalso D0 =/= []) andalso
                (al_car(D0) =:= 46) andalso
                (al_car(al_cdr(D0)) =:= Bits) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                al_pairp(al_car(R1)) andalso
                (al_car(al_car(R1)) =:= 0) andalso
                is_list(al_car(al_cdr(al_car(R1)))) andalso
                al_truthy(begin
                    P = string_find(al_car(al_cdr(al_car(R1))), "xba_dfk_", 0),
                    (is_number(P) andalso (P >= 0))
                end) andalso
                al_pairp(al_cdr(R1)) andalso
                (al_car(al_cdr(R1)) =:= [50])) of
                true -> al_car(al_cdr(al_car(R1)));
                false -> xa_be_a64_find_f64_pool_lbl(R1, Bits, al_wrap((Lim - 1)))
            end
    end.

%% Materialize f64 bits into FPR `freg` with the shortest sequence: `movi` for +0.0, one `fmov #imm8`, a deduplicated
%% data-pool `adrp`+`add`+`ldr d` through GPR `tmp` when move-wide needs >= 3 insns, else move-wide + `fmov`.
xa_be_a64_emit_f64_bits_fpr(Bits, Freg, Tmp, St) ->
    Imm8 = xa_be_a64_fmov_imm8(Bits),
    case (Bits =:= 0) of
        true -> xa_be_a64_emit(['v-movi0', Freg], St);
        false -> case (Imm8 >= 0) of
            true -> xa_be_a64_emit(['fmov-di', Freg, Imm8], St);
            false -> case (xa_list_len(xa_be_a64_emit_imm64_onto(Tmp, Bits, nil)) >= 3) of
                true -> Hit = xa_be_a64_find_f64_pool_lbl(xa_cmod_xcmdata(al_nth(2, St)), Bits, 512),
                case (not (Hit =:= nil orelse Hit =:= [])) of
                    true ->
                        _Th1 = St,
                        _Th2 = xa_be_a64_emit(['adr-lbl', Tmp, Hit], _Th1),
                        xa_be_a64_emit_load_off(d, Freg, Tmp, 0, 17, _Th2);
                    false ->
                        Lp = xa_be_a64_new_data_lbl("xba_dfk_", St),
                        Lbl = al_car(Lp),
                        St1 = al_cdr(Lp),
                        Cm1 = begin
                            _Th1_1 = al_nth(2, St1),
                            _Th2_1 = xa_cmod_emit_data([50], _Th1_1),
                            _Th3 = xa_cmod_emit_data([0, Lbl], _Th2_1),
                            xa_cmod_emit_data([46, Bits], _Th3)
                        end,
                        _Th1_2 = [al_nth(0, St1), al_nth(1, St1), Cm1],
                        _Th2_2 = xa_be_a64_emit(['adr-lbl', Tmp, Lbl], _Th1_2),
                        xa_be_a64_emit_load_off(d, Freg, Tmp, 0, 17, _Th2_2)
                end;
                false -> _Th1_3 = St,
                _Th2_3 = xa_be_a64_emit_imm64(Tmp, Bits, _Th1_3),
                xa_be_a64_emit(['fmov-dx', Freg, Tmp], _Th2_3)
            end
        end
    end.

%% Load a constant AIR operand into FPR `freg`: `imm-f` payloads use `xa-be-a64-emit-f64-bits-fpr`, every other constant
%% keeps the GPR staging through `tmp` + `fmov`.
xa_be_a64_load_const_fpr(Op, Freg, Tmp, DataMap, St) ->
    case (xa_air_v_op_tag(Op) =:= 'imm-f') of
        true -> xa_be_a64_emit_f64_bits_fpr(xa_be_a64_imm_f_bits(xa_air_v_op_arg1(Op)), Freg, Tmp, St);
        false ->
            _Th1 = St,
            _Th2 = xa_be_a64_load_const_reg(Op, Tmp, nil, DataMap, _Th1),
            xa_be_a64_emit(['fmov-dx', Freg, Tmp], _Th2)
    end.

%% True when `l.bitcast` of constant `op` into f64 location `xloc` can use the FPR constant forms: the destination is an
%% FPR and the operand is raw integer bits (`imm-i`) or an `imm-f` literal.
xa_be_a64_f64_imm_to_fpr_p(Xloc, Op) ->
    Tag = xa_air_v_op_tag(Op),
    A1 = xa_air_v_op_arg1(Op),
    ((xa_be_a64_op_fpr_id(Xloc) >= 0) andalso
        (((Tag =:= 'imm-i') andalso is_number(A1) andalso (not is_float(A1))) orelse (Tag =:= 'imm-f'))).

%% Materialize the constant f64 operand `op` straight into the FPR named by `xloc` (staging through `x16` if needed).
xa_be_a64_emit_f64_imm_to_fpr(Xloc, Op, St) ->
    A1 = xa_air_v_op_arg1(Op),
    Bits = case (xa_air_v_op_tag(Op) =:= 'imm-f') of
        true -> xa_be_a64_imm_f_bits(A1);
        false -> A1
    end,
    xa_be_a64_emit_f64_bits_fpr(Bits, xa_be_a64_op_fpr_id(Xloc), 16, St).

%% Audited runtime leaves allowed inside NHR code: GC-free per `xa-be-a64-rt-nogc-p`, never arena entry/exit, never the
%% variadic argv-staging ABI, and none of the helpers that read `hp`/`hl` or touch GC metadata.
xa_be_a64_rt_nhr_p(Callee) ->
    case is_list(Callee) of
        true ->
            case al_truthy(xa_be_a64_rt_nogc_p(Callee)) of
                true ->
                    ((not al_truthy(string_eq_at(Callee, 0, "rt_arena_"))) andalso
                        (not al_truthy(xa_be_a64_rt_variadic_p(Callee))) andalso
                        (not (Callee =:= "rt_rem_slot")) andalso
                        (not (Callee =:= "rt_b_recv_stash_put")) andalso
                        (not (Callee =:= "rt_ffi_memset")) andalso
                        (not (Callee =:= "rt_fatal_str")) andalso
                        (not (Callee =:= "rt_w1d_in_nursery")) andalso
                        (not (Callee =:= "rt_w1d_vec_writable")) andalso
                        (not (Callee =:= "rt_w1d_hash_seed")) andalso
                        (not (Callee =:= "rt_w1d_strbuf_writable")) andalso
                        (not (Callee =:= "rt_b_fx_add")) andalso
                        (not (Callee =:= "rt_b_fx_sub")) andalso
                        (not (Callee =:= "rt_b_fx_mul")) andalso
                        (not (Callee =:= "rt_b_fx_div")) andalso
                        (not (Callee =:= "rt_b_fx_mod")));
                false -> nil
            end;
        false -> nil
    end.

%% True for AIR-L `l.*` opcodes that may appear in NHR code (rejects allocation, GC polls, write barriers, syscalls,
%% frame/heap/limit register access, thread-context slots and any `l.arena*` op).
xa_be_a64_nhr_l_op_ok_p(Op) ->
    (not ((Op =:= "l.alloc") orelse
    (Op =:= "l.alloc.fill") orelse
    (Op =:= "l.gc.poll") orelse
    (Op =:= "l.sys") orelse
    (Op =:= "l.store.wb") orelse
    (Op =:= "l.fp.get") orelse
    (Op =:= "l.hp.get") orelse
    (Op =:= "l.hp.set") orelse
    (Op =:= "l.hl.get") orelse
    (Op =:= "l.hl.set") orelse
    (Op =:= "l.tc.load") orelse
    (Op =:= "l.tc.store") orelse
    al_truthy(string_eq_at(Op, 0, "l.arena")))).

%% Classify one call for NHR analysis: `deps` (t = none yet, list = module callees) or nil when the call is not provable.
xa_be_a64_nhr_call_deps(Op, Args, Attrs, Deps) ->
    Callee = xa_air_v_callee_name(Args),
    case ((Callee =:= nil orelse Callee =:= []) orelse
        ((is_list(Attrs) andalso Attrs =/= []) andalso
            al_truthy(xa_air_v_has_attr_p(Attrs, "safepoint")))) of
        true -> nil;
        false -> case al_truthy(xa_air_v_call_op_p(Op)) of
            true -> al_cons(Callee, case (Deps =:= true) of
    true -> nil;
    false -> Deps
end);
            false -> case al_truthy(xa_be_a64_rt_nhr_p(Callee)) of
                true -> Deps;
                false -> nil
            end
        end
    end.

%% Scan one block's instructions for NHR eligibility, threading the dependency state (nil stops the scan).
xa_be_a64_nhr_inst_deps(Insts, I, N, Deps) ->
    case ((Deps =:= nil orelse Deps =:= []) orelse (I >= N)) of
        true -> Deps;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            D1 = case (al_truthy(xa_air_v_call_op_p(Op)) orelse (Op =:= "call.rt")) of
                true -> xa_be_a64_nhr_call_deps(Op, xa_air_inst_args(Ins), xa_air_inst_attrs(Ins), Deps);
                false -> case ((Op =:= "h.const") orelse (Op =:= "h.refine")) of
                    true -> Deps;
                    false -> case al_truthy(string_eq_at(Op, 0, "v.")) of
                        true -> Deps;
                        false -> case (al_truthy(string_eq_at(Op, 0, "l.")) andalso al_truthy(xa_be_a64_nhr_l_op_ok_p(Op))) of
                            true -> Deps;
                            false -> nil
                        end
                    end
                end
            end,
            xa_be_a64_nhr_inst_deps(Insts, al_wrap((I + 1)), N, D1)
    end.

%% Scan every block (handler blocks and user traps disqualify; tail calls count as call-graph edges).
xa_be_a64_nhr_blk_deps(Blocks, I, N, Deps) ->
    case ((Deps =:= nil orelse Deps =:= []) orelse (I >= N)) of
        true -> Deps;
        false ->
            Blk = xa_air_v_blk_at(Blocks, I),
            Tm = xa_air_blk_term(Blk),
            Op = al_str(xa_air_term_op(Tm)),
            Args = xa_air_term_args(Tm),
            D1 = case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) of
                true -> nil;
                false -> case (al_truthy(xa_air_v_call_op_p(Op)) orelse (Op =:= "tailcall.rt")) of
                    true -> xa_be_a64_nhr_call_deps(Op, Args, xa_air_term_attrs(Tm), Deps);
                    false -> case ((Op =:= "ret") orelse
                        (Op =:= "jump") orelse
                        (Op =:= "br") orelse
                        (Op =:= "switch") orelse
                        (Op =:= "unreachable")) of
                        true -> Deps;
                        false -> case ((Op =:= "trap") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (not (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "user"))) of
                            true -> Deps;
                            false -> nil
                        end
                    end
                end
            end,
            xa_be_a64_nhr_blk_deps(
                Blocks,
                al_wrap((I + 1)),
                N,
                xa_be_a64_nhr_inst_deps(xa_air_blk_insts(Blk), 0, xa_air_v_ninsts(xa_air_blk_insts(Blk)), D1)
            )
    end.

%% Dependency state of one AIR-L function: t (leaf-like), a callee name list, or nil (not NHR).
xa_be_a64_nhr_fn_deps(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    xa_be_a64_nhr_blk_deps(Blocks, 0, xa_air_v_nblks(Blocks), true).

%% Collect optimistic NHR candidates and their call-graph edges for greatest-fixpoint pruning.
xa_be_a64_nhr_init(Funcs, Candidates, Edges) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(Candidates, Edges);
        false ->
            Fn = al_car(Funcs),
            Nm = xa_air_fn_name(Fn),
            Deps = xa_be_a64_nhr_fn_deps(Fn),
            xa_be_a64_nhr_init(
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

%% Prove transitive NHR over `funcs` (closed recursive cycles survive, calls leaving the set are pruned); returns the
%% name map or nil when no function qualifies.
xa_be_a64_compute_nhr_fns(Funcs) ->
    Init = xa_be_a64_nhr_init(Funcs, #{}, nil),
    M = xa_be_a64_sv_fixpoint(al_cdr(Init), al_car(Init)),
    case (al_len(M) =:= 0) of
        true -> nil;
        false -> M
    end.

%% True when every callee in `deps` is `self-nm` (self-recursion is the only call-graph edge a local check can close).
xa_be_a64_nhr_all_self_p(Deps, SelfNm) ->
    case (Deps =:= nil orelse Deps =:= []) of
        true -> true;
        false -> case (al_car(Deps) =:= SelfNm) of
            true -> xa_be_a64_nhr_all_self_p(al_cdr(Deps), SelfNm);
            false -> nil
        end
    end.

%% Single-function NHR check used without module facts: leaf, NHR-runtime-only, or purely self-recursive functions.
xa_be_a64_fn_local_nhr_p(AirFn) ->
    Deps = xa_be_a64_nhr_fn_deps(AirFn),
    case (Deps =:= nil orelse Deps =:= []) of
        true -> nil;
        false -> case (Deps =:= true) of
            true -> true;
            false -> xa_be_a64_nhr_all_self_p(Deps, xa_air_fn_name(AirFn))
        end
    end.

%% Resolve the NHR callee map for compiling `air-fn`: nil when disabled (fast RA, sandbox), a module map as given, or for
%% `'local` the singleton self map when the function passes the local check.
xa_be_a64_nhr_resolve(Nhr, AirFn, Cmod, FastRaP) ->
    case ((Nhr =:= nil orelse Nhr =:= []) orelse
        al_truthy(FastRaP) orelse
        al_truthy(xa_cmod_sandbox_p(Cmod))) of
        true -> nil;
        false -> case (Nhr =:= local) of
            true -> case al_truthy(xa_be_a64_fn_local_nhr_p(AirFn)) of
                true -> al_put(#{}, xa_air_fn_name(AirFn), true);
                false -> nil
            end;
            false -> Nhr
        end
    end.

%% Module NHR map for user code compiled into `cmod` (nil for sandboxed modules, which keep every call a safepoint).
xa_be_a64_user_nhr_fns(Funcs, Cmod) ->
    case al_truthy(xa_cmod_sandbox_p(Cmod)) of
        true -> nil;
        false -> xa_be_a64_compute_nhr_fns(Funcs)
    end.

%% Append no-heap-regs facts `nhr` as element 8 of each packed worker task list in vector `tasks` (unchanged when nil).
xa_be_a64_par_tasks_add_nhr(Tasks, I, N, Nhr) ->
    case ((Nhr =:= nil orelse Nhr =:= []) orelse (I >= N)) of
        true -> Tasks;
        false ->
            xa_be_a64_par_tasks_add_nhr(
                al_put(Tasks, I, xa_append_fast(al_at(Tasks, I), [Nhr])),
                al_wrap((I + 1)),
                N,
                Nhr
            )
    end.

%% Clear the safepoint bit of a direct `call`/`call.u` MIR instruction whose callee is in `nhr-m` (no GC can run in the
%% callee, so live roots need no GC-visible home across it); every other instruction is returned unchanged.
xa_be_a64_nhr_demote_call(Mi, Ins, Op, C0, NhrM) ->
    case ((NhrM =:= nil orelse NhrM =:= []) orelse
        (not (C0 =:= 99)) orelse
        ((xa_air_ra_minst_flags(Mi) band 1) =:= 0) orelse
        (not ((Op =:= "call") orelse (Op =:= "call.u")))) of
        true -> Mi;
        false ->
            Attrs = xa_air_inst_attrs(Ins),
            Callee = xa_air_v_callee_name(xa_air_inst_args(Ins)),
            case ((not (Callee =:= nil orelse Callee =:= [])) andalso
                maps:is_key(Callee, NhrM) andalso
                (not ((is_list(Attrs) andalso Attrs =/= []) andalso
                    al_truthy(xa_air_v_has_attr_p(Attrs, "safepoint"))))) of
                true -> al_put(Mi, 4, al_wrap((xa_air_ra_minst_flags(Mi) - 1)));
                false -> Mi
            end
    end.

%% True when `ins` neither reads nor writes NZCV nor touches GPR `r`, so a `cset r` may move across it.
xa_be_a64_peep_cset_neutral_p(Ins, R) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= movk; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add' -> (not (al_nth(1, Ins) =:= R));
        AlCase_2 when AlCase_2 =:= 'mov-rr'; AlCase_2 =:= 'add-i'; AlCase_2 =:= 'sub-i'; AlCase_2 =:= 'neg-r'; AlCase_2 =:= 'mvn-r' -> ((not (al_nth(1, Ins) =:= R)) andalso (not (al_nth(2, Ins) =:= R)));
        _ -> nil
    end.

%% Scan up to `fuel` neutral insns after `cset r`; returns `(mids-rev . rest)` when `rest` starts with `cmp-i r 0`.
xa_be_a64_peep_cset_sink_scan(Xs, R, Fuel, MidsRev) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_car(Xs),
            ((al_car(Ins) =:= 'cmp-i') andalso (al_nth(1, Ins) =:= R) andalso (al_nth(2, Ins) =:= 0))
        end) of
            true -> case (MidsRev =:= nil orelse MidsRev =:= []) of
                true -> nil;
                false -> al_cons(MidsRev, Xs)
            end;
            false -> case (Fuel =< 0) of
                true -> nil;
                false -> case al_truthy(xa_be_a64_peep_cset_neutral_p(al_car(Xs), R)) of
                    true -> xa_be_a64_peep_cset_sink_scan(al_cdr(Xs), R, al_wrap((Fuel - 1)), al_cons(al_car(Xs), MidsRev));
                    false -> nil
                end
            end
        end
    end.

%% Forward loop sinking each `cset r cc` past flag/`r`-neutral moves so it lands next to its `cmp-i r 0` test.
xa_be_a64_peep_pre_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= cset) andalso al_pairp(al_cdr(Xs))) of
                true ->
                    M = xa_be_a64_peep_cset_sink_scan(al_cdr(Xs), al_nth(1, Ins), 4, nil),
                    case (M =:= nil orelse M =:= []) of
                        true -> xa_be_a64_peep_pre_loop(al_cdr(Xs), al_cons(Ins, Acc));
                        false -> xa_be_a64_peep_pre_loop(al_cdr(M), al_cons(Ins, xa_append_fast(al_car(M), Acc)))
                    end;
                false -> xa_be_a64_peep_pre_loop(al_cdr(Xs), al_cons(Ins, Acc))
            end
    end.

%% True when `xs` contains an instruction with opcode `op` (zero-alloc prescan).
xa_be_a64_peep_has_op_p(Xs, Op) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= Op) of
            true -> true;
            false -> xa_be_a64_peep_has_op_p(al_cdr(Xs), Op)
        end
    end.

%% Pre-peephole pass: sinks `cset` next to its `cmp-i #0` so the backward fusion folds `cset; cmp; csel/b.cc` (bool
%% boxing of `fcmp` results). Returns `ir` itself when it contains no `cset`.
xa_be_a64_peep_pre(Ir) ->
    case al_truthy(xa_be_a64_peep_has_op_p(Ir, cset)) of
        true -> xa_be_a64_peep_pre_loop(Ir, nil);
        false -> Ir
    end.

%% True for the frame base registers whose slots are thread-private and never device memory (`x29`, `sp`).
xa_be_a64_peep_frame_base_p(B) ->
    ((B =:= 29) orelse (B =:= 31)).

%% Rewrite for `str/stur xR, [fb, off]; ldr/ldur xR2, [fb, off]`: `'drop` (R2 = R), a `mov-rr R2 R`, or nil (no match).
xa_be_a64_peep_st_ld_rep(Ins, Ins1) ->
    Op = al_car(Ins),
    Op1 = al_car(Ins1),
    case (((Op =:= 'str-x') orelse (Op =:= 'stur-x')) andalso
        ((Op1 =:= 'ldr-x') orelse (Op1 =:= 'ldur-x')) andalso
        al_truthy(xa_be_a64_peep_frame_base_p(al_nth(2, Ins))) andalso
        (al_nth(2, Ins) =:= al_nth(2, Ins1)) andalso
        (al_nth(3, Ins) =:= al_nth(3, Ins1)) andalso
        is_number(al_nth(1, Ins)) andalso
        is_number(al_nth(1, Ins1)) andalso
        (al_nth(1, Ins) < 29) andalso
        (al_nth(1, Ins1) < 29)) of
        true ->
            case (al_nth(1, Ins) =:= al_nth(1, Ins1)) of
                true -> drop;
                false -> ['mov-rr', al_nth(1, Ins1), al_nth(1, Ins)]
            end;
        false -> nil
    end.

%% True when `mov-rr d s` is dead because the very next instruction overwrites all of `d` without reading it.
xa_be_a64_peep_dead_mov_p(Ins, Ins1) ->
    D = al_nth(1, Ins),
    S = al_nth(2, Ins),
    case is_number(D) of
        true ->
            case is_number(S) of
                true ->
                    case (D < 29) of
                        true ->
                            case (S < 31) of true -> xa_be_a64_peep_kills_gpr_p(Ins1, D); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Rewrite `cmp-i r 0; bcond cc L` (`eq`/`ne`/`lt`/`ge`/`ls`/`hi`) to `cbz`/`cbnz`/`tbnz #63`/`tbz #63` when flags are dead.
xa_be_a64_peep_cmp0_br(Ins, Ins1, Rest, FlagM) ->
    case ((al_car(Ins) =:= 'cmp-i') andalso
        (al_nth(2, Ins) =:= 0) andalso
        is_number(al_nth(1, Ins)) andalso
        (al_nth(1, Ins) < 31) andalso
        (al_car(Ins1) =:= bcond)) of
        true ->
            R = al_nth(1, Ins),
            Cc = al_nth(1, Ins1),
            Tgt = al_nth(2, Ins1),
            Br = case ((Cc =:= "eq") orelse (Cc =:= "e") orelse (Cc =:= "ls") orelse (Cc =:= "be")) of
                true -> [cbz, R, Tgt];
                false -> case ((Cc =:= "ne") orelse (Cc =:= "hi") orelse (Cc =:= "a")) of
                    true -> [cbnz, R, Tgt];
                    false -> case ((Cc =:= "lt") orelse (Cc =:= "l") orelse (Cc =:= "mi")) of
                        true -> [tbnz, R, 63, Tgt];
                        false -> case ((Cc =:= "ge") orelse (Cc =:= "pl")) of
                            true -> [tbz, R, 63, Tgt];
                            false -> nil
                        end
                    end
                end
            end,
            case ((not (Br =:= nil orelse Br =:= [])) andalso
                al_truthy(xa_be_a64_peep_flags_dead_both_p(Rest, Tgt, FlagM))) of
                true -> Br;
                false -> nil
            end;
        false -> nil
    end.

%% Map a non-flag-setting add/sub opcode to its flag-setting `adds`/`subs` counterpart, or nil.
% local
xa_be_a64_peep_to_alus(Op) ->
    case Op of
        'add-i' -> 'adds-i';
        'sub-i' -> 'subs-i';
        'add-i12' -> 'adds-i12';
        'sub-i12' -> 'subs-i12';
        'add-r' -> 'adds-r';
        'sub-r' -> 'subs-r';
        _ -> nil
    end.

%% True when ARMv8 condition `cc` depends strictly on Z and/or N flags (never C or V), exact for `adds`/`subs` vs `cmp #0`.
% local
xa_be_a64_peep_zn_cc_p(Cc) ->
    ((Cc =:= "eq") orelse
        (Cc =:= "e") orelse
        (Cc =:= "ne") orelse
        (Cc =:= "mi") orelse
        (Cc =:= "pl")).

%% Try folding `(add/sub d rn x); (cmp-i d 0); <Z/N-only cset/csel/csinc/csinv/csneg or b.mi/b.pl>` into `adds`/`subs`.
% local
xa_be_a64_peep_fold_alus(Ins, Ins1, Rest, FlagM) ->
    Sop = xa_be_a64_peep_to_alus(al_car(Ins)),
    case ((Sop =:= nil orelse Sop =:= []) orelse
        (not (is_list(Rest) andalso Rest =/= [])) orelse
        (not (al_car(Ins1) =:= 'cmp-i')) orelse
        (not (al_nth(2, Ins1) =:= 0))) of
        true -> nil;
        false ->
            D = al_nth(1, Ins),
            Rn = al_nth(2, Ins),
            Ins2 = al_car(Rest),
            Op2 = al_car(Ins2),
            case ((not is_number(D)) orelse
                (D < 0) orelse
                (D >= 31) orelse
                (not is_number(Rn)) orelse
                (Rn < 0) orelse
                (Rn >= 31) orelse
                (((al_car(Ins) =:= 'add-r') orelse (al_car(Ins) =:= 'sub-r')) andalso
                    ((not is_number(al_nth(3, Ins))) orelse (al_nth(3, Ins) >= 31))) orelse
                (not (al_nth(1, Ins1) =:= D))) of
                true -> nil;
                false -> case ((Op2 =:= bcond) andalso
                    ((al_nth(1, Ins2) =:= "mi") orelse (al_nth(1, Ins2) =:= "pl")) andalso
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(al_cdr(Rest), al_nth(2, Ins2), FlagM))) of
                    true -> al_cons(al_cons(Sop, al_cdr(Ins)), Rest);
                    false -> case (((Op2 =:= cset) orelse
                            (Op2 =:= csel) orelse
                            (Op2 =:= csinc) orelse
                            (Op2 =:= csinv) orelse
                            (Op2 =:= csneg)) andalso
                        al_truthy(xa_be_a64_peep_zn_cc_p(
                            case (Op2 =:= cset) of
                                true -> al_nth(2, Ins2);
                                false -> al_nth(4, Ins2)
                            end
                        )) andalso
                        al_truthy(xa_be_a64_peep_flags_dead_next_p(al_cdr(Rest), FlagM, 16))) of
                        true -> al_cons(al_cons(Sop, al_cdr(Ins)), Rest);
                        false -> nil
                    end
                end
            end
    end.

%% Emit 1-insn single-bit extract `(and-bm dst rn 0 0)` (bit 0) or `(ubfm dst rn bit bit)` (bits 1..63).
% local
xa_be_a64_peep_bit_extract(Dst, Rn, Bit) ->
    case (Bit =:= 0) of
        true -> ['and-bm', Dst, Rn, 0, 0];
        false -> [ubfm, Dst, Rn, Bit, Bit]
    end.

%% Fold single-bit `and-bm d rn immr 0; cmp-i d 0; (b.eq/ne | cset ne)` when `d` and flags are dead, or return nil.
%% On the `bcond` arm, require `d == 16` and `x16-ok-p` so `d` is proven dead across both fallthrough and branch target.
% local
xa_be_a64_peep_fold_and_bit(Ins, Ins1, Rest, FlagM, X16OkP) ->
    case (not ((al_car(Ins) =:= 'and-bm') andalso
        (al_nth(4, Ins) =:= 0) andalso
        (al_nth(1, Ins) < 31) andalso
        (al_nth(2, Ins) < 31) andalso
        (al_car(Ins1) =:= 'cmp-i') andalso
        (al_nth(1, Ins1) =:= al_nth(1, Ins)) andalso
        (al_nth(2, Ins1) =:= 0) andalso
        (is_list(Rest) andalso Rest =/= []))) of
        true -> nil;
        false ->
            D = al_nth(1, Ins),
            Rn = al_nth(2, Ins),
            Bit = (al_wrap((64 - al_nth(3, Ins))) band 63),
            Ins2 = al_car(Rest),
            Op2 = al_car(Ins2),
            Tail = al_cdr(Rest),
            case ((Op2 =:= bcond) andalso
                ((al_nth(1, Ins2) =:= "eq") orelse (al_nth(1, Ins2) =:= "e") orelse (al_nth(1, Ins2) =:= "ne")) andalso
                al_truthy(xa_be_a64_peep_flags_dead_both_p(Tail, al_nth(2, Ins2), FlagM)) andalso
                (D =:= 16) andalso
                al_truthy(X16OkP) andalso
                al_truthy(xa_be_a64_peep_gpr_dead_in_p(Tail, 16, 8))) of
                true -> al_cons([
    case (al_nth(1, Ins2) =:= "ne") of
        true -> tbnz;
        false -> tbz
    end,
    Rn,
    Bit,
    al_nth(2, Ins2)
], Tail);
                false -> case ((Op2 =:= cset) andalso
                    (al_nth(2, Ins2) =:= "ne") andalso
                    (al_nth(1, Ins2) < 31) andalso
                    ((al_nth(1, Ins2) =:= D) orelse al_truthy(xa_be_a64_peep_gpr_dead_in_p(Tail, D, 8))) andalso
                    al_truthy(xa_be_a64_peep_flags_dead_next_p(Tail, FlagM, 16))) of
                    true -> al_cons(xa_be_a64_peep_bit_extract(al_nth(1, Ins2), Rn, Bit), Tail);
                    false -> nil
                end
            end
    end.

%% Advance intra-block GPR copy-equivalence alist `copy-m` across one emitted post-RA instruction.
% local
xa_be_a64_peep_post_cp_step(Ins, CopyM) ->
    Op = al_car(Ins),
    case (Op =:= 'mov-rr') of
        true -> D = al_nth(1, Ins),
        S = al_nth(2, Ins),
        case ((D < 31) andalso (S < 31)) of
            true ->
                al_cons(al_cons(D, S), case (CopyM =:= nil orelse CopyM =:= []) of
    true -> nil;
    false -> xa_be_a64_peep_al_del_copy(D, CopyM, nil)
end);
            false -> nil
        end;
        false -> case (CopyM =:= nil orelse CopyM =:= []) of
            true -> nil;
            false -> case (Op =:= 'stp-pre') of
                true -> Rn = al_nth(3, Ins),
                case (Rn < 31) of
                    true -> xa_be_a64_peep_al_del_copy(Rn, CopyM, nil);
                    false -> CopyM
                end;
                false -> case al_truthy(case Op of
                    AlCase_1 when AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmp-i12'; AlCase_1 =:= 'cmn-i12'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-sp'; AlCase_1 =:= 'cmp-r-asr63'; AlCase_1 =:= 'cmp-r-lsl'; AlCase_1 =:= 'cmp-r-lsr'; AlCase_1 =:= 'cmp-r-asr'; AlCase_1 =:= 'ccmp-i'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'tst-bm0'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'tst-r-lsl'; AlCase_1 =:= 'tst-r-lsr'; AlCase_1 =:= 'tst-r-asr'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'str-rq'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldr-s'; AlCase_1 =:= 'ldur-s'; AlCase_1 =:= 'ldr-q'; AlCase_1 =:= 'ldur-q'; AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'ldr-rs'; AlCase_1 =:= 'ldr-rq'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'stp-d-off'; AlCase_1 =:= 'ldp-d-off'; AlCase_1 =:= 'stp-q-off'; AlCase_1 =:= 'ldp-q-off'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcmp-s'; AlCase_1 =:= 'fadd-d'; AlCase_1 =:= 'fsub-d'; AlCase_1 =:= 'fmul-d'; AlCase_1 =:= 'fdiv-d'; AlCase_1 =:= 'fsqrt-d'; AlCase_1 =:= 'frintm-d'; AlCase_1 =:= 'frintp-d'; AlCase_1 =:= 'frintz-d'; AlCase_1 =:= 'fmadd-d'; AlCase_1 =:= 'fmsub-d'; AlCase_1 =:= 'fcsel-d'; AlCase_1 =:= 'fmov-dd'; AlCase_1 =:= 'fmov-di'; AlCase_1 =:= 'fmov-dx'; AlCase_1 =:= 'scvtf-dx'; AlCase_1 =:= 'fadd-s'; AlCase_1 =:= 'fsub-s'; AlCase_1 =:= 'fmul-s'; AlCase_1 =:= 'fdiv-s'; AlCase_1 =:= 'fsqrt-s'; AlCase_1 =:= 'fmadd-s'; AlCase_1 =:= 'fmsub-s'; AlCase_1 =:= 'fmov-ss'; AlCase_1 =:= 'fmov-sx'; AlCase_1 =:= 'fcvt-ds'; AlCase_1 =:= 'fcvt-sd'; AlCase_1 =:= 'fcvt-sh'; AlCase_1 =:= 'fcvt-hs'; AlCase_1 =:= 'v-mov'; AlCase_1 =:= 'v-movi0'; AlCase_1 =:= 'v-add'; AlCase_1 =:= 'v-sub'; AlCase_1 =:= 'v-mul'; AlCase_1 =:= 'v-mla'; AlCase_1 =:= 'v-smin'; AlCase_1 =:= 'v-smax'; AlCase_1 =:= 'v-cmeq'; AlCase_1 =:= 'v-cmgt'; AlCase_1 =:= 'v-fadd'; AlCase_1 =:= 'v-fsub'; AlCase_1 =:= 'v-fmul'; AlCase_1 =:= 'v-fdiv'; AlCase_1 =:= 'v-fsqrt'; AlCase_1 =:= 'v-fmla'; AlCase_1 =:= 'v-fmls'; AlCase_1 =:= 'v-fcmeq'; AlCase_1 =:= 'v-fcmgt'; AlCase_1 =:= 'v-orr'; AlCase_1 =:= 'v-and'; AlCase_1 =:= 'v-eor'; AlCase_1 =:= 'v-bsl'; AlCase_1 =:= 'v-ushr'; AlCase_1 =:= 'v-usra'; AlCase_1 =:= 'v-addv'; AlCase_1 =:= 'v-sminv'; AlCase_1 =:= 'v-smaxv'; AlCase_1 =:= 'v-dup-gpr'; AlCase_1 =:= 'v-dup-elt'; AlCase_1 =:= nop; AlCase_1 =:= yield; AlCase_1 =:= clrex; AlCase_1 =:= 'dmb-ish'; AlCase_1 =:= 'dmb-osh'; AlCase_1 =:= 'dmb-ishld'; AlCase_1 =:= 'dmb-oshld'; AlCase_1 =:= 'dsb-ish'; AlCase_1 =:= 'dsb-ishst'; AlCase_1 =:= 'dsb-sy'; AlCase_1 =:= isb -> true;
                    _ -> nil
                end) of
                    true -> CopyM;
                    false -> case (Op =:= 'ldp-off') of
                        true -> Cm1 = xa_be_a64_peep_al_del_copy(al_nth(1, Ins), CopyM, nil),
                        case (Cm1 =:= nil orelse Cm1 =:= []) of
                            true -> nil;
                            false -> xa_be_a64_peep_al_del_copy(al_nth(2, Ins), Cm1, nil)
                        end;
                        false -> case (Op =:= 'adr-str-x') of
                            true -> xa_be_a64_peep_al_del_copy(al_nth(2, Ins), CopyM, nil);
                            false -> case al_truthy(xa_be_a64_peep_single_gpr_def_p(Op)) of
                                true -> D_1 = al_nth(1, Ins),
                                case (D_1 < 31) of
                                    true -> xa_be_a64_peep_al_del_copy(D_1, CopyM, nil);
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

%% Unscale narrow-load tagged-shift roundtrip `(load32/16/8 d ...); (ubfm d d 61 60); (add-i/sub-i d d 8*K); (sbfm d d 3 63)`
%% into `(load d ...); (add-i/sub-i d d K)` (exact: 32-bit/narrow values cannot overflow bit 63 under `lsl #3 + imm12`).
% local
xa_be_a64_peep_unscale_narrow(Ins, Rest) ->
    Op = al_car(Ins),
    case (not (al_truthy(case Op of
            AlCase_1 when AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldrsb-rx' -> true;
            _ -> nil
        end) andalso
        (is_list(Rest) andalso Rest =/= []) andalso
        al_pairp(al_cdr(Rest)) andalso
        al_pairp(al_cdr(al_cdr(Rest))))) of
        true -> nil;
        false ->
            D = al_nth(1, Ins),
            I1 = al_nth(0, Rest),
            I2 = al_nth(1, Rest),
            I3 = al_nth(2, Rest),
            case (is_number(D) andalso
                (D < 29) andalso
                (I1 =:= [ubfm, D, D, 61, 60]) andalso
                ((al_car(I2) =:= 'add-i') orelse (al_car(I2) =:= 'sub-i')) andalso
                (al_nth(1, I2) =:= D) andalso
                (al_nth(2, I2) =:= D) andalso
                is_number(al_nth(3, I2)) andalso
                ((al_nth(3, I2) band 7) =:= 0) andalso
                (I3 =:= [sbfm, D, D, 3, 63])) of
                true ->
                    K = (al_nth(3, I2) bsr 3),
                    Tail = al_cdr(al_cdr(al_cdr(Rest))),
                    case (K =:= 0) of
                        true -> al_cons(Ins, Tail);
                        false -> [Ins | al_cons([al_car(I2), D, D, K], Tail)]
                    end;
                false -> nil
            end
    end.

%% Forward post-RA rewrite loop over final IR: unref-label drop, copy-redundant/self/dead/folded moves, 1-step retarget,
%% frame reload forwarding, branch inversion, `cbz`/`cbnz`/`tbz`/`tbnz`, range/swidth/select/adds/mul-add/shift-ALU.
% local
xa_be_a64_peep_post_loop_ex(Xs, RefM, FlagM, BackM, X16OkP, CopyM, Acc, Chg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Chg, lists:reverse(Acc));
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Rest = al_cdr(Xs),
            Ins1 = case (is_list(Rest) andalso Rest =/= []) of
                true -> al_car(Rest);
                false -> nil
            end,
            case ((Op =:= lbl) andalso
                (not (RefM =:= nil orelse RefM =:= [])) andalso
                al_truthy(xa_be_a64_peep_local_lbl_p(al_car(al_cdr(Ins)))) andalso
                (not maps:is_key(al_car(al_cdr(Ins)), RefM))) of
                true -> xa_be_a64_peep_post_loop_ex(Rest, RefM, FlagM, BackM, X16OkP, CopyM, Acc, true);
                false -> case ((Op =:= 'mov-rr') andalso (al_nth(1, Ins) =:= al_nth(2, Ins))) of
                    true -> xa_be_a64_peep_post_loop_ex(Rest, RefM, FlagM, BackM, X16OkP, CopyM, Acc, true);
                    false -> case ((Op =:= 'mov-rr') andalso
                        (al_nth(1, Ins) < 31) andalso
                        (al_nth(2, Ins) < 31) andalso
                        (not (CopyM =:= nil orelse CopyM =:= [])) andalso
                        al_truthy(begin
                            C1 = xa_be_a64_peep_al_get(al_nth(1, Ins), CopyM),
                            C2 = xa_be_a64_peep_al_get(al_nth(2, Ins), CopyM),
                            (((not (C1 =:= nil orelse C1 =:= [])) andalso (C1 =:= al_nth(2, Ins))) orelse
                                ((not (C2 =:= nil orelse C2 =:= [])) andalso (C2 =:= al_nth(1, Ins))))
                        end)) of
                        true -> xa_be_a64_peep_post_loop_ex(Rest, RefM, FlagM, BackM, X16OkP, CopyM, Acc, true);
                        false -> case ((Op =:= 'mov-rr') andalso
                            (is_list(Ins1) andalso Ins1 =/= []) andalso
                            al_truthy(xa_be_a64_peep_dead_mov_p(Ins, Ins1))) of
                            true -> xa_be_a64_peep_post_loop_ex(Rest, RefM, FlagM, BackM, X16OkP, CopyM, Acc, true);
                            false -> case ((Op =:= 'mov-rr') andalso
                                (is_list(Ins1) andalso Ins1 =/= []) andalso
                                (al_nth(1, Ins) < 31) andalso
                                (al_nth(2, Ins) < 31) andalso
                                (not (al_nth(1, Ins) =:= 29)) andalso
                                (not (al_nth(1, Ins) =:= 9)) andalso
                                (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
                                al_truthy(begin
                                    Fmo = case xa_be_a64_peep_fold_mov_op(al_nth(1, Ins), al_nth(2, Ins), Ins1) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xa_be_a64_peep_fold_mov_mem(al_nth(1, Ins), al_nth(2, Ins), Ins1, al_cdr(Rest))
                                    end,
                                    (not (Fmo =:= nil orelse Fmo =:= []))
                                end)) of
                                true -> Fmo_1 = case xa_be_a64_peep_fold_mov_op(al_nth(1, Ins), al_nth(2, Ins), Ins1) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        xa_be_a64_peep_fold_mov_mem(al_nth(1, Ins), al_nth(2, Ins), Ins1, al_cdr(Rest))
                                end,
                                xa_be_a64_peep_post_loop_ex(
                                    al_cons(Fmo_1, al_cdr(Rest)),
                                    RefM,
                                    FlagM,
                                    BackM,
                                    X16OkP,
                                    CopyM,
                                    Acc,
                                    true
                                );
                                false -> case (Ins1 =:= nil orelse Ins1 =:= []) of
                                    true -> xa_be_a64_peep_post_loop_ex(
                                        Rest,
                                        RefM,
                                        FlagM,
                                        BackM,
                                        X16OkP,
                                        xa_be_a64_peep_post_cp_step(Ins, CopyM),
                                        al_cons(Ins, Acc),
                                        Chg
                                    );
                                    false -> case ((Op =:= movz) andalso
                                        (al_nth(1, Ins) =:= 16) andalso
                                        (al_nth(2, Ins) =:= 0) andalso
                                        (al_nth(3, Ins) =:= 0) andalso
                                        ((al_car(Ins1) =:= 'str-x') orelse (al_car(Ins1) =:= 'stur-x')) andalso
                                        (al_nth(1, Ins1) =:= 16) andalso
                                        (not (al_nth(2, Ins1) =:= 16)) andalso
                                        al_truthy(xa_be_a64_peep_gpr_dead_in_p(al_cdr(Rest), 16, 8))) of
                                        true -> xa_be_a64_peep_post_loop_ex(
                                            al_cons([al_car(Ins1), 31, al_nth(2, Ins1), al_nth(3, Ins1)], al_cdr(Rest)),
                                            RefM,
                                            FlagM,
                                            BackM,
                                            X16OkP,
                                            CopyM,
                                            Acc,
                                            true
                                        );
                                        false -> case (((Op =:= 'orr-bm') orelse (Op =:= movn)) andalso
                                            (not (FlagM =:= nil orelse FlagM =:= [])) andalso
                                            (not al_null(xa_be_a64_peep_fold_swidth_range(Ins, Rest, FlagM, X16OkP, nil)))) of
                                            true -> xa_be_a64_peep_post_loop_ex(
                                                xa_be_a64_peep_fold_swidth_range(Ins, Rest, FlagM, X16OkP, nil),
                                                RefM,
                                                FlagM,
                                                BackM,
                                                X16OkP,
                                                CopyM,
                                                Acc,
                                                true
                                            );
                                            false -> case ((Op =:= b) andalso al_truthy(xa_be_a64_peep_leading_lbl_p(Rest, al_car(al_cdr(Ins))))) of
                                                true -> xa_be_a64_peep_post_loop_ex(Rest, RefM, FlagM, BackM, X16OkP, CopyM, Acc, true);
                                                false -> case ((Op =:= bcond) orelse
                                                    (Op =:= cbz) orelse
                                                    (Op =:= cbnz) orelse
                                                    (Op =:= tbz) orelse
                                                    (Op =:= tbnz)) of
                                                    true -> Tgt = xa_be_a64_peep_br_tgt(Ins),
                                                    Sel = case (RefM =:= nil orelse RefM =:= []) of
                                                        true -> nil;
                                                        false -> xa_be_a64_peep_fold_select_ex(Ins, Rest, Tgt, RefM, BackM, FlagM, X16OkP)
                                                    end,
                                                    Tbr = case ((not (Sel =:= nil orelse Sel =:= [])) orelse (FlagM =:= nil orelse FlagM =:= [])) of
                                                        true -> nil;
                                                        false -> xa_be_a64_peep_fold_tbnz63_range(Ins, Rest, RefM, FlagM, nil)
                                                    end,
                                                    Ccmp = case ((Sel =:= nil orelse Sel =:= []) andalso
                                                        (Tbr =:= nil orelse Tbr =:= []) andalso
                                                        (Op =:= bcond) andalso
                                                        (not (FlagM =:= nil orelse FlagM =:= []))) of
                                                        true -> xa_be_a64_peep_fold_ccmp(Ins, Rest, FlagM, nil);
                                                        false -> nil
                                                    end,
                                                    Td = case ((Sel =:= nil orelse Sel =:= []) andalso
                                                        (Tbr =:= nil orelse Tbr =:= []) andalso
                                                        (Ccmp =:= nil orelse Ccmp =:= []) andalso
                                                        (not (RefM =:= nil orelse RefM =:= []))) of
                                                        true -> xa_be_a64_peep_fold_tail_diamond(Ins, Rest, Tgt, RefM, BackM);
                                                        false -> nil
                                                    end,
                                                    case (not (Sel =:= nil orelse Sel =:= [])) of
                                                        true -> xa_be_a64_peep_post_loop_ex(
                                                            xa_append_fast(al_car(Sel), al_cdr(Sel)),
                                                            RefM,
                                                            FlagM,
                                                            BackM,
                                                            X16OkP,
                                                            CopyM,
                                                            Acc,
                                                            true
                                                        );
                                                        false -> case (not (Tbr =:= nil orelse Tbr =:= [])) of
                                                            true -> xa_be_a64_peep_post_loop_ex(Tbr, RefM, FlagM, BackM, X16OkP, CopyM, Acc, true);
                                                            false -> case (not (Ccmp =:= nil orelse Ccmp =:= [])) of
                                                                true -> xa_be_a64_peep_post_loop_ex(Ccmp, RefM, FlagM, BackM, X16OkP, CopyM, Acc, true);
                                                                false -> case (not (Td =:= nil orelse Td =:= [])) of
                                                                    true -> xa_be_a64_peep_post_loop_ex(Td, RefM, FlagM, BackM, X16OkP, CopyM, Acc, true);
                                                                    false -> case al_truthy(xa_be_a64_peep_leading_lbl_p(Rest, Tgt)) of
                                                                        true -> xa_be_a64_peep_post_loop_ex(Rest, RefM, FlagM, BackM, X16OkP, CopyM, Acc, true);
                                                                        false -> case ((al_car(Ins1) =:= b) andalso
                                                                            al_truthy(xa_be_a64_peep_leading_lbl_p(al_cdr(Rest), Tgt)) andalso
                                                                            (not al_null(xa_be_a64_peep_invert_br(Ins, al_car(al_cdr(Ins1)))))) of
                                                                            true -> Inv = xa_be_a64_peep_invert_br(Ins, al_car(al_cdr(Ins1))),
                                                                            xa_be_a64_peep_post_loop_ex(
                                                                                al_cons(Inv, al_cdr(Rest)),
                                                                                RefM,
                                                                                FlagM,
                                                                                BackM,
                                                                                X16OkP,
                                                                                CopyM,
                                                                                Acc,
                                                                                true
                                                                            );
                                                                            false -> xa_be_a64_peep_post_loop_ex(Rest, RefM, FlagM, BackM, X16OkP, CopyM, al_cons(Ins, Acc), Chg)
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end;
                                                    false -> case ((Op =:= 'str-x') orelse (Op =:= 'stur-x')) of
                                                        true -> Rep = xa_be_a64_peep_st_ld_rep(Ins, Ins1),
                                                        case (Rep =:= nil orelse Rep =:= []) of
                                                            true -> xa_be_a64_peep_post_loop_ex(Rest, RefM, FlagM, BackM, X16OkP, CopyM, al_cons(Ins, Acc), Chg);
                                                            false -> case (Rep =:= drop) of
                                                                true -> xa_be_a64_peep_post_loop_ex(
                                                                    al_cdr(Rest),
                                                                    RefM,
                                                                    FlagM,
                                                                    BackM,
                                                                    X16OkP,
                                                                    CopyM,
                                                                    al_cons(Ins, Acc),
                                                                    true
                                                                );
                                                                false -> xa_be_a64_peep_post_loop_ex(
                                                                    al_cons(Rep, al_cdr(Rest)),
                                                                    RefM,
                                                                    FlagM,
                                                                    BackM,
                                                                    X16OkP,
                                                                    CopyM,
                                                                    al_cons(Ins, Acc),
                                                                    true
                                                                )
                                                            end
                                                        end;
                                                        false -> case ((Op =:= 'cmp-i') andalso (not (FlagM =:= nil orelse FlagM =:= []))) of
                                                            true -> Fz = xa_be_a64_peep_cmp0_br(Ins, Ins1, al_cdr(Rest), FlagM),
                                                            Rng = case (Fz =:= nil orelse Fz =:= []) of
                                                                true -> xa_be_a64_peep_fold_range_cm(al_nth(1, Ins), al_nth(2, Ins), Rest, RefM, FlagM, X16OkP, nil);
                                                                false -> nil
                                                            end,
                                                            C1b = case ((Fz =:= nil orelse Fz =:= []) andalso (Rng =:= nil orelse Rng =:= [])) of
                                                                true -> xa_be_a64_peep_fold_cmp_1bit(al_nth(1, Ins), al_nth(2, Ins), Rest, FlagM, X16OkP, nil);
                                                                false -> nil
                                                            end,
                                                            case (not (Fz =:= nil orelse Fz =:= [])) of
                                                                true -> xa_be_a64_peep_post_loop_ex(al_cons(Fz, al_cdr(Rest)), RefM, FlagM, BackM, X16OkP, CopyM, Acc, true);
                                                                false -> case (not (Rng =:= nil orelse Rng =:= [])) of
                                                                    true -> xa_be_a64_peep_post_loop_ex(Rng, RefM, FlagM, BackM, X16OkP, CopyM, Acc, true);
                                                                    false -> case (not (C1b =:= nil orelse C1b =:= [])) of
                                                                        true -> xa_be_a64_peep_post_loop_ex(C1b, RefM, FlagM, BackM, X16OkP, CopyM, Acc, true);
                                                                        false -> case ((al_nth(2, Ins) =:= 0) andalso
                                                                            (al_nth(1, Ins) < 31) andalso
                                                                            (al_car(Ins1) =:= cset) andalso
                                                                            (al_nth(1, Ins1) < 31) andalso
                                                                            ((al_nth(2, Ins1) =:= "lt") orelse (al_nth(2, Ins1) =:= "l") orelse (al_nth(2, Ins1) =:= "mi")) andalso
                                                                            al_truthy(xa_be_a64_peep_flags_dead_next_p(al_cdr(Rest), FlagM, 16))) of
                                                                            true -> xa_be_a64_peep_post_loop_ex(
                                                                                al_cdr(Rest),
                                                                                RefM,
                                                                                FlagM,
                                                                                BackM,
                                                                                X16OkP,
                                                                                xa_be_a64_peep_post_cp_step([ubfm, al_nth(1, Ins1), al_nth(1, Ins), 63, 63], CopyM),
                                                                                al_cons([ubfm, al_nth(1, Ins1), al_nth(1, Ins), 63, 63], Acc),
                                                                                true
                                                                            );
                                                                            false -> xa_be_a64_peep_post_loop_ex(Rest, RefM, FlagM, BackM, X16OkP, CopyM, al_cons(Ins, Acc), Chg)
                                                                        end
                                                                    end
                                                                end
                                                            end;
                                                            false -> case ((Op =:= csel) andalso (al_nth(2, Ins) =:= al_nth(3, Ins)) andalso (al_nth(1, Ins) < 29)) of
                                                                true -> D = al_nth(1, Ins),
                                                                S = al_nth(2, Ins),
                                                                xa_be_a64_peep_post_loop_ex(
                                                                    case (S =:= 31) of
                                                                        true -> al_cons([movz, D, 0, 0], Rest);
                                                                        false -> case (D =:= S) of
                                                                            true -> Rest;
                                                                            false -> al_cons(['mov-rr', D, S], Rest)
                                                                        end
                                                                    end,
                                                                    RefM,
                                                                    FlagM,
                                                                    BackM,
                                                                    X16OkP,
                                                                    CopyM,
                                                                    Acc,
                                                                    true
                                                                );
                                                                false -> case (((Op =:= 'orr-r') orelse (Op =:= 'and-r') orelse (Op =:= 'eor-r') orelse (Op =:= 'sub-r')) andalso
                                                                    (al_nth(2, Ins) =:= al_nth(3, Ins)) andalso
                                                                    (al_nth(1, Ins) < 29) andalso
                                                                    (al_nth(2, Ins) < 31)) of
                                                                    true -> D_1 = al_nth(1, Ins),
                                                                    S_1 = al_nth(2, Ins),
                                                                    xa_be_a64_peep_post_loop_ex(
                                                                        case ((Op =:= 'eor-r') orelse (Op =:= 'sub-r')) of
                                                                            true -> al_cons([movz, D_1, 0, 0], Rest);
                                                                            false -> case (D_1 =:= S_1) of
                                                                                true -> Rest;
                                                                                false -> al_cons(['mov-rr', D_1, S_1], Rest)
                                                                            end
                                                                        end,
                                                                        RefM,
                                                                        FlagM,
                                                                        BackM,
                                                                        X16OkP,
                                                                        CopyM,
                                                                        Acc,
                                                                        true
                                                                    );
                                                                    false -> case ((Op =:= 'tst-bm') andalso
                                                                        (al_nth(3, Ins) =:= 0) andalso
                                                                        (al_nth(1, Ins) < 31) andalso
                                                                        (not (FlagM =:= nil orelse FlagM =:= []))) of
                                                                        true -> Bit = (al_wrap((64 - al_nth(2, Ins))) band 63),
                                                                        case ((al_car(Ins1) =:= bcond) andalso
                                                                            ((al_nth(1, Ins1) =:= "eq") orelse (al_nth(1, Ins1) =:= "e") orelse (al_nth(1, Ins1) =:= "ne")) andalso
                                                                            al_truthy(xa_be_a64_peep_flags_dead_both_p(al_cdr(Rest), al_nth(2, Ins1), FlagM))) of
                                                                            true -> xa_be_a64_peep_post_loop_ex(
                                                                                al_cons([
                                                                                    case (al_nth(1, Ins1) =:= "ne") of
                                                                                        true -> tbnz;
                                                                                        false -> tbz
                                                                                    end,
                                                                                    al_nth(1, Ins),
                                                                                    Bit,
                                                                                    al_nth(2, Ins1)
                                                                                ], al_cdr(Rest)),
                                                                                RefM,
                                                                                FlagM,
                                                                                BackM,
                                                                                X16OkP,
                                                                                CopyM,
                                                                                Acc,
                                                                                true
                                                                            );
                                                                            false -> case ((al_car(Ins1) =:= cset) andalso
                                                                                (al_nth(2, Ins1) =:= "ne") andalso
                                                                                (al_nth(1, Ins1) < 31) andalso
                                                                                al_truthy(xa_be_a64_peep_flags_dead_next_p(al_cdr(Rest), FlagM, 16))) of
                                                                                true -> Be = xa_be_a64_peep_bit_extract(al_nth(1, Ins1), al_nth(1, Ins), Bit),
                                                                                xa_be_a64_peep_post_loop_ex(
                                                                                    al_cdr(Rest),
                                                                                    RefM,
                                                                                    FlagM,
                                                                                    BackM,
                                                                                    X16OkP,
                                                                                    xa_be_a64_peep_post_cp_step(Be, CopyM),
                                                                                    al_cons(Be, Acc),
                                                                                    true
                                                                                );
                                                                                false -> xa_be_a64_peep_post_loop_ex(Rest, RefM, FlagM, BackM, X16OkP, CopyM, al_cons(Ins, Acc), Chg)
                                                                            end
                                                                        end;
                                                                        false -> case ((Op =:= 'and-bm') andalso
                                                                            (not (FlagM =:= nil orelse FlagM =:= [])) andalso
                                                                            (not al_null(xa_be_a64_peep_fold_and_bit(Ins, Ins1, al_cdr(Rest), FlagM, X16OkP)))) of
                                                                            true -> xa_be_a64_peep_post_loop_ex(
                                                                                xa_be_a64_peep_fold_and_bit(Ins, Ins1, al_cdr(Rest), FlagM, X16OkP),
                                                                                RefM,
                                                                                FlagM,
                                                                                BackM,
                                                                                X16OkP,
                                                                                CopyM,
                                                                                Acc,
                                                                                true
                                                                            );
                                                                            false -> case ((not (FlagM =:= nil orelse FlagM =:= [])) andalso
                                                                                (not al_null(xa_be_a64_peep_to_alus(Op))) andalso
                                                                                (not al_null(xa_be_a64_peep_fold_alus(Ins, Ins1, al_cdr(Rest), FlagM)))) of
                                                                                true -> xa_be_a64_peep_post_loop_ex(
                                                                                    xa_be_a64_peep_fold_alus(Ins, Ins1, al_cdr(Rest), FlagM),
                                                                                    RefM,
                                                                                    FlagM,
                                                                                    BackM,
                                                                                    X16OkP,
                                                                                    CopyM,
                                                                                    Acc,
                                                                                    true
                                                                                );
                                                                                false -> case ((Op =:= mul) andalso (not al_null(xa_be_a64_peep_fold_mul_add_ex(Ins, Ins1, al_cdr(Rest))))) of
                                                                                    true -> xa_be_a64_peep_post_loop_ex(
                                                                                        al_cons(xa_be_a64_peep_fold_mul_add_ex(Ins, Ins1, al_cdr(Rest)), al_cdr(Rest)),
                                                                                        RefM,
                                                                                        FlagM,
                                                                                        BackM,
                                                                                        X16OkP,
                                                                                        CopyM,
                                                                                        Acc,
                                                                                        true
                                                                                    );
                                                                                    false -> case (((Op =:= ubfm) orelse (Op =:= sbfm)) andalso
                                                                                        (not al_null(xa_be_a64_peep_fold_shift_alu_ex(Ins, Ins1, al_cdr(Rest))))) of
                                                                                        true -> xa_be_a64_peep_post_loop_ex(
                                                                                            al_cons(xa_be_a64_peep_fold_shift_alu_ex(Ins, Ins1, al_cdr(Rest)), al_cdr(Rest)),
                                                                                            RefM,
                                                                                            FlagM,
                                                                                            BackM,
                                                                                            X16OkP,
                                                                                            CopyM,
                                                                                            Acc,
                                                                                            true
                                                                                        );
                                                                                        false -> case (not al_null(xa_be_a64_peep_unscale_narrow(Ins, Rest))) of
                                                                                            true -> xa_be_a64_peep_post_loop_ex(
                                                                                                xa_be_a64_peep_unscale_narrow(Ins, Rest),
                                                                                                RefM,
                                                                                                FlagM,
                                                                                                BackM,
                                                                                                X16OkP,
                                                                                                CopyM,
                                                                                                Acc,
                                                                                                true
                                                                                            );
                                                                                            false -> case ((not (Op =:= movk)) andalso
                                                                                                al_truthy(xa_be_a64_peep_single_gpr_def_p(Op)) andalso
                                                                                                (not al_null(xa_be_a64_peep_try_retarget(Ins, Rest)))) of
                                                                                                true -> xa_be_a64_peep_post_loop_ex(
                                                                                                    al_cons(xa_be_a64_peep_try_retarget(Ins, Rest), al_cdr(Rest)),
                                                                                                    RefM,
                                                                                                    FlagM,
                                                                                                    BackM,
                                                                                                    X16OkP,
                                                                                                    CopyM,
                                                                                                    Acc,
                                                                                                    true
                                                                                                );
                                                                                                false -> xa_be_a64_peep_post_loop_ex(
                                                                                                    Rest,
                                                                                                    RefM,
                                                                                                    FlagM,
                                                                                                    BackM,
                                                                                                    X16OkP,
                                                                                                    xa_be_a64_peep_post_cp_step(Ins, CopyM),
                                                                                                    al_cons(Ins, Acc),
                                                                                                    Chg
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

%% Backward-compatible wrapper around `xa-be-a64-peep-post-loop-ex`.
xa_be_a64_peep_post_loop(Xs, FlagM, Acc) ->
    al_cdr(xa_be_a64_peep_post_loop_ex(Xs, nil, FlagM, #{}, nil, nil, Acc, nil)).

%% True when `xs` holds any late branch, compare, bit-test, `adds`/`subs`, `mul-add`, or shift-ALU opportunity.
xa_be_a64_peep_has_cmp0_br_p(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_car(Xs),
            Ins1 = al_car(al_cdr(Xs)),
            Op = al_car(Ins),
            Op1 = al_car(Ins1),
            (((Op =:= 'cmp-i') andalso ((Op1 =:= bcond) orelse (Op1 =:= cset))) orelse
                ((Op =:= 'tst-bm') andalso
                    (al_nth(3, Ins) =:= 0) andalso
                    ((Op1 =:= bcond) orelse (Op1 =:= cset))) orelse
                ((Op =:= 'and-bm') andalso (al_nth(4, Ins) =:= 0) andalso (Op1 =:= 'cmp-i')) orelse
                (((Op =:= 'orr-bm') orelse (Op =:= movn)) andalso
                    (al_nth(1, Ins) =:= 16) andalso
                    (Op1 =:= 'cmp-r')) orelse
                ((not al_null(xa_be_a64_peep_to_alus(Op))) andalso
                    (Op1 =:= 'cmp-i') andalso
                    (al_nth(2, Ins1) =:= 0)) orelse
                ((Op =:= b) andalso (Op1 =:= lbl) andalso (al_car(al_cdr(Ins)) =:= al_car(al_cdr(Ins1)))) orelse
                (Op =:= bcond) orelse
                (Op =:= cbz) orelse
                (Op =:= cbnz) orelse
                (Op =:= tbz) orelse
                (Op =:= tbnz))
        end) of
            true -> true;
            false -> xa_be_a64_peep_has_cmp0_br_p(al_cdr(Xs))
        end
    end.

%% True when `xs` holds a self/dead/foldable move, zero-store, retargetable op, `mul-add`, shift-ALU, or frame reload pair.
xa_be_a64_peep_has_mov_st_p(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_car(Xs),
            Ins1 = al_car(al_cdr(Xs)),
            Op = al_car(Ins),
            case (Op =:= 'mov-rr') of
                true -> true;
                false -> case ((Op =:= movz) andalso
                    (al_nth(1, Ins) =:= 16) andalso
                    (al_nth(2, Ins) =:= 0) andalso
                    (al_nth(3, Ins) =:= 0) andalso
                    ((al_car(Ins1) =:= 'str-x') orelse (al_car(Ins1) =:= 'stur-x'))) of
                    true -> true;
                    false -> case ((Op =:= 'str-x') orelse (Op =:= 'stur-x')) of
                        true -> (not al_null(xa_be_a64_peep_st_ld_rep(Ins, Ins1)));
                        false -> case (Op =:= mul) of
                            true -> ((al_car(Ins1) =:= 'add-r') orelse (al_car(Ins1) =:= 'sub-r'));
                            false -> case ((Op =:= csel) andalso (al_nth(2, Ins) =:= al_nth(3, Ins))) of
                                true -> true;
                                false -> case (((Op =:= 'orr-r') orelse (Op =:= 'and-r') orelse (Op =:= 'eor-r') orelse (Op =:= 'sub-r')) andalso
                                    (al_nth(2, Ins) =:= al_nth(3, Ins))) of
                                    true -> true;
                                    false -> case ((Op =:= ubfm) orelse (Op =:= sbfm)) of
                                        true -> (not al_null(xa_be_a64_peep_fold_shift_alu_ex(Ins, Ins1, al_cdr(al_cdr(Xs)))));
                                        false -> case (al_car(Ins1) =:= 'mov-rr') of
                                            true ->
                                                xa_be_a64_peep_single_gpr_def_p(Op);
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end) of
            true -> true;
            false -> xa_be_a64_peep_has_mov_st_p(al_cdr(Xs))
        end
    end.

%% Run bounded fixpoint (`<= rem` passes, exiting immediately when unchanged) of `xa-be-a64-peep-post-loop-ex`.
% local
xa_be_a64_peep_post_fix(Ir, Info, Rem) ->
    case (Rem =< 0) of
        true -> Ir;
        false ->
            X16Ok = case (Info =:= nil orelse Info =:= []) of
                true -> nil;
                false -> (not al_truthy(xa_be_a64_peep_x16_ue_p(Ir, nil)))
            end,
            R = xa_be_a64_peep_post_loop_ex(
                Ir,
                case al_truthy(Info) of
                    true -> al_nth(0, Info);
                    false -> nil
                end,
                case al_truthy(Info) of
                    true -> al_nth(1, Info);
                    false -> nil
                end,
                case al_truthy(Info) of
                    true -> al_nth(3, Info);
                    false -> #{}
                end,
                X16Ok,
                nil,
                nil,
                nil
            ),
            case (not al_truthy(al_car(R))) of
                true -> Ir;
                false ->
                    Ir2 = al_cdr(R),
                    Info2 = case ((Rem > 1) andalso al_truthy(xa_be_a64_peep_has_cmp0_br_p(Ir2))) of
                        true -> xa_be_a64_peep_label_info_ex(Ir2, #{}, #{}, #{}, #{}, #{});
                        false -> nil
                    end,
                    xa_be_a64_peep_post_fix(Ir2, Info2, al_wrap((Rem - 1)))
            end
    end.

%% Post-RA AArch64 peephole on a finished function IR list, run before LDP/STP pairing so new adjacencies pair:
%% deduplicates identical cold `(brk ...)` stubs, runs exact-liveness `cset`/`and-bit` + narrow-load `lsl #3` unscaling,
%% then runs a bounded fixpoint (`<= 4` passes) of late peepholes (copy-prop, retargets, reload forwarding, branch
%% inversion, `cbz`/`tbz`, `ccmp-i`, `adds`/`subs`, range/swidth/select/mul/shift).
xa_be_a64_peep_post(Ir) ->
    Ir0 = xa_be_a64_peep_dedup_traps(Ir),
    LiveP = xa_be_a64_peep_has_post_live_p(Ir0),
    BrP = case LiveP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_a64_peep_has_cmp0_br_p(Ir0)
    end,
    case ((not al_truthy(BrP)) andalso (not al_truthy(xa_be_a64_peep_has_mov_st_p(Ir0)))) of
        true -> Ir0;
        false ->
            Info0 = case al_truthy(BrP) of
                true -> xa_be_a64_peep_label_info_ex(Ir0, #{}, #{}, #{}, #{}, #{});
                false -> nil
            end,
            Ir1 = case al_truthy(LiveP) of
                true -> xa_be_a64_peep_post_live_ex(Ir0, al_nth(0, Info0), al_nth(1, Info0));
                false -> Ir0
            end,
            Info1 = case (Ir1 =:= Ir0) of
                true -> Info0;
                false -> xa_be_a64_peep_label_info_ex(Ir1, #{}, #{}, #{}, #{}, #{})
            end,
            xa_be_a64_peep_post_fix(Ir1, Info1, 4)
    end.

%% True when any integer operand in `args` equals `29` (x29) or `30` (x30), conservatively guarding leaf frame elision.
% local
xa_be_a64_peep_args_has_fp_lr_p(Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case ((al_car(Args) =:= 29) orelse (al_car(Args) =:= 30)) of
            true -> true;
            false -> xa_be_a64_peep_args_has_fp_lr_p(al_cdr(Args))
        end
    end.

%% True when `ins` reads or writes `x29`, `x30`, or `sp` (register `31` in SP-bearing operand positions), or is a call/indirect jump.
% local
xa_be_a64_peep_leaf_unsafe_p(Ins) ->
    Op = al_car(Ins),
    case al_truthy(case Op of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= ret; AlCase_1 =:= brk; AlCase_1 =:= nop; AlCase_1 =:= 'dmb-ish' -> true;
        _ -> nil
    end) of
        true -> nil;
        false -> case al_truthy(case Op of
            AlCase_2 when AlCase_2 =:= bl; AlCase_2 =:= blr; AlCase_2 =:= svc; AlCase_2 =:= br -> true;
            _ -> nil
        end) of
            true -> true;
            false -> case al_truthy(xa_be_a64_chk_neg_fp_p(Ins)) of
                true -> true;
                false -> case al_truthy(case Op of
                    AlCase_3 when AlCase_3 =:= 'sub-i'; AlCase_3 =:= 'add-i'; AlCase_3 =:= 'sub-i12'; AlCase_3 =:= 'add-i12' -> ((al_nth(1, Ins) =:= 31) orelse (al_nth(2, Ins) =:= 31));
                    AlCase_4 when AlCase_4 =:= 'ldr-x'; AlCase_4 =:= 'ldur-x'; AlCase_4 =:= 'str-x'; AlCase_4 =:= 'stur-x'; AlCase_4 =:= 'ldr-w'; AlCase_4 =:= 'ldur-w'; AlCase_4 =:= 'str-w'; AlCase_4 =:= 'stur-w'; AlCase_4 =:= 'ldr-h'; AlCase_4 =:= 'ldur-h'; AlCase_4 =:= 'str-h'; AlCase_4 =:= 'stur-h'; AlCase_4 =:= 'ldr-b'; AlCase_4 =:= 'ldur-b'; AlCase_4 =:= 'str-b'; AlCase_4 =:= 'stur-b'; AlCase_4 =:= 'ldr-d'; AlCase_4 =:= 'ldur-d'; AlCase_4 =:= 'str-d'; AlCase_4 =:= 'stur-d'; AlCase_4 =:= 'ldr-s'; AlCase_4 =:= 'ldur-s'; AlCase_4 =:= 'str-s'; AlCase_4 =:= 'stur-s'; AlCase_4 =:= 'ldr-q'; AlCase_4 =:= 'ldur-q'; AlCase_4 =:= 'str-q'; AlCase_4 =:= 'stur-q' -> (al_nth(2, Ins) =:= 31);
                    AlCase_5 when AlCase_5 =:= 'stp-off'; AlCase_5 =:= 'ldp-off'; AlCase_5 =:= 'stp-pre'; AlCase_5 =:= 'ldp-post'; AlCase_5 =:= 'stp-d-off'; AlCase_5 =:= 'ldp-d-off'; AlCase_5 =:= 'stp-q-off'; AlCase_5 =:= 'ldp-q-off' -> (al_nth(3, Ins) =:= 31);
                    'mov-rr' -> ((al_nth(1, Ins) =:= 31) orelse (al_nth(2, Ins) =:= 31));
                    _ -> nil
                end) of
                    true -> true;
                    false -> case Op of
                        AlCase_6 when AlCase_6 =:= movz; AlCase_6 =:= movn; AlCase_6 =:= movk; AlCase_6 =:= 'add-i'; AlCase_6 =:= 'sub-i'; AlCase_6 =:= 'add-i12'; AlCase_6 =:= 'sub-i12'; AlCase_6 =:= 'adds-i'; AlCase_6 =:= 'subs-i'; AlCase_6 =:= 'adds-i12'; AlCase_6 =:= 'subs-i12'; AlCase_6 =:= 'cmp-i'; AlCase_6 =:= 'cmn-i'; AlCase_6 =:= 'cmp-i12'; AlCase_6 =:= 'cmn-i12'; AlCase_6 =:= ubfm; AlCase_6 =:= sbfm; AlCase_6 =:= 'and-bm'; AlCase_6 =:= 'and-bm0'; AlCase_6 =:= 'orr-bm'; AlCase_6 =:= 'orr-bm0'; AlCase_6 =:= 'eor-bm'; AlCase_6 =:= 'eor-bm0'; AlCase_6 =:= 'tst-bm'; AlCase_6 =:= 'tst-bm0'; AlCase_6 =:= 'ror-i32'; AlCase_6 =:= 'ror-i64'; AlCase_6 =:= 'add-r-lsl'; AlCase_6 =:= 'add-r-lsr'; AlCase_6 =:= 'add-r-asr'; AlCase_6 =:= 'sub-r-lsl'; AlCase_6 =:= 'sub-r-lsr'; AlCase_6 =:= 'sub-r-asr'; AlCase_6 =:= 'and-r-lsl'; AlCase_6 =:= 'and-r-lsr'; AlCase_6 =:= 'and-r-asr'; AlCase_6 =:= 'orr-r-lsl'; AlCase_6 =:= 'orr-r-lsr'; AlCase_6 =:= 'orr-r-asr'; AlCase_6 =:= 'eor-r-lsl'; AlCase_6 =:= 'eor-r-lsr'; AlCase_6 =:= 'eor-r-asr'; AlCase_6 =:= 'cmp-r-lsl'; AlCase_6 =:= 'cmp-r-lsr'; AlCase_6 =:= 'cmp-r-asr'; AlCase_6 =:= 'tst-r-lsl'; AlCase_6 =:= 'tst-r-lsr'; AlCase_6 =:= 'tst-r-asr'; AlCase_6 =:= tbz; AlCase_6 =:= tbnz; AlCase_6 =:= 'ldr-x'; AlCase_6 =:= 'ldur-x'; AlCase_6 =:= 'str-x'; AlCase_6 =:= 'stur-x'; AlCase_6 =:= 'ldr-w'; AlCase_6 =:= 'ldur-w'; AlCase_6 =:= 'str-w'; AlCase_6 =:= 'stur-w'; AlCase_6 =:= 'ldr-h'; AlCase_6 =:= 'ldur-h'; AlCase_6 =:= 'str-h'; AlCase_6 =:= 'stur-h'; AlCase_6 =:= 'ldr-b'; AlCase_6 =:= 'ldur-b'; AlCase_6 =:= 'str-b'; AlCase_6 =:= 'stur-b'; AlCase_6 =:= 'ldrsw-x'; AlCase_6 =:= 'ldursw-x'; AlCase_6 =:= 'ldrsh-x'; AlCase_6 =:= 'ldursh-x'; AlCase_6 =:= 'ldrsb-x'; AlCase_6 =:= 'ldursb-x'; AlCase_6 =:= 'ldr-rx'; AlCase_6 =:= 'ldr-rw'; AlCase_6 =:= 'ldrsw-rx'; AlCase_6 =:= 'ldr-rh'; AlCase_6 =:= 'ldrsh-rx'; AlCase_6 =:= 'ldr-rb'; AlCase_6 =:= 'ldrsb-rx'; AlCase_6 =:= 'str-rx'; AlCase_6 =:= 'str-rw'; AlCase_6 =:= 'str-rh'; AlCase_6 =:= 'str-rb'; AlCase_6 =:= 'ldr-rd'; AlCase_6 =:= 'ldr-rs'; AlCase_6 =:= 'ldr-rq'; AlCase_6 =:= 'str-rd'; AlCase_6 =:= 'str-rs'; AlCase_6 =:= 'str-rq' -> R1 = al_nth(1, Ins),
                        R2 = case al_pairp(al_cdr(al_cdr(Ins))) of
                            true -> al_nth(2, Ins);
                            false -> nil
                        end,
                        R3 = case al_pairp(al_cdr(al_cdr(al_cdr(Ins)))) of
                            true -> al_nth(3, Ins);
                            false -> nil
                        end,
                        case ((not al_truthy(case Op of
                                AlCase_7 when AlCase_7 =:= 'ldr-rd'; AlCase_7 =:= 'ldr-rs'; AlCase_7 =:= 'ldr-rq'; AlCase_7 =:= 'str-rd'; AlCase_7 =:= 'str-rs'; AlCase_7 =:= 'str-rq' -> true;
                                _ -> nil
                            end)) andalso
                            ((R1 =:= 29) orelse (R1 =:= 30))) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case ((not al_truthy(case Op of
                                        AlCase_8 when AlCase_8 =:= movz; AlCase_8 =:= movn; AlCase_8 =:= movk; AlCase_8 =:= tbz; AlCase_8 =:= tbnz; AlCase_8 =:= 'cmp-i'; AlCase_8 =:= 'cmn-i'; AlCase_8 =:= 'cmp-i12'; AlCase_8 =:= 'cmn-i12' -> true;
                                        _ -> nil
                                    end)) andalso
                                    ((R2 =:= 29) orelse (R2 =:= 30))) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case al_truthy(case Op of
                                            AlCase_9 when AlCase_9 =:= 'add-r-lsl'; AlCase_9 =:= 'add-r-lsr'; AlCase_9 =:= 'add-r-asr'; AlCase_9 =:= 'sub-r-lsl'; AlCase_9 =:= 'sub-r-lsr'; AlCase_9 =:= 'sub-r-asr'; AlCase_9 =:= 'and-r-lsl'; AlCase_9 =:= 'and-r-lsr'; AlCase_9 =:= 'and-r-asr'; AlCase_9 =:= 'orr-r-lsl'; AlCase_9 =:= 'orr-r-lsr'; AlCase_9 =:= 'orr-r-asr'; AlCase_9 =:= 'eor-r-lsl'; AlCase_9 =:= 'eor-r-lsr'; AlCase_9 =:= 'eor-r-asr'; AlCase_9 =:= 'ldr-rx'; AlCase_9 =:= 'ldr-rw'; AlCase_9 =:= 'ldrsw-rx'; AlCase_9 =:= 'ldr-rh'; AlCase_9 =:= 'ldrsh-rx'; AlCase_9 =:= 'ldr-rb'; AlCase_9 =:= 'ldrsb-rx'; AlCase_9 =:= 'str-rx'; AlCase_9 =:= 'str-rw'; AlCase_9 =:= 'str-rh'; AlCase_9 =:= 'str-rb'; AlCase_9 =:= 'ldr-rd'; AlCase_9 =:= 'ldr-rs'; AlCase_9 =:= 'ldr-rq'; AlCase_9 =:= 'str-rd'; AlCase_9 =:= 'str-rs'; AlCase_9 =:= 'str-rq' -> true;
                                            _ -> nil
                                        end) of
                                            true ->
                                                ((R3 =:= 29) orelse (R3 =:= 30));
                                            false -> nil
                                        end
                                end
                        end;
                        AlCase_10 when AlCase_10 =:= 'fmov-di'; AlCase_10 =:= 'v-movi0'; AlCase_10 =:= 'fadd-d'; AlCase_10 =:= 'fsub-d'; AlCase_10 =:= 'fmul-d'; AlCase_10 =:= 'fdiv-d'; AlCase_10 =:= 'fsqrt-d'; AlCase_10 =:= 'frintm-d'; AlCase_10 =:= 'frintp-d'; AlCase_10 =:= 'frintz-d'; AlCase_10 =:= 'fmadd-d'; AlCase_10 =:= 'fmsub-d'; AlCase_10 =:= 'fcmp-d'; AlCase_10 =:= 'fcsel-d'; AlCase_10 =:= 'fmov-dd'; AlCase_10 =:= 'fadd-s'; AlCase_10 =:= 'fsub-s'; AlCase_10 =:= 'fmul-s'; AlCase_10 =:= 'fdiv-s'; AlCase_10 =:= 'fsqrt-s'; AlCase_10 =:= 'fmadd-s'; AlCase_10 =:= 'fmsub-s'; AlCase_10 =:= 'fcmp-s'; AlCase_10 =:= 'fmov-ss'; AlCase_10 =:= 'fcvt-ds'; AlCase_10 =:= 'fcvt-sd'; AlCase_10 =:= 'fcvt-sh'; AlCase_10 =:= 'fcvt-hs' -> nil;
                        AlCase_11 when AlCase_11 =:= 'ldr-d'; AlCase_11 =:= 'ldur-d'; AlCase_11 =:= 'str-d'; AlCase_11 =:= 'stur-d'; AlCase_11 =:= 'ldr-s'; AlCase_11 =:= 'ldur-s'; AlCase_11 =:= 'str-s'; AlCase_11 =:= 'stur-s'; AlCase_11 =:= 'ldr-q'; AlCase_11 =:= 'ldur-q'; AlCase_11 =:= 'str-q'; AlCase_11 =:= 'stur-q' -> ((al_nth(2, Ins) =:= 29) orelse (al_nth(2, Ins) =:= 30));
                        AlCase_12 when AlCase_12 =:= 'fmov-dx'; AlCase_12 =:= 'fmov-sx'; AlCase_12 =:= 'scvtf-dx' -> ((al_nth(2, Ins) =:= 29) orelse (al_nth(2, Ins) =:= 30));
                        AlCase_13 when AlCase_13 =:= 'fmov-xd'; AlCase_13 =:= 'fmov-xs'; AlCase_13 =:= 'fcvtzs-xd' -> ((al_nth(1, Ins) =:= 29) orelse (al_nth(1, Ins) =:= 30));
                        _ -> xa_be_a64_peep_args_has_fp_lr_p(al_cdr(Ins))
                    end
                end
            end
        end
    end.

%% Scan `xs` for pure zero-call leaf frame elision: exactly one `stp x29,x30; mov x29,sp` prologue (with optional
%% empty 16B `sub sp,#16; stur xzr,[x29,#-8]`), matching `ldp x29,x30` epilogue(s), and zero calls or fp/lr/sp uses.
% local
xa_be_a64_pure_leaf_scan(Xs, ProCnt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> (ProCnt =:= 1);
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            case ((Ins =:= ['stp-pre', 29, 30, 31, -2]) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                (al_car(R1) =:= ['mov-rr', 29, 31])) of
                true -> case (ProCnt =:= 0) of
                    true ->
                        R2 = al_cdr(R1),
                        case ((is_list(R2) andalso R2 =/= []) andalso
                            (al_car(R2) =:= ['sub-i', 31, 31, 16]) andalso
                            al_pairp(al_cdr(R2)) andalso
                            (al_car(al_cdr(R2)) =:= ['stur-x', 31, 29, -8])) of
                            true -> xa_be_a64_pure_leaf_scan(al_cdr(al_cdr(R2)), 1);
                            false -> xa_be_a64_pure_leaf_scan(R2, 1)
                        end;
                    false -> nil
                end;
                false -> case ((Ins =:= ['mov-rr', 31, 29]) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    (al_car(R1) =:= ['ldp-post', 29, 30, 31, 2])) of
                    true -> case (ProCnt =:= 1) of
                        true -> xa_be_a64_pure_leaf_scan(al_cdr(R1), ProCnt);
                        false -> nil
                    end;
                    false -> case (Ins =:= ['ldp-post', 29, 30, 31, 2]) of
                        true -> case (ProCnt =:= 1) of
                            true -> xa_be_a64_pure_leaf_scan(R1, ProCnt);
                            false -> nil
                        end;
                        false -> case al_truthy(xa_be_a64_peep_leaf_unsafe_p(Ins)) of
                            true -> nil;
                            false -> xa_be_a64_pure_leaf_scan(R1, ProCnt)
                        end
                    end
                end
            end
    end.

%% Strip the validated pure zero-call leaf frame (`stp-pre`/`mov-rr 29 31`/optional empty 16B slot and `ldp-post`).
% local
xa_be_a64_pure_leaf_strip(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            case ((Ins =:= ['stp-pre', 29, 30, 31, -2]) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                (al_car(R1) =:= ['mov-rr', 29, 31])) of
                true -> R2 = al_cdr(R1),
                case ((is_list(R2) andalso R2 =/= []) andalso
                    (al_car(R2) =:= ['sub-i', 31, 31, 16]) andalso
                    al_pairp(al_cdr(R2)) andalso
                    (al_car(al_cdr(R2)) =:= ['stur-x', 31, 29, -8])) of
                    true -> xa_be_a64_pure_leaf_strip(al_cdr(al_cdr(R2)), Acc);
                    false -> xa_be_a64_pure_leaf_strip(R2, Acc)
                end;
                false -> case ((Ins =:= ['mov-rr', 31, 29]) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    (al_car(R1) =:= ['ldp-post', 29, 30, 31, 2])) of
                    true -> xa_be_a64_pure_leaf_strip(al_cdr(R1), Acc);
                    false -> case (Ins =:= ['ldp-post', 29, 30, 31, 2]) of
                        true -> xa_be_a64_pure_leaf_strip(R1, Acc);
                        false -> xa_be_a64_pure_leaf_strip(R1, al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% Fold `(add-i d s 1)` / `(neg-r d s)` / `(mvn-r d s)` + `(csel dst a b cc)` into one `csinc`/`csneg`/`csinv`
%% (caller verifies `d == dst` or `d` is dead after `csel`). Returns the fused instruction or nil.
xa_be_a64_peep_fold_csel_op(Ins, Ins1) ->
    Op = al_car(Ins),
    case (not ((al_car(Ins1) =:= csel) andalso (xa_be_a64_cc_code(al_nth(4, Ins1)) < 14))) of
        true -> nil;
        false ->
            Cop = case ((Op =:= 'add-i') andalso (al_nth(3, Ins) =:= 1)) of
                true -> csinc;
                false -> case (Op =:= 'neg-r') of
                    true -> csneg;
                    false -> case (Op =:= 'mvn-r') of
                        true -> csinv;
                        false -> nil
                    end
                end
            end,
            case ((Cop =:= nil orelse Cop =:= []) orelse
                (not (al_nth(1, Ins) < 31)) orelse
                (not (al_nth(2, Ins) < 31))) of
                true -> nil;
                false ->
                    D = al_nth(1, Ins),
                    S = al_nth(2, Ins),
                    Dst = al_nth(1, Ins1),
                    A = al_nth(2, Ins1),
                    B = al_nth(3, Ins1),
                    Cc = al_nth(4, Ins1),
                    case ((A =:= D) andalso (not (B =:= D)) andalso (B < 31)) of
                        true -> [Cop, Dst, B, S, xa_be_a64_invert_cc(Cc)];
                        false -> case ((B =:= D) andalso (not (A =:= D)) andalso (A < 31)) of
                            true -> [Cop, Dst, A, S, Cc];
                            false -> nil
                        end
                    end
            end
    end.

%% Elide unused `x29`/`x30` prologue/epilogue in pure zero-call `no-tc`+`noguard`+non-counted+non-fp-get leaves;
%% returns `ir` unchanged whenever any call, trap, or `x29`/`x30`/`sp` use exists (preserving all user backtraces).
xa_be_a64_elide_pure_leaf_frame(Ir, NoTcP, NoguardP, CountedP, HasFp) ->
    case (al_truthy(NoTcP) andalso
        al_truthy(NoguardP) andalso
        (not al_truthy(CountedP)) andalso
        (not al_truthy(HasFp)) andalso
        (not al_truthy(xa_be_a64_tier2_in_p(Ir))) andalso
        al_truthy(xa_be_a64_pure_leaf_scan(Ir, 0))) of
        true -> xa_be_a64_pure_leaf_strip(Ir, nil);
        false -> Ir
    end.

%% AIR-L fixture for the NHR analysis: a leaf, a self-recursive fn, a caller of the leaf, an `hp` reader and its caller.
xa_be_a64_nhr_st_src() ->
    "(air-module nhr_st (attrs privileged)\n    (func leaf ((a i64)) -> (i64) (attrs (effects) (caps))\n      (block entry ((a i64)) (= (r i64) (l.add a (i 1))) (ret r)))\n    (func rec ((a i64)) -> (i64) (attrs (effects trap) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym rec) a)) (ret r)))\n    (func mid ((a i64)) -> (i64) (attrs (effects trap) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym leaf) a)) (ret r)))\n    (func hpr ((a i64)) -> (i64) (attrs (effects hp) (caps) noguard)\n      (block entry ((a i64)) (= (h i64) (l.hp.get)) (ret h)))\n    (func up ((a i64)) -> (i64) (attrs (effects trap hp) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym hpr) a)) (ret r))))".

%% NHR analysis checks: transitive membership, pruning through an `hp` reader, and the local self-recursion check.
xa_be_a64_nhr_selftest() ->
    Pr = xa_air_parse_str(xa_be_a64_nhr_st_src()),
    Funcs = case al_truthy(al_car(Pr)) of
        true -> xa_air_mod_funcs(al_cdr(Pr));
        false -> nil
    end,
    M = xa_be_a64_compute_nhr_fns(Funcs),
    ByName = xa_be_a64_nhr_st_find(Funcs, "rec"),
    MidFn = xa_be_a64_nhr_st_find(Funcs, "mid"),
    case (not (M =:= nil orelse M =:= [])) of
        true ->
            case maps:is_key("leaf", M) of
                true ->
                    case maps:is_key("rec", M) of
                        true ->
                            case maps:is_key("mid", M) of
                                true ->
                                    case (not maps:is_key("hpr", M)) of
                                        true ->
                                            case (not maps:is_key("up", M)) of
                                                true ->
                                                    case al_truthy(xa_be_a64_fn_local_nhr_p(ByName)) of
                                                        true ->
                                                            case (not al_truthy(xa_be_a64_fn_local_nhr_p(MidFn))) of
                                                                true ->
                                                                    case al_truthy(xa_be_a64_rt_nhr_p("rt_b_len")) of
                                                                        true ->
                                                                            ((not al_truthy(xa_be_a64_rt_nhr_p("rt_arena_enter"))) andalso
                                                                                (not al_truthy(xa_be_a64_rt_nhr_p("rt_w1d_in_nursery"))) andalso
                                                                                (not al_truthy(xa_be_a64_rt_nhr_p("rt_alloc"))));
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

%% Find the AIR function named `nm` in `funcs` (nil when absent).
xa_be_a64_nhr_st_find(Funcs, Nm) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> nil;
        false -> case (al_str(xa_air_fn_name(al_car(Funcs))) =:= Nm) of
            true -> al_car(Funcs);
            false -> xa_be_a64_nhr_st_find(al_cdr(Funcs), Nm)
        end
    end.

%% f64 constant checks: VFP imm8 encodability (incl. the 2^-3..31 range edges) and the exact `fmov-di` encoding.
xa_be_a64_fconst_selftest() ->
    ((xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(1.0)) =:= 112) andalso
        (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(3.0)) =:= 8) andalso
        (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64(-2.5))) =:= 132) andalso
        (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64(0.125))) =:= 64) andalso
        (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(31.0)) =:= 63) andalso
        (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(32.0)) =:= -1) andalso
        (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64(0.0625))) =:= -1) andalso
        (xa_be_a64_fmov_imm8(0) =:= -1) andalso
        (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64(0.1))) =:= -1) andalso
        (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64("inf"))) =:= -1) andalso
        (xa_be_a64_fmov_imm8(xa_be_a64_u64_to_i64(9223372036854775808)) =:= -1) andalso
        (xa_be_a64_inst_word(['fmov-di', 1, 112], 0, nil) =:= 510529537) andalso
        (xa_be_a64_inst_word(['fmov-di', 31, 132], 0, nil) =:= 510693407)).

%% Post-RA peephole checks: self/dead moves, frame reload forwarding (and non-frame refusal), cbz/cbnz fusion only with
%% dead flags on both paths, and `cset` sinking that stops at labels and `r` writers.
xa_be_a64_post_peep_selftest() ->
    ((xa_be_a64_peep_post([['mov-rr', 3, 3], [ret]]) =:= [[ret]]) andalso
        (xa_be_a64_peep_post([['mov-rr', 4, 5], [movz, 4, 1, 0], [ret]]) =:= [[movz, 4, 1, 0], [ret]]) andalso
        (xa_be_a64_peep_post([['mov-rr', 4, 5], ['add-i', 4, 4, 1], [ret]]) =:= [['add-i', 4, 5, 1], [ret]]) andalso
        (xa_be_a64_peep_post([['mov-rr', 4, 5], ['add-i', 6, 4, 1], [ret]]) =:= [['mov-rr', 4, 5], ['add-i', 6, 4, 1], [ret]]) andalso
        (xa_be_a64_peep_post([['stur-x', 5, 29, -24], ['ldur-x', 5, 29, -24], [ret]]) =:= [['stur-x', 5, 29, -24], [ret]]) andalso
        (xa_be_a64_peep_post([['str-x', 5, 31, 16], ['ldr-x', 6, 31, 16], [ret]]) =:= [['str-x', 5, 31, 16], ['mov-rr', 6, 5], [ret]]) andalso
        (xa_be_a64_peep_post([['stur-x', 5, 0, 8], ['ldur-x', 6, 0, 8], [ret]]) =:= [['stur-x', 5, 0, 8], ['ldur-x', 6, 0, 8], [ret]]) andalso
        (xa_be_a64_peep_post([['stur-x', 5, 29, -8], ['ldur-x', 6, 29, -16], [ret]]) =:= [['stur-x', 5, 29, -8], ['ldur-x', 6, 29, -16], [ret]]) andalso
        (xa_be_a64_peep_post([['cmp-i', 3, 0], [bcond, "eq", 7], [movz, 0, 1, 0], [ret], [lbl, 7], [movz, 0, 2, 0], [ret]]) =:= [[cbz, 3, 7], [movz, 0, 1, 0], [ret], [lbl, 7], [movz, 0, 2, 0], [ret]]) andalso
        (xa_be_a64_peep_post([['cmp-i', 3, 0], [bcond, "ne", 7], [ret], [lbl, 7], [movz, 0, 2, 0], [ret]]) =:= [[cbnz, 3, 7], [ret], [lbl, 7], [movz, 0, 2, 0], [ret]]) andalso
        (xa_be_a64_peep_post([['cmp-i', 3, 0], [bcond, "eq", 7], [ret], [lbl, 7], [cset, 0, "eq"], [ret]]) =:= [['cmp-i', 3, 0], [bcond, "eq", 7], [ret], [lbl, 7], [cset, 0, "eq"], [ret]]) andalso
        (xa_be_a64_peep_post([['cmp-i', 3, 0], [bcond, "ne", 7], [cset, 0, "eq"], [ret], [lbl, 7], [ret]]) =:= [['cmp-i', 3, 0], [bcond, "ne", 7], [cset, 0, "eq"], [ret], [lbl, 7], [ret]]) andalso
        (xa_be_a64_peep_post([['cmp-i', 3, 0], [bcond, "lt", 7], [ret], [lbl, 7], [ret]]) =:= [[tbnz, 3, 63, 7], [ret], [lbl, 7], [ret]]) andalso
        (xa_be_a64_peep_post([['cmp-i', 3, 0], [bcond, "gt", 7], [ret], [lbl, 7], [ret]]) =:= [['cmp-i', 3, 0], [bcond, "gt", 7], [ret], [lbl, 7], [ret]]) andalso
        (xa_be_a64_peep_post([['sub-i', 1, 2, 8], ['cmp-i', 1, 0], [cset, 0, "eq"], [ret]]) =:= [['subs-i', 1, 2, 8], [cset, 0, "eq"], [ret]]) andalso
        (xa_be_a64_peep_post([['sub-i', 1, 2, 8], ['cmp-i', 1, 0], [cset, 0, "lt"], [ret]]) =:= [['sub-i', 1, 2, 8], [ubfm, 0, 1, 63, 63], [ret]]) andalso
        (xa_be_a64_peep_post([['sub-i', 1, 2, 8], ['cmp-i', 1, 0], [csel, 0, 1, 2, "gt"], [ret]]) =:= [['sub-i', 1, 2, 8], ['cmp-i', 1, 0], [csel, 0, 1, 2, "gt"], [ret]]) andalso
        (xa_be_a64_peep_pre(
            [
                ['fcmp-d', 0, 1],
                [cset, 0, "mi"],
                ['adr-ldr-x', 1, "rt_val_t"],
                [movz, 2, 7, 0],
                ['cmp-i', 0, 0],
                [csel, 0, 1, 2, "ne"]
            ]
        ) =:= [
            ['fcmp-d', 0, 1],
            ['adr-ldr-x', 1, "rt_val_t"],
            [movz, 2, 7, 0],
            [cset, 0, "mi"],
            ['cmp-i', 0, 0],
            [csel, 0, 1, 2, "ne"]
        ]) andalso
        (xa_be_a64_peep_pre([[cset, 0, "mi"], [lbl, 9], [movz, 2, 7, 0], ['cmp-i', 0, 0]]) =:= [[cset, 0, "mi"], [lbl, 9], [movz, 2, 7, 0], ['cmp-i', 0, 0]]) andalso
        (xa_be_a64_peep_pre([[cset, 0, "mi"], [movz, 0, 7, 0], ['cmp-i', 0, 0]]) =:= [[cset, 0, "mi"], [movz, 0, 7, 0], ['cmp-i', 0, 0]]) andalso
        (xa_be_a64_peep_pre([[cset, 0, "eq"], ['add-i', 2, 1, 1], ['cmp-i', 0, 0], [csel, 0, 2, 1, "ne"]]) =:= [['add-i', 2, 1, 1], [cset, 0, "eq"], ['cmp-i', 0, 0], [csel, 0, 2, 1, "ne"]]) andalso
        (xa_be_a64_peep_pre([[cset, 0, "eq"], ['neg-r', 2, 1], ['cmp-i', 0, 0], [csel, 0, 2, 1, "ne"]]) =:= [['neg-r', 2, 1], [cset, 0, "eq"], ['cmp-i', 0, 0], [csel, 0, 2, 1, "ne"]]) andalso
        (xa_be_a64_elide_pure_leaf_frame(
            [
                [lbl, "f"],
                ['stp-pre', 29, 30, 31, -2],
                ['mov-rr', 29, 31],
                ['sub-i', 31, 31, 16],
                ['stur-x', 31, 29, -8],
                ['add-i', 0, 0, 1],
                ['mov-rr', 31, 29],
                ['ldp-post', 29, 30, 31, 2],
                [ret]
            ],
            true,
            true,
            nil,
            nil
        ) =:= [[lbl, "f"], ['add-i', 0, 0, 1], [ret]]) andalso
        (xa_be_a64_elide_pure_leaf_frame(
            [
                [lbl, "f"],
                ['stp-pre', 29, 30, 31, -2],
                ['mov-rr', 29, 31],
                [bl, "g"],
                ['ldp-post', 29, 30, 31, 2],
                [ret]
            ],
            true,
            true,
            nil,
            nil
        ) =:= [
            [lbl, "f"],
            ['stp-pre', 29, 30, 31, -2],
            ['mov-rr', 29, 31],
            [bl, "g"],
            ['ldp-post', 29, 30, 31, 2],
            [ret]
        ]) andalso
        (xa_be_a64_elide_pure_leaf_frame(
            [
                [lbl, "f"],
                ['stp-pre', 29, 30, 31, -2],
                ['mov-rr', 29, 31],
                ['add-i', 0, 0, 1],
                ['ldp-post', 29, 30, 31, 2],
                [ret]
            ],
            nil,
            true,
            nil,
            nil
        ) =:= [
            [lbl, "f"],
            ['stp-pre', 29, 30, 31, -2],
            ['mov-rr', 29, 31],
            ['add-i', 0, 0, 1],
            ['ldp-post', 29, 30, 31, 2],
            [ret]
        ]) andalso
        (xa_be_a64_peep_pair_ldst([['ldur-x', 1, 29, -16], ['ldur-x', 2, 29, -8], [ret]], nil) =:= [['ldp-off', 1, 2, 29, -2], [ret]]) andalso
        (xa_be_a64_peep_pair_ldst([['str-d', 0, 31, 16], ['str-d', 1, 31, 24], [ret]], nil) =:= [['stp-d-off', 0, 1, 31, 2], [ret]]) andalso
        (xa_be_a64_peep_pair_ldst([['ldr-x', 0, 0, 0], ['ldr-x', 1, 0, 8], [ret]], nil) =:= [['ldr-x', 0, 0, 0], ['ldr-x', 1, 0, 8], [ret]]) andalso
        (xa_be_a64_peep_pair_ldst([['ldr-x', 1, 0, 0], ['ldr-x', 1, 0, 8], [ret]], nil) =:= [['ldr-x', 1, 0, 0], ['ldr-x', 1, 0, 8], [ret]]) andalso
        (xa_be_a64_peep_pair_ldst([['ldr-x', 1, 0, 512], ['ldr-x', 2, 0, 520], [ret]], nil) =:= [['ldr-x', 1, 0, 512], ['ldr-x', 2, 0, 520], [ret]])).

%% Parse one S-expression IR list on demand so selftest fixtures add zero static-quote cells to compiler startup.
% local
xa_be_a64_parse_ir(S) ->
    al_car(xa_std_parse_lisp(S)).

%% Scalar codegen peephole checks: signed-width sbfm range fusion, ccmp-i short-circuit fusion (with live-NZCV refusal),
%% cold trap deduplication, framed epilogue merging, dead prologue nil-init folding, narrow-load unscaling, copy-prop,
%% orr-r tag-0 propagation, and user-fn-only `adr-ldr-x` CSE + `rt_*` startup safety.
xa_be_a64_scalar_peep_selftest() ->
    case (xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_sw\") (orr-bm 16 31 33 32) (cmp-r 0 16) (bcond \"lt\" 9) (orr-bm 16 31 0 30) (cmp-r 0 16) (bcond \"gt\" 9) (ret) (lbl 9) (brk 0))")) =:= xa_be_a64_parse_ir("((lbl \"xfn_sw\") (sbfm 16 0 0 31) (cmp-r 0 16) (bcond \"ne\" 9) (ret) (lbl 9) (brk 0))")) of
        true ->
            case (xa_be_a64_peep_post(xa_be_a64_parse_ir("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (movz 0 0 0) (ret) (lbl 7) (movz 0 1 0) (ret))")) =:= xa_be_a64_parse_ir("((cmp-i 0 32) (ccmp-i 0 9 4 \"ne\") (bcond \"eq\" 7) (movz 0 0 0) (ret) (lbl 7) (movz 0 1 0) (ret))")) of
                true ->
                    case (xa_be_a64_peep_post(xa_be_a64_parse_ir("((tst-bm 0 0 2) (bcond \"ne\" 7) (cbz 1 7) (movz 0 1 0) (ret) (lbl 7) (movz 0 0 0) (ret))")) =:= xa_be_a64_parse_ir("((tst-bm 0 0 2) (ccmp-i 1 0 4 \"eq\") (bcond \"eq\" 7) (movz 0 1 0) (ret) (lbl 7) (movz 0 0 0) (ret))")) of
                        true ->
                            case (xa_be_a64_peep_post(xa_be_a64_parse_ir("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (cset 0 \"eq\") (ret) (lbl 7) (ret))")) =:= xa_be_a64_parse_ir("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (cset 0 \"eq\") (ret) (lbl 7) (ret))")) of
                                true ->
                                    case (xa_be_a64_peep_post(xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 11) (bl \"rt_prim_oob\") (brk 0))")) =:= xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 10) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0))")) of
                                        true ->
                                            case (xa_be_a64_peep_pair_ldst(
                                                xa_be_a64_parse_ir("((lbl \"xfn_ep\") (stp-off 16 22 29 -6) (mov-rr 19 0) (stur-x 1 29 -48) (cbz 0 20) (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret) (lbl 20) (movz 0 7 0) (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret))"),
                                                nil
                                            ) =:= xa_be_a64_parse_ir("((lbl \"xfn_ep\") (stp-off 1 22 29 -6) (mov-rr 19 0) (cbz 0 20) (lbl \".Ltm_xfn_ep_0\") (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret) (lbl 20) (movz 0 7 0) (b \".Ltm_xfn_ep_0\"))")) of
                                                true ->
                                                    case (xa_be_a64_peep_post(xa_be_a64_parse_ir("((ldursw-x 8 0 131) (ubfm 8 8 61 60) (cmn-i 8 56) (bcond \"eq\" 8) (movz 0 0 0) (str-x 31 28 224) (ret) (lbl 8) (movz 0 8 0) (str-x 31 28 224) (ret))")) =:= xa_be_a64_parse_ir("((ldursw-x 8 0 131) (cmn-i 8 7) (bcond \"eq\" 8) (movz 0 0 0) (str-x 31 28 224) (ret) (lbl 8) (movz 0 8 0) (str-x 31 28 224) (ret))")) of
                                                        true ->
                                                            case (xa_be_a64_peep_post(xa_be_a64_parse_ir("((mov-rr 19 2) (mov-rr 20 0) (mov-rr 0 20) (mov-rr 2 19) (bl \"g\") (ret))")) =:= xa_be_a64_parse_ir("((mov-rr 19 2) (mov-rr 20 0) (bl \"g\") (ret))")) of
                                                                true ->
                                                                    case al_truthy(begin
                                                                        IrMul = xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"xfn_m\") (orr-r 3 0 1) (tst-bm 3 0 2) (bcond \"ne\" 9) (sbfm 3 0 3 63) (mul 2 3 1) (and-bm 2 2 61 60) (mov-rr 0 2) (ret) (lbl 9) (brk 0))")),
                                                                        IrCse = xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"xfn_c\") (adr-ldr-x 0 \"rt_val_t\") (adr-ldr-x 1 \"rt_val_t\") (add-r 0 0 1) (ret))")),
                                                                        IrRt = xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"rt_w2p_intern_t\") (adr-ldr-x 3 \"rt_val_t\") (cbz 3 9) (cmp-i 3 7) (bcond \"ne\" 8) (lbl 9) (movz 0 0 0) (ret) (lbl 8) (mov-rr 0 3) (ret))")),
                                                                        case (not al_truthy(xa_be_a64_ir_has_op_p(IrMul, 'and-bm'))) of
                                                                            true ->
                                                                                case al_truthy(xa_be_a64_ir_has_exact_op_p(IrCse, ['mov-rr', 1, 0])) of
                                                                                    true ->
                                                                                        case al_truthy(xa_be_a64_ir_has_op_p(IrRt, cbz)) of
                                                                                            true ->
                                                                                                xa_be_a64_ir_has_op_p(IrRt, 'cmp-i');
                                                                                            false -> nil
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end
                                                                    end) of
                                                                        true ->
                                                                            xa_be_a64_scalar_peep_adv_selftest();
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

%% Adversarial regression checks covering jump-table/br CFG refusal, per-site live-x16 hoist safety, raw-mv x1 preservation,
%% target-live and-bit refusal, address-taken trap label preservation, stale copy-m swidth refusal, MV stp-off seen-clr, and reload copy-m.
% local
xa_be_a64_scalar_peep_adv_selftest() ->
    IrJtb = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_j\") (cbz 2 20) (movz 1 0 0) (lbl 5) (lbl \"xjtb_3\") (add-i 16 0 16) (ldr-rx 6 16 1 3) (add-i 1 1 1) (cmp-i 1 10) (bcond \"lt\" 5) (ret) (lbl 20) (adr-lbl 16 \"xjtbl_9\") (ldr-rx 16 16 3 1) (br 16))")),
    IrX16 = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_x16\") (movz 1 0 0) (lbl 5) (add-i 16 0 16) (ldr-rx 2 16 1 3) (ldr-rx 3 16 4 3) (add-i 16 0 16) (ldr-rx 6 16 7 3) (add-i 1 1 1) (cmp-i 1 10) (bcond \"lt\" 5) (add-r 0 2 3) (add-r 0 0 6) (ret))")),
    IrRmv = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_rmv\") (cmp-r 0 2) (cset 1 \"eq\") (cbz 1 7) (movz 0 1 0) (str-x 31 28 224) (ret) (lbl 7) (movz 0 2 0) (str-x 31 28 224) (ret))")),
    IrAb = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_ab\") (and-bm 16 3 63 0) (cmp-i 16 0) (bcond \"ne\" 7) (movz 16 5 0) (str-x 16 0 8) (ret) (lbl 7) (str-x 16 0 16) (ret))")),
    IrDt = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_dt\") (adr-lbl 5 8) (cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 8) (lbl 11) (bl \"rt_prim_oob\") (brk 0) (lbl 12) (movz 0 9 0) (ret))")),
    IrSw = xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"xfn_swm\") (ldr-x 16 0 8) (mov-rr 17 16) (add-i 6 16 1) (movn 16 65535 0) (cmp-r 17 16) (bcond \"lt\" 9) (movz 16 65535 0) (cmp-r 17 16) (bcond \"gt\" 9) (add-r 0 17 6) (ret) (lbl 9) (brk 0))")),
    IrRl = xa_be_a64_peep_post(xa_be_a64_parse_ir("((mov-rr 5 1) (stur-x 2 29 -24) (ldur-x 5 29 -24) (add-r 0 5 2) (mov-rr 5 1) (ret))")),
    IrMv = xa_be_a64_peep_dce_retarget(
        xa_be_a64_parse_ir("((lbl \"xfn_mv\") (bl \"xfn_h\") (str-x 31 28 224) (movz 1 336 0) (movz 16 2 0) (ldr-x 17 29 0) (stp-off 16 17 28 27) (ret))"),
        #{},
        nil
    ),
    IrFpLdp = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((ldr-x 30 29 8) (str-x 30 29 16) (ldr-x 29 29 0) (ret))"),
        nil
    ),
    IrFpInit1 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (ldr-x 29 29 0) (stur-x 0 29 -32) (ret))"),
        nil
    ),
    IrFpInit2 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (str-x 5 29 -28) (stur-x 0 29 -32) (ret))"),
        nil
    ),
    IrFpInit3 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (ldur-x 5 29 -28) (stur-x 0 29 -32) (ret))"),
        nil
    ),
    IrFpInit4 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (ldp-off 29 5 29 -2) (stur-x 0 29 -32) (ret))"),
        nil
    ),
    IrNilRef1 = xa_be_a64_peep_post_loop(
        xa_be_a64_parse_ir("((tbz 0 63 10) (b 20) (lbl 10) (cmp-i 0 100) (bcond \"gt\" 20) (ret) (lbl 20) (ret))"),
        #{},
        nil
    ),
    IrNilRef2 = xa_be_a64_peep_post_loop(
        xa_be_a64_parse_ir("((cmp-i 0 5) (bcond \"ge\" 10) (b 20) (lbl 10) (cmp-i 0 100) (bcond \"gt\" 20) (ret) (lbl 20) (ret))"),
        #{},
        nil
    ),
    IrC16 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((lbl \"xfn_c16\") (ldur-x 16 29 -24) (str-x 16 28 216) (ldur-x 16 29 -16) (str-x 16 28 224) (ret))"),
        nil
    ),
    IrOv = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((lbl \"xfn_ov\") (movz 16 7 0) (stp-off 16 16 29 -4) (ldur-x 1 29 -28) (stur-x 0 29 -32) (ret))"),
        nil
    ),
    IrBlr = xa_be_a64_peep_dedup_traps(xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (blr 2) (brk 0) (lbl 11) (blr 2) (brk 0))")),
    IrBlx = xa_be_a64_peep_dedup_traps(xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"xfn_foo\") (brk 0) (lbl 11) (bl \"xfn_foo\") (brk 0))")),
    IrCtu = xa_be_a64_peep_dedup_traps(xa_be_a64_parse_ir("((stur-x 2 28 208) (cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 11) (bl \"rt_prim_oob\") (brk 0))")),
    case al_truthy(xa_be_a64_ir_has_exact_op_p(IrJtb, ['add-i', 16, 0, 16])) of
        true ->
            case al_truthy(xa_be_a64_ir_has_exact_op_p(IrX16, ['add-i', 16, 0, 16])) of
                true ->
                    case al_truthy(xa_be_a64_ir_has_exact_op_p(IrX16, ['ldr-rx', 3, 16, 4, 3])) of
                        true ->
                            case al_truthy(xa_be_a64_ir_has_exact_op_p(IrRmv, [cset, 1, "eq"])) of
                                true ->
                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(IrAb, ['and-bm', 16, 3, 63, 0])) of
                                        true ->
                                            case al_truthy(xa_be_a64_ir_has_exact_op_p(IrDt, [lbl, 11])) of
                                                true ->
                                                    case (not al_truthy(xa_be_a64_ir_has_exact_op_p(IrSw, ['cmp-r', 16, 16]))) of
                                                        true ->
                                                            case al_truthy(xa_be_a64_ir_has_exact_op_p(IrSw, ['cmp-r', 17, 16])) of
                                                                true ->
                                                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(IrRl, ['mov-rr', 5, 2])) of
                                                                        true ->
                                                                            case al_truthy(xa_be_a64_ir_has_exact_op_p(IrRl, ['mov-rr', 5, 1])) of
                                                                                true ->
                                                                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(IrMv, [movz, 1, 336, 0])) of
                                                                                        true ->
                                                                                            case (not al_truthy(xa_be_a64_ir_has_op_p(IrFpLdp, 'ldp-off'))) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(IrFpInit1, ['stp-off', 16, 16, 29, -4])) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_be_a64_ir_has_exact_op_p(IrFpInit2, ['stp-off', 16, 16, 29, -4])) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(IrFpInit3, ['stp-off', 16, 16, 29, -4])) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xa_be_a64_ir_has_exact_op_p(IrFpInit4, ['stp-off', 16, 16, 29, -4])) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xa_be_a64_ir_has_op_p(IrNilRef1, tbnz)) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xa_be_a64_ir_has_op_p(IrNilRef2, 'cmp-i')) of
                                                                                                                                                true ->
                                                                                                                                                    case (not al_truthy(xa_be_a64_ir_has_op_p(IrC16, 'stp-off'))) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xa_be_a64_ir_has_exact_op_p(IrOv, ['stp-off', 16, 16, 29, -4])) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(IrBlr, [lbl, 11])) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xa_be_a64_ir_has_exact_op_p(IrBlx, [lbl, 11])) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(IrCtu, [lbl, 11])) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            (al_null(xa_be_a64_peep_fold_csel_op(['add-i', 31, 0, 1], [csel, 1, 31, 2, "eq"])) andalso
                                                                                                                                                                                                al_null(xa_be_a64_peep_fold_csel_op(['neg-r', 31, 0], [csel, 1, 31, 2, "eq"])) andalso
                                                                                                                                                                                                al_null(xa_be_a64_peep_fold_csel_op(['mvn-r', 31, 0], [csel, 1, 2, 31, "eq"])));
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

%% Combined P9 AArch64 peephole/NHR/f64-constant selftest returning t, or raising with the failing group's name.
xa_be_a64_p9_peep_selftest() ->
    case (not al_truthy(xa_be_a64_fconst_selftest())) of
        true -> error("a64 P9 f64 constant selftest failed");
        false -> case (not al_truthy(xa_be_a64_post_peep_selftest())) of
            true -> error("a64 P9 post-RA peephole selftest failed");
            false -> case (not al_truthy(xa_be_a64_scalar_peep_selftest())) of
                true -> error("a64 scalar codegen peephole selftest failed");
                false -> case (not al_truthy(xa_be_a64_nhr_selftest())) of
                    true -> error("a64 P9 NHR selftest failed");
                    false -> true
                end
            end
        end
    end.

%% True when 64-bit integer multiply constant `c` lowers to a single ARMv8 ALU/shift instruction (`0`, `±1`, `2^k`, `2^k+1`, `1-2^k`).
% local
xa_be_a64_mul_1insn_imm_p(C) ->
    case ((C =:= 0) orelse (C =:= 1) orelse (C =:= -1)) of
        true -> true;
        false -> case ((C >= 2) andalso (C =< 576460752303423489)) of
            true -> (((C =< 576460752303423488) andalso ((C band al_wrap((C - 1))) =:= 0)) orelse
                ((C > 2) andalso ((al_wrap((C - 1)) band al_wrap((C - 2))) =:= 0)));
            false -> case ((C =< -3) andalso (C >= -576460752303423487)) of
                true -> M = al_wrap((1 - C)),
                ((M band al_wrap((M - 1))) =:= 0);
                false -> nil
            end
        end
    end.

% local
% -spec xa_be_a64_hc_imm_weight(any(), any(), any()) -> integer().
xa_be_a64_hc_imm_weight(Op, Idx, C) ->
    case ((not is_number(C)) orelse is_float(C)) of
        true -> 0;
        false -> case ((Op =:= "l.mul") orelse (Op =:= "l.umulh") orelse (Op =:= "l.mulh")) of
            true -> case ((Op =:= "l.mul") andalso al_truthy(xa_be_a64_mul_1insn_imm_p(C))) of
                true -> 0;
                false -> case ((not (Op =:= "l.mul")) andalso (not (Idx =:= 1))) of
                    true -> 0;
                    false -> case ((C < 0) orelse (C > 65535)) of
                        true -> 8;
                        false -> case (C > 1) of
                            true -> 4;
                            false -> 0
                        end
                    end
                end
            end;
            false -> case (((Op =:= "l.udiv") orelse (Op =:= "l.sdiv")) andalso (Idx =:= 0)) of
                true -> case ((C < 0) orelse (C > 65535)) of
                    true -> 6;
                    false -> 0
                end;
                false -> case ((Op =:= "l.add") orelse
                    (Op =:= "l.sub") orelse
                    (Op =:= "l.lt") orelse
                    (Op =:= "l.le") orelse
                    (Op =:= "l.gt") orelse
                    (Op =:= "l.ge") orelse
                    (Op =:= "l.eq") orelse
                    (Op =:= "l.ne")) of
                    true -> case ((C >= 0) andalso (C =< 4095)) of
                        true -> 0;
                        false -> case ((C >= -4095) andalso (C < 0) andalso (not ((Op =:= "l.sub") andalso (Idx =:= 0)))) of
                            true -> 0;
                            false -> case ((C < 0) orelse (C > 65535)) of
                                true -> 6;
                                false -> 2
                            end
                        end
                    end;
                    false -> case ((Op =:= "l.and") orelse (Op =:= "l.or") orelse (Op =:= "l.xor")) of
                        true -> case ((C =:= 0) orelse (C =:= -1) orelse (not al_null(xa_be_a64_encode_bitmask(C)))) of
                            true -> 0;
                            false -> case ((C < 0) orelse (C > 65535)) of
                                true -> 6;
                                false -> 2
                            end
                        end;
                        false -> 0
                    end
                end
            end
        end
    end.

% local
% -spec xa_be_a64_hc_add_cnt(any(), integer(), any(), any()) -> any().
xa_be_a64_hc_add_cnt(C, W, CntM, Ks) ->
    case (W =< 0) of
        true -> al_cons(CntM, Ks);
        false ->
            Prev = case maps:is_key(C, CntM) of
                true -> maps:get(C, CntM, nil);
                false -> 0
            end,
            Nks = case (Prev =:= 0) of
                true -> al_cons(C, Ks);
                false -> Ks
            end,
            al_cons(al_put(CntM, C, al_wrap((Prev + W))), Nks)
    end.

% local
% -spec xa_be_a64_hc_count_insts(list(), integer(), integer(), any(), any(), any()) -> any().
xa_be_a64_hc_count_insts(Insts, I, N, Valtbl, CntM, Ks) ->
    case (I >= N) of
        true -> al_cons(CntM, Ks);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            I64Ok = ((is_list(Dsts) andalso Dsts =/= []) andalso
                ((al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") orelse
                    ((al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "b1") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (al_str(xa_air_v_op_type(al_nth(0, Args), Valtbl)) =:= "i64") andalso
                        (al_str(xa_air_v_op_type(al_nth(1, Args), Valtbl)) =:= "i64")))),
            case ((not al_truthy(I64Ok)) orelse
                (not (is_list(Args) andalso Args =/= [])) orelse
                (not al_pairp(al_cdr(Args))) orelse
                ((Op =:= "l.add") andalso (al_nth(1, Args) =:= ['imm-i', 0]))) of
                true -> xa_be_a64_hc_count_insts(Insts, al_wrap((I + 1)), N, Valtbl, CntM, Ks);
                false ->
                    A0 = al_nth(0, Args),
                    A1 = al_nth(1, Args),
                    R0 = case (xa_air_v_op_tag(A0) =:= 'imm-i') of
                        true ->
                            xa_be_a64_hc_add_cnt(
                                xa_air_v_op_arg1(A0),
                                xa_be_a64_hc_imm_weight(Op, 0, xa_air_v_op_arg1(A0)),
                                CntM,
                                Ks
                            );
                        false -> al_cons(CntM, Ks)
                    end,
                    R1 = case (xa_air_v_op_tag(A1) =:= 'imm-i') of
                        true ->
                            xa_be_a64_hc_add_cnt(
                                xa_air_v_op_arg1(A1),
                                xa_be_a64_hc_imm_weight(Op, 1, xa_air_v_op_arg1(A1)),
                                al_car(R0),
                                al_cdr(R0)
                            );
                        false -> R0
                    end,
                    xa_be_a64_hc_count_insts(Insts, al_wrap((I + 1)), N, Valtbl, al_car(R1), al_cdr(R1))
            end
    end.

% local
xa_be_a64_hc_count_blks(Bids, Bm, Valtbl, CntM, Ks) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> al_cons(CntM, Ks);
        false ->
            Iv = maps:get(al_car(Bids), Bm, nil),
            R = xa_be_a64_hc_count_insts(Iv, 0, al_len(Iv), Valtbl, CntM, Ks),
            xa_be_a64_hc_count_blks(al_cdr(Bids), Bm, Valtbl, al_car(R), al_cdr(R))
    end.

% local
% -spec xa_be_a64_hc_pick_best(any(), any(), any(), any(), integer()) -> any().
xa_be_a64_hc_pick_best(Ks, CntM, Taken, BestK, BestW) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> BestK;
        false ->
            K = al_car(Ks),
            W = maps:get(K, CntM, nil),
            case ((not maps:is_key(K, Taken)) andalso (W > BestW)) of
                true -> xa_be_a64_hc_pick_best(al_cdr(Ks), CntM, Taken, K, W);
                false -> xa_be_a64_hc_pick_best(al_cdr(Ks), CntM, Taken, BestK, BestW)
            end
    end.

% local
% -spec xa_be_a64_hc_pick_n(any(), any(), any(), integer(), integer(), any(), any()) -> any().
xa_be_a64_hc_pick_n(Ks, CntM, Valtbl, Rem, Id, Km, InsAcc) ->
    case (Rem =< 0) of
        true -> [Km, lists:reverse(InsAcc), Id];
        false ->
            Bk = xa_be_a64_hc_pick_best(Ks, CntM, Km, nil, 3),
            case (Bk =:= nil orelse Bk =:= []) of
                true -> [Km, lists:reverse(InsAcc), Id];
                false ->
                    Fr = xa_air_opt_fresh_var("_a64k_", Id, Valtbl),
                    Vn = al_car(Fr),
                    Mi = xa_air_mk_inst([[Vn, "i64"]], "l.add", [['imm-i', Bk], ['imm-i', 0]], nil, nil, nil),
                    xa_be_a64_hc_pick_n(
                        Ks,
                        CntM,
                        Valtbl,
                        al_wrap((Rem - 1)),
                        al_cdr(Fr),
                        al_put(Km, Bk, Vn),
                        al_cons(Mi, InsAcc)
                    )
            end
    end.

% local
% -spec xa_be_a64_hc_rw_insts(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_be_a64_hc_rw_insts(Insts, I, N, Valtbl, Km, Acc, Chg) ->
    case (I >= N) of
        true ->
            case al_truthy(Chg) of
                true -> xa_air_list_to_vec(lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            I64Ok = ((is_list(Dsts) andalso Dsts =/= []) andalso
                ((al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") orelse
                    ((al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "b1") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (al_str(xa_air_v_op_type(al_nth(0, Args), Valtbl)) =:= "i64") andalso
                        (al_str(xa_air_v_op_type(al_nth(1, Args), Valtbl)) =:= "i64")))),
            case ((not al_truthy(I64Ok)) orelse
                (not (is_list(Args) andalso Args =/= [])) orelse
                (not al_pairp(al_cdr(Args))) orelse
                ((Op =:= "l.add") andalso (al_nth(1, Args) =:= ['imm-i', 0]))) of
                true -> xa_be_a64_hc_rw_insts(Insts, al_wrap((I + 1)), N, Valtbl, Km, al_cons(Ins, Acc), Chg);
                false ->
                    A0 = al_nth(0, Args),
                    A1 = al_nth(1, Args),
                    H0 = ((xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                        (xa_be_a64_hc_imm_weight(Op, 0, xa_air_v_op_arg1(A0)) > 0) andalso
                        maps:is_key(xa_air_v_op_arg1(A0), Km)),
                    H1 = ((xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                        (xa_be_a64_hc_imm_weight(Op, 1, xa_air_v_op_arg1(A1)) > 0) andalso
                        maps:is_key(xa_air_v_op_arg1(A1), Km)),
                    case (al_truthy(H0) orelse al_truthy(H1)) of
                        true ->
                            Na0 = case al_truthy(H0) of
                                true -> [var, maps:get(xa_air_v_op_arg1(A0), Km, nil)];
                                false -> A0
                            end,
                            Na1 = case al_truthy(H1) of
                                true -> [var, maps:get(xa_air_v_op_arg1(A1), Km, nil)];
                                false -> A1
                            end,
                            Nins = xa_air_mk_inst(
                                Dsts,
                                xa_air_inst_op(Ins),
                                [Na0 | al_cons(Na1, al_cdr(al_cdr(Args)))],
                                xa_air_inst_facts(Ins),
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            ),
                            xa_be_a64_hc_rw_insts(Insts, al_wrap((I + 1)), N, Valtbl, Km, al_cons(Nins, Acc), true);
                        false -> xa_be_a64_hc_rw_insts(Insts, al_wrap((I + 1)), N, Valtbl, Km, al_cons(Ins, Acc), Chg)
                    end
            end
    end.

% local
xa_be_a64_hc_rw_blks(Bids, Bm, Valtbl, Km) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Bm;
        false ->
            B = al_car(Bids),
            Iv = maps:get(B, Bm, nil),
            Nv = xa_be_a64_hc_rw_insts(Iv, 0, al_len(Iv), Valtbl, Km, nil, nil),
            xa_be_a64_hc_rw_blks(
                al_cdr(Bids),
                case (Nv =:= nil orelse Nv =:= []) of
                    true -> Bm;
                    false -> al_put(Bm, B, Nv)
                end,
                Valtbl,
                Km
            )
    end.

%% Append hoisted preheader instructions `pins` to `pv`, placing them before a trailing `b1` compare feeding `blk`'s `br`.
% local
xa_be_a64_hc_append_pre(Pv, Blk, Pins) ->
    N = al_len(Pv),
    Tm = xa_air_blk_term(Blk),
    BrVar = case ((N > 0) andalso
        (not (Tm =:= nil orelse Tm =:= [])) andalso
        (al_str(xa_air_term_op(Tm)) =:= "br") andalso
        al_pairp(xa_air_term_args(Tm)) andalso
        (xa_air_v_op_tag(al_car(xa_air_term_args(Tm))) =:= var)) of
        true -> xa_air_v_op_arg1(al_car(xa_air_term_args(Tm)));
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
        (al_str(al_nth(1, al_car(Ldsts))) =:= "b1")),
    case al_truthy(KeepLast) of
        true -> xa_air_opt_licm_vec_append(Pv, 0, al_wrap((N - 1)), xa_append_fast(Pins, [Last]), nil);
        false -> xa_air_opt_licm_vec_append(Pv, 0, N, Pins, nil)
    end.

% local
% -spec xa_be_a64_hc_loops(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_be_a64_hc_loops(Hdrs, Hm, PredsM, Rn, Rpo, Blocks, Blkidx, Valtbl, Bm, EntryIns, Id, Chg) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> [Bm, EntryIns, Id, Chg];
        false ->
            H = al_car(Hdrs),
            Li = xa_air_opt_licm_loop_info(H, Hm, PredsM, Rn, Rpo, Bm, Blocks, Blkidx, Valtbl),
            Bids = al_nth(1, Li),
            Pre = al_nth(2, Li),
            case ((Pre =:= nil orelse Pre =:= []) orelse (not al_truthy(xa_air_opt_lh_loop_safe_p(Bids, Bm)))) of
                true -> xa_be_a64_hc_loops(al_cdr(Hdrs), Hm, PredsM, Rn, Rpo, Blocks, Blkidx, Valtbl, Bm, EntryIns, Id, Chg);
                false ->
                    Cr = xa_be_a64_hc_count_blks(Bids, Bm, Valtbl, #{}, nil),
                    Pr = xa_be_a64_hc_pick_n(al_cdr(Cr), al_car(Cr), Valtbl, 6, Id, #{}, nil),
                    Km = al_nth(0, Pr),
                    Pins = al_nth(1, Pr),
                    Id1 = al_nth(2, Pr),
                    case (Pins =:= nil orelse Pins =:= []) of
                        true ->
                            xa_be_a64_hc_loops(
                                al_cdr(Hdrs),
                                Hm,
                                PredsM,
                                Rn,
                                Rpo,
                                Blocks,
                                Blkidx,
                                Valtbl,
                                Bm,
                                EntryIns,
                                Id1,
                                Chg
                            );
                        false ->
                            Bm1 = xa_be_a64_hc_rw_blks(Bids, Bm, Valtbl, Km),
                            case (Pre =:= entry) of
                                true ->
                                    xa_be_a64_hc_loops(
                                        al_cdr(Hdrs),
                                        Hm,
                                        PredsM,
                                        Rn,
                                        Rpo,
                                        Blocks,
                                        Blkidx,
                                        Valtbl,
                                        Bm1,
                                        xa_append_fast(EntryIns, Pins),
                                        Id1,
                                        true
                                    );
                                false ->
                                    Pv = maps:get(Pre, Bm1, nil),
                                    Npv = xa_be_a64_hc_append_pre(Pv, al_at(Blocks, Pre), Pins),
                                    xa_be_a64_hc_loops(
                                        al_cdr(Hdrs),
                                        Hm,
                                        PredsM,
                                        Rn,
                                        Rpo,
                                        Blocks,
                                        Blkidx,
                                        Valtbl,
                                        al_put(Bm1, Pre, Npv),
                                        EntryIns,
                                        Id1,
                                        true
                                    )
                            end
                    end
            end
    end.

%% Hoist up to 6 multi-instruction / >12-bit immediates out of call-free natural loops on AArch64.
xa_be_a64_hoist_loop_consts(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    Blkidx = xa_air_fn_blkidx(Fn),
    case ((Nb =< 1) orelse
        (Blkidx =:= nil orelse Blkidx =:= []) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "isr")) orelse
        (not al_truthy(xa_air_opt_licm_has_retreat_p(Blocks, 0, Nb, Blkidx))) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb)) orelse
        al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, Nb, nil), Blocks))) of
        true -> Fn;
        false ->
            Valtbl = xa_air_fn_valtbl(Fn),
            Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            Hm = xa_air_opt_licm_backedges(Rpo, Blocks, Blkidx, Idom, #{}),
            case (al_len(Hm) =:= 0) of
                true -> Fn;
                false ->
                    Rn = xa_air_opt_build_rpo_num(Rpo, 0, #{}),
                    Bm0 = xa_air_opt_licm_bm_init(Blocks, 0, Nb, #{}),
                    Hdrs = xa_air_opt_licm_headers(Rpo, Hm, nil),
                    Res = xa_be_a64_hc_loops(Hdrs, Hm, PredsM, Rn, Rpo, Blocks, Blkidx, Valtbl, Bm0, nil, 0, nil),
                    case (not al_truthy(al_nth(3, Res))) of
                        true -> Fn;
                        false ->
                            Blks = xa_air_opt_licm_blks_from_bm(Blocks, 0, Nb, al_nth(0, Res), nil),
                            Blks2 = case al_null(al_nth(1, Res)) of
                                true -> Blks;
                                false -> xa_air_opt_licm_entry_pre(Blks, al_nth(1, Res), Blkidx, Valtbl)
                            end,
                            xa_air_opt_rebuild_fn(Fn, xa_air_list_to_vec(Blks2))
                    end
            end
    end.

%% Owners of the final IR of a dump compile (`ev-p`): `o0` are the owners of the first list of `irs` (the stripped
%% emitted IR), carried through each consecutive pair of `irs` (one post-emission pass's input and output) by
%% xa-be-a64-own-step; nil when not `ev-p`.
xa_be_a64_own_chain(EvP, O0, Irs) ->
    case (not al_truthy(EvP)) of
        true -> nil;
        false -> case ((Irs =:= nil orelse Irs =:= []) orelse al_null(al_cdr(Irs))) of
            true -> O0;
            false -> xa_be_a64_own_chain(EvP, xa_be_a64_own_step(al_car(Irs), O0, al_car(al_cdr(Irs))), al_cdr(Irs))
        end
    end.

%% Owners of the output `out` of one pass from its input `in` (owners `oin`, all lists): the same list keeps them, else
%% each output instruction is matched to the input object it is (xa-be-a64-own-match) and the unmatched runs are
%% assigned by xa-be-a64-own-runs.
xa_be_a64_own_step(In, Oin, Out) ->
    case (In =:= Out) of
        true -> Oin;
        false ->
            Iv = xa_air_list_to_vec(In),
            Ov = xa_air_list_to_vec(Oin),
            Xv = xa_air_list_to_vec(Out),
            M = xa_air_list_to_vec(xa_be_a64_own_match(Xv, 0, al_len(Xv), Iv, 0, al_len(Iv), nil)),
            xa_be_a64_own_runs(M, 0, al_len(M), Xv, Iv, Ov, -1, xa_be_a64_own_used(M, 0, al_len(M), #{}), nil)
    end.

%% Input index of each output instruction xv[j, n) (input cursor `p`, `ni` input instructions), on `acc` reversed: the
%% object `eq` to it ahead of the cursor (128 ahead first, then the rest; the cursor moves past it), else behind the
%% cursor (code a pass moved up; the cursor stays), else -1 (a new object).
xa_be_a64_own_match(Xv, J, N, Iv, P, Ni, Acc) ->
    case (J >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(Xv, J),
            W = case (al_wrap((P + 128)) < Ni) of
                true -> al_wrap((P + 128));
                false -> Ni
            end,
            Q0 = xa_be_a64_ev_find(Ins, Iv, P, W),
            Q1 = case (Q0 >= 0) of
                true -> Q0;
                false -> xa_be_a64_ev_find(Ins, Iv, W, Ni)
            end,
            Q = case (Q1 >= 0) of
                true -> Q1;
                false -> xa_be_a64_ev_find(Ins, Iv, 0, P)
            end,
            xa_be_a64_own_match(
                Xv,
                al_wrap((J + 1)),
                N,
                Iv,
                case (Q1 >= 0) of
                    true -> al_wrap((Q1 + 1));
                    false -> P
                end,
                Ni,
                al_cons(Q, Acc)
            )
    end.

%% Set (map) of the input indices m[j, n) matched by some output instruction (kept or moved code).
xa_be_a64_own_used(M, J, N, Acc) ->
    case (J >= N) of
        true -> Acc;
        false -> case (al_at(M, J) >= 0) of
            true -> xa_be_a64_own_used(M, al_wrap((J + 1)), N, al_put(Acc, al_at(M, J), true));
            false -> xa_be_a64_own_used(M, al_wrap((J + 1)), N, Acc)
        end
    end.

%% Owners of the output instructions m[j, n) (`m[j]`: input index or -1; `xv` / `iv` the output / input instructions,
%% `ov` the input owners; `pa` the input index of the last forward match; `used` the matched input indices), on `acc`
%% reversed. A run of new objects between forward matches `pa` and `qb` replaced the input instructions D of (pa, qb)
%% that no output instruction is (code the pass moved elsewhere is not replaced); xa-be-a64-own-new-run assigns them.
xa_be_a64_own_runs(M, J, N, Xv, Iv, Ov, Pa, Used, Acc) ->
    case (J >= N) of
        true -> lists:reverse(Acc);
        false -> case (al_at(M, J) >= 0) of
            true -> xa_be_a64_own_runs(
                M,
                al_wrap((J + 1)),
                N,
                Xv,
                Iv,
                Ov,
                case (al_at(M, J) > Pa) of
                    true -> al_at(M, J);
                    false -> Pa
                end,
                Used,
                al_cons(al_at(Ov, al_at(M, J)), Acc)
            );
            false -> E = xa_be_a64_own_run_end(M, J, N),
            Qb = case (E < N) of
                true -> xa_be_a64_own_next_fwd(M, E, N, Pa, al_len(Ov));
                false -> al_len(Ov)
            end,
            Dv = xa_air_list_to_vec(xa_be_a64_own_unused(al_wrap((Qb - 1)), Pa, Used, nil)),
            Nd = al_len(Dv),
            One = case (Nd > 0) of
                true -> xa_be_a64_own_uniq(Ov, Dv, 0, al_at(Ov, al_at(Dv, 0)));
                false -> nil
            end,
            xa_be_a64_own_runs(
                M,
                E,
                N,
                Xv,
                Iv,
                Ov,
                Pa,
                Used,
                xa_be_a64_own_new_run(
                    Xv,
                    J,
                    J,
                    E,
                    Iv,
                    Ov,
                    Dv,
                    case (Nd =:= al_wrap((E - J))) of
                        true -> 0;
                        false -> -1
                    end,
                    case ((One =:= nil orelse One =:= []) orelse (al_wrap((E - J)) > al_wrap((al_wrap((2 * Nd)) + 2)))) of
                        true -> nil;
                        false -> al_car(One)
                    end,
                    Acc,
                    (al_wrap((E - J)) > al_wrap((al_wrap((2 * Nd)) + 2)))
                )
            )
        end
    end.

%% Owners of the new instructions xv[j, e) replacing the input instructions `dv`, on `acc`: a label is unowned (fill
%% gives it the code after it); a multi-instruction fused branch keeps the hot AIR owner of the branch it replaced in
%% `dv` (leaving 1-for-1 shrink-wrap retargets and inserted branches nil); a diamond `csel`/`csinc`/`csinv`/`csneg`
%% appended after a kept arm instruction (`dv` empty or deleted join labels only) inherits that arm's hot AIR owner so
%% it is not attributed to the join block; else position `i` of a one-for-one rewrite (`i >= 0`) of the same opcode
%% takes its input's owner, else D's single owner `one`, else xa-be-a64-own-source (`j0`: the run's first new
%% instruction; for a run far longer than the code it replaced, `long-p`, only an instruction of an opcode D holds takes
%% an owner).
xa_be_a64_own_new_run(Xv, J0, J, E, Iv, Ov, Dv, I, One, Acc, LongP) ->
    case (J >= E) of
        true -> Acc;
        false ->
            Ins = al_at(Xv, J),
            Po = case (is_list(Acc) andalso Acc =/= []) of
                true -> al_car(Acc);
                false -> nil
            end,
            xa_be_a64_own_new_run(
                Xv,
                J0,
                al_wrap((J + 1)),
                E,
                Iv,
                Ov,
                Dv,
                case (I >= 0) of
                    true -> al_wrap((I + 1));
                    false -> I
                end,
                One,
                al_cons(case (al_car(Ins) =:= lbl) of
                    true -> nil;
                    false -> case al_truthy(xa_be_a64_ev_br_p(Ins)) of
                        true -> case ((not al_truthy(LongP)) andalso (al_wrap((E - J0)) =:= 1) andalso (al_len(Dv) > 1)) of
                            true -> xa_be_a64_own_br_owner(Iv, Ov, Dv, Po);
                            false -> nil
                        end;
                        false -> case ((al_wrap((J + 1)) < E) andalso
                            al_truthy(member(al_car(al_at(Xv, al_wrap((J + 1)))), ['cmp-i', 'cmp-r', 'cmn-i', 'tst-bm'])) andalso
                            al_pairp(xa_be_a64_ev_dst_regs(Ins)) andalso
                            al_truthy(xa_be_a64_ev_scratch_only_p(xa_be_a64_ev_dst_regs(Ins)))) of
                            true -> nil;
                            false -> case (al_truthy(member(al_car(Ins), [csel, csinc, csinv, csneg])) andalso
                                al_truthy(xa_be_a64_own_all_lbls_p(Iv, Dv, 0)) andalso
                                (is_tuple(Po) andalso element(1, Po) =:= al_vec) andalso
                                (not al_truthy(al_at(Po, 2))) andalso
                                (al_at(Po, 0) >= 0)) of
                                true -> Po;
                                false -> case ((I >= 0) andalso (al_car(al_at(Iv, al_at(Dv, I))) =:= al_car(Ins))) of
                                    true -> al_at(Ov, al_at(Dv, I));
                                    false -> case (not (One =:= nil orelse One =:= [])) of
                                        true -> One;
                                        false -> case (al_len(Dv) =:= 0) of
                                            true -> nil;
                                            false -> case (al_truthy(LongP) andalso (xa_be_a64_own_nth_op(al_car(Ins), Iv, Dv, 0, 0) < 0)) of
                                                true -> nil;
                                                false -> al_at(Ov, xa_be_a64_own_source(Ins, Iv, Dv, xa_be_a64_own_op_count(Xv, J0, J, al_car(Ins), 0)))
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end, Acc),
                LongP
            )
    end.

%% True when every input instruction in dv[i, ..) is a label (no real instruction was replaced in `(pa, qb)`).
xa_be_a64_own_all_lbls_p(Iv, Dv, I) ->
    case (I >= al_len(Dv)) of
        true -> true;
        false -> case (not (al_car(al_at(Iv, al_at(Dv, I))) =:= lbl)) of
            true -> nil;
            false -> xa_be_a64_own_all_lbls_p(Iv, Dv, al_wrap((I + 1)))
        end
    end.

%% Hot AIR owner of the branch in `dv` that a fused or retargeted branch replaced: prefer the last hot branch in `dv`
%% sharing the preceding owner `po`'s block, else the unique block's last hot branch in `dv`, else nil.
xa_be_a64_own_br_owner(Iv, Ov, Dv, Po) ->
    Pblk = case ((is_tuple(Po) andalso element(1, Po) =:= al_vec) andalso
        (not al_truthy(al_at(Po, 2))) andalso
        (al_at(Po, 0) >= 0)) of
        true -> al_at(Po, 0);
        false -> -1
    end,
    Same = case (Pblk >= 0) of
        true -> xa_be_a64_own_last_br_blk(Iv, Ov, Dv, al_len(Dv), Pblk);
        false -> nil
    end,
    case (not (Same =:= nil orelse Same =:= [])) of
        true -> Same;
        false -> xa_be_a64_own_uniq_br(Iv, Ov, Dv, 0, al_len(Dv), nil)
    end.

%% Last hot AIR-owned branch in dv[0, e) whose block id equals `blk`, or nil.
xa_be_a64_own_last_br_blk(Iv, Ov, Dv, E, Blk) ->
    case (E =< 0) of
        true -> nil;
        false ->
            K = al_at(Dv, al_wrap((E - 1))),
            O = al_at(Ov, K),
            case (al_truthy(xa_be_a64_ev_br_p(al_at(Iv, K))) andalso
                (is_tuple(O) andalso element(1, O) =:= al_vec) andalso
                (not al_truthy(al_at(O, 2))) andalso
                (al_at(O, 0) =:= Blk)) of
                true -> O;
                false -> xa_be_a64_own_last_br_blk(Iv, Ov, Dv, al_wrap((E - 1)), Blk)
            end
    end.

%% Last hot AIR-owned branch in dv[i, n) when every hot AIR-owned branch in `dv` shares one block (`best`), else nil.
xa_be_a64_own_uniq_br(Iv, Ov, Dv, I, N, Best) ->
    case (I >= N) of
        true -> Best;
        false ->
            K = al_at(Dv, I),
            O = al_at(Ov, K),
            case (al_truthy(xa_be_a64_ev_br_p(al_at(Iv, K))) andalso
                (is_tuple(O) andalso element(1, O) =:= al_vec) andalso
                (not al_truthy(al_at(O, 2))) andalso
                (al_at(O, 0) >= 0)) of
                true ->
                    case ((Best =:= nil orelse Best =:= []) orelse (al_at(O, 0) =:= al_at(Best, 0))) of
                        true -> xa_be_a64_own_uniq_br(Iv, Ov, Dv, al_wrap((I + 1)), N, O);
                        false -> nil
                    end;
                false -> xa_be_a64_own_uniq_br(Iv, Ov, Dv, al_wrap((I + 1)), N, Best)
            end
    end.

%% True when every register name of `rs` is the scratch `x16` or `x17`.
xa_be_a64_ev_scratch_only_p(Rs) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> true;
        false -> case al_truthy(member(al_car(Rs), ["x16", "x17"])) of
            true -> xa_be_a64_ev_scratch_only_p(al_cdr(Rs));
            false -> nil
        end
    end.

%% Number of the instructions of xv[j, e) with opcode `op`, plus `k`.
xa_be_a64_own_op_count(Xv, J, E, Op, K) ->
    case (J >= E) of
        true -> K;
        false -> case (al_car(al_at(Xv, J)) =:= Op) of
            true -> xa_be_a64_own_op_count(Xv, al_wrap((J + 1)), E, Op, al_wrap((K + 1)));
            false -> xa_be_a64_own_op_count(Xv, al_wrap((J + 1)), E, Op, K)
        end
    end.

%% Input indices of (lo, i] that no output instruction matched (`used`), ascending, on `acc`.
xa_be_a64_own_unused(I, Lo, Used, Acc) ->
    case (I =< Lo) of
        true -> Acc;
        false -> case maps:is_key(I, Used) of
            true -> xa_be_a64_own_unused(al_wrap((I - 1)), Lo, Used, Acc);
            false -> xa_be_a64_own_unused(al_wrap((I - 1)), Lo, Used, al_cons(I, Acc))
        end
    end.

%% Input index among the non-empty `dv` of the instruction a new instruction `ins` was rewritten from: for a register
%% move, the last writing its destination (a move a pass adds restores a register whose value the replaced code
%% computed, such as a shrink-wrap restore of a renamed prefix temporary); else the last of the same opcode writing the
%% same register (a forwarded reload); else the `nth`
%% instruction of the same opcode (`nth`: the earlier new instructions of that opcode in the run; several fused
%% computations keep their order), else the last of the same opcode (a fused computation keeps the opcode of the
%% instruction computing its value; the moves around it are glue), else the last writing `ins`'s first destination
%% register (a pair load of two loads, a fused move), else the first.
xa_be_a64_own_source(Ins, Iv, Dv, Nth) ->
    Ds = xa_be_a64_ev_dst_regs(Ins),
    Kw = case (Ds =:= nil orelse Ds =:= []) of
        true -> -1;
        false -> xa_be_a64_own_last_writes(al_car(Ds), Iv, Dv, al_len(Dv))
    end,
    Km0 = case al_pairp(al_cdr(al_cdr(Ins))) of
        true -> xa_be_a64_own_same_tail(Ins, Iv, Dv, al_len(Dv));
        false -> -1
    end,
    Km = case (Km0 >= 0) of
        true -> Km0;
        false -> case (al_pairp(al_cdr(al_cdr(al_cdr(Ins)))) andalso
            al_truthy(member(
                al_car(Ins),
                [
                    'add-i',
                    'sub-i',
                    'adds-i',
                    'subs-i',
                    'add-i12',
                    'sub-i12',
                    'ldur-x',
                    'ldr-x',
                    'ldur-w',
                    'ldr-w',
                    'ldur-d',
                    'ldr-d',
                    ubfm,
                    sbfm,
                    'and-bm',
                    'orr-bm',
                    'eor-bm',
                    'tst-bm'
                ]
            ))) of
            true -> xa_be_a64_own_same_imm(Ins, Iv, Dv, al_len(Dv));
            false -> -1
        end
    end,
    K0 = xa_be_a64_own_nth_op(al_car(Ins), Iv, Dv, 0, Nth),
    K = case (K0 >= 0) of
        true -> K0;
        false -> xa_be_a64_own_last_op(al_car(Ins), Iv, Dv, al_len(Dv))
    end,
    case (al_truthy(member(al_car(Ins), ['mov-rr', 'fmov-dd'])) andalso (Kw >= 0)) of
        true -> Kw;
        false -> case ((Kw >= 0) andalso (al_at(Iv, Kw) =:= Ins)) of
            true -> Kw;
            false -> case (Km0 >= 0) of
                true -> Km0;
                false -> case ((Kw >= 0) andalso (al_car(al_at(Iv, Kw)) =:= al_car(Ins))) of
                    true -> Kw;
                    false -> case (Km >= 0) of
                        true -> Km;
                        false -> case (K >= 0) of
                            true -> K;
                            false -> case (Kw >= 0) of
                                true -> Kw;
                                false -> al_at(Dv, 0)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Input index of the last of dv[0, e) with the same opcode and identical operands after operand 0 as `ins`, or -1.
xa_be_a64_own_same_tail(Ins, Iv, Dv, E) ->
    case (E =< 0) of
        true -> -1;
        false ->
            Prev = al_at(Iv, al_at(Dv, al_wrap((E - 1)))),
            case ((al_car(Prev) =:= al_car(Ins)) andalso (al_cdr(al_cdr(Prev)) =:= al_cdr(al_cdr(Ins)))) of
                true -> al_at(Dv, al_wrap((E - 1)));
                false -> xa_be_a64_own_same_tail(Ins, Iv, Dv, al_wrap((E - 1)))
            end
    end.

%% Input index of the last of dv[0, e) with the same opcode and identical immediate tail after dst/src as `ins`, or -1.
xa_be_a64_own_same_imm(Ins, Iv, Dv, E) ->
    case (E =< 0) of
        true -> -1;
        false ->
            Prev = al_at(Iv, al_at(Dv, al_wrap((E - 1)))),
            case ((al_car(Prev) =:= al_car(Ins)) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(Prev)))) andalso
                (al_cdr(al_cdr(al_cdr(Prev))) =:= al_cdr(al_cdr(al_cdr(Ins))))) of
                true -> al_at(Dv, al_wrap((E - 1)));
                false -> xa_be_a64_own_same_imm(Ins, Iv, Dv, al_wrap((E - 1)))
            end
    end.

%% Input index of the `k`-th (from 0) of dv[i, ..) with opcode `op`, or -1.
xa_be_a64_own_nth_op(Op, Iv, Dv, I, K) ->
    case (I >= al_len(Dv)) of
        true -> -1;
        false -> case (not (al_car(al_at(Iv, al_at(Dv, I))) =:= Op)) of
            true -> xa_be_a64_own_nth_op(Op, Iv, Dv, al_wrap((I + 1)), K);
            false -> case (K =:= 0) of
                true -> al_at(Dv, I);
                false -> xa_be_a64_own_nth_op(Op, Iv, Dv, al_wrap((I + 1)), al_wrap((K - 1)))
            end
        end
    end.

%% Input index of the last of dv[0, e) with opcode `op`, or -1.
xa_be_a64_own_last_op(Op, Iv, Dv, E) ->
    case (E =< 0) of
        true -> -1;
        false -> case (al_car(al_at(Iv, al_at(Dv, al_wrap((E - 1))))) =:= Op) of
            true -> al_at(Dv, al_wrap((E - 1)));
            false -> xa_be_a64_own_last_op(Op, Iv, Dv, al_wrap((E - 1)))
        end
    end.

%% Input index of the last of dv[0, e) writing register `r`, or -1.
xa_be_a64_own_last_writes(R, Iv, Dv, E) ->
    case (E =< 0) of
        true -> -1;
        false -> case al_truthy(xa_be_a64_ev_writes_p(al_at(Iv, al_at(Dv, al_wrap((E - 1)))), R)) of
            true -> al_at(Dv, al_wrap((E - 1)));
            false -> xa_be_a64_own_last_writes(R, Iv, Dv, al_wrap((E - 1)))
        end
    end.

%% End of the run of -1 entries of m starting at j (below n).
xa_be_a64_own_run_end(M, J, N) ->
    case ((J >= N) orelse (al_at(M, J) >= 0)) of
        true -> J;
        false -> xa_be_a64_own_run_end(M, al_wrap((J + 1)), N)
    end.

%% Input index of the first forward match (greater than `pa`) of m[j, n), else `ni`.
xa_be_a64_own_next_fwd(M, J, N, Pa, Ni) ->
    case (J >= N) of
        true -> Ni;
        false -> case (al_at(M, J) > Pa) of
            true -> al_at(M, J);
            false -> xa_be_a64_own_next_fwd(M, al_wrap((J + 1)), N, Pa, Ni)
        end
    end.

%% `(list o)` when the owner of every input index dv[i, ..) is `equal` to `o`, else nil.
xa_be_a64_own_uniq(Ov, Dv, I, O) ->
    case (I >= al_len(Dv)) of
        true -> [O];
        false -> case (al_at(Ov, al_at(Dv, I)) =:= O) of
            true -> xa_be_a64_own_uniq(Ov, Dv, al_wrap((I + 1)), O);
            false -> nil
        end
    end.

%% `(clean . owners)` of a marked emitted IR list: the instructions without markers and, in parallel, the owner of each:
%% `pro` before the first marker, else `(vec blk idx cold-p)` (`blk = -1`: the prologue's cold tail code).
xa_be_a64_ev_split(Ir, Blk, Idx, ColdP, Seen, Clean, Owners) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> al_cons(lists:reverse(Clean), lists:reverse(Owners));
        false ->
            Ins = al_car(Ir),
            case (not (al_car(Ins) =:= 'air-mark')) of
                true -> xa_be_a64_ev_split(
                    al_cdr(Ir),
                    Blk,
                    Idx,
                    ColdP,
                    Seen,
                    al_cons(Ins, Clean),
                    al_cons(case al_truthy(Seen) of
                        true -> al_vec([Blk, Idx, ColdP]);
                        false -> pro
                    end, Owners)
                );
                false -> case (al_nth(1, Ins) =:= cold) of
                    true -> xa_be_a64_ev_split(al_cdr(Ir), -1, -1, true, true, Clean, Owners);
                    false -> case (al_nth(1, Ins) < 0) of
                        true -> xa_be_a64_ev_split(al_cdr(Ir), al_wrap((-1 - al_nth(1, Ins))), 0, ColdP, true, Clean, Owners);
                        false -> xa_be_a64_ev_split(al_cdr(Ir), Blk, al_nth(1, Ins), ColdP, true, Clean, Owners)
                    end
                end
            end
    end.

%% The emit result `em` (`(ir . cmod)`) with its evidence markers stripped when `ev-p`.
xa_be_a64_ev_strip_em(EvP, Em) ->
    case al_truthy(EvP) of
        true -> al_cons(al_car(xa_be_a64_ev_split(al_car(Em), -1, -1, nil, nil, nil, nil)), al_cdr(Em));
        false -> Em
    end.

%% Compile payload `(ir cmod meta)`, extended for a dump compile (`ev-p`) with the bound evidence text of
%% xa-be-a64-csp-bind-ev and the compiled AIR-L function (`(at bind 0)`).
xa_be_a64_ev_payload(EvP, IrList, Cmod, Meta, Bind) ->
    case al_truthy(EvP) of
        true -> [IrList, Cmod, Meta, xa_be_a64_csp_bind_ev(IrList, Bind, xa_cmod_xcmdata(Cmod)), al_at(Bind, 0)];
        false -> [IrList, Cmod, Meta]
    end.

%% Index in ev[lo, hi) of the object `eq` to `ins`, or -1.
xa_be_a64_ev_find(Ins, Ev, Lo, Hi) ->
    case (Lo >= Hi) of
        true -> -1;
        false -> case (al_at(Ev, Lo) =:= Ins) of
            true -> Lo;
            false -> xa_be_a64_ev_find(Ins, Ev, al_wrap((Lo + 1)), Hi)
        end
    end.

%% True for an AArch64 MIR op whose operands are all registers and should not be matched by shrink-wrap prefix alignment.
xa_be_a64_ev_reg_op_p(Op) ->
    member(
        Op,
        [
            'mov-rr',
            'cmp-r',
            'cmn-r',
            'tst-r',
            smulh,
            umulh,
            sdiv,
            udiv,
            madd,
            msub,
            lslv,
            lsrv,
            asrv,
            rorv,
            'fmov-dd',
            'fmov-xd',
            'fmov-dx',
            'fadd-d',
            'fsub-d',
            'fmul-d',
            'fdiv-d',
            'fcmp-d'
        ]
    ).

%% Owners `os` (a list over the final instructions `v`) with a shrink-wrapped prefix re-aligned: the code a pass moved
%% ahead of the frame push (between the stack check and the first `stp x29, x30, [sp, #-16]!`) is a register-renamed copy
%% of the start of the body, so each of its instructions takes the owner of the next emitted body instruction like it
%% (xa-be-a64-ev-same-op, from the first AIR-owned emitted instruction, 8 ahead at most; register moves, branches and
%% labels, which a pass may create or retarget, are left to the fill), unmatched ones nil.
xa_be_a64_ev_sw_prefix(V, Os, Ev, Evo) ->
    Pp = xa_be_a64_ev_push_at(V, 0, al_len(V)),
    B0 = xa_be_a64_ev_first_owned(Evo, 0, al_len(Evo)),
    case ((Pp =< 4) orelse (B0 < 0) orelse al_truthy(xa_be_a64_ev_exit_in_p(V, 4, Pp))) of
        true -> Os;
        false -> xa_be_a64_ev_sw_loop(V, Os, Ev, Evo, 0, Pp, B0, nil)
    end.

%% True when v[i, e) holds a return, trap or call (then the first frame push is no shrink-wrapped prologue but a cold
%% bridge after a frameless body).
xa_be_a64_ev_exit_in_p(V, I, E) ->
    case (I >= E) of
        true -> nil;
        false -> case al_truthy(member(al_car(al_at(V, I)), [ret, brk, bl, blr])) of
            true -> true;
            false -> xa_be_a64_ev_exit_in_p(V, al_wrap((I + 1)), E)
        end
    end.

%% Index of the first frame push `(stp-pre 29 30 31 -2)` of v[i, n), or -1.
xa_be_a64_ev_push_at(V, I, N) ->
    case (I >= N) of
        true -> -1;
        false -> case (al_at(V, I) =:= ['stp-pre', 29, 30, 31, -2]) of
            true -> I;
            false -> xa_be_a64_ev_push_at(V, al_wrap((I + 1)), N)
        end
    end.

%% Index of the first AIR-owned entry of evo[i, n), or -1.
xa_be_a64_ev_first_owned(Evo, I, N) ->
    case (I >= N) of
        true -> -1;
        false -> case al_vecp(al_at(Evo, I)) of
            true -> I;
            false -> xa_be_a64_ev_first_owned(Evo, al_wrap((I + 1)), N)
        end
    end.

%% Loop of xa-be-a64-ev-sw-prefix over the owners `os` from final index `j` (prefix end `pp`, emitted cursor `c`).
xa_be_a64_ev_sw_loop(V, Os, Ev, Evo, J, Pp, C, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((J < 4) orelse
            (J >= Pp) orelse
            al_vecp(al_car(Os)) orelse
            al_truthy(xa_be_a64_ev_br_p(al_at(V, J))) orelse
            (al_car(al_at(V, J)) =:= lbl)) of
            true -> xa_be_a64_ev_sw_loop(V, al_cdr(Os), Ev, Evo, al_wrap((J + 1)), Pp, C, al_cons(al_car(Os), Acc));
            false -> Hi = case (al_wrap((C + 12)) < al_len(Ev)) of
                true -> al_wrap((C + 12));
                false -> al_len(Ev)
            end,
            K = case al_truthy(xa_be_a64_ev_reg_op_p(al_car(al_at(V, J)))) of
                true -> -1;
                false -> xa_be_a64_ev_same_op(al_at(V, J), Ev, Evo, C, Hi)
            end,
            case (K < 0) of
                true -> xa_be_a64_ev_sw_loop(V, al_cdr(Os), Ev, Evo, al_wrap((J + 1)), Pp, C, al_cons(al_car(Os), Acc));
                false ->
                    xa_be_a64_ev_sw_loop(
                        V,
                        al_cdr(Os),
                        Ev,
                        Evo,
                        al_wrap((J + 1)),
                        Pp,
                        al_wrap((K + 1)),
                        al_cons(al_at(Evo, K), Acc)
                    )
            end
        end
    end.

%% Index of the first AIR-owned emitted instruction of ev[lo, hi) matching `ins` (exact operands after the first, or
%% for immediate-bearing ops, identical immediate tail after dst/src so shrink-wrap register renames match in order), or -1.
xa_be_a64_ev_same_op(Ins, Ev, Evo, Lo, Hi) ->
    case (Lo >= Hi) of
        true -> -1;
        false -> case (al_vecp(al_at(Evo, Lo)) andalso
            (al_car(al_at(Ev, Lo)) =:= al_car(Ins)) andalso
            (xa_list_len(al_at(Ev, Lo)) =:= xa_list_len(Ins)) andalso
            ((xa_list_len(Ins) < 3) orelse
                (al_cdr(al_cdr(al_at(Ev, Lo))) =:= al_cdr(al_cdr(Ins))) orelse
                ((xa_list_len(Ins) =:= 4) andalso
                    al_truthy(member(al_car(Ins), ['add-r', 'sub-r', 'adds-r', 'subs-r', mul, 'and-r', 'orr-r', 'eor-r']))) orelse
                ((xa_list_len(Ins) >= 4) andalso
                    al_truthy(member(
                        al_car(Ins),
                        [
                            'add-i',
                            'sub-i',
                            'adds-i',
                            'subs-i',
                            'ldur-x',
                            'ldr-x',
                            'ldur-w',
                            'ldr-w',
                            'ldur-d',
                            'ldr-d',
                            ubfm,
                            sbfm,
                            'and-bm',
                            'orr-bm',
                            'eor-bm',
                            'tst-bm'
                        ]
                    )) andalso
                    (al_cdr(al_cdr(al_cdr(al_at(Ev, Lo)))) =:= al_cdr(al_cdr(al_cdr(Ins))))))) of
            true -> Lo;
            false -> xa_be_a64_ev_same_op(Ins, Ev, Evo, al_wrap((Lo + 1)), Hi)
        end
    end.

%% Order key of an owner (`pos` maps a block id to its emitted position): 0 for the prologue, hot owners by (block
%% position, index), every cold owner after every hot one and a duplicate copy `K` keyed apart from them.
xa_be_a64_ev_key(O, Pos) ->
    case (not (is_tuple(O) andalso element(1, O) =:= al_vec)) of
        true -> 0;
        false -> case (al_truthy(xa_be_a64_ev_dup_p(O)) andalso (al_at(O, 3) =:= 0)) of
            true -> 3;
            false -> case al_truthy(xa_be_a64_ev_dup_p(O)) of
                true -> al_wrap((al_wrap((al_at(O, 3) * 2199023255552)) + xa_be_a64_ev_hot_key(O, Pos)));
                false -> case (al_at(O, 0) < 0) of
                    true -> 1099511627776;
                    false -> al_wrap((case al_truthy(al_at(O, 2)) of
    true -> 1099511627776;
    false -> 0
end + al_wrap((al_wrap((al_wrap((xa_be_a64_ev_pos_of(Pos, al_at(O, 0)) + 1)) * 65536)) + al_wrap((al_at(O, 1) + 1))))))
                end
            end
        end
    end.

%% Hot order key of the position of owner `o` (xa-be-a64-ev-key of its main owner).
xa_be_a64_ev_hot_key(O, Pos) ->
    al_wrap((al_wrap((al_wrap((xa_be_a64_ev_pos_of(Pos, al_at(O, 0)) + 1)) * 65536)) + al_wrap((al_at(O, 1) + 1)))).

%% Emitted position of block `bid` in the position map `pos` (0 when absent).
xa_be_a64_ev_pos_of(Pos, Bid) ->
    P = maps:get(Bid, Pos, nil),
    case (P =:= nil orelse P =:= []) of
        true -> 0;
        false -> P
    end.

%% Backward fill of unmatched owners over the reversed owners `rv` and instructions `ri`: each nil takes the owner of
%% the next matched instruction (`nx`), unless a label or unconditional terminator sits between them or the unmatched
%% instruction is a branch (pass glue ending a block, or a branch a pass retargeted, belongs to the code before it), in
%% which case it is left nil for xa-be-a64-ev-fill-fwd. `nl`: a label or terminator boundary was passed.
xa_be_a64_ev_fill(Rv, Ri, Nx, Nl, Acc) ->
    case (Rv =:= nil orelse Rv =:= []) of
        true -> Acc;
        false ->
            M = al_car(Rv),
            Op = al_car(al_car(Ri)),
            TermP = member(Op, [ret, brk, b, 'b-far', br]),
            O = case (not (M =:= nil orelse M =:= [])) of
                true -> M;
                false -> case (al_truthy(Nl) orelse al_truthy(TermP) orelse al_truthy(xa_be_a64_ev_br_p(al_car(Ri)))) of
                    true -> nil;
                    false -> Nx
                end
            end,
            Nl1 = case (M =:= nil orelse M =:= []) of
                true ->
                    case Nl of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (Op =:= lbl) of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> TermP end
                    end;
                false -> (Op =:= lbl)
            end,
            xa_be_a64_ev_fill(
                al_cdr(Rv),
                al_cdr(Ri),
                case (M =:= nil orelse M =:= []) of
                    true -> Nx;
                    false -> M
                end,
                Nl1,
                al_cons(O, Acc)
            )
    end.

%% True for a branch or return instruction (it ends the code of its owner).
xa_be_a64_ev_br_p(Ins) ->
    member(
        al_car(Ins),
        [
            b,
            'b-far',
            bcond,
            'bcond-far',
            cbz,
            'cbz-far',
            cbnz,
            'cbnz-far',
            tbz,
            'tbz-far',
            tbnz,
            'tbnz-far',
            ret,
            br
        ]
    ).

%% Owners `os` of the final instructions `ir` where a cold run that does not begin with a label continues the previous
%% owner (`pv`): out-of-line code a pass placed right after its hot block belongs to that block's range, on `acc`.
xa_be_a64_ev_cold_lbl(Ir, Os, Pv, Acc) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse (Os =:= nil orelse Os =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            O = al_car(Os),
            Cont = case (is_tuple(O) andalso element(1, O) =:= al_vec) of
                true ->
                    case al_truthy(al_at(O, 2)) of
                        true ->
                            ((not (O =:= Pv)) andalso
                                (not (al_car(al_car(Ir)) =:= lbl)) andalso
                                (is_tuple(Pv) andalso element(1, Pv) =:= al_vec));
                        false -> nil
                    end;
                false -> nil
            end,
            O1 = case al_truthy(Cont) of
                true -> Pv;
                false -> O
            end,
            xa_be_a64_ev_cold_lbl(al_cdr(Ir), al_cdr(Os), O1, al_cons(O1, Acc))
    end.

%% True when an unmatched stub body starting at `ir`/`os` ends in a call-free `ret` (a shrink-wrap early exit stub).
% local
xa_be_a64_ev_stub_ret_p(Ir, Os) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        (Os =:= nil orelse Os =:= []) orelse
        (not al_null(al_car(Os)))) of
        true -> nil;
        false -> case (al_car(al_car(Ir)) =:= lbl) of
            true -> nil;
            false -> case al_truthy(member(al_car(al_car(Ir)), [bl, blr])) of
                true -> nil;
                false -> case (al_car(al_car(Ir)) =:= ret) of
                    true -> true;
                    false -> case al_truthy(member(al_car(al_car(Ir)), [brk, b, 'b-far', br])) of
                        true -> nil;
                        false -> xa_be_a64_ev_stub_ret_p(al_cdr(Ir), al_cdr(Os))
                    end
                end
            end
        end
    end.

%% Owners `os` of the final instructions `ir` where code a pass rebuilt in the cold tail (an unmatched label after the
%% cold tail began, up to the next matched instruction) is the cold range of the hot owner of the branch targeting its
%% label (`bo`, xa-be-a64-ev-br-owners), else a stub of the prologue's cold owner `(vec -1 -1 t)` (such as the
%% shrink-wrap exit stubs); `cold-p`: the cold tail began, `stub`: the current stub owner, on `acc`.
xa_be_a64_ev_stubs(Ir, Os, ColdP, Stub, Acc, Bo) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse (Os =:= nil orelse Os =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            O = al_car(Os),
            LblP = (al_car(al_car(Ir)) =:= lbl),
            C1 = case ColdP of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (is_tuple(O) andalso element(1, O) =:= al_vec) of true -> al_at(O, 2); false -> nil end
            end,
            Bw = case al_truthy(LblP) of
                true -> maps:get(al_nth(1, al_car(Ir)), Bo, nil);
                false -> nil
            end,
            S1 = case (not (O =:= nil orelse O =:= [])) of
                true -> nil;
                false -> case (al_truthy(C1) andalso al_truthy(LblP)) of
                    true -> case ((is_tuple(Bw) andalso element(1, Bw) =:= al_vec) andalso
                        (not al_truthy(al_at(Bw, 2))) andalso
                        (al_at(Bw, 0) >= 0) andalso
                        (not al_truthy(xa_be_a64_ev_stub_ret_p(al_cdr(Ir), al_cdr(Os))))) of
                        true -> al_vec([al_at(Bw, 0), al_at(Bw, 1), true]);
                        false -> al_vec([-1, -1, true])
                    end;
                    false -> Stub
                end
            end,
            xa_be_a64_ev_stubs(
                al_cdr(Ir),
                al_cdr(Os),
                C1,
                S1,
                al_cons(case ((is_tuple(S1) andalso element(1, S1) =:= al_vec) andalso (O =:= nil orelse O =:= [])) of
                    true -> S1;
                    false -> O
                end, Acc),
                Bo
            )
    end.

%% Map `label -> owner` of the first branch with an AIR owner targeting each label of the final instructions `ir`.
xa_be_a64_ev_br_owners(Ir, Os, M) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse (Os =:= nil orelse Os =:= [])) of
        true -> M;
        false ->
            Ins = al_car(Ir),
            Op = al_car(Ins),
            Tg = case ((Op =:= b) orelse (Op =:= 'b-far')) of
                true -> al_nth(1, Ins);
                false -> case ((Op =:= bcond) orelse
                    (Op =:= 'bcond-far') orelse
                    (Op =:= cbz) orelse
                    (Op =:= cbnz) orelse
                    (Op =:= 'cbz-far') orelse
                    (Op =:= 'cbnz-far')) of
                    true -> al_nth(2, Ins);
                    false -> case ((Op =:= tbz) orelse (Op =:= tbnz) orelse (Op =:= 'tbz-far') orelse (Op =:= 'tbnz-far')) of
                        true -> al_nth(3, Ins);
                        false -> nil
                    end
                end
            end,
            xa_be_a64_ev_br_owners(
                al_cdr(Ir),
                al_cdr(Os),
                case ((not (Tg =:= nil orelse Tg =:= [])) andalso
                    al_vecp(al_car(Os)) andalso
                    al_null(maps:get(Tg, M, nil))) of
                    true -> al_put(M, Tg, al_car(Os));
                    false -> M
                end
            )
    end.

%% Owner vector `ov` with every machine call that no AIR call of its owner matches moved to the nearest earlier AIR call
%% of the same block it matches, or (when a stray block stole the run after a previous block's label) to the nearest
%% matching AIR call at or after the immediately preceding run's owner, from index `j`.
xa_be_a64_ev_call_own(V, Ov, Afn, FnLblMap, J, N) ->
    case (J >= N) of
        true -> Ov;
        false ->
            M = al_at(V, J),
            O = al_at(Ov, J),
            Ok = case (not ((al_car(M) =:= bl) orelse (al_car(M) =:= blr))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not (is_tuple(O) andalso element(1, O) =:= al_vec)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case al_at(O, 2) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (al_at(O, 0) < 0) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            xa_be_a64_ev_call_match_p(xa_be_a64_ev_air_ins(Afn, al_at(O, 0), al_at(O, 1)), M, nil, FnLblMap)
                                    end
                            end
                    end
            end,
            I2 = case al_truthy(Ok) of
                true -> -1;
                false -> xa_be_a64_ev_prev_call(Afn, al_at(O, 0), al_wrap((al_at(O, 1) - 1)), M, FnLblMap)
            end,
            Rs = case (I2 >= 0) of
                true -> xa_be_a64_ev_run_start(Ov, J, O);
                false -> -1
            end,
            I2Ok = case (I2 >= 0) of
                true ->
                    case (Rs =< 0) of
                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                        _ ->
                            begin
                                Po = al_at(Ov, al_wrap((Rs - 1))),
                                (not ((is_tuple(Po) andalso element(1, Po) =:= al_vec) andalso
    (not al_truthy(al_at(Po, 2))) andalso
    (al_at(Po, 0) =:= al_at(O, 0)) andalso
    (al_at(Po, 1) > I2)))
                            end
                    end;
                false -> nil
            end,
            Pb = case (al_truthy(Ok) orelse al_truthy(I2Ok)) of
                true -> nil;
                false -> xa_be_a64_ev_prev_blk_call(Ov, J, O, Afn, M, FnLblMap)
            end,
            Ov1 = case al_truthy(Ok) of
                true -> Ov;
                false -> case al_truthy(I2Ok) of
                    true -> xa_be_a64_ev_reown(Ov, J, O, al_vec([al_at(O, 0), I2, nil]));
                    false -> case (is_list(Pb) andalso Pb =/= []) of
                        true -> xa_be_a64_ev_reown_stubs(
                            V,
                            xa_be_a64_ev_reown_range(Ov, al_car(Pb), J, al_cdr(Pb)),
                            al_car(Pb),
                            J,
                            al_cdr(Pb),
                            N
                        );
                        false -> Ov
                    end
                end
            end,
            xa_be_a64_ev_call_own(V, Ov1, Afn, FnLblMap, al_wrap((J + 1)), N)
    end.

%% If the run of `o` containing user or `rt_b_*` call `m` at `j` follows (within up to 2 preceding hot runs) a hot owner
%% `po` whose block has a matching AIR call at or after `(at po 1)`, return `(rs2 . (vec bid idx nil))` so re-owning
%% `[rs2 .. j]` keeps the block contiguous; else nil.
xa_be_a64_ev_prev_blk_call(Ov, J, O, Afn, M, FnLblMap) ->
    case ((al_car(M) =:= bl) andalso
        is_list(al_nth(1, M)) andalso
        ((not al_truthy(string_eq_at(al_nth(1, M), 0, "rt_"))) orelse
            al_truthy(string_eq_at(al_nth(1, M), 0, "rt_b_")))) of
        true -> xa_be_a64_ev_prev_blk_call_k(Ov, xa_be_a64_ev_run_start(Ov, J, O), Afn, M, FnLblMap, 3);
        false -> nil
    end.

%% Walk back up to `k` preceding runs from `rs` looking for a hot owner whose block has a matching AIR call.
xa_be_a64_ev_prev_blk_call_k(Ov, Rs, Afn, M, FnLblMap, K) ->
    case ((Rs =< 0) orelse (K =< 0)) of
        true -> nil;
        false ->
            Po = al_at(Ov, al_wrap((Rs - 1))),
            case ((is_tuple(Po) andalso element(1, Po) =:= al_vec) andalso
                (not al_truthy(al_at(Po, 2))) andalso
                (not al_truthy(xa_be_a64_ev_dup_p(Po))) andalso
                (al_at(Po, 0) >= 0)) of
                true ->
                    I3 = xa_be_a64_ev_next_call(Afn, al_at(Po, 0), al_at(Po, 1), M, FnLblMap),
                    case (I3 >= 0) of
                        true -> al_cons(Rs, al_vec([al_at(Po, 0), I3, nil]));
                        false ->
                            xa_be_a64_ev_prev_blk_call_k(
                                Ov,
                                xa_be_a64_ev_run_start(Ov, al_wrap((Rs - 1)), Po),
                                Afn,
                                M,
                                FnLblMap,
                                al_wrap((K - 1))
                            )
                    end;
                false -> nil
            end
    end.

%% `ov` with owner `nw` on every index in `[lo, hi]`.
xa_be_a64_ev_reown_range(Ov, Lo, Hi, Nw) ->
    case (Lo > Hi) of
        true -> Ov;
        false -> xa_be_a64_ev_reown_range(al_put(Ov, Lo, Nw), al_wrap((Lo + 1)), Hi, Nw)
    end.

%% After re-owning v[lo, hi] to hot owner `nw`, re-own any cold trap stub whose entry label is targeted by a branch in
%% v[lo, hi] to `(vec (at nw 0) (at nw 1) t)` so the stub remains owned by its entering hot range.
xa_be_a64_ev_reown_stubs(V, Ov, Lo, Hi, Nw, N) ->
    case (Lo > Hi) of
        true -> Ov;
        false ->
            Tg = xa_be_a64_ev_br_tgt(al_at(V, Lo)),
            xa_be_a64_ev_reown_stubs(
                V,
                case (Tg =:= nil orelse Tg =:= []) of
                    true -> Ov;
                    false -> xa_be_a64_ev_reown_stub_lbl(V, Ov, Tg, al_vec([al_at(Nw, 0), al_at(Nw, 1), true]), 0, N)
                end,
                al_wrap((Lo + 1)),
                Hi,
                Nw,
                N
            )
    end.

%% If `(lbl tg)` at index `i` starts a cold run in `ov`, re-own that cold run to `cnw`.
xa_be_a64_ev_reown_stub_lbl(V, Ov, Tg, Cnw, I, N) ->
    case (I >= N) of
        true -> Ov;
        false -> case ((al_car(al_at(V, I)) =:= lbl) andalso (al_nth(1, al_at(V, I)) =:= Tg)) of
            true -> O = al_at(Ov, I),
            case ((is_tuple(O) andalso element(1, O) =:= al_vec) andalso al_truthy(al_at(O, 2))) of
                true -> xa_be_a64_ev_reown_range(Ov, I, al_wrap((xa_be_a64_ev_same_run(Ov, I, N, O) - 1)), Cnw);
                false -> Ov
            end;
            false -> xa_be_a64_ev_reown_stub_lbl(V, Ov, Tg, Cnw, al_wrap((I + 1)), N)
        end
    end.

%% First index of the contiguous run of owner `o` ending at or after `j`.
xa_be_a64_ev_run_start(Ov, J, O) ->
    case ((J =< 0) orelse (not (al_at(Ov, al_wrap((J - 1))) =:= O))) of
        true -> J;
        false -> xa_be_a64_ev_run_start(Ov, al_wrap((J - 1)), O)
    end.

%% Index of the first AIR call at or after `i` in block `bid` matching machine call `m`, or -1.
xa_be_a64_ev_next_call(Afn, Bid, I, M, FnLblMap) ->
    Ni = xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(Afn), Bid))),
    case (I >= Ni) of
        true -> -1;
        false -> case al_truthy(xa_be_a64_ev_call_match_p(xa_be_a64_ev_air_ins(Afn, Bid, I), M, nil, FnLblMap)) of
            true -> I;
            false -> xa_be_a64_ev_next_call(Afn, Bid, al_wrap((I + 1)), M, FnLblMap)
        end
    end.

%% Index of the nearest AIR call at or before `i` in block `bid` matching machine call `m`, or -1.
xa_be_a64_ev_prev_call(Afn, Bid, I, M, FnLblMap) ->
    case (I < 0) of
        true -> -1;
        false -> case al_truthy(xa_be_a64_ev_call_match_p(xa_be_a64_ev_air_ins(Afn, Bid, I), M, nil, FnLblMap)) of
            true -> I;
            false -> xa_be_a64_ev_prev_call(Afn, Bid, al_wrap((I - 1)), M, FnLblMap)
        end
    end.

%% `ov` with owner `nw` on index `j` and on every earlier index of the same run (owner `o`).
xa_be_a64_ev_reown(Ov, J, O, Nw) ->
    case ((J < 0) orelse (not (al_at(Ov, J) =:= O))) of
        true -> Ov;
        false -> xa_be_a64_ev_reown(al_put(Ov, J, Nw), al_wrap((J - 1)), O, Nw)
    end.

%% Map `block label -> bid` of the blocks of the emitted order `ord` (labels `lm`, xa-be-a64-block-label).
xa_be_a64_ev_blk_lbls(Lm, Ord, M) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> M;
        false ->
            xa_be_a64_ev_blk_lbls(
                Lm,
                al_cdr(Ord),
                al_put(M, xa_be_a64_block_label(Lm, al_car(Ord)), al_car(Ord))
            )
    end.

%% Owners `os` of the final instructions `ir` with every block label forced to the first instruction of its AIR block
%% (a pass may rebuild a label object, but its name keeps the block), on `acc`.
xa_be_a64_ev_force_lbls(Ir, Os, BlM, Acc) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse (Os =:= nil orelse Os =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Ir),
            Bid = case (al_car(Ins) =:= lbl) of
                true -> maps:get(al_nth(1, Ins), BlM, nil);
                false -> nil
            end,
            xa_be_a64_ev_force_lbls(
                al_cdr(Ir),
                al_cdr(Os),
                BlM,
                al_cons(case (Bid =:= nil orelse Bid =:= []) of
                    true -> al_car(Os);
                    false -> al_vec([Bid, 0, nil])
                end, Acc)
            )
    end.

%% Owners `os` with every prologue owner after the first AIR owner cleared (prologue code a pass moved into a block, such
%% as a cold-call bridge frame, belongs to the code it now precedes), on `acc` (`seen`: an AIR owner was passed).
xa_be_a64_ev_late_pro(Os, Seen, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false ->
            O = al_car(Os),
            xa_be_a64_ev_late_pro(
                al_cdr(Os),
                case Seen of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (is_tuple(O) andalso element(1, O) =:= al_vec)
                end,
                al_cons(case (al_truthy(Seen) andalso (O =:= pro)) of
                    true -> nil;
                    false -> O
                end, Acc)
            )
    end.

%% Forward fill of the owners xa-be-a64-ev-fill left nil with the previous owner (`pv`), on `acc`.
xa_be_a64_ev_fill_fwd(Os, Pv, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false ->
            O = case al_null(al_car(Os)) of
                true -> Pv;
                false -> al_car(Os)
            end,
            xa_be_a64_ev_fill_fwd(al_cdr(Os), O, al_cons(O, Acc))
    end.

%% Forward repair of the owners `os` so each block's hot ranges come in instruction order and form one group (cold
%% ranges may sit between them or between blocks, one per owner): a prologue owner after the body began, an earlier
%% instruction of the current hot block (`hc`), an owner of a closed block or cold owner takes the current owner `cur`
%% (`closed`: closed block ids and cold owner keys), on `acc`.
xa_be_a64_ev_mono(Os, Pos, Cur, Hc, Closed, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_be_a64_ev_dup_p(al_car(Os))) of
            true -> xa_be_a64_ev_mono(
                al_cdr(Os),
                Pos,
                case (is_tuple(Cur) andalso element(1, Cur) =:= al_vec) of
                    true -> al_vec([-1, -1, nil, 0]);
                    false -> Cur
                end,
                Hc,
                case ((is_tuple(Cur) andalso element(1, Cur) =:= al_vec) andalso al_truthy(al_at(Cur, 2))) of
                    true -> al_put(Closed, xa_be_a64_ev_key(Cur, Pos), true);
                    false -> Closed
                end,
                al_cons(al_car(Os), Acc)
            );
            false -> O = al_car(Os),
            Ok = case (not (is_tuple(O) andalso element(1, O) =:= al_vec)) of
                true -> (not (is_tuple(Cur) andalso element(1, Cur) =:= al_vec));
                false -> case al_truthy(al_at(O, 2)) of
                    true -> ((al_at(O, 0) < 0) orelse
                        (O =:= Cur) orelse
                        (not maps:is_key(xa_be_a64_ev_key(O, Pos), Closed)));
                    false -> case ((is_tuple(Cur) andalso element(1, Cur) =:= al_vec) andalso al_truthy(al_at(Cur, 2))) of
                        true -> nil;
                        false -> case (not (is_tuple(Hc) andalso element(1, Hc) =:= al_vec)) of
                            true -> (not maps:is_key(al_at(O, 0), Closed));
                            false -> case (al_at(O, 0) =:= al_at(Hc, 0)) of
                                true -> case (Cur =:= Hc) of
                                    true -> (al_at(O, 1) >= al_at(Hc, 1));
                                    false -> (al_at(O, 1) > al_at(Hc, 1))
                                end;
                                false -> (not maps:is_key(al_at(O, 0), Closed))
                            end
                        end
                    end
                end
            end,
            O1 = case al_truthy(Ok) of
                true -> O;
                false -> Cur
            end,
            C1 = case (al_truthy(Ok) andalso
                (is_tuple(Cur) andalso element(1, Cur) =:= al_vec) andalso
                al_truthy(al_at(Cur, 2)) andalso
                (not (O =:= Cur))) of
                true -> al_put(Closed, xa_be_a64_ev_key(Cur, Pos), true);
                false -> Closed
            end,
            C2 = case (al_truthy(Ok) andalso
                (is_tuple(O) andalso element(1, O) =:= al_vec) andalso
                (not al_truthy(al_at(O, 2))) andalso
                (is_tuple(Hc) andalso element(1, Hc) =:= al_vec) andalso
                (not (al_at(O, 0) =:= al_at(Hc, 0)))) of
                true -> al_put(C1, al_at(Hc, 0), true);
                false -> C1
            end,
            xa_be_a64_ev_mono(
                al_cdr(Os),
                Pos,
                O1,
                case (al_truthy(Ok) andalso
                    (is_tuple(O) andalso element(1, O) =:= al_vec) andalso
                    (not al_truthy(al_at(O, 2)))) of
                    true -> O;
                    false -> Hc
                end,
                C2,
                al_cons(O1, Acc)
            )
        end
    end.

%% True for a duplicate owner `(vec bid idx nil K)` (copy `K` of a hot instruction's code, xa-be-a64-ev-mark-dups).
xa_be_a64_ev_dup_p(O) ->
    ((is_tuple(O) andalso element(1, O) =:= al_vec) andalso (al_len(O) =:= 4)).

%% Owners `os` of the final instructions `ir` with the code a pass copied marked as duplicates: the runs of each hot AIR
%% position (maximal stretches of its instructions with no other position's code between, labels aside) are found
%% (xa-be-a64-ev-pos-runs); the main run is the one holding a call, else the one best placed among its block's
%% neighbours (xa-be-a64-ev-run-score), else the first; every other run without a call becomes copy `K` (`(vec bid
%% idx nil K)`, K counting from 1 in machine order).
xa_be_a64_ev_mark_dups(Ir, Os) ->
    Ov = xa_air_list_to_vec(Os),
    Iv = xa_air_list_to_vec(Ir),
    Pp = xa_be_a64_ev_sw_push(Iv),
    Rs = xa_be_a64_ev_pos_runs(Iv, Ov, 0, al_len(Ov), nil, -1, #{}),
    Mains = al_map_fold(fun(M, K, Runs) -> al_put(M, K, xa_be_a64_ev_main_run(Iv, Ov, xa_be_a64_ev_after_runs(Runs, Pp, Runs))) end, #{}, Rs),
    xa_be_a64_ev_dup_apply(Iv, Ov, 0, al_len(Ov), Rs, Mains, #{}, nil, Pp).

%% Index of the frame push of a shrink-wrapped prefix (the first `stp x29, x30, [sp, #-16]!` past the entry stack check
%% that no label precedes: the prefix falls into it), or -1 (a push at the entry, or only trap-stub pushes).
xa_be_a64_ev_sw_push(Iv) ->
    P = xa_be_a64_ev_push_at(Iv, 0, al_len(Iv)),
    case al_truthy(xa_be_a64_ev_sw_join_p(Iv, P, al_len(Iv))) of
        true -> P;
        false -> -1
    end.

%% True when a call, trap or return comes in v[j, n) before any label or branch (the push opens a trap stub or an
%% out-of-line call frame, no shrink-wrapped body).
xa_be_a64_ev_stub_after_p(Iv, J, N) ->
    case (J >= N) of
        true -> true;
        false -> case al_truthy(member(al_car(al_at(Iv, J)), [bl, blr, brk, ret])) of
            true -> true;
            false -> case ((al_car(al_at(Iv, J)) =:= lbl) orelse al_truthy(xa_be_a64_ev_br_p(al_at(Iv, J)))) of
                true -> nil;
                false -> xa_be_a64_ev_stub_after_p(Iv, al_wrap((J + 1)), N)
            end
        end
    end.

%% The runs of `runs` starting after the shrink-wrap push `pp` (the loop or body copy is the main one), else `dflt`.
xa_be_a64_ev_after_runs(Runs, Pp, Dflt) ->
    A = xa_be_a64_ev_runs_after(Runs, Pp, nil),
    case ((Pp < 0) orelse (A =:= nil orelse A =:= [])) of
        true -> Dflt;
        false -> A
    end.

%% The runs of `runs` starting after `pp`, on `acc` (in order).
xa_be_a64_ev_runs_after(Runs, Pp, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(al_car(Runs)) > Pp) of
            true -> xa_be_a64_ev_runs_after(al_cdr(Runs), Pp, al_cons(al_car(Runs), Acc));
            false -> xa_be_a64_ev_runs_after(al_cdr(Runs), Pp, Acc)
        end
    end.

%% Hot AIR position key `(bid . idx)` of owner `o`, or nil.
xa_be_a64_ev_pos_key(O) ->
    case ((is_tuple(O) andalso element(1, O) =:= al_vec) andalso
        (al_len(O) =:= 3) andalso
        (not al_truthy(al_at(O, 2))) andalso
        (al_at(O, 0) >= 0)) of
        true -> al_cons(al_at(O, 0), al_at(O, 1));
        false -> nil
    end.

%% Map `key -> ((start . end) ...)` (machine order) of the runs of every hot position over ov[j, n) (`cur` the open
%% run's key, `s` its start).
xa_be_a64_ev_pos_runs(Iv, Ov, J, N, Cur, S, M) ->
    case (J >= N) of
        true -> xa_be_a64_ev_run_close(M, Cur, S, N);
        false ->
            K = case (al_car(al_at(Iv, J)) =:= lbl) of
                true -> skip;
                false -> xa_be_a64_ev_pos_key(al_at(Ov, J))
            end,
            case (K =:= skip) of
                true -> xa_be_a64_ev_pos_runs(Iv, Ov, al_wrap((J + 1)), N, Cur, S, M);
                false -> case (K =:= Cur) of
                    true -> xa_be_a64_ev_pos_runs(Iv, Ov, al_wrap((J + 1)), N, Cur, S, M);
                    false -> xa_be_a64_ev_pos_runs(Iv, Ov, al_wrap((J + 1)), N, K, J, xa_be_a64_ev_run_close(M, Cur, S, J))
                end
            end
    end.

%% `m` with the run `(s . e)` of key `k` appended (no run when `k` is nil).
xa_be_a64_ev_run_close(M, K, S, E) ->
    case ((K =:= nil orelse K =:= []) orelse (S < 0)) of
        true -> M;
        false ->
            al_put(M, K, (case maps:is_key(K, M) of
    true -> maps:get(K, M, nil);
    false -> nil
end ++ [al_cons(S, E)]))
    end.

%% Main run of a position among its runs `runs`: the first holding a call, else the first of the highest
%% xa-be-a64-ev-run-score.
xa_be_a64_ev_main_run(Iv, Ov, Runs) ->
    C = xa_be_a64_ev_call_run(Iv, Runs),
    case (is_list(C) andalso C =/= []) of
        true -> C;
        false -> xa_be_a64_ev_best_run(Iv, Ov, Runs, nil, -1)
    end.

%% First run of `runs` holding a call, or nil.
xa_be_a64_ev_call_run(Iv, Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_a64_ev_has_call_p(Iv, al_car(al_car(Runs)), al_cdr(al_car(Runs)))) of
            true -> al_car(Runs);
            false -> xa_be_a64_ev_call_run(Iv, al_cdr(Runs))
        end
    end.

%% First run of the highest score in `runs` (best `b` of score `bs` so far).
xa_be_a64_ev_best_run(Iv, Ov, Runs, B, Bs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> B;
        false ->
            Sc = xa_be_a64_ev_run_score(Iv, Ov, al_car(Runs)),
            case (Sc > Bs) of
                true -> xa_be_a64_ev_best_run(Iv, Ov, al_cdr(Runs), al_car(Runs), Sc);
                false -> xa_be_a64_ev_best_run(Iv, Ov, al_cdr(Runs), B, Bs)
            end
    end.

%% Placement score of the run `r` = `(s . e)` of position `(bid, idx)`: one for the owned instruction before it (labels
%% aside) of the same block at a position not after it, one for the one after it of the same block at a position not
%% before it.
xa_be_a64_ev_run_score(Iv, Ov, R) ->
    O = al_at(Ov, al_car(R)),
    P = xa_be_a64_ev_prev_owned(Iv, Ov, al_wrap((al_car(R) - 1))),
    X = xa_be_a64_ev_next_owned(Iv, Ov, al_cdr(R), al_len(Ov)),
    al_wrap((case ((is_tuple(P) andalso element(1, P) =:= al_vec) andalso
    (al_at(P, 0) =:= al_at(O, 0)) andalso
    (al_at(P, 1) =< al_at(O, 1))) of
    true -> 1;
    false -> 0
end + case ((is_tuple(X) andalso element(1, X) =:= al_vec) andalso
    (al_at(X, 0) =:= al_at(O, 0)) andalso
    (al_at(X, 1) >= al_at(O, 1))) of
    true -> 1;
    false -> 0
end)).

%% Owner of the last hot-owned non-label instruction of ov[0, j], or nil.
xa_be_a64_ev_prev_owned(Iv, Ov, J) ->
    case (J < 0) of
        true -> nil;
        false -> case ((not (al_car(al_at(Iv, J)) =:= lbl)) andalso al_pairp(xa_be_a64_ev_pos_key(al_at(Ov, J)))) of
            true -> al_at(Ov, J);
            false -> xa_be_a64_ev_prev_owned(Iv, Ov, al_wrap((J - 1)))
        end
    end.

%% Owner of the first hot-owned non-label instruction of ov[j, n), or nil.
xa_be_a64_ev_next_owned(Iv, Ov, J, N) ->
    case (J >= N) of
        true -> nil;
        false -> case ((not (al_car(al_at(Iv, J)) =:= lbl)) andalso al_pairp(xa_be_a64_ev_pos_key(al_at(Ov, J)))) of
            true -> al_at(Ov, J);
            false -> xa_be_a64_ev_next_owned(Iv, Ov, al_wrap((J + 1)), N)
        end
    end.

%% Owners ov[j, n) on `acc` reversed with every run of a position other than its main one (`mains`) and without a call
%% marked as copy `K` (`kd`: copies so far per position; a label inside a run keeps its owner); the copy of body code a
%% shrink-wrapped prefix runs before the frame push at `pp` is a duplicate whatever precedes it.
xa_be_a64_ev_dup_apply(Iv, Ov, J, N, Rs, Mains, Kd, Acc, Pp) ->
    case (J >= N) of
        true -> lists:reverse(Acc);
        false ->
            O = al_at(Ov, J),
            K = xa_be_a64_ev_pos_key(O),
            R = case (K =:= nil orelse K =:= []) of
                true -> nil;
                false -> xa_be_a64_ev_run_of_idx(maps:get(K, Rs, nil), J)
            end,
            Pre = ((Pp >= 0) andalso (is_list(R) andalso R =/= []) andalso (al_car(R) < Pp)),
            Cand = case (is_list(R) andalso R =/= []) of
                true ->
                    case (not (R =:= maps:get(K, Mains, nil))) of
                        true ->
                            case (not (al_car(al_at(Iv, J)) =:= lbl)) of
                                true ->
                                    case (al_truthy(Pre) orelse
                                        (not al_truthy(xa_be_a64_ev_pro_before_p(Iv, Ov, al_wrap((al_car(R) - 1)))))) of
                                        true ->
                                            case (not al_truthy(xa_be_a64_ev_has_call_p(Iv, al_car(R), al_cdr(R)))) of
                                                true ->
                                                    xa_be_a64_ev_copy_like_p(Iv, al_car(R), al_cdr(R), maps:get(K, Mains, nil));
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
            Pz = case al_truthy(Cand) of
                true -> xa_be_a64_ev_prev_owned(Iv, Ov, al_wrap((al_car(R) - 1)));
                false -> nil
            end,
            Nz = case al_truthy(Cand) of
                true -> xa_be_a64_ev_next_owned(Iv, Ov, al_cdr(R), N);
                false -> nil
            end,
            Lo = case (al_truthy(Cand) andalso
                (al_car(R) > 0) andalso
                (al_car(al_at(Iv, al_wrap((al_car(R) - 1)))) =:= lbl)) of
                true -> al_at(Ov, al_wrap((al_car(R) - 1)));
                false -> nil
            end,
            Lb = case al_truthy(Cand) of
                true ->
                    ((is_tuple(Lo) andalso element(1, Lo) =:= al_vec) andalso
                        (is_tuple(Nz) andalso element(1, Nz) =:= al_vec) andalso
                        (al_at(Lo, 0) =:= al_at(Nz, 0)) andalso
                        (not al_truthy(xa_be_a64_ev_dup_p(Nz))));
                false -> nil
            end,
            Stray = case (not al_truthy(Pre)) of
                true ->
                    case Lb of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(Cand) of
                                true ->
                                    ((is_tuple(Pz) andalso element(1, Pz) =:= al_vec) andalso (Pz =:= Nz));
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            Dup = case al_truthy(Cand) of true -> (not al_truthy(Stray)); false -> nil end,
            FirstP = case al_truthy(Dup) of true -> (J =:= xa_be_a64_ev_run_first(Iv, al_car(R))); false -> nil end,
            Kk = case al_truthy(Dup) of
                true ->
                    case al_truthy(FirstP) of
                        true ->
                            al_wrap((case maps:is_key(K, Kd) of
    true -> maps:get(K, Kd, nil);
    false -> 0
end + 1));
                        false -> maps:get(K, Kd, nil)
                    end;
                false -> 0
            end,
            xa_be_a64_ev_dup_apply(
                Iv,
                Ov,
                al_wrap((J + 1)),
                N,
                Rs,
                Mains,
                case al_truthy(FirstP) of
                    true -> al_put(Kd, K, Kk);
                    false -> Kd
                end,
                al_cons(case al_truthy(Dup) of
                    true -> al_vec([al_at(O, 0), al_at(O, 1), nil, Kk]);
                    false -> case al_truthy(Stray) of
                        true -> case al_truthy(Lb) of
                            true -> Lo;
                            false -> Pz
                        end;
                        false -> O
                    end
                end, Acc),
                Pp
            )
    end.

%% True when the opcodes of v[s, e) but labels, branches and register moves are, in order, those the main run `m` =
%% `(ms . me)` starts with, and some computation is copied when the run branches (the shape alien-ir-verify demands of a
%% duplicate range: a copy of the start of its position's code; frame pushes or glue a pass attached are no copy).
xa_be_a64_ev_copy_like_p(Iv, S, E, M) ->
    D = xa_be_a64_ev_ops_of(Iv, S, E, nil),
    case (is_list(M) andalso M =/= []) of
        true ->
            case al_truthy(xa_be_a64_ev_ops_prefix_p(
                lists:reverse(D),
                lists:reverse(xa_be_a64_ev_ops_of(Iv, al_car(M), al_cdr(M), nil))
            )) of
                true ->
                    ((is_list(D) andalso D =/= []) orelse (not al_truthy(xa_be_a64_ev_br_in_p(Iv, S, E))));
                false -> nil
            end;
        false -> nil
    end.

%% Opcodes of v[s, e) but labels, branches and register moves, reversed on `acc`.
xa_be_a64_ev_ops_of(Iv, S, E, Acc) ->
    case (S >= E) of
        true -> Acc;
        false -> case (al_truthy(member(al_car(al_at(Iv, S)), [lbl, 'mov-rr', 'fmov-dd'])) orelse
            al_truthy(xa_be_a64_ev_br_p(al_at(Iv, S)))) of
            true -> xa_be_a64_ev_ops_of(Iv, al_wrap((S + 1)), E, Acc);
            false -> xa_be_a64_ev_ops_of(Iv, al_wrap((S + 1)), E, al_cons(al_car(al_at(Iv, S)), Acc))
        end
    end.

%% True when list `a` is a prefix of list `b`.
xa_be_a64_ev_ops_prefix_p(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> true;
        false -> case (B =:= nil orelse B =:= []) of
            true -> nil;
            false -> case (al_car(A) =:= al_car(B)) of
                true -> xa_be_a64_ev_ops_prefix_p(al_cdr(A), al_cdr(B));
                false -> nil
            end
        end
    end.

%% True when v[s, e) holds a branch.
xa_be_a64_ev_br_in_p(Iv, S, E) ->
    case (S >= E) of
        true -> nil;
        false -> case al_truthy(xa_be_a64_ev_br_p(al_at(Iv, S))) of
            true -> true;
            false -> xa_be_a64_ev_br_in_p(Iv, al_wrap((S + 1)), E)
        end
    end.

%% First index of iv[s, e) with opcode `op`, or -1.
xa_be_a64_own_op_in(Iv, Op, S, E) ->
    case (S >= E) of
        true -> -1;
        false -> case (al_car(al_at(Iv, S)) =:= Op) of
            true -> S;
            false -> xa_be_a64_own_op_in(Iv, Op, al_wrap((S + 1)), E)
        end
    end.

%% Owners `ds` (marked by xa-be-a64-ev-mark-dups) with each duplicate extended over the unowned branches right after
%% it (`ms`: the owners before marking; no label between: the branches a pass appended to its copy), on `acc` (`pd`: the
%% duplicate the open copy continues).
xa_be_a64_ev_dup_ext(Ir, Ds, Ms, Pd, Acc) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse (Ds =:= nil orelse Ds =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ds),
            Ext = case (D =:= nil orelse D =:= []) of
                true ->
                    case al_null(al_car(Ms)) of
                        true ->
                            case (is_tuple(Pd) andalso element(1, Pd) =:= al_vec) of
                                true ->
                                    xa_be_a64_ev_br_p(al_car(Ir));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            O = case al_truthy(Ext) of
                true -> Pd;
                false -> D
            end,
            xa_be_a64_ev_dup_ext(
                al_cdr(Ir),
                al_cdr(Ds),
                al_cdr(Ms),
                case al_truthy(xa_be_a64_ev_dup_p(D)) of
                    true -> D;
                    false -> case al_truthy(Ext) of
                        true -> Pd;
                        false -> nil
                    end
                end,
                al_cons(O, Acc)
            )
    end.

%% The final owners (a list): the baseline tiling `bv` (filled and made monotone without duplicates) with each
%% duplicate run of `dv` laid over it where it does not split one position's range of `bv` (the owner of `bv` right
%% before it and the next owner after it, labels aside, differ: the copy sits between two positions' code, not inside
%% one), from index `j`.
xa_be_a64_ev_dup_overlay(Iv, Bv, Dv, J, N, Acc, Pp) ->
    case (J >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> case (not al_truthy(xa_be_a64_ev_dup_p(al_at(Dv, J)))) of
            true -> xa_be_a64_ev_dup_overlay(Iv, Bv, Dv, al_wrap((J + 1)), N, al_cons(al_at(Bv, J), Acc), Pp);
            false -> E = xa_be_a64_ev_same_run(Dv, J, N, al_at(Dv, J)),
            B0 = case (J > 0) of
                true -> al_at(Bv, al_wrap((J - 1)));
                false -> nil
            end,
            B1 = case (E < N) of
                true -> al_at(Bv, E);
                false -> nil
            end,
            D = al_at(Dv, J),
            Mf = xa_be_a64_ev_owner_at(Bv, al_vec([al_at(D, 0), al_at(D, 1), nil]), 0, N),
            Ok = case (not (B0 =:= B1)) of
                true ->
                    case (Mf >= 0) of
                        true ->
                            xa_be_a64_ev_copy_like_p(Iv, J, E, al_cons(Mf, xa_be_a64_ev_same_run(Bv, Mf, N, al_at(Bv, Mf))));
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_a64_ev_dup_overlay(
                Iv,
                Bv,
                Dv,
                E,
                N,
                xa_be_a64_ev_push_range(
                    case al_truthy(Ok) of
                        true -> Dv;
                        false -> Bv
                    end,
                    J,
                    E,
                    Acc
                ),
                Pp
            )
        end
    end.

%% Final owners `ov` from index `j` with every duplicate run whose code is no copy of the start of its position's main
%% range (xa-be-a64-ev-copy-like-p against the final tiling) given to the code before it (`pv`: the last owner that is no
%% duplicate), as a vector.
xa_be_a64_ev_dup_check(Iv, Ov, J, N, Acc) ->
    case (J >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> case (not al_truthy(xa_be_a64_ev_dup_p(al_at(Ov, J)))) of
            true -> xa_be_a64_ev_dup_check(Iv, Ov, al_wrap((J + 1)), N, al_cons(al_at(Ov, J), Acc));
            false -> case (al_at(al_at(Ov, J), 3) =:= 0) of
                true -> xa_be_a64_ev_dup_check(Iv, Ov, al_wrap((J + 1)), N, al_cons(al_at(Ov, J), Acc));
                false -> D = al_at(Ov, J),
                E = xa_be_a64_ev_same_run(Ov, J, N, D),
                Mf = xa_be_a64_ev_owner_at(Ov, al_vec([al_at(D, 0), al_at(D, 1), nil]), 0, N),
                Ok = case (Mf >= 0) of
                    true ->
                        xa_be_a64_ev_copy_like_p(Iv, J, E, al_cons(Mf, xa_be_a64_ev_same_run(Ov, Mf, N, al_at(Ov, Mf))));
                    false -> nil
                end,
                Pv = case (Acc =:= nil orelse Acc =:= []) of
                    true -> pro;
                    false -> case al_truthy(xa_be_a64_ev_dup_p(al_car(Acc))) of
                        true -> al_vec([-1, -1, nil, 0]);
                        false -> al_car(Acc)
                    end
                end,
                xa_be_a64_ev_dup_check(
                    Iv,
                    Ov,
                    E,
                    N,
                    case al_truthy(Ok) of
                        true -> xa_be_a64_ev_push_range(Ov, J, E, Acc);
                        false -> xa_be_a64_ev_reps(al_wrap((E - J)), Pv, Acc)
                    end
                )
            end
        end
    end.

%% First index of ov[j, n) owned by `o` (`equal`), or -1.
xa_be_a64_ev_owner_at(Ov, O, J, N) ->
    case (J >= N) of
        true -> -1;
        false -> case (al_at(Ov, J) =:= O) of
            true -> J;
            false -> xa_be_a64_ev_owner_at(Ov, O, al_wrap((J + 1)), N)
        end
    end.

%% Final owner vector of the instructions `v` (list `ir`) from the pre-fill owners `os` (`pos`: emitted block
%% positions): unowned glue filled, the hot tiling made monotone, copied code marked as duplicates
%% (xa-be-a64-ev-mark-dups, laid over the tiling by xa-be-a64-ev-dup-overlay). With a shrink-wrapped prefix (frame push
%% at `pp`, prologue region to `re`) the prefix, whose code of a position also met in the body is a duplicate, the
%% prologue region `(pro)` and the body are bound apart, the prefix and the body each made monotone on its own.
xa_be_a64_ev_final_owners(V, Ir, Os, Pos) ->
    N = al_len(V),
    Mv = xa_air_list_to_vec(Os),
    Pp = xa_be_a64_ev_sw_push(V),
    Re = case (Pp < 0) of
        true -> 0;
        false -> xa_be_a64_ev_region_end(V, Mv, Pp, N)
    end,
    Os1 = case (Pp < 0) of
        true -> Os;
        false -> xa_be_a64_ev_prefix_twins(V, Mv, 0, Pp, Re, N, nil)
    end,
    F1l = xa_be_a64_ev_fill_fwd(
        xa_be_a64_ev_fill(lists:reverse(Os1), lists:reverse(Ir), nil, nil, nil),
        pro,
        nil
    ),
    F1 = xa_air_list_to_vec(F1l),
    Dv = xa_air_list_to_vec(xa_be_a64_ev_dup_ext(Ir, xa_be_a64_ev_mark_dups(Ir, Os), Os, nil, nil)),
    Bv = xa_air_list_to_vec(
        xa_append_fast(
            xa_be_a64_ev_nils(Re, nil),
            xa_be_a64_ev_cold_lbl(
                xa_be_a64_ev_drop(Ir, Re),
                xa_be_a64_ev_mono(xa_be_a64_ev_drop(F1l, Re), Pos, pro, nil, #{}, nil),
                pro,
                nil
            )
        )
    ),
    Body = xa_be_a64_ev_dup_overlay(V, Bv, Dv, Re, N, nil, -1),
    Ov0 = xa_be_a64_ev_dup_check(
        V,
        case (Pp < 0) of
            true -> Body;
            false ->
                xa_air_list_to_vec(
                    xa_append_fast(
                        xa_be_a64_ev_mono(
                            xa_be_a64_ev_prefix_dups(
                                V,
                                F1,
                                xa_air_list_to_vec(Os1),
                                0,
                                Pp,
                                xa_be_a64_ev_hot_keys(V, F1, Re, N, #{}),
                                xa_be_a64_ev_hot_blks(Body, 0, al_len(Body), #{}),
                                #{},
                                nil
                            ),
                            Pos,
                            pro,
                            nil,
                            #{},
                            nil
                        ),
                        xa_append_fast(
                            xa_be_a64_ev_reps(al_wrap((Re - Pp)), al_vec([-1, -1, nil, 0]), nil),
                            lists:reverse(xa_be_a64_ev_push_range(Body, 0, al_len(Body), nil))
                        )
                    )
                )
        end,
        0,
        N,
        nil
    ),
    xa_be_a64_ev_fix_cold_owners(
        V,
        Ov0,
        0,
        N,
        xa_be_a64_ev_cold_set(Ov0, 0, N, #{}),
        xa_be_a64_ev_hot_br_map(V, Ov0, 0, N, #{}),
        nil
    ).

%% Set of `(bid . idx)` keys that currently own a cold range in `ov`.
xa_be_a64_ev_cold_set(Ov, J, N, M) ->
    case (J >= N) of
        true -> M;
        false ->
            O = al_at(Ov, J),
            xa_be_a64_ev_cold_set(
                Ov,
                al_wrap((J + 1)),
                N,
                case ((is_tuple(O) andalso element(1, O) =:= al_vec) andalso
                    al_truthy(al_at(O, 2)) andalso
                    (al_at(O, 0) >= 0)) of
                    true -> al_put(M, al_cons(al_at(O, 0), al_at(O, 1)), true);
                    false -> M
                end
            )
    end.

%% Branch target label of instruction `ins`, or nil.
xa_be_a64_ev_br_tgt(Ins) ->
    Op = al_car(Ins),
    case ((Op =:= b) orelse (Op =:= 'b-far')) of
        true -> al_nth(1, Ins);
        false -> case ((Op =:= bcond) orelse
            (Op =:= 'bcond-far') orelse
            (Op =:= cbz) orelse
            (Op =:= cbnz) orelse
            (Op =:= 'cbz-far') orelse
            (Op =:= 'cbnz-far')) of
            true -> al_nth(2, Ins);
            false -> case ((Op =:= tbz) orelse (Op =:= tbnz) orelse (Op =:= 'tbz-far') orelse (Op =:= 'tbnz-far')) of
                true -> al_nth(3, Ins);
                false -> nil
            end
        end
    end.

%% Map `lbl -> list of owners` in `ov` that branch to `lbl` (hot, cold, duplicate, or `pro`), built in one O(N) pass.
xa_be_a64_ev_hot_br_map(V, Ov, J, N, M) ->
    case (J >= N) of
        true -> M;
        false ->
            Tg = xa_be_a64_ev_br_tgt(al_at(V, J)),
            xa_be_a64_ev_hot_br_map(
                V,
                Ov,
                al_wrap((J + 1)),
                N,
                case (Tg =:= nil orelse Tg =:= []) of
                    true -> M;
                    false -> al_put(M, Tg, al_cons(al_at(Ov, J), maps:get(Tg, M, nil)))
                end
            )
    end.

%% True when owner list `os` contains hot AIR owner `(bid, idx)`.
xa_be_a64_ev_owners_has_p(Os, Bid, Idx) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            O = al_car(Os),
            ((is_tuple(O) andalso element(1, O) =:= al_vec) andalso
                (not al_truthy(al_at(O, 2))) andalso
                (not al_truthy(xa_be_a64_ev_dup_p(O))) andalso
                (al_at(O, 0) =:= Bid) andalso
                (al_at(O, 1) =:= Idx))
        end) of
            true -> true;
            false -> xa_be_a64_ev_owners_has_p(al_cdr(Os), Bid, Idx)
        end
    end.

%% True when every entrant in `os` belongs to hot or cold `(bid, idx)` (never `pro`, a duplicate, or another AIR owner).
% local
xa_be_a64_ev_owners_only_p(Os, Bid, Idx) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> true;
        false -> case al_truthy(begin
            O = al_car(Os),
            ((is_tuple(O) andalso element(1, O) =:= al_vec) andalso
                (not al_truthy(xa_be_a64_ev_dup_p(O))) andalso
                (al_at(O, 0) =:= Bid) andalso
                (al_at(O, 1) =:= Idx))
        end) of
            true -> xa_be_a64_ev_owners_only_p(al_cdr(Os), Bid, Idx);
            false -> nil
        end
    end.

%% First hot AIR owner `(vec bid idx nil)` (`bid >= 0`, not duplicate) in `os`, or nil.
% local
xa_be_a64_ev_first_hot_owner(Os) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            O = al_car(Os),
            ((is_tuple(O) andalso element(1, O) =:= al_vec) andalso
                (not al_truthy(al_at(O, 2))) andalso
                (not al_truthy(xa_be_a64_ev_dup_p(O))) andalso
                (al_at(O, 0) >= 0))
        end) of
            true -> al_car(Os);
            false -> xa_be_a64_ev_first_hot_owner(al_cdr(Os))
        end
    end.

%% True when cold range v[j, e) holds no call other than a noreturn trap `bl` immediately followed by `brk`.
% local
xa_be_a64_ev_stub_safe_p(V, J, E) ->
    case (J >= E) of
        true -> true;
        false -> case (al_car(al_at(V, J)) =:= blr) of
            true -> nil;
            false -> case (al_car(al_at(V, J)) =:= bl) of
                true -> case al_truthy(xa_be_a64_csp_ev_noreturn_p(al_nth(1, al_at(V, J)))) of
                    true ->
                        case (al_wrap((J + 1)) < E) of
                            true ->
                                case (al_car(al_at(V, al_wrap((J + 1)))) =:= brk) of
                                    true ->
                                        xa_be_a64_ev_stub_safe_p(V, al_wrap((J + 1)), E);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> xa_be_a64_ev_stub_safe_p(V, al_wrap((J + 1)), E)
            end
        end
    end.

%% True when v[j, e) is straight-line (no internal labels, branches, returns, or indirect calls).
% local
xa_be_a64_ev_straight_p(V, J, E) ->
    case (J >= E) of
        true -> true;
        false -> case ((al_car(al_at(V, J)) =:= lbl) orelse
            (al_car(al_at(V, J)) =:= blr) orelse
            al_truthy(xa_be_a64_ev_br_p(al_at(V, J)))) of
            true -> nil;
            false -> xa_be_a64_ev_straight_p(V, al_wrap((J + 1)), E)
        end
    end.

%% End of a cold sub-run in `ov` starting at `j` with owner `o`, splitting at any `(lbl _)` after `ret`/`brk`/`b`.
% local
xa_be_a64_ev_cold_run_end(V, Ov, K, Lim, O) ->
    case ((K >= Lim) orelse (not (al_at(Ov, K) =:= O))) of
        true -> K;
        false -> case ((al_car(al_at(V, K)) =:= lbl) andalso
            al_truthy(member(al_car(al_at(V, al_wrap((K - 1)))), [ret, brk, b, 'b-far']))) of
            true -> K;
            false -> xa_be_a64_ev_cold_run_end(V, Ov, al_wrap((K + 1)), Lim, O)
        end
    end.

%% Re-attribute any cold range `[j, e)` in `ov` that fails A-CSP cold-range ownership (its owner no longer branches to
%% its entry label, a non-small-trap range is entered from outside its owner, or a call-free `ret` stub was attributed
%% to an AIR owner) to the actual entering hot owner or prologue stub `(-1 -1 t)` when stub-safe.
xa_be_a64_ev_fix_cold_owners(V, Ov, J, N, Cset, Bmap, Acc) ->
    case (J >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            O = al_at(Ov, J),
            case (not ((is_tuple(O) andalso element(1, O) =:= al_vec) andalso
                al_truthy(al_at(O, 2)) andalso
                (al_at(O, 0) >= 0))) of
                true -> xa_be_a64_ev_fix_cold_owners(V, Ov, al_wrap((J + 1)), N, Cset, Bmap, al_cons(O, Acc));
                false ->
                    E = xa_be_a64_ev_cold_run_end(V, Ov, al_wrap((J + 1)), N, O),
                    L0 = al_at(V, J),
                    Lbl = case (al_car(L0) =:= lbl) of
                        true -> al_nth(1, L0);
                        false -> nil
                    end,
                    Hos = case (Lbl =:= nil orelse Lbl =:= []) of
                        true -> nil;
                        false -> maps:get(Lbl, Bmap, nil)
                    end,
                    StubOk = xa_be_a64_ev_stub_safe_p(V, J, E),
                    TrapP = case al_truthy(StubOk) of
                        true ->
                            ((E > J) andalso (al_car(al_at(V, al_wrap((E - 1)))) =:= brk));
                        false -> nil
                    end,
                    SmallTrapP = case al_truthy(TrapP) of
                        true ->
                            case (al_wrap((E - J)) =< 7) of
                                true ->
                                    xa_be_a64_ev_straight_p(V, al_wrap((J + 1)), al_wrap((E - 1)));
                                false -> nil
                            end;
                        false -> nil
                    end,
                    RetStubP = case al_truthy(StubOk) of
                        true ->
                            ((E > J) andalso (al_car(al_at(V, al_wrap((E - 1)))) =:= ret));
                        false -> nil
                    end,
                    Ok = case (not al_truthy(RetStubP)) of
                        true ->
                            case (Lbl =:= nil orelse Lbl =:= []) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(xa_be_a64_ev_owners_has_p(Hos, al_at(O, 0), al_at(O, 1))) of
                                        true ->
                                            case SmallTrapP of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    xa_be_a64_ev_owners_only_p(Hos, al_at(O, 0), al_at(O, 1))
                                            end;
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end,
                    Ho = case (al_truthy(Ok) orelse (Hos =:= nil orelse Hos =:= []) orelse al_truthy(RetStubP)) of
                        true -> nil;
                        false -> xa_be_a64_ev_first_hot_owner(Hos)
                    end,
                    HoOk = case (is_tuple(Ho) andalso element(1, Ho) =:= al_vec) of
                        true ->
                            case (not maps:is_key(al_cons(al_at(Ho, 0), al_at(Ho, 1)), Cset)) of
                                true ->
                                    case SmallTrapP of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            xa_be_a64_ev_owners_only_p(Hos, al_at(Ho, 0), al_at(Ho, 1))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    No = case al_truthy(Ok) of
                        true -> O;
                        false -> case al_truthy(HoOk) of
                            true -> al_vec([al_at(Ho, 0), al_at(Ho, 1), true]);
                            false -> case (al_truthy(TrapP) orelse al_truthy(RetStubP)) of
                                true -> al_vec([-1, -1, true]);
                                false -> O
                            end
                        end
                    end,
                    Cset1 = case ((not al_truthy(Ok)) andalso
                        (is_tuple(No) andalso element(1, No) =:= al_vec) andalso
                        (al_at(No, 0) >= 0)) of
                        true -> al_put(Cset, al_cons(al_at(No, 0), al_at(No, 1)), true);
                        false -> Cset
                    end,
                    xa_be_a64_ev_fix_cold_owners(V, Ov, E, N, Cset1, Bmap, xa_be_a64_ev_reps(al_wrap((E - J)), No, Acc))
            end
    end.

%% Pre-fill owners `mv` (a vector, as a list) with every unowned instruction of the shrink-wrapped prefix v[0, pp) but
%% labels, register moves and branches owned like its structural twin in the body v[re, n)
%% (xa-be-a64-ev-twin-p; the first one from the cursor `c` on, else from the body start): the renamed copy of the body
%% code a pass hoisted before the frame push.
xa_be_a64_ev_prefix_twins(V, Mv, J, Pp, Re, N, Acc) ->
    xa_be_a64_ev_twins_loop(V, Mv, J, Pp, Re, N, Re, Acc).

%% Loop of xa-be-a64-ev-prefix-twins from index `j` (body cursor `c`).
xa_be_a64_ev_twins_loop(V, Mv, J, Pp, Re, N, C, Acc) ->
    case (J >= al_len(Mv)) of
        true -> lists:reverse(Acc);
        false -> case ((J >= Pp) orelse
            (not al_null(al_at(Mv, J))) orelse
            al_truthy(member(al_car(al_at(V, J)), [lbl, 'mov-rr', 'fmov-dd'])) orelse
            al_truthy(xa_be_a64_ev_br_p(al_at(V, J)))) of
            true -> xa_be_a64_ev_twins_loop(V, Mv, al_wrap((J + 1)), Pp, Re, N, C, al_cons(al_at(Mv, J), Acc));
            false -> Q0 = xa_be_a64_ev_twin_at(V, Mv, al_at(V, J), C, N),
            Q = case (Q0 >= 0) of
                true -> Q0;
                false -> xa_be_a64_ev_twin_at(V, Mv, al_at(V, J), Re, C)
            end,
            case (Q < 0) of
                true -> xa_be_a64_ev_twins_loop(V, Mv, al_wrap((J + 1)), Pp, Re, N, C, al_cons(nil, Acc));
                false ->
                    xa_be_a64_ev_twins_loop(
                        V,
                        Mv,
                        al_wrap((J + 1)),
                        Pp,
                        Re,
                        N,
                        al_wrap((Q + 1)),
                        al_cons(al_at(Mv, Q), Acc)
                    )
            end
        end
    end.

%% Index of the first hot-owned instruction of v[c, e) twin to `ins` (xa-be-a64-ev-twin-p), or -1.
xa_be_a64_ev_twin_at(V, Mv, Ins, C, E) ->
    case (C >= E) of
        true -> -1;
        false -> case (al_pairp(xa_be_a64_ev_pos_key(al_at(Mv, C))) andalso
            al_truthy(xa_be_a64_ev_twin_p(al_at(V, C), Ins))) of
            true -> C;
            false -> xa_be_a64_ev_twin_at(V, Mv, Ins, al_wrap((C + 1)), E)
        end
    end.

%% True when instructions `a` and `b` have the same opcode and operand count and agree at every operand up to register
%% numbers (fixnums 0..30, a renamed copy); a conditional branch's target is not compared (the copy branches to the
%% copy's labels).
xa_be_a64_ev_twin_p(A, B) ->
    case (al_car(A) =:= al_car(B)) of
        true ->
            case (xa_list_len(A) =:= xa_list_len(B)) of
                true ->
                    case al_truthy(xa_be_a64_ev_br_p(A)) of
                        true ->
                            xa_be_a64_ev_twin_ops_p(
                                lists:reverse(al_cdr(lists:reverse(al_cdr(A)))),
                                lists:reverse(al_cdr(lists:reverse(al_cdr(B)))),
                                true
                            );
                        false -> xa_be_a64_ev_twin_ops_p(al_cdr(A), al_cdr(B), true)
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Operand loop of xa-be-a64-ev-twin-p (`eq-p`: an operand agreed exactly so far).
xa_be_a64_ev_twin_ops_p(A, B, EqP) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> case (A =:= nil orelse A =:= []) of
            true ->
                case (B =:= nil orelse B =:= []) of true -> EqP; false -> nil end;
            false -> nil
        end;
        false -> case (al_car(A) =:= al_car(B)) of
            true -> xa_be_a64_ev_twin_ops_p(al_cdr(A), al_cdr(B), true);
            false -> case (is_number(al_car(A)) andalso
                is_number(al_car(B)) andalso
                (al_car(A) >= 0) andalso
                (al_car(A) < 31) andalso
                (al_car(B) >= 0) andalso
                (al_car(B) < 31)) of
                true -> xa_be_a64_ev_twin_ops_p(al_cdr(A), al_cdr(B), EqP);
                false -> nil
            end
        end
    end.

%% `xs` without its first `k` elements.
xa_be_a64_ev_drop(Xs, K) ->
    case ((K =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> Xs;
        false -> xa_be_a64_ev_drop(al_cdr(Xs), al_wrap((K - 1)))
    end.

%% `k` nils on `acc`.
xa_be_a64_ev_nils(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_be_a64_ev_nils(al_wrap((K - 1)), al_cons(nil, Acc))
    end.

%% `k` copies of `x` on `acc`.
xa_be_a64_ev_reps(K, X, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_be_a64_ev_reps(al_wrap((K - 1)), X, al_cons(X, Acc))
    end.

%% Set of the hot position keys of the owners ov[j, n) of computing instructions (no label, branch or register move:
%% the glue a pass attaches to a position is no copy of its code).
xa_be_a64_ev_hot_keys(Iv, Ov, J, N, M) ->
    case (J >= N) of
        true -> M;
        false ->
            K = case (al_truthy(member(al_car(al_at(Iv, J)), [lbl, 'mov-rr', 'fmov-dd'])) orelse
                al_truthy(xa_be_a64_ev_br_p(al_at(Iv, J)))) of
                true -> nil;
                false -> xa_be_a64_ev_pos_key(al_at(Ov, J))
            end,
            xa_be_a64_ev_hot_keys(
                Iv,
                Ov,
                al_wrap((J + 1)),
                N,
                case (K =:= nil orelse K =:= []) of
                    true -> M;
                    false -> al_put(M, K, true)
                end
            )
    end.

%% Owners ov[j, e) (filled; `tv` before the fill, the body twins found) of a shrink-wrapped prefix, in order: the code
%% of a position the body also holds (`ks`) is a duplicate of it when it is that position's twin (or a branch or label
%% continuing such a copy), else code of no AIR owner (`(vec -1 -1 nil 0)`, glue a pass made); a position only the prefix
%% runs keeps its owner unless it comes back after other code (`kd`: the ones met), then glue of the code before it.
xa_be_a64_ev_prefix_dups(Iv, Ov, Tv, J, E, Ks, Bks, Kd, Acc) ->
    case (J >= E) of
        true -> lists:reverse(Acc);
        false ->
            O = al_at(Ov, J),
            K = xa_be_a64_ev_pos_key(O),
            Pv = case (is_list(Acc) andalso Acc =/= []) of
                true -> al_car(Acc);
                false -> nil
            end,
            GlueP = case (al_car(al_at(Iv, J)) =:= lbl) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_be_a64_ev_br_p(al_at(Iv, J)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            member(al_car(al_at(Iv, J)), ['mov-rr', 'fmov-dd'])
                    end
            end,
            PvOk = case al_truthy(GlueP) of
                true ->
                    ((is_tuple(Pv) andalso element(1, Pv) =:= al_vec) andalso
                        (not (al_truthy(xa_be_a64_ev_dup_p(Pv)) andalso (al_at(Pv, 3) =:= 0))));
                false -> nil
            end,
            O1 = case ((is_list(K) andalso K =/= []) andalso maps:is_key(K, Ks)) of
                true -> case (al_at(Tv, J) =:= O) of
                    true -> al_vec([al_at(O, 0), al_at(O, 1), nil, 1]);
                    false -> case al_truthy(PvOk) of
                        true -> Pv;
                        false -> al_vec([-1, -1, nil, 0])
                    end
                end;
                false -> case ((is_list(K) andalso K =/= []) andalso maps:is_key(al_car(K), Bks)) of
                    true -> case al_truthy(PvOk) of
                        true -> Pv;
                        false -> al_vec([-1, -1, nil, 0])
                    end;
                    false -> case ((is_tuple(Pv) andalso element(1, Pv) =:= al_vec) andalso
                        ((not (is_tuple(O) andalso element(1, O) =:= al_vec)) orelse
                            ((is_list(K) andalso K =/= []) andalso maps:is_key(K, Kd) andalso (not (O =:= Pv))))) of
                        true -> Pv;
                        false -> O
                    end
                end
            end,
            xa_be_a64_ev_prefix_dups(
                Iv,
                Ov,
                Tv,
                al_wrap((J + 1)),
                E,
                Ks,
                Bks,
                case ((is_list(K) andalso K =/= []) andalso (O1 =:= O)) of
                    true -> al_put(Kd, K, true);
                    false -> Kd
                end,
                al_cons(O1, Acc)
            )
    end.

%% End of the prologue region of the shrink-wrapped frame push at `pp` (the push, the stores and register moves after it
%% and the jump into the body; a label, call, conditional branch or other AIR-owned instruction of the pre-fill owners
%% `mv` ends it).
xa_be_a64_ev_region_end(Iv, Mv, J, N) ->
    Ins = case (J < N) of
        true -> al_at(Iv, J);
        false -> nil
    end,
    case ((Ins =:= nil orelse Ins =:= []) orelse
        ((not (Ins =:= ['stp-pre', 29, 30, 31, -2])) andalso
            (not (al_car(Ins) =:= 'mov-rr')) andalso
            (al_truthy(member(al_car(Ins), [lbl, bl, blr])) orelse
                al_pairp(xa_be_a64_ev_pos_key(al_at(Mv, J))) orelse
                (al_truthy(xa_be_a64_ev_br_p(Ins)) andalso (not (al_car(Ins) =:= b)))))) of
        true -> J;
        false -> case (al_car(Ins) =:= b) of
            true -> al_wrap((J + 1));
            false -> xa_be_a64_ev_region_end(Iv, Mv, al_wrap((J + 1)), N)
        end
    end.

%% End of the run of owners equal to `o` in dv[j, n).
xa_be_a64_ev_same_run(Dv, J, N, O) ->
    case ((J >= N) orelse (not (al_at(Dv, J) =:= O))) of
        true -> J;
        false -> xa_be_a64_ev_same_run(Dv, al_wrap((J + 1)), N, O)
    end.

%% Owner in `bv` of the nearest non-label instruction from `j` stepping by `d` (-1 or 1), or nil past either end.
xa_be_a64_ev_nonlbl_owner(Iv, Bv, J, D) ->
    case ((J < 0) orelse (J >= al_len(Bv))) of
        true -> nil;
        false -> case (al_car(al_at(Iv, J)) =:= lbl) of
            true -> xa_be_a64_ev_nonlbl_owner(Iv, Bv, al_wrap((J + D)), D);
            false -> al_at(Bv, J)
        end
    end.

%% `acc` with v[s, e) pushed in order.
xa_be_a64_ev_push_range(V, S, E, Acc) ->
    case (S >= E) of
        true -> Acc;
        false -> xa_be_a64_ev_push_range(V, al_wrap((S + 1)), E, al_cons(al_at(V, S), Acc))
    end.

%% True when the last instruction of ov[0, j] with an owner (an unowned label skipped) is owned by the prologue (`pro`,
%% nil, or its cold code `(-1 ...)`): code a shrink-wrapped prefix reaches stays in the prologue's code.
xa_be_a64_ev_pro_before_p(Iv, Ov, J) ->
    case (J < 0) of
        true -> true;
        false -> case ((al_car(al_at(Iv, J)) =:= lbl) andalso
            (not al_vecp(al_at(Ov, J))) andalso
            (not (al_at(Ov, J) =:= pro))) of
            true -> xa_be_a64_ev_pro_before_p(Iv, Ov, al_wrap((J - 1)));
            false -> O = al_at(Ov, J),
            ((not (is_tuple(O) andalso element(1, O) =:= al_vec)) orelse (al_at(O, 0) < 0))
        end
    end.

%% The run `(s . e)` of `runs` holding index `j`, or nil.
xa_be_a64_ev_run_of_idx(Runs, J) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case ((J >= al_car(al_car(Runs))) andalso (J < al_cdr(al_car(Runs)))) of
            true -> al_car(Runs);
            false -> xa_be_a64_ev_run_of_idx(al_cdr(Runs), J)
        end
    end.

%% First non-label index from `s` (the first instruction a run's copy number is counted at).
xa_be_a64_ev_run_first(Iv, S) ->
    case ((S >= al_len(Iv)) orelse (not (al_car(al_at(Iv, S)) =:= lbl))) of
        true -> S;
        false -> xa_be_a64_ev_run_first(Iv, al_wrap((S + 1)))
    end.

%% Maximal runs `(owner start end)` of equal owner keys `kv` over the owner vector ov[j, n) from the run opened at `s`.
xa_be_a64_ev_runs(Ov, Kv, J, N, S, Acc) ->
    case (J >= N) of
        true -> lists:reverse(case (S < N) of
    true -> al_cons([al_at(Ov, S), S, N], Acc);
    false -> Acc
end);
        false -> case (al_at(Kv, J) =:= al_at(Kv, S)) of
            true -> xa_be_a64_ev_runs(Ov, Kv, al_wrap((J + 1)), N, S, Acc);
            false -> xa_be_a64_ev_runs(Ov, Kv, al_wrap((J + 1)), N, J, al_cons([al_at(Ov, S), S, J], Acc))
        end
    end.

%% Map `bid -> emitted position` of the block order `ord` from position `i`.
xa_be_a64_ev_pos_map(Ord, I, M) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> M;
        false -> xa_be_a64_ev_pos_map(al_cdr(Ord), al_wrap((I + 1)), al_put(M, al_car(Ord), I))
    end.

%% AIR instruction `idx` of block `bid` of `air-fn` (its terminator when `idx` is the instruction count), or nil.
xa_be_a64_ev_air_ins(AirFn, Bid, Idx) ->
    Blks = xa_air_fn_blocks(AirFn),
    case ((Bid < 0) orelse (Bid >= xa_air_v_nblks(Blks))) of
        true -> nil;
        false ->
            Blk = xa_air_v_blk_at(Blks, Bid),
            Insts = xa_air_blk_insts(Blk),
            Ni = xa_air_v_ninsts(Insts),
            case (Idx < 0) of
                true -> nil;
                false -> case (Idx < Ni) of
                    true -> xa_air_v_inst_at(Insts, Idx);
                    false -> case (Idx =:= Ni) of
                        true -> xa_air_blk_term(Blk);
                        false -> nil
                    end
                end
            end
    end.

%% True when the machine call `m` (in a cold range when `cold-p`) is the call of AIR call instruction `ins`: the callee
%% label for `call` / `call.u`, the runtime label for `call.rt`, `blr` (hot) or `bl rt_call_clo` for `call.clo`, and
%% any `bl` / `blr` for `call.ext*`.
xa_be_a64_ev_call_match_p(Ins, M, ColdP, FnLblMap) ->
    Op = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> xa_be_a64_op_str(xa_air_inst_op(Ins))
    end,
    case ((Op =:= "call") orelse (Op =:= "call.u")) of
        true -> ((al_car(M) =:= bl) andalso
            (not al_truthy(ColdP)) andalso
            (al_nth(1, M) =:= xa_be_a64_fn_lbl(xa_air_v_callee_name(xa_air_inst_args(Ins)), FnLblMap)));
        false -> case (Op =:= "call.rt") of
            true -> ((al_car(M) =:= bl) andalso
                (not al_truthy(ColdP)) andalso
                (al_nth(1, M) =:= xa_air_v_callee_name(xa_air_inst_args(Ins))));
            false -> case ((Op =:= "call.clo") orelse (Op =:= "h.mv.call")) of
                true -> case (al_car(M) =:= blr) of
                    true -> (not al_truthy(ColdP));
                    false -> (al_nth(1, M) =:= "rt_call_clo")
                end;
                false -> case ((Op =:= "call.ext") orelse (Op =:= "call.ext.raw")) of
                    true -> (not al_truthy(ColdP));
                    false -> nil
                end
            end
        end
    end.

%% MIR flags of AIR instruction `idx` of block `bid` in the MIR function `mfn`, or 0.
xa_be_a64_ev_mflags(Mfn, Bid, Idx) ->
    Blks = xa_air_ra_mfn_blks(Mfn),
    case ((Bid < 0) orelse (Bid >= al_len(Blks))) of
        true -> 0;
        false ->
            Mis = al_at(al_at(Blks, Bid), 4),
            case ((Idx < 0) orelse (Idx >= al_len(Mis))) of
                true -> 0;
                false -> xa_air_ra_minst_flags(al_at(Mis, Idx))
            end
    end.

%% Path name of owner `o` for AIR instruction `ins` (`two-p`: a `call.clo` with a cold slow path).
xa_be_a64_ev_path(O, TwoP) ->
    case (al_truthy(xa_be_a64_ev_dup_p(O)) andalso (al_at(O, 3) =:= 0)) of
        true -> "(pro)";
        false -> case al_truthy(xa_be_a64_ev_dup_p(O)) of
            true -> ("(dup " ++ (al_str(al_at(O, 3)) ++ ")"));
            false -> case al_truthy(al_at(O, 2)) of
                true -> case al_truthy(TwoP) of
                    true -> "slow";
                    false -> "(rt-cold 0)"
                end;
                false -> case al_truthy(TwoP) of
                    true -> "fast";
                    false -> "main"
                end
            end
        end
    end.

%% Owner keys (xa-be-a64-ev-key) of the owner vector ov[j, n), on `acc`, as a vector.
xa_be_a64_ev_keys(Ov, Pos, J, N, Acc) ->
    case (J >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_be_a64_ev_keys(Ov, Pos, al_wrap((J + 1)), N, al_cons(xa_be_a64_ev_key(al_at(Ov, J), Pos), Acc))
    end.

%% True when some cold run of `runs` is owned by AIR instruction `(bid, idx)`.
xa_be_a64_ev_has_cold_p(Runs, Bid, Idx) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            O = al_car(al_car(Runs)),
            case (is_tuple(O) andalso element(1, O) =:= al_vec) of
                true ->
                    case al_truthy(al_at(O, 2)) of
                        true ->
                            ((al_at(O, 0) =:= Bid) andalso (al_at(O, 1) =:= Idx));
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_be_a64_ev_has_cold_p(al_cdr(Runs), Bid, Idx)
        end
    end.

%% True when AIR instruction `(bid, idx)` of `afn` is a `call.clo` lowered with a cold slow path (`runs`).
xa_be_a64_ev_two_p(Afn, Runs, Bid, Idx) ->
    Ins = xa_be_a64_ev_air_ins(Afn, Bid, Idx),
    case (not (Ins =:= nil orelse Ins =:= [])) of
        true ->
            case (xa_be_a64_op_str(xa_air_inst_op(Ins)) =:= "call.clo") of
                true ->
                    xa_be_a64_ev_has_cold_p(Runs, Bid, Idx);
                false -> nil
            end;
        false -> nil
    end.

%% `(blk idx path start end)` text of one range of owner `o`.
xa_be_a64_ev_rng_text(Bid, Idx, Path, S, E) ->
    xa_cat5(
        xa_cat4(" (", al_str(Bid), " ", al_str(Idx)),
        " ",
        Path,
        " ",
        xa_cat4(al_str(S), " ", al_str(E), ")")
    ).

%% The imap entries `(owner start end)` in final order: every run, with an empty hot range (owner `(vec bid idx nil)`) at
%% its block's next code position for each AIR position without code (`cb`/`ni`: the open hot block and its next
%% position; `seen`: blocks opened), every block without code at the end `n`. The prologue region's runs are dropped.
xa_be_a64_ev_seq(Runs, Afn, N, Cb, Ni, Seen, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> xa_be_a64_ev_seq_rest(Afn, 0, N, Seen, xa_be_a64_ev_close(Afn, Cb, Ni, N, Acc));
        false ->
            R = al_car(Runs),
            O = al_nth(0, R),
            case (not (is_tuple(O) andalso element(1, O) =:= al_vec)) of
                true -> xa_be_a64_ev_seq(al_cdr(Runs), Afn, N, Cb, Ni, Seen, Acc);
                false -> case (al_truthy(al_at(O, 2)) orelse al_truthy(xa_be_a64_ev_dup_p(O))) of
                    true -> xa_be_a64_ev_seq(al_cdr(Runs), Afn, N, Cb, Ni, Seen, al_cons(R, Acc));
                    false -> case (al_at(O, 0) =:= Cb) of
                        true -> xa_be_a64_ev_seq(
                            al_cdr(Runs),
                            Afn,
                            N,
                            Cb,
                            al_wrap((al_at(O, 1) + 1)),
                            Seen,
                            al_cons(R, xa_be_a64_ev_empties(Cb, Ni, al_at(O, 1), al_nth(1, R), Acc))
                        );
                        false -> A1 = xa_be_a64_ev_close(Afn, Cb, Ni, al_nth(1, R), Acc),
                        xa_be_a64_ev_seq(
                            al_cdr(Runs),
                            Afn,
                            N,
                            al_at(O, 0),
                            al_wrap((al_at(O, 1) + 1)),
                            al_put(Seen, al_at(O, 0), true),
                            al_cons(R, xa_be_a64_ev_empties(al_at(O, 0), 0, al_at(O, 1), al_nth(1, R), A1))
                        )
                    end
                end
            end
    end.

%% Empty hot ranges of block `bid` positions [i, k) at `pos`, consed on `acc`.
xa_be_a64_ev_empties(Bid, I, K, Pos, Acc) ->
    case (I >= K) of
        true -> Acc;
        false -> xa_be_a64_ev_empties(Bid, al_wrap((I + 1)), K, Pos, al_cons([al_vec([Bid, I, nil]), Pos, Pos], Acc))
    end.

%% `acc` with the open block `cb`'s remaining positions from `ni` through its terminator as empty ranges at `pos`.
xa_be_a64_ev_close(Afn, Cb, Ni, Pos, Acc) ->
    case ((Cb =:= nil orelse Cb =:= []) orelse (Cb < 0)) of
        true -> Acc;
        false ->
            xa_be_a64_ev_empties(
                Cb,
                Ni,
                al_wrap((xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(Afn), Cb))) + 1)),
                Pos,
                Acc
            )
    end.

%% `acc` (reversed entries) completed with empty ranges at `n` for every block from `b` not `seen`, in order.
xa_be_a64_ev_seq_rest(Afn, B, N, Seen, Acc) ->
    case (B >= xa_air_v_nblks(xa_air_fn_blocks(Afn))) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_a64_ev_seq_rest(
                Afn,
                al_wrap((B + 1)),
                N,
                Seen,
                case maps:is_key(B, Seen) of
                    true -> Acc;
                    false -> xa_be_a64_ev_close(Afn, B, 0, N, Acc)
                end
            )
    end.

%% imap range texts of the sequence entries `es`, on `acc`.
xa_be_a64_ev_seq_text(Es, Afn, Runs, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            O = al_nth(0, al_car(Es)),
            xa_be_a64_ev_seq_text(
                al_cdr(Es),
                Afn,
                Runs,
                al_cons(xa_be_a64_ev_rng_text(
                    al_at(O, 0),
                    al_at(O, 1),
                    xa_be_a64_ev_path(O, xa_be_a64_ev_two_p(Afn, Runs, al_at(O, 0), al_at(O, 1))),
                    al_nth(1, al_car(Es)),
                    al_nth(2, al_car(Es))
                ), Acc)
            )
    end.

%% Hot runs (`cold-p` nil) or cold runs (`cold-p` t) of `runs` with an AIR owner (prologue runs excluded from hot).
xa_be_a64_ev_sel_runs(Runs, ColdP, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            O = al_car(al_car(Runs)),
            xa_be_a64_ev_sel_runs(
                al_cdr(Runs),
                ColdP,
                case ((is_tuple(O) andalso element(1, O) =:= al_vec) andalso
                    (not al_truthy(xa_be_a64_ev_dup_p(O))) andalso
                    ((not al_null(al_at(O, 2))) =:= ColdP) andalso
                    (al_truthy(ColdP) orelse (al_at(O, 0) >= 0))) of
                    true -> al_cons(al_car(Runs), Acc);
                    false -> Acc
                end
            )
    end.

%% `(calls ...)` records of v[j, n) on `acc` (text) with the bound AIR calls `(j bid idx path flags)` on `bound`:
%% a call matching its owner's AIR call (xa-be-a64-ev-call-match-p, first match per range) gets `(air BLK IDX PATH)`
%% and the instruction's MIR safepoint bit, any other call its machine-shape origin (xa-be-a64-csp-ev-origin).
xa_be_a64_ev_calls(V, J, N, Own, Kv, Afn, Mfn, Runs, FnLblMap, Used, Acc, Bound) ->
    case (J >= N) of
        true -> al_cons(lists:reverse(Acc), lists:reverse(Bound));
        false ->
            M = al_at(V, J),
            O = al_at(Own, J),
            case (not ((al_car(M) =:= bl) orelse (al_car(M) =:= blr))) of
                true -> xa_be_a64_ev_calls(V, al_wrap((J + 1)), N, Own, Kv, Afn, Mfn, Runs, FnLblMap, Used, Acc, Bound);
                false ->
                    Hit = case (is_tuple(O) andalso element(1, O) =:= al_vec) of
                        true ->
                            case (al_at(O, 0) >= 0) of
                                true ->
                                    case (not maps:is_key(al_at(Kv, J), Used)) of
                                        true ->
                                            xa_be_a64_ev_call_match_p(
                                                xa_be_a64_ev_air_ins(Afn, al_at(O, 0), al_at(O, 1)),
                                                M,
                                                al_at(O, 2),
                                                FnLblMap
                                            );
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    case al_truthy(Hit) of
                        true ->
                            Fl = xa_be_a64_ev_mflags(Mfn, al_at(O, 0), al_at(O, 1)),
                            Path = xa_be_a64_ev_path(O, xa_be_a64_ev_two_p(Afn, Runs, al_at(O, 0), al_at(O, 1))),
                            xa_be_a64_ev_calls(
                                V,
                                al_wrap((J + 1)),
                                N,
                                Own,
                                Kv,
                                Afn,
                                Mfn,
                                Runs,
                                FnLblMap,
                                al_put(Used, al_at(Kv, J), true),
                                al_cons(xa_cat5(
                                    xa_cat3(" (", al_str(J), " (air "),
                                    al_str(al_at(O, 0)),
                                    " ",
                                    al_str(al_at(O, 1)),
                                    xa_cat5(" ", Path, ") ", al_str((Fl band 1)), ")")
                                ), Acc),
                                al_cons([J, al_at(O, 0), al_at(O, 1), Path, Fl], Bound)
                            );
                        false ->
                            Og = xa_be_a64_csp_ev_origin(V, J, N),
                            xa_be_a64_ev_calls(
                                V,
                                al_wrap((J + 1)),
                                N,
                                Own,
                                Kv,
                                Afn,
                                Mfn,
                                Runs,
                                FnLblMap,
                                Used,
                                al_cons((" (" ++ (al_str(J) ++ (" " ++ (Og ++ case al_truthy(string_eq_at(Og, 0, "(rt trap")) of
                                    true -> " 0)";
                                    false -> " 1)"
                                end)))), Acc),
                                Bound
                            )
                    end
            end
    end.

%% `(site ...)` texts on `acc`: every recognized cold-safepoint save plan of xa-be-a64-csp-ev-plan (`(rt alloc)` slow
%% paths and bridge saves included), and an empty `(site J (plan))` for each bound AIR call converted to a cold
%% safepoint (MIR flag 256, `bound`) whose call saves nothing.
xa_be_a64_ev_sites(V, Sp, N, Nn, Bound, Acc) ->
    case (Bound =:= nil orelse Bound =:= []) of
        true -> Acc;
        false ->
            B = al_car(Bound),
            J = al_nth(0, B),
            xa_be_a64_ev_sites(
                V,
                Sp,
                N,
                Nn,
                al_cdr(Bound),
                case ((not ((al_nth(4, B) band 256) =:= 0)) andalso
                    al_null(xa_be_a64_csp_ev_plan(
                        xa_be_a64_csp_ev_saves(V, Sp, xa_be_a64_csp_ev_run_start(V, al_wrap((J - 1))), J, nil),
                        V,
                        Sp,
                        J,
                        xa_be_a64_csp_ev_run_start(V, al_wrap((J - 1))),
                        N,
                        Nn,
                        nil
                    ))) of
                    true -> al_cons((" (site " ++ (al_str(J) ++ " (plan))")), Acc);
                    false -> Acc
                end
            )
    end.

%% Set of the machine call indices of the bound AIR calls `bound` (`(j bid idx path flags)`) that are no cold safepoint
%% (MIR flag 256 clear): their frame stores and loads are spills, never a save plan.
xa_be_a64_ev_ordinary(Bound, M) ->
    case (Bound =:= nil orelse Bound =:= []) of
        true -> M;
        false ->
            xa_be_a64_ev_ordinary(
                al_cdr(Bound),
                case ((al_nth(4, al_car(Bound)) band 256) =:= 0) of
                    true -> al_put(M, al_nth(0, al_car(Bound)), true);
                    false -> M
                end
            )
    end.

%% Index of the first instruction of v[s, e) writing register `loc` (as xa-be-a64-ev-last-def), or -1.
xa_be_a64_ev_first_def(V, S, E, Loc) ->
    case (S >= E) of
        true -> -1;
        false -> case al_truthy(xa_be_a64_ev_writes_p(al_at(V, S), Loc)) of
            true -> S;
            false -> xa_be_a64_ev_first_def(V, al_wrap((S + 1)), E, Loc)
        end
    end.

%% Index of the last instruction of v[s, e) writing register `loc` ("xN" / "dN"; "" for any GPR other than x29, x30
%% or sp, or any FP register), or -1.
xa_be_a64_ev_last_def(V, S, E, Loc) ->
    case (E =< S) of
        true -> -1;
        false -> case al_truthy(xa_be_a64_ev_writes_p(al_at(V, al_wrap((E - 1))), Loc)) of
            true -> al_wrap((E - 1));
            false -> xa_be_a64_ev_last_def(V, S, al_wrap((E - 1)), Loc)
        end
    end.

%% xa-be-a64-ev-last-def over an instruction's own range, where a backend call (a `bl` / `blr` in the range of an AIR
%% instruction that is no call, such as the `rt_alloc_clo` of an `h.clo.new`) also writes its result `x0`.
xa_be_a64_ev_last_def_bl(V, S, E, Loc) ->
    case (E =< S) of
        true -> -1;
        false -> case al_truthy(xa_be_a64_ev_writes_p(al_at(V, al_wrap((E - 1))), Loc)) of
            true -> al_wrap((E - 1));
            false -> case (al_truthy(member(al_car(al_at(V, al_wrap((E - 1)))), [bl, blr])) andalso
                ((Loc =:= "x0") orelse (Loc =:= ""))) of
                true -> al_wrap((E - 1));
                false -> xa_be_a64_ev_last_def_bl(V, S, al_wrap((E - 1)), Loc)
            end
        end
    end.

%% Register name of the RA location of AIR value `nm` (`bind` slots 7 and 8: vmap and locations), or "".
xa_be_a64_ev_ra_reg(Bind, Nm) ->
    Vid = xa_air_ra_vmap_get(al_at(Bind, 7), Nm),
    Loc = case (Vid =:= nil orelse Vid =:= []) of
        true -> nil;
        false -> xa_be_a64_ra_loc(al_at(Bind, 8), Vid)
    end,
    case (is_list(Loc) andalso
        (al_len(Loc) >= 2) andalso
        (al_truthy(string_eq_at(Loc, 0, "x")) orelse al_truthy(string_eq_at(Loc, 0, "d"))) andalso
        (xa_be_a64_gpr_id(Loc) < 29)) of
        true -> Loc;
        false -> ""
    end.

%% True when the register allocator gave AIR value `nm` a location (a register or a frame slot; a value fused into its
%% user, such as a compare feeding a branch, has none and gets no def anchor).
xa_be_a64_ev_loc_p(Bind, Nm) ->
    Vid = xa_air_ra_vmap_get(al_at(Bind, 7), Nm),
    ((not (Vid =:= nil orelse Vid =:= [])) andalso
        (not al_null(xa_be_a64_ra_loc(al_at(Bind, 8), Vid)))).

%% Def anchor index of result 0 (RA register `loc`) of hot run `h` in `hs`: own range write, else fused `pv` before
%% forwarding into `nx` (skipping `nx` when `nx` or its fused successor owns `loc`), else -1.
xa_be_a64_ev_anchor(V, H, Hs, Loc, Afn, Bind) ->
    S = al_nth(1, H),
    E = al_nth(2, H),
    CodeP = ((S < E) andalso (not al_truthy(xa_be_a64_ev_lbls_only_p(V, S, E)))),
    J0 = case (Loc =:= "") of
        true -> -1;
        false -> xa_be_a64_ev_last_def_bl(V, S, E, Loc)
    end,
    J0a = case ((J0 >= 0) andalso (al_wrap((J0 + 1)) < E)) of
        true ->
            Jn2 = xa_be_a64_ev_last_nonaddr(V, al_wrap((J0 + 1)), E),
            case ((Jn2 >= 0) andalso
                al_truthy(member(
                    al_car(al_at(V, Jn2)),
                    ['add-r', 'sub-r', 'add-i', 'sub-i', mul, madd, msub, 'and-r', 'orr-r', 'eor-r']
                ))) of
                true -> Jn2;
                false -> J0
            end;
        false -> J0
    end,
    Nx = case al_truthy(CodeP) of
        true -> nil;
        false -> xa_be_a64_ev_next_run(Hs, al_at(al_nth(0, H), 0), E)
    end,
    Pv0 = case al_truthy(CodeP) of
        true -> nil;
        false -> xa_be_a64_ev_prev_run(Hs, al_at(al_nth(0, H), 0), S, nil)
    end,
    Pv = case ((not (Pv0 =:= nil orelse Pv0 =:= [])) andalso
        (al_at(al_nth(0, Pv0), 1) =:= al_wrap((al_at(al_nth(0, H), 1) - 1)))) of
        true -> Pv0;
        false -> nil
    end,
    Nrl = case (Nx =:= nil orelse Nx =:= []) of
        true -> "";
        false -> xa_be_a64_ev_owner_reg(Afn, Bind, al_nth(0, Nx))
    end,
    Jn = case ((Nx =:= nil orelse Nx =:= []) orelse
        (Loc =:= "") orelse
        (Nrl =:= Loc) orelse
        al_truthy(xa_be_a64_ev_has_call_p(V, al_nth(1, Nx), al_nth(2, Nx))) orelse
        (al_truthy(xa_be_a64_ev_fused_next_p(Afn, Hs, Bind, al_nth(0, Nx), Nrl, V, Nx)) andalso
            (xa_be_a64_ev_owner_reg(
                Afn,
                Bind,
                al_vec([al_at(al_nth(0, Nx), 0), al_wrap((al_at(al_nth(0, Nx), 1) + 1)), al_at(al_nth(0, Nx), 2)])
            ) =:= Loc))) of
        true -> -1;
        false -> xa_be_a64_ev_first_def(V, al_nth(1, Nx), al_nth(2, Nx), Loc)
    end,
    Jp = case ((Pv =:= nil orelse Pv =:= []) orelse
        (Loc =:= "") orelse
        al_truthy(xa_be_a64_ev_has_call_p(V, al_nth(1, Pv), al_nth(2, Pv)))) of
        true -> -1;
        false -> xa_be_a64_ev_last_def(V, al_nth(1, Pv), al_nth(2, Pv), Loc)
    end,
    case (J0a >= 0) of
        true -> J0a;
        false -> case al_truthy(CodeP) of
            true -> Pp = xa_be_a64_ev_push_at(V, S, E),
            case (Pp > S) of
                true -> xa_be_a64_ev_spill_def(V, S, Pp);
                false -> xa_be_a64_ev_spill_def(V, S, E)
            end;
            false -> case ((Jp >= 0) andalso
                al_truthy(xa_be_a64_ev_fused_next_p(
                    Afn,
                    Hs,
                    Bind,
                    al_nth(0, Pv),
                    xa_be_a64_ev_owner_reg(Afn, Bind, al_nth(0, Pv)),
                    V,
                    Pv
                ))) of
                true -> Jp;
                false -> case (Jn >= 0) of
                    true -> Jn;
                    false -> Jp
                end
            end
        end
    end.

%% True when v[s, e) holds labels only (a range with no code: the block label of an instruction lowered elsewhere).
xa_be_a64_ev_lbls_only_p(V, S, E) ->
    case (S >= E) of
        true -> true;
        false -> case (not (al_car(al_at(V, S)) =:= lbl)) of
            true -> nil;
            false -> xa_be_a64_ev_lbls_only_p(V, al_wrap((S + 1)), E)
        end
    end.

%% Anchor of a value without an RA register (a frame slot) in the non-empty range v[s, e): the last write of the
%% register the range's last frame store stores (the value's bits on their way to its slot), else the last register
%% write that is no frame address computation (`add`/`sub` of x29 into a scratch address register), or -1.
xa_be_a64_ev_spill_def(V, S, E) ->
    K = xa_be_a64_ev_last_store(V, S, E),
    R = case (K < 0) of
        true -> "";
        false -> case al_truthy(member(al_car(al_at(V, K)), ['stur-d', 'str-d'])) of
            true -> ("d" ++ al_str(al_nth(1, al_at(V, K))));
            false -> xa_be_a64_ev_anchor_reg(['ldur-x', al_nth(1, al_at(V, K))], "")
        end
    end,
    J = case (R =:= "") of
        true -> -1;
        false -> xa_be_a64_ev_last_def_bl(V, S, K, R)
    end,
    case (J >= 0) of
        true -> J;
        false -> xa_be_a64_ev_last_dup_loop(V, S, E, -1)
    end.

%% Index of the last non-nil-scrub 8-byte X or D store of v[s, e), or -1.
xa_be_a64_ev_last_store(V, S, E) ->
    case (E =< S) of
        true -> -1;
        false -> case (al_truthy(member(al_car(al_at(V, al_wrap((E - 1)))), ['stur-x', 'str-x', 'stur-d', 'str-d'])) andalso
            (not (al_truthy(member(al_car(al_at(V, al_wrap((E - 1)))), ['stur-x', 'str-x'])) andalso
                (al_nth(1, al_at(V, al_wrap((E - 1)))) =:= 16) andalso
                al_truthy(begin
                    D16 = xa_be_a64_ev_last_def_bl(V, S, al_wrap((E - 1)), "x16"),
                    ((D16 >= 0) andalso (al_at(V, D16) =:= [movz, 16, 7, 0]))
                end)))) of
            true -> al_wrap((E - 1));
            false -> xa_be_a64_ev_last_store(V, S, al_wrap((E - 1)))
        end
    end.

%% Index of the last register write of v[s, e) that is no x29-relative address computation or far-offset scratch
%% register restore (`(sub-i/sub-i12 R 29 OFF); (ldr-x R R 0)`), or -1.
xa_be_a64_ev_last_nonaddr(V, S, E) ->
    J = xa_be_a64_ev_last_def(V, S, E, ""),
    case (J < 0) of
        true -> -1;
        false -> case (al_truthy(member(al_car(al_at(V, J)), ['add-i', 'sub-i', 'add-i12', 'sub-i12'])) andalso
            (al_nth(2, al_at(V, J)) =:= 29)) of
            true -> xa_be_a64_ev_last_nonaddr(V, S, J);
            false -> case ((al_car(al_at(V, J)) =:= 'ldr-x') andalso
                (al_nth(1, al_at(V, J)) =:= al_nth(2, al_at(V, J))) andalso
                (al_nth(3, al_at(V, J)) =:= 0) andalso
                (J > S) andalso
                al_truthy(member(al_car(al_at(V, al_wrap((J - 1)))), ['sub-i', 'sub-i12'])) andalso
                (al_nth(1, al_at(V, al_wrap((J - 1)))) =:= al_nth(1, al_at(V, J))) andalso
                (al_nth(2, al_at(V, al_wrap((J - 1)))) =:= 29)) of
                true -> xa_be_a64_ev_last_nonaddr(V, S, al_wrap((J - 1)));
                false -> case ((al_at(V, J) =:= [movz, 16, 7, 0]) andalso (xa_be_a64_ev_last_def(V, S, J, "") >= 0)) of
                    true -> xa_be_a64_ev_last_nonaddr(V, S, J);
                    false -> J
                end
            end
        end
    end.

%% RA register of the first result of the AIR instruction of owner `o` ("" for none, a terminator or a frame slot).
xa_be_a64_ev_owner_reg(Afn, Bind, O) ->
    Ins = xa_be_a64_ev_air_ins(Afn, al_at(O, 0), al_at(O, 1)),
    Ds = case ((Ins =:= nil orelse Ins =:= []) orelse
        al_truthy(xa_be_a64_ev_term_p(Afn, al_at(O, 0), al_at(O, 1)))) of
        true -> nil;
        false -> xa_air_inst_dsts(Ins)
    end,
    case (is_list(Ds) andalso Ds =/= []) of
        true -> xa_be_a64_ev_ra_reg(Bind, xa_air_v_dst_name(al_car(Ds)));
        false -> ""
    end.

%% The non-empty run of `hs` holding index `j`, or nil.
xa_be_a64_ev_run_of(Hs, J) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> nil;
        false -> case ((J >= al_nth(1, al_car(Hs))) andalso (J < al_nth(2, al_car(Hs)))) of
            true -> al_car(Hs);
            false -> xa_be_a64_ev_run_of(al_cdr(Hs), J)
        end
    end.

%% Key of the `claimed` map of an anchor `j` binding RA location `rloc`: the index and the register it writes for it (a
%% pair load anchors two values, one per register).
xa_be_a64_ev_claim_key(V, J, Rloc) ->
    (al_str(J) ++ (":" ++ xa_be_a64_ev_anchor_reg(al_at(V, J), Rloc))).

%% Index of the last register write of v[s, e) not `claimed` by another value's anchor, or -1.
xa_be_a64_ev_last_free(V, S, E, Claimed) ->
    J = xa_be_a64_ev_last_def(V, S, E, ""),
    case (J < 0) of
        true -> -1;
        false -> case maps:is_key(xa_be_a64_ev_claim_key(V, J, ""), Claimed) of
            true -> xa_be_a64_ev_last_free(V, S, J, Claimed);
            false -> J
        end
    end.

%% Last non-empty hot run of block `bid` ending at `s` in `hs` (the code an empty range's lowering merged into), or nil.
xa_be_a64_ev_prev_run(Hs, Bid, S, Acc) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> Acc;
        false -> case ((al_at(al_nth(0, al_car(Hs)), 0) =:= Bid) andalso
            (al_nth(2, al_car(Hs)) =:= S) andalso
            (al_nth(1, al_car(Hs)) < al_nth(2, al_car(Hs)))) of
            true -> xa_be_a64_ev_prev_run(al_cdr(Hs), Bid, S, al_car(Hs));
            false -> xa_be_a64_ev_prev_run(al_cdr(Hs), Bid, S, Acc)
        end
    end.

%% First non-empty hot run of block `bid` starting at `s` in `hs`, or nil.
xa_be_a64_ev_next_run(Hs, Bid, S) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> nil;
        false -> case ((al_at(al_nth(0, al_car(Hs)), 0) =:= Bid) andalso
            (al_nth(1, al_car(Hs)) =:= S) andalso
            (al_nth(1, al_car(Hs)) < al_nth(2, al_car(Hs)))) of
            true -> al_car(Hs);
            false -> xa_be_a64_ev_next_run(al_cdr(Hs), Bid, S)
        end
    end.

%% True when `ins` writes register `loc` ("" for any register of xa-be-a64-ev-dst-regs).
xa_be_a64_ev_writes_p(Ins, Loc) ->
    Ds = xa_be_a64_ev_dst_regs(Ins),
    ((is_list(Ds) andalso Ds =/= []) andalso ((Loc =:= "") orelse (not al_null(member(Loc, Ds))))).

%% Destination register names ("xN" below x29 / "dN") of `ins`: both registers of a pair load, else its single
%% destination (xa-be-a64-ev-dst-reg), else nil.
xa_be_a64_ev_dst_regs(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'ldp-off'; AlCase_1 =:= 'ldp-pre'; AlCase_1 =:= 'ldp-post' -> xa_be_a64_ev_gprs_below_29([al_nth(1, Ins), al_nth(2, Ins)], nil);
        AlCase_2 when AlCase_2 =:= 'ldp-d-off'; AlCase_2 =:= 'ldp-q-off' -> [("d" ++ al_str(al_nth(1, Ins))), ("d" ++ al_str(al_nth(2, Ins)))];
        _ -> D = xa_be_a64_ev_dst_reg(Ins),
        case (D =:= "") of
            true -> nil;
            false -> [D]
        end
    end.

%% Names "xN" of the register numbers `rs` below 29, in order, appended to `acc` reversed.
xa_be_a64_ev_gprs_below_29(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_number(al_car(Rs)) andalso (al_car(Rs) < 29)) of
            true -> xa_be_a64_ev_gprs_below_29(al_cdr(Rs), al_cons(("x" ++ al_str(al_car(Rs))), Acc));
            false -> xa_be_a64_ev_gprs_below_29(al_cdr(Rs), Acc)
        end
    end.

%% Name of the register an anchor `ins` writes for RA location `rloc`: `rloc` itself when `ins` writes it, else its
%% first destination (xa-be-a64-ev-dst-regs; x0 for a call), else "".
xa_be_a64_ev_anchor_reg(Ins, Rloc) ->
    Ds = case al_truthy(member(al_car(Ins), [bl, blr])) of
        true -> ["x0"];
        false -> xa_be_a64_ev_dst_regs(Ins)
    end,
    case (Ds =:= nil orelse Ds =:= []) of
        true -> "";
        false -> case ((not (Rloc =:= "")) andalso al_truthy(member(Rloc, Ds))) of
            true -> Rloc;
            false -> al_car(Ds)
        end
    end.

%% Destination register name ("xN" / "dN") of a single-destination instruction, or "".
xa_be_a64_ev_dst_reg(Ins) ->
    Op = al_car(Ins),
    case (al_truthy(xa_be_a64_peep_single_gpr_def_p(Op)) andalso
        is_number(al_nth(1, Ins)) andalso
        (al_nth(1, Ins) < 29)) of
        true -> ("x" ++ al_str(al_nth(1, Ins)));
        false -> case al_truthy(member(
            Op,
            [
                'fadd-d',
                'fsub-d',
                'fmul-d',
                'fdiv-d',
                'fsqrt-d',
                'frintm-d',
                'frintp-d',
                'frintz-d',
                'fmadd-d',
                'fmsub-d',
                'fmov-dd',
                'fmov-dx',
                'scvtf-dx',
                'fcsel-d',
                'ldr-d',
                'ldur-d',
                'fmov-di',
                'fadd-s',
                'fsub-s',
                'fmul-s',
                'fdiv-s',
                'fsqrt-s',
                'fmadd-s',
                'fmsub-s',
                'fmov-ss',
                'fmov-sx',
                'fcvt-ds',
                'fcvt-sd',
                'ldr-s',
                'ldur-s',
                'ldr-q',
                'ldur-q',
                'ldr-rd',
                'ldr-rs',
                'ldr-rq',
                'cnt-8b',
                'addv-8b',
                'v-mov',
                'v-fcvtl',
                'v-fcvtl2',
                'v-sxtl',
                'v-addp-d',
                'v-faddp-d',
                'v-dup-s',
                'v-dup-d',
                'v-movi0'
            ]
        )) of
            true -> ("d" ++ al_str(al_nth(1, Ins)));
            false -> case al_truthy(member(
                Op,
                [
                    'v-add',
                    'v-sub',
                    'v-mul',
                    'v-mla',
                    'v-smin',
                    'v-smax',
                    'v-cmeq',
                    'v-cmgt',
                    'v-fadd',
                    'v-fsub',
                    'v-fmul',
                    'v-fmla',
                    'v-fcmeq',
                    'v-fcmgt',
                    'v-orr',
                    'v-and',
                    'v-bsl',
                    'v-addv',
                    'v-sminv',
                    'v-smaxv',
                    'v-dup-gpr',
                    'v-ushr',
                    'v-usra',
                    'v-dup-elt',
                    'v-fdiv',
                    'v-fsqrt'
                ]
            )) of
                true -> ("d" ++ al_str(al_nth(2, Ins)));
                false -> ""
            end
        end
    end.

%% True for an AIR call opcode whose result 0 is written by the call instruction itself.
xa_be_a64_ev_call_op_p(Op) ->
    ((Op =:= "call") orelse
        (Op =:= "call.u") orelse
        (Op =:= "call.rt") orelse
        (Op =:= "call.clo") orelse
        (Op =:= "h.mv.call") orelse
        (Op =:= "call.ext") orelse
        (Op =:= "call.ext.raw")).

%% `((PATH J 0) ...)` anchor texts of the bound calls of AIR instruction `(bid, idx)` in `bound`, on `acc`.
xa_be_a64_ev_call_anchors(Bound, Bid, Idx, Acc) ->
    case (Bound =:= nil orelse Bound =:= []) of
        true -> Acc;
        false -> case ((al_nth(1, al_car(Bound)) =:= Bid) andalso (al_nth(2, al_car(Bound)) =:= Idx)) of
            true -> xa_be_a64_ev_call_anchors(
                al_cdr(Bound),
                Bid,
                Idx,
                al_cons((" (" ++ (al_nth(3, al_car(Bound)) ++ (" " ++ (al_str(al_nth(0, al_car(Bound))) ++ " 0)")))), Acc)
            );
            false -> xa_be_a64_ev_call_anchors(al_cdr(Bound), Bid, Idx, Acc)
        end
    end.

%% `(def ...)` record texts of the hot runs `hs` on `acc`: result 0 of every AIR instruction with destinations, bound
%% for a call to its machine calls (`x0`, or `d0` for an `f64` / `f32` result) and otherwise to the last register
%% write of its hot range.
xa_be_a64_ev_defs(Hs, V, Afn, Bound, Acc, Bind) ->
    R0 = xa_be_a64_ev_defs_loop(Hs, Hs, V, Afn, Bound, Acc, Bind, #{}, 0),
    al_car(xa_be_a64_ev_defs_loop(Hs, Hs, V, Afn, Bound, al_car(R0), Bind, al_cdr(R0), 1)).

%% Loop of xa-be-a64-ev-defs over the hot runs `hr` (`hs` all of them): pass 0 binds the instructions with code of their
%% own, pass 1 the empty ranges (to a neighbour's unclaimed write), so an own-range write is never taken by a merged
%% neighbour; an anchor register already `claimed` (xa-be-a64-ev-claim-key) binds no other value. Returns `(acc . claimed)`.
xa_be_a64_ev_defs_loop(Hr, Hs, V, Afn, Bound, Acc, Bind, Claimed, Pass) ->
    case (Hr =:= nil orelse Hr =:= []) of
        true -> al_cons(Acc, Claimed);
        false -> case (not ((al_nth(1, al_car(Hr)) < al_nth(2, al_car(Hr))) =:= (Pass =:= 0))) of
            true -> xa_be_a64_ev_defs_loop(al_cdr(Hr), Hs, V, Afn, Bound, Acc, Bind, Claimed, Pass);
            false -> O = al_nth(0, al_car(Hr)),
            Ins = xa_be_a64_ev_air_ins(Afn, al_at(O, 0), al_at(O, 1)),
            Dsts = case ((Ins =:= nil orelse Ins =:= []) orelse
                al_truthy(xa_be_a64_ev_term_p(Afn, al_at(O, 0), al_at(O, 1)))) of
                true -> nil;
                false -> xa_air_inst_dsts(Ins)
            end,
            Op = case (Ins =:= nil orelse Ins =:= []) of
                true -> "";
                false -> xa_be_a64_op_str(xa_air_inst_op(Ins))
            end,
            D0 = case (is_list(Dsts) andalso Dsts =/= []) of
                true -> al_car(Dsts);
                false -> nil
            end,
            FpP = case (not (D0 =:= nil orelse D0 =:= [])) of
                true ->
                    member(al_str(xa_air_v_dst_type(D0)), ["f64", "f32"]);
                false -> nil
            end,
            Rloc = case (D0 =:= nil orelse D0 =:= []) of
                true -> "";
                false -> xa_be_a64_ev_ra_reg(Bind, xa_air_v_dst_name(D0))
            end,
            Fpv = case ((Pass =:= 1) andalso
                (not (D0 =:= nil orelse D0 =:= [])) andalso
                (not al_truthy(xa_be_a64_ev_call_op_p(Op))) andalso
                al_null(xa_be_a64_ev_copy_src(Ins))) of
                true -> xa_be_a64_ev_fused_prev(Afn, Hs, Bind, O, V);
                false -> -1
            end,
            J0 = case ((D0 =:= nil orelse D0 =:= []) orelse al_truthy(xa_be_a64_ev_call_op_p(Op))) of
                true -> -1;
                false -> case ((not al_truthy(xa_be_a64_ev_loc_p(Bind, xa_air_v_dst_name(D0)))) andalso
                    ((Pass =:= 1) orelse (al_str(xa_air_v_dst_type(D0)) =:= "b1"))) of
                    true -> Fpv;
                    false -> case ((al_str(xa_air_v_dst_type(D0)) =:= "b1") andalso
                        (al_nth(1, al_car(Hr)) >= al_nth(2, al_car(Hr)))) of
                        true -> -1;
                        false -> case ((Pass =:= 0) andalso
                            al_truthy(xa_be_a64_ev_fused_next_p(Afn, Hs, Bind, O, Rloc, V, al_car(Hr)))) of
                            true -> -1;
                            false -> Ja = xa_be_a64_ev_anchor(V, al_car(Hr), Hs, Rloc, Afn, Bind),
                            case (Ja >= 0) of
                                true -> Ja;
                                false -> Fpv
                            end
                        end
                    end
                end
            end,
            AliasP = ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (not al_null(xa_be_a64_ev_copy_src(Ins))) andalso
                (xa_be_a64_ev_last_def(V, al_nth(1, al_car(Hr)), al_nth(2, al_car(Hr)), "") < 0)),
            C0 = ((J0 >= 0) andalso maps:is_key(xa_be_a64_ev_claim_key(V, J0, Rloc), Claimed)),
            Jr = case al_truthy(C0) of
                true -> xa_be_a64_ev_run_of(Hs, J0);
                false -> nil
            end,
            J = case al_truthy(AliasP) of
                true -> -1;
                false -> case (not al_truthy(C0)) of
                    true -> J0;
                    false -> case (Jr =:= nil orelse Jr =:= []) of
                        true -> -1;
                        false -> xa_be_a64_ev_last_free(V, al_nth(1, Jr), al_nth(2, Jr), Claimed)
                    end
                end
            end,
            Src = case al_truthy(AliasP) of
                true -> xa_be_a64_ev_copy_src(Ins);
                false -> nil
            end,
            Dsa = case ((D0 =:= nil orelse D0 =:= []) orelse
                al_truthy(xa_be_a64_ev_call_op_p(Op)) orelse
                (not al_null(xa_be_a64_ev_copy_src(Ins))) orelse
                (Pass =:= 1)) of
                true -> nil;
                false ->
                    X = maps:get(al_cons(al_at(O, 0), al_at(O, 1)), al_at(Bind, 11), nil),
                    case (X =:= nil orelse X =:= []) of
                        true -> nil;
                        false -> X
                    end
            end,
            Anch0 = case (D0 =:= nil orelse D0 =:= []) of
                true -> nil;
                false -> case al_truthy(xa_be_a64_ev_call_op_p(Op)) of
                    true -> xa_be_a64_ev_call_anchors(Bound, al_at(O, 0), al_at(O, 1), nil);
                    false -> case (J >= 0) of
                        true -> [(" (main " ++ (al_str(J) ++ " 0)"))];
                        false -> case (not (Src =:= nil orelse Src =:= [])) of
                            true -> [" (main -1 0)"];
                            false -> nil
                        end
                    end
                end
            end,
            Anch = xa_append_fast(xa_be_a64_ev_dup_texts(Dsa, nil), Anch0),
            Loc = case al_truthy(xa_be_a64_ev_call_op_p(Op)) of
                true -> case al_truthy(FpP) of
                    true -> "d0";
                    false -> "x0"
                end;
                false -> case (J >= 0) of
                    true -> xa_be_a64_ev_anchor_reg(al_at(V, J), Rloc);
                    false -> case (not (Src =:= nil orelse Src =:= [])) of
                        true -> ("=" ++ al_str(Src));
                        false -> case (is_list(Dsa) andalso Dsa =/= []) of
                            true -> al_cdr(al_car(Dsa));
                            false -> ""
                        end
                    end
                end
            end,
            A1 = case (Anch =:= nil orelse Anch =:= []) of
                true -> Acc;
                false -> al_cons((" (" ++ (xa_ir_sexp_esc(al_str(xa_air_v_dst_name(D0))) ++ (" (" ++ (xa_join_rev(Anch) ++ (") " ++ (xa_ir_sexp_esc(Loc) ++ ")")))))), Acc)
            end,
            C1 = case (J >= 0) of
                true -> al_put(Claimed, xa_be_a64_ev_claim_key(V, J, Rloc), true);
                false -> Claimed
            end,
            Mv = case (al_truthy(xa_be_a64_ev_call_op_p(Op)) andalso (is_list(Dsts) andalso Dsts =/= [])) of
                true ->
                    xa_be_a64_ev_mv_defs(
                        al_car(Hr),
                        V,
                        al_cdr(Dsts),
                        xa_be_a64_ev_hot_call(Bound, al_at(O, 0), al_at(O, 1)),
                        Bind,
                        1,
                        case al_truthy(FpP) of
                            true -> 0;
                            false -> 1
                        end,
                        case al_truthy(FpP) of
                            true -> 1;
                            false -> 0
                        end,
                        A1,
                        C1
                    );
                false -> al_cons(A1, C1)
            end,
            xa_be_a64_ev_defs_loop(al_cdr(Hr), Hs, V, Afn, Bound, al_car(Mv), Bind, al_cdr(Mv), Pass)
        end
    end.

%% Anchor texts ` (dup J 0 "REG")` of the duplicate anchors `ds` (`((J . REG) ...)`), on `acc`.
xa_be_a64_ev_dup_texts(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false ->
            xa_be_a64_ev_dup_texts(
                al_cdr(Ds),
                al_cons(xa_cat4(" (dup ", al_str(al_car(al_car(Ds))), " 0 ", (xa_ir_sexp_esc(al_cdr(al_car(Ds))) ++ ")")), Acc)
            )
    end.

%% Map `(bid . idx) -> ((J . REG) ...)` of the duplicate runs of the final owners own[j, n) (`(vec bid idx nil K)`,
%% K > 0): the last register write of each run that is no x29 address computation (the copy's computed value), REG
%% the register it writes; runs of no instruction with a result get none.
xa_be_a64_ev_dup_anchors(V, Own, Afn, J, N, M) ->
    case (J >= N) of
        true -> M;
        false ->
            O = al_at(Own, J),
            case (al_truthy(xa_be_a64_ev_dup_p(O)) andalso (al_at(O, 3) > 0)) of
                true ->
                    E = xa_be_a64_ev_same_run(Own, J, N, O),
                    Ins = xa_be_a64_ev_air_ins(Afn, al_at(O, 0), al_at(O, 1)),
                    Ds = case ((Ins =:= nil orelse Ins =:= []) orelse
                        al_truthy(xa_be_a64_ev_term_p(Afn, al_at(O, 0), al_at(O, 1))) orelse
                        (not al_null(xa_be_a64_ev_copy_src(Ins)))) of
                        true -> nil;
                        false -> xa_air_inst_dsts(Ins)
                    end,
                    Ja = case (is_list(Ds) andalso Ds =/= []) of
                        true -> xa_be_a64_ev_last_dup_loop(V, J, E, -1);
                        false -> -1
                    end,
                    R = case (Ja >= 0) of
                        true -> xa_be_a64_ev_anchor_reg(al_at(V, Ja), "");
                        false -> ""
                    end,
                    K = al_cons(al_at(O, 0), al_at(O, 1)),
                    xa_be_a64_ev_dup_anchors(
                        V,
                        Own,
                        Afn,
                        E,
                        N,
                        case ((Ja < 0) orelse (R =:= "") orelse al_truthy(member(R, ["x16", "x17"]))) of
                            true -> M;
                            false ->
                                al_put(M, K, al_cons(al_cons(Ja, R), case maps:is_key(K, M) of
                            true -> maps:get(K, M, nil);
                            false -> nil
                        end))
                        end
                    );
                false -> xa_be_a64_ev_dup_anchors(V, Own, Afn, al_wrap((J + 1)), N, M)
            end
    end.

%% `(j . path)` of the hot-path machine call bound to AIR call `(bid, idx)` in `bound` (`(j bid idx path flags)`), or
%% `(-1 . "main")`.
xa_be_a64_ev_hot_call(Bound, Bid, Idx) ->
    case (Bound =:= nil orelse Bound =:= []) of
        true -> al_cons(-1, "main");
        false -> case al_truthy(begin
            B = al_car(Bound),
            ((al_nth(1, B) =:= Bid) andalso (al_nth(2, B) =:= Idx) andalso (not (al_nth(3, B) =:= "slow")))
        end) of
            true -> al_cons(al_nth(0, al_car(Bound)), al_nth(3, al_car(Bound)));
            false -> xa_be_a64_ev_hot_call(al_cdr(Bound), Bid, Idx)
        end
    end.

%% Index of the first `csel` of v[s, e) selecting register `xk` (the multi-value receive of result `k`), or -1.
xa_be_a64_ev_recv_csel(V, S, E, K) ->
    case (S >= E) of
        true -> -1;
        false -> case ((al_car(al_at(V, S)) =:= csel) andalso (al_nth(2, al_at(V, S)) =:= K)) of
            true -> S;
            false -> xa_be_a64_ev_recv_csel(V, al_wrap((S + 1)), E, K)
        end
    end.

%% True when `ins` is a multi-value receive `csel` selecting a different ABI result register (`rn != k`).
% local
xa_be_a64_ev_other_mv_csel_p(Ins, K) ->
    ((is_list(Ins) andalso Ins =/= []) andalso
        (al_car(Ins) =:= csel) andalso
        (al_nth(3, Ins) =:= 16) andalso
        (al_nth(4, Ins) =:= "gt") andalso
        (not (al_nth(2, Ins) =:= K))).

%% Emit `(def ...)` anchors for multi-result AIR call `dsts` from hot machine call `hc`: prefers the result's own
%% receive `csel`, then its last/first write (excluding another result's receive `csel`), else the call itself.
xa_be_a64_ev_mv_defs(H, V, Dsts, Hc, Bind, I, G, F, Acc, Claimed) ->
    case ((Dsts =:= nil orelse Dsts =:= []) orelse (al_car(Hc) < 0)) of
        true -> al_cons(Acc, Claimed);
        false ->
            Cj = al_car(Hc),
            D = al_car(Dsts),
            FpP = member(al_str(xa_air_v_dst_type(D)), ["f64", "f32"]),
            K = case al_truthy(FpP) of
                true -> F;
                false -> G
            end,
            Abi = (case al_truthy(FpP) of
    true -> "d";
    false -> "x"
end ++ al_str(K)),
            Rloc = xa_be_a64_ev_ra_reg(Bind, xa_air_v_dst_name(D)),
            Rl = case (Rloc =:= "") of
                true ->
                    case (K < 8) of
                        true -> Abi;
                        false -> ""
                    end;
                false -> Rloc
            end,
            Jc = case (al_truthy(FpP) orelse (K >= 8)) of
                true -> -1;
                false -> xa_be_a64_ev_recv_csel(V, al_wrap((Cj + 1)), al_nth(2, H), K)
            end,
            J1a = case (Jc >= 0) of
                true -> Jc;
                false -> case (Rl =:= "") of
                    true -> -1;
                    false -> xa_be_a64_ev_last_def(V, al_wrap((Cj + 1)), al_nth(2, H), Rl)
                end
            end,
            J1 = case ((Jc < 0) andalso (J1a >= 0) andalso al_truthy(xa_be_a64_ev_other_mv_csel_p(al_at(V, J1a), K))) of
                true -> -1;
                false -> J1a
            end,
            Ja = case ((J1 >= 0) orelse (K >= 8)) of
                true -> J1;
                false -> xa_be_a64_ev_first_def(V, al_wrap((Cj + 1)), al_nth(2, H), Abi)
            end,
            J = case ((Jc < 0) andalso (Ja >= 0) andalso al_truthy(xa_be_a64_ev_other_mv_csel_p(al_at(V, Ja), K))) of
                true -> -1;
                false -> Ja
            end,
            Rl_1 = case (Jc >= 0) of
                true -> ("x" ++ al_str(al_nth(1, al_at(V, Jc))));
                false -> case (J =:= J1) of
                    true -> Rl;
                    false -> Abi
                end
            end,
            Txt = case (J >= 0) of
                true -> xa_cat4(al_str(J), (" " ++ al_str(I)), ")) ", xa_ir_sexp_esc(Rl_1));
                false -> case (K < 8) of
                    true -> xa_cat4(al_str(Cj), (" " ++ al_str(I)), ")) ", xa_ir_sexp_esc(Abi));
                    false -> nil
                end
            end,
            C1 = case (J >= 0) of
                true -> al_put(Claimed, xa_be_a64_ev_claim_key(V, J, Rl_1), true);
                false -> Claimed
            end,
            xa_be_a64_ev_mv_defs(
                H,
                V,
                al_cdr(Dsts),
                Hc,
                Bind,
                al_wrap((I + 1)),
                case al_truthy(FpP) of
                    true -> G;
                    false -> al_wrap((G + 1))
                end,
                case al_truthy(FpP) of
                    true -> al_wrap((F + 1));
                    false -> F
                end,
                case (Txt =:= nil orelse Txt =:= []) of
                    true -> Acc;
                    false ->
                        al_cons(xa_cat4(
                    " (",
                    xa_ir_sexp_esc(al_str(xa_air_v_dst_name(D))),
                    (" ( (" ++ (al_cdr(Hc) ++ " ")),
                    (Txt ++ ")")
                ), Acc)
                end,
                C1
            )
    end.

%% `(def ...)` texts on `acc` of the block parameters of `afn` from block `b` with a register RA location: `(main -2 0)`
%% records the register a parameter takes at its block's entry (where the verifier renames each edge argument).
xa_be_a64_ev_param_defs(Afn, B, Bind, Acc) ->
    Blks = xa_air_fn_blocks(Afn),
    case (B >= xa_air_v_nblks(Blks)) of
        true -> Acc;
        false ->
            xa_be_a64_ev_param_defs(
                Afn,
                al_wrap((B + 1)),
                Bind,
                xa_be_a64_ev_param_defs_loop(xa_air_blk_params(xa_air_v_blk_at(Blks, B)), Bind, Acc)
            )
    end.

%% xa-be-a64-ev-param-defs over one block's parameter list `ps` (records register or GC-slot RA location).
xa_be_a64_ev_param_defs_loop(Ps, Bind, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            Nm = xa_air_v_param_name(al_car(Ps)),
            R0 = xa_be_a64_ev_ra_reg(Bind, Nm),
            R = case (not (R0 =:= "")) of
                true -> R0;
                false ->
                    Vid = xa_air_ra_vmap_get(al_at(Bind, 7), Nm),
                    Loc = case (Vid =:= nil orelse Vid =:= []) of
                        true -> nil;
                        false -> xa_be_a64_ra_loc(al_at(Bind, 8), Vid)
                    end,
                    case ((is_list(Loc) andalso Loc =/= []) andalso
                        (al_car(Loc) =:= 'gc-slot') andalso
                        is_number(al_nth(1, Loc)) andalso
                        (al_nth(1, Loc) >= 0)) of
                        true -> ("g" ++ al_str(al_wrap((-16 - al_wrap((8 * al_nth(1, Loc)))))));
                        false -> case ((is_list(Loc) andalso Loc =/= []) andalso
                            (al_car(Loc) =:= 'raw-slot') andalso
                            is_number(al_nth(1, Loc)) andalso
                            (al_nth(1, Loc) >= 0)) of
                            true -> Off = maps:get(al_nth(1, Loc), xa_be_a64_fr_raw_map(al_at(Bind, 12)), nil),
                            case (is_number(Off) andalso (Off =< -16) andalso ((al_wrap((0 - Off)) band 7) =:= 0)) of
                                true -> ("g" ++ al_str(Off));
                                false -> ""
                            end;
                            false -> ""
                        end
                    end
            end,
            xa_be_a64_ev_param_defs_loop(
                al_cdr(Ps),
                Bind,
                case (R =:= "") of
                    true -> Acc;
                    false -> al_cons(xa_cat4(" (", xa_ir_sexp_esc(al_str(Nm)), " ( (main -2 0)) ", (xa_ir_sexp_esc(R) ++ ")")), Acc)
                end
            )
    end.

%% True when the AIR instruction after owner `o` in its block has an empty hot range among the runs `hs`, is no identity
%% copy or call, and its first destination's RA register `rn` is the one `o`'s range `h` computes: `rn` is `o`'s own
%% register `rloc`, or the range writes `rn` after its last write of `rloc` (the lowering of `o` emitted the fused
%% instruction of its user, such as a shift folded into a shifted-operand `orr` or a multiply into a `madd`, whose
%% value is the user's).
xa_be_a64_ev_fused_next_p(Afn, Hs, Bind, O, Rloc, V, H) ->
    Nx = xa_be_a64_ev_air_ins(Afn, al_at(O, 0), al_wrap((al_at(O, 1) + 1))),
    R = xa_be_a64_ev_run_at(Hs, al_at(O, 0), al_wrap((al_at(O, 1) + 1))),
    Ds = case ((Nx =:= nil orelse Nx =:= []) orelse
        al_truthy(xa_be_a64_ev_term_p(Afn, al_at(O, 0), al_wrap((al_at(O, 1) + 1))))) of
        true -> nil;
        false -> xa_air_inst_dsts(Nx)
    end,
    Rn = case (is_list(Ds) andalso Ds =/= []) of
        true -> xa_be_a64_ev_ra_reg(Bind, xa_air_v_dst_name(al_car(Ds)));
        false -> ""
    end,
    case (is_list(R) andalso R =/= []) of
        true ->
            case (al_nth(1, R) >= al_nth(2, R)) of
                true ->
                    case (is_list(Ds) andalso Ds =/= []) of
                        true ->
                            case al_null(xa_be_a64_ev_copy_src(Nx)) of
                                true ->
                                    case (not (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "b1")) of
                                        true ->
                                            case (not al_truthy(xa_be_a64_ev_call_op_p(xa_be_a64_op_str(xa_air_inst_op(Nx))))) of
                                                true ->
                                                    case ((not (Rn =:= "")) andalso (Rn =:= Rloc)) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            case ((not (Rn =:= "")) andalso
                                                                (xa_be_a64_ev_last_def(V, al_nth(1, H), al_nth(2, H), Rn) > case (Rloc =:= "") of
                                                                    true -> -1;
                                                                    false -> xa_be_a64_ev_last_def(V, al_nth(1, H), al_nth(2, H), Rloc)
                                                                end)) of
                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                _ ->
                                                                    begin
                                                                        Jw = xa_be_a64_ev_last_def(V, al_nth(1, H), al_nth(2, H), ""),
                                                                        ((not (Rloc =:= "")) andalso
                                                                            (xa_be_a64_ev_last_def(V, al_nth(1, H), al_nth(2, H), Rloc) < 0) andalso
                                                                            (Jw >= 0) andalso
                                                                            (Jw =:= al_wrap((al_nth(2, H) - 1))) andalso
                                                                            (not al_truthy(member(xa_be_a64_ev_anchor_reg(al_at(V, Jw), ""), ["x16", "x17"]))) andalso
                                                                            (not al_truthy(xa_be_a64_ev_has_call_p(V, al_nth(1, H), al_nth(2, H)))) andalso
                                                                            (not al_truthy(xa_be_a64_ev_call_op_p(xa_be_a64_op_str(xa_air_inst_op(xa_be_a64_ev_air_ins(Afn, al_at(O, 0), al_at(O, 1))))))))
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

%% True when v[s, e) holds a call.
xa_be_a64_ev_has_call_p(V, S, E) ->
    case (S >= E) of
        true -> nil;
        false -> case al_truthy(member(al_car(al_at(V, S)), [bl, blr])) of
            true -> true;
            false -> xa_be_a64_ev_has_call_p(V, al_wrap((S + 1)), E)
        end
    end.

%% Anchor index in the range of the AIR instruction just before owner `o` when `o` (an empty range) is the user that
%% instruction's lowering computed (xa-be-a64-ev-fused-next-p): the range's last register write (into `o`'s register,
%% or the register its edge argument goes to); else -1.
xa_be_a64_ev_fused_prev(Afn, Hs, Bind, O, V) ->
    Po = case (al_at(O, 1) > 0) of
        true -> al_vec([al_at(O, 0), al_wrap((al_at(O, 1) - 1)), al_at(O, 2)]);
        false -> nil
    end,
    Ph = case (Po =:= nil orelse Po =:= []) of
        true -> nil;
        false -> xa_be_a64_ev_run_at(Hs, al_at(Po, 0), al_at(Po, 1))
    end,
    Pi = case (Po =:= nil orelse Po =:= []) of
        true -> nil;
        false -> xa_be_a64_ev_air_ins(Afn, al_at(Po, 0), al_at(Po, 1))
    end,
    Pd = case (Pi =:= nil orelse Pi =:= []) of
        true -> nil;
        false -> xa_air_inst_dsts(Pi)
    end,
    Prl = case (is_list(Pd) andalso Pd =/= []) of
        true -> xa_be_a64_ev_ra_reg(Bind, xa_air_v_dst_name(al_car(Pd)));
        false -> ""
    end,
    case ((is_list(Ph) andalso Ph =/= []) andalso
        (al_nth(1, Ph) < al_nth(2, Ph)) andalso
        (not (Prl =:= "")) andalso
        al_truthy(xa_be_a64_ev_fused_next_p(Afn, Hs, Bind, Po, Prl, V, Ph))) of
        true -> xa_be_a64_ev_last_def(V, al_nth(1, Ph), al_nth(2, Ph), "");
        false -> -1
    end.

%% The hot run of AIR position `(bid, idx)` in `hs`, or nil.
xa_be_a64_ev_run_at(Hs, Bid, Idx) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            O = al_nth(0, al_car(Hs)),
            ((is_tuple(O) andalso element(1, O) =:= al_vec) andalso
                (al_at(O, 0) =:= Bid) andalso
                (al_at(O, 1) =:= Idx))
        end) of
            true -> al_car(Hs);
            false -> xa_be_a64_ev_run_at(al_cdr(Hs), Bid, Idx)
        end
    end.

%% Operand name of a one-operand identity AIR instruction (a bit reinterpretation, move, refinement, or `l.fix.word` of
%% a tag-0 word) lowered to no code, whose result therefore shares its operand's register; else nil.
xa_be_a64_ev_copy_src(Ins) ->
    Op = xa_be_a64_op_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    A0 = case (is_list(Args) andalso Args =/= []) of
        true -> al_car(Args);
        false -> nil
    end,
    case ((is_list(Args) andalso Args =/= []) andalso
        al_null(al_cdr(Args)) andalso
        (xa_air_v_op_tag(A0) =:= var) andalso
        ((Op =:= "l.val.bits") orelse
            (Op =:= "l.bits.val") orelse
            (Op =:= "l.bitcast") orelse
            (Op =:= "l.mov") orelse
            (Op =:= "h.refine") orelse
            ((Op =:= "l.fix.word") andalso
                al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(Ins), "tag0"))))) of
        true -> xa_air_v_op_arg1(A0);
        false -> nil
    end.

%% True when `(bid, idx)` names the terminator of its block.
xa_be_a64_ev_term_p(Afn, Bid, Idx) ->
    (Idx =:= xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(Afn), Bid)))).

%% The ` (ev 1 (csp-v1 N PEND (imap (fn NAME) ...) (def ...) (use) (calls ...) (site ...) ...) [(tier2-v1 ...)])`
%% element of one dump entry, bound to its compiled AIR-L function (ranges and defs for every function, with or without
%% a site: alien-ir-verify checks every AIR-bearing entry against its full binding): `bind` is
%% `(vec air-fn mfn ra-res emit-ord fn-lbl-map marked-emitted-ir clean-ir vmap locations block-labels owners dup-anchors)`,
%% `owners` the per-pass owners of the final instructions (xa-be-a64-own-chain), `dup-anchors` the slot
%% xa-be-a64-ev-defs reads the duplicate anchors from (filled here, xa-be-a64-ev-dup-anchors).
xa_be_a64_csp_bind_ev(IrList, Bind, Xcmdata) ->
    Afn = al_at(Bind, 0),
    V = xa_air_list_to_vec(IrList),
    N = al_len(V),
    Sp = xa_be_a64_ev_split(al_at(Bind, 5), -1, -1, nil, nil, nil, nil),
    Ev = xa_air_list_to_vec(al_car(Sp)),
    Pos = xa_be_a64_ev_pos_map(al_at(Bind, 3), 0, #{}),
    Evo = xa_air_list_to_vec(al_cdr(Sp)),
    Own0 = xa_be_a64_ev_sw_prefix(V, al_at(Bind, 10), Ev, Evo),
    BlM = xa_be_a64_ev_blk_lbls(al_at(Bind, 9), al_at(Bind, 3), #{}),
    Own0a = xa_be_a64_ev_force_lbls(IrList, xa_be_a64_ev_late_pro(Own0, nil, nil), BlM, nil),
    Own0b = xa_be_a64_ev_stubs(IrList, Own0a, nil, nil, nil, xa_be_a64_ev_br_owners(IrList, Own0a, #{})),
    Own2 = xa_be_a64_ev_final_owners(V, IrList, Own0b, Pos),
    Own = xa_be_a64_ev_dup_check(V, xa_be_a64_ev_call_own(V, Own2, Afn, al_at(Bind, 4), 0, N), 0, N, nil),
    Kv = xa_be_a64_ev_keys(Own, Pos, 0, N, nil),
    Runs = xa_be_a64_ev_runs(Own, Kv, 0, N, 0, nil),
    Fp = xa_be_a64_csp_ev_frame(V),
    Cr = xa_be_a64_ev_calls(V, 0, N, Own, Kv, Afn, al_at(Bind, 1), Runs, al_at(Bind, 4), #{}, nil, nil),
    Seq = xa_be_a64_ev_seq(Runs, Afn, N, nil, 0, #{}, nil),
    Imap = xa_be_a64_ev_seq_text(Seq, Afn, Runs, nil),
    Sp_1 = xa_be_a64_csp_ev_spans(V, 0, N, nil, nil, nil),
    Sites = xa_be_a64_ev_sites(
        V,
        Sp_1,
        N,
        al_car(Fp),
        al_cdr(Cr),
        xa_be_a64_csp_ev_sites(V, Sp_1, 0, N, al_car(Fp), nil, xa_be_a64_ev_ordinary(al_cdr(Cr), #{}))
    ),
    Csp = xa_cat5(
        xa_cat4("(csp-v1 ", al_str(al_car(Fp)), " ", al_str(al_cdr(Fp))),
        xa_cat4(" (imap (fn ", xa_ir_sexp_esc(al_str(xa_air_fn_name(Afn))), ")", xa_join_rev(Imap)),
        xa_cat3(
            ") (def",
            xa_join_rev(
                xa_be_a64_ev_param_defs(
                    Afn,
                    0,
                    Bind,
                    xa_be_a64_ev_defs(
                        xa_be_a64_ev_sel_runs(Seq, nil, nil),
                        V,
                        Afn,
                        al_cdr(Cr),
                        nil,
                        al_put(Bind, 11, xa_be_a64_ev_dup_anchors(V, Own, Afn, 0, N, #{}))
                    )
                )
            ),
            ") (use) (calls"
        ),
        xa_join_chunks(al_car(Cr)),
        xa_cat3(")", xa_join_rev(Sites), ")")
    ),
    T2 = xa_be_a64_tier2_dump_ev(Afn, IrList),
    Ro = case ((not (T2 =:= "")) andalso (xa_be_a64_tier2_out_bytes(Afn) > 0)) of
        true -> xa_be_a64_t2_fmt_rodata(IrList, Xcmdata);
        false -> ""
    end,
    (" (ev 1 " ++ (Csp ++ case (T2 =:= "") of
    true -> ")";
    false -> (" " ++ (T2 ++ (Ro ++ ")")))
end)).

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

al_f64(X) when is_float(X) -> X;
al_f64(X) when is_integer(X) ->
    try float(X)
    catch
        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;
        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end
    end;
al_f64(S) when is_list(S) ->
    case string:to_float(S) of
        {F, _} when is_float(F) -> F;
        _ -> al_f64(al_int(S))
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

