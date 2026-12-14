% [Alien pure view (erlang) | 225 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_x64_leaf_int_fty_p/1, xa_be_x64_leaf_sig_ok_p/3, xa_be_x64_leaf_fix_regs/3, xa_be_x64_leaf_in_p/2, xa_be_x64_leaf_air_op_ok_p/1, xa_be_x64_leaf_add_defs/2, xa_be_x64_leaf_names/2, xa_be_x64_leaf_inst_rule/4, xa_be_x64_leaf_air_insts/5, xa_be_x64_leaf_bref_p/1, xa_be_x64_leaf_air_blks/5, xa_be_x64_leaf_zip_srcs/3, xa_be_x64_leaf_edge_srcs/3, xa_be_x64_leaf_bparam_rules/3, xa_be_x64_leaf_param_rules/3, xa_be_x64_leaf_fix_opnd_p/2, xa_be_x64_leaf_all_fix_p/2, xa_be_x64_leaf_fm_init/2, xa_be_x64_leaf_fm_sweep/3, xa_be_x64_leaf_fm_fix/3, xa_be_x64_leaf_all_val_p/1, xa_be_x64_leaf_air_ok_p/3, xa_be_x64_leaf_reg_ok_p_win/2, xa_be_x64_leaf_reg_ok_p/1, xa_be_x64_leaf_xmm_ok_p/2, xa_be_x64_leaf_mins_ok_p_opts/3, xa_be_x64_leaf_mins_ok_p/2, xa_be_x64_leaf_flags_use_p/1, xa_be_x64_leaf_all_flags/0, xa_be_x64_leaf_flags_def/1, xa_be_x64_leaf_minus/3, xa_be_x64_leaf_label_tails/2, xa_be_x64_leaf_flags_dead_p/4, xa_be_x64_leaf_reads_reg_p/2, xa_be_x64_leaf_any_reads_p/2, xa_be_x64_leaf_stack_chk_p/1, xa_be_x64_leaf_tag_chk_p/2, xa_be_x64_leaf_drop_reg/3, xa_be_x64_leaf_strip_head/5, xa_be_x64_leaf_strip_dbg/2, xa_be_x64_leaf_strip_gs224/2, xa_be_x64_leaf_label_map/5, xa_be_x64_leaf_refs_p/2, xa_be_x64_leaf_split/4, xa_be_x64_leaf_blk_map/2, xa_be_x64_leaf_next_map/2, xa_be_x64_leaf_blk_succs/3, xa_be_x64_leaf_reach/5, xa_be_x64_leaf_ret_conv/1, xa_be_x64_leaf_emit_insts/6, xa_be_x64_leaf_emit_blks/6, xa_be_x64_leaf_ends_p/1, xa_be_x64_leaf_clone_ir_opts/7, xa_be_x64_leaf_clone_ir/6, xa_be_x64_emit_export_c_tramp_leaf_err/6, xa_be_x64_emit_export_c_tramp_leaf/5, xa_be_x64_leaf_target_p/1, xa_be_x64_leaf_first_lbl/1, xa_be_x64_leaf_index/3, xa_be_x64_emit_export_c_tramps_loop_opt/7, xa_be_x64_emit_export_c_tramps_loop_opt2/8, xa_be_x64_emit_export_c_tramps_loop/6, xa_be_x64_emit_export_c_tramps_td_data/8, xa_be_x64_emit_export_c_tramps_td/7, xa_be_x64_leaf_st_clone/3, xa_be_x64_leaf_st_air/3, xa_be_x64_leaf_st_ir/1, xa_be_x64_leaf_st_loop_src/2, xa_be_x64_leaf_st_redef_fn/0, xa_be_x64_leaf_st_dup_blk_fn/0, xa_be_x64_leaf_st_loop/2, xa_be_x64_leaf_selftest/0, xa_be_x64_leaf_selftest_cases_m/4, xa_be_x64_leaf_selftest_cases_a/6, xa_be_x64_win64_life_wrap0/2, xa_be_x64_emit_tc_r15_lib_helpers/0, xa_be_x64_emit_lib_lifecycle_wrappers_td_opt/3, xa_be_x64_emit_lib_lifecycle_wrappers_td/2, xa_be_x64_emit_x64_c_main_td/3, xa_be_x64_resolve_cb_lbl/2, xa_be_x64_cb_norm_params/2, xa_be_x64_emit_callback_tramps_loop/4, xa_be_x64_emit_callback_tramps/3, xa_be_x64_v_binop_opc_16/2, xa_be_x64_v_fast_sqrt/7, xa_be_x64_emit_v_sqrt_mem/7, xa_be_x64_v_mem_form/6, xa_be_x64_v_mem_addr/7, xa_be_x64_ra_op_gpr/3, xa_be_x64_ra_op_xmm/3, xa_be_x64_wide_inst_bad_p/4, xa_be_x64_wide_bcast_bad_p/4, xa_be_x64_wide_mem_bad_p/4, xa_be_x64_wide_unlowered_p/3, xa_be_x64_wide_spill_loop/4, xa_be_x64_wide_unlowered_blks/6, xa_be_x64_wide_unlowered_insts/5, xa_be_x64_v_kind/2, xa_be_x64_v_ext_disp/1, xa_be_x64_v_mem_emit/5, xa_be_x64_v_addr/7, xa_be_x64_v_fast_i32_mul/5, xa_be_x64_v_fast_i32_minmax/6, xa_be_x64_v_fast_broadcast_16/7, xa_be_x64_simd_int_minmax/3, xa_be_x64_simd_flt_lane_opc/2, xa_be_x64_simd_flt_lane_binop/7, xa_be_x64_vsib_fold_fn/1, xa_be_x64_vsf_blks/7, xa_be_x64_vsf_cand/2, xa_be_x64_vsf_off_var/1, xa_be_x64_vsf_pick/7, xa_be_x64_vsf_keep/5, xa_be_x64_vsf_insts/5, xa_be_x64_tier2_max_insts/5, xa_be_x64_tier2_max_blks/5, xa_be_x64_tier2_out_bytes_tgt/2, xa_be_x64_tier2_out_bytes/1, xa_be_x64_ir_has_tier2_in_p/1, xa_be_x64_tier2_in_p_tgt/2, xa_be_x64_tier2_in_p/1, xa_be_x64_entry_split_v2/11, xa_be_x64_load_tier2_params/3, xa_be_x64_emit_entry_params_v2/8, xa_be_x64_split_call_args_lay/11, xa_be_x64_store_tier2_args/6, xa_be_x64_emit_abi_args_setup/11, xa_be_x64_emit_recv_raw_mv/5, xa_be_x64_lower_abi_call/10, xa_be_x64_raw_mv_fp_limit/1, xa_be_x64_mir_dump_root/0, xa_be_x64_t2_join/2, xa_be_x64_t2_fmt_layout/4, xa_be_x64_t2_scan_entry/5, xa_be_x64_t2_scan_calls/4, xa_be_t2_in_vid_map/4, xa_be_t2_op_vid/1, xa_be_t2_call_vid_map/4, xa_be_t2_collect_air_calls/5, xa_be_t2_collect_air_calls_i/5, xa_be_x64_t2_fmt_entry_rows/3, xa_be_x64_t2_fmt_call_slots/3, xa_be_x64_t2_fmt_calls/3, xa_be_t2_fmt_section/5, xa_be_t2_str_list/2, xa_be_x64_t2_collect_ro_lbls/2, xa_be_x64_t2_rodata_scan/4, xa_be_x64_t2_fmt_rodata/2, xa_be_x64_tier2_dump_ev_tgt_data/4, xa_be_x64_tier2_dump_ev_tgt/3, xa_be_x64_tier2_dump_ev_data/3, xa_be_x64_tier2_dump_ev/2, xa_be_x64_lower_isa/8, xa_x64_media_leaf_ir/1, xa_x64_compile_media_leaf/2, xa_be_x64_sha1_hw_ir/3, xa_be_x64_fpx_preconds/1, xa_be_x64_fpx_user_table/0, xa_be_x64_legalize_fpx/3, xa_be_x64_lower_fma_op/4, xa_be_x64_fpx_require/2, xa_be_x64_sdot_temp/1, xa_be_x64_emit_vsdot/8, xa_be_x64_mir_dump_rt_air/1]).

%% Report whether an FFI scalar type is one the leaf entry tags in place: i64/int and u64/c-ptr after a 61-bit range
%% check, i32/u32 always.
xa_be_x64_leaf_int_fty_p(Fty) ->
    ((Fty =:= "i64") orelse
        (Fty =:= "int") orelse
        (Fty =:= "u64") orelse
        (Fty =:= "c-ptr") orelse
        (Fty =:= "i32") orelse
        (Fty =:= "u32")).

%% Check an export-c signature against the leaf entry: at most 6 integer/pointer/bool params (all in rdi..r9) and an
%% i64/int/bool/void return; f64/f32/c-str params or returns keep the general trampoline.
xa_be_x64_leaf_sig_ok_p(Params, RetTy, N) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> ((RetTy =:= "i64") orelse (RetTy =:= "int") orelse (RetTy =:= "bool") orelse (RetTy =:= "void"));
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            case ((N < 6) andalso (al_truthy(xa_be_x64_leaf_int_fty_p(Fty)) orelse (Fty =:= "bool"))) of
                true -> xa_be_x64_leaf_sig_ok_p(al_cdr(Params), RetTy, al_wrap((N + 1)));
                false -> nil
            end
    end.

%% Return the SysV argument registers holding tagged fixnums once the leaf entry tagged the integer/pointer params
%% (bool params hold nil/t and are left out).
xa_be_x64_leaf_fix_regs(Params, Gi, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            xa_be_x64_leaf_fix_regs(
                al_cdr(Params),
                al_wrap((Gi + 1)),
                case al_truthy(xa_be_x64_leaf_int_fty_p(xa_be_x64_param_fty(al_car(Params)))) of
                    true -> al_cons(al_nth(Gi, [7, 6, 2, 1, 8, 9]), Acc);
                    false -> Acc
                end
            )
    end.

%% Tail-recursively test whether x is equal to an element of xs.
xa_be_x64_leaf_in_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xa_be_x64_leaf_in_p(X, al_cdr(Xs))
        end
    end.

%% Report whether an AIR-L opcode may appear in a leaf body: constants, pinned refinements, tag/untag, select,
%% integer ALU, bit counts and compares (no memory, TC, allocation, call, division, overflow branch or check).
xa_be_x64_leaf_air_op_ok_p(Op) ->
    xa_be_x64_leaf_in_p(
        Op,
        [
            "h.const",
            "h.refine",
            "l.val.bits",
            "l.fix.word",
            "l.select",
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
            "l.clz",
            "l.ctz",
            "l.popcnt",
            "l.bswap",
            "l.rotr32",
            "l.eq",
            "l.ne",
            "l.lt",
            "l.le",
            "l.gt",
            "l.ge",
            "l.ult",
            "l.ule",
            "l.ugt",
            "l.uge",
            "l.zext",
            "l.sext",
            "l.trunc"
        ]
    ).

%% Add every SSA name defined by dsts (instruction destinations or block parameters) to defs, returning 'fail when a
%% name is missing or already defined.
xa_be_x64_leaf_add_defs(Dsts, Defs) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> Defs;
        false ->
            Nm = xa_air_v_dst_name(al_car(Dsts)),
            case ((Nm =:= nil orelse Nm =:= []) orelse maps:is_key(Nm, Defs)) of
                true -> fail;
                false -> xa_be_x64_leaf_add_defs(al_cdr(Dsts), al_put(Defs, Nm, true))
            end
    end.

%% Return the SSA names of a parameter list in order.
xa_be_x64_leaf_names(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_x64_leaf_names(al_cdr(Ps), al_cons(xa_air_v_param_name(al_car(Ps)), Acc))
    end.

%% Prepend the fixnum rule (dst . source operands) of one leaf instruction onto rules: l.fix.word and an in-range
%% integer h.const always yield a tagged fixnum, h.refine and l.select do when every source does.
xa_be_x64_leaf_inst_rule(Op, Args, D0, Rules) ->
    A0 = case (is_list(Args) andalso Args =/= []) of
        true -> al_car(Args);
        false -> nil
    end,
    case (D0 =:= nil orelse D0 =:= []) of
        true -> Rules;
        false -> case (Op =:= "l.fix.word") of
            true -> al_cons([D0], Rules);
            false -> case (Op =:= "h.const") of
                true -> case ((is_list(A0) andalso A0 =/= []) andalso
                    (al_car(A0) =:= 'imm-i') andalso
                    is_number(al_nth(1, A0)) andalso
                    al_truthy(xa_be_x64_fixnum_fits(al_nth(1, A0)))) of
                    true -> al_cons([D0], Rules);
                    false -> Rules
                end;
                false -> case ((Op =:= "h.refine") andalso (is_list(A0) andalso A0 =/= [])) of
                    true -> al_cons([D0 | [A0]], Rules);
                    false -> case ((Op =:= "l.select") andalso (xa_list_len(Args) =:= 3)) of
                        true -> al_cons(al_cons(D0, al_cdr(Args)), Rules);
                        false -> Rules
                    end
                end
            end
        end
    end.

%% Scan instructions i..n-1 of one leaf candidate block into (defs rules), or 'fail when an instruction is not a
%% whitelisted pure scalar op, an h.const is not an integer/nil/t immediate, or an SSA name is redefined.
xa_be_x64_leaf_air_insts(Insts, I, N, Defs, Rules) ->
    case (I >= N) of
        true -> [Defs, Rules];
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            A0 = case (is_list(Args) andalso Args =/= []) of
                true -> al_car(Args);
                false -> nil
            end,
            Ndefs = xa_be_x64_leaf_add_defs(Dsts, Defs),
            case (not al_truthy(xa_be_x64_leaf_air_op_ok_p(Op))) of
                true -> fail;
                false -> case ((Op =:= "h.const") andalso
                    (not ((is_list(A0) andalso A0 =/= []) andalso
                        ((al_car(A0) =:= 'imm-i') orelse (al_car(A0) =:= 'imm-nil') orelse (al_car(A0) =:= 'imm-t'))))) of
                    true -> fail;
                    false -> case (Ndefs =:= fail) of
                        true -> fail;
                        false -> xa_be_x64_leaf_air_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Ndefs,
                            xa_be_x64_leaf_inst_rule(
                                Op,
                                Args,
                                case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                                    true -> xa_air_v_dst_name(al_car(Dsts));
                                    false -> nil
                                end,
                                Rules
                            )
                        )
                    end
                end
            end
    end.

%% Report whether an AIR-L terminator operand is a block reference (blk-ref name args).
xa_be_x64_leaf_bref_p(O) ->
    ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'blk-ref') andalso al_pairp(al_cdr(O))).

%% Scan blocks b..nb-1 of a leaf candidate, threading st = (defs rules edges rets bparams pnames): instructions, non-entry
%% block parameters as SSA definitions, jump/br edges as (target . args), ret operands, each non-entry block's
%% parameter names, and all of them. Returns 'fail on any other terminator, a multi-value ret, an edge into entry or a
%% block name defined twice (which would bind edges to the wrong parameters).
xa_be_x64_leaf_air_blks(Blks, B, Nb, Entry, St) ->
    case (B >= Nb) of
        true -> St;
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            Dup = ((B > 0) andalso
                (maps:is_key(xa_air_blk_name(Blk), al_nth(4, St)) orelse (xa_air_blk_name(Blk) =:= Entry))),
            Bps = case (B =:= 0) of
                true -> nil;
                false -> xa_air_blk_params(Blk)
            end,
            Bnames = xa_be_x64_leaf_names(Bps, nil),
            Defs1 = xa_be_x64_leaf_add_defs(Bps, al_nth(0, St)),
            Insts = xa_air_blk_insts(Blk),
            Ir = case (Defs1 =:= fail) of
                true -> fail;
                false -> xa_be_x64_leaf_air_insts(Insts, 0, xa_air_v_ninsts(Insts), Defs1, al_nth(1, St))
            end,
            Tm = xa_air_blk_term(Blk),
            Top = xa_air_term_op(Tm),
            Targs = xa_air_term_args(Tm),
            Bpm = case (B =:= 0) of
                true -> al_nth(4, St);
                false -> al_put(al_nth(4, St), xa_air_blk_name(Blk), Bnames)
            end,
            Pns = xa_rev_prepend(Bnames, al_nth(5, St)),
            Edges = al_nth(2, St),
            Rets = al_nth(3, St),
            Rt = case ((Top =:= "br") andalso (xa_list_len(Targs) =:= 3)) of
                true -> al_nth(1, Targs);
                false -> nil
            end,
            Rf = case ((Top =:= "br") andalso (xa_list_len(Targs) =:= 3)) of
                true -> al_nth(2, Targs);
                false -> nil
            end,
            Rj = case ((Top =:= "jump") andalso (xa_list_len(Targs) =:= 1)) of
                true -> al_car(Targs);
                false -> nil
            end,
            case (al_truthy(Dup) orelse (Ir =:= fail)) of
                true -> fail;
                false -> case ((Top =:= "ret") andalso (xa_list_len(Targs) =:= 1)) of
                    true -> xa_be_x64_leaf_air_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Entry,
                        [al_nth(0, Ir), al_nth(1, Ir), Edges, al_cons(al_car(Targs), Rets), Bpm, Pns]
                    );
                    false -> case (Top =:= "trap") of
                        true -> xa_be_x64_leaf_air_blks(
                            Blks,
                            al_wrap((B + 1)),
                            Nb,
                            Entry,
                            [al_nth(0, Ir), al_nth(1, Ir), Edges, Rets, Bpm, Pns]
                        );
                        false -> case (al_truthy(xa_be_x64_leaf_bref_p(Rj)) andalso (not (al_nth(1, Rj) =:= Entry))) of
                            true -> xa_be_x64_leaf_air_blks(
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Entry,
                                [
                                    al_nth(0, Ir),
                                    al_nth(1, Ir),
                                    al_cons(al_cons(al_nth(1, Rj), al_nth(2, Rj)), Edges),
                                    Rets,
                                    Bpm,
                                    Pns
                                ]
                            );
                            false -> case (al_truthy(xa_be_x64_leaf_bref_p(Rt)) andalso
                                al_truthy(xa_be_x64_leaf_bref_p(Rf)) andalso
                                (not (al_nth(1, Rt) =:= Entry)) andalso
                                (not (al_nth(1, Rf) =:= Entry))) of
                                true -> xa_be_x64_leaf_air_blks(
                                    Blks,
                                    al_wrap((B + 1)),
                                    Nb,
                                    Entry,
                                    [
                                        al_nth(0, Ir),
                                        al_nth(1, Ir),
                                        [al_cons(al_nth(1, Rt), al_nth(2, Rt)) | al_cons(al_cons(al_nth(1, Rf), al_nth(2, Rf)), Edges)],
                                        Rets,
                                        Bpm,
                                        Pns
                                    ]
                                );
                                false -> fail
                            end
                        end
                    end
                end
            end
    end.

%% Prepend each argument operand of one edge onto the source list of the target parameter at the same position.
xa_be_x64_leaf_zip_srcs(Pnames, Args, Srcs) ->
    case ((Pnames =:= nil orelse Pnames =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Srcs;
        false ->
            xa_be_x64_leaf_zip_srcs(
                al_cdr(Pnames),
                al_cdr(Args),
                al_put(Srcs, al_car(Pnames), al_cons(al_car(Args), maps:get(al_car(Pnames), Srcs, nil)))
            )
    end.

%% Collect the incoming operands of every non-entry block parameter from edges (target . args) into srcs
%% (param -> operands); 'fail on an unknown target block or an argument-count mismatch.
xa_be_x64_leaf_edge_srcs(Edges, Bpm, Srcs) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> Srcs;
        false ->
            E = al_car(Edges),
            Pnames = maps:get(al_car(E), Bpm, nil),
            case (maps:is_key(al_car(E), Bpm) andalso (xa_list_len(Pnames) =:= xa_list_len(al_cdr(E)))) of
                true -> xa_be_x64_leaf_edge_srcs(al_cdr(Edges), Bpm, xa_be_x64_leaf_zip_srcs(Pnames, al_cdr(E), Srcs));
                false -> fail
            end
    end.

%% Prepend the rule (param . incoming operands) of every non-entry block parameter some edge reaches onto rules
%% (a parameter with no incoming edge is never assumed to hold a fixnum).
xa_be_x64_leaf_bparam_rules(Pnames, Srcs, Rules) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> Rules;
        false ->
            Ss = maps:get(al_car(Pnames), Srcs, nil),
            xa_be_x64_leaf_bparam_rules(
                al_cdr(Pnames),
                Srcs,
                case (Ss =:= nil orelse Ss =:= []) of
                    true -> Rules;
                    false -> al_cons(al_cons(al_car(Pnames), Ss), Rules)
                end
            )
    end.

%% Seed the rules with (param) for every Alien parameter whose FFI type the leaf entry tags as a fixnum.
xa_be_x64_leaf_param_rules(Fps, Params, Rules) ->
    case ((Fps =:= nil orelse Fps =:= []) orelse (Params =:= nil orelse Params =:= [])) of
        true -> Rules;
        false ->
            xa_be_x64_leaf_param_rules(
                al_cdr(Fps),
                al_cdr(Params),
                case al_truthy(xa_be_x64_leaf_int_fty_p(xa_be_x64_param_fty(al_car(Params)))) of
                    true -> al_cons([xa_air_v_param_name(al_car(Fps))], Rules);
                    false -> Rules
                end
            )
    end.

%% Report whether AIR-L operand o is a tagged fixnum val under the candidate map fm (SSA name -> t). An (i n) immediate
%% is a raw i64 word, never a tagged val, so only SSA names count.
xa_be_x64_leaf_fix_opnd_p(O, Fm) ->
    ((is_list(O) andalso O =/= []) andalso
        (al_car(O) =:= var) andalso
        (not al_null(maps:get(al_nth(1, O), Fm, nil)))).

%% Report whether every operand of os is a tagged fixnum under fm.
xa_be_x64_leaf_all_fix_p(Os, Fm) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_x64_leaf_fix_opnd_p(al_car(Os), Fm)) of
            true -> xa_be_x64_leaf_all_fix_p(al_cdr(Os), Fm);
            false -> nil
        end
    end.

%% Seed the candidate map with every rule head.
xa_be_x64_leaf_fm_init(Rules, Fm) ->
    case (Rules =:= nil orelse Rules =:= []) of
        true -> Fm;
        false -> xa_be_x64_leaf_fm_init(al_cdr(Rules), al_put(Fm, al_car(al_car(Rules)), true))
    end.

%% One refinement sweep: drop every candidate that has a source operand which is not a fixnum under fm, returning
%% (fm . changed-p).
xa_be_x64_leaf_fm_sweep(Rules, Fm, Changed) ->
    case (Rules =:= nil orelse Rules =:= []) of
        true -> al_cons(Fm, Changed);
        false ->
            R = al_car(Rules),
            case (al_truthy(maps:get(al_car(R), Fm, nil)) andalso
                (not al_truthy(xa_be_x64_leaf_all_fix_p(al_cdr(R), Fm)))) of
                true -> xa_be_x64_leaf_fm_sweep(al_cdr(Rules), al_put(Fm, al_car(R), nil), true);
                false -> xa_be_x64_leaf_fm_sweep(al_cdr(Rules), Fm, Changed)
            end
    end.

%% Sweep to the greatest fixpoint: each surviving name is a tagged argument, an l.fix.word or in-range integer h.const
%% result, or defined only from surviving names, so by induction over SSA execution it holds a tagged fixnum on every
%% run. 'fail if fuel runs out.
xa_be_x64_leaf_fm_fix(Rules, Fm, Fuel) ->
    R = xa_be_x64_leaf_fm_sweep(Rules, Fm, nil),
    case (not al_truthy(al_cdr(R))) of
        true -> al_car(R);
        false -> case (Fuel =< 0) of
            true -> fail;
            false -> xa_be_x64_leaf_fm_fix(Rules, al_car(R), al_wrap((Fuel - 1)))
        end
    end.

%% Report whether every parameter of ps has AIR type val.
xa_be_x64_leaf_all_val_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(al_car(Ps)), "val")) of
            true -> xa_be_x64_leaf_all_val_p(al_cdr(Ps));
            false -> nil
        end
    end.

%% AIR-L half of the leaf proof for export target fn: val parameters and one val result (what the trampoline passes
%% and untags), SSA, whitelisted pure scalar instructions, jump/br/ret/trap terminators, no edge back into the entry
%% block, one value per ret and, for an i64/int return, a tagged fixnum at every ret. Traps stay to
%% xa-be-x64-leaf-clone-ir, which must prove each one unreachable.
xa_be_x64_leaf_air_ok_p(Fn, Params, RetTy) ->
    Fps = xa_air_fn_params(Fn),
    Rets = xa_air_fn_rets(Fn),
    Blks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blks),
    B0 = case (Nb > 0) of
        true -> xa_air_v_blk_at(Blks, 0);
        false -> nil
    end,
    Defs0 = xa_be_x64_leaf_add_defs(Fps, #{}),
    St = case ((B0 =:= nil orelse B0 =:= []) orelse
        (Defs0 =:= fail) orelse
        (not al_truthy(xa_be_x64_leaf_all_val_p(Fps))) orelse
        (not ((is_list(Rets) andalso Rets =/= []) andalso
            al_null(al_cdr(Rets)) andalso
            al_truthy(xa_air_v_type_is_p(al_car(Rets), "val")))) orelse
        (not (xa_list_len(Fps) =:= xa_list_len(Params))) orelse
        (not (xa_be_x64_leaf_names(xa_air_blk_params(B0), nil) =:= xa_be_x64_leaf_names(Fps, nil)))) of
        true -> fail;
        false ->
            xa_be_x64_leaf_air_blks(
                Blks,
                0,
                Nb,
                xa_air_blk_name(B0),
                [Defs0, xa_be_x64_leaf_param_rules(Fps, Params, nil), nil, nil, #{}, nil]
            )
    end,
    Srcs = case (St =:= fail) of
        true -> fail;
        false -> xa_be_x64_leaf_edge_srcs(al_nth(2, St), al_nth(4, St), #{})
    end,
    Rules = case (Srcs =:= fail) of
        true -> nil;
        false -> xa_be_x64_leaf_bparam_rules(al_nth(5, St), Srcs, al_nth(1, St))
    end,
    Fm = case (Srcs =:= fail) of
        true -> fail;
        false -> xa_be_x64_leaf_fm_fix(Rules, xa_be_x64_leaf_fm_init(Rules, #{}), al_wrap((xa_list_len(Rules) + 1)))
    end,
    case (Fm =:= fail) of
        true -> nil;
        false -> case ((RetTy =:= "i64") orelse (RetTy =:= "int")) of
            true -> xa_be_x64_leaf_all_fix_p(al_nth(3, St), Fm);
            false -> true
        end
    end.

%% Report whether r is a caller-saved GPR a leaf clone may touch: SysV rax/rcx/rdx/rsi/rdi/r8..r11, or Win64
%% rax/rcx/rdx/r8..r11 (rdi and rsi are callee-saved on Win64 and strictly forbidden there).
xa_be_x64_leaf_reg_ok_p_win(R, Win64P) ->
    (is_number(R) andalso
        (((R >= 0) andalso (R =< 2)) orelse
            ((not al_truthy(Win64P)) andalso ((R =:= 6) orelse (R =:= 7))) orelse
            ((R >= 8) andalso (R =< 11)))).

%% Report whether r is a SysV caller-saved scratch GPR.
xa_be_x64_leaf_reg_ok_p(R) ->
    xa_be_x64_leaf_reg_ok_p_win(R, nil).

%% Report whether x is a caller-saved XMM register: xmm0..xmm15 on SysV, xmm0..xmm5 only on Win64 (xmm6..15 nonvol).
xa_be_x64_leaf_xmm_ok_p(X, Win64P) ->
    (is_number(X) andalso
        (X >= 0) andalso
        (X =< case al_truthy(Win64P) of
            true -> 5;
            false -> 15
        end)).

%% Check one clone instruction: register-only integer or scalar SSE2 ops over ABI-volatile GPRs/XMMs, the RIP-relative
%% load of rt_val_t, align16 padding, ret, and branches to clone labels (keys of lm). Any store, memory load, push/pop,
%% rsp/rbp/callee-saved use, call, gs:/TC access, syscall, division, AVX or external branch fails.
xa_be_x64_leaf_mins_ok_p_opts(Ins, Lm, Win64P) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not is_number(Op)) of
        true -> nil;
        false -> case ((Op =:= 0) orelse (Op =:= 21) orelse (Op =:= 51) orelse (Op =:= 191)) of
            true -> true;
            false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                true -> (is_list(al_nth(1, Ins)) andalso maps:is_key(al_nth(2, Ins), Lm));
                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                    true -> maps:is_key(al_nth(1, Ins), Lm);
                    false -> case al_truthy(xa_be_x64_leaf_in_p(
                        Op,
                        [1, 14, 22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 56, 69, 77, 78, 189, 139, 163, 263]
                    )) of
                        true -> case al_truthy(xa_be_x64_leaf_reg_ok_p_win(al_nth(1, Ins), Win64P)) of
                            true ->
                                xa_be_x64_leaf_reg_ok_p_win(al_nth(2, Ins), Win64P);
                            false -> nil
                        end;
                        false -> case al_truthy(xa_be_x64_leaf_in_p(
                            Op,
                            [4, 10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 57, 58, 61, 62, 67, 137, 183, 138, 207, 141]
                        )) of
                            true -> xa_be_x64_leaf_reg_ok_p_win(al_nth(1, Ins), Win64P);
                            false -> case (Op =:= 148) of
                                true -> case al_truthy(xa_be_x64_leaf_reg_ok_p_win(al_nth(1, Ins), Win64P)) of
                                    true ->
                                        case al_truthy(xa_be_x64_leaf_reg_ok_p_win(al_nth(2, Ins), Win64P)) of
                                            true ->
                                                xa_be_x64_leaf_reg_ok_p_win(al_nth(3, Ins), Win64P);
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                                false -> case (Op =:= 76) of
                                    true -> case al_truthy(xa_be_x64_leaf_reg_ok_p_win(al_nth(2, Ins), Win64P)) of
                                        true ->
                                            xa_be_x64_leaf_reg_ok_p_win(al_nth(3, Ins), Win64P);
                                        false -> nil
                                    end;
                                    false -> case (Op =:= 140) of
                                        true -> xa_be_x64_leaf_reg_ok_p_win(al_nth(2, Ins), Win64P);
                                        false -> case (Op =:= 145) of
                                            true -> case al_truthy(xa_be_x64_leaf_in_p(al_nth(1, Ins), [8, 16, 32])) of
                                                true ->
                                                    case al_truthy(xa_be_x64_leaf_reg_ok_p_win(al_nth(2, Ins), Win64P)) of
                                                        true ->
                                                            xa_be_x64_leaf_reg_ok_p_win(al_nth(3, Ins), Win64P);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                            false -> case (Op =:= 16) of
                                                true -> case al_truthy(xa_be_x64_leaf_reg_ok_p_win(al_nth(1, Ins), Win64P)) of
                                                    true ->
                                                        (al_nth(2, Ins) =:= "rt_val_t");
                                                    false -> nil
                                                end;
                                                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [79, 92])) of
                                                    true -> case al_truthy(xa_be_x64_leaf_xmm_ok_p(al_nth(1, Ins), Win64P)) of
                                                        true ->
                                                            xa_be_x64_leaf_reg_ok_p_win(al_nth(2, Ins), Win64P);
                                                        false -> nil
                                                    end;
                                                    false -> case (Op =:= 80) of
                                                        true -> case al_truthy(xa_be_x64_leaf_reg_ok_p_win(al_nth(1, Ins), Win64P)) of
                                                            true ->
                                                                xa_be_x64_leaf_xmm_ok_p(al_nth(2, Ins), Win64P);
                                                            false -> nil
                                                        end;
                                                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [83, 86, 87, 88, 89, 90, 91, 94, 152, 168, 184, 185, 195])) of
                                                            true -> case al_truthy(xa_be_x64_leaf_xmm_ok_p(al_nth(1, Ins), Win64P)) of
                                                                true ->
                                                                    xa_be_x64_leaf_xmm_ok_p(al_nth(2, Ins), Win64P);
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
                    end
                end
            end
        end
    end.

%% Check one SysV clone instruction against the register-only allowlist.
xa_be_x64_leaf_mins_ok_p(Ins, Lm) ->
    xa_be_x64_leaf_mins_ok_p_opts(Ins, Lm, nil).

%% Report whether IR instruction ins reads the flags (jcc, cmovcc, setcc, adc, sbb).
xa_be_x64_leaf_flags_use_p(Ins) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            xa_be_x64_leaf_in_p(al_car(Ins), [5, 6, 29, 30, 76, 140]);
        false -> nil
    end.

%% Return the reader-visible flags (CF PF ZF SF OF; AF is read only by LAHF/PUSHF, which no clone holds).
xa_be_x64_leaf_all_flags() ->
    ["cf", "pf", "zf", "sf", "of"].

%% Return the flags clone instruction ins is architecturally guaranteed to define (SDM). A flag the op leaves
%% undefined (OF after a multi-bit shift, SF/ZF/PF after imul, all but ZF after bsf/bsr) or unaffected (shift by a
%% masked count of 0, any shift by cl, rotates' SF/ZF/PF) is not defined and may still hold its earlier value.
xa_be_x64_leaf_flags_def(Ins) ->
    Op = al_car(Ins),
    case al_truthy(xa_be_x64_leaf_in_p(Op, [10, 11, 12, 13, 22, 23, 24, 25, 26, 27, 28, 31, 32, 33, 61, 69, 91, 163])) of
        true -> xa_be_x64_leaf_all_flags();
        false -> case (Op =:= 263) of
            true -> ["cf", "of", "sf", "af", "pf"];
            false -> case (al_truthy(xa_be_x64_leaf_in_p(Op, [34, 35, 36])) andalso is_number(al_nth(2, Ins))) of
                true -> C = (al_nth(2, Ins) band 63),
                case (C =:= 0) of
                    true -> nil;
                    false -> case (C =:= 1) of
                        true -> xa_be_x64_leaf_all_flags();
                        false -> ["cf", "pf", "zf", "sf"]
                    end
                end;
                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [37, 77])) of
                    true -> ["cf", "of"];
                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [78, 139])) of
                        true -> ["zf"];
                        false -> case (((Op =:= 137) orelse (Op =:= 183)) andalso is_number(al_nth(2, Ins))) of
                            true -> C_1 = (al_nth(2, Ins) band case (Op =:= 137) of
    true -> 31;
    false -> 63
end),
                            case (C_1 =:= 0) of
                                true -> nil;
                                false -> case (C_1 =:= 1) of
                                    true -> ["cf", "of"];
                                    false -> ["cf"]
                                end
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Return the elements of xs that are not in ys.
xa_be_x64_leaf_minus(Xs, Ys, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(Xs), Ys)) of
            true -> xa_be_x64_leaf_minus(al_cdr(Xs), Ys, Acc);
            false -> xa_be_x64_leaf_minus(al_cdr(Xs), Ys, al_cons(al_car(Xs), Acc))
        end
    end.

%% Map each label of a body to the instructions that follow it, where a jump to it continues.
xa_be_x64_leaf_label_tails(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> case (al_pairp(al_car(Xs)) andalso (al_car(al_car(Xs)) =:= 0)) of
            true -> xa_be_x64_leaf_label_tails(al_cdr(Xs), al_put(M, al_nth(1, al_car(Xs)), al_cdr(Xs)));
            false -> xa_be_x64_leaf_label_tails(al_cdr(Xs), M)
        end
    end.

%% Report whether the flags a dropped check left (live) are dead at the head of xs. Walk the one path execution takes
%% (fall through labels, follow jmp via tails, never revisit a label in seen), clearing each flag an instruction is
%% guaranteed to define; succeed once none is left or at ret. A flags reader first (every jcc is one, so the path
%% never forks), a jump outside the body or revisit, an unmodelled op or the end of the body fails.
xa_be_x64_leaf_flags_dead_p(Xs, Live, Tails, Seen) ->
    case (Live =:= nil orelse Live =:= []) of
        true -> true;
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (not al_pairp(al_car(Xs)))) of
            true -> nil;
            false -> case (al_car(al_car(Xs)) =:= 21) of
                true -> true;
                false -> case (al_car(al_car(Xs)) =:= 0) of
                    true -> case maps:is_key(al_nth(1, al_car(Xs)), Seen) of
                        true -> nil;
                        false -> xa_be_x64_leaf_flags_dead_p(al_cdr(Xs), Live, Tails, al_put(Seen, al_nth(1, al_car(Xs)), true))
                    end;
                    false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(al_car(Xs)), [7, 8])) of
                        true -> case ((not maps:is_key(al_nth(1, al_car(Xs)), Tails)) orelse
                            maps:is_key(al_nth(1, al_car(Xs)), Seen)) of
                            true -> nil;
                            false ->
                                xa_be_x64_leaf_flags_dead_p(
                                    maps:get(al_nth(1, al_car(Xs)), Tails, nil),
                                    Live,
                                    Tails,
                                    al_put(Seen, al_nth(1, al_car(Xs)), true)
                                )
                        end;
                        false -> case al_truthy(xa_be_x64_leaf_flags_use_p(al_car(Xs))) of
                            true -> nil;
                            false -> case al_truthy(xa_be_x64_leaf_in_p(
                                al_car(al_car(Xs)),
                                [
                                    1,
                                    4,
                                    10,
                                    11,
                                    12,
                                    13,
                                    14,
                                    16,
                                    22,
                                    23,
                                    24,
                                    25,
                                    26,
                                    27,
                                    28,
                                    263,
                                    31,
                                    32,
                                    33,
                                    34,
                                    35,
                                    36,
                                    37,
                                    51,
                                    191,
                                    56,
                                    57,
                                    58,
                                    61,
                                    62,
                                    67,
                                    69,
                                    77,
                                    78,
                                    79,
                                    80,
                                    83,
                                    86,
                                    87,
                                    88,
                                    89,
                                    90,
                                    91,
                                    92,
                                    94,
                                    152,
                                    168,
                                    184,
                                    185,
                                    189,
                                    195,
                                    137,
                                    183,
                                    138,
                                    207,
                                    139,
                                    141,
                                    145,
                                    148,
                                    163
                                ]
                            )) of
                                true -> xa_be_x64_leaf_flags_dead_p(
                                    al_cdr(Xs),
                                    xa_be_x64_leaf_minus(Live, xa_be_x64_leaf_flags_def(al_car(Xs)), nil),
                                    Tails,
                                    Seen
                                );
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Report whether clone instruction ins may read register r: sources of moves, loads, stores, lea, movsx, mul/div;
%% every register operand of read-modify-write ALU ops, cmov and setcc; rcx for shifts by cl; implicit return regs
%% (rax/rcx/rdx/r8) on ret (op 21). Unknown opcodes fail closed (return t).
xa_be_x64_leaf_reads_reg_p(Ins, R) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not is_number(Op)) of
        true -> true;
        false -> case (Op =:= 21) of
            true -> xa_be_x64_leaf_in_p(R, [0, 1, 2, 8]);
            false -> case al_truthy(xa_be_x64_leaf_in_p(
                Op,
                [
                    0,
                    4,
                    5,
                    6,
                    7,
                    8,
                    16,
                    51,
                    80,
                    83,
                    86,
                    87,
                    88,
                    89,
                    90,
                    91,
                    94,
                    116,
                    117,
                    152,
                    168,
                    184,
                    185,
                    191,
                    195
                ]
            )) of
                true -> nil;
                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [1, 2, 14, 38, 56, 77, 79, 92, 95, 114, 135, 143, 245, 261])) of
                    true -> (al_nth(2, Ins) =:= R);
                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [3, 39, 136, 144])) of
                        true -> ((al_nth(1, Ins) =:= R) orelse (al_nth(3, Ins) =:= R));
                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [96, 115, 142])) of
                            true -> (al_nth(1, Ins) =:= R);
                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [40, 42, 44, 120, 148, 187, 196, 197, 246, 247])) of
                                true -> ((al_nth(2, Ins) =:= R) orelse (al_nth(3, Ins) =:= R));
                                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [41, 43, 45, 188, 248])) of
                                    true -> ((al_nth(1, Ins) =:= R) orelse (al_nth(2, Ins) =:= R) orelse (al_nth(3, Ins) =:= R));
                                    false -> case (Op =:= 52) of
                                        true -> (R =:= 0);
                                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [63, 64])) of
                                            true -> ((al_nth(1, Ins) =:= R) orelse (R =:= 0));
                                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [65, 66])) of
                                                true -> ((al_nth(1, Ins) =:= R) orelse (R =:= 0) orelse (R =:= 2));
                                                false -> case (Op =:= 145) of
                                                    true -> (al_nth(3, Ins) =:= R);
                                                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [76, 140])) of
                                                        true -> xa_be_x64_leaf_in_p(R, al_cdr(al_cdr(Ins)));
                                                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [57, 58, 67])) of
                                                            true -> ((al_nth(1, Ins) =:= R) orelse (R =:= 1));
                                                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 61, 62, 137, 183, 138, 207, 141])) of
                                                                true -> (al_nth(1, Ins) =:= R);
                                                                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 69, 78, 139, 163, 189, 263])) of
                                                                    true -> ((al_nth(1, Ins) =:= R) orelse (al_nth(2, Ins) =:= R));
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
                end
            end
        end
    end.

%% Report whether any instruction of xs may read register r.
xa_be_x64_leaf_any_reads_p(Xs, R) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xa_be_x64_leaf_reads_reg_p(al_car(Xs), R))) of
            true -> true;
            false -> xa_be_x64_leaf_any_reads_p(al_cdr(Xs), R)
        end
    end.

%% Report whether xs starts with the entry stack-overflow guard mov r11, gs:[504]; cmp rsp, r11; jbe rt_sb_stack_err.
xa_be_x64_leaf_stack_chk_p(Xs) ->
    ((is_list(Xs) andalso Xs =/= []) andalso
        al_pairp(al_cdr(Xs)) andalso
        al_pairp(al_cdr(al_cdr(Xs))) andalso
        (al_car(Xs) =:= [70, 11, 504]) andalso
        (al_nth(1, Xs) =:= [22, 4, 11]) andalso
        (al_nth(2, Xs) =:= [5, "be", "rt_sb_stack_err"])).

%% Report whether xs starts with a fixnum tag check test r, 7; jne L of a register in fixr: its low 3 bits are known
%% zero, so the branch is never taken.
xa_be_x64_leaf_tag_chk_p(Xs, Fixr) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            case al_pairp(al_cdr(Xs)) of
                true ->
                    case al_pairp(al_car(Xs)) of
                        true ->
                            case al_pairp(al_nth(1, Xs)) of
                                true ->
                                    case (al_car(al_car(Xs)) =:= 13) of
                                        true ->
                                            case (al_nth(2, al_car(Xs)) =:= 7) of
                                                true ->
                                                    case al_truthy(xa_be_x64_leaf_in_p(al_nth(1, al_car(Xs)), Fixr)) of
                                                        true ->
                                                            case al_truthy(xa_be_x64_leaf_in_p(al_car(al_nth(1, Xs)), [5, 6])) of
                                                                true ->
                                                                    (al_nth(1, al_nth(1, Xs)) =:= "ne");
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

%% Remove register r from the register list xs.
xa_be_x64_leaf_drop_reg(R, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (al_car(Xs) =:= R) of
            true -> xa_be_x64_leaf_drop_reg(R, al_cdr(Xs), Acc);
            false -> xa_be_x64_leaf_drop_reg(R, al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Drop the provably dead checks from the straight-line head of a clone body (before its first label or any other
%% instruction): the stack guard only at function entry, before any kept instruction (the clone never touches the
%% stack), and tag checks of registers in fixr. A dropped check needs its flags dead (xa-be-x64-leaf-flags-dead-p over
%% the body's label tails). Register copies are kept and update fixr. Returns (stack-guard-dropped-p . body), or 'fail.
xa_be_x64_leaf_strip_head(Xs, Fixr, Acc, Sd, Tails) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso al_truthy(xa_be_x64_leaf_stack_chk_p(Xs))) of
        true -> Rest = al_cdr(al_cdr(al_cdr(Xs))),
        case al_truthy(xa_be_x64_leaf_flags_dead_p(Rest, xa_be_x64_leaf_all_flags(), Tails, #{})) of
            true -> xa_be_x64_leaf_strip_head(Rest, xa_be_x64_leaf_drop_reg(11, Fixr, nil), Acc, true, Tails);
            false -> fail
        end;
        false -> case al_truthy(xa_be_x64_leaf_tag_chk_p(Xs, Fixr)) of
            true -> Rest_1 = al_cdr(al_cdr(Xs)),
            case al_truthy(xa_be_x64_leaf_flags_dead_p(Rest_1, xa_be_x64_leaf_all_flags(), Tails, #{})) of
                true -> xa_be_x64_leaf_strip_head(Rest_1, Fixr, Acc, Sd, Tails);
                false -> fail
            end;
            false -> case ((is_list(Xs) andalso Xs =/= []) andalso
                al_pairp(al_car(Xs)) andalso
                (al_car(al_car(Xs)) =:= 1)) of
                true -> Fx2 = xa_be_x64_leaf_drop_reg(al_nth(1, al_car(Xs)), Fixr, nil),
                xa_be_x64_leaf_strip_head(
                    al_cdr(Xs),
                    case al_truthy(xa_be_x64_leaf_in_p(al_nth(2, al_car(Xs)), Fixr)) of
                        true -> al_cons(al_nth(1, al_car(Xs)), Fx2);
                        false -> Fx2
                    end,
                    al_cons(al_car(Xs), Acc),
                    Sd,
                    Tails
                );
                false -> al_cons(Sd, xa_rev_prepend(Acc, Xs))
            end
        end
    end.

%% Remove zero-byte `-g` DWARF statement labels `(0 "xdbg_*")` before cloning so `-g` and non-`-g` produce
%% byte-identical `.text`; any branch to a stripped label fails closed in `xa-be-x64-leaf-reach`.
xa_be_x64_leaf_strip_dbg(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Xs)) andalso
            (al_car(al_car(Xs)) =:= 0) andalso
            is_list(al_nth(1, al_car(Xs))) andalso
            (al_len(al_nth(1, al_car(Xs))) >= 5) andalso
            al_truthy(string_eq_at(al_nth(1, al_car(Xs)), 0, "xdbg_"))) of
            true -> xa_be_x64_leaf_strip_dbg(al_cdr(Xs), Acc);
            false -> xa_be_x64_leaf_strip_dbg(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Remove every `mov qword gs:[224], 0` multi-value-count reset (TC state the C caller never reads).
xa_be_x64_leaf_strip_gs224(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= [150, 224, 0]) of
            true -> xa_be_x64_leaf_strip_gs224(al_cdr(Xs), Acc);
            false -> xa_be_x64_leaf_strip_gs224(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Map every internal label of a function body to its clone label pfx<label>; 'fail on a nil label, a second
%% definition of the entry label flbl, or a duplicate, judged on the emitted label string (used) so an integer label 9
%% and a string label "9" can never share one clone label.
xa_be_x64_leaf_label_map(Xs, Flbl, Pfx, Lm, Used) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Lm;
        false -> case (al_pairp(al_car(Xs)) andalso (al_car(al_car(Xs)) =:= 0)) of
            true -> L = al_nth(1, al_car(Xs)),
            Nl = case (L =:= nil orelse L =:= []) of
                true -> "";
                false -> (Pfx ++ al_str(L))
            end,
            case ((L =:= nil orelse L =:= []) orelse
                (L =:= Flbl) orelse
                maps:is_key(L, Lm) orelse
                maps:is_key(Nl, Used)) of
                true -> fail;
                false -> xa_be_x64_leaf_label_map(al_cdr(Xs), Flbl, Pfx, al_put(Lm, L, Nl), al_put(Used, Nl, true))
            end;
            false -> xa_be_x64_leaf_label_map(al_cdr(Xs), Flbl, Pfx, Lm, Used)
        end
    end.

%% Report whether a non-label instruction of xs names label l (a branch, call or address of the function entry).
xa_be_x64_leaf_refs_p(Xs, L) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso
            (not (al_car(al_car(Xs)) =:= 0)) andalso
            al_truthy(xa_be_x64_leaf_in_p(L, al_cdr(al_car(Xs))))) of
            true -> true;
            false -> xa_be_x64_leaf_refs_p(al_cdr(Xs), L)
        end
    end.

%% Split a body into layout-ordered blocks (label . instructions); the first block is labelled cur.
xa_be_x64_leaf_split(Xs, Cur, Insts, Blks) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(al_cons(al_cons(Cur, lists:reverse(Insts)), Blks));
        false -> case (al_pairp(al_car(Xs)) andalso (al_car(al_car(Xs)) =:= 0)) of
            true -> xa_be_x64_leaf_split(
                al_cdr(Xs),
                al_nth(1, al_car(Xs)),
                nil,
                al_cons(al_cons(Cur, lists:reverse(Insts)), Blks)
            );
            false -> xa_be_x64_leaf_split(al_cdr(Xs), Cur, al_cons(al_car(Xs), Insts), Blks)
        end
    end.

%% Index blocks by label: label -> instructions.
xa_be_x64_leaf_blk_map(Blks, Bm) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> Bm;
        false -> xa_be_x64_leaf_blk_map(al_cdr(Blks), al_put(Bm, al_car(al_car(Blks)), al_cdr(al_car(Blks))))
    end.

%% Map each block label to the label of the next block in layout order (its fallthrough successor).
xa_be_x64_leaf_next_map(Blks, Nm) ->
    case ((Blks =:= nil orelse Blks =:= []) orelse al_null(al_cdr(Blks))) of
        true -> Nm;
        false ->
            xa_be_x64_leaf_next_map(
                al_cdr(Blks),
                al_put(Nm, al_car(al_car(Blks)), al_car(al_car(al_cdr(Blks))))
            )
    end.

%% Scan one block up to its first ret/jmp, returning (successor labels . falls-through-p), or 'fail on a branch to a
%% label outside the clone (lm).
xa_be_x64_leaf_blk_succs(Xs, Lm, Acc) ->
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
                    true -> case maps:is_key(al_nth(1, Ins), Lm) of
                        true -> [al_cons(al_nth(1, Ins), Acc)];
                        false -> fail
                    end;
                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> case maps:is_key(al_nth(2, Ins), Lm) of
                            true -> xa_be_x64_leaf_blk_succs(al_cdr(Xs), Lm, al_cons(al_nth(2, Ins), Acc));
                            false -> fail
                        end;
                        false -> xa_be_x64_leaf_blk_succs(al_cdr(Xs), Lm, Acc)
                    end
                end
            end
    end.

%% Mark every block reachable from the worklist wl in seen, following branches and fallthrough (nxt); 'fail when a
%% reachable block falls off the end of the function or branches outside the clone.
xa_be_x64_leaf_reach(Wl, Bm, Nxt, Lm, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false -> case al_truthy(maps:get(al_car(Wl), Seen, nil)) of
            true -> xa_be_x64_leaf_reach(al_cdr(Wl), Bm, Nxt, Lm, Seen);
            false -> Sr = xa_be_x64_leaf_blk_succs(maps:get(al_car(Wl), Bm, nil), Lm, nil),
            case (Sr =:= fail) of
                true -> fail;
                false -> case (al_truthy(al_cdr(Sr)) andalso (not maps:is_key(al_car(Wl), Nxt))) of
                    true -> fail;
                    false -> xa_be_x64_leaf_reach(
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
                        al_put(Seen, al_car(Wl), true)
                    )
                end
            end
        end
    end.

%% Return the C return conversion placed before each clone ret: untag an i64/int fixnum (sar rax, 3) or map a bool to
%% 0/1 (cmp rax, nil; setne al; movzx eax, al) exactly as the general trampoline unmarshals; void needs none.
xa_be_x64_leaf_ret_conv(RetTy) ->
    case ((RetTy =:= "i64") orelse (RetTy =:= "int")) of
        true -> [[36, 0, 3]];
        false -> case (RetTy =:= "bool") of
            true -> [[10, 0, 7], [140, "ne", 0], [141, 0]];
            false -> nil
        end
    end.

%% Copy one reachable block's instructions onto the reversed clone acc up to its first ret or jmp (later ones are dead;
%% align16 padding is kept), renaming branch targets through lm with short branches widened to rel32 and conv placed
%% before each ret. Returns 'fail when an instruction fails xa-be-x64-leaf-mins-ok-p-opts.
xa_be_x64_leaf_emit_insts(Xs, Lm, Conv, Dead, Win64P, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case al_truthy(Dead) of
                true -> xa_be_x64_leaf_emit_insts(
                    al_cdr(Xs),
                    Lm,
                    Conv,
                    true,
                    Win64P,
                    case ((Ins =:= [51]) orelse (Ins =:= [191])) of
                        true -> al_cons(Ins, Acc);
                        false -> Acc
                    end
                );
                false -> case (not al_truthy(xa_be_x64_leaf_mins_ok_p_opts(Ins, Lm, Win64P))) of
                    true -> fail;
                    false -> case (Op =:= 21) of
                        true -> Acc1 = case ((Conv =:= [[36, 0, 3]]) andalso (is_list(Acc) andalso Acc =/= [])) of
                            true ->
                                Prev = al_car(Acc),
                                case ((Prev =:= [27, 0, 0]) orelse (Prev =:= [163, 0, 0])) of
                                    true -> Acc;
                                    false -> case ((is_list(Prev) andalso Prev =/= []) andalso
                                        (al_car(Prev) =:= 4) andalso
                                        (al_nth(1, Prev) =:= 0) andalso
                                        is_number(al_nth(2, Prev)) andalso
                                        ((al_nth(2, Prev) band 7) =:= 0)) of
                                        true -> al_cons([4, 0, al_div(al_nth(2, Prev), 8)], al_cdr(Acc));
                                        false -> xa_rev_prepend(Conv, Acc)
                                    end
                                end;
                            false -> xa_rev_prepend(Conv, Acc)
                        end,
                        xa_be_x64_leaf_emit_insts(al_cdr(Xs), Lm, Conv, true, Win64P, al_cons(Ins, Acc1));
                        false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                            true -> xa_be_x64_leaf_emit_insts(
                                al_cdr(Xs),
                                Lm,
                                Conv,
                                true,
                                Win64P,
                                al_cons([7, maps:get(al_nth(1, Ins), Lm, nil)], Acc)
                            );
                            false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                                true -> xa_be_x64_leaf_emit_insts(
                                    al_cdr(Xs),
                                    Lm,
                                    Conv,
                                    nil,
                                    Win64P,
                                    al_cons([5, al_nth(1, Ins), maps:get(al_nth(2, Ins), Lm, nil)], Acc)
                                );
                                false -> xa_be_x64_leaf_emit_insts(al_cdr(Xs), Lm, Conv, nil, Win64P, al_cons(Ins, Acc))
                            end
                        end
                    end
                end
            end
    end.

%% Emit the reachable blocks of blks (layout order) onto the reversed clone acc under their clone labels (lm also maps
%% the entry to the clone entry label); 'fail on a whitelist failure.
xa_be_x64_leaf_emit_blks(Blks, Seen, Lm, Conv, Win64P, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> Acc;
        false -> case al_null(maps:get(al_car(al_car(Blks)), Seen, nil)) of
            true -> xa_be_x64_leaf_emit_blks(al_cdr(Blks), Seen, Lm, Conv, Win64P, Acc);
            false -> R = xa_be_x64_leaf_emit_insts(
                al_cdr(al_car(Blks)),
                Lm,
                Conv,
                nil,
                Win64P,
                al_cons([0, maps:get(al_car(al_car(Blks)), Lm, nil)], Acc)
            ),
            case (R =:= fail) of
                true -> fail;
                false -> xa_be_x64_leaf_emit_blks(al_cdr(Blks), Seen, Lm, Conv, Win64P, R)
            end
        end
    end.

%% Report whether the reversed clone racc ends (past trailing align16 padding) in a ret or jmp, so it can never run
%% into the general trampoline laid out after it.
xa_be_x64_leaf_ends_p(Racc) ->
    case (Racc =:= nil orelse Racc =:= []) of
        true -> nil;
        false -> case ((al_car(Racc) =:= [51]) orelse (al_car(Racc) =:= [191])) of
            true -> xa_be_x64_leaf_ends_p(al_cdr(Racc));
            false -> (al_pairp(al_car(Racc)) andalso
                ((al_car(al_car(Racc)) =:= 21) orelse (al_car(al_car(Racc)) =:= 7)))
        end
    end.

%% Machine-level half of the leaf proof with Win64 volatile-register enforcement when `win64-p` is set.
xa_be_x64_leaf_clone_ir_opts(UIr, Flbl, LeafLbl, Pfx, Fixr, RetTy, Win64P) ->
    Ir = xa_norm_insts(UIr),
    Body0 = case ((is_list(Ir) andalso Ir =/= []) andalso (al_car(Ir) =:= [0, Flbl])) of
        true -> xa_be_x64_leaf_strip_gs224(xa_be_x64_leaf_strip_dbg(al_cdr(Ir), nil), nil);
        false -> fail
    end,
    Lm = case (Body0 =:= fail) of
        true -> fail;
        false -> xa_be_x64_leaf_label_map(Body0, Flbl, Pfx, #{}, #{})
    end,
    Sh = case ((Lm =:= fail) orelse al_truthy(xa_be_x64_leaf_refs_p(Body0, Flbl))) of
        true -> fail;
        false -> xa_be_x64_leaf_strip_head(Body0, Fixr, nil, nil, xa_be_x64_leaf_label_tails(Body0, #{}))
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
            xa_be_x64_leaf_reach(
                [Flbl],
                xa_be_x64_leaf_blk_map(Blks, #{}),
                xa_be_x64_leaf_next_map(Blks, #{}),
                Lm,
                #{}
            )
    end,
    R = case (Seen =:= fail) of
        true -> fail;
        false ->
            xa_be_x64_leaf_emit_blks(
                Blks,
                Seen,
                al_put(Lm, Flbl, LeafLbl),
                xa_be_x64_leaf_ret_conv(RetTy),
                Win64P,
                nil
            )
    end,
    Fwd = case (R =:= fail) of
        true -> nil;
        false -> lists:reverse(R)
    end,
    case ((not (R =:= fail)) andalso
        al_truthy(xa_be_x64_leaf_ends_p(R)) andalso
        ((not al_truthy(al_car(Sh))) orelse
            al_truthy(xa_be_x64_leaf_r11_dead_p(Fwd, 11, xa_be_x64_leaf_label_tails(Fwd, #{}), #{})))) of
        true -> Fwd;
        false -> nil
    end.

%% SysV wrapper for `xa-be-x64-leaf-clone-ir-opts`.
xa_be_x64_leaf_clone_ir(UIr, Flbl, LeafLbl, Pfx, Fixr, RetTy) ->
    xa_be_x64_leaf_clone_ir_opts(UIr, Flbl, LeafLbl, Pfx, Fixr, RetTy, nil).

%% Emit a SysV x86-64 --lib export-c trampoline with explicit `:on-error` sentinel that tries the leaf path first.
xa_be_x64_emit_export_c_tramp_leaf_err(CSym, AlienFn, Params, RetTy, OnErr, Clone) ->
    xa_be_x64_leaf_emit_tramp_td(CSym, AlienFn, Params, RetTy, OnErr, Clone, nil).

%% Emit a SysV x86-64 --lib export-c leaf-entry trampoline with default zero error sentinel.
xa_be_x64_emit_export_c_tramp_leaf(CSym, AlienFn, Params, RetTy, Clone) ->
    xa_be_x64_emit_export_c_tramp_leaf_err(CSym, AlienFn, Params, RetTy, 0, Clone).

%% Report whether target descriptor td takes the leaf entry: all x86-64 --lib targets (Linux SysV, Android tc-r15, Win64).
xa_be_x64_leaf_target_p(Td) ->
    case (Td =:= nil orelse Td =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_tgt_x64_p(Td)
    end.

%% Leading entry label of compiled x86-64 IR list `ir` (skipping any leading alignment directives before `(0 lbl)`).
xa_be_x64_leaf_first_lbl(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso (al_car(al_car(Ir)) =:= 0) andalso is_list(al_nth(1, al_car(Ir)))) of
            true -> al_nth(1, al_car(Ir));
            false -> case (al_pairp(al_car(Ir)) andalso al_truthy(xa_be_x64_leaf_in_p(al_car(al_car(Ir)), [50, 51, 191]))) of
                true -> xa_be_x64_leaf_first_lbl(al_cdr(Ir));
                false -> nil
            end
        end
    end.

%% Index compiled user function IR lists by entry label, pairing each with its AIR-L function: label -> (fn . ir).
xa_be_x64_leaf_index(Funcs, Irs, M) ->
    case ((Funcs =:= nil orelse Funcs =:= []) orelse (Irs =:= nil orelse Irs =:= [])) of
        true -> M;
        false ->
            Ir = al_car(Irs),
            Lbl = xa_be_x64_leaf_first_lbl(Ir),
            xa_be_x64_leaf_index(
                al_cdr(Funcs),
                al_cdr(Irs),
                case is_list(Lbl) of
                    true -> al_put(M, Lbl, al_cons(al_car(Funcs), Ir));
                    false -> M
                end
            )
    end.

%% Tail-recursively emit each export's trampoline, emitting shared cold TC/gs helpers only when at least one declined
%% export actually references them (`used-out-p`).
xa_be_x64_emit_export_c_tramps_loop_opt(Exps, LibPfx, Td, FnLblMap, Idx, OutP, Acc) ->
    xa_be_x64_emit_export_c_tramps_loop_opt2(Exps, LibPfx, Td, FnLblMap, Idx, OutP, nil, Acc).

xa_be_x64_emit_export_c_tramps_loop_opt2(Exps, LibPfx, Td, FnLblMap, Idx, OutP, UsedOutP, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true ->
            Base = xa_obj_flatten_irs_rev(lists:reverse(Acc), nil),
            case (al_truthy(OutP) andalso al_truthy(UsedOutP)) of
                true ->
                    xa_append_fast(
                        Base,
                        xa_be_x64_tramp_shared_helpers(case (not (Td =:= nil orelse Td =:= [])) of true -> xa_tgt_tc_r15_p(Td); false -> nil end)
                    );
                false -> Base
            end;
        false ->
            D = al_car(Exps),
            Flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(D), FnLblMap),
            Lir = case (Idx =:= nil orelse Idx =:= []) of
                true -> nil;
                false -> xa_ffi_cstr_leaf_or_scalar(D, Flbl, FnLblMap, Idx, Td)
            end,
            Tir = case (Lir =:= nil orelse Lir =:= []) of
                true -> xa_be_x64_emit_export_c_tramp_lbl_td_opt(D, LibPfx, Flbl, Td, OutP);
                false -> Lir
            end,
            xa_be_x64_emit_export_c_tramps_loop_opt2(
                al_cdr(Exps),
                LibPfx,
                Td,
                FnLblMap,
                Idx,
                OutP,
                case UsedOutP of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (Lir =:= nil orelse Lir =:= [])
                end,
                al_cons(Tir, Acc)
            )
    end.

%% Legacy wrapper for `xa-be-x64-emit-export-c-tramps-loop-opt`.
xa_be_x64_emit_export_c_tramps_loop(Exps, LibPfx, Td, FnLblMap, Idx, Acc) ->
    xa_be_x64_emit_export_c_tramps_loop_opt(Exps, LibPfx, Td, FnLblMap, Idx, nil, Acc).

%% Emit the export-c trampolines of an x86-64 relocatable object for target td: on x86-64 Linux --lib objects every
%% qualifying export gets the TC-free leaf entry in front of its general trampoline, and non-Win64 objects share
%% outlined cold TC save/restore and `gs:` restore helpers across exports.
xa_be_x64_emit_export_c_tramps_td_data(Exps, LibPfx, Td, FnLblMap, LibP, Funcs, Irs, ModData) ->
    OutP = ((is_list(Exps) andalso Exps =/= []) andalso
        (not ((not (Td =:= nil orelse Td =:= [])) andalso al_truthy(xa_tgt_win64_abi_p(Td))))),
    Idx0 = case (al_truthy(LibP) andalso al_truthy(xa_be_x64_leaf_target_p(Td))) of
        true -> xa_be_x64_leaf_index(Funcs, Irs, #{});
        false -> nil
    end,
    Md = case (al_truthy(Idx0) andalso (is_list(ModData) andalso ModData =/= [])) of
        true -> xa_be_leaf_mod_data_pack(ModData);
        false -> nil
    end,
    Idx = case (al_truthy(Idx0) andalso al_truthy(Md)) of
        true -> al_put(Idx0, 'xa-leaf-mod-data', Md);
        false -> Idx0
    end,
    xa_be_x64_emit_export_c_tramps_loop_opt(Exps, LibPfx, Td, FnLblMap, Idx, OutP, nil).

xa_be_x64_emit_export_c_tramps_td(Exps, LibPfx, Td, FnLblMap, LibP, Funcs, Irs) ->
    xa_be_x64_emit_export_c_tramps_td_data(Exps, LibPfx, Td, FnLblMap, LibP, Funcs, Irs, nil).

%% Run the machine-level leaf clone of the self-test function "f" (clone label .Lleaf_t) with tagged registers fixr.
xa_be_x64_leaf_st_clone(Ir, Fixr, RetTy) ->
    xa_be_x64_leaf_clone_ir(Ir, "f", ".Lleaf_t", ".Llf_t_", Fixr, RetTy).

%% Run the AIR-L leaf proof on the first function of AIR module text src for FFI params and return type ret-ty.
xa_be_x64_leaf_st_air(Src, Params, RetTy) ->
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> error(("xa-be-x64-leaf-selftest: AIR parse failed: " ++ al_str(al_cdr(Pr))));
        false -> xa_be_x64_leaf_air_ok_p(al_car(xa_air_mod_funcs(al_cdr(Pr))), Params, RetTy)
    end.

%% Self-test machine IR: the entry fixnum tag check of rdi, the body mid, then the cold trap block it guards.
xa_be_x64_leaf_st_ir(Mid) ->
    xa_append_fast(
        [[0, "f"], [13, 7, 7], [5, "ne", 9]],
        xa_append_fast(
            Mid,
            [
                [0, 9],
                [1, 6, 7],
                [70, 11, 504],
                [22, 4, 11],
                [5, "be", "rt_sb_stack_err"],
                [18, 5],
                [1, 5, 4],
                [9, "rt_err_i64_val"],
                [75]
            ]
        )
    ).

%% Self-test AIR-L text: a two-parameter counted loop whose header parameters come from entry-args and step-tail.
xa_be_x64_leaf_st_loop_src(StepTail, EntryArgs) ->
    ("(air-module m (func f ((n val) (a val)) -> (val) (block entry ((n val) (a val)) (jump hd " ++ (EntryArgs ++ (")) (block hd ((bn val) (ba val)) (= (w i64) (l.val.bits bn)) (= (c b1) (l.le w (i 0))) (br c done step))" ++ (" (block step () (= (w2 i64) (l.sub w (i 8))) (= (n2 val) (l.fix.word w2)) " ++ (StepTail ++ ") (block done () (ret ba))))"))))).

%% Self-test AIR-L function record defining w twice (the AIR parser already rejects that text, so build it directly).
xa_be_x64_leaf_st_redef_fn() ->
    xa_air_mk_fn(
        "f",
        [["x", "val", nil]],
        ["val"],
        0,
        0,
        [
            xa_air_mk_blk(
                0,
                "entry",
                [["x", "val", nil]],
                [
                    xa_air_mk_inst([["w", "i64"]], "l.val.bits", [[var, "x"]], nil, nil, nil),
                    xa_air_mk_inst([["w", "i64"]], "l.add", [[var, "w"], ['imm-i', 8]], nil, nil, nil),
                    xa_air_mk_inst([["v", "val"]], "l.fix.word", [[var, "w"]], nil, nil, nil)
                ],
                xa_air_mk_term("ret", [[var, "v"]], nil, nil),
                nil
            )
        ],
        nil,
        nil,
        nil,
        nil
    ).

%% Self-test AIR-L function record with two blocks named b1 (also built directly): entry jumps to b1 with its fixnum
%% argument; the first b1 traps, the second takes one parameter and returns it.
xa_be_x64_leaf_st_dup_blk_fn() ->
    xa_air_mk_fn(
        "f",
        [["x", "val", nil]],
        ["val"],
        0,
        0,
        [
            xa_air_mk_blk(
                0,
                "entry",
                [["x", "val", nil]],
                nil,
                xa_air_mk_term("jump", [['blk-ref', "b1", [[var, "x"]]]], nil, nil),
                nil
            ),
            xa_air_mk_blk(
                1,
                "b1",
                nil,
                nil,
                xa_air_mk_term("trap", [['imm-sym', "i64"], [var, "x"]], nil, nil),
                nil
            ),
            xa_air_mk_blk(2, "b1", [["q", "val", nil]], nil, xa_air_mk_term("ret", [[var, "q"]], nil, nil), nil)
        ],
        nil,
        nil,
        nil,
        nil
    ).

%% Check each self-test case (name actual expected), raising on the first mismatch; returns the number checked.
xa_be_x64_leaf_st_loop(Cases, N) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> N;
        false -> case (al_nth(1, al_car(Cases)) =:= al_nth(2, al_car(Cases))) of
            true -> xa_be_x64_leaf_st_loop(al_cdr(Cases), al_wrap((N + 1)));
            false -> error(("xa-be-x64-leaf-selftest: case " ++ (al_nth(0, al_car(Cases)) ++ (" got " ++ al_str(al_nth(1, al_car(Cases)))))))
        end
    end.

%% Built-in self-test of both leaf proofs on hand-built hostile inputs the backend never emits for real exports
%% (stores, calls, gs:, callee-saved or stack registers, external or entry branches, live traps, flags a dropped check
%% left that a later reader could see, a dropped stack guard's r11, colliding labels, raw immediates into val
%% parameters, non-val signatures, duplicate blocks, non-fixnum returns). Returns "OK <n>" or raises.
xa_be_x64_leaf_selftest() ->
    Trap = [
        [0, 9],
        [1, 6, 7],
        [70, 11, 504],
        [22, 4, 11],
        [5, "be", "rt_sb_stack_err"],
        [18, 5],
        [1, 5, 4],
        [9, "rt_err_i64_val"],
        [75]
    ],
    Head = [[0, "f"], [13, 7, 7], [5, "ne", 9]],
    Good = xa_be_x64_leaf_st_ir([[14, 0, 7, 8], [150, 224, 0], [21]]),
    ExpGood = [[0, ".Lleaf_t"], [14, 0, 7, 8], [36, 0, 3], [21]],
    I64p = [["x" | "i64"]],
    Add1 = ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (l_0 i64) (l.val.bits x))" ++ (" (= (l_1 i64) (l.and l_0 (i 7))) (= (l_2 b1) (l.eq l_1 (i 0))) (br l_2 body_0 lb_1))" ++ (" (block lb_1 () (trap (sym i64) x)) (block body_0 () (= (l_4 i64) (l.add l_0 (i 8)))" ++ " (= (v3 val) (l.fix.word l_4)) (ret v3))))"))),
    Retnil = ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v3 val) (h.const nil))" ++ " (ret v3))))"),
    Rett = ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v3 val) (h.const t))" ++ " (ret v3))))"),
    Ii = [["n" | "i64"], ["a" | "i64"]],
    Ib = [["n" | "i64"], ["a" | "bool"]],
    Cases = xa_append_fast(
        xa_be_x64_leaf_selftest_cases_m(Good, ExpGood, Trap, Head),
        xa_be_x64_leaf_selftest_cases_a(Add1, Retnil, Rett, I64p, Ii, Ib)
    ),
    ("OK " ++ al_str(xa_be_x64_leaf_st_loop(Cases, 0))).

%% Machine-IR leaf-clone test cases for `xa-be-x64-leaf-selftest` (names starting with `M-`).
xa_be_x64_leaf_selftest_cases_m(Good, ExpGood, Trap, Head) ->
    [
        ["M-ok", xa_be_x64_leaf_st_clone(Good, [7], "i64"), ExpGood],
        [
            "M-ok-bool-ret",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[1, 0, 7], [21]]), [7], "bool"),
            [[0, ".Lleaf_t"], [1, 0, 7], [10, 0, 7], [140, "ne", 0], [141, 0], [21]]
        ],
        [
            "M-store",
            xa_be_x64_leaf_st_clone(
                xa_be_x64_leaf_st_ir([[10, 7, 0], [3, 4, 0, 7], [14, 0, 7, 8], [21]]),
                [7],
                "i64"
            ),
            nil
        ],
        [
            "M-call",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [9, "rt_x"], [21]]), [7], "i64"),
            nil
        ],
        [
            "M-gs-load",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [70, 0, 8], [21]]), [7], "i64"),
            nil
        ],
        [
            "M-gs-store",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [150, 216, 0], [21]]), [7], "i64"),
            nil
        ],
        ["M-rbx-write", xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[1, 3, 7], [21]]), [7], "i64"), nil],
        ["M-r12-read", xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[1, 0, 12], [21]]), [7], "i64"), nil],
        ["M-rsp", xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[12, 4, 8], [21]]), [7], "i64"), nil],
        [
            "M-push",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [18, 7], [21]]), [7], "i64"),
            nil
        ],
        [
            "M-ext-jcc",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [5, "e", "rt_foo"], [21]]), [7], "i64"),
            nil
        ],
        ["M-entry-loop", xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[7, "f"]]), [7], "i64"), nil],
        ["M-live-trap", xa_be_x64_leaf_st_clone(Good, nil, "i64"), nil],
        [
            "M-flags-after-drop",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[76, "e", 0, 1], [21]]), [7], "i64"),
            nil
        ],
        ["M-fall-off", xa_be_x64_leaf_st_clone(xa_append_fast(Head, [[14, 0, 7, 8]]), [7], "i64"), nil],
        [
            "M-idiv",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [66, 1], [21]]), [7], "i64"),
            nil
        ],
        [
            "M-sse",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [95, 0, 7, 0], [21]]), [7], "i64"),
            nil
        ],
        [
            "M-other-rip",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[16, 0, "rt_other"], [21]]), [7], "i64"),
            nil
        ],
        [
            "M-rt-val-t",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[16, 0, "rt_val_t"], [21]]), [7], "i64"),
            [[0, ".Lleaf_t"], [16, 0, "rt_val_t"], [36, 0, 3], [21]]
        ],
        [
            "M-short-jmp",
            xa_be_x64_leaf_st_clone(
                xa_be_x64_leaf_st_ir([[10, 7, 0], [8, 20], [0, 20], [14, 0, 7, 8], [21]]),
                [7],
                "i64"
            ),
            [[0, ".Lleaf_t"], [10, 7, 0], [7, ".Llf_t_20"], [0, ".Llf_t_20"], [14, 0, 7, 8], [36, 0, 3], [21]]
        ],
        [
            "M-stack-guard",
            xa_be_x64_leaf_st_clone(
                xa_append_fast(
                    [
                        [0, "f"],
                        [70, 11, 504],
                        [22, 4, 11],
                        [5, "be", "rt_sb_stack_err"],
                        [13, 7, 7],
                        [5, "ne", 9],
                        [14, 0, 7, 8],
                        [21]
                    ],
                    Trap
                ),
                [7],
                "i64"
            ),
            ExpGood
        ],
        [
            "M-copy-check",
            xa_be_x64_leaf_st_clone(
                xa_append_fast([[0, "f"], [1, 0, 7], [13, 0, 7], [5, "ne", 9], [14, 0, 0, 8], [21]], Trap),
                [7],
                "i64"
            ),
            [[0, ".Lleaf_t"], [1, 0, 7], [14, 0, 0, 8], [36, 0, 3], [21]]
        ],
        [
            "M-killed-copy",
            xa_be_x64_leaf_st_clone(
                xa_append_fast([[0, "f"], [1, 7, 6], [13, 7, 7], [5, "ne", 9], [14, 0, 7, 8], [21]], Trap),
                [7],
                "i64"
            ),
            nil
        ],
        [
            "M-r11-guard",
            xa_be_x64_leaf_st_clone(
                xa_append_fast(
                    [
                        [0, "f"],
                        [1, 11, 7],
                        [70, 11, 504],
                        [22, 4, 11],
                        [5, "be", "rt_sb_stack_err"],
                        [13, 11, 7],
                        [5, "ne", 9],
                        [14, 0, 7, 8],
                        [21]
                    ],
                    Trap
                ),
                [7],
                "i64"
            ),
            nil
        ],
        ["M-dup-label", xa_be_x64_leaf_st_clone(xa_append_fast(Good, [[0, 9], [21]]), [7], "i64"), nil],
        ["M-wrong-entry", xa_be_x64_leaf_st_clone(al_cons([0, "g"], al_cdr(Good)), [7], "i64"), nil],
        [
            "M-dead-after-ret",
            xa_be_x64_leaf_st_clone(
                xa_be_x64_leaf_st_ir([[14, 0, 7, 8], [21], [9, "rt_x"], [51], [0, 30], [21]]),
                [7],
                "i64"
            ),
            [[0, ".Lleaf_t"], [14, 0, 7, 8], [36, 0, 3], [21], [51]]
        ],
        [
            "M-flags-after-mov",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[1, 0, 7], [76, "e", 0, 1], [21]]), [7], "i64"),
            nil
        ],
        [
            "M-flags-after-lea",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[14, 0, 7, 8], [140, "e", 0], [21]]), [7], "i64"),
            nil
        ],
        [
            "M-flags-after-lbl",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[0, 20], [76, "e", 0, 1], [21]]), [7], "i64"),
            nil
        ],
        [
            "M-flags-varshift",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[57, 0], [76, "e", 0, 1], [21]]), [7], "i64"),
            nil
        ],
        [
            "M-flags-shift-of-live",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[36, 7, 3], [76, "o", 0, 1], [21]]), [7], "i64"),
            nil
        ],
        [
            "M-flags-shift-count0",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[36, 7, 64], [140, "e", 0], [21]]), [7], "i64"),
            nil
        ],
        [
            "M-flags-ror-partial",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[137, 0, 3], [140, "e", 0], [21]]), [7], "i64"),
            nil
        ],
        [
            "M-flags-killed-ok",
            xa_be_x64_leaf_st_clone(
                xa_be_x64_leaf_st_ir([[1, 0, 7], [22, 0, 1], [76, "e", 0, 1], [21]]),
                [7],
                "i64"
            ),
            [[0, ".Lleaf_t"], [1, 0, 7], [22, 0, 1], [76, "e", 0, 1], [36, 0, 3], [21]]
        ],
        [
            "M-flags-sar-imul-ok",
            xa_be_x64_leaf_st_clone(
                xa_be_x64_leaf_st_ir([[36, 7, 3], [37, 7, 6], [14, 0, 7, 8], [21]]),
                [7],
                "i64"
            ),
            [[0, ".Lleaf_t"], [36, 7, 3], [37, 7, 6], [14, 0, 7, 8], [36, 0, 3], [21]]
        ],
        [
            "M-flags-jmp-ok",
            xa_be_x64_leaf_st_clone(
                xa_be_x64_leaf_st_ir([[1, 0, 7], [7, 20], [51], [0, 20], [28, 7, 7], [76, "e", 0, 1], [21]]),
                [7],
                "i64"
            ),
            [
                [0, ".Lleaf_t"],
                [1, 0, 7],
                [7, ".Llf_t_20"],
                [51],
                [0, ".Llf_t_20"],
                [28, 7, 7],
                [76, "e", 0, 1],
                [36, 0, 3],
                [21]
            ]
        ],
        [
            "M-flags-jmp-reader",
            xa_be_x64_leaf_st_clone(
                xa_be_x64_leaf_st_ir([[1, 0, 7], [7, 20], [0, 20], [76, "e", 0, 1], [21]]),
                [7],
                "i64"
            ),
            nil
        ],
        [
            "M-flags-jmp-cycle",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[7, 20], [0, 20], [1, 0, 7], [7, 20]]), [7], "i64"),
            nil
        ],
        ["M-flags-jmp-out", xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[7, "rt_x"]]), [7], "i64"), nil],
        [
            "M-stack-after-mov",
            xa_be_x64_leaf_st_clone(
                xa_append_fast(
                    [[0, "f"], [1, 11, 7], [70, 11, 504], [22, 4, 11], [5, "be", "rt_sb_stack_err"], [1, 0, 11], [21]],
                    Trap
                ),
                [7],
                "i64"
            ),
            nil
        ],
        [
            "M-stack-r11-read",
            xa_be_x64_leaf_st_clone(
                xa_append_fast(
                    [[0, "f"], [70, 11, 504], [22, 4, 11], [5, "be", "rt_sb_stack_err"], [1, 0, 11], [21]],
                    Trap
                ),
                [7],
                "i64"
            ),
            nil
        ],
        [
            "M-mixed-label",
            xa_be_x64_leaf_st_clone(
                xa_be_x64_leaf_st_ir([[10, 7, 0], [5, "e", "9"], [14, 0, 7, 8], [21], [0, "9"], [21]]),
                [7],
                "i64"
            ),
            nil
        ],
        [
            "M-sse-reg-ok",
            xa_be_x64_leaf_st_clone([[0, "f"], [86, 0, 1], [21]], nil, "f64"),
            [[0, ".Lleaf_t"], [86, 0, 1], [21]]
        ],
        [
            "M-win64-rdi-bad",
            xa_be_x64_leaf_clone_ir_opts(
                [[0, "f"], [1, 0, 7], [21]],
                "f",
                ".Lleaf_t",
                ".Llf_t_",
                nil,
                "i64",
                true
            ),
            nil
        ],
        [
            "M-win64-xmm6-bad",
            xa_be_x64_leaf_clone_ir_opts(
                [[0, "f"], [86, 0, 6], [21]],
                "f",
                ".Lleaf_t",
                ".Llf_t_",
                nil,
                "f64",
                true
            ),
            nil
        ],
        [
            "M-win64-ok",
            xa_be_x64_leaf_clone_ir_opts(
                [[0, "f"], [86, 0, 1], [21]],
                "f",
                ".Lleaf_t",
                ".Llf_t_",
                nil,
                "f64",
                true
            ),
            [[0, ".Lleaf_t"], [86, 0, 1], [21]]
        ],
        [
            "M-dbg-transparent",
            xa_be_x64_leaf_st_clone(
                xa_append_fast(
                    [[0, "f"], [0, "xdbg_f_0"], [13, 7, 7], [5, "ne", 9], [0, "xdbg_f_1"], [14, 0, 7, 8], [21]],
                    Trap
                ),
                [7],
                "i64"
            ),
            ExpGood
        ],
        [
            "M-stack-r11-def-ok",
            xa_be_x64_leaf_st_clone(
                xa_append_fast(
                    [[0, "f"], [70, 11, 504], [22, 4, 11], [5, "be", "rt_sb_stack_err"], [4, 11, 0], [79, 0, 11], [21]],
                    Trap
                ),
                nil,
                "f64"
            ),
            [[0, ".Lleaf_t"], [4, 11, 0], [79, 0, 11], [21]]
        ]
    ].

%% AIR-source leaf-verifier test cases for `xa-be-x64-leaf-selftest` (names starting with `A-`).
xa_be_x64_leaf_selftest_cases_a(Add1, Retnil, Rett, I64p, Ii, Ib) ->
    [
        ["A-add1", xa_be_x64_leaf_st_air(Add1, I64p, "i64"), true],
        [
            "A-param-not-val",
            xa_be_x64_leaf_st_air(
                ("(air-module m (func f ((x i64)) -> (val) (block entry ((x i64)) (= (v val) (l.fix.word x))" ++ " (ret v))))"),
                I64p,
                "i64"
            ),
            nil
        ],
        [
            "A-ret-not-val",
            xa_be_x64_leaf_st_air(
                ("(air-module m (func f ((x val)) -> (i64) (block entry ((x val)) (= (w i64) (l.val.bits x))" ++ " (ret w))))"),
                I64p,
                "bool"
            ),
            nil
        ],
        ["A-dup-block", xa_be_x64_leaf_air_ok_p(xa_be_x64_leaf_st_dup_blk_fn(), I64p, "i64"), nil],
        ["A-nil-ret-i64", xa_be_x64_leaf_st_air(Retnil, I64p, "i64"), nil],
        ["A-nil-ret-bool", xa_be_x64_leaf_st_air(Retnil, I64p, "bool"), true],
        ["A-t-ret-bool", xa_be_x64_leaf_st_air(Rett, I64p, "bool"), true],
        [
            "A-loop-fixpoint",
            xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n a"), Ii, "i64"),
            true
        ],
        [
            "A-loop-bool-src",
            xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n a"), Ib, "i64"),
            nil
        ],
        [
            "A-raw-imm-src",
            xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n (i 5)"), Ii, "i64"),
            nil
        ],
        [
            "A-entry-edge",
            xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump entry n2 ba)", "n a"), Ii, "i64"),
            nil
        ],
        ["A-arity", xa_be_x64_leaf_st_air(Add1, Ii, "i64"), nil],
        [
            "A-call",
            xa_be_x64_leaf_st_air(
                ("(air-module m (func f ((x val)) -> (val) (block entry ((x val))" ++ " (= (r val) (call.rt (sym rt_add2) x x)) (ret r))))"),
                I64p,
                "bool"
            ),
            nil
        ],
        [
            "A-div",
            xa_be_x64_leaf_st_air(
                ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" ++ " (= (q i64) (l.sdiv w (i 16))) (= (v val) (l.fix.word q)) (ret v))))"),
                I64p,
                "i64"
            ),
            nil
        ],
        ["A-ssa-redef", xa_be_x64_leaf_air_ok_p(xa_be_x64_leaf_st_redef_fn(), I64p, "i64"), nil]
    ].

%% Emit a Win64 C-ABI 0-arg lifecycle wrapper saving all Win64 nonvol GPRs + xmm6..15 around call target and
%% preserving the caller's GetLastError value across the runtime call (design 5.2: every C-callable entrypoint).
xa_be_x64_win64_life_wrap0(CSym, RtSym) ->
    A0 = xa_be_x64_win64_save_xmms(
        6,
        [
            [12, 4, 216],
            [18, 15],
            [18, 14],
            [18, 13],
            [18, 12],
            [18, 6],
            [18, 7],
            [18, 5],
            [18, 3],
            [0, CSym]
        ]
    ),
    A1 = begin
        _Th1 = A0,
        _Th2 = al_cons([9, "GetLastError"], _Th1),
        _Th3 = al_cons([3, 4, 192, 0], _Th2),
        _Th4 = al_cons([9, RtSym], _Th3),
        _Th5 = al_cons([3, 4, 200, 0], _Th4),
        _Th6 = al_cons([2, 1, 4, 192], _Th5),
        _Th7 = al_cons([9, "SetLastError"], _Th6),
        al_cons([2, 0, 4, 200], _Th7)
    end,
    A2 = xa_be_x64_win64_restore_xmms(6, A1),
    A3 = begin
        _Th1_1 = A2,
        _Th2_1 = al_cons([11, 4, 216], _Th1_1),
        _Th3_1 = al_cons([19, 15], _Th2_1),
        _Th4_1 = al_cons([19, 14], _Th3_1),
        _Th5_1 = al_cons([19, 13], _Th4_1),
        _Th6_1 = al_cons([19, 12], _Th5_1),
        _Th7_1 = al_cons([19, 6], _Th6_1),
        _Th8 = al_cons([19, 7], _Th7_1),
        _Th9 = al_cons([19, 5], _Th8),
        _Th10 = al_cons([19, 3], _Th9),
        al_cons([21], _Th10)
    end,
    lists:reverse(A3).

%% Emit POSIX tc-r15 internal rt_lib_enter and rt_lib_run_init_on_tc (zero gs:/rdgsbase/wrgsbase/arch_prctl).
xa_be_x64_emit_tc_r15_lib_helpers() ->
    xa_be_x64_emit_posix_r15_lib_helpers().

%% Emit x86-64 library lifecycle wrappers for target descriptor td with optional R2 ext-bytes exports (`eb-p`).
xa_be_x64_emit_lib_lifecycle_wrappers_td_opt(LibPfx, Td, EbP) ->
    Pfx = case is_list(LibPfx) of
        true -> LibPfx;
        false -> ""
    end,
    Win64P = case (not (Td =:= nil orelse Td =:= [])) of true -> xa_tgt_win64_abi_p(Td); false -> nil end,
    TcR15P = case (not (Td =:= nil orelse Td =:= [])) of true -> xa_tgt_tc_r15_p(Td); false -> nil end,
    case al_truthy(Win64P) of
        true -> xa_append_fast(
            [[0, (Pfx ++ "alien_abi_version")], [4, 0, 1], [21]],
            xa_append_fast(
                xa_be_x64_win64_life_wrap0((Pfx ++ "alien_lib_init"), "rt_lib_init"),
                xa_append_fast(
                    xa_be_x64_win64_life_wrap0((Pfx ++ "alien_lib_thread_detach"), "rt_lib_thread_detach"),
                    xa_append_fast(
                        xa_be_x64_win64_life_wrap0((Pfx ++ "alien_lib_shutdown"), "rt_lib_shutdown"),
                        xa_append_fast(
                            xa_be_x64_win64_life_wrap0((Pfx ++ "alien_last_error"), "rt_lib_last_error"),
                            xa_be_x64_emit_win64_lib_helpers()
                        )
                    )
                )
            )
        );
        false -> case al_truthy(TcR15P) of
            true -> xa_append_fast(
                xa_append_fast(
                    case al_truthy(EbP) of
                        true -> xa_be_x64_emit_eb_lifecycle_wrappers(Pfx);
                        false -> nil
                    end,
                    [
                        [0, (Pfx ++ "alien_abi_version")],
                        [4, 0, 1],
                        [21],
                        [0, (Pfx ++ "alien_lib_init")],
                        [7, "rt_lib_init"],
                        [0, (Pfx ++ "alien_lib_thread_detach")],
                        [7, "rt_lib_thread_detach"],
                        [0, (Pfx ++ "alien_lib_shutdown")],
                        [7, "rt_lib_shutdown"],
                        [0, (Pfx ++ "alien_last_error")],
                        [7, "rt_lib_last_error"]
                    ]
                ),
                xa_be_x64_emit_posix_r15_lib_helpers()
            );
            false -> xa_be_x64_emit_lib_lifecycle_wrappers_opt(LibPfx, EbP)
        end
    end.

%% Emit x86-64 library lifecycle wrappers for target descriptor td (SysV, Android-x64 tc-r15, Win64).
xa_be_x64_emit_lib_lifecycle_wrappers_td(LibPfx, Td) ->
    xa_be_x64_emit_lib_lifecycle_wrappers_td_opt(LibPfx, Td, true).

%% Emit x86-64 standalone C main wrapper for target descriptor td (SysV, Android-x64 tc-r15, Win64).
xa_be_x64_emit_x64_c_main_td(EntryFnLbl, Td, NurseryBytes) ->
    Win64P = case (not (Td =:= nil orelse Td =:= [])) of true -> xa_tgt_win64_abi_p(Td); false -> nil end,
    TcR15P = case (not (Td =:= nil orelse Td =:= [])) of true -> xa_tgt_tc_r15_p(Td); false -> nil end,
    case al_truthy(Win64P) of
        true -> Pro = xa_be_x64_win64_save_xmms(
            6,
            [
                [12, 4, 216],
                [18, 15],
                [18, 14],
                [18, 13],
                [18, 12],
                [18, 6],
                [18, 7],
                [18, 5],
                [18, 3],
                [0, "main"]
            ]
        ),
        A0 = xa_append_fast(
            lists:reverse(Pro),
            [
                [1, 5, 4],
                [3, 4, 192, 1],
                [3, 4, 200, 2],
                [4, 7, 131072],
                [9, "rt_pal_mmap_anon_raw"],
                [10, 0, 0],
                [5, "le", ".Lx64_cmain_fail"],
                [1, 15, 0],
                [3, 15, 0, 15],
                [9, "rt_pal_stack_limit_raw"],
                [71, 504, 0],
                [2, 7, 4, 192],
                [2, 6, 4, 200],
                [4, 2, NurseryBytes],
                [9, "rt_init_main_tc"],
                [70, 12, 70016],
                [70, 13, 70024],
                [4, 3, 7],
                [4, 14, 7],
                [4, 11, 0],
                [3, 4, 0, 11],
                [20, 0],
                [20, 0],
                [9, "xa_init_program"]
            ]
        ),
        A1 = case (is_list(EntryFnLbl) andalso (al_len(EntryFnLbl) > 0)) of
            true -> xa_append_fast(A0, [[9, "rt_freeze_const_globals"], [9, EntryFnLbl]]);
            false -> xa_append_fast(A0, [[163, 0, 0]])
        end,
        EpiOk = lists:reverse(xa_be_x64_win64_restore_xmms(6, nil)),
        EpiFl = lists:reverse(xa_be_x64_win64_restore_xmms(6, nil)),
        A2 = xa_append_fast(
            [
                [1, 11, 0],
                [31, 11, 7],
                [10, 11, 0],
                [5, "ne", ".Lx64_cmain_zret"],
                [36, 0, 3],
                [7, ".Lx64_cmain_ret"],
                [0, ".Lx64_cmain_zret"],
                [163, 0, 0],
                [0, ".Lx64_cmain_ret"],
                [11, 4, 16]
            ],
            xa_append_fast(
                EpiOk,
                xa_append_fast(
                    [
                        [11, 4, 216],
                        [19, 15],
                        [19, 14],
                        [19, 13],
                        [19, 12],
                        [19, 6],
                        [19, 7],
                        [19, 5],
                        [19, 3],
                        [21],
                        [0, ".Lx64_cmain_fail"],
                        [4, 0, 1]
                    ],
                    xa_append_fast(
                        EpiFl,
                        [[11, 4, 216], [19, 15], [19, 14], [19, 13], [19, 12], [19, 6], [19, 7], [19, 5], [19, 3], [21]]
                    )
                )
            )
        ),
        xa_append_fast(A1, A2);
        false -> case al_truthy(TcR15P) of
            true -> A0_1 = [
                [0, "main"],
                [18, 3],
                [18, 5],
                [18, 12],
                [18, 13],
                [18, 14],
                [18, 15],
                [12, 4, 24],
                [3, 4, 0, 7],
                [3, 4, 8, 6],
                [4, 7, 131072],
                [9, "rt_pal_mmap_anon_raw"],
                [10, 0, 0],
                [5, "le", ".Lx64_cmain_fail"],
                [1, 15, 0],
                [3, 15, 0, 15],
                [1, 0, 4],
                [12, 0, 6291456],
                [71, 504, 0],
                [2, 7, 4, 0],
                [2, 6, 4, 8],
                [4, 2, NurseryBytes],
                [9, "rt_init_main_tc"],
                [70, 12, 70016],
                [70, 13, 70024],
                [4, 3, 7],
                [4, 14, 7],
                [20, 0],
                [1, 5, 4],
                [20, 0],
                [9, "xa_init_program"]
            ],
            A1_1 = case (is_list(EntryFnLbl) andalso (al_len(EntryFnLbl) > 0)) of
                true -> xa_append_fast(A0_1, [[9, "rt_freeze_const_globals"], [9, EntryFnLbl]]);
                false -> xa_append_fast(A0_1, [[163, 0, 0]])
            end,
            A2_1 = [
                [1, 11, 0],
                [31, 11, 7],
                [10, 11, 0],
                [5, "ne", ".Lx64_cmain_zret"],
                [36, 0, 3],
                [7, ".Lx64_cmain_ret"],
                [0, ".Lx64_cmain_zret"],
                [163, 0, 0],
                [0, ".Lx64_cmain_ret"],
                [11, 4, 40],
                [19, 15],
                [19, 14],
                [19, 13],
                [19, 12],
                [19, 5],
                [19, 3],
                [21],
                [0, ".Lx64_cmain_fail"],
                [4, 0, 1],
                [11, 4, 24],
                [19, 15],
                [19, 14],
                [19, 13],
                [19, 12],
                [19, 5],
                [19, 3],
                [21]
            ],
            xa_append_fast(A1_1, A2_1);
            false -> xa_be_x64_emit_x64_c_main(EntryFnLbl, NurseryBytes)
        end
    end.

%% Resolve an Alien function name to its AIR label string using fn-lbl-map (with xfn_ fallback).
xa_be_x64_resolve_cb_lbl(FnName, FnLblMap) ->
    S = al_str(FnName),
    H1 = case (FnLblMap =:= nil orelse FnLblMap =:= []) of
        true -> nil;
        false -> xa_sb_get(S, FnLblMap)
    end,
    case (not (H1 =:= nil orelse H1 =:= [])) of
        true -> al_car(al_cdr(H1));
        false ->
            S2 = ("xfn_" ++ S),
            H2 = case (FnLblMap =:= nil orelse FnLblMap =:= []) of
                true -> nil;
                false -> xa_sb_get(S2, FnLblMap)
            end,
            case (not (H2 =:= nil orelse H2 =:= [])) of
                true -> al_car(al_cdr(H2));
                false -> S2
            end
    end.

%% Normalize frozen ffi-callback params shaped (name ty) or (name . ty) into (name . ty) pairs for every marshaller.
xa_be_x64_cb_norm_params(Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Params),
            xa_be_x64_cb_norm_params(
                al_cdr(Params),
                al_cons(case (is_list(P) andalso P =/= []) of
                    true -> al_cons(al_car(P), al_sym(xa_be_x64_param_fty(P)));
                    false -> P
                end, Acc)
            )
    end.

%% Emit x86-64 static C-ABI callback trampolines for ffi-callback descriptors ((cb-label alien-fn params ret-ty) ...).
xa_be_x64_emit_callback_tramps_loop(Cbs, TgtDesc, FnLblMap, Acc) ->
    case (Cbs =:= nil orelse Cbs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cb = al_car(Cbs),
            CbLbl = al_str(al_nth(0, Cb)),
            Afn = al_nth(1, Cb),
            Params = xa_be_x64_cb_norm_params(al_nth(2, Cb), nil),
            RetTy = al_str(al_nth(3, Cb)),
            Flbl = xa_be_x64_resolve_cb_lbl(Afn, FnLblMap),
            Decl = ['export-c', CbLbl, Afn, Params, RetTy],
            Tir = xa_be_x64_emit_export_c_tramp_lbl_td(Decl, "", Flbl, TgtDesc),
            xa_be_x64_emit_callback_tramps_loop(al_cdr(Cbs), TgtDesc, FnLblMap, xa_rev_prepend(Tir, Acc))
    end.

%% Emit x86-64 static C-ABI callback trampolines for ffi-callback descriptors.
xa_be_x64_emit_callback_tramps(Cbs, TgtDesc, FnLblMap) ->
    case (Cbs =:= nil orelse Cbs =:= []) of
        true -> nil;
        false -> xa_be_x64_emit_callback_tramps_loop(Cbs, TgtDesc, FnLblMap, nil)
    end.

%% Opcode of a 16-byte baseline SSE/SSE2 register-register vector binop, or nil when handled by a multi-op helper.
xa_be_x64_v_binop_opc_16(Opstr, Ety) ->
    case (Opstr =:= "v.add") of
        true -> case (Ety =:= "f64") of
            true -> 99;
            false -> case (Ety =:= "f32") of
                true -> 169;
                false -> case (Ety =:= "i32") of
                    true -> 154;
                    false -> case (Ety =:= "i64") of
                        true -> 192;
                        false -> case (Ety =:= "i8") of
                            true -> 179;
                            false -> nil
                        end
                    end
                end
            end
        end;
        false -> case (Opstr =:= "v.sub") of
            true -> case (Ety =:= "f64") of
                true -> 194;
                false -> case (Ety =:= "f32") of
                    true -> 198;
                    false -> case (Ety =:= "i32") of
                        true -> 199;
                        false -> case (Ety =:= "i64") of
                            true -> 193;
                            false -> nil
                        end
                    end
                end
            end;
            false -> case (Opstr =:= "v.mul") of
                true -> case (Ety =:= "f64") of
                    true -> 100;
                    false -> case (Ety =:= "f32") of
                        true -> 170;
                        false -> nil
                    end
                end;
                false -> case (Opstr =:= "v.div") of
                    true -> case (Ety =:= "f64") of
                        true -> 208;
                        false -> nil
                    end;
                    false -> case (Opstr =:= "v.min") of
                        true -> case (Ety =:= "f32") of
                            true -> 200;
                            false -> case (Ety =:= "f64") of
                                true -> 201;
                                false -> nil
                            end
                        end;
                        false -> case (Opstr =:= "v.max") of
                            true -> case (Ety =:= "f32") of
                                true -> 202;
                                false -> case (Ety =:= "f64") of
                                    true -> 203;
                                    false -> nil
                                end
                            end;
                            false -> case (Opstr =:= "v.cmpeq") of
                                true -> case (Ety =:= "i8") of
                                    true -> 82;
                                    false -> nil
                                end;
                                false -> case (Opstr =:= "v.cmpgt") of
                                    true -> case (Ety =:= "i8") of
                                        true -> 181;
                                        false -> case (Ety =:= "i32") of
                                            true -> 204;
                                            false -> nil
                                        end
                                    end;
                                    false -> case (Opstr =:= "v.or") of
                                        true -> 83;
                                        false -> case (Opstr =:= "v.and") of
                                            true -> 195;
                                            false -> case (Opstr =:= "v.xor") of
                                                true -> 168;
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

%% Register-resident `v.sqrt` of a `(vec f64 2)` or `(vec f64 4)`: one `sqrtpd dst, src` (16 bytes) or AVX `vsqrtpd
%% ymm_dst, ymm_src` (32 bytes, MIR 214), whose destination is write-only, so every register pair (aliased or not) is
%% exact; nil when either side is spilled.
xa_be_x64_v_fast_sqrt(SrcOp, D0Xloc, D0Ty, LocMap, Vmap, Fr, St) ->
    Dx = xa_be_x64_op_xmm_id(D0Xloc),
    Sx = xa_be_x64_v_op_xid(SrcOp, LocMap, Vmap, Fr),
    Tb = xa_be_x64_v_bytes(D0Ty),
    case ((Dx < 0) orelse (Sx < 0)) of
        true -> nil;
        false -> case (Tb =:= 16) of
            true -> xa_be_x64_emit([209, Dx, Sx], St);
            false -> case ((Tb =:= 32) andalso (al_nth(0, xa_be_x64_vec_info(D0Ty)) =:= "f64")) of
                true -> xa_be_x64_emit([214, Dx, Sx], St);
                false -> nil
            end
        end
    end.

%% Memory-staged `v.sqrt` of a `(vec f64 2)` in any location: the source loads all 128 bits into the destination
%% register (a spilled destination borrows a saved XMM temporary), `sqrtpd` runs in place and the result is stored.
xa_be_x64_emit_v_sqrt_mem(D0Xloc, SrcOp, LocMap, Vmap, Fr, DataMap, St) ->
    Dx = xa_be_x64_op_xmm_id(D0Xloc),
    Tx = case (Dx >= 0) of
        true -> Dx;
        false -> xa_be_x64_pick_xmm_temp(Fr, nil)
    end,
    Tmp0 = xa_be_x64_fr_tmp0(Fr),
    S0 = case (Dx < 0) of
        true -> xa_be_x64_emit_xmm_tmp_save_op(Fr, 98, Tmp0, Tx, St);
        false -> St
    end,
    S1 = begin
        _Th1 = S0,
        _Th2 = xa_be_x64_load_op_xmm(SrcOp, Tx, LocMap, Vmap, Fr, DataMap, _Th1),
        _Th3 = xa_be_x64_emit([209, Tx, Tx], _Th2),
        xa_be_x64_store_xmm(D0Xloc, Tx, Fr, _Th3)
    end,
    case (Dx < 0) of
        true -> xa_be_x64_emit_xmm_tmp_rest_op(Fr, 97, Tx, Tmp0, S1);
        false -> S1
    end.

%% Address form of `base + off + disp` for a register-resident v.load / v.store from the base and offset GPR ids `bg`
%% / `og` (-1 outside the general registers), whether the base is a variable (`b-var`), the offset's operand tag
%% `otag`, the immediate offset with the tail displacement folded in (`oimm`, nil unless `otag` is 'imm-i) and that
%% displacement `d0`: 'imm (GPR base + disp) or 'imm-r11 (spilled base loaded into r11), 'sib or 'sib-swap (GPR base and
%% index, swapped for an rsp index), 'b11 or 'b11-swap (spilled base in r11 beside a GPR index), 'o11 (spilled offset in
%% r11 as the index), or nil when no form applies. The emitter (xa-be-x64-v-mem-addr) and the AVX2 dual-width check
%% (xa-be-x64-wide-unlowered-p) share this decision, so they cannot disagree.
% -spec xa_be_x64_v_mem_form(integer(), integer(), any(), any(), any(), any()) -> any().
xa_be_x64_v_mem_form(Bg, Og, BVar, Otag, Oimm, D0) ->
    case (not (Oimm =:= nil orelse Oimm =:= [])) of
        true -> case (not al_truthy(xa_be_x64_i32_fits(Oimm))) of
            true -> nil;
            false -> case (Bg >= 0) of
                true -> imm;
                false -> case al_truthy(BVar) of
                    true -> 'imm-r11';
                    false -> nil
                end
            end
        end;
        false -> case (not ((Otag =:= var) andalso al_truthy(xa_be_x64_i32_fits(D0)))) of
            true -> nil;
            false -> case ((Bg >= 0) andalso (Og >= 0)) of
                true -> case (not (Og =:= 4)) of
                    true -> sib;
                    false -> case (not (Bg =:= 4)) of
                        true -> 'sib-swap';
                        false -> nil
                    end
                end;
                false -> case ((Og >= 0) andalso al_truthy(BVar)) of
                    true -> case (Og =:= 4) of
                        true -> 'b11-swap';
                        false -> b11
                    end;
                    false -> case (Bg >= 0) of
                        true -> o11;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Address `base + off + disp` of a register-resident v.load / v.store (`ext`: nil or the `((imm-i disp))` tail
%% xa-be-x64-vsib-fold-fn appends) as `(list base idx disp sc st)` in the form xa-be-x64-v-mem-form picks: an immediate
%% offset folds into disp (idx -1, a base+disp access), a GPR offset is the SIB index (an rsp index trades places with
%% the base), and one spilled base or offset loads into scratch r11 first. nil when neither form applies (the
%% memory-staged lowering takes over).
xa_be_x64_v_mem_addr(OpBase, OpOff, Ext, LocMap, Vmap, Fr, St) ->
    D0 = xa_be_x64_v_ext_disp(Ext),
    Bg = xa_be_x64_sel_op_gpr(OpBase, LocMap, Vmap, Fr),
    Og = xa_be_x64_sel_op_gpr(OpOff, LocMap, Vmap, Fr),
    Oimm = case (xa_air_v_op_tag(OpOff) =:= 'imm-i') of
        true -> (D0 + xa_air_v_op_arg1(OpOff));
        false -> nil
    end,
    Form = xa_be_x64_v_mem_form(Bg, Og, (xa_air_v_op_tag(OpBase) =:= var), xa_air_v_op_tag(OpOff), Oimm, D0),
    case (Form =:= nil orelse Form =:= []) of
        true -> nil;
        false -> case (Form =:= imm) of
            true -> [Bg, -1, Oimm, 0, St];
            false -> case (Form =:= 'imm-r11') of
                true -> [11, -1, Oimm, 0, xa_be_x64_load_op_gpr(OpBase, 11, LocMap, Vmap, Fr, nil, nil, St)];
                false -> case (Form =:= sib) of
                    true -> [Bg, Og, D0, 0, St];
                    false -> case (Form =:= 'sib-swap') of
                        true -> [Og, Bg, D0, 0, St];
                        false -> case (Form =:= b11) of
                            true -> [11, Og, D0, 0, xa_be_x64_load_op_gpr(OpBase, 11, LocMap, Vmap, Fr, nil, nil, St)];
                            false -> case (Form =:= 'b11-swap') of
                                true -> [Og, 11, D0, 0, xa_be_x64_load_op_gpr(OpBase, 11, LocMap, Vmap, Fr, nil, nil, St)];
                                false -> [Bg, 11, D0, 0, xa_be_x64_load_op_gpr(OpOff, 11, LocMap, Vmap, Fr, nil, nil, St)]
                            end
                        end
                    end
                end
            end
        end
    end.

%% GPR id of operand `op` under an allocation (`vmap`: AIR name -> vreg id, `loc-map`: vreg id -> location), -1 for a
%% constant or a value outside the general registers: xa-be-x64-sel-op-gpr before the frame exists.
xa_be_x64_ra_op_gpr(Op, Vmap, LocMap) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true ->
            Vid = xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Op)),
            Loc = case (Vid =:= nil orelse Vid =:= []) of
                true -> nil;
                false -> maps:get(Vid, LocMap, nil)
            end,
            case is_list(Loc) of
                true -> xa_be_x64_gpr_id(Loc);
                false -> -1
            end;
        false -> -1
    end.

%% XMM id of operand `op` under an allocation (as xa-be-x64-ra-op-gpr): -1 for a constant or a value placed outside
%% the vector registers, -2 for a variable with no location at all.
xa_be_x64_ra_op_xmm(Op, Vmap, LocMap) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true ->
            Vid = xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Op)),
            Loc = case (Vid =:= nil orelse Vid =:= []) of
                true -> nil;
                false -> maps:get(Vid, LocMap, nil)
            end,
            case (Loc =:= nil orelse Loc =:= []) of
                true -> -2;
                false -> case is_list(Loc) of
                    true -> xa_be_x64_xmm_id(Loc);
                    false -> -1
                end
            end;
        false -> -1
    end.

%% True when 256-bit instruction `ins` of AIR-L function data `valtbl` has no register-resident lowering under the
%% allocation (`vmap`, `loc-map`), mirroring the fast path's failure tests (xa-be-x64-emit-v-fast): a vector operand or
%% result outside the vector registers, a v.load / v.store without an address form (xa-be-x64-v-mem-form: both its
%% base and its variable offset outside the general registers, say), an add / sub / mul / div / xor / or without a VEX
%% form for its lane type, a broadcast without a register-resident form (xa-be-x64-wide-bcast-bad-p), or any other
%% 256-bit op (none occurs in a dual-width arm, so it fails safe). Non-256-bit instructions are never reported.
xa_be_x64_wide_inst_bad_p(Ins, Valtbl, Vmap, LocMap) ->
    Opstr = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    D0Ty = case (is_list(Ds) andalso Ds =/= []) of
        true -> xa_air_v_dst_type(al_car(Ds));
        false -> nil
    end,
    HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
    Rem = case al_truthy(HasTy) of
        true -> al_cdr(Args);
        false -> Args
    end,
    case (not ((al_len(Opstr) > 2) andalso (al_at(Opstr, 0) =:= 118) andalso (al_at(Opstr, 1) =:= 46))) of
        true -> nil;
        false -> case (not al_truthy(xa_be_x64_v_wide_inst_p(Opstr, Args, D0Ty, Valtbl))) of
            true -> nil;
            false -> case ((Opstr =:= "v.extract") andalso
                (is_list(D0Ty) andalso D0Ty =/= []) andalso
                (al_car(D0Ty) =:= vec) andalso
                (xa_be_x64_v_bytes(D0Ty) =:= 16)) of
                true -> K = case ((is_list(Rem) andalso Rem =/= []) andalso al_pairp(al_cdr(Rem))) of
                    true -> xa_air_v_op_arg1(al_nth(1, Rem));
                    false -> -1
                end,
                ((not (is_list(Rem) andalso Rem =/= [])) orelse
                    (xa_be_x64_ra_op_xmm(al_car(Rem), Vmap, LocMap) < 0) orelse
                    (not ((K =:= 0) orelse (K =:= 1))));
                false -> case (Opstr =:= "v.movemask") of
                    true -> case (not (is_list(Rem) andalso Rem =/= [])) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (xa_be_x64_ra_op_xmm(al_car(Rem), Vmap, LocMap) < 0) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    begin
                                        Ety = al_nth(0, xa_be_x64_vec_info(xa_air_v_op_type(al_car(Rem), Valtbl))),
                                        (not ((Ety =:= "i8") orelse (Ety =:= "i32") orelse (Ety =:= "f64")))
                                    end
                            end
                    end;
                    false -> case ((is_list(Ds) andalso Ds =/= []) andalso
                        (xa_be_x64_ra_op_xmm([var, xa_air_v_dst_name(al_car(Ds))], Vmap, LocMap) =:= -1)) of
                        true -> true;
                        false -> case (Opstr =:= "v.load") of
                            true -> xa_be_x64_wide_mem_bad_p(Rem, al_cdr(al_cdr(Rem)), Vmap, LocMap);
                            false -> case (Opstr =:= "v.store") of
                                true -> case (not al_pairp(al_cdr(al_cdr(Rem)))) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case (xa_be_x64_ra_op_xmm(al_nth(2, Rem), Vmap, LocMap) < 0) of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                xa_be_x64_wide_mem_bad_p(Rem, al_cdr(al_cdr(al_cdr(Rem))), Vmap, LocMap)
                                        end
                                end;
                                false -> case ((Opstr =:= "v.add") orelse
                                    (Opstr =:= "v.sub") orelse
                                    (Opstr =:= "v.mul") orelse
                                    (Opstr =:= "v.div") orelse
                                    (Opstr =:= "v.cmpeq") orelse
                                    (Opstr =:= "v.cmpgt") orelse
                                    (Opstr =:= "v.xor") orelse
                                    (Opstr =:= "v.or")) of
                                    true -> ((not al_pairp(al_cdr(Args))) orelse
                                        (xa_be_x64_ra_op_xmm(al_nth(0, Args), Vmap, LocMap) < 0) orelse
                                        (xa_be_x64_ra_op_xmm(al_nth(1, Args), Vmap, LocMap) < 0) orelse
                                        al_null(xa_be_x64_v_binop_opc(Opstr, al_nth(0, xa_be_x64_vec_info(D0Ty)), 32)));
                                    false -> case (Opstr =:= "v.fma") of
                                        true -> ((not al_pairp(al_cdr(al_cdr(Args)))) orelse
                                            (xa_be_x64_ra_op_xmm(al_nth(0, Args), Vmap, LocMap) < 0) orelse
                                            (xa_be_x64_ra_op_xmm(al_nth(1, Args), Vmap, LocMap) < 0) orelse
                                            (xa_be_x64_ra_op_xmm(al_nth(2, Args), Vmap, LocMap) < 0) orelse
                                            (not ((al_nth(0, xa_be_x64_vec_info(D0Ty)) =:= "f64") orelse
                                                (al_nth(0, xa_be_x64_vec_info(D0Ty)) =:= "f32"))));
                                        false -> case (Opstr =:= "v.sqrt") of
                                            true -> ((not (is_list(Rem) andalso Rem =/= [])) orelse
                                                (xa_be_x64_ra_op_xmm(al_car(Rem), Vmap, LocMap) < 0));
                                            false -> case (Opstr =:= "v.pack") of
                                                true -> ((not al_pairp(al_cdr(Rem))) orelse
                                                    (xa_be_x64_ra_op_xmm(al_nth(0, Rem), Vmap, LocMap) < 0) orelse
                                                    (xa_be_x64_ra_op_xmm(al_nth(1, Rem), Vmap, LocMap) < 0));
                                                false -> case (Opstr =:= "v.extract") of
                                                    true -> ((not (is_list(Rem) andalso Rem =/= [])) orelse
                                                        (xa_be_x64_ra_op_xmm(al_car(Rem), Vmap, LocMap) < 0));
                                                    false -> case (Opstr =:= "v.broadcast") of
                                                        true -> xa_be_x64_wide_bcast_bad_p(Rem, D0Ty, Vmap, LocMap);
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

%% True when a 256-bit `v.broadcast` of the scalar operand `(car rem)` into `d0-ty` has no register-resident lowering
%% under the allocation, mirroring the 32-byte cases of xa-be-x64-v-fast-broadcast: a zero splat always lowers, an
%% `f64` lane takes a variable (in a register or a slot) or a literal, an `f32` lane a variable, an `i32` / `i64` lane a
%% variable or an integer literal (through r11 when not in a general register), and an `i8` lane only a scalar held in a
%% general register.
xa_be_x64_wide_bcast_bad_p(Rem, D0Ty, Vmap, LocMap) ->
    case (not (is_list(Rem) andalso Rem =/= [])) of
        true -> true;
        false ->
            Src = al_car(Rem),
            Tag = xa_air_v_op_tag(Src),
            Ety = al_nth(0, xa_be_x64_vec_info(D0Ty)),
            case (((Tag =:= 'imm-i') andalso (xa_air_v_op_arg1(Src) =:= 0)) orelse
                ((Tag =:= 'imm-f') andalso (xa_air_v_op_arg1(Src) =:= "0.0"))) of
                true -> nil;
                false -> case (Ety =:= "f64") of
                    true -> (not ((Tag =:= var) orelse (Tag =:= 'imm-f')));
                    false -> case (Ety =:= "f32") of
                        true -> (not (Tag =:= var));
                        false -> case ((Ety =:= "i32") orelse (Ety =:= "i64")) of
                            true -> (not ((Tag =:= var) orelse (Tag =:= 'imm-i')));
                            false -> case (Ety =:= "i8") of
                                true -> (xa_be_x64_ra_op_gpr(Src, Vmap, LocMap) < 0);
                                false -> true
                            end
                        end
                    end
                end
            end
    end.

%% True when the base and offset `rem` (then tail `ext`) of a 256-bit v.load / v.store have no address form
%% (xa-be-x64-v-mem-form) under the allocation.
xa_be_x64_wide_mem_bad_p(Rem, Ext, Vmap, LocMap) ->
    case (not ((is_list(Rem) andalso Rem =/= []) andalso al_pairp(al_cdr(Rem)))) of
        true -> true;
        false ->
            Ob = al_nth(0, Rem),
            Oo = al_nth(1, Rem),
            D0 = xa_be_x64_v_ext_disp(Ext),
            Oimm = case (xa_air_v_op_tag(Oo) =:= 'imm-i') of
                true -> (D0 + xa_air_v_op_arg1(Oo));
                false -> nil
            end,
            al_null(xa_be_x64_v_mem_form(
    xa_be_x64_ra_op_gpr(Ob, Vmap, LocMap),
    xa_be_x64_ra_op_gpr(Oo, Vmap, LocMap),
    (xa_air_v_op_tag(Ob) =:= var),
    xa_air_v_op_tag(Oo),
    Oimm,
    D0
))
    end.

%% True when some 256-bit value of AIR-L function `air-fn` (a block parameter included, which moves on edges as a
%% "ymmN" register) is placed outside the vector registers, or some 256-bit instruction has no register-resident
%% lowering (xa-be-x64-wide-inst-bad-p), under the allocation (`vmap`, `loc-map`): a dual-width AVX2 function must then
%% drop its 256-bit arms (xa-be-x64-ra-remat-ipra) instead of failing to compile.
xa_be_x64_wide_unlowered_p(AirFn, Vmap, LocMap) ->
    Blocks = xa_air_fn_blocks(AirFn),
    Valtbl = xa_air_fn_valtbl(AirFn),
    case xa_be_x64_wide_spill_loop(
        case (Valtbl =:= nil orelse Valtbl =:= []) of
            true -> nil;
            false -> maps:keys(Valtbl)
        end,
        Valtbl,
        Vmap,
        LocMap
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_x64_wide_unlowered_blks(Blocks, 0, al_len(Blocks), Valtbl, Vmap, LocMap)
    end.

%% True when a 256-bit value among the names `ns` has a location outside the vector registers.
xa_be_x64_wide_spill_loop(Ns, Valtbl, Vmap, LocMap) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_be_x64_wide_ty_p(xa_air_v_val_type(al_car(Ns), Valtbl))) andalso
            (xa_be_x64_ra_op_xmm([var, al_car(Ns)], Vmap, LocMap) =:= -1)) of
            true -> true;
            false -> xa_be_x64_wide_spill_loop(al_cdr(Ns), Valtbl, Vmap, LocMap)
        end
    end.

%% Scan of xa-be-x64-wide-unlowered-p over blocks b..nb-1.
% -spec xa_be_x64_wide_unlowered_blks(any(), integer(), integer(), any(), any(), any()) -> any().
xa_be_x64_wide_unlowered_blks(Blocks, B, Nb, Valtbl, Vmap, LocMap) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_wide_unlowered_insts(xa_air_blk_insts(al_at(Blocks, B)), 0, Valtbl, Vmap, LocMap)) of
            true -> true;
            false -> xa_be_x64_wide_unlowered_blks(Blocks, al_wrap((B + 1)), Nb, Valtbl, Vmap, LocMap)
        end
    end.

%% Scan of xa-be-x64-wide-unlowered-p over the instructions i.. of one block.
% -spec xa_be_x64_wide_unlowered_insts(any(), integer(), any(), any(), any()) -> any().
xa_be_x64_wide_unlowered_insts(Insts, I, Valtbl, Vmap, LocMap) ->
    case (I >= al_len(Insts)) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_wide_inst_bad_p(al_at(Insts, I), Valtbl, Vmap, LocMap)) of
            true -> true;
            false -> xa_be_x64_wide_unlowered_insts(Insts, al_wrap((I + 1)), Valtbl, Vmap, LocMap)
        end
    end.

%% SIB vector move kind (xa-enc-vsib-raw) of a `tb`-byte vector with float lanes `fl`: 0 movupd, 1 movdqu, 2 vmovupd,
%% 3 vmovdqu.
xa_be_x64_v_kind(Tb, Fl) ->
    al_wrap((case (Tb =:= 32) of
    true -> 2;
    false -> 0
end + case al_truthy(Fl) of
    true -> 0;
    false -> 1
end)).

%% Displacement of a folded vector address tail (nil or `((imm-i disp))`, see xa-be-x64-vsib-fold-fn), else 0.
xa_be_x64_v_ext_disp(Ext) ->
    case (is_list(Ext) andalso Ext =/= []) of
        true -> xa_air_v_op_arg1(al_car(Ext));
        false -> 0
    end.

%% Emit a vector move of XMM/YMM register `x` for address `ad` (xa-be-x64-v-mem-addr): the base+disp opcode `opc`, or
%% the SIB form of kind `k` (210 load, or 211 store when `st-p`; xa-enc-vsib-raw). nil when there is no address.
xa_be_x64_v_mem_emit(Ad, Opc, X, K, StP) ->
    case (Ad =:= nil orelse Ad =:= []) of
        true -> nil;
        false -> case (al_nth(1, Ad) < 0) of
            true -> xa_be_x64_emit(
                case al_truthy(StP) of
                    true -> [Opc, al_nth(0, Ad), al_nth(2, Ad), X];
                    false -> [Opc, X, al_nth(0, Ad), al_nth(2, Ad)]
                end,
                al_nth(4, Ad)
            );
            false -> case al_truthy(StP) of
                true -> xa_be_x64_emit(
                    [211, al_nth(0, Ad), al_nth(1, Ad), X, al_nth(2, Ad), al_nth(3, Ad), K],
                    al_nth(4, Ad)
                );
                false -> xa_be_x64_emit(
                    [210, X, al_nth(0, Ad), al_nth(1, Ad), al_nth(2, Ad), al_nth(3, Ad), K],
                    al_nth(4, Ad)
                )
            end
        end
    end.

%% Resolve a register-resident SIMD address (xa-be-x64-v-mem-addr) to `(list base-reg disp st)` for an op with only a
%% base+disp memory form (the widening loads): a SIB address is first summed into scratch r11 with one lea.
xa_be_x64_v_addr(OpBase, OpOff, Ext, LocMap, Vmap, Fr, St) ->
    Ad = xa_be_x64_v_mem_addr(OpBase, OpOff, Ext, LocMap, Vmap, Fr, St),
    case (Ad =:= nil orelse Ad =:= []) of
        true -> nil;
        false -> case (al_nth(1, Ad) < 0) of
            true -> [al_nth(0, Ad), al_nth(2, Ad), al_nth(4, Ad)];
            false -> [
                11,
                0,
                xa_be_x64_emit([148, 11, al_nth(0, Ad), al_nth(1, Ad), al_nth(3, Ad), al_nth(2, Ad)], al_nth(4, Ad))
            ]
        end
    end.

%% Baseline SSE2 4-wide `i32` multiply (pmuludq + pshufd + punpckldq, zero SSE4.1): dx = ax * bx (mod 2^32).
%% Uses `dx` as the second working register when `dx` aliases neither input, so only `xmm15` (free scratch) is needed.
xa_be_x64_v_fast_i32_mul(Dx, Ax, Bx, Fr, St) ->
    ReuseDx = ((not (Dx =:= Ax)) andalso (not (Dx =:= Bx))),
    T0 = xa_be_x64_pick_xmm_temp(Fr, [Dx, Ax, Bx]),
    T1 = case al_truthy(ReuseDx) of
        true -> Dx;
        false -> xa_be_x64_pick_xmm_temp(Fr, [Dx, Ax, Bx, T0])
    end,
    Tmp0 = xa_be_x64_fr_tmp0(Fr),
    Tmp1 = xa_be_x64_fr_tmp1(Fr),
    S0 = xa_be_x64_emit_xmm_tmp_save(Fr, 5, Tmp0, T0, St),
    S1 = case al_truthy(ReuseDx) of
        true -> S0;
        false -> xa_be_x64_emit_xmm_tmp_save(Fr, 5, Tmp1, T1, S0)
    end,
    S2 = begin
        _Th1 = S1,
        _Th2 = xa_be_x64_emit([155, T0, Ax, 245], _Th1),
        _Th3 = xa_be_x64_emit([155, T1, Bx, 245], _Th2),
        _Th4 = xa_be_x64_emit([205, T0, T1], _Th3),
        _Th5 = xa_be_x64_emit([152, T1, Ax], _Th4),
        _Th6 = xa_be_x64_emit([205, T1, Bx], _Th5),
        _Th7 = xa_be_x64_emit([155, T1, T1, 8], _Th6),
        _Th8 = xa_be_x64_emit([155, T0, T0, 8], _Th7),
        xa_be_x64_emit([206, T1, T0], _Th8)
    end,
    S3 = case al_truthy(ReuseDx) of
        true -> S2;
        false ->
            _Th1_1 = S2,
            _Th2_1 = xa_be_x64_emit([152, Dx, T1], _Th1_1),
            xa_be_x64_emit_xmm_tmp_rest(Fr, T1, 5, Tmp1, _Th2_1)
    end,
    xa_be_x64_emit_xmm_tmp_rest(Fr, T0, 5, Tmp0, S3).

%% Baseline SSE2 4-wide signed `i32` min (`min-p = t`) or max (`min-p = nil`) via pcmpgtd + pxor + pand (zero SSE4.1).
%% Commutes operands when `dx == bx` so only a single scratch register (`xmm15`, free) is needed with zero spills.
xa_be_x64_v_fast_i32_minmax(MinP, Dx, Ax, Bx, Fr, St) ->
    case (Ax =:= Bx) of
        true ->
            case (Dx =:= Ax) of
                true -> St;
                false -> xa_be_x64_emit([152, Dx, Ax], St)
            end;
        false ->
            A = case (Dx =:= Bx) of
                true -> Bx;
                false -> Ax
            end,
            B = case (Dx =:= Bx) of
                true -> Ax;
                false -> Bx
            end,
            T0 = xa_be_x64_pick_xmm_temp(Fr, [Dx, A, B]),
            Tmp0 = xa_be_x64_fr_tmp0(Fr),
            S0 = xa_be_x64_emit_xmm_tmp_save(Fr, 5, Tmp0, T0, St),
            S1 = case al_truthy(MinP) of
                true ->
                    _Th1 = S0,
                    _Th2 = xa_be_x64_emit([152, T0, B], _Th1),
                    xa_be_x64_emit([204, T0, A], _Th2);
                false ->
                    _Th1_1 = S0,
                    _Th2_1 = xa_be_x64_emit([152, T0, A], _Th1_1),
                    xa_be_x64_emit([204, T0, B], _Th2_1)
            end,
            S2 = case (Dx =:= A) of
                true -> S1;
                false -> xa_be_x64_emit([152, Dx, A], S1)
            end,
            S3 = begin
                _Th1_2 = S2,
                _Th2_2 = xa_be_x64_emit([168, Dx, B], _Th1_2),
                _Th3 = xa_be_x64_emit([195, Dx, T0], _Th2_2),
                xa_be_x64_emit([168, Dx, B], _Th3)
            end,
            xa_be_x64_emit_xmm_tmp_rest(Fr, T0, 5, Tmp0, S3)
    end.

%% Register-resident 16-byte `v.broadcast` for i8, i32, i64, f32, and f64 using baseline SSE2 instructions.
xa_be_x64_v_fast_broadcast_16(Ety, SrcOp, Dx, LocMap, Vmap, Fr, St) ->
    Tag = xa_air_v_op_tag(SrcOp),
    case (Ety =:= "i8") of
        true -> Sg = xa_be_x64_sel_op_gpr(SrcOp, LocMap, Vmap, Fr),
        case (Sg < 0) of
            true -> nil;
            false ->
                _Th1 = St,
                _Th2 = xa_be_x64_emit([1, 11, Sg], _Th1),
                _Th3 = xa_be_x64_emit([31, 11, 255], _Th2),
                _Th4 = xa_be_x64_emit([77, 11, 11, 16843009], _Th3),
                _Th5 = xa_be_x64_emit([79, Dx, 11], _Th4),
                xa_be_x64_emit([155, Dx, Dx, 0], _Th5)
        end;
        false -> case ((Ety =:= "i32") orelse (Ety =:= "i64")) of
            true -> Sg_1 = xa_be_x64_sel_op_gpr(SrcOp, LocMap, Vmap, Fr),
            Shuf = case (Ety =:= "i32") of
                true -> 0;
                false -> 68
            end,
            case (Sg_1 >= 0) of
                true -> _Th1_1 = St,
                _Th2_1 = xa_be_x64_emit([79, Dx, Sg_1], _Th1_1),
                xa_be_x64_emit([155, Dx, Dx, Shuf], _Th2_1);
                false -> case ((Tag =:= var) orelse (Tag =:= 'imm-i')) of
                    true -> _Th1_2 = St,
                    _Th2_2 = xa_be_x64_load_op_gpr(SrcOp, 11, LocMap, Vmap, Fr, nil, nil, _Th1_2),
                    _Th3_1 = xa_be_x64_emit([79, Dx, 11], _Th2_2),
                    xa_be_x64_emit([155, Dx, Dx, Shuf], _Th3_1);
                    false -> nil
                end
            end;
            false -> case (Ety =:= "f64") of
                true -> Sx = xa_be_x64_v_op_xid(SrcOp, LocMap, Vmap, Fr),
                case (Sx >= 0) of
                    true -> case (Sx =:= Dx) of
                        true -> xa_be_x64_emit([101, Dx, Dx], St);
                        false ->
                            _Th1_3 = St,
                            _Th2_3 = xa_be_x64_emit([152, Dx, Sx], _Th1_3),
                            xa_be_x64_emit([101, Dx, Dx], _Th2_3)
                    end;
                    false -> case (Tag =:= var) of
                        true -> _Th1_4 = St,
                        _Th2_4 = xa_be_x64_load_op_xmm(SrcOp, Dx, LocMap, Vmap, Fr, nil, _Th1_4),
                        xa_be_x64_emit([101, Dx, Dx], _Th2_4);
                        false -> nil
                    end
                end;
                false -> case (Ety =:= "f32") of
                    true -> Sx_1 = xa_be_x64_v_op_xid(SrcOp, LocMap, Vmap, Fr),
                    case (Sx_1 >= 0) of
                        true -> xa_be_x64_emit([155, Dx, Sx_1, 0], St);
                        false -> case (Tag =:= var) of
                            true -> _Th1_5 = St,
                            _Th2_5 = xa_be_x64_load_op_xmm_typed(SrcOp, "f32", Dx, LocMap, Vmap, Fr, nil, _Th1_5),
                            xa_be_x64_emit([155, Dx, Dx, 0], _Th2_5);
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Scalar lane emulation step for `v.min`/`v.max` on integer lanes (`rax`, `r11`) when a vector is spilled, 64-bit or
%% narrower than 16 bytes: i8 / i16 / i32 lanes arrive zero-extended, so both are sign-extended first and the compare
%% is signed like NEON `smin`/`smax`, wasm `min_s`/`max_s` and alien-air-eval.
xa_be_x64_simd_int_minmax(Opstr, Ety, St) ->
    W = case (Ety =:= "i8") of
        true -> 8;
        false -> case (Ety =:= "i16") of
            true -> 16;
            false -> case (Ety =:= "i32") of
                true -> 32;
                false -> 0
            end
        end
    end,
    S0 = case (W > 0) of
        true ->
            _Th1 = St,
            _Th2 = xa_be_x64_emit([145, W, 0, 0], _Th1),
            xa_be_x64_emit([145, W, 11, 11], _Th2);
        false -> St
    end,
    Cc = case (Opstr =:= "v.min") of
        true -> "g";
        false -> "l"
    end,
    _Th1_1 = S0,
    _Th2_1 = xa_be_x64_emit([22, 0, 11], _Th1_1),
    xa_be_x64_emit([76, Cc, 0, 11], _Th2_1).

%% SSE opcode of one emulated f32 (`addss`, `mulss`, or packed `subps`/`minps`/`maxps`, exact on a `movss`-loaded lane
%% whose upper lanes are zero) or f64 (`addsd`/`subsd`/`mulsd`/`minsd`/`maxsd`) lane of `v.add`/`v.sub`/`v.mul`/
%% `v.min`/`v.max`, or nil.
xa_be_x64_simd_flt_lane_opc(Opstr, Ety) ->
    K = case (Opstr =:= "v.add") of
        true -> 0;
        false -> case (Opstr =:= "v.sub") of
            true -> 1;
            false -> case (Opstr =:= "v.mul") of
                true -> 2;
                false -> case (Opstr =:= "v.min") of
                    true -> 3;
                    false -> case (Opstr =:= "v.max") of
                        true -> 4;
                        false -> -1
                    end
                end
            end
        end
    end,
    case (K < 0) of
        true -> nil;
        false -> case (Ety =:= "f32") of
            true -> al_nth(K, [118, 198, 119, 200, 202]);
            false -> case (Ety =:= "f64") of
                true -> al_nth(K, [86, 87, 88, 184, 185]);
                false -> nil
            end
        end
    end.

%% One emulated f32/f64 lane `a op b` (opcode `opc`, operand order kept so NaN payloads and min/max selection match the
%% native packed op): loads lane a at [rbp + d-a] into `tx` and lane b at [rbp + d-b] into `t2`, stores the result to d-a.
xa_be_x64_simd_flt_lane_binop(Opc, Ety, DA, DB, Tx, T2, St) ->
    F32P = (Ety =:= "f32"),
    _Th1 = St,
    _Th2 = xa_be_x64_emit(
        [
            case al_truthy(F32P) of
                true -> 114;
                false -> 95
            end,
            Tx,
            5,
            DA
        ],
        _Th1
    ),
    _Th3 = xa_be_x64_emit(
        [
            case al_truthy(F32P) of
                true -> 114;
                false -> 95
            end,
            T2,
            5,
            DB
        ],
        _Th2
    ),
    _Th4 = xa_be_x64_emit([Opc, Tx, T2], _Th3),
    xa_be_x64_emit(
        [
            case al_truthy(F32P) of
                true -> 115;
                false -> 96
            end,
            5,
            DA,
            Tx
        ],
        _Th4
    ).

%% Zero-alloc pre-check: true iff `insts[i..n)` contains any `v.load` or `v.store` instruction.
% local
% -spec xa_be_x64_vsf_insts_vmem_p(list(), integer(), integer()) -> boolean().
xa_be_x64_vsf_insts_vmem_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Op0 = xa_air_inst_op(al_at(Insts, I)),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            case ((al_len(Op) >= 6) andalso
                (al_at(Op, 0) =:= 118) andalso
                ((Op =:= "v.load") orelse (Op =:= "v.store"))) of
                true -> true;
                false -> xa_be_x64_vsf_insts_vmem_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% Zero-alloc pre-check across `blocks[b..nb)`: skips use-count map and pick passes on non-SIMD functions.
% local
% -spec xa_be_x64_vsf_has_vmem_p(list(), integer(), integer()) -> boolean().
xa_be_x64_vsf_has_vmem_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(begin
            Is = xa_air_blk_insts(al_at(Blocks, B)),
            xa_be_x64_vsf_insts_vmem_p(Is, 0, al_len(Is))
        end) of
            true -> true;
            false -> xa_be_x64_vsf_has_vmem_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% Fold every `o = l.add x (i c)` (either operand order) or `o = l.sub x (i c)`, with o and x i64, into the v.load /
%% v.store ops that take o as their byte offset when those are all of o's uses and sit in o's block: each then reads
%% `[base + x + c]` (operands `base x (i c)`, a store's value before the tail; xa-be-x64-v-mem-addr) and o's add is
%% gone. x is a raw word, never a GC root, and its live range only grows over o's, which disappears, so register
%% pressure never rises. Runs right before MIR construction; the rebuilt value table keeps later def positions exact.
xa_be_x64_vsib_fold_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blocks),
    case ((Nb =:= 0) orelse (not al_truthy(xa_be_x64_vsf_has_vmem_p(Blocks, 0, Nb)))) of
        true -> Fn;
        false ->
            Nbs = xa_be_x64_vsf_blks(
                Blocks,
                0,
                Nb,
                xa_air_fn_valtbl(Fn),
                xa_be_x64_count_fn_uses(Blocks, Nb, nil, 0),
                nil,
                nil
            ),
            case (Nbs =:= nil orelse Nbs =:= []) of
                true -> Fn;
                false -> xa_air_opt_rebuild_fn_bi(Fn, Nbs, xa_air_fn_blkidx(Fn))
            end
    end.

%% Blocks `blocks[b..)` with their vector addresses folded onto `acc`; nil when no block changed.
xa_be_x64_vsf_blks(Blocks, B, Nb, Valtbl, Ucm, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            case al_truthy(Chg) of
                true -> xa_air_list_to_vec(lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Blk = xa_air_v_blk_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            N = xa_air_v_ninsts(Insts),
            Fm = xa_be_x64_vsf_pick(Insts, 0, N, Valtbl, Ucm, #{}, #{}),
            Ni = case (al_len(Fm) =:= 0) of
                true -> nil;
                false -> xa_air_list_to_vec(xa_be_x64_vsf_insts(Insts, 0, N, Fm, nil))
            end,
            xa_be_x64_vsf_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Valtbl,
                Ucm,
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

%% Fold candidate of `ins` as `(o x . c)`: `o = l.add x (i c)` (either order) or `o = l.sub x (i c)` (c negated)
%% with o and x i64 and c within i32; nil for anything else.
xa_be_x64_vsf_cand(Ins, Valtbl) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Dsts = xa_air_inst_dsts(Ins),
    A = xa_air_inst_args(Ins),
    case (not (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
        (is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts)) andalso
        (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") andalso
        (is_list(A) andalso A =/= []) andalso
        al_pairp(al_cdr(A)) andalso
        al_null(al_cdr(al_cdr(A))))) of
        true -> nil;
        false ->
            Swap = ((Op =:= "l.add") andalso (xa_air_v_op_tag(al_car(A)) =:= 'imm-i')),
            Xo = case al_truthy(Swap) of
                true -> al_nth(1, A);
                false -> al_car(A)
            end,
            Co = case al_truthy(Swap) of
                true -> al_car(A);
                false -> al_nth(1, A)
            end,
            C = case (xa_air_v_op_tag(Co) =:= 'imm-i') of
                true -> xa_air_v_op_arg1(Co);
                false -> nil
            end,
            D = case (not is_number(C)) of
                true -> nil;
                false -> case (Op =:= "l.sub") of
                    true -> (0 - C);
                    false -> C
                end
            end,
            case ((not (D =:= nil orelse D =:= [])) andalso
                (xa_air_v_op_tag(Xo) =:= var) andalso
                al_truthy(xa_be_x64_i32_fits(D)) andalso
                (al_str(xa_air_v_val_type(xa_air_v_op_arg1(Xo), Valtbl)) =:= "i64")) of
                true -> [xa_air_v_dst_name(al_car(Dsts)) | al_cons(xa_air_v_op_arg1(Xo), D)];
                false -> nil
            end
    end.

%% The offset variable of a v.load `((type T)) base off` or v.store `((type T)) base off val` with no folded
%% displacement yet, or nil.
xa_be_x64_vsf_off_var(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    A = xa_air_inst_args(Ins),
    Rem = case ((is_list(A) andalso A =/= []) andalso (xa_air_v_op_tag(al_car(A)) =:= 'imm-type')) of
        true -> al_cdr(A);
        false -> A
    end,
    K = case (Op =:= "v.load") of
        true -> 2;
        false -> case (Op =:= "v.store") of
            true -> 3;
            false -> 0
        end
    end,
    case ((K > 0) andalso (xa_list_len(Rem) =:= K) andalso (xa_air_v_op_tag(al_nth(1, Rem)) =:= var)) of
        true -> xa_air_v_op_arg1(al_nth(1, Rem));
        false -> nil
    end.

%% Scan insts[i..n) collecting fold candidates `cm` (o -> (x . c)) and their vector-offset use counts `km`, then keep
%% the candidates (map o -> (x . c)) whose every use (function-wide count `ucm`) is such an offset in this block.
xa_be_x64_vsf_pick(Insts, I, N, Valtbl, Ucm, Cm, Km) ->
    case (I >= N) of
        true -> xa_be_x64_vsf_keep(maps:keys(Cm), Cm, Km, Ucm, #{});
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Cd = xa_be_x64_vsf_cand(Ins, Valtbl),
            Ov = xa_be_x64_vsf_off_var(Ins),
            xa_be_x64_vsf_pick(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Ucm,
                case (Cd =:= nil orelse Cd =:= []) of
                    true -> Cm;
                    false -> al_put(Cm, al_car(Cd), al_cdr(Cd))
                end,
                case ((not (Ov =:= nil orelse Ov =:= [])) andalso maps:is_key(Ov, Cm)) of
                    true ->
                        al_put(Km, Ov, al_wrap((1 + case maps:is_key(Ov, Km) of
                    true -> maps:get(Ov, Km, nil);
                    false -> 0
                end)));
                    false -> Km
                end
            )
    end.

%% The candidates of `ks` whose vector-offset use count in `km` equals their whole use count in `ucm`.
xa_be_x64_vsf_keep(Ks, Cm, Km, Ucm, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case (maps:is_key(al_car(Ks), Km) andalso
            (maps:get(al_car(Ks), Km, nil) =:= xa_be_x64_use_cnt(Ucm, al_car(Ks)))) of
            true -> xa_be_x64_vsf_keep(al_cdr(Ks), Cm, Km, Ucm, al_put(Acc, al_car(Ks), maps:get(al_car(Ks), Cm, nil)));
            false -> xa_be_x64_vsf_keep(al_cdr(Ks), Cm, Km, Ucm, Acc)
        end
    end.

%% insts[i..n) as a list with the folded offsets `fm` applied: their defs dropped, each vector use rewritten to
%% `base x ... (i c)`.
xa_be_x64_vsf_insts(Insts, I, N, Fm, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Ov = xa_be_x64_vsf_off_var(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                maps:is_key(xa_air_v_dst_name(al_car(Ds)), Fm)) of
                true -> xa_be_x64_vsf_insts(Insts, al_wrap((I + 1)), N, Fm, Acc);
                false -> case ((not (Ov =:= nil orelse Ov =:= [])) andalso maps:is_key(Ov, Fm)) of
                    true -> Xc = maps:get(Ov, Fm, nil),
                    A = xa_air_inst_args(Ins),
                    TyP = (xa_air_v_op_tag(al_car(A)) =:= 'imm-type'),
                    Rem = case al_truthy(TyP) of
                        true -> al_cdr(A);
                        false -> A
                    end,
                    Nrem = [al_car(Rem) | al_cons([var, al_car(Xc)], (al_cdr(al_cdr(Rem)) ++ [['imm-i', al_cdr(Xc)]]))],
                    xa_be_x64_vsf_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Fm,
                        al_cons(xa_air_mk_inst(
                            Ds,
                            xa_air_inst_op(Ins),
                            case al_truthy(TyP) of
                                true -> al_cons(al_car(A), Nrem);
                                false -> Nrem
                            end,
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        ), Acc)
                    );
                    false -> xa_be_x64_vsf_insts(Insts, al_wrap((I + 1)), N, Fm, al_cons(Ins, Acc))
                end
            end
    end.

%% Maximum Tier-2 outgoing slot count across all instructions of block `insts` from `i` to `n`.
xa_be_x64_tier2_max_insts(Insts, I, N, Tgt, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            M = case ((Op =:= "call") orelse (Op =:= "call.u")) of
                true -> xa_air_int_tier2_count(xa_air_int_call_layout(Ins, Tgt));
                false -> 0
            end,
            xa_be_x64_tier2_max_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Tgt,
                case (M > Acc) of
                    true -> M;
                    false -> Acc
                end
            )
    end.

%% Maximum Tier-2 outgoing slot count across all blocks of `blks` from `b` to `nb`.
xa_be_x64_tier2_max_blks(Blks, B, Nb, Tgt, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Insts = xa_air_blk_insts(al_at(Blks, B)),
            Acc1 = xa_be_x64_tier2_max_insts(Insts, 0, al_len(Insts), Tgt, Acc),
            xa_be_x64_tier2_max_blks(Blks, al_wrap((B + 1)), Nb, Tgt, Acc1)
    end.

%% Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x` under `tgt`.
xa_be_x64_tier2_out_bytes_tgt(X, Tgt) ->
    case ((not ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= 'air-fn'))) orelse
        al_truthy(xa_air_int_win64_p(Tgt))) of
        true -> 0;
        false ->
            Blks = xa_air_fn_blocks(X),
            xa_air_int_tier2_bytes(xa_be_x64_tier2_max_blks(Blks, 0, al_len(Blks), Tgt, 0))
    end.

%% Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x`: the 16-byte
%% rounded maximum over its Tier-2 call sites, stored in the frame record (`fr-tier2-out-bytes`).
xa_be_x64_tier2_out_bytes(X) ->
    case ((is_list(X) andalso X =/= []) andalso
        (al_car(X) =:= 'air-fn') andalso
        al_truthy(xa_air_w13b_ends_with_p(xa_air_fn_name(X), "_rmv6"))) of
        true -> 0;
        false -> xa_be_x64_tier2_out_bytes_tgt(X, xa_air_ra_target_x64())
    end.

%% True when x86-64 MIR list `xs` loads any incoming Tier-2 parameter from `[rbp + disp]` (`disp >= 16`).
xa_be_x64_ir_has_tier2_in_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            case (((Op =:= 2) orelse (Op =:= 95)) andalso
                al_pairp(al_cdr(Ins)) andalso
                al_pairp(al_cdr(al_cdr(Ins))) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(Ins)))) andalso
                (al_nth(2, Ins) =:= 5) andalso
                (al_nth(3, Ins) >= 16)) of
                true -> true;
                false -> xa_be_x64_ir_has_tier2_in_p(al_cdr(Xs))
            end
    end.

%% True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters under `tgt` and must stay framed.
xa_be_x64_tier2_in_p_tgt(X, Tgt) ->
    case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= 'air-fn')) of
        true -> ((not al_truthy(xa_air_int_win64_p(Tgt))) andalso
            (xa_air_int_tier2_count(xa_air_int_fn_layout(X, Tgt)) > 0));
        false -> case (is_list(X) andalso X =/= []) of
            true -> xa_be_x64_ir_has_tier2_in_p(X);
            false -> nil
        end
    end.

%% True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters and so must stay framed.
xa_be_x64_tier2_in_p(X) ->
    case ((is_list(X) andalso X =/= []) andalso
        (al_car(X) =:= 'air-fn') andalso
        al_truthy(xa_air_w13b_ends_with_p(xa_air_fn_name(X), "_rmv6"))) of
        true -> nil;
        false -> xa_be_x64_tier2_in_p_tgt(X, xa_air_ra_target_x64())
    end.

%% Split entry parameters under a `raw-f64-v2` layout `lay` into `(reg-pairs extras has-extra-p t2-loads)`.
xa_be_x64_entry_split_v2(Params, Pos, Lay, LocMap, Vmap, LiveM, Target, RegPairs, Extras, T2Loads, HasEx) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> [lists:reverse(RegPairs), lists:reverse(Extras), HasEx, lists:reverse(T2Loads)];
        false ->
            P = al_car(Params),
            Pname = xa_air_v_param_name(P),
            Vid0 = xa_air_ra_vmap_get(Vmap, Pname),
            Vid = case (Vid0 =:= nil orelse Vid0 =:= []) of
                true -> -1;
                false -> Vid0
            end,
            LiveP = case (Vid >= 0) of true -> xa_be_x64_live_vid_p(LiveM, Vid); false -> nil end,
            Loc = case al_truthy(LiveP) of
                true -> maps:get(Vid, LocMap, nil);
                false -> nil
            end,
            Slot = xa_air_int_arg_slot(Lay, Pos),
            Kind = al_car(Slot),
            Targs = xa_air_ra_tgt_args(Target),
            case (Kind =:= gpr) of
                true -> xa_be_x64_entry_split_v2(
                    al_cdr(Params),
                    al_wrap((Pos + 1)),
                    Lay,
                    LocMap,
                    Vmap,
                    LiveM,
                    Target,
                    case (Loc =:= nil orelse Loc =:= []) of
                        true -> RegPairs;
                        false -> al_cons(al_cons(Loc, al_nth(al_nth(1, Slot), Targs)), RegPairs)
                    end,
                    Extras,
                    T2Loads,
                    HasEx
                );
                false -> case (Kind =:= fp) of
                    true -> xa_be_x64_entry_split_v2(
                        al_cdr(Params),
                        al_wrap((Pos + 1)),
                        Lay,
                        LocMap,
                        Vmap,
                        LiveM,
                        Target,
                        case (Loc =:= nil orelse Loc =:= []) of
                            true -> RegPairs;
                            false -> al_cons(al_cons(Loc, al_nth(1, Slot)), RegPairs)
                        end,
                        Extras,
                        T2Loads,
                        HasEx
                    );
                    false -> case (Kind =:= tier2) of
                        true -> xa_be_x64_entry_split_v2(
                            al_cdr(Params),
                            al_wrap((Pos + 1)),
                            Lay,
                            LocMap,
                            Vmap,
                            LiveM,
                            Target,
                            RegPairs,
                            Extras,
                            case (Loc =:= nil orelse Loc =:= []) of
                                true -> T2Loads;
                                false -> al_cons(al_cons(al_nth(1, Slot), Loc), T2Loads)
                            end,
                            HasEx
                        );
                        false -> case (Kind =:= extra) of
                            true -> xa_be_x64_entry_split_v2(
                                al_cdr(Params),
                                al_wrap((Pos + 1)),
                                Lay,
                                LocMap,
                                Vmap,
                                LiveM,
                                Target,
                                RegPairs,
                                case (Loc =:= nil orelse Loc =:= []) of
                                    true -> Extras;
                                    false -> al_cons([al_nth(1, Slot), al_nth(2, Slot), Loc], Extras)
                                end,
                                T2Loads,
                                true
                            );
                            false -> xa_be_x64_entry_split_v2(
                                al_cdr(Params),
                                al_wrap((Pos + 1)),
                                Lay,
                                LocMap,
                                Vmap,
                                LiveM,
                                Target,
                                RegPairs,
                                Extras,
                                T2Loads,
                                HasEx
                            )
                        end
                    end
                end
            end
    end.

%% Emit loads for incoming Tier-2 stack parameters from `[rbp + 16 + 8*j]` into their RA locations.
xa_be_x64_load_tier2_params(T2Loads, Fr, St) ->
    case (T2Loads =:= nil orelse T2Loads =:= []) of
        true -> St;
        false ->
            It = al_car(T2Loads),
            J = al_car(It),
            Xloc = xa_be_x64_resolve_loc(al_cdr(It), Fr),
            Disp = al_wrap((16 + al_wrap((8 * J)))),
            St1 = case (al_car(Xloc) =:= xmm) of
                true -> xa_be_x64_emit([95, al_cdr(Xloc), 5, Disp], St);
                false -> case (al_car(Xloc) =:= gpr) of
                    true -> xa_be_x64_emit([2, al_cdr(Xloc), 5, Disp], St);
                    false -> _Th1 = St,
                    _Th2 = xa_be_x64_emit([2, 11, 5, Disp], _Th1),
                    xa_be_x64_store_gpr(Xloc, 11, _Th2)
                end
            end,
            xa_be_x64_load_tier2_params(al_cdr(T2Loads), Fr, St1)
    end.

%% Emit entry parameter copies for a `raw-f64-v2` function (Tier-1 XMM8..14 + Tier-2 `[rbp + 16 + 8*j]`).
xa_be_x64_emit_entry_params_v2(AirFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, St) ->
    Params = xa_air_fn_params(AirFn),
    LiveM = xa_be_x64_fr_live_m(Fr),
    Lay = xa_air_int_fn_layout(AirFn, Target),
    Sp = xa_be_x64_entry_split_v2(Params, 0, Lay, LocMap, Vmap, LiveM, Target, nil, nil, nil, nil),
    CloPairs = xa_be_x64_clo_self_pairs(CloSelfVids, LocMap, LiveM, nil),
    RegPairs = xa_append_fast(al_nth(0, Sp), CloPairs),
    Extras = al_nth(1, Sp),
    HasExtraP = al_nth(2, Sp),
    T2Loads = al_nth(3, Sp),
    Movs = case (RegPairs =:= nil orelse RegPairs =:= []) of
        true -> nil;
        false -> xa_be_x64_resolve_parcopy_fr(RegPairs, Fr)
    end,
    case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
        true -> error(("Entry v2 parcopy error: " ++ al_nth(1, Movs)));
        false ->
            _Th1 = St,
            _Th2 = xa_be_x64_emit_parcopy_movs(Movs, Fr, _Th1),
            _Th3 = xa_be_x64_load_extra_params(HasExtraP, Extras, Fr, _Th2),
            xa_be_x64_load_tier2_params(T2Loads, Fr, _Th3)
    end.

%% Split call arguments `args` under layout `lay` into `(reg-pairs imm-regs extras n-extra-qwords t2-stores)`.
xa_be_x64_split_call_args_lay(Args, Pos, Lay, Vmap, LocMap, Target, RegPairs, ImmRegs, Extras, MaxE, T2Stores) ->
    case (Args =:= nil orelse Args =:= []) of
        true ->
            [
                lists:reverse(RegPairs),
                lists:reverse(ImmRegs),
                lists:reverse(Extras),
                MaxE,
                lists:reverse(T2Stores)
            ];
        false ->
            Op = al_car(Args),
            Tag = xa_air_v_op_tag(Op),
            Slot = xa_air_int_arg_slot(Lay, Pos),
            Kind = al_car(Slot),
            Targs = xa_air_ra_tgt_args(Target),
            case ((Kind =:= gpr) orelse (Kind =:= fp)) of
                true -> DstReg = case (Kind =:= gpr) of
                    true -> al_nth(al_nth(1, Slot), Targs);
                    false -> al_nth(1, Slot)
                end,
                case (Tag =:= var) of
                    true ->
                        Loc = maps:get(xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Op)), LocMap, nil),
                        xa_be_x64_split_call_args_lay(
                            al_cdr(Args),
                            al_wrap((Pos + 1)),
                            Lay,
                            Vmap,
                            LocMap,
                            Target,
                            al_cons(al_cons(DstReg, Loc), RegPairs),
                            ImmRegs,
                            Extras,
                            MaxE,
                            T2Stores
                        );
                    false ->
                        xa_be_x64_split_call_args_lay(
                            al_cdr(Args),
                            al_wrap((Pos + 1)),
                            Lay,
                            Vmap,
                            LocMap,
                            Target,
                            RegPairs,
                            al_cons(al_cons(DstReg, Op), ImmRegs),
                            Extras,
                            MaxE,
                            T2Stores
                        )
                end;
                false -> case (Kind =:= tier2) of
                    true -> xa_be_x64_split_call_args_lay(
                        al_cdr(Args),
                        al_wrap((Pos + 1)),
                        Lay,
                        Vmap,
                        LocMap,
                        Target,
                        RegPairs,
                        ImmRegs,
                        Extras,
                        MaxE,
                        al_cons(al_cons(al_nth(1, Slot), Op), T2Stores)
                    );
                    false -> case (Kind =:= extra) of
                        true -> Ei = al_nth(1, Slot),
                        Rk = al_nth(2, Slot),
                        Ne = al_wrap((Ei + case (Rk =:= simd) of
    true -> 2;
    false -> 1
end)),
                        xa_be_x64_split_call_args_lay(
                            al_cdr(Args),
                            al_wrap((Pos + 1)),
                            Lay,
                            Vmap,
                            LocMap,
                            Target,
                            RegPairs,
                            ImmRegs,
                            al_cons([Ei, Rk, Op], Extras),
                            case (Ne > MaxE) of
                                true -> Ne;
                                false -> MaxE
                            end,
                            T2Stores
                        );
                        false -> xa_be_x64_split_call_args_lay(
                            al_cdr(Args),
                            al_wrap((Pos + 1)),
                            Lay,
                            Vmap,
                            LocMap,
                            Target,
                            RegPairs,
                            ImmRegs,
                            Extras,
                            MaxE,
                            T2Stores
                        )
                    end
                end
            end
    end.

%% Store Tier-2 call arguments into `[rsp + 8*j]` using only scratch `r11` (before Tier-1/ABI register parcopy).
xa_be_x64_store_tier2_args(T2Stores, LocMap, Vmap, Fr, DataMap, St) ->
    case (T2Stores =:= nil orelse T2Stores =:= []) of
        true -> St;
        false ->
            It = al_car(T2Stores),
            J = al_car(It),
            Op = al_cdr(It),
            Disp = al_wrap((8 * J)),
            VarP = (xa_air_v_op_tag(Op) =:= var),
            Xloc = case al_truthy(VarP) of
                true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(Op), LocMap, Vmap, Fr);
                false -> nil
            end,
            St1 = case (al_truthy(VarP) andalso (al_car(Xloc) =:= xmm)) of
                true -> xa_be_x64_emit([96, 4, Disp, al_cdr(Xloc)], St);
                false -> case (al_truthy(VarP) andalso (al_car(Xloc) =:= mem)) of
                    true -> _Th1 = St,
                    _Th2 = xa_be_x64_emit([2, 11, 5, al_cdr(Xloc)], _Th1),
                    xa_be_x64_emit([3, 4, Disp, 11], _Th2);
                    false -> case (al_truthy(VarP) andalso (al_car(Xloc) =:= gpr)) of
                        true -> xa_be_x64_emit([3, 4, Disp, al_cdr(Xloc)], St);
                        false -> _Th1_1 = St,
                        _Th2_1 = xa_be_x64_load_op_gpr(Op, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                        xa_be_x64_emit([3, 4, Disp, 11], _Th2_1)
                    end
                end
            end,
            xa_be_x64_store_tier2_args(al_cdr(T2Stores), LocMap, Vmap, Fr, DataMap, St1)
    end.

%% Set up arguments for a direct call or tailcall carrying `(attr abi ...)`: extras -> Tier-2 `[rsp+8j]` -> parcopy.
xa_be_x64_emit_abi_args_setup(Ins, Args, ExtraPairs, Valtbl, LocMap, Vmap, Fr, DataMap, Td, IsTailP, St) ->
    Target = xa_air_ra_target_for_x64_td(Td),
    Lay = xa_air_int_call_layout(Ins, Target),
    case (Lay =:= nil orelse Lay =:= []) of
        true -> xa_be_x64_emit_fixed_args_setup(Args, ExtraPairs, Valtbl, LocMap, Vmap, Fr, DataMap, St);
        false ->
            _Chk = case (al_truthy(IsTailP) andalso (xa_air_int_tier2_count(Lay) > 0)) of
                true -> error("x64 Tier-2 tailcall is forbidden (must demote)");
                false -> nil
            end,
            Sp = xa_be_x64_split_call_args_lay(Args, 0, Lay, Vmap, LocMap, Target, nil, nil, nil, 0, nil),
            RegPairs = xa_append_fast(al_nth(0, Sp), ExtraPairs),
            ImmRegs = al_nth(1, Sp),
            Extras = al_nth(2, Sp),
            NQwords = al_nth(3, Sp),
            T2Stores = al_nth(4, Sp),
            St1 = begin
                _Th1 = St,
                _Th2 = xa_be_x64_store_extra_call_args(Extras, NQwords, LocMap, Vmap, Fr, DataMap, _Th1),
                xa_be_x64_store_tier2_args(T2Stores, LocMap, Vmap, Fr, DataMap, _Th2)
            end,
            Movs = case (RegPairs =:= nil orelse RegPairs =:= []) of
                true -> nil;
                false -> xa_be_x64_resolve_parcopy_fr(RegPairs, Fr)
            end,
            case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
                true -> error(("ABI call parcopy error: " ++ al_nth(1, Movs)));
                false ->
                    _Th1_1 = St1,
                    _Th2_1 = xa_be_x64_emit_parcopy_movs(Movs, Fr, _Th1_1),
                    xa_be_x64_load_imm_call_args(ImmRegs, LocMap, Vmap, Fr, DataMap, _Th2_1)
            end
    end.

%% Receive `raw-mv` call results directly from `xmm0..xmm7` and `rax/rdx/rcx/r8` via parallel copies (zero TC access,
%% zero `mv-roots`, zero `gs:[224]` clear).
xa_be_x64_emit_recv_raw_mv(Dsts, LocMap, Vmap, Fr, St) ->
    Sp = xa_be_x64_split_recv_dsts(Dsts, LocMap, Vmap, Fr, 0, nil, nil, nil, nil),
    GprRa = al_nth(0, Sp),
    GprLive = al_nth(2, Sp),
    FpPairs = al_nth(3, Sp),
    FpMovs = case (FpPairs =:= nil orelse FpPairs =:= []) of
        true -> nil;
        false -> xa_be_x64_resolve_parcopy_fr(FpPairs, Fr)
    end,
    St1 = case ((is_list(FpMovs) andalso FpMovs =/= []) andalso (al_car(FpMovs) =:= err)) of
        true -> error(("raw-mv recv FP parcopy error: " ++ al_nth(1, FpMovs)));
        false -> xa_be_x64_emit_parcopy_movs(FpMovs, Fr, St)
    end,
    Pairs = xa_be_x64_mv_build_parcopy_123(GprRa, GprLive, 0, nil),
    Movs = case (Pairs =:= nil orelse Pairs =:= []) of
        true -> nil;
        false -> xa_air_ra_resolve_parcopy(Pairs, "r11")
    end,
    case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
        true -> error(("raw-mv recv GPR parcopy error: " ++ al_nth(1, Movs)));
        false -> xa_be_x64_emit_parcopy_movs(Movs, Fr, St1)
    end.

%% Lower a direct `call` / `call.u` instruction carrying `(attr abi ...)` (`raw-f64-v2` and/or `raw-mv`).
xa_be_x64_lower_abi_call(Ins, Ctx, St, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl) ->
    Rdsts = xa_be_x64_mv_live_dsts(Dsts, al_at(Ctx, 8)),
    Cname = xa_air_v_callee_name(Args),
    Flbl = xa_be_x64_fn_lbl(Cname, al_at(Ctx, 0)),
    Td = case (al_len(Ctx) > 13) of
        true -> al_at(Ctx, 13);
        false -> nil
    end,
    RmvP = xa_air_int_call_raw_mv_p(Ins),
    ExactP = ((not al_truthy(RmvP)) andalso
        (xa_list_len(Rdsts) > 1) andalso
        (not al_null(xa_air_v_get_attr(xa_air_inst_attrs(Ins), "mv-exact")))),
    St0 = case ((xa_list_len(Rdsts) > 1) andalso (not al_truthy(RmvP)) andalso (not al_truthy(ExactP))) of
        true -> xa_be_x64_emit([150, 224, 0], St);
        false -> St
    end,
    St1 = begin
        _Th1 = St0,
        _Th2 = xa_be_x64_emit_abi_args_setup(
            Ins,
            al_cdr(Args),
            nil,
            Valtbl,
            LocMap,
            Vmap,
            Fr,
            DataMap,
            Td,
            nil,
            _Th1
        ),
        xa_be_x64_emit([9, Flbl], _Th2)
    end,
    case al_truthy(RmvP) of
        true -> xa_be_x64_emit_recv_raw_mv(Rdsts, LocMap, Vmap, Fr, St1);
        false -> case al_truthy(ExactP) of
            true -> xa_be_x64_emit_recv_exact(Rdsts, LocMap, Vmap, Fr, St1);
            false -> xa_be_x64_mv_post_clear(Dsts, Rdsts, xa_be_x64_emit_recv_results(Rdsts, LocMap, Vmap, Fr, St1))
        end
    end.

%% Win64-aware FP return register ceiling for `raw-mv`: 6 on Win64 (`xmm0..xmm5`), 8 on SysV/Android.
xa_be_x64_raw_mv_fp_limit(Win64P) ->
    case al_truthy(Win64P) of
        true -> 6;
        false -> 8
    end.

%% Root symbol of x86-64 MIR dumps: versioned `-v2` with mandatory `(ev 1 (air-fn ...) (tier2-v1 ...))` evidence.
xa_be_x64_mir_dump_root() ->
    "xa-air-mir-dump-v2".

%% Format a list of strings/symbols separated by spaces.
xa_be_x64_t2_join(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            xa_be_x64_t2_join(
                al_cdr(Xs),
                case (Acc =:= "") of
                    true -> al_car(Xs);
                    false -> (Acc ++ (" " ++ al_car(Xs)))
                end
            )
    end.

%% Format `(POS REP CLASS LOC)` entries of layout `lay` for parameter reps `preps`.
xa_be_x64_t2_fmt_layout(Preps, Lay, Pos, Acc) ->
    case (Preps =:= nil orelse Preps =:= []) of
        true -> xa_be_x64_t2_join(lists:reverse(Acc), "");
        false ->
            Slot = xa_air_int_arg_slot(Lay, Pos),
            Cls = al_str(al_car(Slot)),
            Loc = case (al_car(Slot) =:= extra) of
                true -> ("(" ++ (al_str(al_nth(1, Slot)) ++ (" " ++ (al_str(al_nth(2, Slot)) ++ ")"))));
                false -> case al_pairp(al_cdr(Slot)) of
                    true -> al_str(al_nth(1, Slot));
                    false -> "nil"
                end
            end,
            Item = ("(" ++ (al_str(Pos) ++ (" " ++ (al_str(al_car(Preps)) ++ (" " ++ (Cls ++ (" " ++ (Loc ++ ")")))))))),
            xa_be_x64_t2_fmt_layout(al_cdr(Preps), Lay, al_wrap((Pos + 1)), al_cons(Item, Acc))
    end.

%% Scan x86-64 MIR `ninsts` before the first call for `[rbp + 16 + 8*j]` Tier-2 entry loads: `(start end (j idx) ...)`.
xa_be_x64_t2_scan_entry(Xs, Idx, Start, End, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Start, End, lists:reverse(Acc)];
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            case ((Op =:= 9) orelse (Op =:= 59)) of
                true -> [Start, End, lists:reverse(Acc)];
                false -> case (((Op =:= 2) orelse (Op =:= 95)) andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(Ins)))) andalso
                    (al_nth(2, Ins) =:= 5) andalso
                    (al_nth(3, Ins) >= 16) andalso
                    (al_mod(al_wrap((al_nth(3, Ins) - 16)), 8) =:= 0)) of
                    true -> J = al_wrap(al_div(al_wrap((al_nth(3, Ins) - 16)), 8)),
                    xa_be_x64_t2_scan_entry(
                        al_cdr(Xs),
                        al_wrap((Idx + 1)),
                        case (Start < 0) of
                            true -> Idx;
                            false -> Start
                        end,
                        al_wrap((Idx + 1)),
                        al_cons([J, Idx, al_nth(1, Ins)], Acc)
                    );
                    false -> xa_be_x64_t2_scan_entry(al_cdr(Xs), al_wrap((Idx + 1)), Start, End, Acc)
                end
            end
    end.

%% Scan x86-64 MIR `ninsts` for Tier-2 call sites: `(call-idx callee (j store-idx) ...)`.
xa_be_x64_t2_scan_calls(Xs, Idx, CurStores, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            case (((Op =:= 3) orelse (Op =:= 96)) andalso
                al_pairp(al_cdr(al_cdr(Ins))) andalso
                (al_nth(1, Ins) =:= 4) andalso
                (al_nth(2, Ins) >= 0) andalso
                (al_mod(al_nth(2, Ins), 8) =:= 0)) of
                true -> J = al_wrap(al_div(al_nth(2, Ins), 8)),
                xa_be_x64_t2_scan_calls(al_cdr(Xs), al_wrap((Idx + 1)), al_cons(al_cons(J, Idx), CurStores), Acc);
                false -> case ((Op =:= 9) andalso al_pairp(al_cdr(Ins))) of
                    true -> xa_be_x64_t2_scan_calls(
                        al_cdr(Xs),
                        al_wrap((Idx + 1)),
                        nil,
                        case (CurStores =:= nil orelse CurStores =:= []) of
                            true -> Acc;
                            false -> al_cons([Idx, al_str(al_nth(1, Ins)), lists:reverse(CurStores)], Acc)
                        end
                    );
                    false -> case ((Op =:= 0) orelse
                        (Op =:= 5) orelse
                        (Op =:= 7) orelse
                        (Op =:= 21) orelse
                        (Op =:= 59) orelse
                        (Op =:= 60)) of
                        true -> xa_be_x64_t2_scan_calls(al_cdr(Xs), al_wrap((Idx + 1)), nil, Acc);
                        false -> xa_be_x64_t2_scan_calls(al_cdr(Xs), al_wrap((Idx + 1)), CurStores, Acc)
                    end
                end
            end
    end.

%% Build map `j -> param-name` for incoming Tier-2 slots of `afn` under layout `lay`.
xa_be_t2_in_vid_map(Params, Lay, Pos, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Slot = xa_air_int_arg_slot(Lay, Pos),
            xa_be_t2_in_vid_map(
                al_cdr(Params),
                Lay,
                al_wrap((Pos + 1)),
                case ((is_list(Slot) andalso Slot =/= []) andalso (al_car(Slot) =:= tier2)) of
                    true -> al_put(Acc, al_nth(1, Slot), al_str(xa_air_v_param_name(al_car(Params))));
                    false -> Acc
                end
            )
    end.

%% Printable AIR operand identifier (`var` name or `"_imm"` for immediates) for `tier2-v1` call slot bindings.
xa_be_t2_op_vid(Op) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> al_str(xa_air_v_op_arg1(Op));
        false -> "_imm"
    end.

%% Build map `j -> air-vid` for outgoing Tier-2 argument slots of call args `args` under layout `lay`.
xa_be_t2_call_vid_map(Args, Lay, Pos, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            Slot = xa_air_int_arg_slot(Lay, Pos),
            xa_be_t2_call_vid_map(
                al_cdr(Args),
                Lay,
                al_wrap((Pos + 1)),
                case ((is_list(Slot) andalso Slot =/= []) andalso (al_car(Slot) =:= tier2)) of
                    true -> al_put(Acc, al_nth(1, Slot), xa_be_t2_op_vid(al_car(Args)));
                    false -> Acc
                end
            )
    end.

%% Collect ordered list of Tier-2 call `j -> air-vid` maps across all blocks of `afn` under `tgt`.
xa_be_t2_collect_air_calls(Blks, B, Nb, Tgt, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Insts = xa_air_blk_insts(al_at(Blks, B)),
            Acc1 = xa_be_t2_collect_air_calls_i(Insts, 0, al_len(Insts), Tgt, Acc),
            xa_be_t2_collect_air_calls(Blks, al_wrap((B + 1)), Nb, Tgt, Acc1)
    end.

%% Helper for xa-be-t2-collect-air-calls over one block's instructions.
xa_be_t2_collect_air_calls_i(Insts, I, N, Tgt, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Lay = case ((Op =:= "call") orelse (Op =:= "call.u")) of
                true -> xa_air_int_call_layout(Ins, Tgt);
                false -> nil
            end,
            xa_be_t2_collect_air_calls_i(
                Insts,
                al_wrap((I + 1)),
                N,
                Tgt,
                case ((not (Lay =:= nil orelse Lay =:= [])) andalso (xa_air_int_tier2_count(Lay) > 0)) of
                    true -> al_cons(xa_be_t2_call_vid_map(al_cdr(xa_air_inst_args(Ins)), Lay, 0, #{}), Acc);
                    false -> Acc
                end
            )
    end.

%% Format `(entry-copy START END (J AIR-VID MACH-IDX LOC) ...)` rows from entry-scan output and `in-vmap`.
xa_be_x64_t2_fmt_entry_rows(Rows, InVmap, Acc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> xa_be_x64_t2_join(lists:reverse(Acc), "");
        false ->
            R = al_car(Rows),
            J = al_nth(0, R),
            Vid = case maps:is_key(J, InVmap) of
                true -> maps:get(J, InVmap, nil);
                false -> "_"
            end,
            xa_be_x64_t2_fmt_entry_rows(
                al_cdr(Rows),
                InVmap,
                al_cons(("(" ++ (al_str(J) ++ (" " ++ (xa_ir_sexp_esc(Vid) ++ (" " ++ (al_str(al_nth(1, R)) ++ (" " ++ (al_str(al_nth(2, R)) ++ ")")))))))), Acc)
            )
    end.

%% Format `(J AIR-VID MACH-IDX)` slot entries of one call using `cvmap`.
xa_be_x64_t2_fmt_call_slots(Ss, Cvmap, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> xa_be_x64_t2_join(lists:reverse(Acc), "");
        false ->
            S = al_car(Ss),
            J = al_car(S),
            Vid = case ((not (Cvmap =:= nil orelse Cvmap =:= [])) andalso maps:is_key(J, Cvmap)) of
                true -> maps:get(J, Cvmap, nil);
                false -> "_"
            end,
            xa_be_x64_t2_fmt_call_slots(
                al_cdr(Ss),
                Cvmap,
                al_cons(("(" ++ (al_str(J) ++ (" " ++ (xa_ir_sexp_esc(Vid) ++ (" " ++ (al_str(al_cdr(S)) ++ ")")))))), Acc)
            )
    end.

%% Format call list entries `(BL-INDEX CALLEE M-CALL (J AIR-VID MACH-IDX) ...)` for `tier2-v1`.
xa_be_x64_t2_fmt_calls(Cs, AirCs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> xa_be_x64_t2_join(lists:reverse(Acc), "");
        false ->
            C = al_car(Cs),
            Ss = al_nth(2, C),
            Cvmap = case (is_list(AirCs) andalso AirCs =/= []) of
                true -> al_car(AirCs);
                false -> nil
            end,
            Sstr = xa_be_x64_t2_fmt_call_slots(Ss, Cvmap, nil),
            Item = ("(" ++ (al_str(al_nth(0, C)) ++ (" \"" ++ (al_nth(1, C) ++ ("\" " ++ (al_str(xa_list_len(Ss)) ++ case (Sstr =:= "") of
    true -> ")";
    false -> (" " ++ (Sstr ++ ")"))
end)))))),
            xa_be_x64_t2_fmt_calls(
                al_cdr(Cs),
                case (is_list(AirCs) andalso AirCs =/= []) of
                    true -> al_cdr(AirCs);
                    false -> nil
                end,
                al_cons(Item, Acc)
            )
    end.

%% Build `(tier2-v1 ...)` text for AIR function `afn`, target `tgt`, out-bytes `ob`, entry-scan `ec` and call-scan `cs`.
xa_be_t2_fmt_section(Afn, Tgt, Ob, Ec, Cs) ->
    Preps = lists:reverse(xa_air_int_param_types(xa_air_fn_params(Afn), nil)),
    Rreps = xa_air_fn_rets(Afn),
    Conv = xa_air_int_fn_conv(xa_air_fn_attrs(Afn)),
    Lay = xa_air_int_fn_layout(Afn, Tgt),
    MIn = xa_air_int_tier2_count(Lay),
    InVmap = case (MIn > 0) of
        true -> xa_be_t2_in_vid_map(xa_air_fn_params(Afn), Lay, 0, #{});
        false -> #{}
    end,
    Blks = xa_air_fn_blocks(Afn),
    AirCs = case (Ob > 0) of
        true -> xa_be_t2_collect_air_calls(Blks, 0, al_len(Blks), Tgt, nil);
        false -> nil
    end,
    Pstr = xa_be_x64_t2_join(xa_be_t2_str_list(Preps, nil), ""),
    Rstr = xa_be_x64_t2_join(xa_be_t2_str_list(Rreps, nil), ""),
    Lstr = xa_be_x64_t2_fmt_layout(Preps, Lay, 0, nil),
    S0 = case (al_nth(0, Ec) < 0) of
        true -> 0;
        false -> al_nth(0, Ec)
    end,
    E0 = al_nth(1, Ec),
    Erows = xa_be_x64_t2_fmt_entry_rows(al_nth(2, Ec), InVmap, nil),
    Crows = xa_be_x64_t2_fmt_calls(Cs, AirCs, nil),
    ("(tier2-v1 (sig (params" ++ (case (Pstr =:= "") of
    true -> "";
    false -> (" " ++ Pstr)
end ++ (") (rets" ++ (case (Rstr =:= "") of
    true -> "";
    false -> (" " ++ Rstr)
end ++ (") " ++ (xa_std_format_sexp(Conv) ++ (") (layout" ++ (case (Lstr =:= "") of
    true -> "";
    false -> (" " ++ Lstr)
end ++ (") " ++ (al_str(MIn) ++ (" " ++ (al_str(Ob) ++ (" (entry-copy " ++ (al_str(S0) ++ (" " ++ (al_str(E0) ++ (case (Erows =:= "") of
    true -> "";
    false -> (" " ++ Erows)
end ++ (") (calls" ++ (case (Crows =:= "") of
    true -> "";
    false -> (" " ++ Crows)
end ++ "))"))))))))))))))))))).

%% Convert rep list `xs` into printable strings.
xa_be_t2_str_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_t2_str_list(al_cdr(Xs), al_cons(xa_air_fmt_type(al_car(Xs)), Acc))
    end.

%% Collect all RIP-relative rodata labels referenced by `movdqu xmm, [rip+lbl]` (op 180) in `ninsts`.
xa_be_x64_t2_collect_ro_lbls(Insts, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            xa_be_x64_t2_collect_ro_lbls(
                al_cdr(Insts),
                case ((is_list(Ins) andalso Ins =/= []) andalso
                    (al_car(Ins) =:= 180) andalso
                    al_pairp(al_cdr(Ins)) andalso
                    al_pairp(al_cdr(al_cdr(Ins))) andalso
                    is_list(al_nth(2, Ins))) of
                    true -> al_put(Acc, al_nth(2, Ins), true);
                    false -> Acc
                end
            )
    end.

%% Scan reversed `xcmdata` for immutable 16B rodata pool entries `(50) (0 lbl) (46 lo) (46 hi)` whose `lbl` is in `want`.
xa_be_x64_t2_rodata_scan(Xs, Want, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            D0 = al_car(Xs),
            R1 = al_cdr(Xs),
            case ((is_list(D0) andalso D0 =/= []) andalso
                (al_car(D0) =:= 46) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                al_pairp(al_car(R1)) andalso
                (al_car(al_car(R1)) =:= 46) andalso
                is_number(al_car(al_cdr(al_car(R1))))) of
                true ->
                    R2 = al_cdr(R1),
                    case ((is_list(R2) andalso R2 =/= []) andalso
                        al_pairp(al_car(R2)) andalso
                        (al_car(al_car(R2)) =:= 0) andalso
                        is_list(al_car(al_cdr(al_car(R2)))) andalso
                        maps:is_key(al_car(al_cdr(al_car(R2))), Want) andalso
                        (not maps:is_key(al_car(al_cdr(al_car(R2))), Seen)) andalso
                        al_pairp(al_cdr(R2)) andalso
                        (al_car(al_cdr(R2)) =:= [50])) of
                        true ->
                            Lbl = al_car(al_cdr(al_car(R2))),
                            Lo = al_car(al_cdr(al_car(R1))),
                            Row = (" (" ++ (xa_ir_sexp_esc(Lbl) ++ (" " ++ (al_str(Lo) ++ ")")))),
                            xa_be_x64_t2_rodata_scan(al_cdr(R2), Want, al_put(Seen, Lbl, true), (Row ++ Acc));
                        false -> xa_be_x64_t2_rodata_scan(R1, Want, Seen, Acc)
                    end;
                false -> xa_be_x64_t2_rodata_scan(R1, Want, Seen, Acc)
            end
    end.

%% Format optional ` (rodata (LBL BITS) ...)` evidence section for rodata constants referenced in `ninsts`.
xa_be_x64_t2_fmt_rodata(Ninsts, Xcmdata) ->
    case (Xcmdata =:= nil orelse Xcmdata =:= []) of
        true -> "";
        false ->
            Want = xa_be_x64_t2_collect_ro_lbls(Ninsts, #{}),
            case (al_len(Want) =:= 0) of
                true -> "";
                false ->
                    Rows = xa_be_x64_t2_rodata_scan(Xcmdata, Want, #{}, ""),
                    case (Rows =:= "") of
                        true -> "";
                        false -> (" (rodata" ++ (Rows ++ ")"))
                    end
            end
    end.

%% Text of the evidence element of one x86-64 `-v2` dump entry for AIR function `afn`, MIR `ninsts`, target `tgt`,
%% and optional `xcmdata` for exact rodata constant pool resolution.
xa_be_x64_tier2_dump_ev_tgt_data(Afn, Ninsts, Tgt, Xcmdata) ->
    Ob = xa_be_x64_tier2_out_bytes_tgt(Afn, Tgt),
    MIn = xa_air_int_tier2_count(xa_air_int_fn_layout(Afn, Tgt)),
    Ec = case (MIn > 0) of
        true -> xa_be_x64_t2_scan_entry(Ninsts, 0, -1, 0, nil);
        false -> [0, 0, nil]
    end,
    Cs = case (Ob > 0) of
        true -> xa_be_x64_t2_scan_calls(Ninsts, 0, nil, nil);
        false -> nil
    end,
    AfnSec = ("(air-fn " ++ (xa_ir_sexp_esc(xa_air_fn_name(Afn)) ++ ") ")),
    RoSec = case (Ob > 0) of
        true -> xa_be_x64_t2_fmt_rodata(Ninsts, Xcmdata);
        false -> ""
    end,
    (" (ev 1 " ++ (AfnSec ++ (xa_be_t2_fmt_section(Afn, Tgt, Ob, Ec, Cs) ++ (RoSec ++ ")")))).

%% Text of the evidence element of one x86-64 `-v2` dump entry for AIR function `afn`, MIR `ninsts` and target `tgt`.
xa_be_x64_tier2_dump_ev_tgt(Afn, Ninsts, Tgt) ->
    xa_be_x64_tier2_dump_ev_tgt_data(Afn, Ninsts, Tgt, nil).

%% Text of the evidence element of one x86-64 dump entry for AIR function `afn`, final MIR `ninsts` and `xcmdata`.
xa_be_x64_tier2_dump_ev_data(Afn, Ninsts, Xcmdata) ->
    xa_be_x64_tier2_dump_ev_tgt_data(Afn, Ninsts, xa_air_ra_target_x64(), Xcmdata).

%% Text of the evidence element of one x86-64 dump entry for AIR function `afn` and its final MIR `ninsts`.
xa_be_x64_tier2_dump_ev(Afn, Ninsts) ->
    xa_be_x64_tier2_dump_ev_tgt_data(Afn, Ninsts, xa_air_ra_target_x64(), nil).

%% Resolves the `i`-th destination `xloc` of a multi-dst `l.isa` instruction.
% local
xa_be_x64_isa_dst_xloc(Dsts, I, LocMap, Vmap, Fr) ->
    xa_be_x64_vreg_loc(xa_air_v_dst_name(al_nth(I, Dsts)), LocMap, Vmap, Fr).

%% Lowers x86-64 port I/O (`in8/16/32`, `out8/16/32`) and MSR (`rdmsr`, `wrmsr`) `l.isa` ops.
% local
xa_be_x64_lower_isa_io(Kind, Dsts, Args, LocMap, Vmap, Fr, DataMap, St) ->
    case ((Kind =:= "x64-in8") orelse (Kind =:= "x64-in16") orelse (Kind =:= "x64-in32")) of
        true -> D0 = xa_be_x64_isa_dst_xloc(Dsts, 0, LocMap, Vmap, Fr),
        Op = case (Kind =:= "x64-in8") of
            true -> 227;
            false -> case (Kind =:= "x64-in16") of
                true -> 228;
                false -> 229
            end
        end,
        S1 = xa_be_x64_load_op_gpr(al_nth(0, Args), 2, LocMap, Vmap, Fr, nil, DataMap, St),
        S2 = case (Op =:= 229) of
            true -> S1;
            false -> xa_be_x64_emit([163, 0, 0], S1)
        end,
        _Th1 = S2,
        _Th2 = xa_be_x64_emit([Op], _Th1),
        xa_be_x64_store_gpr(D0, 0, _Th2);
        false -> case ((Kind =:= "x64-out8") orelse (Kind =:= "x64-out16") orelse (Kind =:= "x64-out32")) of
            true -> Op_1 = case (Kind =:= "x64-out8") of
                true -> 230;
                false -> case (Kind =:= "x64-out16") of
                    true -> 231;
                    false -> 232
                end
            end,
            _Th1_1 = St,
            _Th2_1 = xa_be_x64_load_op_gpr(al_nth(1, Args), 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
            _Th3 = xa_be_x64_load_op_gpr(al_nth(0, Args), 2, LocMap, Vmap, Fr, nil, DataMap, _Th2_1),
            _Th4 = xa_be_x64_emit([1, 0, 11], _Th3),
            xa_be_x64_emit([Op_1], _Th4);
            false -> case (Kind =:= "x64-rdmsr") of
                true -> D0_1 = xa_be_x64_isa_dst_xloc(Dsts, 0, LocMap, Vmap, Fr),
                _Th1_2 = St,
                _Th2_2 = xa_be_x64_load_op_gpr(al_nth(0, Args), 1, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                _Th3_1 = xa_be_x64_emit([233], _Th2_2),
                _Th4_1 = xa_be_x64_emit([34, 2, 32], _Th3_1),
                _Th5 = xa_be_x64_emit([25, 0, 2], _Th4_1),
                xa_be_x64_store_gpr(D0_1, 0, _Th5);
                false -> _Th1_3 = St,
                _Th2_3 = xa_be_x64_load_op_gpr(al_nth(1, Args), 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                _Th3_2 = xa_be_x64_load_op_gpr(al_nth(0, Args), 1, LocMap, Vmap, Fr, nil, DataMap, _Th2_3),
                _Th4_2 = xa_be_x64_emit([1, 0, 11], _Th3_2),
                _Th5_1 = xa_be_x64_emit([1, 2, 11], _Th4_2),
                _Th6 = xa_be_x64_emit([35, 2, 32], _Th5_1),
                xa_be_x64_emit([234], _Th6)
            end
        end
    end.

%% Lowers privileged & ISA x86-64 `l.isa` instructions (`in/out`, `rdmsr/wrmsr`, `cpuid`, `rdtsc`, `rdrand/rdseed`, `hlt`);
%% fails closed on any non-x86-64 or unknown ISA kind.
xa_be_x64_lower_isa(Ins, Dsts, Args, LocMap, Vmap, Fr, DataMap, St) ->
    Ka = xa_air_v_get_attr(xa_air_inst_attrs(Ins), "isa"),
    Kind = case ((not (Ka =:= nil orelse Ka =:= [])) andalso is_list(al_cdr(Ka))) of
        true -> al_cdr(Ka);
        false -> ""
    end,
    case ((Kind =:= "x64-in8") orelse
        (Kind =:= "x64-in16") orelse
        (Kind =:= "x64-in32") orelse
        (Kind =:= "x64-out8") orelse
        (Kind =:= "x64-out16") orelse
        (Kind =:= "x64-out32") orelse
        (Kind =:= "x64-rdmsr") orelse
        (Kind =:= "x64-wrmsr")) of
        true -> xa_be_x64_lower_isa_io(Kind, Dsts, Args, LocMap, Vmap, Fr, DataMap, St);
        false -> case (Kind =:= "x64-rdtsc") of
            true -> D0 = xa_be_x64_isa_dst_xloc(Dsts, 0, LocMap, Vmap, Fr),
            _Th1 = St,
            _Th2 = xa_be_x64_emit([68], _Th1),
            _Th3 = xa_be_x64_emit([34, 2, 32], _Th2),
            _Th4 = xa_be_x64_emit([25, 0, 2], _Th3),
            xa_be_x64_store_gpr(D0, 0, _Th4);
            false -> case ((Kind =:= "x64-rdrand") orelse (Kind =:= "x64-rdseed")) of
                true -> D0_1 = xa_be_x64_isa_dst_xloc(Dsts, 0, LocMap, Vmap, Fr),
                D1 = xa_be_x64_isa_dst_xloc(Dsts, 1, LocMap, Vmap, Fr),
                Op = case (Kind =:= "x64-rdrand") of
                    true -> 235;
                    false -> 236
                end,
                _Th1_1 = St,
                _Th2_1 = xa_be_x64_emit([Op, 0], _Th1_1),
                _Th3_1 = xa_be_x64_emit([140, "b", 2], _Th2_1),
                _Th4_1 = xa_be_x64_emit([141, 2], _Th3_1),
                _Th5 = xa_be_x64_emit([1, 11, 2], _Th4_1),
                _Th6 = xa_be_x64_emit([61, 11], _Th5),
                _Th7 = xa_be_x64_emit([26, 0, 11], _Th6),
                _Th8 = xa_be_x64_emit([1, 11, 2], _Th7),
                _Th9 = xa_be_x64_store_gpr(D0_1, 0, _Th8),
                xa_be_x64_store_gpr(D1, 11, _Th9);
                false -> case (Kind =:= "x64-cpuid") of
                    true -> D0_2 = xa_be_x64_isa_dst_xloc(Dsts, 0, LocMap, Vmap, Fr),
                    D1_1 = xa_be_x64_isa_dst_xloc(Dsts, 1, LocMap, Vmap, Fr),
                    D2 = xa_be_x64_isa_dst_xloc(Dsts, 2, LocMap, Vmap, Fr),
                    D3 = xa_be_x64_isa_dst_xloc(Dsts, 3, LocMap, Vmap, Fr),
                    T0 = xa_be_x64_fr_tmp0(Fr),
                    T1 = xa_be_x64_fr_tmp1(Fr),
                    T2 = xa_be_x64_fr_tmp2(Fr),
                    _Th1_2 = St,
                    _Th2_2 = xa_be_x64_load_op_gpr(al_nth(1, Args), 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                    _Th3_2 = xa_be_x64_load_op_gpr(al_nth(0, Args), 0, LocMap, Vmap, Fr, nil, DataMap, _Th2_2),
                    _Th4_2 = xa_be_x64_emit([1, 1, 11], _Th3_2),
                    _Th5_1 = xa_be_x64_emit([3, 5, T0, 3], _Th4_2),
                    _Th6_1 = xa_be_x64_emit([103], _Th5_1),
                    _Th7_1 = xa_be_x64_emit([1, 11, 3], _Th6_1),
                    _Th8_1 = xa_be_x64_emit([2, 3, 5, T0], _Th7_1),
                    _Th9_1 = xa_be_x64_emit([3, 5, T2, 11], _Th8_1),
                    _Th10 = xa_be_x64_emit([3, 5, T0, 1], _Th9_1),
                    _Th11 = xa_be_x64_emit([3, 5, T1, 2], _Th10),
                    _Th12 = xa_be_x64_store_gpr(D0_2, 0, _Th11),
                    _Th13 = xa_be_x64_emit([2, 11, 5, T2], _Th12),
                    _Th14 = xa_be_x64_store_gpr(D1_1, 11, _Th13),
                    _Th15 = xa_be_x64_emit([2, 11, 5, T0], _Th14),
                    _Th16 = xa_be_x64_store_gpr(D2, 11, _Th15),
                    _Th17 = xa_be_x64_emit([2, 11, 5, T1], _Th16),
                    xa_be_x64_store_gpr(D3, 11, _Th17);
                    false -> case (Kind =:= "x64-hlt") of
                        true -> xa_be_x64_emit([237], St);
                        false -> error(("xa_be_x64: unsupported or wrong-arch l.isa kind: " ++ Kind))
                    end
                end
            end
        end
    end.

%% Concatenate a list of raw byte integers into a binary string for `(ascii ...)`.
% local
xa_md_bytes_loop(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xa_md_bytes_loop(al_cdr(Bs), al_cons(bytes_byte(al_car(Bs)), Acc))
    end.

%% Emit raw x86-64 instruction bytes onto an xa-asm accumulator.
% local
xa_md_emit_bytes(Acc, Bs) ->
    xa_asm(Acc, ascii(xa_md_bytes_loop(Bs, nil))).

%% Store a list of 32-bit little-endian words to `[rsp + off]` using scratch GPR `tmp`.
% local
xa_md_store_u32s(Acc, Tmp, Off, Ws) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Acc;
        false ->
            xa_md_store_u32s(
                xa_asm(Acc, mov_ri(Tmp, al_car(Ws)), mov_mr32(4, Off, Tmp)),
                Tmp,
                (Off + 4),
                al_cdr(Ws)
            )
    end.

%% Materialize a 128-bit constant via instructions into `[rsp + off]` and load into `xmm` (clobbers `tmp`).
% local
xa_md_load_xmm128(Acc, Xmm, Tmp, Off, Ws) ->
    xa_asm(xa_md_store_u32s(Acc, Tmp, Off, Ws), movdqu_xm(Xmm, 4, Off)).

%% Materialize a 256-bit constant via instructions into `[rsp + off]` and load into `ymm` (clobbers `tmp`).
% local
xa_md_load_ymm256(Acc, Ymm, Tmp, Off, Ws) ->
    xa_asm(xa_md_store_u32s(Acc, Tmp, Off, Ws), vmovdqu_ym(Ymm, 4, Off)).

%% Compute optional REX prefix (0 when unnecessary) for two register indices (reg, rm).
% local
xa_md_rex(Reg, Rm) ->
    R = case (Reg >= 8) of
        true -> 4;
        false -> 0
    end,
    B = case (Rm >= 8) of
        true -> 1;
        false -> 0
    end,
    case ((R == 0) andalso (B == 0)) of
        true -> 0;
        false -> ((64 + R) + B)
    end.

%% Compute register-to-register ModRM byte (`11 reg[2:0] rm[2:0]`).
% local
xa_md_modrm(Reg, Rm) ->
    ((192 + (al_mod(Reg, 8) * 8)) + al_mod(Rm, 8)).

%% Emit `66 [REX] 0F opc2 ModRM` (pand=0xDB, pmaddwd=0xF5, psadbw=0xF6).
% local
xa_md_sse2(Acc, Opc2, Dst, Src) ->
    Rex = xa_md_rex(Dst, Src),
    M = xa_md_modrm(Dst, Src),
    xa_md_emit_bytes(
        Acc,
        case (Rex == 0) of
            true -> [102, 15, Opc2, M];
            false -> [102, Rex, 15, Opc2, M]
        end
    ).

%% Emit `66 [REX] 0F 38 opc3 ModRM` (pmaddubsw=0x04).
% local
xa_md_sse38(Acc, Opc3, Dst, Src) ->
    Rex = xa_md_rex(Dst, Src),
    M = xa_md_modrm(Dst, Src),
    xa_md_emit_bytes(
        Acc,
        case (Rex == 0) of
            true -> [102, 15, 56, Opc3, M];
            false -> [102, Rex, 15, 56, Opc3, M]
        end
    ).

%% Emit `pclmulqdq dst, src, imm8` (`66 [REX] 0F 3A 44 ModRM imm8`).
% local
xa_md_pclmul(Acc, Dst, Src, Imm) ->
    Rex = xa_md_rex(Dst, Src),
    M = xa_md_modrm(Dst, Src),
    xa_md_emit_bytes(
        Acc,
        case (Rex == 0) of
            true -> [102, 15, 58, 68, M, Imm];
            false -> [102, Rex, 15, 58, 68, M, Imm]
        end
    ).

%% Emit `66 [REX.B] 0F opc /ext dst, imm8` (pslld=0x72/6, psrldq=0x73/3).
% local
xa_md_sse_shift(Acc, Opc, Ext, Dst, Imm) ->
    Rex = xa_md_rex(0, Dst),
    M = xa_md_modrm(Ext, Dst),
    xa_md_emit_bytes(
        Acc,
        case (Rex == 0) of
            true -> [102, 15, Opc, M, Imm];
            false -> [102, Rex, 15, Opc, M, Imm]
        end
    ).

%% Emit a 3-byte VEX instruction (pp=66) with explicit W, L, map (1=0F, 2=0F38, 3=0F3A), vvvv, opcode, reg, rm,
%% and optional trailing imm8 (`imm < 0` omits imm8).
% local
xa_md_vex(Acc, Mmmmm, W, L, Vvvv, Opc, Reg, Rm, Imm) ->
    RInv = case (Reg >= 8) of
        true -> 0;
        false -> 128
    end,
    BInv = case (Rm >= 8) of
        true -> 0;
        false -> 32
    end,
    B1 = (((RInv + 64) + BInv) + Mmmmm),
    B2 = ((((W * 128) + ((15 - Vvvv) * 8)) + (L * 4)) + 1),
    M = xa_md_modrm(Reg, Rm),
    xa_md_emit_bytes(
        Acc,
        case (Imm < 0) of
            true -> [196, B1, B2, Opc, M];
            false -> [196, B1, B2, Opc, M, Imm]
        end
    ).

%% Emit `rt_media_hw_probe(rdi=envp) -> rax`: bit 0 = 1 (probed), bit 1 = PCLMULQDQ, bit 2 = AVX2, bit 3 = SSSE3,
%% bit 4 = VPCLMULQDQ (+ AVX2 + OSXSAVE YMM + PCLMULQDQ). `ALIEN_NO_HW_MEDIA=1` forces 1 (portable fallback only);
%% `=2` clears AVX2 + VPCLMULQDQ (bits 2, 4) for SSE-only paths; `=3` clears VPCLMULQDQ (bit 4) only.
% local
xa_rt_media_probe_x64_ir() ->
    lists:reverse(xa_asm(
    nil,
    label("rt_media_hw_probe"),
    mov_ri(6, -1),
    cmp_ri(7, 0),
    jcc("e", 5),
    sub_ri(4, 24),
    mov_ri(0, 1162431553),
    mov_mr32(4, 0, 0),
    mov_ri(0, 1330536270),
    mov_mr32(4, 4, 0),
    mov_ri(0, 1599555679),
    mov_mr32(4, 8, 0),
    mov_ri(0, 1229210957),
    mov_mr32(4, 12, 0),
    mov_ri(0, 65),
    mov_mr8(4, 16, 0),
    mov_ri(0, 61),
    mov_mr8(4, 17, 0),
    mov_rr(8, 7),
    label(1),
    mov_rm(9, 8, 0),
    cmp_ri(9, 0),
    jcc("e", 4),
    add_ri(8, 8),
    mov_rr(10, 4),
    mov_ri(11, 18),
    label(2),
    cmp_ri(11, 0),
    jcc("e", 3),
    movzx_rm8(0, 9, 0),
    movzx_rm8(2, 10, 0),
    cmp_rr(0, 2),
    jcc("ne", 1),
    add_ri(9, 1),
    add_ri(10, 1),
    sub_ri(11, 1),
    jmp(2),
    label(3),
    movzx_rm8(0, 9, 0),
    cmp_ri(0, 0),
    jcc("e", 1),
    movzx_rm8(2, 9, 1),
    cmp_ri(2, 0),
    jcc("ne", 1),
    cmp_ri(0, 49),
    jcc("e", 9),
    cmp_ri(0, 50),
    jcc("e", 10),
    cmp_ri(0, 51),
    jcc("ne", 1),
    mov_ri(6, -17),
    jmp(4),
    label(10),
    mov_ri(6, -21),
    jmp(4),
    label(9),
    add_ri(4, 24),
    mov_ri(0, 1),
    ret(),
    label(4),
    add_ri(4, 24),
    label(5),
    push(3),
    mov_ri(8, 1),
    xor_rr(0, 0),
    cpuid(),
    mov_rr(11, 0),
    cmp_ri(11, 1),
    jcc("b", 8),
    mov_ri(0, 1),
    xor_rr(1, 1),
    cpuid(),
    mov_rr(9, 1),
    test_ri(9, 2),
    jcc("e", 6),
    or_ri(8, 2),
    label(6),
    test_ri(9, 512),
    jcc("e", 7),
    or_ri(8, 8),
    label(7),
    cmp_ri(11, 7),
    jcc("b", 8),
    mov_rr(10, 9),
    and_ri(10, 402653184),
    cmp_ri(10, 402653184),
    jcc("ne", 8),
    xor_rr(1, 1),
    xgetbv(),
    and_ri(0, 6),
    cmp_ri(0, 6),
    jcc("ne", 8),
    mov_ri(0, 7),
    xor_rr(1, 1),
    cpuid(),
    test_ri(3, 32),
    jcc("e", 8),
    or_ri(8, 4),
    test_ri(1, 1024),
    jcc("e", 8),
    test_ri(8, 2),
    jcc("e", 8),
    or_ri(8, 16),
    label(8),
    and_rr(8, 6),
    pop(3),
    mov_rr(0, 8),
    ret()
)).

%% Horizontally reduce 8x u32 lanes of `ymm` (0 or 1) into zero-extended 32-bit GPR `dst` (8 or 9) via VEX ops.
% local
xa_md_adler_avx_hsum(Acc, Ymm, Dst) ->
    A0 = xa_md_vex(Acc, 3, 0, 1, 0, 57, Ymm, 7, 1),
    A1 = xa_md_vex(A0, 1, 0, 0, Ymm, 254, Ymm, 7, -1),
    A2 = xa_md_vex(A1, 1, 0, 0, 0, 112, 7, Ymm, 238),
    A3 = xa_md_vex(A2, 1, 0, 0, Ymm, 254, Ymm, 7, -1),
    A4 = xa_md_vex(A3, 1, 0, 0, 0, 112, 7, Ymm, 85),
    A5 = xa_md_vex(A4, 1, 0, 0, Ymm, 254, Ymm, 7, -1),
    xa_md_vex(A5, 1, 0, 0, 0, 126, Ymm, Dst, -1).

%% Emit the AVX2 32-byte/iter body of `rt_adler32_hw` (r8=a, r9=b, rsi=ptr, rdx=len32 > 0); jumps to label 9 on exit.
% local
xa_md_adler_avx_onto(Acc) ->
    A0 = xa_md_load_ymm256(
        Acc,
        4,
        0,
        0,
        [488513312, 421141276, 353769240, 286397204, 219025168, 151653132, 84281096, 16909060]
    ),
    A1 = xa_md_load_ymm256(A0, 5, 0, 0, [65537, 65537, 65537, 65537, 65537, 65537, 65537, 65537]),
    A2 = xa_asm(
        A1,
        vpxor_yyy(6, 6, 6),
        label(1),
        mov_rr(10, 2),
        shr_ri(10, 5),
        mov_ri(11, 128),
        cmp_rr(10, 11),
        cmovcc("a", 10, 11),
        mov_rr(11, 10),
        shl_ri(11, 5),
        sub_rr(2, 11)
    ),
    A3 = xa_asm(
        xa_md_vex(xa_md_vex(A2, 1, 1, 0, 0, 110, 0, 8, -1), 1, 1, 0, 0, 110, 1, 9, -1),
        vpxor_yyy(2, 2, 2),
        label(2),
        vmovdqu_ym(3, 6, 0),
        vpaddd_yyy(2, 2, 0)
    ),
    A4 = xa_md_vex(A3, 1, 0, 1, 3, 246, 7, 6, -1),
    A5 = xa_md_vex(
        xa_md_vex(xa_asm(A4, vpaddd_yyy(0, 0, 7)), 2, 0, 1, 3, 4, 3, 4, -1),
        1,
        0,
        1,
        3,
        245,
        3,
        5,
        -1
    ),
    A6 = xa_asm(A5, vpaddd_yyy(1, 1, 3), add_ri(6, 32), sub_ri(10, 1), jcc("ne", 2)),
    A7 = xa_asm(xa_md_vex(A6, 1, 0, 1, 2, 114, 6, 2, 5), vpaddd_yyy(1, 1, 2)),
    A8 = xa_md_adler_avx_hsum(xa_md_adler_avx_hsum(A7, 0, 8), 1, 9),
    xa_asm(
        A8,
        mov_rr(1, 2),
        mov_ri(11, 65521),
        mov_rr(0, 8),
        xor_rr(2, 2),
        div_r(11),
        mov_rr(8, 2),
        mov_rr(0, 9),
        xor_rr(2, 2),
        div_r(11),
        mov_rr(9, 2),
        mov_rr(2, 1),
        cmp_ri(2, 0),
        jcc("ne", 1),
        vzeroupper(),
        jmp(9)
    ).

%% Emit the SSSE3 16-byte/iter body of `rt_adler32_hw` (label 5 entry, r8=a, r9=b, rsi=ptr, rdx=len16 > 0).
% local
xa_md_adler_ssse3_onto(Acc) ->
    A0 = xa_md_load_xmm128(xa_asm(Acc, label(5)), 4, 0, 0, [219025168, 151653132, 84281096, 16909060]),
    A1 = xa_md_load_xmm128(A0, 5, 0, 0, [65537, 65537, 65537, 65537]),
    A2 = xa_asm(
        A1,
        pxor_xx(6, 6),
        label(6),
        mov_rr(10, 2),
        shr_ri(10, 4),
        mov_ri(11, 128),
        cmp_rr(10, 11),
        cmovcc("a", 10, 11),
        mov_rr(11, 10),
        shl_ri(11, 4),
        sub_rr(2, 11),
        movq_xr(0, 8),
        movq_xr(1, 9),
        pxor_xx(2, 2),
        label(7),
        movdqu_xm(3, 6, 0),
        paddd_xx(2, 0),
        movdqa_xx(7, 3)
    ),
    A3 = xa_md_sse2(xa_md_sse38(xa_asm(xa_md_sse2(A2, 246, 7, 6), paddd_xx(0, 7)), 4, 3, 4), 245, 3, 5),
    A4 = xa_asm(
        xa_md_sse_shift(
            xa_asm(A3, paddd_xx(1, 3), add_ri(6, 16), sub_ri(10, 1), jcc("ne", 7)),
            114,
            6,
            2,
            4
        ),
        paddd_xx(1, 2),
        pshufd_xxi(7, 0, 238),
        paddd_xx(0, 7),
        pshufd_xxi(7, 0, 85),
        paddd_xx(0, 7)
    ),
    A5 = xa_md_emit_bytes(A4, [102, 65, 15, 126, 192]),
    A6 = xa_asm(A5, pshufd_xxi(7, 1, 238), paddd_xx(1, 7), pshufd_xxi(7, 1, 85), paddd_xx(1, 7)),
    A7 = xa_md_emit_bytes(A6, [102, 65, 15, 126, 201]),
    xa_asm(
        A7,
        mov_rr(1, 2),
        mov_ri(11, 65521),
        mov_rr(0, 8),
        xor_rr(2, 2),
        div_r(11),
        mov_rr(8, 2),
        mov_rr(0, 9),
        xor_rr(2, 2),
        div_r(11),
        mov_rr(9, 2),
        mov_rr(2, 1),
        cmp_ri(2, 0),
        jcc("ne", 6)
    ).

%% Emit `rt_adler32_hw(rdi=state_u32, rsi=ptr, rdx=len, rcx=mode) -> rax=state_u32`.
%% mode == 2 runs AVX2 32B/iter (len % 32 == 0, len >= 32); mode == 1 runs SSSE3 16B/iter (len % 16 == 0, len >= 16).
% local
xa_rt_adler32_x64_ir() ->
    A0 = xa_asm(
        nil,
        label("rt_adler32_hw"),
        sub_ri(4, 40),
        mov_rr(8, 7),
        and_ri(8, 65535),
        mov_rr(9, 7),
        shr_ri(9, 16),
        and_ri(9, 65535),
        cmp_ri(1, 2),
        jcc("ne", 5)
    ),
    A1 = xa_md_adler_ssse3_onto(xa_md_adler_avx_onto(A0)),
    lists:reverse(xa_asm(A1, label(9), shl_ri(9, 16), or_rr(9, 8), mov_rr(0, 9), add_ri(4, 40), ret())).

%% Dispatch hand-assembled x86-64 SysV `x64-hw-leaf` runtime leaves by routine name.
xa_x64_media_leaf_ir(Fname) ->
    R4 = xa_x64_r4_media_leaf_ir(Fname),
    case (not (R4 =:= nil orelse R4 =:= [])) of
        true -> R4;
        false -> case (Fname =:= "rt_media_hw_probe") of
            true -> xa_rt_media_probe_x64_ir();
            false -> case (Fname =:= "rt_crc32_ieee_hw") of
                true -> xa_x64_crc32_ieee_ir();
                false -> case (Fname =:= "rt_adler32_hw") of
                    true -> xa_rt_adler32_x64_ir();
                    false -> error(("xa-x64-media-leaf-ir: unknown x64-hw-leaf " ++ Fname))
                end
            end
        end
    end.

%% Shift every numeric local label (0=label, 5=jcc, 7=jmp) in a media leaf IR by `base` so labels stay unique across chunks.
% local
xa_md_rebase_lbls(Ir, Base, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Ir),
            Op = al_car(Ins),
            Ni = case (((Op =:= 0) orelse (Op =:= 7)) andalso is_number(al_nth(1, Ins))) of
                true -> [Op, al_wrap((Base + al_nth(1, Ins)))];
                false -> case ((Op =:= 5) andalso is_number(al_nth(2, Ins))) of
                    true -> [Op, al_nth(1, Ins), al_wrap((Base + al_nth(2, Ins)))];
                    false -> Ins
                end
            end,
            xa_md_rebase_lbls(al_cdr(Ir), Base, al_cons(Ni, Acc))
    end.

%% Compile one `x64-hw-leaf` media routine, reserving 2048 unique numeric labels in `cmod` so XAO and .o bundles never collide.
xa_x64_compile_media_leaf(Fname, Cmod) ->
    Bl = xa_be_x64_reserve_blk_lbls(2048, Cmod),
    Base = al_car(Bl),
    Cmod2 = al_cdr(Bl),
    Cmod3 = case (Fname =:= "rt_r5_vp8_lpf_hw") of
        true -> xa_r5x_vp8_p4_shuf_data(Cmod2);
        false -> Cmod2
    end,
    Ir = xa_md_rebase_lbls(xa_x64_media_leaf_ir(Fname), Base, nil),
    xa_air_ok([Ir, Cmod3, [0, 0, 0, fast, [nil, 0, true, 0]]]).

%% Emit one 4-round Intel SHA-NI SHA-1 group g (0..19) with interleaved message-schedule expansion onto reversed acc.
% local
xa_be_x64_sha1_group(G, Acc) ->
    M0 = (3 + (G band 3)),
    M1 = (3 + ((G + 1) band 3)),
    M2 = (3 + ((G + 2) band 3)),
    M3 = (3 + ((G + 3) band 3)),
    ECur = case ((G band 1) == 0) of
        true -> 1;
        false -> 2
    end,
    ENxt = case ((G band 1) == 0) of
        true -> 2;
        false -> 1
    end,
    Imm = al_div(G, 5),
    A1 = case (G < 4) of
        true -> [[156, M0, 9] | al_cons([81, M0, 6, (G * 16)], Acc)];
        false -> Acc
    end,
    A2 = case (G == 0) of
        true -> al_cons([154, 1, 3], A1);
        false -> al_cons([240, ECur, M0], A1)
    end,
    A3 = al_cons([152, ENxt, 0], A2),
    A4 = case ((G >= 3) andalso (G =< 18)) of
        true -> al_cons([242, M1, M0], A3);
        false -> A3
    end,
    A5 = al_cons([239, 0, ECur, Imm], A4),
    A6 = case ((G >= 1) andalso (G =< 16)) of
        true -> al_cons([241, M3, M0], A5);
        false -> A5
    end,
    case ((G >= 2) andalso (G =< 17)) of
        true -> al_cons([168, M2, M0], A6);
        false -> A6
    end.

%% Tail-recursively emit all 20 4-round SHA-NI SHA-1 groups (rounds 0..79).
% local
xa_be_x64_sha1_groups(G, Acc) ->
    case (G >= 20) of
        true -> Acc;
        false -> xa_be_x64_sha1_groups((G + 1), xa_be_x64_sha1_group(G, Acc))
    end.

%% Emit the frameless x86-64 SHA-NI multi-block SHA-1 leaf `rt_sha1_blocks_shani(rdi=st_u32x5, rsi=msg, rdx=nblks)`;
%% preserves all callee-saved registers and zeroes rax and xmm0..xmm9 before returning.
xa_be_x64_sha1_hw_ir(Lbl, LLp, LRet) ->
    _Th1 = [
        [152, 8, 1],
        [152, 7, 0],
        [0, LLp],
        [155, 9, 9, 27],
        [180, 9, "m4b_shani_shuf"],
        [155, 1, 1, 21],
        [79, 1, 0],
        [135, 0, 7, 16],
        [155, 0, 0, 27],
        [81, 0, 7, 0],
        [5, "le", LRet],
        [10, 2, 0],
        [0, Lbl]
    ],
    _Th2 = xa_be_x64_sha1_groups(0, _Th1),
    _Th3 = xa_rev_prepend(
        [
            [240, 1, 8],
            [154, 0, 7],
            [11, 6, 64],
            [12, 2, 1],
            [5, "ne", LLp],
            [155, 0, 0, 27],
            [151, 7, 0, 0],
            [155, 1, 1, 27],
            [80, 0, 1],
            [136, 7, 16, 0],
            [163, 0, 0],
            [168, 0, 0],
            [168, 1, 1],
            [168, 2, 2],
            [168, 3, 3],
            [168, 4, 4],
            [168, 5, 5],
            [168, 6, 6],
            [168, 7, 7],
            [168, 8, 8],
            [168, 9, 9],
            [0, LRet],
            [21]
        ],
        _Th2
    ),
    lists:reverse(_Th3).

%% Materialize the exact fallback as a normal ABI call, not an instruction-selection side effect.
% local
xa_be_x64_fpx_cold(Ins, Ds, Ptr, Raw, Ret) ->
    Op = xa_air_inst_op(Ins),
    Ty = xa_air_v_dst_type(al_car(Ds)),
    Packed = xa_air_v_vec_type_p(Ty),
    Nm = xa_air_fpx_soft_helper(
        Op,
        case al_truthy(Packed) of
            true -> al_str(al_nth(1, Ty));
            false -> al_str(Ty)
        end,
        case al_truthy(Packed) of
            true -> al_nth(2, Ty);
            false -> 1
        end
    ),
    _Ok = case al_truthy(Nm) of
        true -> true;
        false -> error(("no x64 FP software helper for " ++ Op))
    end,
    case al_truthy(Packed) of
        true -> xa_be_x64_fpx_scratch(Ins, Ds, Ptr, Raw, Ret, Nm);
        false ->
            [
                xa_air_mk_inst(
                    Ds,
                    "call.rt",
                    al_cons(['imm-sym', Nm], xa_air_inst_args(Ins)),
                    nil,
                    xa_air_inst_src(Ins),
                    [["nogc", true]]
                )
            ]
    end.

%% Pass a dispatch-arm result to the original SSA destination, now a parameter of the join block.
% local
xa_be_x64_fpx_jump(Join, Value) ->
    xa_air_mk_term("jump", [['blk-ref', Join, [[var, Value]]]], nil, nil).

%% Append the guard and two arms, retaining the original block's entry identity and its handler/cold metadata. The
%% guard reads `feature`'s cached flag right before its test, so no call separates them (byte-grounded guard dataflow).
% local
xa_be_x64_fpx_split(Ins, Marker, Fn, N, Blk, Rev, Out, Feature) ->
    R = xa_be_x64_fpx_fresh("w13f_", N, Fn),
    H = xa_be_x64_fpx_fresh("w13h_", al_cdr(R), Fn),
    C = xa_be_x64_fpx_fresh("w13c_", al_cdr(H), Fn),
    J = xa_be_x64_fpx_fresh("w13j_", al_cdr(C), Fn),
    Hv = xa_be_x64_fpx_fresh("w13hv_", al_cdr(J), Fn),
    Cv = xa_be_x64_fpx_fresh("w13cv_", al_cdr(Hv), Fn),
    P = xa_be_x64_fpx_fresh("w13p_", al_cdr(Cv), Fn),
    Raw = xa_be_x64_fpx_fresh("w13raw_", al_cdr(P), Fn),
    G = xa_be_x64_fpx_fresh("w13g_", al_cdr(Raw), Fn),
    Q = xa_be_x64_fpx_fresh("w13q_", al_cdr(G), Fn),
    Qp = xa_be_x64_fpx_fresh("w13qp_", al_cdr(Q), Fn),
    N1 = al_cdr(Qp),
    Ds = xa_air_inst_dsts(Ins),
    Ty = xa_air_v_dst_type(al_car(Ds)),
    Ha = [[al_car(Hv), Ty]],
    Ca = [[al_car(Cv), Ty]],
    Src = xa_air_inst_src(Ins),
    Attrs = xa_air_blk_attrs(Blk),
    Test = xa_air_mk_inst([[al_car(R), "b1"]], "l.ne", [[var, al_car(G)], ['imm-i', 0]], nil, nil, nil),
    Tm = xa_air_mk_term(
        "br",
        [[var, al_car(R)], ['blk-ref', al_car(H), nil], ['blk-ref', al_car(C), nil]],
        Src,
        nil
    ),
    Entry = xa_air_mk_blk(
        -1,
        xa_air_blk_name(Blk),
        xa_air_blk_params(Blk),
        xa_air_list_to_vec(lists:reverse([Test | al_cons(xa_be_x64_fpx_read(al_car(G), Feature), Rev)])),
        Tm,
        Attrs
    ),
    Hot = xa_air_mk_blk(
        -1,
        al_car(H),
        nil,
        al_vec([xa_air_mk_inst(Ha, xa_air_inst_op(Ins), xa_air_inst_args(Ins), nil, Src, [[Marker]])]),
        xa_be_x64_fpx_jump(al_car(J), al_car(Hv)),
        nil
    ),
    Cold = xa_air_mk_blk(
        -1,
        al_car(C),
        nil,
        xa_air_list_to_vec(xa_be_x64_fpx_cold(Ins, Ca, al_car(P), al_car(Raw), al_cons(al_car(Q), al_car(Qp)))),
        xa_be_x64_fpx_jump(al_car(J), al_car(Cv)),
        ["cold"]
    ),
    Join = xa_air_mk_blk(
        -1,
        al_car(J),
        Ds,
        nil,
        xa_air_blk_term(Blk),
        case al_truthy(xa_air_v_has_attr_p(Attrs, "cold")) of
            true -> ["cold"];
            false -> nil
        end
    ),
    al_vec([Join, N1, [Cold | [Hot | al_cons(Entry, Out)]]]).

%% Scalarize sub-128-bit FP vectors, exposing each fused lane to legalization: `(vec n lane-insts stores)`, reversed.
% local
xa_be_x64_fpx_lanes(Ins, Fn, Lane, Ety, Nb, P, N, Rev, Stores) ->
    case (al_wrap((Lane * Nb)) >= xa_be_x64_fpx_width(Ins)) of
        true -> al_vec([N, Rev, Stores]);
        false ->
            A = xa_be_x64_fpx_fresh("w13a_", N, Fn),
            B = xa_be_x64_fpx_fresh("w13b_", al_cdr(A), Fn),
            C = xa_be_x64_fpx_fresh("w13d_", al_cdr(B), Fn),
            R = xa_be_x64_fpx_fresh("w13r_", al_cdr(C), Fn),
            Args = xa_air_inst_args(Ins),
            Ty = ['imm-type', Ety],
            Idx = ['imm-i', Lane],
            Ia = xa_air_mk_inst([[al_car(A), Ety]], "v.extract", [Ty, al_car(Args), Idx], nil, nil, nil),
            Ib = xa_air_mk_inst([[al_car(B), Ety]], "v.extract", [Ty, al_nth(1, Args), Idx], nil, nil, nil),
            Ic = xa_air_mk_inst([[al_car(C), Ety]], "v.extract", [Ty, al_nth(2, Args), Idx], nil, nil, nil),
            Rv = [var, al_car(R)],
            F = xa_air_mk_inst(
                [[al_car(R), Ety]],
                "l.fma",
                [[var, al_car(A)], [var, al_car(B)], [var, al_car(C)]],
                nil,
                xa_air_inst_src(Ins),
                nil
            ),
            S = xa_air_mk_inst(nil, "l.store", [Ty, P, ['imm-i', al_wrap((Lane * Nb))], Rv], nil, nil, nil),
            xa_be_x64_fpx_lanes(
                Ins,
                Fn,
                al_wrap((Lane + 1)),
                Ety,
                Nb,
                P,
                al_cdr(R),
                [F | [Ic | [Ib | al_cons(Ia, Rev)]]],
                al_cons(S, Stores)
            )
    end.

%% Reserve a new stack slot per scalarized vector so the final reload can recover the original vector result. The slot
%% is taken after every lane is fused, so its address never lives across a lane's software fallback call.
% local
xa_be_x64_fpx_scalarize(Ins, Fn, N) ->
    Ds = xa_air_inst_dsts(Ins),
    Ty = xa_air_v_dst_type(al_car(Ds)),
    Ety = al_str(al_nth(1, Ty)),
    P = xa_be_x64_fpx_fresh("w13p_", N, Fn),
    V = [var, al_car(P)],
    Alloc = xa_air_mk_inst([[al_car(P), "ptr"]], "l.alloca", [['imm-i', 16]], nil, nil, nil),
    R = xa_be_x64_fpx_lanes(
        Ins,
        Fn,
        0,
        Ety,
        case (Ety =:= "f32") of
            true -> 4;
            false -> 8
        end,
        V,
        al_cdr(P),
        nil,
        nil
    ),
    Ld = xa_air_mk_inst(Ds, "v.load", [['imm-type', Ty], V, ['imm-i', 0]], nil, nil, nil),
    al_cons(al_at(R, 0), xa_append_fast(
    lists:reverse(al_at(R, 1)),
    al_cons(Alloc, xa_append_fast(lists:reverse(al_at(R, 2)), [Ld]))
)).

%% Consume one original block's instructions, splicing in cold calls and SSA joins as necessary.
% local
xa_be_x64_fpx_rewrite(Is, Fn, Blk, Flags, N, Rev, Out) ->
    case (Is =:= nil orelse Is =:= []) of
        true ->
            al_vec([
                N,
                al_cons(xa_air_mk_blk(
                    -1,
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_air_list_to_vec(lists:reverse(Rev)),
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ), Out)
            ]);
        false ->
            Ins = al_car(Is),
            Op = xa_air_inst_op(Ins),
            W = xa_be_x64_fpx_width(Ins),
            Marker = xa_be_x64_fpx_marker(Op, W),
            case al_truthy(Marker) of
                true -> R = xa_be_x64_fpx_split(
                    Ins,
                    Marker,
                    Fn,
                    N,
                    Blk,
                    Rev,
                    Out,
                    al_at(Flags, case (Marker =:= "f16c") of
                        true -> 1;
                        false -> case (Marker =:= "sse41") of
                            true -> 2;
                            false -> 0
                        end
                    end)
                ),
                xa_be_x64_fpx_rewrite(al_cdr(Is), Fn, al_at(R, 0), Flags, al_at(R, 1), nil, al_at(R, 2));
                false -> case ((W > 0) andalso (W < 16)) of
                    true -> R_1 = xa_be_x64_fpx_scalarize(Ins, Fn, N),
                    xa_be_x64_fpx_rewrite(
                        xa_append_fast(al_cdr(R_1), al_cdr(Is)),
                        Fn,
                        Blk,
                        Flags,
                        al_car(R_1),
                        Rev,
                        Out
                    );
                    false -> case ((W > 0) andalso (not (W =:= 32))) of
                        true -> error("x64 FP FMA vector width is not representable");
                        false -> xa_be_x64_fpx_rewrite(al_cdr(Is), Fn, Blk, Flags, N, al_cons(Ins, Rev), Out)
                    end
                end
            end
    end.

%% Cache definitions needed to recognize both direct CPU queries and compares with a folded offset-zero load.
% local
xa_be_x64_fpx_defs(Bs, B, I, Defs, Mask) ->
    case (B >= xa_air_v_nblks(Bs)) of
        true -> al_cons(Defs, Mask);
        false ->
            Is = xa_air_blk_insts(xa_air_v_blk_at(Bs, B)),
            case (I >= xa_air_v_ninsts(Is)) of
                true -> xa_be_x64_fpx_defs(Bs, al_wrap((B + 1)), 0, Defs, Mask);
                false ->
                    In = xa_air_v_inst_at(Is, I),
                    Op = xa_air_inst_op(In),
                    W = xa_be_x64_fpx_width(In),
                    Marker = xa_be_x64_fpx_marker(Op, W),
                    D = case ((Op =:= "l.ne") orelse (Op =:= "l.eq") orelse (Op =:= "l.cpu.has")) of
                        true -> xa_sb_put(xa_air_v_dst_name(al_car(xa_air_inst_dsts(In))), In, Defs);
                        false -> Defs
                    end,
                    Bit = case (Marker =:= "f16c") of
                        true -> 2;
                        false -> case (Marker =:= "sse41") of
                            true -> 8;
                            false -> case (al_truthy(Marker) orelse ((W > 0) andalso (W < 16))) of
                                true -> 1;
                                false -> case ((Op =:= "l.cpu.has") andalso al_truthy(xa_be_x64_cpu_has_flag_p(xa_air_inst_args(In)))) of
                                    true -> 4;
                                    false -> 0
                                end
                            end
                        end
                    end,
                    xa_be_x64_fpx_defs(Bs, B, al_wrap((I + 1)), D, (Mask bor (Bit band (Mask bor 15))))
            end
    end.

%% Is this SSA operand the result of the canonical AVX2/FMA flag read?
% local
xa_be_x64_fpx_avx_read_p(A, Defs) ->
    V = xa_be_x64_fpx_var(A),
    case (V =:= nil orelse V =:= []) of
        true -> nil;
        false ->
            In = xa_sb_get_val(V, Defs),
            case al_truthy(In) of
                true ->
                    case (xa_air_inst_op(In) =:= "l.cpu.has") of
                        true ->
                            begin
                                F = xa_air_v_op_arg1(al_car(xa_air_inst_args(In))),
                                (is_list(F) andalso (string:lowercase(F) =:= "avx2-fma"))
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Return the proven edge's position in a branch, allowing either operand order in the zero comparison.
% local
xa_be_x64_fpx_guard_edge(Tm, Defs) ->
    A = xa_air_term_args(Tm),
    V = xa_be_x64_fpx_var(al_car(A)),
    case ((V =:= nil orelse V =:= []) orelse (not (xa_air_term_op(Tm) =:= "br"))) of
        true -> nil;
        false ->
            In = xa_sb_get_val(V, Defs),
            Op = case al_truthy(In) of
                true -> xa_air_inst_op(In);
                false -> nil
            end,
            As = case al_truthy(In) of
                true -> xa_air_inst_args(In);
                false -> nil
            end,
            case al_truthy(xa_be_x64_fpx_avx_read_p(al_car(A), Defs)) of
                true -> 1;
                false -> case (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                    (((al_car(As) =:= ['imm-i', 0]) andalso al_truthy(xa_be_x64_fpx_avx_read_p(al_nth(1, As), Defs))) orelse
                        ((al_nth(1, As) =:= ['imm-i', 0]) andalso al_truthy(xa_be_x64_fpx_avx_read_p(al_car(As), Defs))))) of
                    true -> case (Op =:= "l.ne") of
                        true -> 1;
                        false -> 2
                    end;
                    false -> nil
                end
            end
    end.

%% Compute reachability after removing feature-true edges. Handler entries are independent conservative roots.
% local
xa_be_x64_fpx_unproven(Wl, Seen, Bs, Bi, Defs) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false ->
            B = al_car(Wl),
            case al_truthy(xa_sb_get_val(B, Seen)) of
                true -> xa_be_x64_fpx_unproven(al_cdr(Wl), Seen, Bs, Bi, Defs);
                false ->
                    Blk = xa_air_v_blk_at(Bs, B),
                    Tm = xa_air_blk_term(Blk),
                    Edge = xa_be_x64_fpx_guard_edge(Tm, Defs),
                    Succ = case al_truthy(Edge) of
                        true ->
                            R = al_nth(al_wrap((3 - Edge)), xa_air_term_args(Tm)),
                            K = xa_sb_get_val(xa_air_v_op_arg1(R), Bi),
                            Is = xa_air_blk_insts(Blk),
                            Old = case (K =:= nil orelse K =:= []) of
                                true -> nil;
                                false -> [K]
                            end,
                            xa_air_opt_blk_succs_insts(
                                Is,
                                0,
                                xa_air_v_ninsts(Is),
                                Bi,
                                Old,
                                nil,
                                case al_truthy(Old) of
                                    true -> 1;
                                    false -> 0
                                end
                            );
                        false -> xa_air_opt_blk_succs(Blk, Bi)
                    end,
                    xa_be_x64_fpx_unproven(xa_append_fast(Succ, al_cdr(Wl)), xa_sb_put(B, true, Seen), Bs, Bi, Defs)
            end
    end.

%% Seed all exceptional entries, even if their only normal predecessor holds a proof.
% local
xa_be_x64_fpx_entries(Bs, B, Rev) ->
    case (B >= xa_air_v_nblks(Bs)) of
        true -> Rev;
        false ->
            xa_be_x64_fpx_entries(
                Bs,
                al_wrap((B + 1)),
                case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(Bs, B)), "handler")) of
                    true -> al_cons(B, Rev);
                    false -> Rev
                end
            )
    end.

%% Record potential address references, independent of guard dominance.
% local
xa_be_x64_fpx_symbol_refs(A, Rev) ->
    case (A =:= nil orelse A =:= []) of
        true -> Rev;
        false ->
            O = al_car(A),
            Tag = xa_air_v_op_tag(O),
            case ((Tag =:= 'imm-sym') orelse (Tag =:= 'imm-data')) of
                true -> xa_be_x64_fpx_symbol_refs(al_cdr(A), al_cons(xa_air_v_op_arg1(O), Rev));
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_be_x64_fpx_symbol_refs(xa_append_fast(xa_air_v_op_arg2(O), al_cdr(A)), Rev);
                    false -> case (Tag =:= 'sw-arm') of
                        true -> xa_be_x64_fpx_symbol_refs(al_cons(xa_air_v_op_arg2(O), al_cdr(A)), Rev);
                        false -> xa_be_x64_fpx_symbol_refs(al_cdr(A), Rev)
                    end
                end
            end
    end.

%% Byte width of an AIR `(vec elem n)` type, or 0 for non-vector types.
% local
xa_be_x64_fpx_vec_bytes(Ty) ->
    case (not al_truthy(xa_air_v_vec_type_p(Ty))) of
        true -> 0;
        false ->
            E = al_str(al_nth(1, Ty)),
            N = al_nth(2, Ty),
            al_wrap((N * case ((E =:= "f64") orelse (E =:= "i64") orelse (E =:= "u64")) of
    true -> 8;
    false -> case ((E =:= "f32") orelse (E =:= "i32") orelse (E =:= "u32")) of
        true -> 4;
        false -> case ((E =:= "i16") orelse (E =:= "u16") orelse (E =:= "f16")) of
            true -> 2;
            false -> case ((E =:= "i8") orelse (E =:= "u8")) of
                true -> 1;
                false -> 0
            end
        end
    end
end))
    end.

%% True when a runtime AIR instruction uses a 256-bit (32-byte) vector type (AVX2 YMM), requiring `avx2-fma`.
% local
xa_be_x64_fpx_avx2_seed_p(Ins) ->
    Op = xa_air_inst_op(Ins),
    case is_list(Op) of
        true ->
            case (al_len(Op) >= 2) of
                true ->
                    case (al_at(Op, 0) =:= 118) of
                        true ->
                            case (al_at(Op, 1) =:= 46) of
                                true ->
                                    begin
                                        Ds = xa_air_inst_dsts(Ins),
                                        As = xa_air_inst_args(Ins),
                                        (((is_list(Ds) andalso Ds =/= []) andalso
                                                (xa_be_x64_fpx_vec_bytes(xa_air_v_dst_type(al_car(Ds))) =:= 32)) orelse
                                            ((is_list(As) andalso As =/= []) andalso
                                                (xa_air_v_op_tag(al_car(As)) =:= 'imm-type') andalso
                                                (xa_be_x64_fpx_vec_bytes(xa_air_v_op_arg1(al_car(As))) =:= 32)))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Collect seeds, unproven direct calls, and forbidden address references from one program point.
% local
xa_be_x64_fpx_summary_op(Op, A, Ins, Unproven, Runtime, R) ->
    Rt = ((Op =:= "call.rt") orelse (Op =:= "tailcall.rt")),
    Direct = case Rt of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Op =:= "call") orelse
                (Op =:= "call.u") orelse
                (Op =:= "tailcall") orelse
                (Op =:= "tailcall.u"))
    end,
    Target = case al_truthy(Direct) of
        true -> xa_air_v_callee_name(A);
        false -> nil
    end,
    Seed = case al_truthy(Unproven) of
        true ->
            case al_truthy(Ins) of
                true ->
                    case (xa_be_x64_fpx_width(Ins) =:= 32) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case al_truthy(Runtime) of true -> xa_be_x64_fpx_avx2_seed_p(Ins); false -> nil end
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Cl = case al_truthy(Unproven) of
        true ->
            case (al_truthy(Rt) orelse al_truthy(Runtime)) of true -> Target; false -> nil end;
        false -> nil
    end,
    Refs = xa_be_x64_fpx_symbol_refs(
        case al_truthy(Target) of
            true -> al_cdr(A);
            false -> A
        end,
        al_at(R, 2)
    ),
    case (al_truthy(Seed) orelse al_truthy(Cl) orelse (not (Refs =:= al_at(R, 2)))) of
        true ->
            al_vec([
                case al_at(R, 0) of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Seed end,
                case al_truthy(Cl) of
                    true -> al_cons(Target, al_at(R, 1));
                    false -> al_at(R, 1)
                end,
                Refs
            ]);
        false -> R
    end.

%% Build the precondition summary without trusting labels, routine suffixes or already attached fpre attributes.
% local
xa_be_x64_fpx_summary_walk(Bs, B, I, Unproven, Reachable, Runtime, R) ->
    case (B >= xa_air_v_nblks(Bs)) of
        true -> R;
        false ->
            Blk = xa_air_v_blk_at(Bs, B),
            Is = xa_air_blk_insts(Blk),
            U = case (Reachable =:= nil orelse Reachable =:= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_sb_get_val(B, Unproven) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            (not al_truthy(xa_sb_get_val(B, Reachable)))
                    end
            end,
            case (I >= xa_air_v_ninsts(Is)) of
                true ->
                    Tm = xa_air_blk_term(Blk),
                    xa_be_x64_fpx_summary_walk(
                        Bs,
                        al_wrap((B + 1)),
                        0,
                        Unproven,
                        Reachable,
                        Runtime,
                        xa_be_x64_fpx_summary_op(xa_air_term_op(Tm), xa_air_term_args(Tm), nil, U, Runtime, R)
                    );
                false ->
                    In = xa_air_v_inst_at(Is, I),
                    xa_be_x64_fpx_summary_walk(
                        Bs,
                        B,
                        al_wrap((I + 1)),
                        Unproven,
                        Reachable,
                        Runtime,
                        xa_be_x64_fpx_summary_op(xa_air_inst_op(In), xa_air_inst_args(In), In, U, Runtime, R)
                    )
            end
    end.

%% Derive a conservative feature requirement even for dead code, which is still selected and may be emitted.
% local
xa_be_x64_fpx_summary(Fn, Info, Runtime) ->
    Bs = xa_air_fn_blocks(Fn),
    Initial = al_vec([nil, nil, nil]),
    case ((al_cdr(Info) band 4) =:= 0) of
        true -> xa_be_x64_fpx_summary_walk(Bs, 0, 0, nil, nil, Runtime, Initial);
        false ->
            Bi = xa_air_fn_blkidx(Fn),
            Entries = xa_be_x64_fpx_entries(Bs, 0, [0]),
            Reachable = xa_be_x64_fpx_unproven(Entries, #{}, Bs, Bi, nil),
            U = xa_be_x64_fpx_unproven(Entries, #{}, Bs, Bi, al_car(Info)),
            xa_be_x64_fpx_summary_walk(Bs, 0, 0, U, Reachable, Runtime, Initial)
    end.

%% Summarize all internal runtime bodies before computing the backwards closure of unguarded calls.
% local
xa_be_x64_fpx_summaries(Fns, Rev) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Rev;
        false ->
            Orig = al_car(Fns),
            Fn = xa_be_x64_fpx_fold(Orig),
            Info = xa_be_x64_fpx_defs(xa_air_fn_blocks(Fn), 0, 0, nil, 0),
            xa_be_x64_fpx_summaries(
                al_cdr(Fns),
                al_cons(al_cons(Orig, xa_be_x64_fpx_summary(Fn, Info, true)), Rev)
            )
    end.

%% Find a referenced member of the current closure, or nil.
% local
xa_be_x64_fpx_member(Xs, Members) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_sb_get_val(al_car(Xs), Members)) of
            true -> al_car(Xs);
            false -> xa_be_x64_fpx_member(al_cdr(Xs), Members)
        end
    end.

%% One monotone pass adds direct FMA seeds and callers whose unproven paths already reach a seed.
% local
xa_be_x64_fpx_grow(Rows, P) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> P;
        false ->
            R = al_cdr(al_car(Rows)),
            Nm = xa_air_fn_name(al_car(al_car(Rows))),
            xa_be_x64_fpx_grow(
                al_cdr(Rows),
                case (al_truthy(al_at(R, 0)) orelse al_truthy(xa_be_x64_fpx_member(al_at(R, 1), P))) of
                    true -> xa_sb_put(Nm, true, P);
                    false -> P
                end
            )
    end.

%% Finish the closure; an address use or alternate/external entry invalidates a computed precondition.
% local
xa_be_x64_fpx_close(Rows, P) ->
    Next = xa_be_x64_fpx_grow(Rows, P),
    case (al_len(P) =:= al_len(Next)) of
        true -> Next;
        false -> xa_be_x64_fpx_close(Rows, Next)
    end.

%% Refuse any address reference to a restricted entry, including pointers held in runtime data.
% local
xa_be_x64_fpx_data_check(Tree, P, Stk) ->
    case (is_list(Tree) andalso Tree =/= []) of
        true -> xa_be_x64_fpx_data_check(al_car(Tree), P, al_cons(al_cdr(Tree), Stk));
        false -> case ((is_list(Tree) orelse is_atom(Tree)) andalso al_truthy(xa_sb_get_val(al_str(Tree), P))) of
            true -> error(("address taken for restricted x64 runtime entry: " ++ al_str(Tree)));
            false -> case (Stk =:= nil orelse Stk =:= []) of
                true -> true;
                false -> xa_be_x64_fpx_data_check(al_car(Stk), P, al_cdr(Stk))
            end
        end
    end.

%% Public entry families are ineligible for a caller-only proof, even if not currently referenced by a wrapper.
% local
xa_be_x64_fpx_private_label_p(Nm) ->
    case is_list(Nm) of
        true ->
            case al_truthy(string_eq_at(Nm, 0, "rt_")) of
                true ->
                    (not (al_truthy(string_eq_at(Nm, 0, "rt_b_")) orelse
    al_truthy(string_eq_at(Nm, 0, "rt_fbip_")) orelse
    al_truthy(string_eq_at(Nm, 0, "rt_lib_")) orelse
    al_truthy(string_eq_at(Nm, 0, "rt_clo_"))));
                false -> nil
            end;
        false -> nil
    end.

%% Delay whole-runtime lookup for user functions that cannot reference any eligible internal label.
% local
xa_be_x64_fpx_any_private_p(Xs) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            case xa_be_x64_fpx_private_label_p(al_car(Xs)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_x64_fpx_any_private_p(al_cdr(Xs))
            end;
        false -> nil
    end.

%% Check alternate entry aliases and all references that could bypass the proven direct-call closure.
% local
xa_be_x64_fpx_check_rows(Rows, P) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> true;
        false ->
            Fn = al_car(al_car(Rows)),
            R = al_cdr(al_car(Rows)),
            Attrs = xa_air_fn_attrs(Fn),
            Nm = xa_air_fn_name(Fn),
            Bad = xa_be_x64_fpx_member(al_at(R, 2), P),
            case (al_truthy(Bad) orelse
                (al_truthy(xa_sb_get_val(Nm, P)) andalso
                    (al_truthy(xa_air_v_has_attr_p(Attrs, "entry")) orelse
                        al_truthy(xa_air_v_has_attr_p(Attrs, "export")) orelse
                        al_truthy(xa_air_v_has_attr_p(Attrs, "export-c")) orelse
                        (not al_truthy(xa_be_x64_fpx_private_label_p(Nm)))))) of
                true ->
                    error(("external or address-taken restricted x64 runtime entry: " ++ case al_truthy(Bad) of
    true -> Bad;
    false -> Nm
end));
                false -> xa_be_x64_fpx_check_rows(al_cdr(Rows), P)
            end
    end.

%% Compute allowed internal preconditions once over the complete lowered runtime, never one template at a time.
xa_be_x64_fpx_preconds(RtMod) ->
    Rows = xa_be_x64_fpx_summaries(xa_air_mod_funcs(RtMod), nil),
    P = xa_be_x64_fpx_close(Rows, #{}),
    Root = xa_be_x64_fpx_member(
        xa_append_fast(xa_air_rt_shake_core_roots(), xa_air_rt_compact_lib_core_roots()),
        P
    ),
    _R = case al_truthy(Root) of
        true -> error(("unguarded x64 runtime root: " ++ Root));
        false -> xa_be_x64_fpx_check_rows(Rows, P)
    end,
    _D = xa_be_x64_fpx_data_check(xa_air_mod_data(RtMod), P, nil),
    P.

%% Re-coalesce newly split block fragments `cur` back to `prev` so no alloc-batch span crosses an FPX split/call.
% local
xa_be_x64_fpx_fix_batches(Cur, Prev, Acc) ->
    case (Cur =:= Prev) of
        true -> xa_rev_prepend(Acc, Prev);
        false ->
            xa_be_x64_fpx_fix_batches(
                al_cdr(Cur),
                Prev,
                al_cons(al_car(xa_air_opt_l_coalesce_blk(al_car(Cur))), Acc)
            )
    end.

%% Rebuild split blocks in original order; `flags` names the feature each dispatch kind reads at its own guard.
% local
xa_be_x64_fpx_rewrite_blocks(Bs, B, Fn, Flags, N, Rev) ->
    case (B >= xa_air_v_nblks(Bs)) of
        true -> xa_air_list_to_vec(lists:reverse(Rev));
        false ->
            Blk = xa_air_v_blk_at(Bs, B),
            Is = xa_air_blk_insts(Blk),
            R = xa_be_x64_fpx_rewrite(xa_be_x64_vec_to_list(Is), Fn, Blk, Flags, N, nil, Rev),
            Rev1 = al_at(R, 1),
            Rev2 = case ((is_list(Rev1) andalso Rev1 =/= []) andalso
                (not (al_cdr(Rev1) =:= Rev)) andalso
                al_truthy(xa_air_opt_l_has_batch_attr_p(Is, 0, al_len(Is)))) of
                true -> xa_be_x64_fpx_fix_batches(Rev1, Rev, nil);
                false -> Rev1
            end,
            xa_be_x64_fpx_rewrite_blocks(Bs, al_wrap((B + 1)), Fn, Flags, al_at(R, 0), Rev2)
    end.

%% Generate a canonical RIP read, in an internal selector shared with the folded runtime reads.
% local
xa_be_x64_fpx_read(Dst, Feature) ->
    xa_air_mk_inst([[Dst, "i64"]], "l.cpu.has", [['imm-sym', Feature]], nil, nil, nil).

%% Reuse the checked whole-runtime result embedded in generated shards; a template-free build derives it live.
xa_be_x64_fpx_user_table() ->
    P = xa_air_m4b_tmpl_fpre_only(xa_air_m4b_tmpl_texts(), #{}),
    case (al_len(P) =:= 0) of
        true -> xa_air_rt_fpre_table();
        false -> P
    end.

%% Zero-alloc tail-recursive operand scan: true iff any operand (including blk-ref/sw-arm) names a private `rt_*` symbol.
% local
% -spec xa_be_x64_fpx_args_priv_p(any(), any()) -> boolean().
xa_be_x64_fpx_args_priv_p(Args, Rem) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> case (Rem =:= nil orelse Rem =:= []) of
            true -> nil;
            false -> xa_be_x64_fpx_args_priv_p(al_car(Rem), al_cdr(Rem))
        end;
        false -> O = al_car(Args),
        Tag = case (is_list(O) andalso O =/= []) of
            true -> al_car(O);
            false -> nil
        end,
        case ((Tag =:= 'imm-sym') orelse (Tag =:= 'imm-data')) of
            true -> Nm = xa_air_v_op_arg1(O),
            case al_truthy(xa_be_x64_fpx_private_label_p(
                case is_list(Nm) of
                    true -> Nm;
                    false -> al_str(Nm)
                end
            )) of
                true -> true;
                false -> xa_be_x64_fpx_args_priv_p(al_cdr(Args), Rem)
            end;
            false -> case (Tag =:= 'blk-ref') of
                true -> A2 = xa_air_v_op_arg2(O),
                case (is_list(A2) andalso A2 =/= []) of
                    true ->
                        xa_be_x64_fpx_args_priv_p(
                            A2,
                            case al_pairp(al_cdr(Args)) of
                                true -> al_cons(al_cdr(Args), Rem);
                                false -> Rem
                            end
                        );
                    false -> xa_be_x64_fpx_args_priv_p(al_cdr(Args), Rem)
                end;
                false -> case (Tag =:= 'sw-arm') of
                    true -> Br = xa_air_v_op_arg2(O),
                    A2_1 = case ((is_list(Br) andalso Br =/= []) andalso (al_car(Br) =:= 'blk-ref')) of
                        true -> xa_air_v_op_arg2(Br);
                        false -> nil
                    end,
                    case (is_list(A2_1) andalso A2_1 =/= []) of
                        true ->
                            xa_be_x64_fpx_args_priv_p(
                                A2_1,
                                case al_pairp(al_cdr(Args)) of
                                    true -> al_cons(al_cdr(Args), Rem);
                                    false -> Rem
                                end
                            );
                        false -> xa_be_x64_fpx_args_priv_p(al_cdr(Args), Rem)
                    end;
                    false -> xa_be_x64_fpx_args_priv_p(al_cdr(Args), Rem)
                end
            end
        end
    end.

%% True when `op` can trigger FP feature legalization or cached-flag folding.
% local
xa_be_x64_fpx_op_interesting_p(Op0) ->
    Op = case is_list(Op0) of
        true -> Op0;
        false -> al_str(Op0)
    end,
    case (al_len(Op) >= 5) of
        true ->
            begin
                C0 = al_at(Op, 0),
                C2 = al_at(Op, 2),
                (((C0 =:= 118) andalso
                        (C2 =:= 102) andalso
                        ((Op =:= "v.fma") orelse (Op =:= "v.f16.widen") orelse (Op =:= "v.f16.narrow"))) orelse
                    ((C0 =:= 108) andalso
                        (((C2 =:= 102) andalso
                                ((Op =:= "l.fma") orelse
                                    (Op =:= "l.fmsub") orelse
                                    (Op =:= "l.f16.widen") orelse
                                    (Op =:= "l.f16.narrow") orelse
                                    (Op =:= "l.ffloor") orelse
                                    (Op =:= "l.fceil") orelse
                                    (Op =:= "l.ftrunc"))) orelse
                            ((C2 =:= 99) andalso (Op =:= "l.cpu.has")) orelse
                            ((C2 =:= 115) andalso (Op =:= "l.sym.addr")))))
            end;
        false -> nil
    end.

%% One-pass zero-alloc gate for non-runtime user functions: returns t only when an FPX op or private `rt_*` symbol exists.
% local
% -spec xa_be_x64_fpx_user_needs_p(any(), integer(), integer(), any(), integer(), integer()) -> boolean().
xa_be_x64_fpx_user_needs_p(Bs, B, Nb, Is, I, Ni) ->
    case (I < Ni) of
        true -> In = al_at(Is, I),
        Op = xa_air_inst_op(In),
        case (al_truthy(xa_be_x64_fpx_op_interesting_p(Op)) orelse
            al_truthy(xa_be_x64_fpx_args_priv_p(xa_air_inst_args(In), nil))) of
            true -> true;
            false -> xa_be_x64_fpx_user_needs_p(Bs, B, Nb, Is, al_wrap((I + 1)), Ni)
        end;
        false -> case (B >= Nb) of
            true -> nil;
            false -> Blk = al_at(Bs, B),
            Tm = xa_air_blk_term(Blk),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                al_truthy(xa_be_x64_fpx_args_priv_p(xa_air_term_args(Tm), nil))) of
                true -> true;
                false ->
                    Nis = xa_air_blk_insts(Blk),
                    xa_be_x64_fpx_user_needs_p(Bs, al_wrap((B + 1)), Nb, Nis, 0, al_len(Nis))
            end
        end
    end.

%% Legalize final x86 AIR before MIR. Only trusted runtime compilation can inherit a computed precondition.
xa_be_x64_legalize_fpx(Orig, P, Runtime) ->
    Bs0 = xa_air_fn_blocks(Orig),
    case ((Runtime =:= nil orelse Runtime =:= []) andalso
        (P =:= nil orelse P =:= []) andalso
        (not al_truthy(xa_be_x64_fpx_user_needs_p(Bs0, 0, xa_air_v_nblks(Bs0), nil, 0, 0)))) of
        true -> Orig;
        false ->
            Fn = xa_be_x64_fpx_fold(Orig),
            Bs = xa_air_fn_blocks(Fn),
            D = xa_be_x64_fpx_defs(Bs, 0, 0, nil, 0),
            Mask = (al_cdr(D) band 11),
            R = xa_be_x64_fpx_summary(Fn, D, Runtime),
            Nm = xa_air_fn_name(Fn),
            Fp = case (al_truthy(P) orelse al_truthy(Runtime)) of
                true -> P;
                false -> case (al_truthy(xa_be_x64_fpx_any_private_p(al_at(R, 1))) orelse
                    al_truthy(xa_be_x64_fpx_any_private_p(al_at(R, 2)))) of
                    true -> xa_be_x64_fpx_user_table();
                    false -> nil
                end
            end,
            Own = case al_truthy(Runtime) of
                true ->
                    case al_truthy(Fp) of true -> xa_sb_get_val(Nm, Fp); false -> nil end;
                false -> nil
            end,
            Bad = case al_truthy(Fp) of true -> xa_be_x64_fpx_member(al_at(R, 2), Fp); false -> nil end,
            Need = case al_at(R, 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(Fp) of true -> xa_be_x64_fpx_member(al_at(R, 1), Fp); false -> nil end
            end,
            _Check = case (al_truthy(Bad) orelse (al_truthy(Need) andalso (not al_truthy(Own)))) of
                true -> error(("unproven x64 FP feature in " ++ Nm));
                false -> true
            end,
            Marked = case al_truthy(Own) of
                true ->
                    xa_air_mk_fn(
                        Nm,
                        xa_air_fn_params(Fn),
                        xa_air_fn_rets(Fn),
                        xa_air_fn_effects(Fn),
                        xa_air_fn_caps(Fn),
                        Bs,
                        xa_air_fn_valtbl(Fn),
                        xa_air_fn_valord(Fn),
                        xa_air_fn_blkidx(Fn),
                        al_cons(["fpre", "avx2-fma"], xa_air_fn_attrs(Fn))
                    );
                false -> Fn
            end,
            case (Mask =:= 0) of
                true -> Marked;
                false ->
                    xa_air_opt_rebuild_fn(
                        Marked,
                        xa_be_x64_fpx_rewrite_blocks(Bs, 0, Fn, al_vec(["avx2-fma", "f16c", "sse41"]), 1, nil)
                    )
            end
    end.

%% Lower a scalar `l.fma` / `l.fmsub` instruction `ins` (the lower-blk-insts fast path), with the block codegen
%% context `ctx` (data map, loc map, vmap, frame), onto codegen state `st`.
xa_be_x64_lower_fma_op(Ins, Opstr, Ctx, St) ->
    Args = xa_air_inst_args(Ins),
    D0 = al_car(xa_air_inst_dsts(Ins)),
    D0Xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(D0), al_at(Ctx, 2), al_at(Ctx, 3), al_at(Ctx, 4)),
    xa_be_x64_fpx_require(Ins, "fma3"),
    xa_be_x64_emit_hw_fma_ex(
        nil,
        (Opstr =:= "l.fmsub"),
        al_str(xa_air_v_dst_type(D0)),
        D0Xloc,
        al_car(Args),
        al_nth(1, Args),
        al_nth(2, Args),
        al_at(Ctx, 2),
        al_at(Ctx, 3),
        al_at(Ctx, 4),
        al_at(Ctx, 1),
        St
    ).

%% Fail closed if a native op reaches isel without the backend's dispatch marker.
xa_be_x64_fpx_require(Ins, Marker) ->
    case al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(Ins), Marker)) of
        true -> true;
        false -> error(("unlegalized x64 FP operation: " ++ xa_air_inst_op(Ins)))
    end.

%% Widen a half of the signed-byte inputs in SSE2, then sum adjacent pairs as wrapping i32 lanes.
% local
xa_be_x64_sdot_i8_half(Unpack, A, B, St) ->
    _Th1 = St,
    _Th2 = xa_be_x64_emit([Unpack, A, A], _Th1),
    _Th3 = xa_be_x64_emit([Unpack, B, B], _Th2),
    _Th4 = xa_be_x64_emit([220, A, 8], _Th3),
    _Th5 = xa_be_x64_emit([220, B, 8], _Th4),
    xa_be_x64_emit([217, A, B], _Th5).

%% Regroup four signed-byte products per output lane using two cross-register shuffles.
% local
xa_be_x64_sdot_i8(A, B, HiA, HiB, St) ->
    _Th1 = St,
    _Th2 = xa_be_x64_emit([152, HiA, A], _Th1),
    _Th3 = xa_be_x64_emit([152, HiB, B], _Th2),
    _Th4 = xa_be_x64_sdot_i8_half(218, A, B, _Th3),
    _Th5 = xa_be_x64_sdot_i8_half(219, HiA, HiB, _Th4),
    _Th6 = xa_be_x64_emit([152, B, A], _Th5),
    _Th7 = xa_be_x64_emit([221, B, HiA, 136], _Th6),
    _Th8 = xa_be_x64_emit([221, A, HiA, 221], _Th7),
    xa_be_x64_emit([154, A, B], _Th8).

%% Preserve the low 128 bits of borrowed registers; legacy SSE instructions preserve their high halves.
% local
xa_be_x64_sdot_save(Xs, Off, StoreP, St) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> St;
        false ->
            xa_be_x64_sdot_save(
                al_cdr(Xs),
                al_wrap((Off + 16)),
                StoreP,
                xa_be_x64_emit(
                    case al_truthy(StoreP) of
                        true -> [98, 4, Off, al_car(Xs)];
                        false -> [97, al_car(Xs), 4, Off]
                    end,
                    St
                )
            )
    end.

%% Four dot temporaries may need to avoid four live XMM locations, so use a wider pool than ordinary isel. Public:
%% the FP16 narrowing in src/xa_be_x64_isel_b.aln shares it, and a per-module (XAO) build links the two modules.
xa_be_x64_sdot_temp(Avoid) ->
    xa_be_x64_pick_temp_loop([15, 14, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13], Avoid).

%% Bitmask of XMM/YMM registers assigned to any vreg in frame xloc vector `xm`, or 65535 when `xm` is not a vector.
% local
% -spec xa_be_x64_sdot_used_xmms(any(), integer(), integer(), integer()) -> any().
xa_be_x64_sdot_used_xmms(Xm, I, N, Mask) ->
    case (not (is_tuple(Xm) andalso element(1, Xm) =:= al_vec)) of
        true -> 65535;
        false -> case (I >= N) of
            true -> Mask;
            false -> Xl = al_at(Xm, I),
            xa_be_x64_sdot_used_xmms(
                Xm,
                al_wrap((I + 1)),
                N,
                case ((is_list(Xl) andalso Xl =/= []) andalso ((al_car(Xl) =:= xmm) orelse (al_car(Xl) =:= ymm))) of
                    true -> (Mask bor al_wrap((1 bsl (al_cdr(Xl) band 63))));
                    false -> Mask
                end
            )
        end
    end.

%% Pick an unused XMM temp outside `avoid` when `free15` holds, falling back to `xa-be-x64-sdot-temp`.
% local
% -spec xa_be_x64_sdot_pick(any(), any(), integer()) -> any().
xa_be_x64_sdot_pick(Pool, Avoid, Used) ->
    case (Pool =:= nil orelse Pool =:= []) of
        true -> xa_be_x64_sdot_temp(Avoid);
        false -> case ((not al_truthy(xa_be_x64_in_list_p(al_car(Pool), Avoid))) andalso
            ((al_car(Pool) =:= 15) orelse ((Used band al_wrap((1 bsl (al_car(Pool) band 63)))) =:= 0))) of
            true -> al_car(Pool);
            false -> xa_be_x64_sdot_pick(al_cdr(Pool), Avoid, Used)
        end
    end.

%% Subset of `temps` that may hold a live or callee-saved XMM value and must be preserved across `v.sdot`.
% local
% -spec xa_be_x64_sdot_saves(any(), any(), integer(), any()) -> any().
xa_be_x64_sdot_saves(Temps, Free15, Used, Acc) ->
    case (Temps =:= nil orelse Temps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Temps),
            xa_be_x64_sdot_saves(
                al_cdr(Temps),
                Free15,
                Used,
                case (al_truthy(Free15) andalso ((R =:= 15) orelse ((Used band al_wrap((1 bsl (R band 63)))) =:= 0))) of
                    true -> Acc;
                    false -> al_cons(R, Acc)
                end
            )
    end.

%% Lower a signed dot without clobbering a live input, even when the destination aliases the accumulator.
%% On SysV/Android (`xmm15` free, all XMMs caller-saved), picks unallocated XMM temps first to avoid stack spills.
xa_be_x64_emit_vsdot(Dst, Args, Valtbl, Lm, Vm, Fr, Dm, St) ->
    Acc = al_car(Args),
    A = al_nth(1, Args),
    B = al_nth(2, Args),
    I8P = (al_nth(0, xa_be_x64_vec_info(xa_air_v_op_type(A, Valtbl))) =:= "i8"),
    Avoid = [
        xa_be_x64_op_xmm_id(Dst),
        xa_be_x64_v_op_xid(Acc, Lm, Vm, Fr),
        xa_be_x64_v_op_xid(A, Lm, Vm, Fr),
        xa_be_x64_v_op_xid(B, Lm, Vm, Fr)
    ],
    Free15 = xa_be_x64_xmm_free_p(Fr, 15),
    Xm = al_at(Fr, 25),
    Used = case al_truthy(Free15) of
        true ->
            xa_be_x64_sdot_used_xmms(
                Xm,
                0,
                case (is_tuple(Xm) andalso element(1, Xm) =:= al_vec) of
                    true -> al_len(Xm);
                    false -> 0
                end,
                0
            );
        false -> 65535
    end,
    Pool = [15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0],
    Ra = xa_be_x64_sdot_pick(Pool, Avoid, Used),
    Rb = xa_be_x64_sdot_pick(Pool, al_cons(Ra, Avoid), Used),
    Ha = case al_truthy(I8P) of
        true -> xa_be_x64_sdot_pick(Pool, [Rb | al_cons(Ra, Avoid)], Used);
        false -> nil
    end,
    Hb = case al_truthy(I8P) of
        true -> xa_be_x64_sdot_pick(Pool, [Ha | [Rb | al_cons(Ra, Avoid)]], Used);
        false -> nil
    end,
    Temps = case al_truthy(I8P) of
        true -> [Ra, Rb, Ha, Hb];
        false -> [Ra, Rb]
    end,
    Saves = xa_be_x64_sdot_saves(Temps, Free15, Used, nil),
    Nb = al_wrap((xa_list_len(Saves) * 16)),
    S00 = case (Nb > 0) of
        true ->
            _Th1 = St,
            _Th2 = xa_be_x64_emit([12, 4, Nb], _Th1),
            xa_be_x64_sdot_save(Saves, 0, true, _Th2);
        false -> St
    end,
    S0 = begin
        _Th1_1 = S00,
        _Th2_1 = xa_be_x64_load_op_xmm(A, Ra, Lm, Vm, Fr, Dm, _Th1_1),
        xa_be_x64_load_op_xmm(B, Rb, Lm, Vm, Fr, Dm, _Th2_1)
    end,
    S1 = case al_truthy(I8P) of
        true -> xa_be_x64_sdot_i8(Ra, Rb, Ha, Hb, S0);
        false -> xa_be_x64_emit([217, Ra, Rb], S0)
    end,
    S2 = begin
        _Th1_2 = S1,
        _Th2_2 = xa_be_x64_load_op_xmm(Acc, Rb, Lm, Vm, Fr, Dm, _Th1_2),
        _Th3 = xa_be_x64_emit([154, Ra, Rb], _Th2_2),
        xa_be_x64_store_xmm(Dst, Ra, Fr, _Th3)
    end,
    case (Nb > 0) of
        true ->
            _Th1_3 = S2,
            _Th2_3 = xa_be_x64_sdot_save(Saves, 0, nil, _Th1_3),
            xa_be_x64_emit([11, 4, Nb], _Th2_3);
        false -> S2
    end.

%% Text of `(rt-air-v1 ...)` appended to an x86-64 MIR dump, or "" for dump-only mode without a linked image.
xa_be_x64_mir_dump_rt_air(Lmod) ->
    case ((is_tuple(Lmod) andalso element(1, Lmod) =:= al_vec) andalso
        (al_len(Lmod) > 0) andalso
        (al_at(Lmod, 0) =:= 'rt-air-ctx')) of
        true -> xa_m4b_build_rt_air_v1(Lmod);
        false -> ""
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

