% [Alien pure view (erlang) | 155 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_kw_str/1, xa_air_rt_lbl_str/1, xa_air_rt_parse_ty/1, xa_air_rt_rev_map_vars/2, xa_air_rt_in_list_p/2, xa_air_rt_del_sym_loop/3, xa_air_rt_mk_st/3, xa_air_rt_st_open_p/1, xa_air_rt_st_bname/1, xa_air_rt_st_bparams/1, xa_air_rt_st_battrs/1, xa_air_rt_st_insts/1, xa_air_rt_st_fblks/1, xa_air_rt_st_vid/1, xa_air_rt_st_bid/1, xa_air_rt_st_used/1, xa_air_rt_st_sid/1, xa_air_rt_st_env/1, xa_air_rt_st_stys/1, xa_air_rt_st_svals/1, xa_air_rt_st_loops/1, xa_air_rt_st_target/1, xa_air_rt_st_sigs/1, xa_air_rt_st_rets/1, xa_air_rt_st_asids/1, xa_air_rt_st_pcache/1, xa_air_rt_st_set_pcache/2, xa_air_rt_st_with_cold/2, xa_air_rt_st_set_blk/7, xa_air_rt_st_set_ids/4, xa_air_rt_st_set_vars/6, xa_air_rt_st_set_svals/2, xa_air_rt_st_set_loops/2, xa_air_rt_fresh_name_loop/3, xa_air_rt_fresh_val/2, xa_air_rt_fresh_blk/2, xa_air_rt_open_blk/4, xa_air_rt_push_inst/2, xa_air_rt_close_blk/2, xa_air_rt_emit1_attrs/6, xa_air_rt_emit1/5, xa_air_rt_emit0_attrs/4, xa_air_rt_emit0/3, xa_air_rt_bind_slot/4, xa_air_rt_extract_bindings_names/2, xa_air_rt_shadow_env/2, xa_air_rt_scan_mut_loop/3, xa_air_rt_push_forms_acc/4, xa_air_rt_push_forms/3, xa_air_rt_push_impl_bodies/3, xa_air_rt_parse_param_list/2, xa_air_rt_parse_ret_list/2, xa_air_rt_parse_entry_names/2, xa_air_rt_parse_attrs/2, xa_air_rt_parse_routine_hdr/1, xa_air_rt_nogc_ext_p/1, xa_air_rt_default_sigs/0, xa_air_rt_scan_mod_sigs/2, xa_air_rt_bin_alu_op/1, xa_air_rt_cmp_op/1, xa_air_rt_fbin_op/1, xa_air_rt_fcmp_op/1, xa_air_rt_target_chain/1, xa_air_rt_target_apple_p/1, xa_air_rt_target_windows_p/1, xa_air_rt_target_pal_sys_p/1, xa_air_rt_sys_pal_name/1, xa_air_rt_apple_sys_pal_name/1, xa_air_rt_find_impl_arm/2, xa_air_rt_pick_impl_chain/2, xa_air_rt_pick_impl/2, xa_air_rt_sids_ops/3, xa_air_rt_diff_sids_loop/4, xa_air_rt_mk_blk_params/6, xa_air_rt_patch_last_jump/4, xa_air_rt_patch_fblks_loop/5, xa_air_rt_close_with_jump/3, xa_air_rt_int_lit_p/1, xa_air_rt_const_true_p/1, xa_air_rt_b1_expr_p/1, xa_air_rt_scan_break_loop/2, xa_air_rt_disp_ok_p/1, xa_air_rt_peel_i64_const/2, xa_air_rt_peel_base/1, xa_air_rt_match_scaled/2, xa_air_rt_native_sib_scale/1, xa_air_rt_fold_mem/3, xa_air_rt_step_cond/7, xa_air_rt_tc_slot_ty/1, xa_air_rt_eval_var/2, xa_air_rt_parse_mv_bindings/2, xa_air_rt_fresh_mv_dsts/5, xa_air_rt_emit_popcnt_swar/2, xa_air_rt_apply_unop/3, xa_air_rt_s_guard/5, xa_air_rt_s_guards_loop/5, xa_air_rt_s_guarded/2, xa_air_rt_st_set_pcache_to/2, xa_air_rt_s_idx_specs/4, xa_air_rt_s_byte_at/5, xa_air_rt_s_load_u64/5, xa_air_rt_s_byte_put/6, xa_air_rt_s_width_ty/1, xa_air_rt_s_addr/4, xa_air_rt_s_load_w/7, xa_air_rt_s_imm_fits_p/2, xa_air_rt_s_put_w/8, xa_air_rt_s_mmio_checked/7, xa_air_rt_s_mmio_load/3, xa_air_rt_s_mmio_put/3, xa_air_rt_s_atomic_checked/5, xa_air_rt_s_atomic_addr/3, xa_air_rt_s_atomic_load/3, xa_air_rt_s_atomic_store/3, xa_air_rt_s_atomic_cas/3, xa_air_rt_s_atomic_xadd/3, xa_air_rt_s_call_leaf/3, xa_air_rt_finish_expr_call/4, xa_air_rt_collect_ops/2, xa_air_rt_finish_stmt_call/4, xa_air_rt_step/3, xa_air_rt_apply_k_unit/2, xa_air_rt_apply_k_val/3, xa_air_rt_bind_list_slots/2, xa_air_rt_eval_args/6, xa_air_rt_step_expr/3, xa_air_rt_step_stmt/3, xa_air_rt_seed_params/2, xa_air_rt_lower_routine_sigs/3, xa_air_rt_lower_routine/2, xa_air_rt_split_mod_items/3, xa_air_rt_lower_routines_seq/4, xa_air_rt_lower_routines/3, xa_air_rt_lower_mod_items/5, xa_air_rt_lower_mod_opts/4, xa_air_rt_lower_mod/3, xa_air_rt_routine_name/1, xa_air_rt_build_ov_map/2, xa_air_rt_merge_base_loop/4, xa_air_rt_merge_ov_loop/4, xa_air_rt_merge_routines/2, xa_air_rt_merge_routine_groups/2, xa_air_rt_flatten_data/2, xa_air_rt_lower_mod_groups/4]).

%% Normalizes an Alien-S v2 keyword (symbol, string, or nil) to a lowercase string for dispatch.
xa_air_rt_kw_str(X) ->
    case (X =:= nil orelse X =:= []) of
        true -> "nil";
        false -> case is_atom(X) of
            true -> al_str(X);
            false -> case is_list(X) of
                true -> string:lowercase(X);
                false -> nil
            end
        end
    end.

%% Extracts a routine, data, or symbol label name verbatim from a string or symbol.
xa_air_rt_lbl_str(X) ->
    case is_list(X) of
        true -> X;
        false -> case is_atom(X) of
            true -> al_str(X);
            false -> nil
        end
    end.

%% Parses and validates an Alien-S v2 type designator against the AIR type system: a scalar type name, or a
%% `(vec ELEM LANES)` SIMD vector type (canonicalized by the AIR type parser).
xa_air_rt_parse_ty(X) ->
    case is_atom(X) of
        true -> S = al_str(X),
        case al_truthy(xa_air_type_valid_p(S)) of
            true -> S;
            false -> error(("xa-air-rt: invalid type " ++ S))
        end;
        false -> case is_list(X) of
            true -> case al_truthy(xa_air_type_valid_p(X)) of
                true -> X;
                false -> error(("xa-air-rt: invalid type " ++ X))
            end;
            false -> case (is_list(X) andalso X =/= []) of
                true -> R = xa_air_parse_type(X),
                case al_truthy(xa_air_err_p(R)) of
                    true -> error(al_cdr(R));
                    false -> al_cdr(R)
                end;
                false -> error("xa-air-rt: type must be symbol, string or (vec ELEM LANES)")
            end
        end
    end.

%% Wraps a list of SSA variable names into (var name) AIR operands in original order.
xa_air_rt_rev_map_vars(Vnames, Acc) ->
    case (Vnames =:= nil orelse Vnames =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_rt_rev_map_vars(al_cdr(Vnames), al_cons([var, al_car(Vnames)], Acc))
    end.

%% Tail-recursive equality membership check for small Stage-0 slot-ID and symbol lists.
xa_air_rt_in_list_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xa_air_rt_in_list_p(X, al_cdr(Xs))
        end
    end.

%% Removes all occurrences of a symbol from a list while preserving relative order.
xa_air_rt_del_sym_loop(Xs, Nm, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= Nm) of
            true -> xa_air_rt_del_sym_loop(al_cdr(Xs), Nm, Acc);
            false -> xa_air_rt_del_sym_loop(al_cdr(Xs), Nm, al_cons(al_car(Xs), Acc))
        end
    end.

%% Allocates a fresh 7-slot hot / 9-slot cold SSA lowering state for one Alien-S v2 routine.
xa_air_rt_mk_st(Target, FnSigs, FnRets) ->
    al_vec([0, nil, nil, al_vec([0, #{}, #{}, #{}, nil, Target, FnSigs, FnRets, nil]), 0, #{}, nil]).

%% Reports whether the lowerer currently has an open basic block accepting instructions.
xa_air_rt_st_open_p(St) ->
    (not al_null(al_at(St, 6))).

%% Returns the label name of the currently open basic block, or nil when closed.
xa_air_rt_st_bname(St) ->
    B = al_at(St, 6),
    case (B =:= nil orelse B =:= []) of
        true -> nil;
        false -> al_at(B, 0)
    end.

%% Returns the SSA block-parameter list of the currently open basic block, or nil when closed.
xa_air_rt_st_bparams(St) ->
    B = al_at(St, 6),
    case (B =:= nil orelse B =:= []) of
        true -> nil;
        false -> al_at(B, 1)
    end.

%% Returns the attribute list (e.g. loop-header) of the currently open basic block.
xa_air_rt_st_battrs(St) ->
    B = al_at(St, 6),
    case (B =:= nil orelse B =:= []) of
        true -> nil;
        false -> al_at(B, 2)
    end.

%% Returns the reversed instruction accumulator for the currently open basic block.
xa_air_rt_st_insts(St) ->
    al_at(St, 1).

%% Returns the reversed list of already-closed raw basic blocks for the current routine.
xa_air_rt_st_fblks(St) ->
    al_at(St, 2).

%% Returns the next monotonically increasing SSA value-ID counter from the hot state.
xa_air_rt_st_vid(St) ->
    al_at(St, 0).

%% Returns the next basic-block-ID counter from the hot state.
xa_air_rt_st_bid(St) ->
    al_at(St, 4).

%% Returns the map of already-allocated SSA value and block names to prevent collisions.
xa_air_rt_st_used(St) ->
    al_at(St, 5).

%% Returns the next lexical variable slot-ID counter from the cold state.
xa_air_rt_st_sid(St) ->
    al_at(al_at(St, 3), 0).

%% Returns the lexical variable-name to slot-ID map active at the current program point.
xa_air_rt_st_env(St) ->
    al_at(al_at(St, 3), 1).

%% Returns the slot-ID to AIR type map for all lexical variables in the current routine.
xa_air_rt_st_stys(St) ->
    al_at(al_at(St, 3), 2).

%% Returns the current SSA operand map (slot-ID -> AIR operand) tracking mutable variable versions.
xa_air_rt_st_svals(St) ->
    al_at(al_at(St, 3), 3).

%% Returns the stack of enclosing while-loop descriptors used to lower break and continue.
xa_air_rt_st_loops(St) ->
    al_at(al_at(St, 3), 4).

%% Returns the compilation target string ("x86-64", "aarch64", or "portable") for impl selection.
xa_air_rt_st_target(St) ->
    al_at(al_at(St, 3), 5).

%% Returns the module-wide routine-name to return-type-list map for call lowering.
xa_air_rt_st_sigs(St) ->
    al_at(al_at(St, 3), 6).

%% Returns the declared return-type list of the routine currently being lowered.
xa_air_rt_st_rets(St) ->
    al_at(al_at(St, 3), 7).

%% Returns the ordered list of in-scope lexical slot IDs eligible for join-point block parameters.
xa_air_rt_st_asids(St) ->
    al_at(al_at(St, 3), 8).

%% Returns the open block's typed Alien-S address cache (alist of `"ptr idx"` keys to `l.ptr.add` results), or nil.
%% Each entry was computed in this block or in a block that dominates it (see xa-air-rt-s-guarded).
xa_air_rt_st_pcache(St) ->
    B = al_at(St, 6),
    case ((B =:= nil orelse B =:= []) orelse (al_len(B) < 4)) of
        true -> nil;
        false -> al_at(B, 3)
    end.

%% Replaces the open block's address cache; a closed block keeps no cache.
xa_air_rt_st_set_pcache(St, C) ->
    B = al_at(St, 6),
    case (B =:= nil orelse B =:= []) of
        true -> St;
        false ->
            al_vec([
                al_at(St, 0),
                al_at(St, 1),
                al_at(St, 2),
                al_at(St, 3),
                al_at(St, 4),
                al_at(St, 5),
                al_vec([al_at(B, 0), al_at(B, 1), al_at(B, 2), C])
            ])
    end.

%% Functionally replaces the 9-slot cold state vector while keeping all hot slots.
xa_air_rt_st_with_cold(St, Ncold) ->
    al_vec([al_at(St, 0), al_at(St, 1), al_at(St, 2), Ncold, al_at(St, 4), al_at(St, 5), al_at(St, 6)]).

%% Updates the open basic block descriptor, current instruction list, and closed block list.
xa_air_rt_st_set_blk(St, Cbid, Bname, Bparams, Battrs, InstsRev, FblksRev) ->
    al_vec([
        al_at(St, 0),
        InstsRev,
        FblksRev,
        al_at(St, 3),
        al_at(St, 4),
        al_at(St, 5),
        case (Cbid =:= nil orelse Cbid =:= []) of
            true -> nil;
            false -> al_vec([Bname, Bparams, Battrs])
        end
    ]).

%% Updates the SSA value/block ID counters and reserved-name set after allocating a fresh name.
xa_air_rt_st_set_ids(St, Vid, Bid, Used) ->
    al_vec([Vid, al_at(St, 1), al_at(St, 2), al_at(St, 3), Bid, Used, al_at(St, 6)]).

%% Replaces lexical environment, slot-type/value maps, and active slot-ID list on scope changes.
xa_air_rt_st_set_vars(St, SidCnt, Env, Stys, Svals, Asids) ->
    C = al_at(St, 3),
    xa_air_rt_st_with_cold(
        St,
        al_vec([SidCnt, Env, Stys, Svals, al_at(C, 4), al_at(C, 5), al_at(C, 6), al_at(C, 7), Asids])
    ).

%% Replaces only the current slot-ID to SSA-operand map (used on set! and CFG joins).
xa_air_rt_st_set_svals(St, Svals) ->
    C = al_at(St, 3),
    xa_air_rt_st_with_cold(
        St,
        al_vec([
            al_at(C, 0),
            al_at(C, 1),
            al_at(C, 2),
            Svals,
            al_at(C, 4),
            al_at(C, 5),
            al_at(C, 6),
            al_at(C, 7),
            al_at(C, 8)
        ])
    ).

%% Replaces the active while-loop stack when entering or leaving a loop body.
xa_air_rt_st_set_loops(St, Loops) ->
    C = al_at(St, 3),
    xa_air_rt_st_with_cold(
        St,
        al_vec([
            al_at(C, 0),
            al_at(C, 1),
            al_at(C, 2),
            al_at(C, 3),
            Loops,
            al_at(C, 5),
            al_at(C, 6),
            al_at(C, 7),
            al_at(C, 8)
        ])
    ).

%% Probes prefixed numeric candidates until finding an unused SSA value or block name.
xa_air_rt_fresh_name_loop(Pfx, Id, Used) ->
    Cand = (Pfx ++ al_str(Id)),
    case al_truthy(xa_sb_has_p(Cand, Used)) of
        true -> xa_air_rt_fresh_name_loop(Pfx, al_wrap((Id + 1)), Used);
        false -> [Cand, al_wrap((Id + 1)), xa_sb_put(Cand, true, Used)]
    end.

%% Allocates a collision-free SSA value name with the given prefix and advances the value counter.
xa_air_rt_fresh_val(Pfx, St) ->
    R = xa_air_rt_fresh_name_loop(Pfx, xa_air_rt_st_vid(St), xa_air_rt_st_used(St)),
    al_cons(al_nth(0, R), xa_air_rt_st_set_ids(St, al_nth(1, R), xa_air_rt_st_bid(St), al_nth(2, R))).

%% Allocates a collision-free basic block label with the given prefix and advances the block counter.
xa_air_rt_fresh_blk(Pfx, St) ->
    R = xa_air_rt_fresh_name_loop(Pfx, xa_air_rt_st_bid(St), xa_air_rt_st_used(St)),
    al_cons(al_nth(0, R), xa_air_rt_st_set_ids(St, xa_air_rt_st_vid(St), al_nth(1, R), al_nth(2, R))).

%% Opens a new basic block with empty instruction list, ready to receive lowered AIR instructions.
xa_air_rt_open_blk(Bname, Bparams, Battrs, St) ->
    xa_air_rt_st_set_blk(St, 1, Bname, Bparams, Battrs, nil, xa_air_rt_st_fblks(St)).

%% Appends an AIR instruction to the currently open block, dropping instructions in unreachable code.
xa_air_rt_push_inst(Ins, St) ->
    case (not al_truthy(xa_air_rt_st_open_p(St))) of
        true -> St;
        false ->
            al_vec([
                al_at(St, 0),
                al_cons(Ins, al_at(St, 1)),
                al_at(St, 2),
                al_at(St, 3),
                al_at(St, 4),
                al_at(St, 5),
                al_at(St, 6)
            ])
    end.

%% Finalizes the open basic block with its terminator and pushes it onto the closed-blocks list.
xa_air_rt_close_blk(Term, St) ->
    case (not al_truthy(xa_air_rt_st_open_p(St))) of
        true -> St;
        false ->
            Fb = [
                xa_air_rt_st_bname(St),
                xa_air_rt_st_bparams(St),
                lists:reverse(xa_air_rt_st_insts(St)),
                Term,
                xa_air_rt_st_battrs(St)
            ],
            xa_air_rt_st_set_blk(St, nil, nil, nil, nil, nil, al_cons(Fb, xa_air_rt_st_fblks(St)))
    end.

%% Emits a single-result AIR instruction with attributes, returning ((var . ty) . next-state); the fresh
%% name and the instruction push share one hot-state rebuild (the push is dropped in unreachable code).
xa_air_rt_emit1_attrs(Pfx, Ty, Op, Args, Attrs, St) ->
    R = xa_air_rt_fresh_name_loop(Pfx, al_at(St, 0), al_at(St, 5)),
    Vn = al_car(R),
    Ins = xa_air_mk_inst([[Vn, Ty]], Op, Args, nil, nil, Attrs),
    Insts = case al_null(al_at(St, 6)) of
        true -> al_at(St, 1);
        false -> al_cons(Ins, al_at(St, 1))
    end,
    al_cons(al_cons([var, Vn], Ty), al_vec([al_nth(1, R), Insts, al_at(St, 2), al_at(St, 3), al_at(St, 4), al_nth(2, R), al_at(St, 6)])).

%% Emits a single-result AIR instruction without extra attributes, returning ((var . ty) . next-state).
xa_air_rt_emit1(Pfx, Ty, Op, Args, St) ->
    xa_air_rt_emit1_attrs(Pfx, Ty, Op, Args, nil, St).

%% Emits a zero-result side-effecting AIR instruction carrying explicit attributes (e.g. memory ordering).
xa_air_rt_emit0_attrs(Op, Args, Attrs, St) ->
    xa_air_rt_push_inst(xa_air_mk_inst(nil, Op, Args, nil, nil, Attrs), St).

%% Emits a zero-result side-effecting AIR instruction (stores, fences, memcpy, void calls).
xa_air_rt_emit0(Op, Args, St) ->
    xa_air_rt_emit0_attrs(Op, Args, nil, St).

%% Allocates a new lexical slot ID, binding a source variable name to its AIR type and initial operand.
xa_air_rt_bind_slot(Nm, Ty, Op, St) ->
    Sid = xa_air_rt_st_sid(St),
    Env = xa_sb_put(Nm, Sid, xa_air_rt_st_env(St)),
    Stys = xa_sb_put(Sid, Ty, xa_air_rt_st_stys(St)),
    Svals = xa_sb_put(Sid, Op, xa_air_rt_st_svals(St)),
    Asids = al_cons(Sid, xa_air_rt_st_asids(St)),
    xa_air_rt_st_set_vars(St, al_wrap((Sid + 1)), Env, Stys, Svals, Asids).

%% Collects identifier names introduced by a let/let*/let-mv binding list for shadowing analysis.
xa_air_rt_extract_bindings_names(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Acc;
        false ->
            B = al_car(Bs),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true ->
                    Nm = xa_air_ident_str(al_car(B)),
                    xa_air_rt_extract_bindings_names(
                        al_cdr(Bs),
                        case is_list(Nm) of
                            true -> al_cons(Nm, Acc);
                            false -> Acc
                        end
                    );
                false -> xa_air_rt_extract_bindings_names(al_cdr(Bs), Acc)
            end
    end.

%% Masks shadowed local variable names to nil in a scan environment so inner set! forms are ignored.
xa_air_rt_shadow_env(Names, Env) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Env;
        false -> xa_air_rt_shadow_env(al_cdr(Names), xa_sb_put(al_car(Names), nil, Env))
    end.

%% Worklist-scans a while-loop body for outer slot IDs mutated by set! to determine loop-header SSA params.
xa_air_rt_scan_mut_loop(Wl, SidsRev, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> lists:reverse(SidsRev);
        false ->
            Item = al_car(Wl),
            Rem = al_cdr(Wl),
            Form = al_car(Item),
            Env = al_cdr(Item),
            case (not ((is_list(Form) andalso Form =/= []) andalso al_truthy(xa_air_proper_list_p(Form)))) of
                true -> xa_air_rt_scan_mut_loop(Rem, SidsRev, Seen);
                false ->
                    Hd = xa_air_rt_kw_str(al_car(Form)),
                    case (Hd =:= "set!") of
                        true -> Nm = xa_air_ident_str(al_nth(1, Form)),
                        H = case is_list(Nm) of
                            true -> xa_sb_get(Nm, Env);
                            false -> nil
                        end,
                        Sid = case (H =:= nil orelse H =:= []) of
                            true -> nil;
                            false -> al_cdr(H)
                        end,
                        case ((not (Sid =:= nil orelse Sid =:= [])) andalso al_null(xa_air_rt_in_list_p(Sid, Seen))) of
                            true -> xa_air_rt_scan_mut_loop(Rem, al_cons(Sid, SidsRev), al_cons(Sid, Seen));
                            false -> xa_air_rt_scan_mut_loop(Rem, SidsRev, Seen)
                        end;
                        false -> case ((Hd =:= "let") orelse (Hd =:= "let*")) of
                            true -> Bnames = xa_air_rt_extract_bindings_names(al_nth(1, Form), nil),
                            Nenv = xa_air_rt_shadow_env(Bnames, Env),
                            Body = al_cdr(al_cdr(Form)),
                            Wl1 = xa_air_rt_push_forms(Body, Nenv, Rem),
                            xa_air_rt_scan_mut_loop(Wl1, SidsRev, Seen);
                            false -> case (Hd =:= "let-mv") of
                                true -> Bnames_1 = xa_air_rt_extract_bindings_names(al_nth(1, Form), nil),
                                Nenv_1 = xa_air_rt_shadow_env(Bnames_1, Env),
                                Body_1 = al_cdr(al_cdr(al_cdr(Form))),
                                Wl1_1 = xa_air_rt_push_forms(Body_1, Nenv_1, Rem),
                                xa_air_rt_scan_mut_loop(Wl1_1, SidsRev, Seen);
                                false -> case (Hd =:= "if") of
                                    true -> W0 = case (xa_list_len(Form) >= 4) of
                                        true -> al_cons(al_cons(al_nth(3, Form), Env), Rem);
                                        false -> Rem
                                    end,
                                    W1 = case (xa_list_len(Form) >= 3) of
                                        true -> al_cons(al_cons(al_nth(2, Form), Env), W0);
                                        false -> W0
                                    end,
                                    xa_air_rt_scan_mut_loop(W1, SidsRev, Seen);
                                    false -> case ((Hd =:= "progn") orelse (Hd =:= "when") orelse (Hd =:= "unless") orelse (Hd =:= "while")) of
                                        true -> Sub = case (Hd =:= "progn") of
                                            true -> al_cdr(Form);
                                            false -> al_cdr(al_cdr(Form))
                                        end,
                                        xa_air_rt_scan_mut_loop(xa_air_rt_push_forms(Sub, Env, Rem), SidsRev, Seen);
                                        false -> case (Hd =:= "impl") of
                                            true -> Wl1_2 = xa_air_rt_push_impl_bodies(al_cdr(Form), Env, Rem),
                                            xa_air_rt_scan_mut_loop(Wl1_2, SidsRev, Seen);
                                            false -> xa_air_rt_scan_mut_loop(Rem, SidsRev, Seen)
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Pairs each form with its lexical scan environment and prepends them onto the mutation-scan worklist.
xa_air_rt_push_forms_acc(Xs, Env, Acc, Wl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_rev_prepend(Acc, Wl);
        false -> xa_air_rt_push_forms_acc(al_cdr(Xs), Env, al_cons(al_cons(al_car(Xs), Env), Acc), Wl)
    end.

%% Enqueues a sequence of AST forms under one scan environment onto the mutation-scan worklist.
xa_air_rt_push_forms(Xs, Env, Wl) ->
    xa_air_rt_push_forms_acc(Xs, Env, nil, Wl).

%% Enqueues all target-conditional (impl ...) arm bodies for conservative loop-mutation analysis.
xa_air_rt_push_impl_bodies(Arms, Env, Wl) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> Wl;
        false ->
            Arm = al_car(Arms),
            xa_air_rt_push_impl_bodies(
                al_cdr(Arms),
                Env,
                case (is_list(Arm) andalso Arm =/= []) of
                    true -> xa_air_rt_push_forms(al_cdr(Arm), Env, Wl);
                    false -> Wl
                end
            )
    end.

%% Parses an Alien-S v2 routine parameter list ((name ty) ...) into AIR parameter descriptors.
xa_air_rt_parse_param_list(Pforms, Acc) ->
    case (Pforms =:= nil orelse Pforms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Pforms),
            case (not ((is_list(P) andalso P =/= []) andalso (xa_list_len(P) =:= 2))) of
                true -> error("xa-air-rt: routine param must be (name ty)");
                false ->
                    Nm = xa_air_ident_str(al_nth(0, P)),
                    Ty = xa_air_rt_parse_ty(al_nth(1, P)),
                    xa_air_rt_parse_param_list(al_cdr(Pforms), al_cons([Nm, Ty, nil], Acc))
            end
    end.

%% Parses and validates a routine's (-> (ty ...)) return-type list.
xa_air_rt_parse_ret_list(Rforms, Acc) ->
    case (Rforms =:= nil orelse Rforms =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_rt_parse_ret_list(al_cdr(Rforms), al_cons(xa_air_rt_parse_ty(al_car(Rforms)), Acc))
    end.

%% Extracts string label aliases from an (entry ...) routine attribute.
xa_air_rt_parse_entry_names(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = xa_air_rt_lbl_str(al_car(Xs)),
            case is_list(S) of
                true -> xa_air_rt_parse_entry_names(al_cdr(Xs), al_cons(S, Acc));
                false -> error("xa-air-rt: invalid entry alias name")
            end
    end.

%% Parses a routine's (attrs ...) clause into normalized AIR attribute strings and (entry ...) pairs.
xa_air_rt_parse_attrs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Xs),
            case (is_atom(A) orelse is_list(A)) of
                true -> xa_air_rt_parse_attrs(al_cdr(Xs), al_cons(xa_air_rt_kw_str(A), Acc));
                false -> case ((is_list(A) andalso A =/= []) andalso al_truthy(xa_air_proper_list_p(A))) of
                    true -> Hd = xa_air_rt_kw_str(al_car(A)),
                    case (Hd =:= "entry") of
                        true ->
                            xa_air_rt_parse_attrs(
                                al_cdr(Xs),
                                al_cons(al_cons("entry", xa_air_rt_parse_entry_names(al_cdr(A), nil)), Acc)
                            );
                        false -> xa_air_rt_parse_attrs(al_cdr(Xs), al_cons(al_cons(Hd, al_cdr(A)), Acc))
                    end;
                    false -> error("xa-air-rt: invalid routine attr")
                end
            end
    end.

%% Parses a top-level (routine name params [-> rets] [(attrs ...)] body...) header.
xa_air_rt_parse_routine_hdr(Form) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso
        al_truthy(xa_air_proper_list_p(Form)) andalso
        (xa_list_len(Form) >= 3))) of
        true -> error("xa-air-rt: malformed routine form");
        false ->
            Hd = xa_air_rt_kw_str(al_nth(0, Form)),
            Fname = xa_air_rt_lbl_str(al_nth(1, Form)),
            Params = xa_air_rt_parse_param_list(al_nth(2, Form), nil),
            Tail0 = al_cdr(al_cdr(al_cdr(Form))),
            HasArrow = ((is_list(Tail0) andalso Tail0 =/= []) andalso (xa_air_rt_kw_str(al_car(Tail0)) =:= "->")),
            Rets = case al_truthy(HasArrow) of
                true ->
                    Rf = al_nth(1, Tail0),
                    case (Rf =:= nil orelse Rf =:= []) of
                        true -> nil;
                        false -> xa_air_rt_parse_ret_list(Rf, nil)
                    end;
                false -> nil
            end,
            Tail1 = case al_truthy(HasArrow) of
                true -> al_cdr(al_cdr(Tail0));
                false -> Tail0
            end,
            HasAttrs = ((is_list(Tail1) andalso Tail1 =/= []) andalso
                al_pairp(al_car(Tail1)) andalso
                (xa_air_rt_kw_str(al_car(al_car(Tail1))) =:= "attrs")),
            Attrs = case al_truthy(HasAttrs) of
                true -> xa_air_rt_parse_attrs(al_cdr(al_car(Tail1)), nil);
                false -> nil
            end,
            Body = case al_truthy(HasAttrs) of
                true -> al_cdr(Tail1);
                false -> Tail1
            end,
            case ((not (Hd =:= "routine")) orelse (not is_list(Fname))) of
                true -> error("xa-air-rt: expected (routine name ...)");
                false -> [Fname, Params, Rets, Attrs, Body]
            end
    end.

%% Reports whether an external hand-assembled trampoline symbol is a non-GC leaf (read/write only).
xa_air_rt_nogc_ext_p(Fnm) ->
    ((Fnm =:= "rt_sha256_blocks_shani") orelse
        (Fnm =:= "rt_sha1_blocks_shani") orelse
        (Fnm =:= "rt_crc32c_hw") orelse
        (Fnm =:= "rt_x64_detect_avx2_fma") orelse
        (Fnm =:= "rt_x64_detect_avx512vl_dq") orelse
        (Fnm =:= "rt_x64_detect_sse41") orelse
        (Fnm =:= "rt_x64_detect_sha_ni") orelse
        (Fnm =:= "rt_aead_hw_probe") orelse
        (Fnm =:= "rt_aead_aes128_ecb_hw") orelse
        (Fnm =:= "rt_aead_aes_ecb_hw") orelse
        (Fnm =:= "rt_aead_aes128_cbcmac_hw") orelse
        (Fnm =:= "rt_aead_aes128_ctr_hw") orelse
        (Fnm =:= "rt_aead_aes128_gcm_hw") orelse
        (Fnm =:= "rt_aead_aes256_gcm_hw") orelse
        (Fnm =:= "rt_aead_chacha20_avx2") orelse
        (Fnm =:= "rt_aead_chacha20_avx512") orelse
        (Fnm =:= "rt_aead_aes256_gcm_siv_hw") orelse
        (Fnm =:= "rt_argon2_fill_block_avx512") orelse
        (Fnm =:= "rt_argon2_fill_block_avx2") orelse
        (Fnm =:= "rt_sha512_hw_probe") orelse
        (Fnm =:= "rt_sha512_blocks_hw") orelse
        (Fnm =:= "rt_sha512_blocks_avx512") orelse
        (Fnm =:= "rt_pqc_hw_probe") orelse
        (Fnm =:= "rt_keccak4x_hw") orelse
        (Fnm =:= "rt_keccak1x_hw") orelse
        (Fnm =:= "rt_keccak1x_avx512") orelse
        (Fnm =:= "rt_keccak1x_absorb_avx512") orelse
        (Fnm =:= "rt_pqmul_avx2") orelse
        (Fnm =:= "rt_ntt_avx2") orelse
        (Fnm =:= "rt_ecc_hw_probe") orelse
        (Fnm =:= "rt_fe25519_mul_hw") orelse
        (Fnm =:= "rt_fe25519_sq_hw") orelse
        (Fnm =:= "rt_p256_mont_mul_hw") orelse
        (Fnm =:= "rt_p256_mont_sq_hw") orelse
        (Fnm =:= "rt_fe25519_add_hw") orelse
        (Fnm =:= "rt_fe25519_sub_hw") orelse
        (Fnm =:= "rt_p256_add_hw") orelse
        (Fnm =:= "rt_p256_sub_hw") orelse
        (Fnm =:= "rt_p256_dbl_hw") orelse
        (Fnm =:= "rt_p256_madd_hw") orelse
        (Fnm =:= "rt_fe25519_ed_dbl_hw") orelse
        (Fnm =:= "rt_fe25519_ed_add_hw") orelse
        (Fnm =:= "rt_ecc_lookup_hw") orelse
        (Fnm =:= "rt_p384_mont_mul_hw") orelse
        (Fnm =:= "rt_p384_mont_sq_hw") orelse
        (Fnm =:= "rt_p384_add_hw") orelse
        (Fnm =:= "rt_p384_sub_hw") orelse
        (Fnm =:= "rt_p384_lookup_hw") orelse
        (Fnm =:= "rt_modexp_hw_probe") orelse
        (Fnm =:= "rt_mont_mul_hw") orelse
        (Fnm =:= "rt_mont_sqr_hw") orelse
        (Fnm =:= "rt_mont_gather_hw") orelse
        (Fnm =:= "rt_mont_rmodn_hw") orelse
        (Fnm =:= "rt_ffi_bmi2_probe") orelse
        (Fnm =:= "rt_ffi_leb128_dec_bmi2") orelse
        (Fnm =:= "rt_ffi_leb128_enc_bmi2")).

%% Seeds the routine signature map with return types for hand-assembled trampolines and GC/allocator entries.
xa_air_rt_default_sigs() ->
    M = #{},
    M_1 = xa_sb_put("rt_gc_entry", nil, M),
    M_2 = xa_sb_put("rt_alloc", ["i64"], M_1),
    M_3 = xa_sb_put("rt_alloc_slow", ["i64"], M_2),
    M_4 = xa_sb_put("rt_call_clo", ["val"], M_3),
    M_5 = xa_sb_put("rt_call_clo_vec", ["val"], M_4),
    M_6 = xa_sb_put("rt_clone_thread", ["i64"], M_5),
    M_7 = xa_sb_put("rt_jit_invoke_tramp", ["val"], M_6),
    M_8 = xa_sb_put("rt_sb_longjmp", nil, M_7),
    M_9 = xa_sb_put("rt_sha256_blocks_shani", nil, M_8),
    M_10 = xa_sb_put("rt_sha1_blocks_shani", nil, M_9),
    M_11 = xa_sb_put("rt_crc32c_hw", ["i64"], M_10),
    M_12 = xa_sb_put("rt_x64_detect_avx2_fma", nil, M_11),
    M_13 = xa_sb_put("rt_x64_detect_avx512vl_dq", nil, M_12),
    M_14 = xa_sb_put("rt_x64_detect_sse41", nil, M_13),
    M_15 = xa_sb_put("rt_x64_detect_sha_ni", nil, M_14),
    M_16 = xa_sb_put("rt_aead_hw_probe", ["i64"], M_15),
    M_17 = xa_sb_put("rt_aead_aes128_ecb_hw", ["i64"], M_16),
    M_18 = xa_sb_put("rt_aead_aes_ecb_hw", ["i64"], M_17),
    M_19 = xa_sb_put("rt_aead_aes128_cbcmac_hw", ["i64"], M_18),
    M_20 = xa_sb_put("rt_aead_aes128_ctr_hw", ["i64"], M_19),
    M_21 = xa_sb_put("rt_aead_aes128_gcm_hw", ["i64"], M_20),
    M_22 = xa_sb_put("rt_aead_aes256_gcm_hw", ["i64"], M_21),
    M_23 = xa_sb_put("rt_aead_chacha20_avx2", ["i64"], M_22),
    M_24 = xa_sb_put("rt_aead_chacha20_avx512", ["i64"], M_23),
    M_25 = xa_sb_put("rt_aead_aes256_gcm_siv_hw", ["i64"], M_24),
    M_26 = xa_sb_put("rt_argon2_fill_block_avx512", ["i64"], M_25),
    M_27 = xa_sb_put("rt_argon2_fill_block_avx2", ["i64"], M_26),
    M_28 = xa_sb_put("rt_sha512_hw_probe", ["i64"], M_27),
    M_29 = xa_sb_put("rt_wasm_memory_size", ["i64"], M_28),
    M_30 = xa_sb_put("rt_sha512_blocks_hw", ["i64"], M_29),
    M_31 = xa_sb_put("rt_sha512_blocks_avx512", ["i64"], M_30),
    M_32 = xa_sb_put("rt_pqc_hw_probe", ["i64"], M_31),
    M_33 = xa_sb_put("rt_keccak4x_hw", ["i64"], M_32),
    M_34 = xa_sb_put("rt_keccak1x_hw", ["i64"], M_33),
    M_35 = xa_sb_put("rt_keccak1x_avx512", ["i64"], M_34),
    M_36 = xa_sb_put("rt_keccak1x_absorb_avx512", ["i64"], M_35),
    M_37 = xa_sb_put("rt_pqmul_avx2", ["i64"], M_36),
    M_38 = xa_sb_put("rt_ntt_avx2", ["i64"], M_37),
    M_39 = xa_sb_put("rt_ecc_hw_probe", ["i64"], M_38),
    M_40 = xa_sb_put("rt_fe25519_mul_hw", ["i64"], M_39),
    M_41 = xa_sb_put("rt_fe25519_sq_hw", ["i64"], M_40),
    M_42 = xa_sb_put("rt_p256_mont_mul_hw", ["i64"], M_41),
    M_43 = xa_sb_put("rt_p256_mont_sq_hw", ["i64"], M_42),
    M_44 = xa_sb_put("rt_fe25519_add_hw", ["i64"], M_43),
    M_45 = xa_sb_put("rt_fe25519_sub_hw", ["i64"], M_44),
    M_46 = xa_sb_put("rt_p256_add_hw", ["i64"], M_45),
    M_47 = xa_sb_put("rt_p256_sub_hw", ["i64"], M_46),
    M_48 = xa_sb_put("rt_p256_dbl_hw", ["i64"], M_47),
    M_49 = xa_sb_put("rt_p256_madd_hw", ["i64"], M_48),
    M_50 = xa_sb_put("rt_fe25519_ed_dbl_hw", ["i64"], M_49),
    M_51 = xa_sb_put("rt_fe25519_ed_add_hw", ["i64"], M_50),
    M_52 = xa_sb_put("rt_ecc_lookup_hw", ["i64"], M_51),
    M_53 = xa_sb_put("rt_p384_mont_mul_hw", ["i64"], M_52),
    M_54 = xa_sb_put("rt_p384_mont_sq_hw", ["i64"], M_53),
    M_55 = xa_sb_put("rt_p384_add_hw", ["i64"], M_54),
    M_56 = xa_sb_put("rt_p384_sub_hw", ["i64"], M_55),
    M_57 = xa_sb_put("rt_p384_lookup_hw", ["i64"], M_56),
    M_58 = xa_sb_put("rt_modexp_hw_probe", ["i64"], M_57),
    M_59 = xa_sb_put("rt_mont_mul_hw", ["i64"], M_58),
    M_60 = xa_sb_put("rt_mont_sqr_hw", ["i64"], M_59),
    M_61 = xa_sb_put("rt_mont_gather_hw", ["i64"], M_60),
    M_62 = xa_sb_put("rt_mont_rmodn_hw", ["i64"], M_61),
    M_63 = xa_sb_put("rt_ffi_bmi2_probe", ["i64"], M_62),
    M_64 = xa_sb_put("rt_ffi_leb128_dec_bmi2", ["val"], M_63),
    M_65 = xa_sb_put("rt_ffi_leb128_enc_bmi2", ["val"], M_64),
    M_66 = xa_sb_put("rt_b_xa_try", ["val"], M_65),
    M_67 = xa_sb_put("rt_unwind_return", nil, M_66),
    M_68 = xa_sb_put("rt_lib_run_init_on_tc", ["i64"], M_67),
    M_69 = xa_sb_put("rt_restore_heap_regs", nil, M_68),
    M_70 = xa_sb_put("xa_init_program", nil, M_69),
    M_70.

%% Pre-scans module forms to collect every routine's declared return-type list before lowering calls.
xa_air_rt_scan_mod_sigs(Forms, Sigs) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Sigs;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (xa_air_rt_kw_str(al_car(F)) =:= "routine")) of
                true ->
                    Hdr = xa_air_rt_parse_routine_hdr(F),
                    xa_air_rt_scan_mod_sigs(al_cdr(Forms), xa_sb_put(al_nth(0, Hdr), al_nth(2, Hdr), Sigs));
                false -> xa_air_rt_scan_mod_sigs(al_cdr(Forms), Sigs)
            end
    end.

%% Maps an Alien-S v2 integer/bitwise binary operator keyword to its AIR-L opcode.
xa_air_rt_bin_alu_op(Hd) ->
    case (Hd =:= "+") of
        true -> "l.add";
        false -> case (Hd =:= "-") of
            true -> "l.sub";
            false -> case (Hd =:= "*") of
                true -> "l.mul";
                false -> case (Hd =:= "sdiv") of
                    true -> "l.sdiv";
                    false -> case (Hd =:= "srem") of
                        true -> "l.srem";
                        false -> case (Hd =:= "udiv") of
                            true -> "l.udiv";
                            false -> case (Hd =:= "urem") of
                                true -> "l.urem";
                                false -> case (Hd =:= "and") of
                                    true -> "l.and";
                                    false -> case (Hd =:= "or") of
                                        true -> "l.or";
                                        false -> case (Hd =:= "xor") of
                                            true -> "l.xor";
                                            false -> case (Hd =:= "shl") of
                                                true -> "l.shl";
                                                false -> case (Hd =:= "shr") of
                                                    true -> "l.shr";
                                                    false -> case (Hd =:= "sar") of
                                                        true -> "l.sar";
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
    end.

%% Maps an Alien-S v2 signed or unsigned integer comparison keyword to its AIR-L opcode.
xa_air_rt_cmp_op(Hd) ->
    case (Hd =:= "==") of
        true -> "l.eq";
        false -> case (Hd =:= "!=") of
            true -> "l.ne";
            false -> case (Hd =:= "<") of
                true -> "l.lt";
                false -> case (Hd =:= "<=") of
                    true -> "l.le";
                    false -> case (Hd =:= ">") of
                        true -> "l.gt";
                        false -> case (Hd =:= ">=") of
                            true -> "l.ge";
                            false -> case (Hd =:= "u<") of
                                true -> "l.ult";
                                false -> case (Hd =:= "u<=") of
                                    true -> "l.ule";
                                    false -> case (Hd =:= "u>") of
                                        true -> "l.ugt";
                                        false -> case (Hd =:= "u>=") of
                                            true -> "l.uge";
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

%% Maps an Alien-S v2 f64 or f32 binary arithmetic keyword to its (AIR-L-opcode result-type) pair.
xa_air_rt_fbin_op(Hd) ->
    case (Hd =:= "fadd") of
        true -> ["l.fadd", "f64"];
        false -> case (Hd =:= "fsub") of
            true -> ["l.fsub", "f64"];
            false -> case (Hd =:= "fmul") of
                true -> ["l.fmul", "f64"];
                false -> case (Hd =:= "fdiv") of
                    true -> ["l.fdiv", "f64"];
                    false -> case (Hd =:= "f32-add") of
                        true -> ["l.fadd", "f32"];
                        false -> case (Hd =:= "f32-sub") of
                            true -> ["l.fsub", "f32"];
                            false -> case (Hd =:= "f32-mul") of
                                true -> ["l.fmul", "f32"];
                                false -> case (Hd =:= "f32-div") of
                                    true -> ["l.fdiv", "f32"];
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Maps an Alien-S v2 floating-point comparison keyword to its AIR l.fcmp predicate symbol.
xa_air_rt_fcmp_op(Hd) ->
    case (Hd =:= "f==") of
        true -> "oeq";
        false -> case (Hd =:= "f!=") of
            true -> "une";
            false -> case (Hd =:= "f<") of
                true -> "olt";
                false -> case (Hd =:= "f<=") of
                    true -> "ole";
                    false -> case (Hd =:= "f>") of
                        true -> "ogt";
                        false -> case (Hd =:= "f>=") of
                            true -> "oge";
                            false -> case (Hd =:= "f-ord") of
                                true -> "ord";
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Resolves an ISA string, canonical target triple, or target descriptor to its ordered (impl ...) fallback chain.
%% Legacy ISA strings ("x86-64", "aarch64") prepend "static" so zero-libc --out-elf builds emit zero external C calls.
xa_air_rt_target_chain(Target) ->
    case ((is_list(Target) andalso Target =/= []) andalso (xa_list_len(Target) >= 8)) of
        true -> xa_tgt_impl_chain(Target);
        false -> case (Target =:= "x86-64") of
            true -> ["static", "x86-64-linux", "linux-glibc", "linux", "linux-kernel", "x86-64", "portable"];
            false -> case (Target =:= "aarch64") of
                true -> ["static", "aarch64-linux", "linux-glibc", "linux", "linux-kernel", "aarch64", "portable"];
                false -> case is_list(Target) of
                    true -> Td = xa_tgt_lookup(Target),
                    case (not (Td =:= nil orelse Td =:= [])) of
                        true -> xa_tgt_impl_chain(Td);
                        false -> [Target, "portable"]
                    end;
                    false -> ["portable"]
                end
            end
        end
    end.

%% Reports whether a target string or descriptor belongs to the Apple (Darwin/iOS) target family.
xa_air_rt_target_apple_p(Target) ->
    (not al_null(xa_air_rt_in_list_p("apple", xa_air_rt_target_chain(Target)))).

%% Reports whether a target string or descriptor belongs to the Windows target family.
xa_air_rt_target_windows_p(Target) ->
    (not al_null(xa_air_rt_in_list_p("windows", xa_air_rt_target_chain(Target)))).

%% Reports whether a target lowers Linux (sys ...) forms through PAL bridge routines (Apple or Windows).
xa_air_rt_target_pal_sys_p(Target) ->
    case xa_air_rt_target_apple_p(Target) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_rt_target_windows_p(Target)
    end.

%% Maps a Linux syscall name to its PAL compatibility bridge routine when lowering for Apple or Windows.
xa_air_rt_sys_pal_name(Sname) ->
    case (Sname =:= "mmap") of
        true -> "rt_pal_sys_mmap";
        false -> case (Sname =:= "munmap") of
            true -> "rt_pal_munmap";
            false -> case (Sname =:= "mprotect") of
                true -> "rt_pal_mprotect";
                false -> case (Sname =:= "madvise") of
                    true -> "rt_pal_madvise";
                    false -> case (Sname =:= "close") of
                        true -> "rt_pal_close";
                        false -> case (Sname =:= "read") of
                            true -> "rt_pal_read";
                            false -> case (Sname =:= "write") of
                                true -> "rt_pal_write";
                                false -> case (Sname =:= "openat") of
                                    true -> "rt_pal_sys_openat";
                                    false -> case (Sname =:= "exit_group") of
                                        true -> "rt_pal_exit";
                                        false -> case (Sname =:= "sched_yield") of
                                            true -> "rt_pal_sched_yield";
                                            false -> case (Sname =:= "gettid") of
                                                true -> "rt_pal_tid";
                                                false -> case (Sname =:= "getrandom") of
                                                    true -> "rt_pal_sys_getrandom";
                                                    false -> case (Sname =:= "clock_gettime") of
                                                        true -> "rt_pal_sys_clock_gettime";
                                                        false -> case (Sname =:= "nanosleep") of
                                                            true -> "rt_pal_sys_nanosleep";
                                                            false -> case (Sname =:= "futex") of
                                                                true -> "rt_pal_sys_futex";
                                                                false -> case (Sname =:= "fcntl") of
                                                                    true -> "rt_pal_sys_fcntl";
                                                                    false -> case (Sname =:= "socket") of
                                                                        true -> "rt_pal_socket";
                                                                        false -> case (Sname =:= "bind") of
                                                                            true -> "rt_pal_bind";
                                                                            false -> case (Sname =:= "listen") of
                                                                                true -> "rt_pal_listen";
                                                                                false -> case (Sname =:= "accept4") of
                                                                                    true -> "rt_pal_sys_accept4";
                                                                                    false -> case (Sname =:= "connect") of
                                                                                        true -> "rt_pal_connect";
                                                                                        false -> case (Sname =:= "sendto") of
                                                                                            true -> "rt_pal_sendto";
                                                                                            false -> case (Sname =:= "recvfrom") of
                                                                                                true -> "rt_pal_recvfrom";
                                                                                                false -> case (Sname =:= "setsockopt") of
                                                                                                    true -> "rt_pal_setsockopt";
                                                                                                    false -> case (Sname =:= "shutdown") of
                                                                                                        true -> "rt_pal_shutdown";
                                                                                                        false -> case (Sname =:= "ppoll") of
                                                                                                            true -> "rt_pal_sys_ppoll";
                                                                                                            false -> case (Sname =:= "pipe2") of
                                                                                                                true -> "rt_pal_sys_pipe2";
                                                                                                                false -> case (Sname =:= "mkdirat") of
                                                                                                                    true -> "rt_pal_sys_mkdirat";
                                                                                                                    false -> case (Sname =:= "unlinkat") of
                                                                                                                        true -> "rt_pal_sys_unlinkat";
                                                                                                                        false -> case (Sname =:= "renameat") of
                                                                                                                            true -> "rt_pal_sys_renameat";
                                                                                                                            false -> case (Sname =:= "readlinkat") of
                                                                                                                                true -> "rt_pal_sys_readlinkat";
                                                                                                                                false -> case (Sname =:= "getcwd") of
                                                                                                                                    true -> "rt_pal_getcwd";
                                                                                                                                    false -> case (Sname =:= "fchmod") of
                                                                                                                                        true -> "rt_pal_sys_fchmod";
                                                                                                                                        false -> case (Sname =:= "fchmodat") of
                                                                                                                                            true -> "rt_pal_sys_fchmodat";
                                                                                                                                            false -> case (Sname =:= "wait4") of
                                                                                                                                                true -> "rt_pal_sys_wait4";
                                                                                                                                                false -> case (Sname =:= "kill") of
                                                                                                                                                    true -> "rt_pal_sys_kill";
                                                                                                                                                    false -> case (Sname =:= "dup3") of
                                                                                                                                                        true -> "rt_pal_sys_dup3";
                                                                                                                                                        false -> case (Sname =:= "ioctl") of
                                                                                                                                                            true -> "rt_pal_sys_ioctl";
                                                                                                                                                            false -> case (Sname =:= "rt_sigaction") of
                                                                                                                                                                true -> "rt_pal_sys_sigaction";
                                                                                                                                                                false -> case (Sname =:= "prlimit64") of
                                                                                                                                                                    true -> "rt_pal_sys_prlimit64";
                                                                                                                                                                    false -> case (Sname =:= "getrlimit") of
                                                                                                                                                                        true -> "rt_pal_sys_getrlimit";
                                                                                                                                                                        false -> case (Sname =:= "prctl") of
                                                                                                                                                                            true -> "rt_pal_sys_enosys5";
                                                                                                                                                                            false -> case (Sname =:= "seccomp") of
                                                                                                                                                                                true -> "rt_pal_sys_enosys3";
                                                                                                                                                                                false -> case (Sname =:= "close_range") of
                                                                                                                                                                                    true -> "rt_pal_sys_enosys3";
                                                                                                                                                                                    false -> case (Sname =:= "clone") of
                                                                                                                                                                                        true -> "rt_pal_sys_enosys5";
                                                                                                                                                                                        false -> case (Sname =:= "execve") of
                                                                                                                                                                                            true -> "rt_pal_sys_enosys3";
                                                                                                                                                                                            false -> case (Sname =:= "statx") of
                                                                                                                                                                                                true -> "rt_pal_sys_statx";
                                                                                                                                                                                                false -> case (Sname =:= "newfstatat") of
                                                                                                                                                                                                    true -> "rt_pal_sys_fstatat";
                                                                                                                                                                                                    false -> case (Sname =:= "getdents64") of
                                                                                                                                                                                                        true -> "rt_pal_sys_enosys3";
                                                                                                                                                                                                        false -> case (Sname =:= "pread64") of
                                                                                                                                                                                                            true -> "rt_pal_sys_enosys4";
                                                                                                                                                                                                            false -> case (Sname =:= "pwrite64") of
                                                                                                                                                                                                                true -> "rt_pal_sys_enosys4";
                                                                                                                                                                                                                false -> case (Sname =:= "fdatasync") of
                                                                                                                                                                                                                    true -> "rt_pal_sys_enosys1";
                                                                                                                                                                                                                    false -> case (Sname =:= "ftruncate") of
                                                                                                                                                                                                                        true -> "rt_pal_sys_enosys2";
                                                                                                                                                                                                                        false -> case (Sname =:= "fallocate") of
                                                                                                                                                                                                                            true -> "rt_pal_sys_enosys4";
                                                                                                                                                                                                                            false -> case (Sname =:= "fsync") of
                                                                                                                                                                                                                                true -> "rt_pal_sys_enosys1";
                                                                                                                                                                                                                                false -> case (Sname =:= "flock") of
                                                                                                                                                                                                                                    true -> "rt_pal_sys_enosys2";
                                                                                                                                                                                                                                    false -> case (Sname =:= "io_uring_setup") of
                                                                                                                                                                                                                                        true -> "rt_pal_sys_enosys2";
                                                                                                                                                                                                                                        false -> case (Sname =:= "io_uring_enter") of
                                                                                                                                                                                                                                            true -> "rt_pal_sys_enosys6";
                                                                                                                                                                                                                                            false -> "rt_pal_sys_enosys0"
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
                        end
                    end
                end
            end
        end
    end.

%% Compatibility alias mapping a Linux syscall name to its PAL bridge routine on Apple or Windows targets.
xa_air_rt_apple_sys_pal_name(Sname) ->
    xa_air_rt_sys_pal_name(Sname).

%% Searches (impl ...) arms for the exact key string and returns its body list or nil.
xa_air_rt_find_impl_arm(Arms, Key) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> nil;
        false ->
            A = al_car(Arms),
            K = case (is_list(A) andalso A =/= []) of
                true -> xa_air_rt_kw_str(al_car(A));
                false -> nil
            end,
            case (K =:= Key) of
                true -> al_cdr(A);
                false -> xa_air_rt_find_impl_arm(al_cdr(Arms), Key)
            end
    end.

%% Walks an ordered target-chain list, returning the first matching (impl ...) arm body or nil.
xa_air_rt_pick_impl_chain(Arms, Chain) ->
    case (Chain =:= nil orelse Chain =:= []) of
        true -> nil;
        false ->
            Hit = xa_air_rt_find_impl_arm(Arms, al_car(Chain)),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xa_air_rt_pick_impl_chain(Arms, al_cdr(Chain))
            end
    end.

%% Selects the highest-priority matching target arm from an (impl ...) form using the target's impl-chain.
xa_air_rt_pick_impl(Arms, Target) ->
    xa_air_rt_pick_impl_chain(Arms, xa_air_rt_target_chain(Target)).

%% Snapshots the current SSA operand for each listed slot ID to form branch/jump block arguments.
xa_air_rt_sids_ops(Sids, Svals, Acc) ->
    case (Sids =:= nil orelse Sids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sid = al_car(Sids),
            H = xa_sb_get(Sid, Svals),
            xa_air_rt_sids_ops(
                al_cdr(Sids),
                Svals,
                al_cons(case (H =:= nil orelse H =:= []) of
                    true -> ['imm-i', 0];
                    false -> al_cdr(H)
                end, Acc)
            )
    end.

%% Finds active slot IDs whose SSA operands differ between two branches and therefore need join parameters.
xa_air_rt_diff_sids_loop(Sids, V1, V2, Acc) ->
    case (Sids =:= nil orelse Sids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sid = al_car(Sids),
            H1 = xa_sb_get(Sid, V1),
            H2 = xa_sb_get(Sid, V2),
            O1 = case (H1 =:= nil orelse H1 =:= []) of
                true -> nil;
                false -> al_cdr(H1)
            end,
            O2 = case (H2 =:= nil orelse H2 =:= []) of
                true -> nil;
                false -> al_cdr(H2)
            end,
            xa_air_rt_diff_sids_loop(
                al_cdr(Sids),
                V1,
                V2,
                case (O1 =:= O2) of
                    true -> Acc;
                    false -> al_cons(Sid, Acc)
                end
            )
    end.

%% Creates fresh SSA block parameters for mutated slots and returns the updated slot-to-operand map.
xa_air_rt_mk_blk_params(Sids, Pfx, Stys, St, ParamsAcc, ValsMap) ->
    case (Sids =:= nil orelse Sids =:= []) of
        true -> [lists:reverse(ParamsAcc), ValsMap, St];
        false ->
            Sid = al_car(Sids),
            Ty = al_cdr(xa_sb_get(Sid, Stys)),
            Vr = xa_air_rt_fresh_val(Pfx, St),
            Vn = al_car(Vr),
            St1 = al_cdr(Vr),
            xa_air_rt_mk_blk_params(
                al_cdr(Sids),
                Pfx,
                Stys,
                St1,
                al_cons([Vn, Ty, nil], ParamsAcc),
                xa_sb_put(Sid, [var, Vn], ValsMap)
            )
    end.

%% Backpatches a branch's placeholder "__pending__" jump terminator once the join block and phi args are known.
xa_air_rt_patch_last_jump(Fblks, TargetBid, JblkName, Args) ->
    xa_air_rt_patch_fblks_loop(Fblks, TargetBid, JblkName, Args, nil).

%% Searches closed blocks for a specific predecessor block and replaces its terminator with a finalized jump.
xa_air_rt_patch_fblks_loop(Fblks, TargetBname, JblkName, Args, Acc) ->
    case (Fblks =:= nil orelse Fblks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fb = al_car(Fblks),
            case (al_nth(0, Fb) =:= TargetBname) of
                true ->
                    Nfb = [
                        al_nth(0, Fb),
                        al_nth(1, Fb),
                        al_nth(2, Fb),
                        xa_air_mk_term("jump", [['blk-ref', JblkName, Args]], nil, nil),
                        al_nth(4, Fb)
                    ],
                    xa_rev_prepend(Acc, al_cons(Nfb, al_cdr(Fblks)));
                false -> xa_air_rt_patch_fblks_loop(al_cdr(Fblks), TargetBname, JblkName, Args, al_cons(Fb, Acc))
            end
    end.

%% Closes the current open block with an unconditional jump carrying block arguments.
xa_air_rt_close_with_jump(Bname, Args, St) ->
    xa_air_rt_close_blk(xa_air_mk_term("jump", [['blk-ref', Bname, Args]], nil, nil), St).

%% Distinguishes integer literals from f64 constants during condition and memory-address folding.
xa_air_rt_int_lit_p(X) ->
    (is_number(X) andalso (not is_float(X))).

%% Detects statically true integer `==`/`!=` literal comparisons so `while` and `step-cond` can elide dead tests.
xa_air_rt_const_true_p(Form) ->
    case ((is_list(Form) andalso Form =/= []) andalso
        al_truthy(xa_air_proper_list_p(Form)) andalso
        (xa_list_len(Form) =:= 3) andalso
        al_truthy(xa_air_rt_int_lit_p(al_nth(1, Form))) andalso
        al_truthy(xa_air_rt_int_lit_p(al_nth(2, Form)))) of
        true ->
            Hd = xa_air_rt_kw_str(al_car(Form)),
            (((Hd =:= "==") andalso (al_nth(1, Form) == al_nth(2, Form))) orelse
                ((Hd =:= "!=") andalso (not (al_nth(1, Form) == al_nth(2, Form)))));
        false -> nil
    end.

%% Recognizes expressions guaranteed to yield an AIR `b1` value for direct short-circuit branching and `select`-to-`zext` lowering.
xa_air_rt_b1_expr_p(Form) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso al_truthy(xa_air_proper_list_p(Form)))) of
        true -> nil;
        false ->
            Hd = xa_air_rt_kw_str(al_car(Form)),
            case (not al_null(xa_air_rt_cmp_op(Hd))) of
                true -> true;
                false -> case (not al_null(xa_air_rt_fcmp_op(Hd))) of
                    true -> true;
                    false -> case (Hd =:= "not") of
                        true -> true;
                        false -> case ((Hd =:= "and") orelse (Hd =:= "or")) of
                            true -> case al_null(al_cdr(Form)) of
                                true -> true;
                                false -> xa_air_rt_b1_expr_p(al_nth(1, Form))
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Scans a loop body worklist (skipping nested `while`s and picking the active `impl` branch) to detect
%% whether any `break` exits the enclosing loop.
xa_air_rt_scan_break_loop(Wl, Target) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false ->
            F = al_car(Wl),
            Rest = al_cdr(Wl),
            case (not ((is_list(F) andalso F =/= []) andalso al_truthy(xa_air_proper_list_p(F)))) of
                true -> xa_air_rt_scan_break_loop(Rest, Target);
                false ->
                    Hd = xa_air_rt_kw_str(al_car(F)),
                    case (Hd =:= "break") of
                        true -> true;
                        false -> case (Hd =:= "while") of
                            true -> xa_air_rt_scan_break_loop(Rest, Target);
                            false -> case (Hd =:= "progn") of
                                true -> xa_air_rt_scan_break_loop(xa_append_fast(al_cdr(F), Rest), Target);
                                false -> case ((Hd =:= "let") orelse (Hd =:= "let*")) of
                                    true -> xa_air_rt_scan_break_loop(xa_append_fast(al_cdr(al_cdr(F)), Rest), Target);
                                    false -> case (Hd =:= "let-mv") of
                                        true -> xa_air_rt_scan_break_loop(xa_append_fast(al_cdr(al_cdr(al_cdr(F))), Rest), Target);
                                        false -> case (Hd =:= "if") of
                                            true -> Wl1 = case (xa_list_len(F) >= 4) of
                                                true -> al_cons(al_nth(3, F), Rest);
                                                false -> Rest
                                            end,
                                            xa_air_rt_scan_break_loop(al_cons(al_nth(2, F), Wl1), Target);
                                            false -> case ((Hd =:= "when") orelse (Hd =:= "unless")) of
                                                true -> xa_air_rt_scan_break_loop(xa_append_fast(al_cdr(al_cdr(F)), Rest), Target);
                                                false -> case (Hd =:= "impl") of
                                                    true -> Br = xa_air_rt_pick_impl(al_cdr(F), Target),
                                                    case (Br =:= nil orelse Br =:= []) of
                                                        true -> xa_air_rt_scan_break_loop(Rest, Target);
                                                        false -> xa_air_rt_scan_break_loop(xa_append_fast(Br, Rest), Target)
                                                    end;
                                                    false -> xa_air_rt_scan_break_loop(Rest, Target)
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

%% Guards folded memory displacements within +/-1 MiB so combined offsets stay safely within native addressing-mode limits.
xa_air_rt_disp_ok_p(D) ->
    ((D >= -1048576) andalso (D =< 1048576)).

%% Peels constant integer offsets out of nested `+`/`-` chains into a `(residual . disp)` pair whenever
%% the accumulated displacement stays in range.
xa_air_rt_peel_i64_const(Expr, Acc) ->
    case ((is_list(Expr) andalso Expr =/= []) andalso
        al_truthy(xa_air_proper_list_p(Expr)) andalso
        (xa_list_len(Expr) =:= 3)) of
        true ->
            Hd = xa_air_rt_kw_str(al_car(Expr)),
            A = al_nth(1, Expr),
            B = al_nth(2, Expr),
            case ((Hd =:= "+") andalso
                al_truthy(xa_air_rt_int_lit_p(B)) andalso
                al_truthy(xa_air_rt_disp_ok_p((Acc + B)))) of
                true -> xa_air_rt_peel_i64_const(A, (Acc + B));
                false -> case ((Hd =:= "+") andalso
                    al_truthy(xa_air_rt_int_lit_p(A)) andalso
                    al_truthy(xa_air_rt_disp_ok_p((Acc + A)))) of
                    true -> xa_air_rt_peel_i64_const(B, (Acc + A));
                    false -> case ((Hd =:= "-") andalso
                        al_truthy(xa_air_rt_int_lit_p(B)) andalso
                        al_truthy(xa_air_rt_disp_ok_p((Acc - B)))) of
                        true -> xa_air_rt_peel_i64_const(A, (Acc - B));
                        false -> al_cons(Expr, Acc)
                    end
                end
            end;
        false -> al_cons(Expr, Acc)
    end.

%% Extracts a constant byte displacement from `i64->ptr` (canceling `val->i64` round-trips) or constant `ptr+`
%% bases, returning `(base . disp)`.
xa_air_rt_peel_base(BaseForm) ->
    case ((is_list(BaseForm) andalso BaseForm =/= []) andalso al_truthy(xa_air_proper_list_p(BaseForm))) of
        true ->
            Hd = xa_air_rt_kw_str(al_car(BaseForm)),
            N = xa_list_len(BaseForm),
            case ((Hd =:= "i64->ptr") andalso (N =:= 2)) of
                true -> Pr = xa_air_rt_peel_i64_const(al_nth(1, BaseForm), 0),
                E0 = al_car(Pr),
                K0 = al_cdr(Pr),
                case ((is_list(E0) andalso E0 =/= []) andalso
                    al_truthy(xa_air_proper_list_p(E0)) andalso
                    (xa_list_len(E0) =:= 2) andalso
                    (xa_air_rt_kw_str(al_car(E0)) =:= "val->i64")) of
                    true -> al_cons(al_nth(1, E0), K0);
                    false -> case (K0 == 0) of
                        true -> al_cons(BaseForm, 0);
                        false -> al_cons(['i64->ptr', E0], K0)
                    end
                end;
                false -> case ((Hd =:= "ptr+") andalso
                    (N =:= 3) andalso
                    al_truthy(xa_air_rt_int_lit_p(al_nth(2, BaseForm))) andalso
                    al_truthy(xa_air_rt_disp_ok_p(al_nth(2, BaseForm)))) of
                    true -> al_cons(al_nth(1, BaseForm), al_nth(2, BaseForm));
                    false -> al_cons(BaseForm, 0)
                end
            end;
        false -> al_cons(BaseForm, 0)
    end.

%% Matches scaled-index expressions (`*` by scale, or `shl` by 2/3 for scale 4/8) and returns the unscaled
%% index expression or `nil` for SIB folding.
xa_air_rt_match_scaled(Expr, Scale) ->
    case ((is_list(Expr) andalso Expr =/= []) andalso
        al_truthy(xa_air_proper_list_p(Expr)) andalso
        (xa_list_len(Expr) =:= 3)) of
        true ->
            Hd = xa_air_rt_kw_str(al_car(Expr)),
            A = al_nth(1, Expr),
            B = al_nth(2, Expr),
            case ((Hd =:= "*") andalso al_truthy(xa_air_rt_int_lit_p(B)) andalso (B == Scale)) of
                true -> A;
                false -> case ((Hd =:= "*") andalso al_truthy(xa_air_rt_int_lit_p(A)) andalso (A == Scale)) of
                    true -> B;
                    false -> case ((Hd =:= "shl") andalso (Scale == 8) andalso al_truthy(xa_air_rt_int_lit_p(B)) andalso (B == 3)) of
                        true -> A;
                        false -> case ((Hd =:= "shl") andalso (Scale == 4) andalso al_truthy(xa_air_rt_int_lit_p(B)) andalso (B == 2)) of
                            true -> A;
                            false -> nil
                        end
                    end
                end
            end;
        false -> nil
    end.

%% Maps an AIR memory element type to its native SIB index scale (8, 4, 1) or 0 when indexed addressing is unsupported.
xa_air_rt_native_sib_scale(Mty) ->
    case ((Mty =:= "i64") orelse (Mty =:= "val") orelse (Mty =:= "ptr")) of
        true -> 8;
        false -> case (Mty =:= "i32") of
            true -> 4;
            false -> case (Mty =:= "i8") of
                true -> 1;
                false -> 0
            end
        end
    end.

%% Returns either (list 'load base-form off-form) or (list 'loadx base-form idx-form scale disp)
xa_air_rt_fold_mem(Mty, BaseForm, OffForm) ->
    Bp = xa_air_rt_peel_base(BaseForm),
    B0 = al_car(Bp),
    K0 = al_cdr(Bp),
    Op = xa_air_rt_peel_i64_const(OffForm, 0),
    O0 = al_car(Op),
    K1 = al_cdr(Op),
    Tot = (K0 + K1),
    Sc = xa_air_rt_native_sib_scale(Mty),
    case (al_truthy(xa_air_rt_int_lit_p(O0)) andalso al_truthy(xa_air_rt_disp_ok_p((O0 + Tot)))) of
        true -> Cdisp = (O0 + Tot),
        case ((Sc > 0) andalso
            (is_list(B0) andalso B0 =/= []) andalso
            al_truthy(xa_air_proper_list_p(B0)) andalso
            (xa_list_len(B0) =:= 2) andalso
            (xa_air_rt_kw_str(al_car(B0)) =:= "i64->ptr") andalso
            al_pairp(al_nth(1, B0)) andalso
            al_truthy(xa_air_proper_list_p(al_nth(1, B0))) andalso
            (xa_list_len(al_nth(1, B0)) =:= 3) andalso
            (xa_air_rt_kw_str(al_car(al_nth(1, B0))) =:= "+")) of
            true ->
                A1 = al_nth(1, al_nth(1, B0)),
                A2 = al_nth(2, al_nth(1, B0)),
                Idx2 = case (Sc == 1) of
                    true -> A2;
                    false -> xa_air_rt_match_scaled(A2, Sc)
                end,
                Idx1 = case (not (Idx2 =:= nil orelse Idx2 =:= [])) of
                    true -> nil;
                    false -> case (Sc == 1) of
                        true -> nil;
                        false -> xa_air_rt_match_scaled(A1, Sc)
                    end
                end,
                case (not (Idx2 =:= nil orelse Idx2 =:= [])) of
                    true -> Bp2 = xa_air_rt_peel_base(['i64->ptr', A1]),
                    case al_truthy(xa_air_rt_disp_ok_p((Cdisp + al_cdr(Bp2)))) of
                        true -> [loadx, al_car(Bp2), Idx2, Sc, (Cdisp + al_cdr(Bp2))];
                        false -> [load, B0, Cdisp]
                    end;
                    false -> case ((not (Idx1 =:= nil orelse Idx1 =:= [])) andalso is_atom(A2)) of
                        true -> Bp2_1 = xa_air_rt_peel_base(['i64->ptr', A2]),
                        case al_truthy(xa_air_rt_disp_ok_p((Cdisp + al_cdr(Bp2_1)))) of
                            true -> [loadx, al_car(Bp2_1), Idx1, Sc, (Cdisp + al_cdr(Bp2_1))];
                            false -> [load, B0, Cdisp]
                        end;
                        false -> [load, B0, Cdisp]
                    end
                end;
            false -> [load, B0, Cdisp]
        end;
        false -> case ((Sc > 1) andalso al_truthy(xa_air_rt_disp_ok_p(Tot))) of
            true -> Idx = xa_air_rt_match_scaled(O0, Sc),
            case (not (Idx =:= nil orelse Idx =:= [])) of
                true -> [loadx, B0, Idx, Sc, Tot];
                false -> case (K0 == 0) of
                    true -> [load, B0, OffForm];
                    false -> [load, B0, ['+', OffForm, K0]]
                end
            end;
            false -> case ((Sc == 1) andalso al_truthy(xa_air_rt_disp_ok_p(Tot))) of
                true -> [loadx, B0, O0, 1, Tot];
                false -> case (K0 == 0) of
                    true -> [load, B0, OffForm];
                    false -> [load, BaseForm, OffForm]
                end
            end
        end
    end.

%% Lowers boolean conditions directly into CFG branches (inverting `not`, short-circuiting `b1` `and`/`or`,
%% and eliding constant-true tests) before falling back to value evaluation.
xa_air_rt_step_cond(CondE, Tb, Targs, Fb, Fargs, Kstk, St) ->
    case al_truthy(xa_air_rt_const_true_p(CondE)) of
        true -> xa_air_rt_apply_k_unit(Kstk, xa_air_rt_close_with_jump(Tb, Targs, St));
        false -> case ((is_list(CondE) andalso CondE =/= []) andalso al_truthy(xa_air_proper_list_p(CondE))) of
            true -> Hd = xa_air_rt_kw_str(al_car(CondE)),
            N = xa_list_len(CondE),
            case ((Hd =:= "not") andalso (N =:= 2)) of
                true -> xa_air_rt_step_cond(al_nth(1, CondE), Fb, Fargs, Tb, Targs, Kstk, St);
                false -> case ((Hd =:= "and") andalso (N =:= 1)) of
                    true -> xa_air_rt_apply_k_unit(Kstk, xa_air_rt_close_with_jump(Tb, Targs, St));
                    false -> case ((Hd =:= "and") andalso (N =:= 2)) of
                        true -> xa_air_rt_step_cond(al_nth(1, CondE), Tb, Targs, Fb, Fargs, Kstk, St);
                        false -> case ((Hd =:= "and") andalso (N >= 3) andalso al_truthy(xa_air_rt_b1_expr_p(al_nth(1, CondE)))) of
                            true -> Brm = xa_air_rt_fresh_blk("ca_", St),
                            Mid = al_car(Brm),
                            RestE = case (N =:= 3) of
                                true -> al_nth(2, CondE);
                                false -> al_cons('and', al_cdr(al_cdr(CondE)))
                            end,
                            xa_air_rt_step_cond(
                                al_nth(1, CondE),
                                Mid,
                                nil,
                                Fb,
                                Fargs,
                                al_cons(['k-cond-next', Mid, RestE, Tb, Targs, Fb, Fargs], Kstk),
                                al_cdr(Brm)
                            );
                            false -> case ((Hd =:= "or") andalso (N =:= 1)) of
                                true -> xa_air_rt_apply_k_unit(Kstk, xa_air_rt_close_with_jump(Fb, Fargs, St));
                                false -> case ((Hd =:= "or") andalso (N =:= 2)) of
                                    true -> xa_air_rt_step_cond(al_nth(1, CondE), Tb, Targs, Fb, Fargs, Kstk, St);
                                    false -> case ((Hd =:= "or") andalso (N >= 3) andalso al_truthy(xa_air_rt_b1_expr_p(al_nth(1, CondE)))) of
                                        true -> Brm_1 = xa_air_rt_fresh_blk("co_", St),
                                        Mid_1 = al_car(Brm_1),
                                        RestE_1 = case (N =:= 3) of
                                            true -> al_nth(2, CondE);
                                            false -> al_cons('or', al_cdr(al_cdr(CondE)))
                                        end,
                                        xa_air_rt_step_cond(
                                            al_nth(1, CondE),
                                            Tb,
                                            Targs,
                                            Mid_1,
                                            nil,
                                            al_cons(['k-cond-next', Mid_1, RestE_1, Tb, Targs, Fb, Fargs], Kstk),
                                            al_cdr(Brm_1)
                                        );
                                        false -> xa_air_rt_step([expr, CondE], al_cons(['k-br-cond', Tb, Targs, Fb, Fargs], Kstk), St)
                                    end
                                end
                            end
                        end
                    end
                end
            end;
            false -> xa_air_rt_step([expr, CondE], al_cons(['k-br-cond', Tb, Targs, Fb, Fargs], Kstk), St)
        end
    end.

%% Resolves a thread-context (TC) slot's AIR type ("val" for GC-traced slots, "i64" for raw slots).
xa_air_rt_tc_slot_ty(Sname) ->
    Info = xa_air_tc_slot_info(Sname),
    case (Info =:= nil orelse Info =:= []) of
        true -> error(("xa-air-rt: unknown TC slot " ++ Sname));
        false -> case al_truthy(al_nth(1, Info)) of
            true -> "val";
            false -> "i64"
        end
    end.

%% Looks up a lexical variable's current SSA operand and AIR type, erroring if unbound.
xa_air_rt_eval_var(Nm, St) ->
    Key = case is_list(Nm) of
        true -> Nm;
        false -> format_sexp(Nm)
    end,
    H = xa_sb_get(Key, xa_air_rt_st_env(St)),
    Sid = case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_cdr(H)
    end,
    case (Sid =:= nil orelse Sid =:= []) of
        true -> error(("xa-air-rt: unbound variable " ++ Key));
        false ->
            Vop = al_cdr(xa_sb_get(Sid, xa_air_rt_st_svals(St))),
            Ty = al_cdr(xa_sb_get(Sid, xa_air_rt_st_stys(St))),
            al_cons(Vop, Ty)
    end.

%% Parses (let-mv ((name ty) ...) ...) multi-value result bindings into (name . ty) pairs.
xa_air_rt_parse_mv_bindings(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso (xa_list_len(B) =:= 2))) of
                true -> error("xa-air-rt: let-mv binding must be (name ty)");
                false ->
                    Nm = xa_air_ident_str(al_nth(0, B)),
                    Ty = xa_air_rt_parse_ty(al_nth(1, B)),
                    case (not is_list(Nm)) of
                        true -> error("xa-air-rt: let-mv binding name must be identifier");
                        false -> xa_air_rt_parse_mv_bindings(al_cdr(Bs), al_cons(al_cons(Nm, Ty), Acc))
                    end
            end
    end.

%% Allocates fresh SSA destination names for a multi-value instruction (ovf arithmetic, CAS, multi-ret call).
xa_air_rt_fresh_mv_dsts(Bs, Pfx, St, DstsRev, VarsRev) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> [lists:reverse(DstsRev), lists:reverse(VarsRev), St];
        false ->
            B = al_car(Bs),
            Nm = al_car(B),
            Ty = al_cdr(B),
            Vr = xa_air_rt_fresh_val(Pfx, St),
            Vn = al_car(Vr),
            xa_air_rt_fresh_mv_dsts(
                al_cdr(Bs),
                Pfx,
                al_cdr(Vr),
                al_cons([Vn, Ty], DstsRev),
                al_cons([Nm, Ty, [var, Vn]], VarsRev)
            )
    end.

%% Emits branchless 64-bit SWAR Hamming weight using pure integer ALU ops (ISR-safe, zero CPUID/FP/SIMD).
xa_air_rt_emit_popcnt_swar(Op, St) ->
    S1 = xa_air_rt_emit1("ps_", "i64", "l.shr", [Op, ['imm-i', 1]], St),
    M1 = xa_air_rt_emit1(
        "ps_",
        "i64",
        "l.and",
        [al_car(al_car(S1)), ['imm-i', 6148914691236517205]],
        al_cdr(S1)
    ),
    X1 = xa_air_rt_emit1("ps_", "i64", "l.sub", [Op, al_car(al_car(M1))], al_cdr(M1)),
    A2 = xa_air_rt_emit1(
        "ps_",
        "i64",
        "l.and",
        [al_car(al_car(X1)), ['imm-i', 3689348814741910323]],
        al_cdr(X1)
    ),
    S2 = xa_air_rt_emit1("ps_", "i64", "l.shr", [al_car(al_car(X1)), ['imm-i', 2]], al_cdr(A2)),
    B2 = xa_air_rt_emit1(
        "ps_",
        "i64",
        "l.and",
        [al_car(al_car(S2)), ['imm-i', 3689348814741910323]],
        al_cdr(S2)
    ),
    X2 = xa_air_rt_emit1("ps_", "i64", "l.add", [al_car(al_car(A2)), al_car(al_car(B2))], al_cdr(B2)),
    S3 = xa_air_rt_emit1("ps_", "i64", "l.shr", [al_car(al_car(X2)), ['imm-i', 4]], al_cdr(X2)),
    A3 = xa_air_rt_emit1("ps_", "i64", "l.add", [al_car(al_car(X2)), al_car(al_car(S3))], al_cdr(S3)),
    X3 = xa_air_rt_emit1(
        "ps_",
        "i64",
        "l.and",
        [al_car(al_car(A3)), ['imm-i', 1085102592571150095]],
        al_cdr(A3)
    ),
    P4 = xa_air_rt_emit1(
        "ps_",
        "i64",
        "l.mul",
        [al_car(al_car(X3)), ['imm-i', 72340172838076673]],
        al_cdr(X3)
    ),
    xa_air_rt_emit1("ps_", "i64", "l.shr", [al_car(al_car(P4)), ['imm-i', 56]], al_cdr(P4)).

%% Emits the AIR-L instruction for a unary Alien-S v2 operator (casts, bitops, float converts, boolean not).
xa_air_rt_apply_unop(Hd, PairOp, St) ->
    Op = al_car(PairOp),
    case (Hd =:= "val->i64") of
        true -> xa_air_rt_emit1("vb_", "i64", "l.val.bits", [Op], St);
        false -> case (Hd =:= "i64->val") of
            true -> xa_air_rt_emit1("iv_", "val", "l.val.from.i64", [Op], St);
            false -> case (Hd =:= "ptr->i64") of
                true -> xa_air_rt_emit1("pi_", "i64", "l.ptr.to.i64", [Op], St);
                false -> case (Hd =:= "i64->ptr") of
                    true -> xa_air_rt_emit1("ip_", "ptr", "l.i64.to.ptr", [Op], St);
                    false -> case (Hd =:= "fix-word") of
                        true -> xa_air_rt_emit1("fx_", "val", "l.fix.word", [Op], St);
                        false -> case (Hd =:= "neg") of
                            true -> xa_air_rt_emit1("ng_", "i64", "l.neg", [Op], St);
                            false -> case (Hd =:= "fsqrt") of
                                true -> xa_air_rt_emit1("sq_", "f64", "l.fsqrt", [Op], St);
                                false -> case (Hd =:= "ffloor") of
                                    true -> xa_air_rt_emit1("fl_", "f64", "l.ffloor", [Op], St);
                                    false -> case (Hd =:= "fceil") of
                                        true -> xa_air_rt_emit1("cl_", "f64", "l.fceil", [Op], St);
                                        false -> case (Hd =:= "ftrunc") of
                                            true -> xa_air_rt_emit1("tr_", "f64", "l.ftrunc", [Op], St);
                                            false -> case (Hd =:= "i64->f64") of
                                                true -> xa_air_rt_emit1("cf_", "f64", "l.cvt.f64.i64", [Op], St);
                                                false -> case (Hd =:= "f64->i64") of
                                                    true -> xa_air_rt_emit1("ci_", "i64", "l.cvt.i64.f64", [Op], St);
                                                    false -> case (Hd =:= "f32->f64") of
                                                        true -> xa_air_rt_emit1("cf_", "f64", "l.cvt.f64.f32", [Op], St);
                                                        false -> case (Hd =:= "f64->f32") of
                                                            true -> xa_air_rt_emit1("cf_", "f32", "l.cvt.f32.f64", [Op], St);
                                                            false -> case (Hd =:= "popcnt") of
                                                                true -> xa_air_rt_emit1("pc_", "i64", "l.popcnt", [Op], St);
                                                                false -> case (Hd =:= "popcnt-swar") of
                                                                    true -> xa_air_rt_emit_popcnt_swar(Op, St);
                                                                    false -> case (Hd =:= "clz") of
                                                                        true -> xa_air_rt_emit1("lz_", "i64", "l.clz", [Op], St);
                                                                        false -> case (Hd =:= "ctz") of
                                                                            true -> xa_air_rt_emit1("tz_", "i64", "l.ctz", [Op], St);
                                                                            false -> case (Hd =:= "bswap32") of
                                                                                true -> xa_air_rt_emit1("bs_", "i32", "l.bswap", [Op], St);
                                                                                false -> case (Hd =:= "bswap64") of
                                                                                    true -> xa_air_rt_emit1("bs_", "i64", "l.bswap", [Op], St);
                                                                                    false -> case (Hd =:= "not") of
                                                                                        true -> R1 = xa_air_rt_emit1("nz_", "i64", "l.zext", [['imm-type', "i64"], Op], St),
                                                                                        xa_air_rt_emit1("nt_", "b1", "l.eq", [al_car(al_car(R1)), ['imm-i', 0]], al_cdr(R1));
                                                                                        false -> error(("xa-air-rt: unknown unary op " ++ Hd))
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

%% Emits `opc a b` (true means out of bounds) in the open block and closes it with a branch to err-ref
%% or a fresh continuation block; returns (continuation-block . st) with the continuation still unopened.
xa_air_rt_s_guard(Opc, A, B, ErrRef, St) ->
    C = xa_air_rt_emit1("ck_", "b1", Opc, [A, B], St),
    Nx = xa_air_rt_fresh_blk("sck_", al_cdr(C)),
    Br = xa_air_mk_term("br", [al_car(al_car(C)), ErrRef, ['blk-ref', al_car(Nx), nil]], nil, nil),
    al_cons(al_car(Nx), xa_air_rt_close_blk(Br, al_cdr(Nx))).

%% Emits guard specs in order: `(opc a b)` traps when true (b may be 'tmp), `("subk" x k)` sets tmp = x - k and
%% `("addk" x k)` sets tmp = x + k.
%% Returns (pending-block . st): pending, when non-nil, is the closed predecessor's unopened continuation.
xa_air_rt_s_guards_loop(Specs, Tmp, ErrRef, Nxt, St) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> al_cons(Nxt, St);
        false ->
            St1 = case (Nxt =:= nil orelse Nxt =:= []) of
                true -> St;
                false -> xa_air_rt_open_blk(Nxt, nil, nil, St)
            end,
            Sp = al_car(Specs),
            case ((al_car(Sp) =:= "subk") orelse (al_car(Sp) =:= "addk")) of
                true ->
                    R = xa_air_rt_emit1(
                        "lm_",
                        "i64",
                        case (al_car(Sp) =:= "subk") of
                            true -> "l.sub";
                            false -> "l.add"
                        end,
                        [al_nth(1, Sp), ['imm-i', al_nth(2, Sp)]],
                        St1
                    ),
                    xa_air_rt_s_guards_loop(al_cdr(Specs), al_car(al_car(R)), ErrRef, nil, al_cdr(R));
                false ->
                    G = xa_air_rt_s_guard(
                        al_car(Sp),
                        al_nth(1, Sp),
                        case (al_nth(2, Sp) =:= tmp) of
                            true -> Tmp;
                            false -> al_nth(2, Sp)
                        end,
                        ErrRef,
                        St1
                    ),
                    xa_air_rt_s_guards_loop(al_cdr(Specs), Tmp, ErrRef, al_car(G), al_cdr(G))
            end
    end.

%% Emits typed Alien-S bounds guards (ending in a guard), one shared cold `trap bounds` block, and
%% opens the in-bounds continuation block.
xa_air_rt_s_guarded(Specs, St) ->
    Chk = case (Specs =:= nil orelse Specs =:= []) of
        true -> error("xa-air-rt: checked access without guards");
        false -> true
    end,
    Err = xa_air_rt_fresh_blk("soob_", St),
    Pc = xa_air_rt_st_pcache(St),
    R = xa_air_rt_s_guards_loop(Specs, nil, ['blk-ref', al_car(Err), nil], nil, al_cdr(Err)),
    _Th1 = xa_air_rt_open_blk(al_car(Err), nil, ["cold"], al_cdr(R)),
    _Th2 = xa_air_rt_close_blk(xa_air_mk_term("trap", [['imm-sym', "bounds"]], nil, nil), _Th1),
    _Th3 = xa_air_rt_open_blk(al_car(R), nil, nil, _Th2),
    xa_air_rt_st_set_pcache_to(Pc, _Th3).

%% Argument-order adapter of xa-air-rt-st-set-pcache for `->>` pipelines.
xa_air_rt_st_set_pcache_to(C, St) ->
    xa_air_rt_st_set_pcache(St, C).

%% Guard specs for a checked access. For span > 1, guard len before computing len - span, unless "range" proves
%% len >= span. The unsigned comparison rejects both negative and too-large indices. "none" keeps no index checks.
%% "bounded" (index proven in a small nonnegative range) needs only `len < idx + span`, which cannot wrap.
xa_air_rt_s_idx_specs(Mode, Len, Idx, Span) ->
    Neg = ["l.lt", Idx, ['imm-i', 0]],
    HasEnd = ((Mode =:= "both") orelse (Mode =:= "end")),
    case ((Span > 1) andalso (Mode =:= "range")) of
        true -> [["subk", Len, Span], ["l.ugt", Idx, tmp]];
        false -> case ((Span > 1) andalso (Mode =:= "bounded") andalso (xa_air_v_op_tag(Idx) =:= 'imm-i')) of
            true -> [["l.lt", Len, ['imm-i', (xa_air_v_op_arg1(Idx) + Span)]]];
            false -> case ((Span > 1) andalso (Mode =:= "bounded")) of
                true -> [["addk", Idx, Span], ["l.lt", Len, tmp]];
                false -> case (not (al_truthy(HasEnd) orelse (Mode =:= "neg") orelse (Mode =:= "none"))) of
                    true -> error(("xa-air-rt: unknown typed Alien-S check mode " ++ al_str(Mode)));
                    false -> case ((Span > 1) andalso al_truthy(HasEnd)) of
                        true -> [["l.lt", Len, ['imm-i', Span]], ["subk", Len, Span], ["l.ugt", Idx, tmp]];
                        false -> case (Mode =:= "none") of
                            true -> nil;
                            false -> case (Span > 1) of
                                true -> [Neg];
                                false -> case (Mode =:= "both") of
                                    true -> [Neg, ["l.ge", Idx, Len]];
                                    false -> case (Mode =:= "end") of
                                        true -> [["l.ge", Idx, Len]];
                                        false -> [Neg]
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Checked byte read for typed Alien-S `at`: emits the index guards mode requires, then zero-extends the byte.
xa_air_rt_s_byte_at(Mode, Ptr, Len, Idx, St) ->
    St1 = xa_air_rt_s_guarded(xa_air_rt_s_idx_specs(Mode, Len, Idx, 1), St),
    Byte = xa_air_rt_emit1("ld_", "i8", "l.load", [['imm-type', "i8"], Ptr, Idx], St1),
    xa_air_rt_emit1("cv_", "i64", "l.zext", [['imm-type', "i64"], al_car(al_car(Byte))], al_cdr(Byte)).

%% Checked little-endian 8-byte read for typed Alien-S `load-u64` (unaligned; both targets are little-endian).
xa_air_rt_s_load_u64(Mode, Ptr, Len, Idx, St) ->
    St1 = xa_air_rt_s_guarded(xa_air_rt_s_idx_specs(Mode, Len, Idx, 8), St),
    xa_air_rt_emit1("ld_", "i64", "l.load", [['imm-type', "i64"], Ptr, Idx], St1).

%% Checked byte store for typed Alien-S `put!`: the index guards mode requires, then a value guard
%% (unsigned val > 255) before truncating and storing i8.
xa_air_rt_s_byte_put(Mode, Ptr, Len, Idx, Val, St) ->
    Specs = xa_append_fast(xa_air_rt_s_idx_specs(Mode, Len, Idx, 1), [["l.ugt", Val, ['imm-i', 255]]]),
    St1 = xa_air_rt_s_guarded(Specs, St),
    Bval = xa_air_rt_emit1("cv_", "i8", "l.trunc", [['imm-type', "i8"], Val], St1),
    xa_air_rt_emit0("l.store", [['imm-type', "i8"], Ptr, Idx, al_car(al_car(Bval))], al_cdr(Bval)).

%% Maps typed Alien-S access byte width (1, 2, 4, or 8) to its AIR-L integer memory type string.
xa_air_rt_s_width_ty(W) ->
    case (W == 1) of
        true -> "i8";
        false -> case (W == 2) of
            true -> "i16";
            false -> case (W == 4) of
                true -> "i32";
                false -> case (W == 8) of
                    true -> "i64";
                    false -> error(("xa-air-rt: unsupported Alien-S width " ++ al_str(W)))
                end
            end
        end
    end.

%% Forms the `(base . offset)` address of a checked access once the base index is validated. A literal base index
%% stays a single displacement; a variable one with a field offset becomes `ptr + idx` plus an immediate offset, so
%% the backend folds the field offset into the memory operand instead of materializing `idx + off` and `ptr + that`.
xa_air_rt_s_addr(Ptr, Idx, Off, St) ->
    case (Off == 0) of
        true -> al_cons(al_cons(Ptr, Idx), St);
        false -> case (xa_air_v_op_tag(Idx) =:= 'imm-i') of
            true -> al_cons([Ptr | ['imm-i', xa_air_opt_i64_wrap((xa_air_v_op_arg1(Idx) + Off))]], St);
            false -> Key = (al_str(Ptr) ++ (" " ++ al_str(Idx))),
            Pc = xa_air_rt_st_pcache(St),
            Hit = case ((xa_air_v_op_tag(Ptr) =:= var) andalso (xa_air_v_op_tag(Idx) =:= var)) of
                true -> assoc(Key, Pc);
                false -> nil
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> al_cons([al_cdr(Hit) | ['imm-i', Off]], St);
                false ->
                    R = xa_air_rt_emit1("pa_", "ptr", "l.ptr.add", [Ptr, Idx], St),
                    al_cons([al_car(al_car(R)) | ['imm-i', Off]], xa_air_rt_st_set_pcache(al_cdr(R), al_cons(al_cons(Key, al_car(al_car(R))), Pc)))
            end
        end
    end.

%% Checked multi-width little-endian load for typed Alien-S `load-u16`/`load-u32`/`field-get`.
%% Validates `off >= 0` and `off + w <= 65544`, checks base idx against `off + w` before adding `off`,
%% and zero-extends sub-64-bit loads.
xa_air_rt_s_load_w(W, Off, Mode, Ptr, Len, Idx, St) ->
    OkOff = case (is_number(Off) andalso (Off >= 0) andalso ((Off + W) =< 65544)) of
        true -> true;
        false -> error(("xa-air-rt: invalid Alien-S field offset " ++ al_str(Off)))
    end,
    Specs = xa_air_rt_s_idx_specs(Mode, Len, Idx, (Off + W)),
    St1 = case (Specs =:= nil orelse Specs =:= []) of
        true -> St;
        false -> xa_air_rt_s_guarded(Specs, St)
    end,
    Ad = xa_air_rt_s_addr(Ptr, Idx, Off, St1),
    Mty = xa_air_rt_s_width_ty(W),
    Ld = xa_air_rt_emit1(
        "ld_",
        Mty,
        "l.load",
        [['imm-type', Mty], al_car(al_car(Ad)), al_cdr(al_car(Ad))],
        al_cdr(Ad)
    ),
    case (W == 8) of
        true -> Ld;
        false -> xa_air_rt_emit1("cv_", "i64", "l.zext", [['imm-type', "i64"], al_car(al_car(Ld))], al_cdr(Ld))
    end.

%% True when a stored operand is an integer literal already inside the unsigned width range `0..vmax`.
xa_air_rt_s_imm_fits_p(Val, Vmax) ->
    case (xa_air_v_op_tag(Val) =:= 'imm-i') of
        true ->
            begin
                K = xa_air_v_op_arg1(Val),
                (is_number(K) andalso (not is_float(K)) andalso (K >= 0) andalso (K =< Vmax))
            end;
        false -> nil
    end.

%% Checked multi-width little-endian store for typed Alien-S `put-u16!`/`put-u32!`/`put-u64!`/`field-put!`.
%% Validates `off >= 0` and `off + w <= 65544`, checks base idx against `off + w` and unsigned value range before
%% storing; an in-range literal needs no value guard.
xa_air_rt_s_put_w(W, Off, Mode, Ptr, Len, Idx, Val, St) ->
    OkOff = case (is_number(Off) andalso (Off >= 0) andalso ((Off + W) =< 65544)) of
        true -> true;
        false -> error(("xa-air-rt: invalid Alien-S field offset " ++ al_str(Off)))
    end,
    Ispecs = xa_air_rt_s_idx_specs(Mode, Len, Idx, (Off + W)),
    Vmax = case (W == 1) of
        true -> 255;
        false -> case (W == 2) of
            true -> 65535;
            false -> case (W == 4) of
                true -> 4294967295;
                false -> -1
            end
        end
    end,
    LitP = case (Vmax >= 0) of true -> xa_air_rt_s_imm_fits_p(Val, Vmax); false -> nil end,
    Specs = case ((Vmax >= 0) andalso (not al_truthy(LitP))) of
        true -> xa_append_fast(Ispecs, [["l.ugt", Val, ['imm-i', Vmax]]]);
        false -> Ispecs
    end,
    St1 = case (Specs =:= nil orelse Specs =:= []) of
        true -> St;
        false -> xa_air_rt_s_guarded(Specs, St)
    end,
    Ad = xa_air_rt_s_addr(Ptr, Idx, Off, St1),
    Mty = xa_air_rt_s_width_ty(W),
    case (W == 8) of
        true ->
            xa_air_rt_emit0(
                "l.store",
                [['imm-type', Mty], al_car(al_car(Ad)), al_cdr(al_car(Ad)), Val],
                al_cdr(Ad)
            );
        false ->
            Tval = xa_air_rt_emit1("cv_", Mty, "l.trunc", [['imm-type', Mty], Val], al_cdr(Ad)),
            xa_air_rt_emit0(
                "l.store",
                [['imm-type', Mty], al_car(al_car(Ad)), al_cdr(al_car(Ad)), al_car(al_car(Tval))],
                al_cdr(Tval)
            )
    end.

%% Checks both the mapping base and the byte offset for natural alignment, then bounds under `mode`.
%% Combining the low bits with OR prevents a misaligned base and offset cancelling each other; an aligned immediate
%% offset only needs to test `base & mask`. 1-byte MMIO needs no alignment check.
xa_air_rt_s_mmio_checked(W, Mode, Len, Base, Idx, Val, St) ->
    Mask = case (W == 1) of
        true -> 0;
        false -> case (W == 2) of
            true -> 1;
            false -> case (W == 4) of
                true -> 3;
                false -> case (W == 8) of
                    true -> 7;
                    false -> error("xa-air-rt: invalid MMIO width")
                end
            end
        end
    end,
    NativeP = case al_truthy(xa_air_rt_in_list_p("wasm32", xa_air_rt_target_chain(xa_air_rt_st_target(St)))) of
        true -> error("Alien-S: MMIO is not supported on wasm32");
        false -> true
    end,
    Vmax = case (W == 1) of
        true -> 255;
        false -> case (W == 2) of
            true -> 65535;
            false -> case (W == 4) of
                true -> 4294967295;
                false -> -1
            end
        end
    end,
    Bchecks = xa_air_rt_s_idx_specs(Mode, Len, Idx, W),
    Vchecks = case (al_truthy(Val) andalso (Vmax >= 0) andalso (not al_truthy(xa_air_rt_s_imm_fits_p(Val, Vmax)))) of
        true -> xa_append_fast(Bchecks, [["l.ugt", Val, ['imm-i', Vmax]]]);
        false -> Bchecks
    end,
    case (Mask == 0) of
        true ->
            case (Vchecks =:= nil orelse Vchecks =:= []) of
                true -> St;
                false -> xa_air_rt_s_guarded(Vchecks, St)
            end;
        false ->
            IdxAl = ((xa_air_v_op_tag(Idx) =:= 'imm-i') andalso (al_mod(xa_air_v_op_arg1(Idx), W) == 0)),
            Low = case al_truthy(IdxAl) of
                true -> xa_air_rt_emit1("ma_", "i64", "l.and", [Base, ['imm-i', Mask]], St);
                false ->
                    Bits = xa_air_rt_emit1("mo_", "i64", "l.or", [Base, Idx], St),
                    xa_air_rt_emit1("ma_", "i64", "l.and", [al_car(al_car(Bits)), ['imm-i', Mask]], al_cdr(Bits))
            end,
            xa_air_rt_s_guarded(al_cons(["l.ne", al_car(al_car(Low)), ['imm-i', 0]], Vchecks), al_cdr(Low))
    end.

%% Verifies target architecture compatibility for an `l.isa` intrinsic and returns its attribute list.
% local
xa_air_rt_isa_attrs(Kind, Sysreg, St) ->
    Info = xa_air_isa_info(Kind),
    _Ok = case (Info =:= nil orelse Info =:= []) of
        true -> error(("xa-air-rt: unknown ISA intrinsic " ++ Kind));
        false -> true
    end,
    Arch = al_nth(0, Info),
    Chain = xa_air_rt_target_chain(xa_air_rt_st_target(St)),
    _Tgt = case (Arch =:= "x64") of
        true -> case al_truthy(xa_air_rt_in_list_p("x86-64", Chain)) of
            true -> true;
            false -> error(("Alien-S: x86-64 ISA intrinsic " ++ Kind ++ " is not supported on this target"))
        end;
        false -> case (Arch =:= "a64") of
            true -> case al_truthy(xa_air_rt_in_list_p("aarch64", Chain)) of
                true -> true;
                false -> error(("Alien-S: AArch64 ISA intrinsic " ++ Kind ++ " is not supported on this target"))
            end;
            false -> error(("Alien-S: unsupported ISA arch for " ++ Kind))
        end
    end,
    case (Sysreg =:= nil orelse Sysreg =:= []) of
        true -> [["isa", Kind]];
        false -> [["isa", Kind], ["sysreg", Sysreg]]
    end.

%% Issues a single volatile register read after validation; u32 is zero-extended to the leaf ABI.
xa_air_rt_s_mmio_load(Extra, Vals, St) ->
    W = case (is_list(Extra) andalso Extra =/= []) of
        true -> al_car(Extra);
        false -> Extra
    end,
    Mode = case (is_list(Extra) andalso Extra =/= []) of
        true -> xa_air_rt_kw_str(al_cdr(Extra));
        false -> "both"
    end,
    Ptr = al_car(al_nth(0, Vals)),
    Idx = al_car(al_nth(3, Vals)),
    St1 = xa_air_rt_s_mmio_checked(W, Mode, al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals)), Idx, nil, St),
    Ty = xa_air_rt_s_width_ty(W),
    Ld = xa_air_rt_emit1("mv_", Ty, "l.load.vol", [['imm-type', Ty], Ptr, Idx], St1),
    case (W == 8) of
        true -> Ld;
        false -> xa_air_rt_emit1("cv_", "i64", "l.zext", [['imm-type', "i64"], al_car(al_car(Ld))], al_cdr(Ld))
    end.

%% Issues a single volatile register write (never a read/modify/write) after validation.
xa_air_rt_s_mmio_put(Extra, Vals, St) ->
    W = case (is_list(Extra) andalso Extra =/= []) of
        true -> al_car(Extra);
        false -> Extra
    end,
    Mode = case (is_list(Extra) andalso Extra =/= []) of
        true -> xa_air_rt_kw_str(al_cdr(Extra));
        false -> "both"
    end,
    Ptr = al_car(al_nth(0, Vals)),
    Idx = al_car(al_nth(3, Vals)),
    Val = al_car(al_nth(4, Vals)),
    St1 = xa_air_rt_s_mmio_checked(W, Mode, al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals)), Idx, Val, St),
    Ty = xa_air_rt_s_width_ty(W),
    V = case (W == 8) of
        true -> al_cons(Val, St1);
        false ->
            Tr = xa_air_rt_emit1("cv_", Ty, "l.trunc", [['imm-type', Ty], Val], St1),
            al_cons(al_car(al_car(Tr)), al_cdr(Tr))
    end,
    xa_air_rt_emit0("l.store.vol", [['imm-type', Ty], Ptr, Idx, al_car(V)], al_cdr(V)).

%% Checks 8-byte alignment (unless already proven) and bounds for a 64-bit atomic slice operation.
xa_air_rt_s_atomic_checked(Extra, Len, Base, Idx, St) ->
    AlP = al_car(Extra),
    Mode = xa_air_rt_kw_str(al_cdr(Extra)),
    _Chk = case al_truthy(xa_air_rt_in_list_p("wasm32", xa_air_rt_target_chain(xa_air_rt_st_target(St)))) of
        true -> error("Alien-S: atomic slice ops are not supported on wasm32");
        false -> true
    end,
    Bchecks = xa_air_rt_s_idx_specs(Mode, Len, Idx, 8),
    case al_truthy(AlP) of
        true ->
            case (Bchecks =:= nil orelse Bchecks =:= []) of
                true -> St;
                false -> xa_air_rt_s_guarded(Bchecks, St)
            end;
        false ->
            IdxAl = ((xa_air_v_op_tag(Idx) =:= 'imm-i') andalso (al_mod(xa_air_v_op_arg1(Idx), 8) == 0)),
            Low = case al_truthy(IdxAl) of
                true -> xa_air_rt_emit1("aa_", "i64", "l.and", [Base, ['imm-i', 7]], St);
                false ->
                    Bits = xa_air_rt_emit1("ao_", "i64", "l.or", [Base, Idx], St),
                    xa_air_rt_emit1("aa_", "i64", "l.and", [al_car(al_car(Bits)), ['imm-i', 7]], al_cdr(Bits))
            end,
            xa_air_rt_s_guarded(al_cons(["l.ne", al_car(al_car(Low)), ['imm-i', 0]], Bchecks), al_cdr(Low))
    end.

%% `((base . off) . st)` for a checked atomic: a literal 8-aligned index stays a `[ptr + imm]` operand, any other
%% index becomes `ptr + idx` with offset 0, so the AIR verifier's atomic alignment rule never sees a misaligned
%% immediate (a literal one the guard always traps, or a local the AIR-L optimizer later folds to a constant).
xa_air_rt_s_atomic_addr(Ptr, Idx, St) ->
    case ((xa_air_v_op_tag(Idx) =:= 'imm-i') andalso (al_mod(xa_air_v_op_arg1(Idx), 8) == 0)) of
        true -> al_cons(al_cons(Ptr, Idx), St);
        false ->
            R = xa_air_rt_emit1("pa_", "ptr", "l.ptr.add", [Ptr, Idx], St),
            al_cons([al_car(al_car(R)) | ['imm-i', 0]], al_cdr(R))
    end.

%% Issues a checked 64-bit acquire atomic load from a byte slice.
xa_air_rt_s_atomic_load(Extra, Vals, St) ->
    Idx = al_car(al_nth(3, Vals)),
    St1 = xa_air_rt_s_atomic_checked(Extra, al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals)), Idx, St),
    Ad = xa_air_rt_s_atomic_addr(al_car(al_nth(0, Vals)), Idx, St1),
    xa_air_rt_emit1_attrs(
        "la_",
        "i64",
        "l.load.acq",
        [['imm-type', "i64"], al_car(al_car(Ad)), al_cdr(al_car(Ad))],
        [["ord", "acq"]],
        al_cdr(Ad)
    ).

%% Issues a checked 64-bit release atomic store to a mutable byte slice.
xa_air_rt_s_atomic_store(Extra, Vals, St) ->
    Idx = al_car(al_nth(3, Vals)),
    Val = al_car(al_nth(4, Vals)),
    St1 = xa_air_rt_s_atomic_checked(Extra, al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals)), Idx, St),
    Ad = xa_air_rt_s_atomic_addr(al_car(al_nth(0, Vals)), Idx, St1),
    xa_air_rt_emit0_attrs(
        "l.store.rel",
        [['imm-type', "i64"], al_car(al_car(Ad)), al_cdr(al_car(Ad)), Val],
        [["ord", "rel"]],
        al_cdr(Ad)
    ).

%% Issues a checked 64-bit seq-cst compare-and-swap returning the previous 64-bit word.
xa_air_rt_s_atomic_cas(Extra, Vals, St) ->
    Idx = al_car(al_nth(3, Vals)),
    Exp = al_car(al_nth(4, Vals)),
    Des = al_car(al_nth(5, Vals)),
    St1 = xa_air_rt_s_atomic_checked(Extra, al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals)), Idx, St),
    Ad = xa_air_rt_s_atomic_addr(al_car(al_nth(0, Vals)), Idx, St1),
    xa_air_rt_emit1_attrs(
        "ac_",
        "i64",
        "l.cas",
        [['imm-type', "i64"], al_car(al_car(Ad)), al_cdr(al_car(Ad)), Exp, Des],
        [["ord", "sc"]],
        al_cdr(Ad)
    ).

%% Issues a checked 64-bit seq-cst atomic fetch-add returning the previous 64-bit word.
xa_air_rt_s_atomic_xadd(Extra, Vals, St) ->
    Idx = al_car(al_nth(3, Vals)),
    Delta = al_car(al_nth(4, Vals)),
    St1 = xa_air_rt_s_atomic_checked(Extra, al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals)), Idx, St),
    Ad = xa_air_rt_s_atomic_addr(al_car(al_nth(0, Vals)), Idx, St1),
    xa_air_rt_emit1_attrs(
        "ax_",
        "i64",
        "l.xadd",
        [['imm-type', "i64"], al_car(al_car(Ad)), al_cdr(al_car(Ad)), Delta],
        [["ord", "sc"]],
        al_cdr(Ad)
    ).

%% Emits a non-GC leaf call with read/write/trap/div effects, plus sync only for I/O-bearing callees.
xa_air_rt_s_call_leaf(Callee, Vals, St) ->
    Ops = xa_air_rt_collect_ops(Vals, nil),
    xa_air_rt_emit1_attrs(
        "sl_",
        "i64",
        "call.rt",
        al_cons(['imm-sym', al_car(Callee)], Ops),
        [
            ["nogc", true],
            [
                "eff",
                case al_truthy(al_cdr(Callee)) of
                    true -> 227;
                    false -> 99
                end
            ]
        ],
        St
    ).

%% Emits a volatile load after rejecting wasm32 targets.
% local
xa_air_rt_emit_load_vol(Mty, Vals, St) ->
    _Chk = case al_truthy(xa_air_rt_in_list_p("wasm32", xa_air_rt_target_chain(xa_air_rt_st_target(St)))) of
        true -> error("Alien-S: MMIO is not supported on wasm32");
        false -> true
    end,
    xa_air_rt_emit1(
        "lv_",
        Mty,
        "l.load.vol",
        [['imm-type', Mty], al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals))],
        St
    ).

%% Emits the AIR instruction for a value-producing Alien-S v2 form once all argument expressions are lowered.
xa_air_rt_finish_expr_call(Kind, Extra, Vals, St) ->
    case (Kind =:= unop) of
        true -> xa_air_rt_apply_unop(Extra, al_nth(0, Vals), St);
        false -> case (Kind =:= 'ty-unop') of
            true -> Op = al_car(al_nth(0, Vals)),
            Dty = Extra,
            AirOp = al_car(Extra),
            Mty = al_cdr(Extra),
            xa_air_rt_emit1("cv_", Mty, AirOp, [['imm-type', Mty], Op], St);
            false -> case (Kind =:= binop) of
                true -> A = al_car(al_nth(0, Vals)),
                B = al_car(al_nth(1, Vals)),
                xa_air_rt_emit1("op_", al_nth(1, Extra), al_nth(0, Extra), [A, B], St);
                false -> case (Kind =:= fcmp) of
                    true -> xa_air_rt_emit1(
                        "fc_",
                        "b1",
                        "l.fcmp",
                        [['imm-sym', Extra], al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals))],
                        St
                    );
                    false -> case (Kind =:= rotr32) of
                        true -> Rty = case (al_cdr(al_nth(0, Vals)) =:= "i32") of
                            true -> "i32";
                            false -> "i64"
                        end,
                        xa_air_rt_emit1("rr_", Rty, "l.rotr32", [al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals))], St);
                        false -> case (Kind =:= alloca) of
                            true -> xa_air_rt_emit1("al_", "ptr", "l.alloca", [al_car(al_nth(0, Vals))], St);
                            false -> case (Kind =:= 'ptr+') of
                                true -> xa_air_rt_emit1("pa_", "ptr", "l.ptr.add", [al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals))], St);
                                false -> case (Kind =:= select) of
                                    true -> xa_air_rt_emit1(
                                        "sl_",
                                        al_cdr(al_nth(1, Vals)),
                                        "l.select",
                                        [al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals))],
                                        St
                                    );
                                    false -> case (Kind =:= fma) of
                                        true -> xa_air_rt_emit1(
                                            "fm_",
                                            Extra,
                                            "l.fma",
                                            [al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals))],
                                            St
                                        );
                                        false -> case (Kind =:= fmsub) of
                                            true -> xa_air_rt_emit1(
                                                "fms_",
                                                Extra,
                                                "l.fmsub",
                                                [al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals))],
                                                St
                                            );
                                            false -> case (Kind =:= f16) of
                                                true -> xa_air_rt_emit1("hf_", al_cdr(Extra), al_car(Extra), [al_car(al_nth(0, Vals))], St);
                                                false -> case (Kind =:= 's-byte-at') of
                                                    true -> xa_air_rt_s_byte_at(
                                                        Extra,
                                                        al_car(al_nth(0, Vals)),
                                                        al_car(al_nth(1, Vals)),
                                                        al_car(al_nth(2, Vals)),
                                                        St
                                                    );
                                                    false -> case (Kind =:= 's-load-u64') of
                                                        true -> xa_air_rt_s_load_u64(
                                                            Extra,
                                                            al_car(al_nth(0, Vals)),
                                                            al_car(al_nth(1, Vals)),
                                                            al_car(al_nth(2, Vals)),
                                                            St
                                                        );
                                                        false -> case (Kind =:= 's-load-w') of
                                                            true -> xa_air_rt_s_load_w(
                                                                al_nth(0, Extra),
                                                                al_nth(1, Extra),
                                                                al_nth(2, Extra),
                                                                al_car(al_nth(0, Vals)),
                                                                al_car(al_nth(1, Vals)),
                                                                al_car(al_nth(2, Vals)),
                                                                St
                                                            );
                                                            false -> case (Kind =:= 's-mmio-load') of
                                                                true -> xa_air_rt_s_mmio_load(Extra, Vals, St);
                                                                false -> case (Kind =:= 's-atomic-load') of
                                                                    true -> xa_air_rt_s_atomic_load(Extra, Vals, St);
                                                                    false -> case (Kind =:= 's-atomic-cas') of
                                                                        true -> xa_air_rt_s_atomic_cas(Extra, Vals, St);
                                                                        false -> case (Kind =:= 's-atomic-xadd') of
                                                                            true -> xa_air_rt_s_atomic_xadd(Extra, Vals, St);
                                                                            false -> case (Kind =:= 's-call-leaf') of
                                                                                true -> xa_air_rt_s_call_leaf(Extra, Vals, St);
                                                                                false -> case (Kind =:= load) of
                                                                                    true -> xa_air_rt_emit1(
                                                                                        "ld_",
                                                                                        Extra,
                                                                                        "l.load",
                                                                                        [['imm-type', Extra], al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals))],
                                                                                        St
                                                                                    );
                                                                                    false -> case (Kind =:= 'load-acq') of
                                                                                        true -> xa_air_rt_emit1_attrs(
                                                                                            "la_",
                                                                                            Extra,
                                                                                            "l.load.acq",
                                                                                            [['imm-type', Extra], al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals))],
                                                                                            [["ord", "acq"]],
                                                                                            St
                                                                                        );
                                                                                        false -> case (Kind =:= 'load-vol') of
                                                                                            true -> xa_air_rt_emit_load_vol(Extra, Vals, St);
                                                                                            false -> case (Kind =:= 'isa-expr') of
                                                                                                true -> xa_air_rt_emit1_attrs("is_", "i64", "l.isa", xa_air_rt_collect_ops(Vals, nil), Extra, St);
                                                                                                false -> case (Kind =:= xadd) of
                                                                                                    true -> xa_air_rt_emit1_attrs(
                                                                                                        "xa_",
                                                                                                        Extra,
                                                                                                        "l.xadd",
                                                                                                        [['imm-type', Extra], al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals))],
                                                                                                        [["ord", "sc"]],
                                                                                                        St
                                                                                                    );
                                                                                                    false -> case (Kind =:= xchg) of
                                                                                                        true -> xa_air_rt_emit1_attrs(
                                                                                                            "xx_",
                                                                                                            Extra,
                                                                                                            "l.xchg",
                                                                                                            [['imm-type', Extra], al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals))],
                                                                                                            [["ord", "sc"]],
                                                                                                            St
                                                                                                        );
                                                                                                        false -> case (Kind =:= loadx) of
                                                                                                            true -> Mty_1 = al_nth(0, Extra),
                                                                                                            Sc = al_nth(1, Extra),
                                                                                                            Disp = al_nth(2, Extra),
                                                                                                            xa_air_rt_emit1(
                                                                                                                "lx_",
                                                                                                                Mty_1,
                                                                                                                "l.loadx",
                                                                                                                [
                                                                                                                    ['imm-type', Mty_1],
                                                                                                                    al_car(al_nth(0, Vals)),
                                                                                                                    al_car(al_nth(1, Vals)),
                                                                                                                    ['imm-i', Sc],
                                                                                                                    ['imm-i', Disp]
                                                                                                                ],
                                                                                                                St
                                                                                                            );
                                                                                                            false -> case (Kind =:= 'call-expr') of
                                                                                                                true -> Fnm = Extra,
                                                                                                                H = xa_sb_get(Fnm, xa_air_rt_st_sigs(St)),
                                                                                                                Rets = case (H =:= nil orelse H =:= []) of
                                                                                                                    true -> nil;
                                                                                                                    false -> al_cdr(H)
                                                                                                                end,
                                                                                                                Rty_1 = case (is_list(Rets) andalso Rets =/= []) of
                                                                                                                    true -> al_car(Rets);
                                                                                                                    false -> error(("xa-air-rt: void/unknown call in expr: " ++ Fnm))
                                                                                                                end,
                                                                                                                Ops = xa_air_rt_collect_ops(Vals, nil),
                                                                                                                case al_truthy(xa_air_rt_nogc_ext_p(Fnm)) of
                                                                                                                    true ->
                                                                                                                        xa_air_rt_emit1_attrs(
                                                                                                                            "cr_",
                                                                                                                            Rty_1,
                                                                                                                            "call.rt",
                                                                                                                            al_cons(['imm-sym', Fnm], Ops),
                                                                                                                            [["nogc", true], ["eff", 3]],
                                                                                                                            St
                                                                                                                        );
                                                                                                                    false -> xa_air_rt_emit1("cr_", Rty_1, "call", al_cons(['imm-sym', Fnm], Ops), St)
                                                                                                                end;
                                                                                                                false -> case (Kind =:= 'call-clo-expr') of
                                                                                                                    true -> Ops_1 = xa_air_rt_collect_ops(Vals, nil),
                                                                                                                    xa_air_rt_emit1("cc_", "val", "call.clo", Ops_1, St);
                                                                                                                    false -> case (Kind =:= 'call-rt-expr') of
                                                                                                                        true -> Fnm_1 = Extra,
                                                                                                                        H_1 = xa_sb_get(Fnm_1, xa_air_rt_st_sigs(St)),
                                                                                                                        Rets_1 = case (H_1 =:= nil orelse H_1 =:= []) of
                                                                                                                            true -> ["val"];
                                                                                                                            false -> al_cdr(H_1)
                                                                                                                        end,
                                                                                                                        Rty_2 = case (is_list(Rets_1) andalso Rets_1 =/= []) of
                                                                                                                            true -> al_car(Rets_1);
                                                                                                                            false -> "val"
                                                                                                                        end,
                                                                                                                        Ops_2 = xa_air_rt_collect_ops(Vals, nil),
                                                                                                                        xa_air_rt_emit1("rt_", Rty_2, "call.rt", al_cons(['imm-sym', Fnm_1], Ops_2), St);
                                                                                                                        false -> case (Kind =:= 'call-ext-expr') of
                                                                                                                            true -> Csym = al_nth(0, Extra),
                                                                                                                            Nfixed = al_nth(1, Extra),
                                                                                                                            Rty_3 = al_nth(2, Extra),
                                                                                                                            Ops_3 = xa_air_rt_collect_ops(Vals, nil),
                                                                                                                            xa_air_rt_emit1(
                                                                                                                                "cx_",
                                                                                                                                Rty_3,
                                                                                                                                "call.ext",
                                                                                                                                [['imm-sym', Csym] | al_cons(['imm-i', Nfixed], Ops_3)],
                                                                                                                                St
                                                                                                                            );
                                                                                                                            false -> case (Kind =:= 'call-ext-raw-expr') of
                                                                                                                                true -> Csym_1 = al_nth(0, Extra),
                                                                                                                                Nfixed_1 = al_nth(1, Extra),
                                                                                                                                Rty_4 = al_nth(2, Extra),
                                                                                                                                Ops_4 = xa_air_rt_collect_ops(Vals, nil),
                                                                                                                                xa_air_rt_emit1(
                                                                                                                                    "cr_",
                                                                                                                                    Rty_4,
                                                                                                                                    "call.ext.raw",
                                                                                                                                    [['imm-sym', Csym_1] | al_cons(['imm-i', Nfixed_1], Ops_4)],
                                                                                                                                    St
                                                                                                                                );
                                                                                                                                false -> case (Kind =:= 'sys-expr') of
                                                                                                                                    true -> Ops_5 = xa_air_rt_collect_ops(Vals, nil),
                                                                                                                                    case al_truthy(xa_air_rt_target_pal_sys_p(xa_air_rt_st_target(St))) of
                                                                                                                                        true ->
                                                                                                                                            xa_air_rt_emit1(
                                                                                                                                                "sy_",
                                                                                                                                                "i64",
                                                                                                                                                "call",
                                                                                                                                                al_cons(['imm-sym', xa_air_rt_sys_pal_name(Extra)], Ops_5),
                                                                                                                                                St
                                                                                                                                            );
                                                                                                                                        false -> xa_air_rt_emit1("sy_", "i64", "l.sys", al_cons(['imm-sym', Extra], Ops_5), St)
                                                                                                                                    end;
                                                                                                                                    false -> case (Kind =:= vload) of
                                                                                                                                        true -> xa_air_rt_emit1(
                                                                                                                                            "vl_",
                                                                                                                                            Extra,
                                                                                                                                            "v.load",
                                                                                                                                            [['imm-type', Extra], al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals))],
                                                                                                                                            St
                                                                                                                                        );
                                                                                                                                        false -> case (Kind =:= vbin) of
                                                                                                                                            true -> xa_air_rt_emit1(
                                                                                                                                                "vb_",
                                                                                                                                                al_cdr(al_nth(0, Vals)),
                                                                                                                                                Extra,
                                                                                                                                                [al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals))],
                                                                                                                                                St
                                                                                                                                            );
                                                                                                                                            false -> case (Kind =:= vfma) of
                                                                                                                                                true -> xa_air_rt_emit1(
                                                                                                                                                    "vf_",
                                                                                                                                                    al_cdr(al_nth(2, Vals)),
                                                                                                                                                    "v.fma",
                                                                                                                                                    [al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals))],
                                                                                                                                                    St
                                                                                                                                                );
                                                                                                                                                false -> case (Kind =:= vbcast) of
                                                                                                                                                    true -> xa_air_rt_emit1("vc_", Extra, "v.broadcast", [['imm-type', Extra], al_car(al_nth(0, Vals))], St);
                                                                                                                                                    false -> case (Kind =:= vmask) of
                                                                                                                                                        true -> xa_air_rt_emit1(
                                                                                                                                                            "vm_",
                                                                                                                                                            "i64",
                                                                                                                                                            "v.movemask",
                                                                                                                                                            [['imm-type', al_cdr(al_nth(0, Vals))], al_car(al_nth(0, Vals))],
                                                                                                                                                            St
                                                                                                                                                        );
                                                                                                                                                        false -> case (Kind =:= vred) of
                                                                                                                                                            true -> Vty = al_cdr(al_nth(0, Vals)),
                                                                                                                                                            case (not al_truthy(xa_air_v_vec_type_p(Vty))) of
                                                                                                                                                                true -> error("xa-air-rt: vred expects a (vec ELEM LANES) operand");
                                                                                                                                                                false -> case (al_truthy(xa_air_v_float_type_p(al_nth(1, Vty))) andalso
                                                                                                                                                                    ((Extra =:= "and") orelse (Extra =:= "or") orelse (Extra =:= "xor"))) of
                                                                                                                                                                    true -> error("xa-air-rt: vred and/or/xor needs integer lanes");
                                                                                                                                                                    false -> xa_air_rt_emit1(
                                                                                                                                                                        "vr_",
                                                                                                                                                                        al_nth(1, Vty),
                                                                                                                                                                        "v.reduce",
                                                                                                                                                                        [['imm-sym', Extra], ['imm-type', Vty], al_car(al_nth(0, Vals))],
                                                                                                                                                                        St
                                                                                                                                                                    )
                                                                                                                                                                end
                                                                                                                                                            end;
                                                                                                                                                            false -> case (Kind =:= vwiden) of
                                                                                                                                                                true -> xa_air_rt_emit1("vw_", Extra, "v.widen", [['imm-type', Extra], al_car(al_nth(0, Vals))], St);
                                                                                                                                                                false -> case (Kind =:= vget) of
                                                                                                                                                                    true -> xa_air_rt_emit1(
                                                                                                                                                                        "vg_",
                                                                                                                                                                        al_car(Extra),
                                                                                                                                                                        "v.extract",
                                                                                                                                                                        [['imm-type', al_car(Extra)], al_car(al_nth(0, Vals)), ['imm-i', al_cdr(Extra)]],
                                                                                                                                                                        St
                                                                                                                                                                    );
                                                                                                                                                                    false -> error("xa-air-rt: unknown expr call kind")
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

%% Strips type tags from evaluated (operand . type) pairs to produce a flat AIR argument operand list.
xa_air_rt_collect_ops(Vals, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_rt_collect_ops(al_cdr(Vals), al_cons(al_car(al_car(Vals)), Acc))
    end.

%% Emits the AIR instruction or block terminator for a statement form once all argument expressions are lowered.
xa_air_rt_finish_stmt_call(Kind, Extra, Vals, St) ->
    case (Kind =:= 's-byte-put') of
        true -> xa_air_rt_s_byte_put(
            Extra,
            al_car(al_nth(0, Vals)),
            al_car(al_nth(1, Vals)),
            al_car(al_nth(2, Vals)),
            al_car(al_nth(3, Vals)),
            St
        );
        false -> case (Kind =:= 's-put-w') of
            true -> xa_air_rt_s_put_w(
                al_nth(0, Extra),
                al_nth(1, Extra),
                al_nth(2, Extra),
                al_car(al_nth(0, Vals)),
                al_car(al_nth(1, Vals)),
                al_car(al_nth(2, Vals)),
                al_car(al_nth(3, Vals)),
                St
            );
            false -> case (Kind =:= 's-mmio-put') of
                true -> xa_air_rt_s_mmio_put(Extra, Vals, St);
                false -> case (Kind =:= 's-atomic-store') of
                    true -> xa_air_rt_s_atomic_store(Extra, Vals, St);
                    false -> case (Kind =:= 's-atomic-cas-void') of
                        true -> al_cdr(xa_air_rt_s_atomic_cas(Extra, Vals, St));
                        false -> case (Kind =:= 's-atomic-xadd-void') of
                            true -> al_cdr(xa_air_rt_s_atomic_xadd(Extra, Vals, St));
                            false -> case (Kind =:= store) of
                                true -> xa_air_rt_emit0(
                                    "l.store",
                                    [['imm-type', Extra], al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals))],
                                    St
                                );
                                false -> case (Kind =:= 'store-rel') of
                                    true -> xa_air_rt_emit0_attrs(
                                        "l.store.rel",
                                        [['imm-type', Extra], al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals))],
                                        [["ord", "rel"]],
                                        St
                                    );
                                    false -> case (Kind =:= 'xadd-void') of
                                        true -> al_cdr(xa_air_rt_emit1_attrs(
    "xa_",
    Extra,
    "l.xadd",
    [['imm-type', Extra], al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals))],
    [["ord", "sc"]],
    St
));
                                        false -> case (Kind =:= 'xchg-void') of
                                            true -> al_cdr(xa_air_rt_emit1_attrs(
    "xx_",
    Extra,
    "l.xchg",
    [['imm-type', Extra], al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals))],
    [["ord", "sc"]],
    St
));
                                            false -> case (Kind =:= storex) of
                                                true -> Mty = al_nth(0, Extra),
                                                Sc = al_nth(1, Extra),
                                                Disp = al_nth(2, Extra),
                                                xa_air_rt_emit0(
                                                    "l.storex",
                                                    [
                                                        ['imm-type', Mty],
                                                        al_car(al_nth(0, Vals)),
                                                        al_car(al_nth(1, Vals)),
                                                        ['imm-i', Sc],
                                                        ['imm-i', Disp],
                                                        al_car(al_nth(2, Vals))
                                                    ],
                                                    St
                                                );
                                                false -> case (Kind =:= 'tc-store') of
                                                    true -> Sname = Extra,
                                                    Sty = xa_air_rt_tc_slot_ty(Sname),
                                                    Ops = xa_air_rt_collect_ops(Vals, nil),
                                                    xa_air_rt_emit0("l.tc.store", [['imm-type', Sty] | al_cons(['imm-sym', Sname], Ops)], St);
                                                    false -> case (Kind =:= 'hp-set') of
                                                        true -> xa_air_rt_emit0("l.hp.set", [al_car(al_nth(0, Vals))], St);
                                                        false -> case (Kind =:= 'hl-set') of
                                                            true -> xa_air_rt_emit0("l.hl.set", [al_car(al_nth(0, Vals))], St);
                                                            false -> case (Kind =:= memcpy) of
                                                                true -> xa_air_rt_emit0("l.memcpy", xa_air_rt_collect_ops(Vals, nil), St);
                                                                false -> case (Kind =:= memset) of
                                                                    true -> xa_air_rt_emit0("l.memset", xa_air_rt_collect_ops(Vals, nil), St);
                                                                    false -> case (Kind =:= 'icache-flush') of
                                                                        true -> xa_air_rt_emit0("l.icache.flush", xa_air_rt_collect_ops(Vals, nil), St);
                                                                        false -> case (Kind =:= 'isa-void') of
                                                                            true -> xa_air_rt_emit0_attrs("l.isa", xa_air_rt_collect_ops(Vals, nil), Extra, St);
                                                                            false -> case (Kind =:= 'let-mv') of
                                                                                true -> Bs = al_nth(0, Extra),
                                                                                Aop = al_nth(1, Extra),
                                                                                Mty_1 = al_nth(2, Extra),
                                                                                Attrs = al_nth(3, Extra),
                                                                                Ops0 = xa_air_rt_collect_ops(Vals, nil),
                                                                                Ops_1 = case (Mty_1 =:= nil orelse Mty_1 =:= []) of
                                                                                    true -> Ops0;
                                                                                    false -> al_cons(['imm-type', Mty_1], Ops0)
                                                                                end,
                                                                                Mr = xa_air_rt_fresh_mv_dsts(Bs, "mv_", St, nil, nil),
                                                                                Dsts = al_nth(0, Mr),
                                                                                Vars = al_nth(1, Mr),
                                                                                St1 = xa_air_rt_push_inst(xa_air_mk_inst(Dsts, Aop, Ops_1, nil, nil, Attrs), al_nth(2, Mr)),
                                                                                xa_air_rt_bind_list_slots(Vars, St1);
                                                                                false -> case (Kind =:= 'let-mv-call') of
                                                                                    true -> Bs_1 = al_nth(0, Extra),
                                                                                    Fnm = al_nth(1, Extra),
                                                                                    Ops_2 = al_cons(['imm-sym', Fnm], xa_air_rt_collect_ops(Vals, nil)),
                                                                                    Mr_1 = xa_air_rt_fresh_mv_dsts(Bs_1, "mv_", St, nil, nil),
                                                                                    Dsts_1 = al_nth(0, Mr_1),
                                                                                    Vars_1 = al_nth(1, Mr_1),
                                                                                    St1_1 = xa_air_rt_push_inst(xa_air_mk_inst(Dsts_1, "call", Ops_2, nil, nil, nil), al_nth(2, Mr_1)),
                                                                                    xa_air_rt_bind_list_slots(Vars_1, St1_1);
                                                                                    false -> case (Kind =:= 'let-mv-clo') of
                                                                                        true -> Bs_2 = al_nth(0, Extra),
                                                                                        Ops_3 = xa_air_rt_collect_ops(Vals, nil),
                                                                                        Mr_2 = xa_air_rt_fresh_mv_dsts(Bs_2, "mv_", St, nil, nil),
                                                                                        Dsts_2 = al_nth(0, Mr_2),
                                                                                        Vars_2 = al_nth(1, Mr_2),
                                                                                        St1_2 = xa_air_rt_push_inst(xa_air_mk_inst(Dsts_2, "call.clo", Ops_3, nil, nil, nil), al_nth(2, Mr_2)),
                                                                                        xa_air_rt_bind_list_slots(Vars_2, St1_2);
                                                                                        false -> case (Kind =:= 'sys-void') of
                                                                                            true -> Ops_4 = xa_air_rt_collect_ops(Vals, nil),
                                                                                            case al_truthy(xa_air_rt_target_pal_sys_p(xa_air_rt_st_target(St))) of
                                                                                                true ->
                                                                                                    Pnm = xa_air_rt_sys_pal_name(Extra),
                                                                                                    H = xa_sb_get(Pnm, xa_air_rt_st_sigs(St)),
                                                                                                    Rets = case (H =:= nil orelse H =:= []) of
                                                                                                        true -> nil;
                                                                                                        false -> al_cdr(H)
                                                                                                    end,
                                                                                                    case (is_list(Rets) andalso Rets =/= []) of
                                                                                                        true -> al_cdr(xa_air_rt_emit1("sv_", al_car(Rets), "call", al_cons(['imm-sym', Pnm], Ops_4), St));
                                                                                                        false -> xa_air_rt_emit0("call", al_cons(['imm-sym', Pnm], Ops_4), St)
                                                                                                    end;
                                                                                                false -> al_cdr(xa_air_rt_emit1("sv_", "i64", "l.sys", al_cons(['imm-sym', Extra], Ops_4), St))
                                                                                            end;
                                                                                            false -> case (Kind =:= 'call-ext-void') of
                                                                                                true -> Csym = al_nth(0, Extra),
                                                                                                Nfixed = al_nth(1, Extra),
                                                                                                Ops_5 = xa_air_rt_collect_ops(Vals, nil),
                                                                                                xa_air_rt_emit0("call.ext", [['imm-sym', Csym] | al_cons(['imm-i', Nfixed], Ops_5)], St);
                                                                                                false -> case (Kind =:= 'call-ext-raw-void') of
                                                                                                    true -> Csym_1 = al_nth(0, Extra),
                                                                                                    Nfixed_1 = al_nth(1, Extra),
                                                                                                    Ops_6 = xa_air_rt_collect_ops(Vals, nil),
                                                                                                    xa_air_rt_emit0("call.ext.raw", [['imm-sym', Csym_1] | al_cons(['imm-i', Nfixed_1], Ops_6)], St);
                                                                                                    false -> case (Kind =:= 'call-void') of
                                                                                                        true -> Fnm_1 = Extra,
                                                                                                        H_1 = xa_sb_get(Fnm_1, xa_air_rt_st_sigs(St)),
                                                                                                        Rets_1 = case (H_1 =:= nil orelse H_1 =:= []) of
                                                                                                            true -> nil;
                                                                                                            false -> al_cdr(H_1)
                                                                                                        end,
                                                                                                        Ops_7 = xa_air_rt_collect_ops(Vals, nil),
                                                                                                        case al_truthy(xa_air_rt_nogc_ext_p(Fnm_1)) of
                                                                                                            true -> xa_air_rt_emit0_attrs(
                                                                                                                "call.rt",
                                                                                                                al_cons(['imm-sym', Fnm_1], Ops_7),
                                                                                                                [["nogc", true], ["eff", 3]],
                                                                                                                St
                                                                                                            );
                                                                                                            false -> case (is_list(Rets_1) andalso Rets_1 =/= []) of
                                                                                                                true -> al_cdr(xa_air_rt_emit1("cv_", al_car(Rets_1), "call", al_cons(['imm-sym', Fnm_1], Ops_7), St));
                                                                                                                false -> xa_air_rt_emit0("call", al_cons(['imm-sym', Fnm_1], Ops_7), St)
                                                                                                            end
                                                                                                        end;
                                                                                                        false -> case (Kind =:= 'call-clo-void') of
                                                                                                            true -> Ops_8 = xa_air_rt_collect_ops(Vals, nil),
                                                                                                            al_cdr(xa_air_rt_emit1("cv_", "val", "call.clo", Ops_8, St));
                                                                                                            false -> case (Kind =:= ret) of
                                                                                                                true -> xa_air_rt_close_blk(xa_air_mk_term("ret", xa_air_rt_collect_ops(Vals, nil), nil, nil), St);
                                                                                                                false -> case (Kind =:= tailcall) of
                                                                                                                    true -> Ops_9 = xa_air_rt_collect_ops(Vals, nil),
                                                                                                                    case al_truthy(xa_air_rt_nogc_ext_p(Extra)) of
                                                                                                                        true ->
                                                                                                                            xa_air_rt_close_blk(
                                                                                                                                xa_air_mk_term("tailcall.rt", al_cons(['imm-sym', Extra], Ops_9), nil, [["nogc", true], ["eff", 3]]),
                                                                                                                                St
                                                                                                                            );
                                                                                                                        false -> xa_air_rt_close_blk(xa_air_mk_term("tailcall", al_cons(['imm-sym', Extra], Ops_9), nil, nil), St)
                                                                                                                    end;
                                                                                                                    false -> case (Kind =:= 'tailcall-clo') of
                                                                                                                        true -> xa_air_rt_close_blk(xa_air_mk_term("tailcall.clo", xa_air_rt_collect_ops(Vals, nil), nil, nil), St);
                                                                                                                        false -> case (Kind =:= vstore) of
                                                                                                                            true -> xa_air_rt_emit0(
                                                                                                                                "v.store",
                                                                                                                                [['imm-type', Extra], al_car(al_nth(0, Vals)), al_car(al_nth(1, Vals)), al_car(al_nth(2, Vals))],
                                                                                                                                St
                                                                                                                            );
                                                                                                                            false -> error("xa-air-rt: unknown stmt call kind")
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
                end
            end
        end
    end.

%% Tail-recursive CPS trampoline dispatching statement, expression, value-continuation, and unit-continuation steps.
xa_air_rt_step(Task, Kstk, St) ->
    Tag = al_car(Task),
    case (Tag =:= unit) of
        true -> xa_air_rt_apply_k_unit(Kstk, St);
        false -> case (Tag =:= val) of
            true -> xa_air_rt_apply_k_val(al_nth(1, Task), Kstk, St);
            false -> case (Tag =:= expr) of
                true -> xa_air_rt_step_expr(al_nth(1, Task), Kstk, St);
                false -> case (Tag =:= stmt) of
                    true -> case (not al_truthy(xa_air_rt_st_open_p(St))) of
                        true -> xa_air_rt_apply_k_unit(Kstk, St);
                        false -> xa_air_rt_step_stmt(al_nth(1, Task), Kstk, St)
                    end;
                    false -> error("xa-air-rt: invalid CPS task")
                end
            end
        end
    end.

%% Resumes unit-returning continuations for sequencing, lexical scope exit, statement if-joins, and while exits.
xa_air_rt_apply_k_unit(Kstk, St) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> St;
        false ->
            K = al_car(Kstk),
            Krem = al_cdr(Kstk),
            Kt = al_car(K),
            case (Kt =:= 'k-seq') of
                true -> Stmts = al_nth(1, K),
                case ((Stmts =:= nil orelse Stmts =:= []) orelse (not al_truthy(xa_air_rt_st_open_p(St)))) of
                    true -> xa_air_rt_apply_k_unit(Krem, St);
                    false -> xa_air_rt_step([stmt, al_car(Stmts)], al_cons(['k-seq', al_cdr(Stmts)], Krem), St)
                end;
                false -> case (Kt =:= 'k-let-end') of
                    true -> SavedEnv = al_nth(1, K),
                    SavedAsids = al_nth(2, K),
                    xa_air_rt_apply_k_unit(
                        Krem,
                        xa_air_rt_st_set_vars(
                            St,
                            xa_air_rt_st_sid(St),
                            SavedEnv,
                            xa_air_rt_st_stys(St),
                            xa_air_rt_st_svals(St),
                            SavedAsids
                        )
                    );
                    false -> case (Kt =:= 'k-if-then') of
                        true -> ElseS = al_nth(1, K),
                        HasElse = al_nth(2, K),
                        PreSids = al_nth(3, K),
                        PreVals = al_nth(4, K),
                        ElseB = al_nth(6, K),
                        ThenOpen = xa_air_rt_st_open_p(St),
                        ThenEndB = xa_air_rt_st_bname(St),
                        ThenEndVals = xa_air_rt_st_svals(St),
                        case (not al_truthy(HasElse)) of
                            true ->
                                case (not al_truthy(ThenOpen)) of
                                    true ->
                                        St1 = xa_air_rt_st_set_svals(St, PreVals),
                                        xa_air_rt_apply_k_unit(Krem, xa_air_rt_open_blk(ElseB, nil, nil, St1));
                                    false ->
                                        Jr = xa_air_rt_fresh_blk("ifj_", St),
                                        JoinB = al_car(Jr),
                                        St1_1 = al_cdr(Jr),
                                        DiffSids = xa_air_rt_diff_sids_loop(PreSids, PreVals, ThenEndVals, nil),
                                        ThenArgs = xa_air_rt_sids_ops(DiffSids, ThenEndVals, nil),
                                        FalseArgs = xa_air_rt_sids_ops(DiffSids, PreVals, nil),
                                        St2 = xa_air_rt_close_with_jump(JoinB, ThenArgs, St1_1),
                                        St3 = xa_air_rt_open_blk(ElseB, nil, nil, St2),
                                        St4 = xa_air_rt_close_with_jump(JoinB, FalseArgs, St3),
                                        Jpr = xa_air_rt_mk_blk_params(DiffSids, "jp_", xa_air_rt_st_stys(St4), St4, nil, PreVals),
                                        xa_air_rt_apply_k_unit(
                                            Krem,
                                            xa_air_rt_open_blk(
                                                JoinB,
                                                al_nth(0, Jpr),
                                                nil,
                                                xa_air_rt_st_set_svals(al_nth(2, Jpr), al_nth(1, Jpr))
                                            )
                                        )
                                end;
                            false ->
                                St0 = case al_truthy(ThenOpen) of
                                    true -> xa_air_rt_close_with_jump("__pending__", nil, St);
                                    false -> St
                                end,
                                St1_2 = xa_air_rt_open_blk(ElseB, nil, nil, xa_air_rt_st_set_svals(St0, PreVals)),
                                xa_air_rt_step(
                                    [stmt, ElseS],
                                    al_cons(['k-if-else', PreSids, PreVals, ThenOpen, ThenEndB, ThenEndVals], Krem),
                                    St1_2
                                )
                        end;
                        false -> xa_air_rt_apply_k_unit_join(Kt, K, Krem, St)
                    end
                end
            end
    end.

%% Resumes the if-join unit continuations of xa-air-rt-apply-k-unit: else-branch joins, cond-chain steps and if entries.
% local
xa_air_rt_apply_k_unit_join(Kt, K, Krem, St) ->
    case (Kt =:= 'k-if-else') of
        true -> PreSids = al_nth(1, K),
        PreVals = al_nth(2, K),
        ThenOpen = al_nth(3, K),
        ThenEndB = al_nth(4, K),
        ThenEndVals = al_nth(5, K),
        ElseOpen = xa_air_rt_st_open_p(St),
        ElseEndB = xa_air_rt_st_bname(St),
        ElseEndVals = xa_air_rt_st_svals(St),
        case ((not al_truthy(ThenOpen)) andalso (not al_truthy(ElseOpen))) of
            true -> xa_air_rt_apply_k_unit(Krem, St);
            false -> case (al_truthy(ThenOpen) andalso (not al_truthy(ElseOpen))) of
                true -> Jr = xa_air_rt_fresh_blk("ifj_", St),
                JoinB = al_car(Jr),
                St1 = al_cdr(Jr),
                Nfblks = xa_air_rt_patch_last_jump(xa_air_rt_st_fblks(St1), ThenEndB, JoinB, nil),
                St2 = xa_air_rt_st_set_blk(St1, nil, nil, nil, nil, nil, Nfblks),
                St3 = xa_air_rt_st_set_svals(St2, ThenEndVals),
                xa_air_rt_apply_k_unit(Krem, xa_air_rt_open_blk(JoinB, nil, nil, St3));
                false -> case ((not al_truthy(ThenOpen)) andalso al_truthy(ElseOpen)) of
                    true -> Jr_1 = xa_air_rt_fresh_blk("ifj_", St),
                    JoinB_1 = al_car(Jr_1),
                    St1_1 = al_cdr(Jr_1),
                    St2_1 = xa_air_rt_close_with_jump(JoinB_1, nil, St1_1),
                    St3_1 = xa_air_rt_st_set_svals(St2_1, ElseEndVals),
                    xa_air_rt_apply_k_unit(Krem, xa_air_rt_open_blk(JoinB_1, nil, nil, St3_1));
                    false -> Jr_2 = xa_air_rt_fresh_blk("ifj_", St),
                    JoinB_2 = al_car(Jr_2),
                    St1_2 = al_cdr(Jr_2),
                    DiffSids = xa_air_rt_diff_sids_loop(PreSids, ThenEndVals, ElseEndVals, nil),
                    ThenArgs = xa_air_rt_sids_ops(DiffSids, ThenEndVals, nil),
                    ElseArgs = xa_air_rt_sids_ops(DiffSids, ElseEndVals, nil),
                    St2_2 = xa_air_rt_close_with_jump(JoinB_2, ElseArgs, St1_2),
                    Nfblks_1 = xa_air_rt_patch_last_jump(xa_air_rt_st_fblks(St2_2), ThenEndB, JoinB_2, ThenArgs),
                    St3_2 = xa_air_rt_st_set_blk(St2_2, nil, nil, nil, nil, nil, Nfblks_1),
                    Jpr = xa_air_rt_mk_blk_params(DiffSids, "jp_", xa_air_rt_st_stys(St3_2), St3_2, nil, ThenEndVals),
                    xa_air_rt_apply_k_unit(
                        Krem,
                        xa_air_rt_open_blk(
                            JoinB_2,
                            al_nth(0, Jpr),
                            nil,
                            xa_air_rt_st_set_svals(al_nth(2, Jpr), al_nth(1, Jpr))
                        )
                    )
                end
            end
        end;
        false -> case (Kt =:= 'k-cond-next') of
            true -> MidB = al_nth(1, K),
            RestE = al_nth(2, K),
            Tb = al_nth(3, K),
            Targs = al_nth(4, K),
            Fb = al_nth(5, K),
            Fargs = al_nth(6, K),
            xa_air_rt_step_cond(RestE, Tb, Targs, Fb, Fargs, Krem, xa_air_rt_open_blk(MidB, nil, nil, St));
            false -> case (Kt =:= 'k-if-enter') of
                true -> ThenS = al_nth(1, K),
                ElseS = al_nth(2, K),
                HasElse = al_nth(3, K),
                PreSids_1 = al_nth(4, K),
                PreVals_1 = al_nth(5, K),
                ThenB = al_nth(6, K),
                ElseB = al_nth(7, K),
                xa_air_rt_step(
                    [stmt, ThenS],
                    al_cons(['k-if-then', ElseS, HasElse, PreSids_1, PreVals_1, ThenB, ElseB], Krem),
                    xa_air_rt_open_blk(ThenB, nil, nil, St)
                );
                false -> case (Kt =:= 'k-if-expr-enter') of
                    true -> ThenE = al_nth(1, K),
                    ElseE = al_nth(2, K),
                    PreSids_2 = al_nth(3, K),
                    PreVals_2 = al_nth(4, K),
                    ThenB_1 = al_nth(5, K),
                    ElseB_1 = al_nth(6, K),
                    xa_air_rt_step(
                        [expr, ThenE],
                        al_cons(['k-if-expr-then', ElseE, ElseB_1, PreSids_2, PreVals_2], Krem),
                        xa_air_rt_open_blk(ThenB_1, nil, nil, St)
                    );
                    false -> xa_air_rt_apply_k_unit_loop(Kt, K, Krem, St)
                end
            end
        end
    end.

%% Resumes the while-loop unit continuations of xa-air-rt-apply-k-unit (body entry and back-edge/exit); errors on any other kont.
% local
xa_air_rt_apply_k_unit_loop(Kt, K, Krem, St) ->
    case (Kt =:= 'k-while-enter') of
        true -> HdrB = al_nth(1, K),
        BodyB = al_nth(2, K),
        AfterB = al_nth(3, K),
        MutSids = al_nth(4, K),
        AfterParams = al_nth(5, K),
        AfterSvals = al_nth(6, K),
        SavedLoops = al_nth(7, K),
        Body = al_nth(8, K),
        HasBrk = al_nth(9, K),
        LoopRec = [HdrB, AfterB, MutSids],
        St2 = xa_air_rt_open_blk(BodyB, nil, nil, xa_air_rt_st_set_loops(St, al_cons(LoopRec, SavedLoops))),
        xa_air_rt_step(
            [stmt, al_cons(progn, Body)],
            al_cons(['k-while-body-end', HdrB, AfterB, MutSids, AfterParams, AfterSvals, SavedLoops, HasBrk], Krem),
            St2
        );
        false -> case (Kt =:= 'k-while-body-end') of
            true -> HdrB_1 = al_nth(1, K),
            AfterB_1 = al_nth(2, K),
            MutSids_1 = al_nth(3, K),
            AfterParams_1 = al_nth(4, K),
            AfterSvals_1 = al_nth(5, K),
            SavedLoops_1 = al_nth(6, K),
            HasBrk_1 = al_nth(7, K),
            St0 = xa_air_rt_st_set_loops(St, SavedLoops_1),
            St1 = case al_truthy(xa_air_rt_st_open_p(St0)) of
                true -> xa_air_rt_close_with_jump(HdrB_1, xa_air_rt_sids_ops(MutSids_1, xa_air_rt_st_svals(St0), nil), St0);
                false -> St0
            end,
            case al_truthy(HasBrk_1) of
                true ->
                    xa_air_rt_apply_k_unit(
                        Krem,
                        xa_air_rt_open_blk(AfterB_1, AfterParams_1, nil, xa_air_rt_st_set_svals(St1, AfterSvals_1))
                    );
                false -> xa_air_rt_apply_k_unit(Krem, St1)
            end;
            false -> error("xa-air-rt: unexpected unit kont")
        end
    end.

%% Resumes value-receiving continuations for argument evaluation, n-ary folds, short-circuit logic, set!, let, if, and while.
xa_air_rt_apply_k_val(ValPair, Kstk, St) ->
    K = al_car(Kstk),
    Krem = al_cdr(Kstk),
    Kt = al_car(K),
    Op = al_car(ValPair),
    Ty = al_cdr(ValPair),
    case (Kt =:= 'k-args') of
        true -> FnKind = al_nth(1, K),
        Extra = al_nth(2, K),
        RemExprs = al_nth(3, K),
        AccPairs = al_cons(ValPair, al_nth(4, K)),
        IsStmt = al_nth(5, K),
        case (is_list(RemExprs) andalso RemExprs =/= []) of
            true ->
                xa_air_rt_step(
                    [expr, al_car(RemExprs)],
                    al_cons(['k-args', FnKind, Extra, al_cdr(RemExprs), AccPairs, IsStmt], Krem),
                    St
                );
            false ->
                Vals = lists:reverse(AccPairs),
                case al_truthy(IsStmt) of
                    true -> xa_air_rt_apply_k_unit(Krem, xa_air_rt_finish_stmt_call(FnKind, Extra, Vals, St));
                    false ->
                        Res = xa_air_rt_finish_expr_call(FnKind, Extra, Vals, St),
                        xa_air_rt_apply_k_val(al_car(Res), Krem, al_cdr(Res))
                end
        end;
        false -> case (Kt =:= 'k-fold') of
            true -> AirOp = al_nth(1, K),
            OutTy = al_nth(2, K),
            RemExprs_1 = al_nth(3, K),
            PrevPair = al_nth(4, K),
            Res_1 = case (PrevPair =:= nil orelse PrevPair =:= []) of
                true -> al_cons(ValPair, St);
                false -> xa_air_rt_emit1("fl_", OutTy, AirOp, [al_car(PrevPair), Op], St)
            end,
            case (is_list(RemExprs_1) andalso RemExprs_1 =/= []) of
                true ->
                    xa_air_rt_step(
                        [expr, al_car(RemExprs_1)],
                        al_cons(['k-fold', AirOp, OutTy, al_cdr(RemExprs_1), al_car(Res_1)], Krem),
                        al_cdr(Res_1)
                    );
                false -> xa_air_rt_apply_k_val(al_car(Res_1), Krem, al_cdr(Res_1))
            end;
            false -> case (Kt =:= 'k-and-first') of
                true -> RemExprs_2 = al_nth(1, K),
                case (RemExprs_2 =:= nil orelse RemExprs_2 =:= []) of
                    true -> xa_air_rt_apply_k_val(ValPair, Krem, St);
                    false -> case (Ty =:= "b1") of
                        true -> Brt = xa_air_rt_fresh_blk("andt_", St),
                        Tb = al_car(Brt),
                        Brj = xa_air_rt_fresh_blk("andj_", al_cdr(Brt)),
                        Jb = al_car(Brj),
                        _Th1 = Brj,
                        _Th2 = al_cdr(_Th1),
                        _Th3 = xa_air_rt_close_blk(
                            xa_air_mk_term("br", [Op, ['blk-ref', Tb, nil], ['blk-ref', Jb, [Op]]], nil, nil),
                            _Th2
                        ),
                        _Th4 = xa_air_rt_open_blk(Tb, nil, nil, _Th3),
                        xa_air_rt_step(
                            [expr, al_car(RemExprs_2)],
                            al_cons(['k-logic-rest', 'and', al_cdr(RemExprs_2), Jb], Krem),
                            _Th4
                        );
                        false -> xa_air_rt_step(
                            [expr, al_car(RemExprs_2)],
                            al_cons(['k-fold', "l.and", Ty, al_cdr(RemExprs_2), ValPair], Krem),
                            St
                        )
                    end
                end;
                false -> xa_air_rt_apply_k_val_logic(Kt, K, Krem, Op, Ty, ValPair, St)
            end
        end
    end.

%% Resumes the short-circuit or and logic-chain value continuations of xa-air-rt-apply-k-val, plus set! stores.
% local
xa_air_rt_apply_k_val_logic(Kt, K, Krem, Op, Ty, ValPair, St) ->
    case (Kt =:= 'k-or-first') of
        true -> RemExprs = al_nth(1, K),
        case (RemExprs =:= nil orelse RemExprs =:= []) of
            true -> xa_air_rt_apply_k_val(ValPair, Krem, St);
            false -> case (Ty =:= "b1") of
                true -> Brf = xa_air_rt_fresh_blk("orf_", St),
                Fb = al_car(Brf),
                Brj = xa_air_rt_fresh_blk("orj_", al_cdr(Brf)),
                Jb = al_car(Brj),
                _Th1 = Brj,
                _Th2 = al_cdr(_Th1),
                _Th3 = xa_air_rt_close_blk(
                    xa_air_mk_term("br", [Op, ['blk-ref', Jb, [Op]], ['blk-ref', Fb, nil]], nil, nil),
                    _Th2
                ),
                _Th4 = xa_air_rt_open_blk(Fb, nil, nil, _Th3),
                xa_air_rt_step(
                    [expr, al_car(RemExprs)],
                    al_cons(['k-logic-rest', 'or', al_cdr(RemExprs), Jb], Krem),
                    _Th4
                );
                false -> xa_air_rt_step(
                    [expr, al_car(RemExprs)],
                    al_cons(['k-fold', "l.or", Ty, al_cdr(RemExprs), ValPair], Krem),
                    St
                )
            end
        end;
        false -> case (Kt =:= 'k-logic-rest') of
            true -> Lkind = al_nth(1, K),
            RemExprs_1 = al_nth(2, K),
            Jb_1 = al_nth(3, K),
            case (RemExprs_1 =:= nil orelse RemExprs_1 =:= []) of
                true ->
                    Vr = xa_air_rt_fresh_val("lg_", St),
                    Vn = al_car(Vr),
                    _Th1_1 = xa_air_rt_close_with_jump(Jb_1, [Op], al_cdr(Vr)),
                    _Th2_1 = xa_air_rt_open_blk(Jb_1, [[Vn, "b1", nil]], nil, _Th1_1),
                    xa_air_rt_apply_k_val(al_cons([var, Vn], "b1"), Krem, _Th2_1);
                false ->
                    Brn = xa_air_rt_fresh_blk("lgn_", St),
                    Nb = al_car(Brn),
                    St1 = al_cdr(Brn),
                    Tref = case (Lkind =:= 'and') of
                        true -> ['blk-ref', Nb, nil];
                        false -> ['blk-ref', Jb_1, [Op]]
                    end,
                    Fref = case (Lkind =:= 'and') of
                        true -> ['blk-ref', Jb_1, [Op]];
                        false -> ['blk-ref', Nb, nil]
                    end,
                    _Th1_2 = St1,
                    _Th2_2 = xa_air_rt_close_blk(xa_air_mk_term("br", [Op, Tref, Fref], nil, nil), _Th1_2),
                    _Th3_1 = xa_air_rt_open_blk(Nb, nil, nil, _Th2_2),
                    xa_air_rt_step(
                        [expr, al_car(RemExprs_1)],
                        al_cons(['k-logic-rest', Lkind, al_cdr(RemExprs_1), Jb_1], Krem),
                        _Th3_1
                    )
            end;
            false -> case (Kt =:= 'k-set') of
                true -> Nm = al_nth(1, K),
                H = xa_sb_get(Nm, xa_air_rt_st_env(St)),
                Sid = case (H =:= nil orelse H =:= []) of
                    true -> error(("xa-air-rt: set! unbound " ++ Nm));
                    false -> al_cdr(H)
                end,
                St1_1 = xa_air_rt_st_set_svals(St, xa_sb_put(Sid, Op, xa_air_rt_st_svals(St))),
                xa_air_rt_apply_k_unit(Krem, St1_1);
                false -> xa_air_rt_apply_k_val_bind(Kt, K, Krem, Op, Ty, ValPair, St)
            end
        end
    end.

%% Resumes the let-binding, branch-condition and if-expression value continuations of xa-air-rt-apply-k-val;
%% errors on any other kont.
% local
xa_air_rt_apply_k_val_bind(Kt, K, Krem, Op, Ty, ValPair, St) ->
    case (Kt =:= 'k-let-step') of
        true -> IsSeq = al_nth(1, K),
        RemBs = al_nth(2, K),
        DoneBs = al_cons([al_nth(7, K), al_nth(8, K), Op], al_nth(3, K)),
        Body = al_nth(4, K),
        SavedEnv = al_nth(5, K),
        SavedAsids = al_nth(6, K),
        St1 = case al_truthy(IsSeq) of
            true -> xa_air_rt_bind_slot(al_nth(7, K), al_nth(8, K), Op, St);
            false -> St
        end,
        case (is_list(RemBs) andalso RemBs =/= []) of
            true ->
                Nb = al_car(RemBs),
                Nnm = xa_air_ident_str(al_nth(0, Nb)),
                Nty = xa_air_rt_parse_ty(al_nth(1, Nb)),
                xa_air_rt_step(
                    [expr, al_nth(2, Nb)],
                    al_cons(['k-let-step', IsSeq, al_cdr(RemBs), DoneBs, Body, SavedEnv, SavedAsids, Nnm, Nty], Krem),
                    St1
                );
            false ->
                St2 = case al_truthy(IsSeq) of
                    true -> St1;
                    false -> xa_air_rt_bind_list_slots(lists:reverse(DoneBs), St1)
                end,
                xa_air_rt_step(
                    [stmt, al_cons(progn, Body)],
                    al_cons(['k-let-end', SavedEnv, SavedAsids], Krem),
                    St2
                )
        end;
        false -> case (Kt =:= 'k-br-cond') of
            true -> Tb = al_nth(1, K),
            Targs = al_nth(2, K),
            Fb = al_nth(3, K),
            Fargs = al_nth(4, K),
            xa_air_rt_apply_k_unit(
                Krem,
                xa_air_rt_close_blk(
                    xa_air_mk_term("br", [Op, ['blk-ref', Tb, Targs], ['blk-ref', Fb, Fargs]], nil, nil),
                    St
                )
            );
            false -> case (Kt =:= 'k-if-expr-then') of
                true -> ElseE = al_nth(1, K),
                ElseB = al_nth(2, K),
                PreSids = al_nth(3, K),
                PreVals = al_nth(4, K),
                ThenEndB = xa_air_rt_st_bname(St),
                ThenEndVals = xa_air_rt_st_svals(St),
                St0 = xa_air_rt_close_with_jump("__pending__", nil, St),
                St1_1 = xa_air_rt_open_blk(ElseB, nil, nil, xa_air_rt_st_set_svals(St0, PreVals)),
                xa_air_rt_step(
                    [expr, ElseE],
                    al_cons(['k-if-expr-else', PreSids, PreVals, ThenEndB, ThenEndVals, ValPair], Krem),
                    St1_1
                );
                false -> case (Kt =:= 'k-if-expr-else') of
                    true -> PreSids_1 = al_nth(1, K),
                    PreVals_1 = al_nth(2, K),
                    ThenEndB_1 = al_nth(3, K),
                    ThenEndVals_1 = al_nth(4, K),
                    ThenPair = al_nth(5, K),
                    ThenOp = al_car(ThenPair),
                    Rty = al_cdr(ThenPair),
                    Jr = xa_air_rt_fresh_blk("iej_", St),
                    JoinB = al_car(Jr),
                    St1_2 = al_cdr(Jr),
                    DiffSids = xa_air_rt_diff_sids_loop(PreSids_1, ThenEndVals_1, xa_air_rt_st_svals(St1_2), nil),
                    ThenArgs = al_cons(ThenOp, xa_air_rt_sids_ops(DiffSids, ThenEndVals_1, nil)),
                    ElseArgs = al_cons(Op, xa_air_rt_sids_ops(DiffSids, xa_air_rt_st_svals(St1_2), nil)),
                    St2_1 = xa_air_rt_close_with_jump(JoinB, ElseArgs, St1_2),
                    Nfblks = xa_air_rt_patch_last_jump(xa_air_rt_st_fblks(St2_1), ThenEndB_1, JoinB, ThenArgs),
                    St3 = xa_air_rt_st_set_blk(St2_1, nil, nil, nil, nil, nil, Nfblks),
                    Vr = xa_air_rt_fresh_val("ie_", St3),
                    Rvn = al_car(Vr),
                    Jpr = xa_air_rt_mk_blk_params(
                        DiffSids,
                        "jep_",
                        xa_air_rt_st_stys(al_cdr(Vr)),
                        al_cdr(Vr),
                        nil,
                        ThenEndVals_1
                    ),
                    Jparams = al_cons([Rvn, Rty, nil], al_nth(0, Jpr)),
                    St4 = xa_air_rt_open_blk(JoinB, Jparams, nil, xa_air_rt_st_set_svals(al_nth(2, Jpr), al_nth(1, Jpr))),
                    xa_air_rt_apply_k_val(al_cons([var, Rvn], Rty), Krem, St4);
                    false -> error("xa-air-rt: unexpected val kont")
                end
            end
        end
    end.

%% Commits a batch of evaluated (name ty operand) bindings into the lexical environment (parallel let / let-mv).
xa_air_rt_bind_list_slots(Items, St) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> St;
        false ->
            It = al_car(Items),
            xa_air_rt_bind_list_slots(
                al_cdr(Items),
                xa_air_rt_bind_slot(al_nth(0, It), al_nth(1, It), al_nth(2, It), St)
            )
    end.

%% Evaluates an argument expression list left-to-right in CPS before finalizing a statement or expression call.
xa_air_rt_eval_args(Kind, Extra, Exprs, IsStmt, Kstk, St) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true ->
            case al_truthy(IsStmt) of
                true -> xa_air_rt_apply_k_unit(Kstk, xa_air_rt_finish_stmt_call(Kind, Extra, nil, St));
                false ->
                    Res = xa_air_rt_finish_expr_call(Kind, Extra, nil, St),
                    xa_air_rt_apply_k_val(al_car(Res), Kstk, al_cdr(Res))
            end;
        false ->
            xa_air_rt_step(
                [expr, al_car(Exprs)],
                al_cons(['k-args', Kind, Extra, al_cdr(Exprs), nil, IsStmt], Kstk),
                St
            )
    end.

%% Lowers one value-producing Alien-S v2 expression (literals, vars, TC/heap regs, ALU, loads, calls, if-expr) via CPS.
xa_air_rt_step_expr(Form, Kstk, St) ->
    case is_float(Form) of
        true -> xa_air_rt_apply_k_val(al_cons(['imm-f', al_str(Form)], "f64"), Kstk, St);
        false -> case is_number(Form) of
            true -> xa_air_rt_apply_k_val(al_cons(['imm-i', Form], "i64"), Kstk, St);
            false -> case is_atom(Form) of
                true -> Nm = al_str(Form),
                Res = xa_air_rt_eval_var(Nm, St),
                xa_air_rt_apply_k_val(Res, Kstk, St);
                false -> case is_list(Form) of
                    true -> Res_1 = xa_air_rt_emit1("cs_", "val", "h.const", [['imm-str', Form]], St),
                    xa_air_rt_apply_k_val(al_car(Res_1), Kstk, al_cdr(Res_1));
                    false -> case (not ((is_list(Form) andalso Form =/= []) andalso al_truthy(xa_air_proper_list_p(Form)))) of
                        true -> error("xa-air-rt: invalid expr");
                        false -> Hd = xa_air_rt_kw_str(al_car(Form)),
                        case (Hd =:= "nil") of
                            true -> Res_2 = xa_air_rt_emit1("cn_", "val", "h.const", [['imm-nil']], St),
                            xa_air_rt_apply_k_val(al_car(Res_2), Kstk, al_cdr(Res_2));
                            false -> case (Hd =:= "true") of
                                true -> Res_3 = xa_air_rt_emit1("ct_", "val", "h.const", [['imm-t']], St),
                                xa_air_rt_apply_k_val(al_car(Res_3), Kstk, al_cdr(Res_3));
                                false -> case (Hd =:= "f") of
                                    true -> Fr = xa_air_parse_operand_f(al_nth(1, Form)),
                                    case al_truthy(xa_air_err_p(Fr)) of
                                        true -> error(al_cdr(Fr));
                                        false -> xa_air_rt_apply_k_val(al_cons(al_cdr(Fr), "f64"), Kstk, St)
                                    end;
                                    false -> case (Hd =:= "arch-id") of
                                        true -> Aid = case al_truthy(xa_air_rt_in_list_p("aarch64", xa_air_rt_target_chain(xa_air_rt_st_target(St)))) of
                                            true -> 1;
                                            false -> 0
                                        end,
                                        xa_air_rt_apply_k_val(al_cons(['imm-i', Aid], "i64"), Kstk, St);
                                        false -> case (Hd =:= "alloca") of
                                            true -> Sz = al_nth(1, Form),
                                            case (is_number(Sz) andalso (not is_float(Sz))) of
                                                true -> xa_air_rt_eval_args(alloca, nil, [Sz], nil, Kstk, St);
                                                false -> error("xa-air-rt: alloca size must be integer constant")
                                            end;
                                            false -> case (Hd =:= "sym") of
                                                true -> Sn = xa_air_rt_lbl_str(al_nth(1, Form)),
                                                Res_4 = xa_air_rt_emit1("cs_", "val", "h.const", [['imm-sym', Sn]], St),
                                                xa_air_rt_apply_k_val(al_car(Res_4), Kstk, al_cdr(Res_4));
                                                false -> case (Hd =:= "data") of
                                                    true -> Dn = xa_air_rt_lbl_str(al_nth(1, Form)),
                                                    Res_5 = xa_air_rt_emit1("cd_", "val", "h.const", [['imm-data', Dn]], St),
                                                    xa_air_rt_apply_k_val(al_car(Res_5), Kstk, al_cdr(Res_5));
                                                    false -> case (Hd =:= "hp-get") of
                                                        true -> Res_6 = xa_air_rt_emit1("hp_", "i64", "l.hp.get", nil, St),
                                                        xa_air_rt_apply_k_val(al_car(Res_6), Kstk, al_cdr(Res_6));
                                                        false -> case (Hd =:= "hl-get") of
                                                            true -> Res_7 = xa_air_rt_emit1("hl_", "i64", "l.hl.get", nil, St),
                                                            xa_air_rt_apply_k_val(al_car(Res_7), Kstk, al_cdr(Res_7));
                                                            false -> case (Hd =:= "fp-get") of
                                                                true -> Res_8 = xa_air_rt_emit1("fp_", "i64", "l.fp.get", nil, St),
                                                                xa_air_rt_apply_k_val(al_car(Res_8), Kstk, al_cdr(Res_8));
                                                                false -> case (Hd =:= "cycles") of
                                                                    true -> Res_9 = xa_air_rt_emit1("cy_", "i64", "l.cycles", nil, St),
                                                                    xa_air_rt_apply_k_val(al_car(Res_9), Kstk, al_cdr(Res_9));
                                                                    false -> case (Hd =:= "clo-self") of
                                                                        true -> Res_10 = xa_air_rt_emit1("cs_", "val", "l.clo.self", nil, St),
                                                                        xa_air_rt_apply_k_val(al_car(Res_10), Kstk, al_cdr(Res_10));
                                                                        false -> case (Hd =:= "sym-addr") of
                                                                            true -> Lbl = xa_air_rt_lbl_str(al_nth(1, Form)),
                                                                            Res_11 = xa_air_rt_emit1("sa_", "i64", "l.sym.addr", [['imm-sym', Lbl]], St),
                                                                            xa_air_rt_apply_k_val(al_car(Res_11), Kstk, al_cdr(Res_11));
                                                                            false -> case (Hd =:= "tc-load") of
                                                                                true -> Sname = xa_air_rt_kw_str(al_nth(1, Form)),
                                                                                Sty = xa_air_rt_tc_slot_ty(Sname),
                                                                                Res_12 = xa_air_rt_emit1("tc_", Sty, "l.tc.load", [['imm-type', Sty], ['imm-sym', Sname]], St),
                                                                                xa_air_rt_apply_k_val(al_car(Res_12), Kstk, al_cdr(Res_12));
                                                                                false -> xa_air_rt_step_expr_alu(Hd, Form, Kstk, St)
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

%% Lowers the conversion, unary, ALU, comparison, select and fma expression ops of xa-air-rt-step-expr.
% local
xa_air_rt_step_expr_alu(Hd, Form, Kstk, St) ->
    case ((Hd =:= "val->i64") orelse
        (Hd =:= "i64->val") orelse
        (Hd =:= "ptr->i64") orelse
        (Hd =:= "i64->ptr") orelse
        (Hd =:= "fix-word") orelse
        (Hd =:= "neg") orelse
        (Hd =:= "not") orelse
        (Hd =:= "fsqrt") orelse
        (Hd =:= "ffloor") orelse
        (Hd =:= "fceil") orelse
        (Hd =:= "ftrunc") orelse
        (Hd =:= "i64->f64") orelse
        (Hd =:= "f64->i64") orelse
        (Hd =:= "f32->f64") orelse
        (Hd =:= "f64->f32") orelse
        (Hd =:= "popcnt") orelse
        (Hd =:= "popcnt-swar") orelse
        (Hd =:= "clz") orelse
        (Hd =:= "ctz") orelse
        (Hd =:= "bswap32") orelse
        (Hd =:= "bswap64")) of
        true -> xa_air_rt_eval_args(unop, Hd, [al_nth(1, Form)], nil, Kstk, St);
        false -> case (Hd =:= "f64->bits") of
            true -> xa_air_rt_eval_args('ty-unop', al_cons("l.bitcast", "i64"), [al_nth(1, Form)], nil, Kstk, St);
            false -> case (Hd =:= "bits->f64") of
                true -> xa_air_rt_eval_args('ty-unop', al_cons("l.bitcast", "f64"), [al_nth(1, Form)], nil, Kstk, St);
                false -> case (Hd =:= "f32->bits") of
                    true -> xa_air_rt_eval_args('ty-unop', al_cons("l.bitcast", "i32"), [al_nth(1, Form)], nil, Kstk, St);
                    false -> case (Hd =:= "bits->f32") of
                        true -> xa_air_rt_eval_args('ty-unop', al_cons("l.bitcast", "f32"), [al_nth(1, Form)], nil, Kstk, St);
                        false -> case ((Hd =:= "zext") orelse (Hd =:= "sext") orelse (Hd =:= "trunc")) of
                            true -> Mty = xa_air_rt_parse_ty(al_nth(1, Form)),
                            Aop = ("l." ++ Hd),
                            xa_air_rt_eval_args('ty-unop', al_cons(Aop, Mty), [al_nth(2, Form)], nil, Kstk, St);
                            false -> case ((Hd =:= "-") andalso (xa_list_len(Form) =:= 2)) of
                                true -> xa_air_rt_eval_args(unop, "neg", [al_nth(1, Form)], nil, Kstk, St);
                                false -> case (Hd =:= "and") of
                                    true -> case al_null(al_cdr(Form)) of
                                        true ->
                                            Res = xa_air_rt_emit1("tr_", "b1", "l.eq", [['imm-i', 0], ['imm-i', 0]], St),
                                            xa_air_rt_apply_k_val(al_car(Res), Kstk, al_cdr(Res));
                                        false -> xa_air_rt_step([expr, al_nth(1, Form)], al_cons(['k-and-first', al_cdr(al_cdr(Form))], Kstk), St)
                                    end;
                                    false -> case (Hd =:= "or") of
                                        true -> case al_null(al_cdr(Form)) of
                                            true ->
                                                Res_1 = xa_air_rt_emit1("fl_", "b1", "l.eq", [['imm-i', 0], ['imm-i', 1]], St),
                                                xa_air_rt_apply_k_val(al_car(Res_1), Kstk, al_cdr(Res_1));
                                            false -> xa_air_rt_step([expr, al_nth(1, Form)], al_cons(['k-or-first', al_cdr(al_cdr(Form))], Kstk), St)
                                        end;
                                        false -> case (not al_null(xa_air_rt_bin_alu_op(Hd))) of
                                            true -> Aop_1 = xa_air_rt_bin_alu_op(Hd),
                                            case (xa_list_len(Form) > 3) of
                                                true ->
                                                    xa_air_rt_step(
                                                        [expr, al_nth(1, Form)],
                                                        al_cons(['k-fold', Aop_1, "i64", al_cdr(al_cdr(Form)), nil], Kstk),
                                                        St
                                                    );
                                                false -> xa_air_rt_eval_args(binop, [Aop_1, "i64"], [al_nth(1, Form), al_nth(2, Form)], nil, Kstk, St)
                                            end;
                                            false -> case (not al_null(xa_air_rt_fbin_op(Hd))) of
                                                true -> Fpair = xa_air_rt_fbin_op(Hd),
                                                case (xa_list_len(Form) > 3) of
                                                    true ->
                                                        xa_air_rt_step(
                                                            [expr, al_nth(1, Form)],
                                                            al_cons(['k-fold', al_nth(0, Fpair), al_nth(1, Fpair), al_cdr(al_cdr(Form)), nil], Kstk),
                                                            St
                                                        );
                                                    false -> xa_air_rt_eval_args(binop, Fpair, [al_nth(1, Form), al_nth(2, Form)], nil, Kstk, St)
                                                end;
                                                false -> case (not al_null(xa_air_rt_cmp_op(Hd))) of
                                                    true -> xa_air_rt_eval_args(
                                                        binop,
                                                        [xa_air_rt_cmp_op(Hd), "b1"],
                                                        [al_nth(1, Form), al_nth(2, Form)],
                                                        nil,
                                                        Kstk,
                                                        St
                                                    );
                                                    false -> case (not al_null(xa_air_rt_fcmp_op(Hd))) of
                                                        true -> xa_air_rt_eval_args(fcmp, xa_air_rt_fcmp_op(Hd), [al_nth(1, Form), al_nth(2, Form)], nil, Kstk, St);
                                                        false -> case (Hd =:= "rotr32") of
                                                            true -> xa_air_rt_eval_args(rotr32, nil, [al_nth(1, Form), al_nth(2, Form)], nil, Kstk, St);
                                                            false -> case (Hd =:= "mulh") of
                                                                true -> xa_air_rt_eval_args(binop, ["l.mulh", "i64"], [al_nth(1, Form), al_nth(2, Form)], nil, Kstk, St);
                                                                false -> case (Hd =:= "umulh") of
                                                                    true -> xa_air_rt_eval_args(binop, ["l.umulh", "i64"], [al_nth(1, Form), al_nth(2, Form)], nil, Kstk, St);
                                                                    false -> case (Hd =:= "ptr+") of
                                                                        true -> xa_air_rt_eval_args('ptr+', nil, [al_nth(1, Form), al_nth(2, Form)], nil, Kstk, St);
                                                                        false -> case (Hd =:= "select") of
                                                                            true -> case ((xa_list_len(Form) =:= 4) andalso
                                                                                al_truthy(xa_air_rt_b1_expr_p(al_nth(1, Form))) andalso
                                                                                al_truthy(xa_air_rt_int_lit_p(al_nth(2, Form))) andalso
                                                                                al_truthy(xa_air_rt_int_lit_p(al_nth(3, Form))) andalso
                                                                                (al_nth(2, Form) == 1) andalso
                                                                                (al_nth(3, Form) == 0)) of
                                                                                true -> xa_air_rt_eval_args('ty-unop', al_cons("l.zext", "i64"), [al_nth(1, Form)], nil, Kstk, St);
                                                                                false -> xa_air_rt_eval_args(select, nil, [al_nth(1, Form), al_nth(2, Form), al_nth(3, Form)], nil, Kstk, St)
                                                                            end;
                                                                            false -> case (Hd =:= "fma") of
                                                                                true -> xa_air_rt_eval_args(fma, "f64", [al_nth(1, Form), al_nth(2, Form), al_nth(3, Form)], nil, Kstk, St);
                                                                                false -> case (Hd =:= "f32-fma") of
                                                                                    true -> xa_air_rt_eval_args(fma, "f32", [al_nth(1, Form), al_nth(2, Form), al_nth(3, Form)], nil, Kstk, St);
                                                                                    false -> case (Hd =:= "fmsub") of
                                                                                        true -> xa_air_rt_eval_args(
                                                                                            fmsub,
                                                                                            "f64",
                                                                                            [al_nth(1, Form), al_nth(2, Form), al_nth(3, Form)],
                                                                                            nil,
                                                                                            Kstk,
                                                                                            St
                                                                                        );
                                                                                        false -> case (Hd =:= "f32-fmsub") of
                                                                                            true -> xa_air_rt_eval_args(
                                                                                                fmsub,
                                                                                                "f32",
                                                                                                [al_nth(1, Form), al_nth(2, Form), al_nth(3, Form)],
                                                                                                nil,
                                                                                                Kstk,
                                                                                                St
                                                                                            );
                                                                                            false -> case (Hd =:= "f16-widen") of
                                                                                                true -> xa_air_rt_eval_args(f16, al_cons("l.f16.widen", "f32"), [al_nth(1, Form)], nil, Kstk, St);
                                                                                                false -> case (Hd =:= "f16-narrow") of
                                                                                                    true -> xa_air_rt_eval_args(f16, al_cons("l.f16.narrow", "i64"), [al_nth(1, Form)], nil, Kstk, St);
                                                                                                    false -> xa_air_rt_step_expr_mem(Hd, Form, Kstk, St)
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

%% Lowers the if-expression, slice, load, atomic, call and syscall expression ops of xa-air-rt-step-expr.
% local
xa_air_rt_step_expr_mem(Hd, Form, Kstk, St) ->
    case (Hd =:= "if") of
        true -> Ce = al_nth(1, Form),
        Te = al_nth(2, Form),
        Ee = al_nth(3, Form),
        case (al_truthy(xa_air_rt_int_lit_p(Te)) andalso
            al_truthy(xa_air_rt_int_lit_p(Ee)) andalso
            (Te == 1) andalso
            (Ee == 0) andalso
            (is_list(Ce) andalso Ce =/= []) andalso
            al_truthy(xa_air_proper_list_p(Ce)) andalso
            ((not al_null(xa_air_rt_cmp_op(xa_air_rt_kw_str(al_car(Ce))))) orelse
                (not al_null(xa_air_rt_fcmp_op(xa_air_rt_kw_str(al_car(Ce))))))) of
            true -> xa_air_rt_eval_args('ty-unop', al_cons("l.zext", "i64"), [Ce], nil, Kstk, St);
            false ->
                PreSids = xa_air_rt_st_asids(St),
                PreVals = xa_air_rt_st_svals(St),
                Brt = xa_air_rt_fresh_blk("iet_", St),
                ThenB = al_car(Brt),
                Bre = xa_air_rt_fresh_blk("iee_", al_cdr(Brt)),
                ElseB = al_car(Bre),
                xa_air_rt_step_cond(
                    Ce,
                    ThenB,
                    nil,
                    ElseB,
                    nil,
                    al_cons(['k-if-expr-enter', Te, Ee, PreSids, PreVals, ThenB, ElseB], Kstk),
                    al_cdr(Bre)
                )
        end;
        false -> case (Hd =:= "xa-s-byte-at") of
            true -> xa_air_rt_eval_args(
                's-byte-at',
                xa_air_rt_kw_str(al_nth(1, Form)),
                al_cdr(al_cdr(Form)),
                nil,
                Kstk,
                St
            );
            false -> case (Hd =:= "xa-s-load-u64") of
                true -> xa_air_rt_eval_args(
                    's-load-u64',
                    xa_air_rt_kw_str(al_nth(1, Form)),
                    al_cdr(al_cdr(Form)),
                    nil,
                    Kstk,
                    St
                );
                false -> case (Hd =:= "xa-s-load-w") of
                    true -> xa_air_rt_eval_args(
                        's-load-w',
                        [al_nth(1, Form), al_nth(2, Form), xa_air_rt_kw_str(al_nth(3, Form))],
                        al_cdr(al_cdr(al_cdr(al_cdr(Form)))),
                        nil,
                        Kstk,
                        St
                    );
                    false -> case (Hd =:= "xa-s-mmio-load") of
                        true -> xa_air_rt_eval_args('s-mmio-load', al_nth(1, Form), al_cdr(al_cdr(Form)), nil, Kstk, St);
                        false -> case (Hd =:= "xa-s-atomic-load") of
                            true -> xa_air_rt_eval_args('s-atomic-load', al_nth(1, Form), al_cdr(al_cdr(Form)), nil, Kstk, St);
                            false -> case (Hd =:= "xa-s-atomic-cas") of
                                true -> xa_air_rt_eval_args('s-atomic-cas', al_nth(1, Form), al_cdr(al_cdr(Form)), nil, Kstk, St);
                                false -> case (Hd =:= "xa-s-atomic-xadd") of
                                    true -> xa_air_rt_eval_args('s-atomic-xadd', al_nth(1, Form), al_cdr(al_cdr(Form)), nil, Kstk, St);
                                    false -> case ((Hd =:= "xa-s-call-leaf") orelse (Hd =:= "xa-s-call-leaf-sync")) of
                                        true -> xa_air_rt_eval_args(
                                            's-call-leaf',
                                            al_cons(xa_air_rt_lbl_str(al_nth(1, Form)), (Hd =:= "xa-s-call-leaf-sync")),
                                            al_cdr(al_cdr(Form)),
                                            nil,
                                            Kstk,
                                            St
                                        );
                                        false -> case (Hd =:= "load") of
                                            true -> Mty = xa_air_rt_parse_ty(al_nth(1, Form)),
                                            Fm = xa_air_rt_fold_mem(Mty, al_nth(2, Form), al_nth(3, Form)),
                                            case (al_car(Fm) =:= loadx) of
                                                true ->
                                                    xa_air_rt_eval_args(
                                                        loadx,
                                                        [Mty, al_nth(3, Fm), al_nth(4, Fm)],
                                                        [al_nth(1, Fm), al_nth(2, Fm)],
                                                        nil,
                                                        Kstk,
                                                        St
                                                    );
                                                false -> xa_air_rt_eval_args(load, Mty, [al_nth(1, Fm), al_nth(2, Fm)], nil, Kstk, St)
                                            end;
                                            false -> case (Hd =:= "load-acq") of
                                                true -> Mty_1 = xa_air_rt_parse_ty(al_nth(1, Form)),
                                                xa_air_rt_eval_args('load-acq', Mty_1, [al_nth(2, Form), al_nth(3, Form)], nil, Kstk, St);
                                                false -> case (Hd =:= "load-vol") of
                                                    true -> Mty_2 = xa_air_rt_parse_ty(al_nth(1, Form)),
                                                    xa_air_rt_eval_args('load-vol', Mty_2, [al_nth(2, Form), al_nth(3, Form)], nil, Kstk, St);
                                                    false -> case (Hd =:= "isa") of
                                                        true -> Kind = al_nth(1, Form),
                                                        HasSr = (Kind =:= "a64-mrs"),
                                                        Sr = case al_truthy(HasSr) of
                                                            true -> al_nth(2, Form);
                                                            false -> nil
                                                        end,
                                                        Aforms = case al_truthy(HasSr) of
                                                            true -> al_cdr(al_cdr(al_cdr(Form)));
                                                            false -> al_cdr(al_cdr(Form))
                                                        end,
                                                        Attrs = xa_air_rt_isa_attrs(Kind, Sr, St),
                                                        xa_air_rt_eval_args('isa-expr', Attrs, Aforms, nil, Kstk, St);
                                                        false -> case (Hd =:= "xadd") of
                                                            true -> Mty_3 = xa_air_rt_parse_ty(al_nth(1, Form)),
                                                            xa_air_rt_eval_args(xadd, Mty_3, [al_nth(2, Form), al_nth(3, Form), al_nth(4, Form)], nil, Kstk, St);
                                                            false -> case (Hd =:= "xchg") of
                                                                true -> Mty_4 = xa_air_rt_parse_ty(al_nth(1, Form)),
                                                                xa_air_rt_eval_args(xchg, Mty_4, [al_nth(2, Form), al_nth(3, Form), al_nth(4, Form)], nil, Kstk, St);
                                                                false -> case (Hd =:= "loadx") of
                                                                    true -> Mty_5 = xa_air_rt_parse_ty(al_nth(1, Form)),
                                                                    Sc = al_nth(4, Form),
                                                                    Disp = al_nth(5, Form),
                                                                    xa_air_rt_eval_args(loadx, [Mty_5, Sc, Disp], [al_nth(2, Form), al_nth(3, Form)], nil, Kstk, St);
                                                                    false -> case (Hd =:= "call") of
                                                                        true -> xa_air_rt_eval_args(
                                                                            'call-expr',
                                                                            xa_air_rt_lbl_str(al_nth(1, Form)),
                                                                            al_cdr(al_cdr(Form)),
                                                                            nil,
                                                                            Kstk,
                                                                            St
                                                                        );
                                                                        false -> case (Hd =:= "call-clo") of
                                                                            true -> xa_air_rt_eval_args('call-clo-expr', nil, al_cdr(Form), nil, Kstk, St);
                                                                            false -> case (Hd =:= "call-rt") of
                                                                                true -> xa_air_rt_eval_args(
                                                                                    'call-rt-expr',
                                                                                    xa_air_rt_lbl_str(al_nth(1, Form)),
                                                                                    al_cdr(al_cdr(Form)),
                                                                                    nil,
                                                                                    Kstk,
                                                                                    St
                                                                                );
                                                                                false -> case (Hd =:= "call-ext") of
                                                                                    true -> xa_air_rt_eval_args(
                                                                                        'call-ext-expr',
                                                                                        [xa_air_rt_lbl_str(al_nth(1, Form)), al_nth(2, Form), "i64"],
                                                                                        al_cdr(al_cdr(al_cdr(Form))),
                                                                                        nil,
                                                                                        Kstk,
                                                                                        St
                                                                                    );
                                                                                    false -> case (Hd =:= "call-ext-raw") of
                                                                                        true -> xa_air_rt_eval_args(
                                                                                            'call-ext-raw-expr',
                                                                                            [xa_air_rt_lbl_str(al_nth(1, Form)), al_nth(2, Form), "i64"],
                                                                                            al_cdr(al_cdr(al_cdr(Form))),
                                                                                            nil,
                                                                                            Kstk,
                                                                                            St
                                                                                        );
                                                                                        false -> case (Hd =:= "call-ext-ty") of
                                                                                            true -> xa_air_rt_eval_args(
                                                                                                'call-ext-expr',
                                                                                                [xa_air_rt_lbl_str(al_nth(2, Form)), al_nth(3, Form), xa_air_rt_parse_ty(al_nth(1, Form))],
                                                                                                al_cdr(al_cdr(al_cdr(al_cdr(Form)))),
                                                                                                nil,
                                                                                                Kstk,
                                                                                                St
                                                                                            );
                                                                                            false -> case (Hd =:= "call-ext-raw-ty") of
                                                                                                true -> xa_air_rt_eval_args(
                                                                                                    'call-ext-raw-expr',
                                                                                                    [xa_air_rt_lbl_str(al_nth(2, Form)), al_nth(3, Form), xa_air_rt_parse_ty(al_nth(1, Form))],
                                                                                                    al_cdr(al_cdr(al_cdr(al_cdr(Form)))),
                                                                                                    nil,
                                                                                                    Kstk,
                                                                                                    St
                                                                                                );
                                                                                                false -> case (Hd =:= "sys") of
                                                                                                    true -> xa_air_rt_eval_args(
                                                                                                        'sys-expr',
                                                                                                        xa_air_rt_lbl_str(al_nth(1, Form)),
                                                                                                        al_cdr(al_cdr(Form)),
                                                                                                        nil,
                                                                                                        Kstk,
                                                                                                        St
                                                                                                    );
                                                                                                    false -> xa_air_rt_step_expr_simd(Hd, Form, Kstk, St)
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

%% Lowers the SIMD vector expression ops of xa-air-rt-step-expr; errors on any unsupported op.
% local
xa_air_rt_step_expr_simd(Hd, Form, Kstk, St) ->
    case (Hd =:= "vload") of
        true -> xa_air_rt_eval_args(
            vload,
            xa_air_rt_parse_ty(al_nth(1, Form)),
            [al_nth(2, Form), al_nth(3, Form)],
            nil,
            Kstk,
            St
        );
        false -> case ((Hd =:= "vadd") orelse
            (Hd =:= "vmul") orelse
            (Hd =:= "veq") orelse
            (Hd =:= "vgt") orelse
            (Hd =:= "vor") orelse
            (Hd =:= "vxor")) of
            true -> xa_air_rt_eval_args(
                vbin,
                case (Hd =:= "vadd") of
                    true -> "v.add";
                    false -> case (Hd =:= "vmul") of
                        true -> "v.mul";
                        false -> case (Hd =:= "vor") of
                            true -> "v.or";
                            false -> case (Hd =:= "vxor") of
                                true -> "v.xor";
                                false -> case (Hd =:= "vgt") of
                                    true -> "v.cmpgt";
                                    false -> "v.cmpeq"
                                end
                            end
                        end
                    end
                end,
                [al_nth(1, Form), al_nth(2, Form)],
                nil,
                Kstk,
                St
            );
            false -> case (Hd =:= "vfma") of
                true -> xa_air_rt_eval_args(vfma, nil, [al_nth(1, Form), al_nth(2, Form), al_nth(3, Form)], nil, Kstk, St);
                false -> case (Hd =:= "vbcast") of
                    true -> xa_air_rt_eval_args(vbcast, xa_air_rt_parse_ty(al_nth(1, Form)), [al_nth(2, Form)], nil, Kstk, St);
                    false -> case (Hd =:= "vzero") of
                        true -> Vty = xa_air_rt_parse_ty(al_nth(1, Form)),
                        Chk = case al_truthy(xa_air_v_vec_type_p(Vty)) of
                            true -> true;
                            false -> error("xa-air-rt: vzero expects (vec ELEM LANES)")
                        end,
                        Z = case al_truthy(xa_air_v_float_type_p(al_nth(1, Vty))) of
                            true -> ['imm-f', "0.0"];
                            false -> ['imm-i', 0]
                        end,
                        Res = xa_air_rt_emit1("vz_", Vty, "v.broadcast", [['imm-type', Vty], Z], St),
                        xa_air_rt_apply_k_val(al_car(Res), Kstk, al_cdr(Res));
                        false -> case (Hd =:= "vmask") of
                            true -> xa_air_rt_eval_args(vmask, nil, [al_nth(1, Form)], nil, Kstk, St);
                            false -> case (Hd =:= "vred") of
                                true -> Rop = case is_atom(al_nth(1, Form)) of
                                    true -> al_str(al_nth(1, Form));
                                    false -> ""
                                end,
                                case (not (xa_list_len(Form) == 3)) of
                                    true -> error("xa-air-rt: vred expects (vred OP v)");
                                    false -> case (not ((Rop =:= "add") orelse
                                        (Rop =:= "mul") orelse
                                        (Rop =:= "min") orelse
                                        (Rop =:= "max") orelse
                                        (Rop =:= "and") orelse
                                        (Rop =:= "or") orelse
                                        (Rop =:= "xor"))) of
                                        true -> error("xa-air-rt: vred op must be add, mul, min, max, and, or or xor");
                                        false -> xa_air_rt_eval_args(vred, Rop, [al_nth(2, Form)], nil, Kstk, St)
                                    end
                                end;
                                false -> case (Hd =:= "vwiden") of
                                    true -> xa_air_rt_eval_args(vwiden, xa_air_rt_parse_ty(al_nth(1, Form)), [al_nth(2, Form)], nil, Kstk, St);
                                    false -> case (Hd =:= "vget") of
                                        true -> K = al_nth(3, Form),
                                        case (not (is_number(K) andalso (K >= 0) andalso (K < 64))) of
                                            true -> error("xa-air-rt: vget lane/half index must be a literal 0..63");
                                            false ->
                                                xa_air_rt_eval_args(
                                                    vget,
                                                    al_cons(xa_air_rt_parse_ty(al_nth(1, Form)), K),
                                                    [al_nth(2, Form)],
                                                    nil,
                                                    Kstk,
                                                    St
                                                )
                                        end;
                                        false -> error(("xa-air-rt: unsupported expr op " ++ case is_list(Hd) of
    true -> Hd;
    false -> format_sexp(Form)
end))
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Lowers one Alien-S v2 statement (progn, let/let*/let-mv, set!, if/when/unless, while/break/continue, stores, ret/tailcall, impl).
xa_air_rt_step_stmt(Form, Kstk, St) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso al_truthy(xa_air_proper_list_p(Form)))) of
        true -> error("xa-air-rt: invalid stmt");
        false ->
            Hd = xa_air_rt_kw_str(al_car(Form)),
            case (Hd =:= "progn") of
                true -> xa_air_rt_apply_k_unit(al_cons(['k-seq', al_cdr(Form)], Kstk), St);
                false -> case ((Hd =:= "let") orelse (Hd =:= "let*")) of
                    true -> IsSeq = (Hd =:= "let*"),
                    Bs = al_nth(1, Form),
                    Body = al_cdr(al_cdr(Form)),
                    SavedEnv = xa_air_rt_st_env(St),
                    SavedAsids = xa_air_rt_st_asids(St),
                    case (Bs =:= nil orelse Bs =:= []) of
                        true -> xa_air_rt_step([stmt, al_cons(progn, Body)], Kstk, St);
                        false ->
                            B0 = al_car(Bs),
                            Nm0 = xa_air_ident_str(al_nth(0, B0)),
                            Ty0 = xa_air_rt_parse_ty(al_nth(1, B0)),
                            xa_air_rt_step(
                                [expr, al_nth(2, B0)],
                                al_cons(['k-let-step', IsSeq, al_cdr(Bs), nil, Body, SavedEnv, SavedAsids, Nm0, Ty0], Kstk),
                                St
                            )
                    end;
                    false -> case (Hd =:= "let-mv") of
                        true -> Bs_1 = xa_air_rt_parse_mv_bindings(al_nth(1, Form), nil),
                        Expr = al_nth(2, Form),
                        Body_1 = al_cdr(al_cdr(al_cdr(Form))),
                        SavedEnv_1 = xa_air_rt_st_env(St),
                        SavedAsids_1 = xa_air_rt_st_asids(St),
                        Kstk1 = [['k-seq', Body_1] | al_cons(['k-let-end', SavedEnv_1, SavedAsids_1], Kstk)],
                        Ehd = case ((is_list(Expr) andalso Expr =/= []) andalso al_truthy(xa_air_proper_list_p(Expr))) of
                            true -> xa_air_rt_kw_str(al_car(Expr));
                            false -> error("xa-air-rt: let-mv expr must be a form")
                        end,
                        case (Ehd =:= "add-ovf") of
                            true -> xa_air_rt_eval_args(
                                'let-mv',
                                [Bs_1, "l.add.ovf", nil, nil],
                                [al_nth(1, Expr), al_nth(2, Expr)],
                                true,
                                Kstk1,
                                St
                            );
                            false -> case (Ehd =:= "sub-ovf") of
                                true -> xa_air_rt_eval_args(
                                    'let-mv',
                                    [Bs_1, "l.sub.ovf", nil, nil],
                                    [al_nth(1, Expr), al_nth(2, Expr)],
                                    true,
                                    Kstk1,
                                    St
                                );
                                false -> case (Ehd =:= "mul-ovf") of
                                    true -> xa_air_rt_eval_args(
                                        'let-mv',
                                        [Bs_1, "l.mul.ovf", nil, nil],
                                        [al_nth(1, Expr), al_nth(2, Expr)],
                                        true,
                                        Kstk1,
                                        St
                                    );
                                    false -> case (Ehd =:= "cas") of
                                        true -> Mty = xa_air_rt_parse_ty(al_nth(1, Expr)),
                                        xa_air_rt_eval_args(
                                            'let-mv',
                                            [Bs_1, "l.cas", Mty, [["ord", "sc"]]],
                                            [al_nth(2, Expr), al_nth(3, Expr), al_nth(4, Expr), al_nth(5, Expr)],
                                            true,
                                            Kstk1,
                                            St
                                        );
                                        false -> case (Ehd =:= "call") of
                                            true -> xa_air_rt_eval_args(
                                                'let-mv-call',
                                                [Bs_1, xa_air_rt_lbl_str(al_nth(1, Expr))],
                                                al_cdr(al_cdr(Expr)),
                                                true,
                                                Kstk1,
                                                St
                                            );
                                            false -> case (Ehd =:= "call-clo") of
                                                true -> xa_air_rt_eval_args('let-mv-clo', [Bs_1], al_cdr(Expr), true, Kstk1, St);
                                                false -> case (Ehd =:= "isa") of
                                                    true -> Kind = al_nth(1, Expr),
                                                    Attrs = xa_air_rt_isa_attrs(Kind, nil, St),
                                                    xa_air_rt_eval_args('let-mv', [Bs_1, "l.isa", nil, Attrs], al_cdr(al_cdr(Expr)), true, Kstk1, St);
                                                    false -> error(("xa-air-rt: unsupported let-mv expr " ++ case is_list(Ehd) of
    true -> Ehd;
    false -> format_sexp(Expr)
end))
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end;
                        false -> case (Hd =:= "set!") of
                            true -> Nm = xa_air_ident_str(al_nth(1, Form)),
                            xa_air_rt_step([expr, al_nth(2, Form)], al_cons(['k-set', Nm], Kstk), St);
                            false -> case (Hd =:= "if") of
                                true -> N = xa_list_len(Form),
                                CondE = al_nth(1, Form),
                                ThenS = al_nth(2, Form),
                                HasElse = (N >= 4),
                                ElseS = case al_truthy(HasElse) of
                                    true -> al_nth(3, Form);
                                    false -> nil
                                end,
                                PreSids = xa_air_rt_st_asids(St),
                                PreVals = xa_air_rt_st_svals(St),
                                Brt = xa_air_rt_fresh_blk("ift_", St),
                                ThenB = al_car(Brt),
                                Bre = xa_air_rt_fresh_blk("ife_", al_cdr(Brt)),
                                ElseB = al_car(Bre),
                                xa_air_rt_step_cond(
                                    CondE,
                                    ThenB,
                                    nil,
                                    ElseB,
                                    nil,
                                    al_cons(['k-if-enter', ThenS, ElseS, HasElse, PreSids, PreVals, ThenB, ElseB], Kstk),
                                    al_cdr(Bre)
                                );
                                false -> case (Hd =:= "when") of
                                    true -> xa_air_rt_step_stmt(['if', al_nth(1, Form), al_cons(progn, al_cdr(al_cdr(Form)))], Kstk, St);
                                    false -> case (Hd =:= "unless") of
                                        true -> xa_air_rt_step_stmt(
                                            ['if', ['not', al_nth(1, Form)], al_cons(progn, al_cdr(al_cdr(Form)))],
                                            Kstk,
                                            St
                                        );
                                        false -> xa_air_rt_step_stmt_ctl(Hd, Form, Kstk, St)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Lowers the while/break/continue, ret, call and tailcall statements of xa-air-rt-step-stmt.
% local
xa_air_rt_step_stmt_ctl(Hd, Form, Kstk, St) ->
    case (Hd =:= "while") of
        true -> CondE = al_nth(1, Form),
        Body = al_cdr(al_cdr(Form)),
        Env = xa_air_rt_st_env(St),
        MutSids = xa_air_rt_scan_mut_loop(xa_air_rt_push_forms(Body, Env, nil), nil, nil),
        PreVals = xa_air_rt_st_svals(St),
        Stys = xa_air_rt_st_stys(St),
        InitArgs = xa_air_rt_sids_ops(MutSids, PreVals, nil),
        IsInf = xa_air_rt_const_true_p(CondE),
        HasBrk = case al_truthy(IsInf) of
            true -> xa_air_rt_scan_break_loop(Body, xa_air_rt_st_target(St));
            false -> true
        end,
        Brh = xa_air_rt_fresh_blk("wh_", St),
        HdrB = al_car(Brh),
        Brb = case al_truthy(IsInf) of
            true -> al_cons(HdrB, al_cdr(Brh));
            false -> xa_air_rt_fresh_blk("wb_", al_cdr(Brh))
        end,
        BodyB = al_car(Brb),
        Bra = xa_air_rt_fresh_blk("wa_", al_cdr(Brb)),
        AfterB = al_car(Bra),
        St1 = xa_air_rt_close_with_jump(HdrB, InitArgs, al_cdr(Bra)),
        Hpr = xa_air_rt_mk_blk_params(MutSids, "whp_", Stys, St1, nil, PreVals),
        HdrParams = al_nth(0, Hpr),
        HdrSvals = al_nth(1, Hpr),
        HdrOps = xa_air_rt_sids_ops(MutSids, HdrSvals, nil),
        Apr = xa_air_rt_mk_blk_params(MutSids, "wap_", Stys, al_nth(2, Hpr), nil, PreVals),
        AfterParams = al_nth(0, Apr),
        AfterSvals = al_nth(1, Apr),
        St2 = xa_air_rt_open_blk(
            HdrB,
            HdrParams,
            ["loop-header"],
            xa_air_rt_st_set_svals(al_nth(2, Apr), HdrSvals)
        ),
        SavedLoops = xa_air_rt_st_loops(St2),
        case al_truthy(IsInf) of
            true ->
                LoopRec = [HdrB, AfterB, MutSids],
                St3 = xa_air_rt_st_set_loops(St2, al_cons(LoopRec, SavedLoops)),
                xa_air_rt_step(
                    [stmt, al_cons(progn, Body)],
                    al_cons(['k-while-body-end', HdrB, AfterB, MutSids, AfterParams, AfterSvals, SavedLoops, HasBrk], Kstk),
                    St3
                );
            false ->
                xa_air_rt_step_cond(
                    CondE,
                    BodyB,
                    nil,
                    AfterB,
                    HdrOps,
                    al_cons(['k-while-enter', HdrB, BodyB, AfterB, MutSids, AfterParams, AfterSvals, SavedLoops, Body, true], Kstk),
                    St2
                )
        end;
        false -> case (Hd =:= "break") of
            true -> Loops = xa_air_rt_st_loops(St),
            case (Loops =:= nil orelse Loops =:= []) of
                true -> error("xa-air-rt: break outside while");
                false ->
                    Lp = al_car(Loops),
                    AfterB_1 = al_nth(1, Lp),
                    MutSids_1 = al_nth(2, Lp),
                    Args = xa_air_rt_sids_ops(MutSids_1, xa_air_rt_st_svals(St), nil),
                    xa_air_rt_apply_k_unit(Kstk, xa_air_rt_close_with_jump(AfterB_1, Args, St))
            end;
            false -> case (Hd =:= "continue") of
                true -> Loops_1 = xa_air_rt_st_loops(St),
                case (Loops_1 =:= nil orelse Loops_1 =:= []) of
                    true -> error("xa-air-rt: continue outside while");
                    false ->
                        Lp_1 = al_car(Loops_1),
                        HdrB_1 = al_nth(0, Lp_1),
                        MutSids_2 = al_nth(2, Lp_1),
                        Args_1 = xa_air_rt_sids_ops(MutSids_2, xa_air_rt_st_svals(St), nil),
                        xa_air_rt_apply_k_unit(Kstk, xa_air_rt_close_with_jump(HdrB_1, Args_1, St))
                end;
                false -> case (Hd =:= "ret") of
                    true -> xa_air_rt_eval_args(ret, nil, al_cdr(Form), true, Kstk, St);
                    false -> case ((Hd =:= "call") orelse (Hd =:= "call-void")) of
                        true -> xa_air_rt_eval_args(
                            'call-void',
                            xa_air_rt_lbl_str(al_nth(1, Form)),
                            al_cdr(al_cdr(Form)),
                            true,
                            Kstk,
                            St
                        );
                        false -> case ((Hd =:= "call-ext") orelse (Hd =:= "call-ext-void")) of
                            true -> xa_air_rt_eval_args(
                                'call-ext-void',
                                [xa_air_rt_lbl_str(al_nth(1, Form)), al_nth(2, Form)],
                                al_cdr(al_cdr(al_cdr(Form))),
                                true,
                                Kstk,
                                St
                            );
                            false -> case ((Hd =:= "call-ext-raw") orelse (Hd =:= "call-ext-raw-void")) of
                                true -> xa_air_rt_eval_args(
                                    'call-ext-raw-void',
                                    [xa_air_rt_lbl_str(al_nth(1, Form)), al_nth(2, Form)],
                                    al_cdr(al_cdr(al_cdr(Form))),
                                    true,
                                    Kstk,
                                    St
                                );
                                false -> case (Hd =:= "call-clo") of
                                    true -> xa_air_rt_eval_args('call-clo-void', nil, al_cdr(Form), true, Kstk, St);
                                    false -> case (Hd =:= "tailcall") of
                                        true -> xa_air_rt_eval_args(
                                            tailcall,
                                            xa_air_rt_lbl_str(al_nth(1, Form)),
                                            al_cdr(al_cdr(Form)),
                                            true,
                                            Kstk,
                                            St
                                        );
                                        false -> case (Hd =:= "tailcall-clo") of
                                            true -> xa_air_rt_eval_args('tailcall-clo', nil, al_cdr(Form), true, Kstk, St);
                                            false -> case (Hd =:= "xa-s-byte-put") of
                                                true -> xa_air_rt_eval_args(
                                                    's-byte-put',
                                                    xa_air_rt_kw_str(al_nth(1, Form)),
                                                    al_cdr(al_cdr(Form)),
                                                    true,
                                                    Kstk,
                                                    St
                                                );
                                                false -> case (Hd =:= "xa-s-put-w") of
                                                    true -> xa_air_rt_eval_args(
                                                        's-put-w',
                                                        [al_nth(1, Form), al_nth(2, Form), xa_air_rt_kw_str(al_nth(3, Form))],
                                                        al_cdr(al_cdr(al_cdr(al_cdr(Form)))),
                                                        true,
                                                        Kstk,
                                                        St
                                                    );
                                                    false -> case (Hd =:= "xa-s-mmio-put") of
                                                        true -> xa_air_rt_eval_args('s-mmio-put', al_nth(1, Form), al_cdr(al_cdr(Form)), true, Kstk, St);
                                                        false -> case (Hd =:= "xa-s-atomic-store") of
                                                            true -> xa_air_rt_eval_args('s-atomic-store', al_nth(1, Form), al_cdr(al_cdr(Form)), true, Kstk, St);
                                                            false -> case (Hd =:= "xa-s-atomic-cas") of
                                                                true -> xa_air_rt_eval_args('s-atomic-cas-void', al_nth(1, Form), al_cdr(al_cdr(Form)), true, Kstk, St);
                                                                false -> case (Hd =:= "xa-s-atomic-xadd") of
                                                                    true -> xa_air_rt_eval_args('s-atomic-xadd-void', al_nth(1, Form), al_cdr(al_cdr(Form)), true, Kstk, St);
                                                                    false -> xa_air_rt_step_stmt_mem(Hd, Form, Kstk, St)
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

%% Lowers the store, atomic, fence, memory, syscall, trap, impl and SIMD statements of xa-air-rt-step-stmt;
%% errors on any unsupported op.
% local
xa_air_rt_step_stmt_mem(Hd, Form, Kstk, St) ->
    case (Hd =:= "store") of
        true -> Mty = xa_air_rt_parse_ty(al_nth(1, Form)),
        Fm = xa_air_rt_fold_mem(Mty, al_nth(2, Form), al_nth(3, Form)),
        case (al_car(Fm) =:= loadx) of
            true ->
                xa_air_rt_eval_args(
                    storex,
                    [Mty, al_nth(3, Fm), al_nth(4, Fm)],
                    [al_nth(1, Fm), al_nth(2, Fm), al_nth(4, Form)],
                    true,
                    Kstk,
                    St
                );
            false -> xa_air_rt_eval_args(store, Mty, [al_nth(1, Fm), al_nth(2, Fm), al_nth(4, Form)], true, Kstk, St)
        end;
        false -> case (Hd =:= "store-rel") of
            true -> Mty_1 = xa_air_rt_parse_ty(al_nth(1, Form)),
            xa_air_rt_eval_args(
                'store-rel',
                Mty_1,
                [al_nth(2, Form), al_nth(3, Form), al_nth(4, Form)],
                true,
                Kstk,
                St
            );
            false -> case (Hd =:= "xadd") of
                true -> Mty_2 = xa_air_rt_parse_ty(al_nth(1, Form)),
                xa_air_rt_eval_args(
                    'xadd-void',
                    Mty_2,
                    [al_nth(2, Form), al_nth(3, Form), al_nth(4, Form)],
                    true,
                    Kstk,
                    St
                );
                false -> case (Hd =:= "xchg") of
                    true -> Mty_3 = xa_air_rt_parse_ty(al_nth(1, Form)),
                    xa_air_rt_eval_args(
                        'xchg-void',
                        Mty_3,
                        [al_nth(2, Form), al_nth(3, Form), al_nth(4, Form)],
                        true,
                        Kstk,
                        St
                    );
                    false -> case (Hd =:= "fence") of
                        true -> Ord = case al_pairp(al_cdr(Form)) of
                            true -> xa_air_rt_kw_str(al_nth(1, Form));
                            false -> "sc"
                        end,
                        xa_air_rt_apply_k_unit(Kstk, xa_air_rt_emit0_attrs("l.fence", nil, [["ord", Ord]], St));
                        false -> case (Hd =:= "spin-hint") of
                            true -> xa_air_rt_apply_k_unit(Kstk, xa_air_rt_emit0("l.spin-hint", nil, St));
                            false -> case (Hd =:= "isa-void") of
                                true -> Kind = al_nth(1, Form),
                                HasSr = (Kind =:= "a64-msr"),
                                Sr = case al_truthy(HasSr) of
                                    true -> al_nth(2, Form);
                                    false -> nil
                                end,
                                Aforms = case al_truthy(HasSr) of
                                    true -> al_cdr(al_cdr(al_cdr(Form)));
                                    false -> al_cdr(al_cdr(Form))
                                end,
                                Attrs = xa_air_rt_isa_attrs(Kind, Sr, St),
                                xa_air_rt_eval_args('isa-void', Attrs, Aforms, true, Kstk, St);
                                false -> case (Hd =:= "storex") of
                                    true -> Mty_4 = xa_air_rt_parse_ty(al_nth(1, Form)),
                                    Sc = al_nth(4, Form),
                                    Disp = al_nth(5, Form),
                                    xa_air_rt_eval_args(
                                        storex,
                                        [Mty_4, Sc, Disp],
                                        [al_nth(2, Form), al_nth(3, Form), al_nth(6, Form)],
                                        true,
                                        Kstk,
                                        St
                                    );
                                    false -> case (Hd =:= "tc-store") of
                                        true -> xa_air_rt_eval_args(
                                            'tc-store',
                                            xa_air_rt_kw_str(al_nth(1, Form)),
                                            al_cdr(al_cdr(Form)),
                                            true,
                                            Kstk,
                                            St
                                        );
                                        false -> case (Hd =:= "hp-set") of
                                            true -> xa_air_rt_eval_args('hp-set', nil, [al_nth(1, Form)], true, Kstk, St);
                                            false -> case (Hd =:= "hl-set") of
                                                true -> xa_air_rt_eval_args('hl-set', nil, [al_nth(1, Form)], true, Kstk, St);
                                                false -> case (Hd =:= "memcpy") of
                                                    true -> xa_air_rt_eval_args(
                                                        memcpy,
                                                        nil,
                                                        [al_nth(1, Form), al_nth(2, Form), al_nth(3, Form)],
                                                        true,
                                                        Kstk,
                                                        St
                                                    );
                                                    false -> case (Hd =:= "memset") of
                                                        true -> xa_air_rt_eval_args(
                                                            memset,
                                                            nil,
                                                            [al_nth(1, Form), al_nth(2, Form), al_nth(3, Form)],
                                                            true,
                                                            Kstk,
                                                            St
                                                        );
                                                        false -> case (Hd =:= "icache-flush") of
                                                            true -> xa_air_rt_eval_args('icache-flush', nil, [al_nth(1, Form), al_nth(2, Form)], true, Kstk, St);
                                                            false -> case (Hd =:= "sys-void") of
                                                                true -> xa_air_rt_eval_args(
                                                                    'sys-void',
                                                                    xa_air_rt_lbl_str(al_nth(1, Form)),
                                                                    al_cdr(al_cdr(Form)),
                                                                    true,
                                                                    Kstk,
                                                                    St
                                                                );
                                                                false -> case (Hd =:= "trap") of
                                                                    true -> Tk = xa_air_rt_kw_str(al_nth(1, Form)),
                                                                    xa_air_rt_apply_k_unit(
                                                                        Kstk,
                                                                        xa_air_rt_close_blk(xa_air_mk_term("trap", [['imm-sym', Tk]], nil, nil), St)
                                                                    );
                                                                    false -> case (Hd =:= "impl") of
                                                                        true -> Branch = xa_air_rt_pick_impl(al_cdr(Form), xa_air_rt_st_target(St)),
                                                                        case (Branch =:= nil orelse Branch =:= []) of
                                                                            true -> xa_air_rt_apply_k_unit(Kstk, St);
                                                                            false -> xa_air_rt_step([stmt, al_cons(progn, Branch)], Kstk, St)
                                                                        end;
                                                                        false -> case (Hd =:= "vstore") of
                                                                            true -> xa_air_rt_eval_args(
                                                                                vstore,
                                                                                xa_air_rt_parse_ty(al_nth(1, Form)),
                                                                                [al_nth(2, Form), al_nth(3, Form), al_nth(4, Form)],
                                                                                true,
                                                                                Kstk,
                                                                                St
                                                                            );
                                                                            false -> case (Hd =:= "vzeroupper") of
                                                                                true -> xa_air_rt_apply_k_unit(Kstk, xa_air_rt_emit0("v.zeroupper", nil, St));
                                                                                false -> error(("xa-air-rt: unsupported stmt op " ++ Hd))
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

%% Reserves routine parameter names in the used-name map and binds their initial SSA slots before lowering the body.
xa_air_rt_seed_params(Params, St) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> St;
        false ->
            P = al_car(Params),
            Nm = al_nth(0, P),
            Ty = al_nth(1, P),
            _Th1 = St,
            _Th2 = xa_air_rt_st_used(_Th1),
            _Th3 = xa_sb_put(Nm, true, _Th2),
            _Th4 = xa_air_rt_st_set_ids(St, xa_air_rt_st_vid(St), xa_air_rt_st_bid(St), _Th3),
            _Th5 = xa_air_rt_bind_slot(Nm, Ty, [var, Nm], _Th4),
            xa_air_rt_seed_params(al_cdr(Params), _Th5)
    end.

%% Lowers one Alien-S v2 (routine ...) form into a verified AIR-L function record using the module signature map.
xa_air_rt_lower_routine_sigs(Form, Target, SigMap) ->
    Hdr = xa_air_rt_parse_routine_hdr(Form),
    Fname = al_nth(0, Hdr),
    Params = al_nth(1, Hdr),
    Rets = al_nth(2, Hdr),
    Attrs = al_nth(3, Hdr),
    Body = al_nth(4, Hdr),
    St0 = xa_air_rt_seed_params(Params, xa_air_rt_mk_st(Target, SigMap, Rets)),
    St1 = xa_air_rt_open_blk("entry", Params, nil, St0),
    St2 = xa_air_rt_step([stmt, al_cons(progn, Body)], nil, St1),
    St3 = case al_truthy(xa_air_rt_st_open_p(St2)) of
        true ->
            case (Rets =:= nil orelse Rets =:= []) of
                true -> xa_air_rt_close_blk(xa_air_mk_term("ret", nil, nil, nil), St2);
                false -> error(("xa-air-rt: missing ret in non-void routine " ++ Fname))
            end;
        false -> St2
    end,
    RawBlks = lists:reverse(xa_air_rt_st_fblks(St3)),
    Bi = xa_air_l_build_blks_loop(RawBlks, 0, nil, nil, nil, #{}, nil, 0, #{}),
    xa_air_mk_fn(
        Fname,
        Params,
        Rets,
        0,
        0,
        xa_air_list_to_vec(al_nth(0, Bi)),
        al_nth(1, Bi),
        al_nth(2, Bi),
        al_nth(3, Bi),
        Attrs
    ).

%% Standalone entry point lowering a single Alien-S v2 routine with default trampoline signatures.
xa_air_rt_lower_routine(Form, Target) ->
    Hdr = xa_air_rt_parse_routine_hdr(Form),
    Sigs = xa_sb_put(al_nth(0, Hdr), al_nth(2, Hdr), xa_air_rt_default_sigs()),
    xa_air_rt_lower_routine_sigs(Form, Target, Sigs).

%% Partitions module forms into parsed static (data ...) records and raw (routine ...) forms.
xa_air_rt_split_mod_items(Forms, DataRev, RformsRev) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(lists:reverse(DataRev), lists:reverse(RformsRev));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (xa_air_rt_kw_str(al_car(F)) =:= "data")) of
                true -> Dr = xa_air_parse_data(F),
                case al_truthy(xa_air_err_p(Dr)) of
                    true -> error(al_cdr(Dr));
                    false -> xa_air_rt_split_mod_items(al_cdr(Forms), al_cons(al_cdr(Dr), DataRev), RformsRev)
                end;
                false -> case ((is_list(F) andalso F =/= []) andalso (xa_air_rt_kw_str(al_car(F)) =:= "routine")) of
                    true -> xa_air_rt_split_mod_items(al_cdr(Forms), DataRev, al_cons(F, RformsRev));
                    false -> error("xa-air-rt: unknown module form")
                end
            end
    end.

%% Tail-recursively lowers a list of Alien-S v2 routine forms into AIR-L functions.
xa_air_rt_lower_routines_seq(Rforms, Target, Sigs, Acc) ->
    case (Rforms =:= nil orelse Rforms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = xa_air_rt_lower_routine_sigs(al_car(Rforms), Target, Sigs),
            xa_air_rt_lower_routines_seq(al_cdr(Rforms), Target, Sigs, al_cons(Fn, Acc))
    end.

%% Lowers a list of Alien-S v2 routines under shared module signatures.
xa_air_rt_lower_routines(Rforms, Target, Sigs) ->
    xa_air_rt_lower_routines_seq(Rforms, Target, Sigs, nil).

%% Splits and lowers a module's static data and routines into a (data . funcs) pair.
xa_air_rt_lower_mod_items(Forms, Target, Sigs, DataRev, FnsRev) ->
    Dr = xa_air_rt_split_mod_items(Forms, DataRev, nil),
    Data = al_car(Dr),
    Fns = xa_air_rt_lower_routines(al_cdr(Dr), Target, Sigs),
    al_cons(Data, case (FnsRev =:= nil orelse FnsRev =:= []) of
    true -> Fns;
    false -> xa_append_fast(lists:reverse(FnsRev), Fns)
end).

%% Lowers an Alien-S v2 module into a privileged AIR-L module, optionally running fixed-point effect inference.
xa_air_rt_lower_mod_opts(Name, Forms, Target, FixEffP) ->
    Mn = xa_air_rt_lbl_str(Name),
    Sigs = xa_air_rt_scan_mod_sigs(Forms, xa_air_rt_default_sigs()),
    Df = xa_air_rt_lower_mod_items(Forms, Target, Sigs, nil, nil),
    Fns = case al_truthy(FixEffP) of
        true -> xa_air_l_fix_effects_opts(al_cdr(Df), true);
        false -> al_cdr(Df)
    end,
    xa_air_mk_mod(Mn, al_car(Df), Fns, ["privileged"]).

%% Public entry lowering an Alien-S v2 module with full effect inference enabled.
xa_air_rt_lower_mod(Name, Forms, Target) ->
    xa_air_rt_lower_mod_opts(Name, Forms, Target, true).

%% Extracts the string name of a raw (routine ...) form, or nil for non-routine forms.
xa_air_rt_routine_name(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        (xa_air_rt_kw_str(al_car(F)) =:= "routine") andalso
        al_pairp(al_cdr(F))) of
        true -> xa_air_rt_lbl_str(al_nth(1, F));
        false -> nil
    end.

%% Indexes an override routine list by routine name so later waves replace M4a core stubs in place.
xa_air_rt_build_ov_map(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            F = al_car(Xs),
            Nm = xa_air_rt_routine_name(F),
            case is_list(Nm) of
                true -> xa_air_rt_build_ov_map(al_cdr(Xs), xa_sb_put(Nm, F, M));
                false -> xa_air_rt_build_ov_map(al_cdr(Xs), M)
            end
    end.

%% Replaces matching base routines with their override definitions while preserving base declaration order.
xa_air_rt_merge_base_loop(Base, OvMap, Seen, Acc) ->
    case (Base =:= nil orelse Base =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            F = al_car(Base),
            Nm = xa_air_rt_routine_name(F),
            H = case is_list(Nm) of
                true -> xa_sb_get(Nm, OvMap);
                false -> nil
            end,
            case (not (H =:= nil orelse H =:= [])) of
                true -> xa_air_rt_merge_base_loop(al_cdr(Base), OvMap, xa_sb_put(Nm, true, Seen), al_cons(al_cdr(H), Acc));
                false -> xa_air_rt_merge_base_loop(al_cdr(Base), OvMap, Seen, al_cons(F, Acc))
            end
    end.

%% Appends newly introduced override routines that did not replace an existing base routine.
xa_air_rt_merge_ov_loop(Ovs, OvMap, Seen, Acc) ->
    case (Ovs =:= nil orelse Ovs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Ovs),
            Nm = xa_air_rt_routine_name(F),
            case (not is_list(Nm)) of
                true -> xa_air_rt_merge_ov_loop(al_cdr(Ovs), OvMap, Seen, al_cons(F, Acc));
                false -> case (not al_null(xa_sb_get(Nm, Seen))) of
                    true -> xa_air_rt_merge_ov_loop(al_cdr(Ovs), OvMap, Seen, Acc);
                    false -> H = xa_sb_get(Nm, OvMap),
                    xa_air_rt_merge_ov_loop(
                        al_cdr(Ovs),
                        OvMap,
                        xa_sb_put(Nm, true, Seen),
                        al_cons(case (H =:= nil orelse H =:= []) of
                            true -> F;
                            false -> al_cdr(H)
                        end, Acc)
                    )
                end
            end
    end.

%% Merges two routine lists by name so later runtime waves cleanly override earlier core stubs.
xa_air_rt_merge_routines(BaseRoutines, OverrideRoutines) ->
    case (OverrideRoutines =:= nil orelse OverrideRoutines =:= []) of
        true -> BaseRoutines;
        false ->
            OvMap = xa_air_rt_build_ov_map(OverrideRoutines, #{}),
            R0 = xa_air_rt_merge_base_loop(BaseRoutines, OvMap, #{}, nil),
            xa_air_rt_merge_ov_loop(OverrideRoutines, OvMap, al_car(R0), al_cdr(R0))
    end.

%% Merges raw routine layers, keeping the pairwise semantics for an explicitly supplied base list.
xa_air_rt_merge_routine_groups(RoutineLists, Acc) ->
    case (RoutineLists =:= nil orelse RoutineLists =:= []) of
        true -> Acc;
        false -> case (Acc =:= nil orelse Acc =:= []) of
            true -> xa_air_rt_merge_routine_groups_indexed(RoutineLists);
            false -> xa_air_rt_merge_routine_groups(
                al_cdr(RoutineLists),
                xa_air_rt_merge_routines(Acc, al_car(RoutineLists))
            )
        end
    end.

%% Flattens nested lists of static (data ...) forms from all runtime waves into a single list.
xa_air_rt_flatten_data(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            case (X =:= nil orelse X =:= []) of
                true -> xa_air_rt_flatten_data(al_cdr(Xs), Acc);
                false -> case ((is_list(X) andalso X =/= []) andalso (xa_air_rt_kw_str(al_car(X)) =:= "data")) of
                    true -> xa_air_rt_flatten_data(al_cdr(Xs), al_cons(X, Acc));
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xa_air_rt_flatten_data(al_cdr(Xs), xa_rev_prepend(X, Acc));
                        false -> error("xa-air-rt: invalid data-list item")
                    end
                end
            end
    end.

%% Flattens wave data, merges layered routine groups by name, and lowers them as one privileged AIR-L module.
xa_air_rt_lower_mod_groups(ModName, Target, DataList, RoutineLists) ->
    Dlist = xa_air_rt_flatten_data(DataList, nil),
    Routines = xa_air_rt_merge_routine_groups(RoutineLists, nil),
    Forms = xa_append_fast(Dlist, Routines),
    xa_air_rt_lower_mod(ModName, Forms, Target).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

