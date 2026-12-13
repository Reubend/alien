% [Alien pure view (erlang) | 244 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_l_fixnum_fits/1, xa_air_l_sym_eq/2, xa_air_l_head_name/1, xa_air_l_join_errs/2, xa_air_l_n_vals/2, xa_air_l_take_n/3, xa_air_l_map_vars/2, xa_air_l_bang_sym_p/1, xa_air_l_kw_free_p/3, xa_air_l_mk_st/4, xa_air_l_st_fn/1, xa_air_l_st_arity/1, xa_air_l_st_retcnt/1, xa_air_l_st_fnsigs/1, xa_air_l_st_datatbl/1, xa_air_l_st_datarev/1, xa_air_l_st_dataid/1, xa_air_l_st_vid/1, xa_air_l_st_bid/1, xa_air_l_st_used/1, xa_air_l_st_bname/1, xa_air_l_st_bparams/1, xa_air_l_st_binsts/1, xa_air_l_st_battrs/1, xa_air_l_st_fblks/1, xa_air_l_st_loophdr/1, xa_air_l_st_adepth/1, xa_air_l_st_cstack/1, xa_air_l_st_rcaps/1, xa_air_l_st_fncaps/1, xa_air_l_st_retguards/1, xa_air_l_st_selftgt/1, xa_air_l_st_self1/1, xa_air_l_st_set_self1/2, xa_air_l_st_pguards/1, xa_air_l_st_pureclop/1, xa_air_l_st_ismainp/1, xa_air_l_st_lamid/1, xa_air_l_st_lifted/1, xa_air_l_st_setqnames/1, xa_air_l_st_mutkeys/1, xa_air_l_st_mutvals/1, xa_air_l_st_mutid/1, xa_air_l_st_rootfn/1, xa_air_l_st_fbip/1, xa_air_l_st_with_cold/2, xa_air_l_st_reset_fn/9, xa_air_l_st_set_blk/5, xa_air_l_st_add_fblk/2, xa_air_l_st_set_vid/3, xa_air_l_st_set_vid_only/2, xa_air_l_st_set_vid_inst/3, xa_air_l_st_push_inst/2, xa_air_l_st_dbg/1, xa_air_l_st_set_dbg/2, xa_air_l_dbg_ins/2, xa_air_l_st_set_bid/2, xa_air_l_st_set_data/4, xa_air_l_st_set_loophdr/1, xa_air_l_st_set_adepth/2, xa_air_l_st_set_cstack/2, xa_air_l_st_add_cap/2, xa_air_l_st_set_opts/5, xa_air_l_st_set_fbip/2, xa_air_l_st_set_mut/4, xa_air_l_st_set_lam/4, xa_air_l_st_mk_lam/12, xa_air_l_st_restore_lam/4, xa_air_l_fresh_val_loop/3, xa_air_l_fresh_val/2, xa_air_l_fresh_vals_loop/4, xa_air_l_fresh_blk/2, xa_air_l_intern_data/5, xa_air_l_small_vec_push/4, xa_air_l_small_sexp_p/3, xa_air_l_caps_attrs/1, xa_air_l_open_blk/4, xa_air_l_emit_inst/2, xa_air_l_close_blk/2, xa_air_l_emit1/5, xa_air_l_emit1_attrs/6, xa_air_l_emit1_facts/6, xa_air_l_mk_dst_specs/2, xa_air_l_emit_mv/6, xa_air_l_emit_0/3, xa_air_l_emit_str_const/2, xa_air_l_emit_nil/1, xa_air_l_emit_t/1, xa_air_l_emit_int/2, xa_air_l_emit_f64/2, xa_air_l_vec_lit_head_p/1, xa_air_l_ml_spine_push/2, xa_air_l_ml_vec_rev/3, xa_air_l_has_vec_lit_loop/1, xa_air_l_ml_push_rev/2, xa_air_l_ml_pop/3, xa_air_l_ml_spine/3, xa_air_l_ml_loop/2, xa_air_l_materialize_vec_lits/1, xa_air_l_emit_pair_data_src/3, xa_air_l_emit_vec_data_src/3, xa_air_l_emit_vec_data/2, xa_air_l_emit_sym/2, xa_air_l_b1_to_val/2, xa_air_l_pad_vals_loop/4, xa_air_l_guard_kind_sym/1, xa_air_l_guard_kind/1, xa_air_l_valid_ssa_nm_p/1, xa_air_l_fresh_param_name/3, xa_air_l_var_sym_str/1, xa_air_l_parse_param/1, xa_air_l_parse_params_collect/3, xa_air_l_finalize_params_loop/6, xa_air_l_parse_params_full/1, xa_air_l_parse_params_loop/4, xa_air_l_parse_one_cap/1, xa_air_l_parse_cap_list/2, xa_air_l_parse_caps/1, xa_air_l_strip_contracts/1, xa_air_l_ret_count_from_type/1, xa_air_l_ret_guards_list/3, xa_air_l_ret_guards_from_type/1, xa_air_l_let_bind_name/1, xa_air_l_special_form_p/1, xa_air_l_push_all_mode/5, xa_air_l_push_seq_mode/5, xa_air_l_bind_let_names/2, xa_air_l_bind_sym_names/2, xa_air_l_push_let_binds/6, xa_air_l_push_cond_clauses/5, xa_air_l_push_case_clauses/6, xa_air_l_push_thread_nonlast/3, xa_air_l_retcnt_capacity/1, xa_air_l_infer_call_retcnt/3, xa_air_l_infer_call_retcnt_args/4, xa_air_l_infer_retcnt_loop/4, xa_air_l_seed_param_names_set/2, xa_air_l_infer_expr_retcnt/3, xa_air_l_infer_fn_retcnt/3, xa_air_l_fnsigs_to_retmap_defs/2, xa_air_l_call_can_mv_p/4, xa_air_l_call_can_mv_p_args/5, xa_air_l_expr_can_mv_loop/3, xa_air_l_build_mv_cand_set/2, xa_air_l_filter_mv_defs/4, xa_air_l_retcnt_fp_pass/3, xa_air_l_retcnt_fp_loop/3, xa_air_l_apply_retcnt_defs/5, xa_air_l_def_tail/2, xa_air_l_parse_def/1, xa_air_l_resolve_retcnts/2, xa_air_l_std_getor_apply/2, xa_air_l_std_getor_body_p/1, xa_air_l_std_getor_p/2, xa_air_l_std_getor_key/1, xa_air_l_std_getor_call_p/2, xa_air_l_std_getor_mark/3, xa_air_l_exact_mv_loop/5, xa_air_l_exact_cands/3, xa_air_l_exact_fp_pass/5, xa_air_l_exact_fp_loop/5, xa_air_l_scan_top_loop/5, xa_air_l_validate_thread_steps/1, xa_air_l_quote_eval/2, xa_air_l_inline_only_builtin_p/1, xa_air_l_pred_kind/1, xa_air_l_cmp_op/1, xa_air_l_unary_h_op/1, xa_air_l_compound_pair_ops/1, xa_air_l_binary_h_op/1, xa_air_l_ternary_h_op/1, xa_air_l_w13_fp_builtin/1, xa_air_l_rt_builtin_lo/1, xa_air_l_rt_builtin_mid/1, xa_air_l_rt_builtin_hi/1, xa_air_l_rt_builtin/1, xa_air_l_fold_binop_loop/4, xa_air_l_fold_arith_loop/4, xa_air_l_fold_arith/3, xa_air_l_build_list_loop/3, xa_air_l_build_map_loop/3, xa_air_l_check_let_binds/2, xa_air_l_check_mv_vars/2, xa_air_l_lookup_var/2, xa_air_l_bind_lex/4, xa_air_l_bind_parallel_env_st/3, xa_air_l_bind_mv_env_st/4, xa_air_l_bind_parallel_env/2, xa_air_l_bind_mv_env/3, xa_air_l_mut_blk_args_keys/3, xa_air_l_mut_blk_args/1, xa_air_l_put_mut_params/3, xa_air_l_open_blk_mut/4, xa_air_l_jump_term/3, xa_air_l_br_term/4, xa_air_l_sacc_copy/3, xa_air_l_apply_refine/4, xa_air_l_apply_pguards_loop/4, xa_air_l_emit_br_plain/3, xa_air_l_emit_plain_vec_guard_br/4, xa_air_l_guard_ok_blk/3, xa_air_l_guard_fail_blk/3, xa_air_l_finish_guard_blks/4, xa_air_l_emit_tup_retguard/5, xa_air_l_emit_tvec_retguard/6, xa_air_l_emit_adt_retguard/6, xa_air_l_emit_struct_retguard/5, xa_air_l_emit_one_retguard_nonopt/3, xa_air_l_gk_symlit_p/1, xa_air_l_emit_symlit_retguard/5, xa_air_l_gk_rec_p/1, xa_air_l_emit_rec_retguard/5, xa_air_l_gk_or_p/1, xa_air_l_gk_int_p/1, xa_air_l_gk_expand/1, xa_air_l_int_kind_p/1, xa_air_l_gk_head_p/1, xa_air_l_gk_opt_inner/1, xa_air_l_kind_testable_p/1, xa_air_l_emit_guard_jump/3, xa_air_l_emit_kind_test_br/5, xa_air_l_emit_opt_test_br/5, xa_air_l_emit_guard_test_br/5, xa_air_l_emit_or_members_br/5, xa_air_l_emit_int_retguard/2, xa_air_l_emit_or_retguard/3, xa_air_l_emit_one_retguard/3, xa_air_l_emit_pvec_retguard/4, xa_air_l_apply_retguards_loop/4, xa_air_l_tail_retguard_kind/1, xa_air_l_result_count/1, xa_air_l_emit_catch_exit/3, xa_air_l_finish_val/4, xa_air_l_ret_guards_covered_p/2]).
-export_type([xa_air_l_str_list/0, xa_air_l_sym_list/0, xa_air_l_str_pair/0, xa_air_l_str_map/0, xa_air_l_str_set/0, xa_air_l_eff_map/0]).

%% List of SSA variable names, diagnostic messages, or reserved identifier strings.
-type xa_air_l_str_list() :: list(string()).

%% List of generated or parameter symbol names in AST lowering.
-type xa_air_l_sym_list() :: list(atom()).

%% Pair of AIR-H opcode strings for compound accessor expansions (`cadr`/`cddr`/etc.).
-type xa_air_l_str_pair() :: {string(), string()}.

%% String-to-string lookup map used by lowering environments and kind maps.
-type xa_air_l_str_map() :: #{string() => string()}.

%% String membership set used by Tarjan SCC and f64 box-elision analyses.
-type xa_air_l_str_set() :: #{string() => boolean()}.

%% Function-name to effect-bitmask map used by interprocedural effect summarization.
-type xa_air_l_eff_map() :: #{string() => integer()}.

%% Check whether an integer fits in the signed 61-bit tagged fixnum range ([-2^60, 2^60-1]).
% -spec xa_air_l_fixnum_fits(any()) -> boolean().
xa_air_l_fixnum_fits(N) ->
    ((N >= -1152921504606846976) andalso (N =< 1152921504606846975)).

%% Test whether a value is a symbol whose print name equals the target string.
% -spec xa_air_l_sym_eq(any(), string()) -> boolean().
xa_air_l_sym_eq(S, Target) ->
    (is_atom(S) andalso (al_str(S) =:= Target)).

%% Extract the leading symbol name of a list form as a string, or nil for non-symbol heads.
xa_air_l_head_name(Expr) ->
    case ((is_list(Expr) andalso Expr =/= []) andalso is_atom(al_car(Expr))) of
        true -> al_str(al_car(Expr));
        false -> nil
    end.

%% Concatenate verifier error entries into a single `; `-delimited diagnostic string.
% -spec xa_air_l_join_errs(any(), string()) -> string().
xa_air_l_join_errs(Errs, Acc) ->
    case (Errs =:= nil orelse Errs =:= []) of
        true -> Acc;
        false -> case (is_list(Errs) andalso Errs =/= []) of
            true -> Hd = al_car(Errs),
            S = case is_list(Hd) of
                true -> Hd;
                false -> al_str(Hd)
            end,
            Nxt = case (Acc =:= "") of
                true -> S;
                false -> xa_cat3(Acc, "; ", S)
            end,
            xa_air_l_join_errs(al_cdr(Errs), Nxt);
            false -> S_1 = case is_list(Errs) of
                true -> Errs;
                false -> al_str(Errs)
            end,
            case (Acc =:= "") of
                true -> S_1;
                false -> xa_cat3(Acc, "; ", S_1)
            end
        end
    end.

%% Build an AIR return-type list containing the requested count of `val` entries.
% -spec xa_air_l_n_vals(integer(), xa_air_l_str_list()) -> xa_air_l_str_list().
xa_air_l_n_vals(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_air_l_n_vals(al_wrap((N - 1)), al_cons("val", Acc))
    end.

%% Take the first N elements of a list, padding missing tail slots with nil.
% -spec xa_air_l_take_n(list(), integer(), list()) -> list().
xa_air_l_take_n(Xs, N, Acc) ->
    case (N =< 0) of
        true -> lists:reverse(Acc);
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> xa_air_l_take_n(nil, al_wrap((N - 1)), al_cons(nil, Acc));
            false -> xa_air_l_take_n(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
        end
    end.

%% Wrap SSA variable names into `(var <name>)` AIR instruction operands.
% -spec xa_air_l_map_vars(xa_air_l_str_list(), list()) -> list().
xa_air_l_map_vars(Vnames, Acc) ->
    case (Vnames =:= nil orelse Vnames =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_map_vars(al_cdr(Vnames), al_cons([var, al_car(Vnames)], Acc))
    end.

%% Recognize `!`-prefixed capability or annotation symbols (length > 1, leading `!`).
% -spec xa_air_l_bang_sym_p(any()) -> boolean().
xa_air_l_bang_sym_p(X) ->
    case is_atom(X) of
        true ->
            begin
                S = al_str(X),
                ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33))
            end;
        false -> nil
    end.

%% Check that a syntactic keyword is not shadowed by a lexical binding or user function.
% -spec xa_air_l_kw_free_p(string(), any(), any()) -> boolean().
xa_air_l_kw_free_p(Nm, Env, FnSigs) ->
    (al_null(xa_sb_has_p(Nm, Env)) andalso al_null(xa_sb_has_p(Nm, FnSigs))).

%% State vector: 5-slot hot (vec vid insts-rev blk-hdr fblks cold) + 27-slot cold
%% Hot slots:
%%  0: next-vid          1: cur-binsts-rev    2: blk-hdr (nil or (vec bname bparams battrs))
%%  3: finished-blks-rev 4: cold (25 slots)
%% Cold slots:
%%  0: cur-fn            1: cur-arity         2: cur-ret-count     3: fn-sigs
%%  4: data-tbl          5: data-rev          6: next-data-id      7: next-bid
%%  8: used-names        9: loop-hdr-p       10: arena-depth      11: catch-stack
%%  12: req-caps         13: fn-caps          14: ret-guards       15: (self-target . pguards)
%%  16: pure-clo-p       17: is-main-p        18: next-lam-id      19: lifted-fns-rev
%%  20: setq-names       21: mut-keys         22: mut-vals         23: next-mut-id
%%  24: root-fn          25: fbip-vars        26: dbg (`-g` only: `#(current-src keymap)`, see xa_dwarf_stmt.aln)
xa_air_l_mk_st(FnSigs, DataTbl, DataRev, NextDataId) ->
    al_vec([
        0,
        nil,
        nil,
        nil,
        al_vec([
            nil,
            0,
            1,
            FnSigs,
            DataTbl,
            DataRev,
            NextDataId,
            0,
            #{},
            nil,
            0,
            nil,
            0,
            0,
            nil,
            ["entry"],
            nil,
            nil,
            0,
            nil,
            nil,
            nil,
            nil,
            0,
            nil,
            nil,
            nil
        ])
    ]).

%% Read the name of the function currently being lowered from cold state.
xa_air_l_st_fn(St) ->
    al_at(al_at(St, 4), 0).

%% Read the parameter count of the function currently being lowered.
xa_air_l_st_arity(St) ->
    al_at(al_at(St, 4), 1).

%% Read the declared or inferred return arity of the current function (negative means callee-forwarded).
xa_air_l_st_retcnt(St) ->
    al_at(al_at(St, 4), 2).

%% Read the module function signature map (`name -> (arity retcnt caps ret-guards)`).
xa_air_l_st_fnsigs(St) ->
    al_at(al_at(St, 4), 3).

%% Read the deduplication map from interned constant keys to module data labels.
xa_air_l_st_datatbl(St) ->
    al_at(al_at(St, 4), 4).

%% Read the reversed list of interned module data entries emitted so far.
xa_air_l_st_datarev(St) ->
    al_at(al_at(St, 4), 5).

%% Read the next sequential counter for interned module data labels.
xa_air_l_st_dataid(St) ->
    al_at(al_at(St, 4), 6).

%% Read the next SSA value counter used to mint fresh virtual register names.
xa_air_l_st_vid(St) ->
    al_at(St, 0).

%% Read the next basic-block counter used to mint fresh block labels.
xa_air_l_st_bid(St) ->
    al_at(al_at(St, 4), 7).

%% Read the set of reserved SSA names (such as parameters) that fresh value IDs must avoid.
xa_air_l_st_used(St) ->
    al_at(al_at(St, 4), 8).

%% Read the label of the currently open basic block, or nil when no block is open.
xa_air_l_st_bname(St) ->
    H = al_at(St, 2),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_at(H, 0)
    end.

%% Read the SSA block-parameter list of the currently open basic block.
xa_air_l_st_bparams(St) ->
    H = al_at(St, 2),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_at(H, 1)
    end.

%% Read the reversed instruction list accumulated in the currently open basic block.
xa_air_l_st_binsts(St) ->
    al_at(St, 1).

%% Read the attribute list (e.g. `cold`, `handler`) of the currently open basic block.
xa_air_l_st_battrs(St) ->
    H = al_at(St, 2),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_at(H, 2)
    end.

%% Read the reversed list of finalized raw basic blocks for the current function.
xa_air_l_st_fblks(St) ->
    al_at(St, 3).

%% Read whether a self-tail-call back-edge was emitted, requiring a `loop-header` block attribute.
xa_air_l_st_loophdr(St) ->
    al_at(al_at(St, 4), 9).

%% Read the current lexical nesting depth of enclosing `with-arena` regions.
xa_air_l_st_adepth(St) ->
    al_at(al_at(St, 4), 10).

%% Read the stack of lexically enclosing `catch-return` frames for local early-return lowering.
xa_air_l_st_cstack(St) ->
    al_at(al_at(St, 4), 11).

%% Read the bitmask of capabilities dynamically required by instructions lowered in the current function.
xa_air_l_st_rcaps(St) ->
    al_at(al_at(St, 4), 12).

%% Read the declared capability bitmask of the function currently being lowered.
xa_air_l_st_fncaps(St) ->
    al_at(al_at(St, 4), 13).

%% Read the per-slot return type guard kinds enforced before returning from the current function.
xa_air_l_st_retguards(St) ->
    al_at(al_at(St, 4), 14).

%% Read the target block label for self-tail-call jumps (`entry` or `body_0` after parameter guards); slot 15's head is
%% `(label . self1-plan)` while a guard-bypass plan is installed (see `xa-air-l-s1-plan`).
xa_air_l_st_selftgt(St) ->
    X = al_car(al_at(al_at(St, 4), 15)),
    case (is_list(X) andalso X =/= []) of
        true -> al_car(X);
        false -> X
    end.

%% Read the current function's self-tail guard-bypass plan (`xa-air-l-s1-plan`), or nil.
xa_air_l_st_self1(St) ->
    X = al_car(al_at(al_at(St, 4), 15)),
    case (is_list(X) andalso X =/= []) of
        true -> al_cdr(X);
        false -> nil
    end.

%% Install or replace the current function's self-tail guard-bypass plan.
xa_air_l_st_set_self1(St, Plan) ->
    xa_air_l_st_with_cold(
        St,
        vec_set(al_at(St, 4), 15, al_cons(al_cons(xa_air_l_st_selftgt(St), Plan), xa_air_l_st_pguards(St)))
    ).

%% Read the per-parameter scalar guard kinds re-enforced on self-tail-call back-edges, or nil when none exist.
xa_air_l_st_pguards(St) ->
    al_cdr(al_at(al_at(St, 4), 15)).

%% Read whether closures in this module are statically verified pure (omitting `dyn` caps on calls).
xa_air_l_st_pureclop(St) ->
    al_at(al_at(St, 4), 16).

%% Read whether the function currently being lowered is the synthetic top-level entry function.
xa_air_l_st_ismainp(St) ->
    al_at(al_at(St, 4), 17).

%% Read the next sequential counter for naming lifted `lambda` functions.
xa_air_l_st_lamid(St) ->
    al_at(al_at(St, 4), 18).

%% Read the reversed list of lifted `lambda` AIR functions accumulated across the module.
xa_air_l_st_lifted(St) ->
    al_at(al_at(St, 4), 19).

%% Read the set of variable names assigned via `__xa_setq` anywhere in the current function.
xa_air_l_st_setqnames(St) ->
    al_at(al_at(St, 4), 20).

%% Read the ordered list of active mutable-variable keys threaded as implicit SSA block parameters.
xa_air_l_st_mutkeys(St) ->
    al_at(al_at(St, 4), 21).

%% Read the map from active mutable-variable keys to their current SSA value names.
xa_air_l_st_mutvals(St) ->
    al_at(al_at(St, 4), 22).

%% Read the next disambiguating ID counter for unique mutable-variable keys (`name@id`).
xa_air_l_st_mutid(St) ->
    al_at(al_at(St, 4), 23).

%% Read the enclosing top-level function name used to namespace lifted lambda symbols.
xa_air_l_st_rootfn(St) ->
    al_at(al_at(St, 4), 24).

%% Read the current function's FBIP linear-ownership SSA variable maps `(rlin mlin vlin)`, or nil.
xa_air_l_st_fbip(St) ->
    al_at(al_at(St, 4), 25).

%% Rebuild the hot 5-slot lowering state vector with a replacement cold state vector.
xa_air_l_st_with_cold(St, Ncold) ->
    al_vec([al_at(St, 0), al_at(St, 1), al_at(St, 2), al_at(St, 3), Ncold]).

%% Reset per-function lowering state (blocks, counters, caps, mutables) while preserving module-wide data
%% and lifted lambdas.
xa_air_l_st_reset_fn(St, Fname, Arity, Retcnt, Used, FnCaps, RetGuards, SelfTgt, Pguards) ->
    C = al_at(St, 4),
    al_vec([
        0,
        nil,
        nil,
        nil,
        al_vec([
            Fname,
            Arity,
            Retcnt,
            al_at(C, 3),
            al_at(C, 4),
            al_at(C, 5),
            al_at(C, 6),
            0,
            Used,
            nil,
            0,
            nil,
            0,
            FnCaps,
            RetGuards,
            al_cons(SelfTgt, Pguards),
            al_at(C, 16),
            al_at(C, 17),
            al_at(C, 18),
            al_at(C, 19),
            al_at(C, 20),
            nil,
            #{},
            0,
            al_at(C, 24),
            nil,
            nil
        ])
    ]).

%% Replace the currently open basic block header and instruction list in the lowering state.
xa_air_l_st_set_blk(St, Bname, Bparams, Binsts, Battrs) ->
    Hdr = case ((Bname =:= nil orelse Bname =:= []) andalso
        (Bparams =:= nil orelse Bparams =:= []) andalso
        (Battrs =:= nil orelse Battrs =:= [])) of
        true -> nil;
        false -> al_vec([Bname, Bparams, Battrs])
    end,
    al_vec([al_at(St, 0), Binsts, Hdr, al_at(St, 3), al_at(St, 4)]).

%% Prepend a closed raw block to the function's finished block list and clear the open block.
xa_air_l_st_add_fblk(St, Fblk) ->
    al_vec([al_at(St, 0), nil, nil, al_cons(Fblk, al_at(St, 3)), al_at(St, 4)]).

%% Update both the next SSA value counter and the reserved-names map.
xa_air_l_st_set_vid(St, Vid, Used) ->
    C = al_at(St, 4),
    al_vec([
        Vid,
        al_at(St, 1),
        al_at(St, 2),
        al_at(St, 3),
        al_vec([
            al_at(C, 0),
            al_at(C, 1),
            al_at(C, 2),
            al_at(C, 3),
            al_at(C, 4),
            al_at(C, 5),
            al_at(C, 6),
            al_at(C, 7),
            Used,
            al_at(C, 9),
            al_at(C, 10),
            al_at(C, 11),
            al_at(C, 12),
            al_at(C, 13),
            al_at(C, 14),
            al_at(C, 15),
            al_at(C, 16),
            al_at(C, 17),
            al_at(C, 18),
            al_at(C, 19),
            al_at(C, 20),
            al_at(C, 21),
            al_at(C, 22),
            al_at(C, 23),
            al_at(C, 24),
            al_at(C, 25),
            al_at(C, 26)
        ])
    ]).

%% Advance the hot SSA value counter without reallocating the cold state vector.
xa_air_l_st_set_vid_only(St, Vid) ->
    al_vec([Vid, al_at(St, 1), al_at(St, 2), al_at(St, 3), al_at(St, 4)]).

%% Atomically advance the SSA value counter and prepend an emitted instruction to the open block.
xa_air_l_st_set_vid_inst(St, Vid, Ins) ->
    al_vec([
        Vid,
        al_cons(xa_air_l_dbg_ins(St, Ins), al_at(St, 1)),
        al_at(St, 2),
        al_at(St, 3),
        al_at(St, 4)
    ]).

%% Prepend an instruction onto the currently open basic block's reversed instruction list.
xa_air_l_st_push_inst(St, Ins) ->
    al_vec([
        al_at(St, 0),
        al_cons(xa_air_l_dbg_ins(St, Ins), al_at(St, 1)),
        al_at(St, 2),
        al_at(St, 3),
        al_at(St, 4)
    ]).

%% The `-g` debug slot (`#(current-src keymap)`), nil in an ordinary build.
xa_air_l_st_dbg(St) ->
    al_at(al_at(St, 4), 26).

%% Replace the `-g` debug slot.
xa_air_l_st_set_dbg(St, D) ->
    xa_air_l_st_with_cold(St, vec_set(al_at(St, 4), 26, D)).

%% Instruction `ins` stamped with the current `-g` source position (`ins` itself in an ordinary build).
xa_air_l_dbg_ins(St, Ins) ->
    D = al_at(al_at(St, 4), 26),
    case (D =:= nil orelse D =:= []) of
        true -> Ins;
        false -> xa_dws_l_stamp(Ins, D)
    end.

%% Update the next basic-block ID counter in the cold lowering state.
xa_air_l_st_set_bid(St, Bid) ->
    C = al_at(St, 4),
    xa_air_l_st_with_cold(St, vec_set(C, 7, Bid)).

%% Update the module interned-data lookup table, reversed entry list, and next data ID counter.
xa_air_l_st_set_data(St, DataTbl, DataRev, DataId) ->
    C = al_at(St, 4),
    xa_air_l_st_with_cold(
        St,
        al_vec([
            al_at(C, 0),
            al_at(C, 1),
            al_at(C, 2),
            al_at(C, 3),
            DataTbl,
            DataRev,
            DataId,
            al_at(C, 7),
            al_at(C, 8),
            al_at(C, 9),
            al_at(C, 10),
            al_at(C, 11),
            al_at(C, 12),
            al_at(C, 13),
            al_at(C, 14),
            al_at(C, 15),
            al_at(C, 16),
            al_at(C, 17),
            al_at(C, 18),
            al_at(C, 19),
            al_at(C, 20),
            al_at(C, 21),
            al_at(C, 22),
            al_at(C, 23),
            al_at(C, 24),
            al_at(C, 25),
            al_at(C, 26)
        ])
    ).

%% Mark the current function as having a self-tail-call back-edge so its target block gets `loop-header`.
xa_air_l_st_set_loophdr(St) ->
    C = al_at(St, 4),
    xa_air_l_st_with_cold(St, vec_set(C, 9, true)).

%% Update the active `with-arena` nesting depth in the lowering state.
xa_air_l_st_set_adepth(St, Ad) ->
    C = al_at(St, 4),
    xa_air_l_st_with_cold(St, vec_set(C, 10, Ad)).

%% Replace the active lexical `catch-return` handler stack in the lowering state.
xa_air_l_st_set_cstack(St, Cs) ->
    C = al_at(St, 4),
    xa_air_l_st_with_cold(St, vec_set(C, 11, Cs)).

%% Bitwise-OR a required capability bitmask into the current function's observed capability set.
xa_air_l_st_add_cap(St, CapBit) ->
    C = al_at(St, 4),
    case ((al_at(C, 12) band CapBit) =:= CapBit) of
        true -> St;
        false -> xa_air_l_st_with_cold(St, vec_set(C, 12, (al_at(C, 12) bor CapBit)))
    end.

%% Configure per-function lowering options: immutable module-wide pure-closure mode, entry-function flag, `setq` set,
%% and root function name.
xa_air_l_st_set_opts(St, PureCloP, IsMainP, SetqNames, RootFn) ->
    C = al_at(St, 4),
    xa_air_l_st_with_cold(
        St,
        al_vec([
            al_at(C, 0),
            al_at(C, 1),
            al_at(C, 2),
            al_at(C, 3),
            al_at(C, 4),
            al_at(C, 5),
            al_at(C, 6),
            al_at(C, 7),
            al_at(C, 8),
            al_at(C, 9),
            al_at(C, 10),
            al_at(C, 11),
            al_at(C, 12),
            al_at(C, 13),
            al_at(C, 14),
            al_at(C, 15),
            PureCloP,
            IsMainP,
            al_at(C, 18),
            al_at(C, 19),
            SetqNames,
            al_at(C, 21),
            al_at(C, 22),
            al_at(C, 23),
            RootFn,
            al_at(C, 25),
            al_at(C, 26)
        ])
    ).

%% Set the current function's FBIP linear-ownership SSA variable maps `(rlin mlin vlin)`.
xa_air_l_st_set_fbip(St, FbipVars) ->
    C = al_at(St, 4),
    xa_air_l_st_with_cold(St, vec_set(C, 25, FbipVars)).

%% Update the SSA mutable-variable threading state (key order, key-to-SSA map, and key counter).
xa_air_l_st_set_mut(St, MutKeys, MutVals, MutId) ->
    C = al_at(St, 4),
    xa_air_l_st_with_cold(
        St,
        al_vec([
            al_at(C, 0),
            al_at(C, 1),
            al_at(C, 2),
            al_at(C, 3),
            al_at(C, 4),
            al_at(C, 5),
            al_at(C, 6),
            al_at(C, 7),
            al_at(C, 8),
            al_at(C, 9),
            al_at(C, 10),
            al_at(C, 11),
            al_at(C, 12),
            al_at(C, 13),
            al_at(C, 14),
            al_at(C, 15),
            al_at(C, 16),
            al_at(C, 17),
            al_at(C, 18),
            al_at(C, 19),
            al_at(C, 20),
            MutKeys,
            MutVals,
            MutId,
            al_at(C, 24),
            al_at(C, 25),
            al_at(C, 26)
        ])
    ).

%% Update module-wide function signatures, lambda counter, and lifted lambda list.
xa_air_l_st_set_lam(St, FnSigs, LamId, LiftedFns) ->
    C = al_at(St, 4),
    xa_air_l_st_with_cold(
        St,
        al_vec([
            al_at(C, 0),
            al_at(C, 1),
            al_at(C, 2),
            FnSigs,
            al_at(C, 4),
            al_at(C, 5),
            al_at(C, 6),
            al_at(C, 7),
            al_at(C, 8),
            al_at(C, 9),
            al_at(C, 10),
            al_at(C, 11),
            al_at(C, 12),
            al_at(C, 13),
            al_at(C, 14),
            al_at(C, 15),
            al_at(C, 16),
            al_at(C, 17),
            LamId,
            LiftedFns,
            al_at(C, 20),
            al_at(C, 21),
            al_at(C, 22),
            al_at(C, 23),
            al_at(C, 24),
            al_at(C, 25),
            al_at(C, 26)
        ])
    ).

%% Construct a fresh per-function lowering state for a lifted `lambda` while sharing module data and
%% lambda counters.
xa_air_l_st_mk_lam(St, LamName, Arity, Retcnt, FnSigs0, Rguards, SelfTgt, Pguards, NlamId, Sq, Root0, Used0) ->
    C = al_at(St, 4),
    al_vec([
        0,
        nil,
        nil,
        nil,
        al_vec([
            LamName,
            Arity,
            Retcnt,
            FnSigs0,
            al_at(C, 4),
            al_at(C, 5),
            al_at(C, 6),
            0,
            Used0,
            nil,
            0,
            nil,
            0,
            al_at(C, 13),
            Rguards,
            al_cons(SelfTgt, Pguards),
            al_at(C, 16),
            nil,
            NlamId,
            al_at(C, 19),
            Sq,
            nil,
            #{},
            0,
            Root0,
            nil,
            al_at(C, 26)
        ])
    ]).

%% Restore the enclosing function's lowering state after compiling a lambda, merging back data,
%% signatures, and lifted lambdas.
xa_air_l_st_restore_lam(St, StEnd, FnSigs1, Nlifted) ->
    C = al_at(St, 4),
    xa_air_l_st_with_cold(
        St,
        al_vec([
            al_at(C, 0),
            al_at(C, 1),
            al_at(C, 2),
            FnSigs1,
            xa_air_l_st_datatbl(StEnd),
            xa_air_l_st_datarev(StEnd),
            xa_air_l_st_dataid(StEnd),
            al_at(C, 7),
            al_at(C, 8),
            al_at(C, 9),
            al_at(C, 10),
            al_at(C, 11),
            al_at(C, 12),
            al_at(C, 13),
            al_at(C, 14),
            al_at(C, 15),
            al_at(C, 16),
            al_at(C, 17),
            xa_air_l_st_lamid(StEnd),
            Nlifted,
            al_at(C, 20),
            al_at(C, 21),
            al_at(C, 22),
            al_at(C, 23),
            al_at(C, 24),
            al_at(C, 25),
            al_at(C, 26)
        ])
    ).

%% Zero-allocation decimal string for SSA indices 64..127 (binary dispatch into static RO-data).
% local
% -spec xa_air_l_num_str_hi(integer()) -> string().
xa_air_l_num_str_hi(Vid) ->
    case (Vid < 96) of
        true -> case (Vid < 80) of
            true -> case (Vid < 72) of
                true ->
                    case Vid of
                        64 -> "64";
                        65 -> "65";
                        66 -> "66";
                        67 -> "67";
                        68 -> "68";
                        69 -> "69";
                        70 -> "70";
                        _ -> "71"
                    end;
                false ->
                    case Vid of
                        72 -> "72";
                        73 -> "73";
                        74 -> "74";
                        75 -> "75";
                        76 -> "76";
                        77 -> "77";
                        78 -> "78";
                        _ -> "79"
                    end
            end;
            false -> case (Vid < 88) of
                true -> case Vid of
                    80 -> "80";
                    81 -> "81";
                    82 -> "82";
                    83 -> "83";
                    84 -> "84";
                    85 -> "85";
                    86 -> "86";
                    _ -> "87"
                end;
                false -> case Vid of
                    88 -> "88";
                    89 -> "89";
                    90 -> "90";
                    91 -> "91";
                    92 -> "92";
                    93 -> "93";
                    94 -> "94";
                    _ -> "95"
                end
            end
        end;
        false -> case (Vid < 112) of
            true -> case (Vid < 104) of
                true ->
                    case Vid of
                        96 -> "96";
                        97 -> "97";
                        98 -> "98";
                        99 -> "99";
                        100 -> "100";
                        101 -> "101";
                        102 -> "102";
                        _ -> "103"
                    end;
                false ->
                    case Vid of
                        104 -> "104";
                        105 -> "105";
                        106 -> "106";
                        107 -> "107";
                        108 -> "108";
                        109 -> "109";
                        110 -> "110";
                        _ -> "111"
                    end
            end;
            false -> case (Vid < 120) of
                true -> case Vid of
                    112 -> "112";
                    113 -> "113";
                    114 -> "114";
                    115 -> "115";
                    116 -> "116";
                    117 -> "117";
                    118 -> "118";
                    _ -> "119"
                end;
                false -> case Vid of
                    120 -> "120";
                    121 -> "121";
                    122 -> "122";
                    123 -> "123";
                    124 -> "124";
                    125 -> "125";
                    126 -> "126";
                    _ -> "127"
                end
            end
        end
    end.

%% Zero-allocation decimal string for small SSA indices 0..127 (binary dispatch into static RO-data), else `number-to-string`.
% local
% -spec xa_air_l_num_str(integer()) -> string().
xa_air_l_num_str(Vid) ->
    case ((Vid < 0) orelse (Vid >= 128)) of
        true -> al_str(Vid);
        false -> case (Vid >= 64) of
            true -> xa_air_l_num_str_hi(Vid);
            false -> case (Vid < 32) of
                true -> case (Vid < 16) of
                    true -> case (Vid < 8) of
                        true ->
                            case Vid of
                                0 -> "0";
                                1 -> "1";
                                2 -> "2";
                                3 -> "3";
                                4 -> "4";
                                5 -> "5";
                                6 -> "6";
                                _ -> "7"
                            end;
                        false ->
                            case Vid of
                                8 -> "8";
                                9 -> "9";
                                10 -> "10";
                                11 -> "11";
                                12 -> "12";
                                13 -> "13";
                                14 -> "14";
                                _ -> "15"
                            end
                    end;
                    false -> case (Vid < 24) of
                        true -> case Vid of
                            16 -> "16";
                            17 -> "17";
                            18 -> "18";
                            19 -> "19";
                            20 -> "20";
                            21 -> "21";
                            22 -> "22";
                            _ -> "23"
                        end;
                        false -> case Vid of
                            24 -> "24";
                            25 -> "25";
                            26 -> "26";
                            27 -> "27";
                            28 -> "28";
                            29 -> "29";
                            30 -> "30";
                            _ -> "31"
                        end
                    end
                end;
                false -> case (Vid < 48) of
                    true -> case (Vid < 40) of
                        true ->
                            case Vid of
                                32 -> "32";
                                33 -> "33";
                                34 -> "34";
                                35 -> "35";
                                36 -> "36";
                                37 -> "37";
                                38 -> "38";
                                _ -> "39"
                            end;
                        false ->
                            case Vid of
                                40 -> "40";
                                41 -> "41";
                                42 -> "42";
                                43 -> "43";
                                44 -> "44";
                                45 -> "45";
                                46 -> "46";
                                _ -> "47"
                            end
                    end;
                    false -> case (Vid < 56) of
                        true -> case Vid of
                            48 -> "48";
                            49 -> "49";
                            50 -> "50";
                            51 -> "51";
                            52 -> "52";
                            53 -> "53";
                            54 -> "54";
                            _ -> "55"
                        end;
                        false -> case Vid of
                            56 -> "56";
                            57 -> "57";
                            58 -> "58";
                            59 -> "59";
                            60 -> "60";
                            61 -> "61";
                            62 -> "62";
                            _ -> "63"
                        end
                    end
                end
            end
        end
    end.

%% Scan forward from the value counter until finding a prefixed SSA name absent from the reserved set.
xa_air_l_fresh_val_loop(Pfx, Vid, Used) ->
    Cand = (Pfx ++ xa_air_l_num_str(Vid)),
    case ((Used =:= nil orelse Used =:= []) orelse al_null(maps:is_key(Cand, Used))) of
        true -> al_cons(Cand, al_wrap((Vid + 1)));
        false -> xa_air_l_fresh_val_loop(Pfx, al_wrap((Vid + 1)), Used)
    end.

%% Allocate a single fresh SSA variable name and advance the lowering state's value counter.
xa_air_l_fresh_val(Pfx, St) ->
    R = xa_air_l_fresh_val_loop(Pfx, xa_air_l_st_vid(St), xa_air_l_st_used(St)),
    al_cons(al_car(R), xa_air_l_st_set_vid_only(St, al_cdr(R))).

%% Allocate a sequence of fresh SSA variable names for multi-value destinations or block parameters.
xa_air_l_fresh_vals_loop(Pfx, N, St, Acc) ->
    case (N =< 0) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            Vr = xa_air_l_fresh_val(Pfx, St),
            xa_air_l_fresh_vals_loop(Pfx, al_wrap((N - 1)), al_cdr(Vr), al_cons(al_car(Vr), Acc))
    end.

%% Allocate a fresh basic-block label and advance the lowering state's block counter.
xa_air_l_fresh_blk(Pfx, St) ->
    Bid = xa_air_l_st_bid(St),
    Nm = (Pfx ++ al_str(Bid)),
    St1 = xa_air_l_st_set_bid(St, al_wrap((Bid + 1))),
    al_cons(Nm, St1).

%% Deduplicate a constant payload into module data, returning an existing label on hit or allocating a new entry.
xa_air_l_intern_data(Pfx, Kind, Key, Payload, St) ->
    Tbl = xa_air_l_st_datatbl(St),
    Lbl0 = maps:get(Key, Tbl, nil),
    case (not (Lbl0 =:= nil orelse Lbl0 =:= [])) of
        true -> al_cons(Lbl0, St);
        false ->
            Did = xa_air_l_st_dataid(St),
            Lbl = (Pfx ++ al_str(Did)),
            Ntbl = al_put(Tbl, Key, Lbl),
            Ndata = al_cons([Lbl, Kind, Payload], xa_air_l_st_datarev(St)),
            St1 = xa_air_l_st_set_data(St, Ntbl, Ndata, al_wrap((Did + 1))),
            al_cons(Lbl, St1)
    end.

%% Push vector elements `i..n-1` onto the bounded-size traversal stack `stk` tail-recursively.
xa_air_l_small_vec_push(V, I, N, Stk) ->
    case (I >= N) of
        true -> Stk;
        false -> xa_air_l_small_vec_push(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Stk))
    end.

%% Tail-recursively check whether an S-expression datum (pairs and vectors) contains at most `rem` nodes.
xa_air_l_small_sexp_p(Cur, Stk, Rem) ->
    case (Rem =< 0) of
        true -> nil;
        false -> case (is_list(Cur) andalso Cur =/= []) of
            true -> xa_air_l_small_sexp_p(al_car(Cur), al_cons(al_cdr(Cur), Stk), al_wrap((Rem - 1)));
            false -> case (is_tuple(Cur) andalso element(1, Cur) =:= al_vec) of
                true -> N = al_len(Cur),
                case (N >= Rem) of
                    true -> nil;
                    false -> case (N =:= 0) of
                        true -> case (Stk =:= nil orelse Stk =:= []) of
                            true -> true;
                            false -> xa_air_l_small_sexp_p(al_car(Stk), al_cdr(Stk), al_wrap((Rem - 1)))
                        end;
                        false -> xa_air_l_small_sexp_p(al_at(Cur, 0), xa_air_l_small_vec_push(Cur, 1, N, Stk), al_wrap((Rem - 1)))
                    end
                end;
                false -> case (Stk =:= nil orelse Stk =:= []) of
                    true -> true;
                    false -> xa_air_l_small_sexp_p(al_car(Stk), al_cdr(Stk), al_wrap((Rem - 1)))
                end
            end
        end
    end.

%% Encode a capability bitmask into AIR `cap` or `caps` instruction attributes (collapsing mask 6 to `fs`).
xa_air_l_caps_attrs(Mask) ->
    case (Mask =:= 0) of
        true -> nil;
        false -> case (Mask =:= 6) of
            true -> [["cap", "fs"]];
            false -> Names = xa_air_cap_names(Mask),
            case ((is_list(Names) andalso Names =/= []) andalso al_null(al_cdr(Names))) of
                true -> [["cap", al_car(Names)]];
                false -> [["caps", Mask]]
            end
        end
    end.

%% Open a new basic block with empty instructions, explicit parameters, and attributes.
xa_air_l_open_blk(Bname, Bparams, Battrs, St) ->
    xa_air_l_st_set_blk(St, Bname, Bparams, nil, Battrs).

%% Append a constructed AIR instruction to the currently open basic block.
xa_air_l_emit_inst(Ins, St) ->
    xa_air_l_st_push_inst(St, Ins).

%% Finalize the open basic block with a terminator, reversing its instructions into program order.
xa_air_l_close_blk(Term, St) ->
    D = xa_air_l_st_dbg(St),
    Fblk = [
        xa_air_l_st_bname(St),
        xa_air_l_st_bparams(St),
        lists:reverse(xa_air_l_st_binsts(St)),
        case (D =:= nil orelse D =:= []) of
            true -> Term;
            false -> xa_dws_l_stamp_term(Term, D)
        end,
        xa_air_l_st_battrs(St)
    ],
    xa_air_l_st_add_fblk(St, Fblk).

%% Emit a single-result AIR instruction with a fresh SSA destination and no attributes.
xa_air_l_emit1(Pfx, Ty, Op, Args, St) ->
    Vr = xa_air_l_fresh_val_loop(Pfx, xa_air_l_st_vid(St), xa_air_l_st_used(St)),
    Vn = al_car(Vr),
    Ins = xa_air_mk_inst([[Vn, Ty]], Op, Args, nil, nil, nil),
    al_cons(Vn, xa_air_l_st_set_vid_inst(St, al_cdr(Vr), Ins)).

%% Emit a single-result AIR instruction with a fresh SSA destination and explicit attributes.
xa_air_l_emit1_attrs(Pfx, Ty, Op, Args, Attrs, St) ->
    Vr = xa_air_l_fresh_val_loop(Pfx, xa_air_l_st_vid(St), xa_air_l_st_used(St)),
    Vn = al_car(Vr),
    Ins = xa_air_mk_inst([[Vn, Ty]], Op, Args, nil, nil, Attrs),
    al_cons(Vn, xa_air_l_st_set_vid_inst(St, al_cdr(Vr), Ins)).

%% Like xa-air-l-emit1, attaching `facts` to the single destination (e.g. a callee's enforced return kind).
xa_air_l_emit1_facts(Pfx, Ty, Op, Args, Facts, St) ->
    Vr = xa_air_l_fresh_val_loop(Pfx, xa_air_l_st_vid(St), xa_air_l_st_used(St)),
    Vn = al_car(Vr),
    Ins = xa_air_mk_inst([[Vn, Ty]], Op, Args, Facts, nil, nil),
    al_cons(Vn, xa_air_l_st_set_vid_inst(St, al_cdr(Vr), Ins)).

%% Convert SSA variable names into `(name "val")` instruction destination descriptors.
xa_air_l_mk_dst_specs(Vns, Acc) ->
    case (Vns =:= nil orelse Vns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_mk_dst_specs(al_cdr(Vns), al_cons([al_car(Vns), "val"], Acc))
    end.

%% Emit a multi-value AIR instruction producing multiple fresh `val` SSA destinations.
xa_air_l_emit_mv(Pfx, N, Op, Args, Attrs, St) ->
    Vr = xa_air_l_fresh_vals_loop(Pfx, N, St, nil),
    Vns = al_car(Vr),
    St1 = al_cdr(Vr),
    Dsts = xa_air_l_mk_dst_specs(Vns, nil),
    Ins = xa_air_mk_inst(Dsts, Op, Args, nil, nil, Attrs),
    al_cons(Vns, xa_air_l_emit_inst(Ins, St1)).

%% Emit a zero-result side-effecting AIR instruction (e.g. region enter/exit or store).
xa_air_l_emit_0(Op, Args, St) ->
    xa_air_l_emit_inst(xa_air_mk_inst(nil, Op, Args, nil, nil, nil), St).

%% Intern a string literal in module data and emit an `h.const` referencing its label with `(kind string)` fact and
%% `(attr slen N)`, its byte length, which constant-table bounds-check folding (xa-air-opt-kb-fn) reads.
xa_air_l_emit_str_const(S, St) ->
    Dr = xa_air_l_intern_data("str_", "string", ("S:" ++ S), S, St),
    Vr = xa_air_l_fresh_val_loop("v", xa_air_l_st_vid(al_cdr(Dr)), xa_air_l_st_used(al_cdr(Dr))),
    Ins = xa_air_mk_inst(
        [[al_car(Vr), "val"]],
        "h.const",
        [['imm-data', al_car(Dr)]],
        [["kind", "string"]],
        nil,
        [["slen", al_len(S)]]
    ),
    al_cons(al_car(Vr), xa_air_l_st_set_vid_inst(al_cdr(Dr), al_cdr(Vr), Ins)).

%% Emit an `h.const` producing the immediate `nil` value.
xa_air_l_emit_nil(St) ->
    xa_air_l_emit1("v", "val", "h.const", [['imm-nil']], St).

%% Emit an `h.const` producing the immediate `t` value.
xa_air_l_emit_t(St) ->
    xa_air_l_emit1("v", "val", "h.const", [['imm-t']], St).

%% Emit an immediate `h.const` for 61-bit fixnums, or intern wider integers as `bigint` module data.
xa_air_l_emit_int(N, St) ->
    case al_truthy(xa_air_l_fixnum_fits(N)) of
        true ->
            R = xa_air_l_emit1("v", "val", "h.const", [['imm-i', N]], St),
            al_cons(al_car(R), xa_vlin_sv_put_ci(al_car(R), N, al_cdr(R)));
        false ->
            Dr = xa_air_l_intern_data("bi_", "bigint", ("B:" ++ al_str(N)), N, St),
            xa_air_l_emit1_facts(
                "v",
                "val",
                "h.const",
                [['imm-data', al_car(Dr)]],
                [["kind", "bigint"]],
                al_cdr(Dr)
            )
    end.

%% Intern an `f64` constant in module data and emit an `h.const` referencing its label. No `(kind f64)` fact is
%% attached: a speculative fixed-offset load inside a branch the optimizer has not yet proven dead would then be
%% bounds-checked against the `f64` header window and rejected by `xa-air-verify-mod`.
xa_air_l_emit_f64(F, St) ->
    Dr = xa_air_l_intern_data("f64_", "f64", ("F:" ++ al_str(F)), F, St),
    xa_air_l_emit1("v", "val", "h.const", [['imm-data', al_car(Dr)]], al_cdr(Dr)).

%% True when element x is a list headed by the reader's `__xa_vec_lit` vector-literal marker.
% -spec xa_air_l_vec_lit_head_p(any()) -> boolean().
xa_air_l_vec_lit_head_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case is_atom(al_car(X)) of true -> xa_air_l_sym_eq(al_car(X), "__xa_vec_lit"); false -> nil end;
        false -> nil
    end.

%% Push every car of list spine x, then a non-nil improper tail (or embedded `__xa_vec_lit` tail), onto the element worklist.
xa_air_l_ml_spine_push(X, Work) ->
    case al_truthy(xa_air_l_vec_lit_head_p(X)) of
        true -> al_cons(X, Work);
        false -> case (is_list(X) andalso X =/= []) of
            true -> xa_air_l_ml_spine_push(al_cdr(X), al_cons(al_car(X), Work));
            false -> case (X =:= nil orelse X =:= []) of
                true -> Work;
                false -> al_cons(X, Work)
            end
        end
    end.

%% Push the elements of vector v from index i onto acc (the result is the element list reversed).
% -spec xa_air_l_ml_vec_rev(any(), integer(), any()) -> any().
xa_air_l_ml_vec_rev(V, I, Acc) ->
    case (I >= al_len(V)) of
        true -> Acc;
        false -> xa_air_l_ml_vec_rev(V, al_wrap((I + 1)), al_cons(al_at(V, I), Acc))
    end.

%% Scan a worklist of element-position values for a `(__xa_vec_lit ...)` form inside pairs or vectors.
% -spec xa_air_l_has_vec_lit_loop(any()) -> boolean().
xa_air_l_has_vec_lit_loop(Work) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> nil;
        false ->
            X = al_car(Work),
            case al_truthy(xa_air_l_vec_lit_head_p(X)) of
                true -> true;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_air_l_has_vec_lit_loop(xa_air_l_ml_spine_push(X, al_cdr(Work)));
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xa_air_l_has_vec_lit_loop(xa_air_l_ml_vec_rev(X, 0, al_cdr(Work)));
                        false -> xa_air_l_has_vec_lit_loop(al_cdr(Work))
                    end
                end
            end
    end.

%% Turn reversed elements into `(v e)` conversion items in source order ahead of work.
xa_air_l_ml_push_rev(Rev, Work) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Work;
        false -> xa_air_l_ml_push_rev(al_cdr(Rev), al_cons([v, al_car(Rev)], Work))
    end.

%% Pop n converted values from vals onto acc (restoring source order); returns (acc . remaining-vals).
% -spec xa_air_l_ml_pop(integer(), any(), any()) -> any().
xa_air_l_ml_pop(N, Vals, Acc) ->
    case (N =< 0) of
        true -> al_cons(Acc, Vals);
        false -> xa_air_l_ml_pop(al_wrap((N - 1)), al_cdr(Vals), al_cons(al_car(Vals), Acc))
    end.

%% Walk list spine x collecting its cars reversed and their count (stopping before embedded proper `__xa_vec_lit` tails); returns (rev-cars n tail).
% -spec xa_air_l_ml_spine(any(), any(), integer()) -> any().
xa_air_l_ml_spine(X, Rev, N) ->
    case ((is_list(X) andalso X =/= []) andalso
        (not ((N > 0) andalso
            al_truthy(xa_air_l_vec_lit_head_p(X)) andalso
            al_truthy(xa_air_proper_list_p(X))))) of
        true -> xa_air_l_ml_spine(al_cdr(X), al_cons(al_car(X), Rev), al_wrap((N + 1)));
        false -> [Rev, N, X]
    end.

%% Iterative post-order rebuild: `(v x)` converts an element, `(w n)` pops n values into a vector and
%% `(l n tail?)` pops n cars (after the converted improper tail when tail? is set) into a list.
xa_air_l_ml_loop(Work, Vals) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> al_car(Vals);
        false ->
            It = al_car(Work),
            Rest = al_cdr(Work),
            Tag = al_car(It),
            case (Tag =:= v) of
                true -> X = al_nth(1, It),
                case (al_truthy(xa_air_l_vec_lit_head_p(X)) andalso al_truthy(xa_air_proper_list_p(X))) of
                    true -> xa_air_l_ml_loop(
                        xa_air_l_ml_push_rev(lists:reverse(al_cdr(X)), al_cons([w, xa_list_len(al_cdr(X))], Rest)),
                        Vals
                    );
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> Sp = xa_air_l_ml_spine(X, nil, 0),
                        Tl = al_nth(2, Sp),
                        HasTl = (not (Tl =:= nil orelse Tl =:= [])),
                        Rev = case al_truthy(HasTl) of
                            true -> al_cons(Tl, al_car(Sp));
                            false -> al_car(Sp)
                        end,
                        xa_air_l_ml_loop(xa_air_l_ml_push_rev(Rev, al_cons([l, al_nth(1, Sp), HasTl], Rest)), Vals);
                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                            true -> xa_air_l_ml_loop(
                                xa_air_l_ml_push_rev(xa_air_l_ml_vec_rev(X, 0, nil), al_cons([w, al_len(X)], Rest)),
                                Vals
                            );
                            false -> xa_air_l_ml_loop(Rest, al_cons(X, Vals))
                        end
                    end
                end;
                false -> case (Tag =:= w) of
                    true -> Pr = xa_air_l_ml_pop(al_nth(1, It), Vals, nil),
                    xa_air_l_ml_loop(Rest, al_cons(xa_air_list_to_vec(al_car(Pr)), al_cdr(Pr)));
                    false -> HasTl_1 = al_nth(2, It),
                    Tl_1 = case al_truthy(HasTl_1) of
                        true -> al_car(Vals);
                        false -> nil
                    end,
                    Vals1 = case al_truthy(HasTl_1) of
                        true -> al_cdr(Vals);
                        false -> Vals
                    end,
                    Pr_1 = xa_air_l_ml_pop(al_nth(1, It), Vals1, Tl_1),
                    xa_air_l_ml_loop(Rest, al_cons(al_car(Pr_1), al_cdr(Pr_1)))
                end
            end
    end.

%% Materialize every nested `(__xa_vec_lit ...)` form of quoted or vector literal data into a real vector (improper
%% pairs preserved) so module data, `--emit-air` text and alien-air-eval agree with native code; marker-free data is
%% returned unchanged.
xa_air_l_materialize_vec_lits(X) ->
    case al_truthy(xa_air_l_has_vec_lit_loop([X])) of
        true -> xa_air_l_ml_loop([[v, X]], nil);
        false -> X
    end.

%% Emit a quoted cons-list constant keyed by source datum identity `src` (distinct source literals never alias under
%% `eq`, while copies sharing one source datum share its label). No `(kind pair)` fact is attached: speculative tag-5
%% header reads (`rt_b_at`, `vecp`) inside a branch the optimizer has not yet proven dead would then be bounds-checked
%% against the pair window `[-1..15]` and rejected by `xa-air-verify-mod`.
xa_air_l_emit_pair_data_src(Src, P0, St) ->
    P = xa_air_l_materialize_vec_lits(P0),
    Dr = xa_air_l_ident_data("pair_", "pair", Src, P, St),
    xa_air_l_emit1("v", "val", "h.const", [['imm-data', al_car(Dr)]], al_cdr(Dr)).

%% Emit a constant vector literal keyed by source datum identity `src` (distinct source literals never alias under
%% `eq`, while copies sharing one source datum share its label) with `(kind vec)` fact.
xa_air_l_emit_vec_data_src(Src, V0, St) ->
    V = xa_air_l_materialize_vec_lits(V0),
    Dr = xa_air_l_ident_data("vec_", "vec", Src, V, St),
    R = xa_air_l_emit1_facts(
        "v",
        "val",
        "h.const",
        [['imm-data', al_car(Dr)]],
        [["kind", "vec"]],
        al_cdr(Dr)
    ),
    al_cons(al_car(R), xa_vlin_sv_put_vs(al_car(R), 104, al_len(V), al_cdr(R))).

%% Emit a constant vector literal keyed by `v0`'s own object identity.
xa_air_l_emit_vec_data(V0, St) ->
    xa_air_l_emit_vec_data_src(V0, V0, St).

%% Emit an `h.const` producing an immediate symbol value.
xa_air_l_emit_sym(S, St) ->
    xa_air_l_emit1("v", "val", "h.const", [['imm-sym', S]], St).

%% Materialize a `b1` condition into a boxed Lisp boolean (`t` or `nil`) using a branch diamond and join block.
xa_air_l_b1_to_val(Cvar, St) ->
    Brt = xa_air_l_fresh_blk("bt_", St),
    Bt = al_car(Brt),
    Brf = xa_air_l_fresh_blk("bf_", al_cdr(Brt)),
    Bf = al_car(Brf),
    Brj = xa_air_l_fresh_blk("bj_", al_cdr(Brf)),
    Bj = al_car(Brj),
    Vr = xa_air_l_fresh_val("b_", al_cdr(Brj)),
    Rnm = al_car(Vr),
    St1 = al_cdr(Vr),
    Term = xa_air_mk_term("br", [[var, Cvar], ['blk-ref', Bt, nil], ['blk-ref', Bf, nil]], nil, nil),
    St2 = xa_air_l_close_blk(Term, St1),
    St3 = xa_air_l_open_blk(Bt, nil, nil, St2),
    Rt = xa_air_l_emit_t(St3),
    St4 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [['blk-ref', Bj, [[var, al_car(Rt)]]]], nil, nil),
        al_cdr(Rt)
    ),
    St5 = xa_air_l_open_blk(Bf, nil, nil, St4),
    Rf = xa_air_l_emit_nil(St5),
    _Th1 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [['blk-ref', Bj, [[var, al_car(Rf)]]]], nil, nil),
        al_cdr(Rf)
    ),
    _Th2 = xa_air_l_open_blk(Bj, [[Rnm, "val", nil]], nil, _Th1),
    al_cons(Rnm, _Th2).

%% Normalize a list of SSA values to a target arity by truncating or padding trailing slots with `nil`.
xa_air_l_pad_vals_loop(Vns, TargetN, St, Acc) ->
    case (TargetN =< 0) of
        true -> al_cons(lists:reverse(Acc), St);
        false -> case (is_list(Vns) andalso Vns =/= []) of
            true -> xa_air_l_pad_vals_loop(al_cdr(Vns), al_wrap((TargetN - 1)), St, al_cons(al_car(Vns), Acc));
            false -> Nr = xa_air_l_emit_nil(St),
            xa_air_l_pad_vals_loop(nil, al_wrap((TargetN - 1)), al_cdr(Nr), al_cons(al_car(Nr), Acc))
        end
    end.

%% Map a canonical lowercase type annotation name (e.g. `i64`, `str`, `fn`) to its AIR runtime guard kind.
xa_air_l_guard_kind_sym(S) ->
    Low = string:lowercase(S),
    case ((Low =:= "i64") orelse (Low =:= "fixnum") orelse (Low =:= "fix")) of
        true -> "fix";
        false -> case ((Low =:= "int") orelse (Low =:= "integer")) of
            true -> "int";
            false -> case ((Low =:= "num") orelse (Low =:= "number")) of
                true -> "number";
                false -> case ((Low =:= "str") orelse (Low =:= "string")) of
                    true -> "string";
                    false -> case ((Low =:= "sym") orelse (Low =:= "symbol")) of
                        true -> "symbol";
                        false -> case ((Low =:= "vec") orelse (Low =:= "vector")) of
                            true -> "vec";
                            false -> case (Low =:= "map") of
                                true -> "map";
                                false -> case (Low =:= "pair") of
                                    true -> "pair";
                                    false -> case (Low =:= "list") of
                                        true -> "list";
                                        false -> case ((Low =:= "f64") orelse (Low =:= "float")) of
                                            true -> "f64";
                                            false -> case (Low =:= "pid") of
                                                true -> "pid";
                                                false -> case (Low =:= "slice") of
                                                    true -> "slice";
                                                    false -> case (Low =:= "strbuf") of
                                                        true -> "strbuf";
                                                        false -> case ((Low =:= "ext-bytes") orelse (Low =:= "mut-bytes")) of
                                                            true -> Low;
                                                            false -> case ((Low =:= "closure") orelse (Low =:= "fn") orelse (Low =:= "function")) of
                                                                true -> "closure";
                                                                false -> case ((Low =:= "f64-vec") orelse
                                                                    (Low =:= "i64-vec") orelse
                                                                    (Low =:= "f32-vec") orelse
                                                                    (Low =:= "i32-vec") orelse
                                                                    (Low =:= "u8-vec") orelse
                                                                    (Low =:= "bigint") orelse
                                                                    (Low =:= "future") orelse
                                                                    (Low =:= "cell") orelse
                                                                    (Low =:= "hnode") orelse
                                                                    (Low =:= "raw-f64-struct") orelse
                                                                    (Low =:= "raw-i64-struct")) of
                                                                    true -> Low;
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
    end.

%% Extract an AIR guard kind from a parameter or return type annotation (stripping leading `!` and
%% handling compound heads).
xa_air_l_guard_kind(Typ) ->
    case is_atom(Typ) of
        true -> S = al_str(Typ),
        case ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)) of
            true -> xa_air_l_guard_kind_sym(al_sub(S, 1, al_len(S)));
            false -> xa_air_l_guard_kind_sym(S)
        end;
        false -> case is_list(Typ) of
            true -> xa_air_l_guard_kind_sym(Typ);
            false -> case ((is_list(Typ) andalso Typ =/= []) andalso
                al_truthy(xa_air_proper_list_p(Typ)) andalso
                is_atom(al_car(Typ))) of
                true -> Hs = string:lowercase(al_str(al_car(Typ))),
                case (Hs =:= "pair") of
                    true -> "pair";
                    false -> case (Hs =:= "list") of
                        true -> "list";
                        false -> case ((Hs =:= "vec") orelse (Hs =:= "vector") orelse (Hs =:= "!vec")) of
                            true -> "vec";
                            false -> case ((Hs =:= "map") orelse (Hs =:= "!map")) of
                                true -> "map";
                                false -> case (Hs =:= "future") of
                                    true -> "future";
                                    false -> nil
                                end
                            end
                        end
                    end
                end;
                false -> nil
            end
        end
    end.

%% Check whether a parameter name can serve directly as an AIR SSA identifier without alpha-renaming.
xa_air_l_valid_ssa_nm_p(Nm) ->
    (is_list(Nm) andalso
        (al_len(Nm) > 0) andalso
        (not (Nm =:= "t")) andalso
        (not (Nm =:= "nil")) andalso
        (not al_null(xa_air_val_ident_str(al_sym(Nm))))).

%% Synthesize a collision-free `p_<raw>_<idx>` SSA identifier for a parameter whose source name is not
%% valid in AIR.
xa_air_l_fresh_param_name(RawNm, Idx, Seen) ->
    Cand = xa_cat4("p_", RawNm, "_", al_str(Idx)),
    case (al_truthy(xa_air_l_valid_ssa_nm_p(Cand)) andalso al_null(xa_sb_has_p(Cand, Seen))) of
        true -> al_cons(Cand, al_wrap((Idx + 1)));
        false -> xa_air_l_fresh_param_name(RawNm, al_wrap((Idx + 1)), Seen)
    end.

%% Extract an Alien source variable name from a symbol (allowing the empty symbol `||`).
xa_air_l_var_sym_str(X) ->
    case is_atom(X) of
        true -> al_str(X);
        false -> nil
    end.

%% Parse a single untyped `x` or typed `(x Type)` parameter form into `(name . guard-kind)`.
xa_air_l_parse_param(P) ->
    case is_atom(P) of
        true -> Nm = xa_air_l_var_sym_str(P),
        case (Nm =:= nil orelse Nm =:= []) of
            true -> xa_air_err("air-lower: invalid parameter name");
            false -> xa_air_ok([Nm])
        end;
        false -> case ((is_list(P) andalso P =/= []) andalso
            al_truthy(xa_air_proper_list_p(P)) andalso
            (xa_list_len(P) >= 2)) of
            true -> Nm_1 = xa_air_l_var_sym_str(al_car(P)),
            case (Nm_1 =:= nil orelse Nm_1 =:= []) of
                true -> xa_air_err("air-lower: invalid typed parameter name");
                false -> xa_air_ok(al_cons(Nm_1, xa_air_l_guard_kind(al_nth(1, P))))
            end;
            false -> xa_air_err("air-lower: malformed parameter")
        end
    end.

%% Validate parameter forms in order, rejecting malformed entries and duplicate names.
xa_air_l_parse_params_collect(Ps, Seen, RawsRev) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> xa_air_ok(al_cons(lists:reverse(RawsRev), Seen));
        false ->
            Pr = xa_air_l_parse_param(al_car(Ps)),
            case al_truthy(xa_air_err_p(Pr)) of
                true -> Pr;
                false ->
                    Nm = al_car(al_cdr(Pr)),
                    Gk = al_cdr(al_cdr(Pr)),
                    case al_truthy(xa_sb_has_p(Nm, Seen)) of
                        true -> xa_air_err(("air-lower: duplicate parameter " ++ Nm));
                        false ->
                            xa_air_l_parse_params_collect(
                                al_cdr(Ps),
                                xa_sb_put(Nm, true, Seen),
                                al_cons(al_cons(Nm, Gk), RawsRev)
                            )
                    end
            end
    end.

%% Assign valid AIR SSA identifiers to parsed parameters while preserving their guard kinds and raw source names.
xa_air_l_finalize_params_loop(Raws, Seen, Idx, Pacc, Gacc, Rnacc) ->
    case (Raws =:= nil orelse Raws =:= []) of
        true -> [lists:reverse(Pacc), lists:reverse(Gacc), lists:reverse(Rnacc)];
        false ->
            It = al_car(Raws),
            RawNm = al_car(It),
            Gk = al_cdr(It),
            case al_truthy(xa_air_l_valid_ssa_nm_p(RawNm)) of
                true ->
                    xa_air_l_finalize_params_loop(
                        al_cdr(Raws),
                        Seen,
                        Idx,
                        al_cons([RawNm, "val", nil], Pacc),
                        al_cons(Gk, Gacc),
                        al_cons(RawNm, Rnacc)
                    );
                false ->
                    Fr = xa_air_l_fresh_param_name(RawNm, Idx, Seen),
                    SsaNm = al_car(Fr),
                    xa_air_l_finalize_params_loop(
                        al_cdr(Raws),
                        xa_sb_put(SsaNm, true, Seen),
                        al_cdr(Fr),
                        al_cons([SsaNm, "val", nil], Pacc),
                        al_cons(Gk, Gacc),
                        al_cons(RawNm, Rnacc)
                    )
            end
    end.

%% Parse a parameter list into `(ssa-params guard-kinds raw-names)` ready for entry block construction.
xa_air_l_parse_params_full(Ps) ->
    Cr = xa_air_l_parse_params_collect(Ps, #{}, nil),
    case al_truthy(xa_air_err_p(Cr)) of
        true -> Cr;
        false ->
            Raws = al_car(al_cdr(Cr)),
            Seen = al_cdr(al_cdr(Cr)),
            xa_air_ok(xa_air_l_finalize_params_loop(Raws, Seen, 0, nil, nil, nil))
    end.

%% Parse a parameter list and return only the `(ssa-params . guard-kinds)` projection.
xa_air_l_parse_params_loop(Ps, Seen, Acc, Gacc) ->
    Fr = xa_air_l_parse_params_full(Ps),
    case al_truthy(xa_air_err_p(Fr)) of
        true -> Fr;
        false -> xa_air_ok(al_cons(al_nth(0, al_cdr(Fr)), al_nth(1, al_cdr(Fr))))
    end.

%% Parse a single `!cap` symbol into its capability bitmask, rejecting removed `!pure` and unknown caps.
xa_air_l_parse_one_cap(Sym) ->
    case (not al_truthy(xa_air_l_bang_sym_p(Sym))) of
        true -> xa_air_err(("air-lower: invalid capability annotation " ++ al_str(Sym)));
        false ->
            Raw = al_str(Sym),
            Low = string:lowercase(al_sub(Raw, 1, al_len(Raw))),
            Bit = xa_air_cap_bit(Low),
            case (Low =:= "pure") of
                true -> xa_air_err("air-lower: !pure is removed; functions are pure by default");
                false -> case (Bit =:= 0) of
                    true -> xa_air_err(("air-lower: unknown capability " ++ Raw));
                    false -> xa_air_ok(Bit)
                end
            end
    end.

%% Combine a list of `!cap` capability symbols into a bitwise-OR capability mask.
xa_air_l_parse_cap_list(Xs, Mask) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_air_ok(Mask);
        false ->
            Cr = xa_air_l_parse_one_cap(al_car(Xs)),
            case al_truthy(xa_air_err_p(Cr)) of
                true -> Cr;
                false -> xa_air_l_parse_cap_list(al_cdr(Xs), (Mask bor al_cdr(Cr)))
            end
    end.

%% Parse either a single `!cap` annotation or a non-empty list of capability annotations into a bitmask.
xa_air_l_parse_caps(C0) ->
    case is_atom(C0) of
        true -> xa_air_l_parse_one_cap(C0);
        false -> case ((is_list(C0) andalso C0 =/= []) andalso al_truthy(xa_air_proper_list_p(C0))) of
            true -> case (C0 =:= nil orelse C0 =:= []) of
                true -> xa_air_err("air-lower: empty capability list");
                false -> xa_air_l_parse_cap_list(C0, 0)
            end;
            false -> xa_air_err("air-lower: malformed capability spec")
        end
    end.

%% Drop leading `requires`, `ensures`, and `decreases` contract clauses before lowering a function body.
xa_air_l_strip_contracts(Body) ->
    case ((is_list(Body) andalso Body =/= []) andalso al_pairp(al_cdr(Body))) of
        true ->
            Hn = xa_air_l_head_name(al_car(Body)),
            case ((Hn =:= "requires") orelse (Hn =:= "ensures") orelse (Hn =:= "decreases")) of
                true -> xa_air_l_strip_contracts(al_cdr(Body));
                false -> Body
            end;
        false -> Body
    end.

%% Determine the declared return-value count from a return type (`(values ...)` arity or 1).
xa_air_l_ret_count_from_type(Rawret) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        al_truthy(xa_air_proper_list_p(Rawret)) andalso
        al_truthy(xa_air_l_sym_eq(al_car(Rawret), "values"))) of
        true -> xa_list_len(al_cdr(Rawret));
        false -> 1
    end.

%% Map a list of `(values ...)` return types to guard kinds, returning nil when none require runtime checks.
xa_air_l_ret_guards_list(Ts, HasAny, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true ->
            case al_truthy(HasAny) of
                true -> lists:reverse(Acc);
                false -> nil
            end;
        false ->
            Gk = xa_air_l_guard_kind(al_car(Ts)),
            xa_air_l_ret_guards_list(
                al_cdr(Ts),
                case HasAny of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not (Gk =:= nil orelse Gk =:= []))
                end,
                al_cons(Gk, Acc)
            )
    end.

%% Extract per-slot return guard kinds from a scalar or `(values ...)` return type annotation.
xa_air_l_ret_guards_from_type(Rawret) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        al_truthy(xa_air_proper_list_p(Rawret)) andalso
        al_truthy(xa_air_l_sym_eq(al_car(Rawret), "values"))) of
        true -> xa_air_l_ret_guards_list(al_cdr(Rawret), nil, nil);
        false ->
            Gk = xa_air_l_guard_kind(Rawret),
            case (Gk =:= nil orelse Gk =:= []) of
                true -> nil;
                false -> [Gk]
            end
    end.

%% Parse a `let`/`let*` binding (`(x e)`, `((x T) e)`, or `(x !T e)`) into `(name rhs-expr)`.
xa_air_l_let_bind_name(B) ->
    case (not (is_list(B) andalso B =/= [])) of
        true -> nil;
        false ->
            B1 = al_cdr(B),
            case (not (is_list(B1) andalso B1 =/= [])) of
                true -> nil;
                false ->
                    B2 = al_cdr(B1),
                    Hd = al_car(B),
                    case (B2 =:= nil orelse B2 =:= []) of
                        true -> case is_atom(Hd) of
                            true -> [al_str(Hd), al_car(B1)];
                            false -> case ((is_list(Hd) andalso Hd =/= []) andalso
                                is_atom(al_car(Hd)) andalso
                                al_truthy(xa_air_proper_list_p(al_cdr(Hd)))) of
                                true -> [al_str(al_car(Hd)), al_car(B1)];
                                false -> nil
                            end
                        end;
                        false -> case ((is_list(B2) andalso B2 =/= []) andalso
                            al_null(al_cdr(B2)) andalso
                            is_atom(Hd) andalso
                            al_truthy(xa_air_l_bang_sym_p(al_car(B1)))) of
                            true -> [al_str(Hd), al_car(B2)];
                            false -> nil
                        end
                    end
            end
    end.

%% Recognize special forms that are lowered structurally rather than called as ordinary functions or `->>` steps.
xa_air_l_special_form_p(Hn) ->
    ((Hn =:= "quote") orelse
        (Hn =:= "__xa_vec_lit") orelse
        (Hn =:= "__xa_uniq") orelse
        (Hn =:= "__xa_while") orelse
        (Hn =:= "__xa_setq") orelse
        (Hn =:= "__xa_raw_f64_struct") orelse
        (Hn =:= "__xa_raw_f64_ref") orelse
        (Hn =:= "__xa_raw_i64_struct") orelse
        (Hn =:= "__xa_raw_i64_ref") orelse
        (Hn =:= "__xa_plain_vec_p") orelse
        (Hn =:= "__xa_raw_f64_struct_p") orelse
        (Hn =:= "__xa_raw_i64_struct_p") orelse
        (Hn =:= "__xa_lam_ret") orelse
        (Hn =:= "lambda") orelse
        (Hn =:= "->>") orelse
        (Hn =:= "progn") orelse
        (Hn =:= "let") orelse
        (Hn =:= "let*") orelse
        (Hn =:= "if") orelse
        (Hn =:= "cond") orelse
        (Hn =:= "case") orelse
        (Hn =:= "and") orelse
        (Hn =:= "or") orelse
        (Hn =:= "values") orelse
        (Hn =:= "mv-let") orelse
        (Hn =:= "bind") orelse
        (Hn =:= "with-arena") orelse
        (Hn =:= "catch-return") orelse
        (Hn =:= "return-val") orelse
        (Hn =:= "def") orelse
        (Hn =:= "def-") orelse
        (Hn =:= "defun") orelse
        (Hn =:= "defun-local") orelse
        (Hn =:= "export")).

%% Push every expression in a list onto the return-count analysis worklist with the same mode and environment.
xa_air_l_push_all_mode(Exprs, Mode, Env, InCatch, Stk) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> Stk;
        false ->
            xa_air_l_push_all_mode(
                al_cdr(Exprs),
                Mode,
                Env,
                InCatch,
                al_cons([Mode, al_car(Exprs), Env, InCatch], Stk)
            )
    end.

%% Push a sequential body onto the return-count worklist, analyzing only the tail form in `mode` (and
%% non-tail forms when inside `catch-return`).
xa_air_l_push_seq_mode(Exprs, Mode, Env, InCatch, Stk) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> Stk;
        false -> case al_null(al_cdr(Exprs)) of
            true -> al_cons([Mode, al_car(Exprs), Env, InCatch], Stk);
            false -> case al_truthy(InCatch) of
                true -> xa_air_l_push_seq_mode(
                    al_cdr(Exprs),
                    Mode,
                    Env,
                    InCatch,
                    al_cons(['scan-ret', al_car(Exprs), Env, true], Stk)
                );
                false -> xa_air_l_push_seq_mode(al_cdr(Exprs), Mode, Env, InCatch, Stk)
            end
        end
    end.

%% Add all names bound by a `let` binding list into a lexical shadowing set.
xa_air_l_bind_let_names(Bs, Env) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Env;
        false ->
            Bn = xa_air_l_let_bind_name(al_car(Bs)),
            case (Bn =:= nil orelse Bn =:= []) of
                true -> xa_air_l_bind_let_names(al_cdr(Bs), Env);
                false -> xa_air_l_bind_let_names(al_cdr(Bs), xa_sb_put(al_car(Bn), true, Env))
            end
    end.

%% Add a list of symbol names (e.g. `mv-let`/`bind` targets) into a lexical shadowing set.
xa_air_l_bind_sym_names(Vs, Env) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Env;
        false ->
            Nm = xa_air_l_var_sym_str(al_car(Vs)),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xa_air_l_bind_sym_names(al_cdr(Vs), Env);
                false -> xa_air_l_bind_sym_names(al_cdr(Vs), xa_sb_put(Nm, true, Env))
            end
    end.

%% Walk `let`/`let*` bindings for return-count inference, scanning RHS forms inside `catch-return` and
%% updating sequential shadowing.
xa_air_l_push_let_binds(Bs, SeqP, ModeRhs, Env, InCatch, Stk) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(Env, Stk);
        false ->
            Bn = xa_air_l_let_bind_name(al_car(Bs)),
            S1 = case (al_truthy(InCatch) andalso (not (Bn =:= nil orelse Bn =:= []))) of
                true -> al_cons(['scan-ret', al_nth(1, Bn), Env, true], Stk);
                false -> Stk
            end,
            Nenv = case (al_truthy(SeqP) andalso (not (Bn =:= nil orelse Bn =:= []))) of
                true -> xa_sb_put(al_car(Bn), true, Env);
                false -> Env
            end,
            xa_air_l_push_let_binds(al_cdr(Bs), SeqP, ModeRhs, Nenv, InCatch, S1)
    end.

%% Push `cond` test and body expressions onto the return-count inference worklist.
xa_air_l_push_cond_clauses(Cls, Mode, Env, InCatch, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_air_proper_list_p(Cl)))) of
                true -> xa_air_l_push_cond_clauses(al_cdr(Cls), Mode, Env, InCatch, Stk);
                false ->
                    Tst = al_car(Cl),
                    Cbdy = al_cdr(Cl),
                    case (Cbdy =:= nil orelse Cbdy =:= []) of
                        true -> xa_air_l_push_cond_clauses(al_cdr(Cls), Mode, Env, InCatch, al_cons([Mode, Tst, Env, InCatch], Stk));
                        false ->
                            _Th1 = case al_truthy(InCatch) of
                                true -> al_cons(['scan-ret', Tst, Env, true], Stk);
                                false -> Stk
                            end,
                            _Th2 = xa_air_l_push_seq_mode(Cbdy, Mode, Env, InCatch, _Th1),
                            xa_air_l_push_cond_clauses(al_cdr(Cls), Mode, Env, InCatch, _Th2)
                    end
            end
    end.

%% Push `case` clause bodies onto the return-count worklist and track whether any clause has an empty body.
xa_air_l_push_case_clauses(Cls, Mode, Env, InCatch, Stk, HasEmpty) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(HasEmpty, Stk);
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_air_proper_list_p(Cl)))) of
                true -> xa_air_l_push_case_clauses(al_cdr(Cls), Mode, Env, InCatch, Stk, HasEmpty);
                false ->
                    Cbdy = al_cdr(Cl),
                    case (Cbdy =:= nil orelse Cbdy =:= []) of
                        true -> xa_air_l_push_case_clauses(al_cdr(Cls), Mode, Env, InCatch, Stk, true);
                        false ->
                            xa_air_l_push_case_clauses(
                                al_cdr(Cls),
                                Mode,
                                Env,
                                InCatch,
                                xa_air_l_push_seq_mode(Cbdy, Mode, Env, InCatch, Stk),
                                HasEmpty
                            )
                    end
            end
    end.

%% Inside `catch-return`, queue non-final `->>` step arguments for `return-val` scanning.
xa_air_l_push_thread_nonlast(Steps, Env, Stk) ->
    case ((Steps =:= nil orelse Steps =:= []) orelse al_null(al_cdr(Steps))) of
        true -> Stk;
        false ->
            S = al_car(Steps),
            S1 = case ((is_list(S) andalso S =/= []) andalso al_truthy(xa_air_proper_list_p(S))) of
                true -> xa_air_l_push_all_mode(al_cdr(S), 'scan-ret', Env, true, Stk);
                false -> Stk
            end,
            xa_air_l_push_thread_nonlast(al_cdr(Steps), Env, S1)
    end.

%% A negative inferred count describes a function whose actual result arity
%% follows its tail callee. Its AIR signature reserves up to eight value lanes.
xa_air_l_retcnt_capacity(Rc) ->
    case (Rc < 0) of
        true -> 8;
        false -> Rc
    end.

%% Query either the scalar arities used during the module fixpoint or a read-only signature table view.
%% The latter avoids projecting the whole module before inferring each lambda or return-val expression.
% local
xa_air_l_retcnt_get(Name, Arities) ->
    case (is_list(Arities) andalso Arities =/= []) of
        true -> al_nth(1, xa_sb_get_val(Name, al_car(Arities)));
        false -> xa_sb_get_val(Name, Arities)
    end.

%% Test membership independently of the result count, preserving catch-return's unknown-callee rules.
% local
xa_air_l_retcnt_has_p(Name, Arities) ->
    xa_sb_has_p(
        Name,
        case (is_list(Arities) andalso Arities =/= []) of
            true -> al_car(Arities);
            false -> Arities
        end
    ).

%% Look up the inferred return-value count of a call target, returning -1 for dynamic/higher-order callees.
xa_air_l_infer_call_retcnt(Hn, Env, FnRetMap) ->
    AliasP = case (not (Hn =:= nil orelse Hn =:= [])) of true -> xa_bi_alias_p(Hn); false -> nil end,
    Name = case al_truthy(AliasP) of
        true -> xa_bi_name(Hn);
        false -> Hn
    end,
    LexicalP = case (not al_truthy(AliasP)) of
        true ->
            case (not (Name =:= nil orelse Name =:= [])) of true -> xa_sb_has_p(Name, Env); false -> nil end;
        false -> nil
    end,
    Rc = case (al_truthy(AliasP) orelse al_truthy(LexicalP) orelse (Name =:= nil orelse Name =:= [])) of
        true -> nil;
        false -> xa_air_l_retcnt_get(Name, FnRetMap)
    end,
    case (not (Rc =:= nil orelse Rc =:= [])) of
        true -> Rc;
        false -> case ((not al_truthy(LexicalP)) andalso (Name =:= "ffi-f64-dot-norm-ptr")) of
            true -> 2;
            false -> case ((Name =:= nil orelse Name =:= []) orelse
                al_truthy(LexicalP) orelse
                (Name =:= "funcall") orelse
                (Name =:= "apply")) of
                true -> -1;
                false -> 1
            end
        end
    end.

%% Infer the return-value count of a call with arguments, resolving unshadowed known-fn/builtin `funcall`/`apply` targets.
xa_air_l_infer_call_retcnt_args(Hn, Args, Env, FnRetMap) ->
    AliasP = case (not (Hn =:= nil orelse Hn =:= [])) of true -> xa_bi_alias_p(Hn); false -> nil end,
    Name = case al_truthy(AliasP) of
        true -> xa_bi_name(Hn);
        false -> Hn
    end,
    LexicalP = case (not al_truthy(AliasP)) of
        true ->
            case (not (Name =:= nil orelse Name =:= [])) of true -> xa_sb_has_p(Name, Env); false -> nil end;
        false -> nil
    end,
    Rc = case (al_truthy(AliasP) orelse al_truthy(LexicalP) orelse (Name =:= nil orelse Name =:= [])) of
        true -> nil;
        false -> xa_air_l_retcnt_get(Name, FnRetMap)
    end,
    case (not (Rc =:= nil orelse Rc =:= [])) of
        true -> Rc;
        false -> case ((not al_truthy(LexicalP)) andalso (Name =:= "ffi-f64-dot-norm-ptr")) of
            true -> 2;
            false -> case ((not al_truthy(LexicalP)) andalso ((Name =:= "funcall") orelse (Name =:= "apply"))) of
                true -> case ((is_list(Args) andalso Args =/= []) andalso
                    is_atom(al_car(Args)) andalso
                    (not al_null(al_car(Args))) andalso
                    (not (al_car(Args) =:= true))) of
                    true ->
                        Tnm = al_str(al_car(Args)),
                        TAlias = xa_bi_alias_p(Tnm),
                        TBase = case al_truthy(TAlias) of
                            true -> xa_bi_name(Tnm);
                            false -> Tnm
                        end,
                        case ((TBase =:= "funcall") orelse (TBase =:= "apply")) of
                            true -> -1;
                            false -> case ((not al_truthy(TAlias)) andalso al_truthy(xa_sb_has_p(TBase, Env))) of
                                true -> -1;
                                false -> case ((not al_truthy(TAlias)) andalso al_truthy(xa_air_l_retcnt_has_p(TBase, FnRetMap))) of
                                    true -> xa_air_l_retcnt_get(TBase, FnRetMap);
                                    false -> case (TBase =:= "ffi-f64-dot-norm-ptr") of
                                        true -> 2;
                                        false -> case al_truthy(xa_air_l_builtin_sym_p(TBase)) of
                                            true -> 1;
                                            false -> -1
                                        end
                                    end
                                end
                            end
                        end;
                    false -> -1
                end;
                false -> case ((Name =:= nil orelse Name =:= []) orelse al_truthy(LexicalP)) of
                    true -> -1;
                    false -> 1
                end
            end
        end
    end.

%% Threaded pipeline arity handling for the return count worklist, resolving the final step call in tail position.
% local
xa_air_l_infer_retcnt_thread(Mode, Args, Env, InCatch, Rem, FnRetMap, HasMv, MaxCnt) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, MaxCnt);
        false ->
            Init = al_car(Args),
            Steps = al_cdr(Args),
            case (Steps =:= nil orelse Steps =:= []) of
                true -> xa_air_l_infer_retcnt_loop(al_cons([Mode, Init, Env, InCatch], Rem), FnRetMap, HasMv, MaxCnt);
                false ->
                    S1 = case al_truthy(InCatch) of
                        true -> al_cons(['scan-ret', Init, Env, true], Rem);
                        false -> Rem
                    end,
                    S2 = case al_truthy(InCatch) of
                        true -> xa_air_l_push_thread_nonlast(Steps, Env, S1);
                        false -> S1
                    end,
                    Ls = al_car(lists:reverse(Steps)),
                    S3 = case (al_truthy(InCatch) andalso
                        (is_list(Ls) andalso Ls =/= []) andalso
                        al_truthy(xa_air_proper_list_p(Ls))) of
                        true -> xa_air_l_push_all_mode(al_cdr(Ls), 'scan-ret', Env, true, S2);
                        false -> S2
                    end,
                    Lhn = case is_atom(Ls) of
                        true -> al_str(Ls);
                        false -> case ((is_list(Ls) andalso Ls =/= []) andalso
                            al_truthy(xa_air_proper_list_p(Ls)) andalso
                            is_atom(al_car(Ls))) of
                            true -> al_str(al_car(Ls));
                            false -> nil
                        end
                    end,
                    case (not (Mode =:= tail)) of
                        true -> xa_air_l_infer_retcnt_loop(S3, FnRetMap, HasMv, MaxCnt);
                        false ->
                            Rc = xa_air_l_infer_call_retcnt(Lhn, Env, FnRetMap),
                            case (Rc < 0) of
                                true -> -1;
                                false -> case (Rc =:= 1) of
                                    true -> xa_air_l_infer_retcnt_loop(
                                        S3,
                                        FnRetMap,
                                        HasMv,
                                        case (MaxCnt < 1) of
                                            true -> 1;
                                            false -> MaxCnt
                                        end
                                    );
                                    false -> xa_air_l_infer_retcnt_loop(
                                        S3,
                                        FnRetMap,
                                        true,
                                        case (Rc > MaxCnt) of
                                            true -> Rc;
                                            false -> MaxCnt
                                        end
                                    )
                                end
                            end
                    end
            end
    end.

%% Default call arity handling for the return count worklist, applying catch and tail rules to the resolved call.
% local
xa_air_l_infer_retcnt_call(Mode, Args, Env, InCatch, Hn, Rem, FnRetMap, HasMv, MaxCnt) ->
    S1 = case al_truthy(InCatch) of
        true -> xa_air_l_push_all_mode(Args, 'scan-ret', Env, true, Rem);
        false -> Rem
    end,
    Rc = xa_air_l_infer_call_retcnt_args(Hn, Args, Env, FnRetMap),
    Bn = case al_truthy(xa_bi_alias_p(Hn)) of
        true -> xa_bi_name(Hn);
        false -> Hn
    end,
    case (al_truthy(InCatch) andalso
        ((Rc < 0) orelse
            al_truthy(xa_air_l_retcnt_has_p(Hn, FnRetMap)) orelse
            (Bn =:= "funcall") orelse
            (Bn =:= "apply"))) of
        true -> -1;
        false -> case (not (Mode =:= tail)) of
            true -> xa_air_l_infer_retcnt_loop(S1, FnRetMap, HasMv, MaxCnt);
            false -> case (Rc < 0) of
                true -> -1;
                false -> case (Rc =:= 1) of
                    true -> xa_air_l_infer_retcnt_loop(
                        S1,
                        FnRetMap,
                        HasMv,
                        case (MaxCnt < 1) of
                            true -> 1;
                            false -> MaxCnt
                        end
                    );
                    false -> xa_air_l_infer_retcnt_loop(
                        S1,
                        FnRetMap,
                        true,
                        case (Rc > MaxCnt) of
                            true -> Rc;
                            false -> MaxCnt
                        end
                    )
                end
            end
        end
    end.

%% Worklist-driven analyzer inferring a function body's return arity (1, N, or -1 for callee-forwarded
%% dynamic arity).
xa_air_l_infer_retcnt_loop(Stk, FnRetMap, HasMv, MaxCnt) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true ->
            case al_truthy(HasMv) of
                true -> MaxCnt;
                false -> 1
            end;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Mode = al_nth(0, It),
            E = al_nth(1, It),
            Env = al_nth(2, It),
            InCatch = al_nth(3, It),
            case (not (is_list(E) andalso E =/= [])) of
                true -> Nc = case ((Mode =:= tail) andalso (MaxCnt < 1)) of
                    true -> 1;
                    false -> MaxCnt
                end,
                xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, Nc);
                false -> case (not al_truthy(xa_air_proper_list_p(E))) of
                    true -> xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, MaxCnt);
                    false -> case (not is_atom(al_car(E))) of
                        true -> case ((Mode =:= tail) orelse al_truthy(InCatch)) of
                            true -> -1;
                            false -> xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, MaxCnt)
                        end;
                        false -> Hn = al_str(al_car(E)),
                        Args = al_cdr(E),
                        case ((Hn =:= "quote") orelse (Hn =:= "lambda") orelse (Hn =:= "__xa_vec_lit")) of
                            true -> Nc_1 = case ((Mode =:= tail) andalso (MaxCnt < 1)) of
                                true -> 1;
                                false -> MaxCnt
                            end,
                            xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, Nc_1);
                            false -> case ((Hn =:= "__xa_while") orelse
                                (Hn =:= "__xa_raw_f64_struct") orelse
                                (Hn =:= "__xa_raw_f64_ref") orelse
                                (Hn =:= "__xa_raw_i64_struct") orelse
                                (Hn =:= "__xa_raw_i64_ref") orelse
                                (Hn =:= "__xa_plain_vec_p") orelse
                                (Hn =:= "__xa_raw_f64_struct_p") orelse
                                (Hn =:= "__xa_raw_i64_struct_p") orelse
                                (Hn =:= "__xa_lam_ret")) of
                                true -> S1 = case al_truthy(InCatch) of
                                    true -> xa_air_l_push_all_mode(Args, 'scan-ret', Env, true, Rem);
                                    false -> Rem
                                end,
                                Nc_2 = case ((Mode =:= tail) andalso (MaxCnt < 1)) of
                                    true -> 1;
                                    false -> MaxCnt
                                end,
                                xa_air_l_infer_retcnt_loop(S1, FnRetMap, HasMv, Nc_2);
                                false -> case (Hn =:= "__xa_setq") of
                                    true -> S1_1 = case (al_truthy(InCatch) andalso al_pairp(al_cdr(Args))) of
                                        true -> al_cons(['scan-ret', al_nth(1, Args), Env, true], Rem);
                                        false -> Rem
                                    end,
                                    Nc_3 = case ((Mode =:= tail) andalso (MaxCnt < 1)) of
                                        true -> 1;
                                        false -> MaxCnt
                                    end,
                                    xa_air_l_infer_retcnt_loop(S1_1, FnRetMap, HasMv, Nc_3);
                                    false -> case (Hn =:= "__xa_uniq") of
                                        true -> case al_pairp(al_cdr(Args)) of
                                            true ->
                                                xa_air_l_infer_retcnt_loop(
                                                    al_cons([Mode, al_nth(1, Args), Env, InCatch], Rem),
                                                    FnRetMap,
                                                    HasMv,
                                                    MaxCnt
                                                );
                                            false -> xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, MaxCnt)
                                        end;
                                        false -> case (Hn =:= "values") of
                                            true -> S1_2 = case al_truthy(InCatch) of
                                                true -> xa_air_l_push_all_mode(Args, 'scan-ret', Env, true, Rem);
                                                false -> Rem
                                            end,
                                            case (Mode =:= tail) of
                                                true ->
                                                    Nv = xa_list_len(Args),
                                                    xa_air_l_infer_retcnt_loop(
                                                        S1_2,
                                                        FnRetMap,
                                                        true,
                                                        case (Nv > MaxCnt) of
                                                            true -> Nv;
                                                            false -> MaxCnt
                                                        end
                                                    );
                                                false -> xa_air_l_infer_retcnt_loop(S1_2, FnRetMap, HasMv, MaxCnt)
                                            end;
                                            false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena")) of
                                                true -> case (Args =:= nil orelse Args =:= []) of
                                                    true ->
                                                        Nc_4 = case ((Mode =:= tail) andalso (MaxCnt < 1)) of
                                                            true -> 1;
                                                            false -> MaxCnt
                                                        end,
                                                        xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, Nc_4);
                                                    false ->
                                                        xa_air_l_infer_retcnt_loop(
                                                            xa_air_l_push_seq_mode(Args, Mode, Env, InCatch, Rem),
                                                            FnRetMap,
                                                            HasMv,
                                                            MaxCnt
                                                        )
                                                end;
                                                false -> case (Hn =:= "catch-return") of
                                                    true -> case (Mode =:= 'scan-ret') of
                                                        true -> xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, MaxCnt);
                                                        false -> case (Args =:= nil orelse Args =:= []) of
                                                            true -> xa_air_l_infer_retcnt_loop(
                                                                Rem,
                                                                FnRetMap,
                                                                HasMv,
                                                                case (MaxCnt < 1) of
                                                                    true -> 1;
                                                                    false -> MaxCnt
                                                                end
                                                            );
                                                            false -> xa_air_l_infer_retcnt_loop(
                                                                xa_air_l_push_seq_mode(Args, tail, Env, true, Rem),
                                                                FnRetMap,
                                                                HasMv,
                                                                MaxCnt
                                                            )
                                                        end
                                                    end;
                                                    false -> case (Hn =:= "return-val") of
                                                        true -> case al_truthy(InCatch) of
                                                            true ->
                                                                case (is_list(Args) andalso Args =/= []) of
                                                                    true -> xa_air_l_infer_retcnt_loop(al_cons([tail, al_car(Args), Env, true], Rem), FnRetMap, HasMv, MaxCnt);
                                                                    false ->
                                                                        xa_air_l_infer_retcnt_loop(
                                                                            Rem,
                                                                            FnRetMap,
                                                                            HasMv,
                                                                            case (MaxCnt < 1) of
                                                                                true -> 1;
                                                                                false -> MaxCnt
                                                                            end
                                                                        )
                                                                end;
                                                            false -> xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, MaxCnt)
                                                        end;
                                                        false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                                            true -> case ((Args =:= nil orelse Args =:= []) orelse (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                                                true -> xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, MaxCnt);
                                                                false ->
                                                                    SeqP = (Hn =:= "let*"),
                                                                    Pr = xa_air_l_push_let_binds(al_car(Args), SeqP, 'scan-ret', Env, InCatch, Rem),
                                                                    Nenv = case al_truthy(SeqP) of
                                                                        true -> al_car(Pr);
                                                                        false -> xa_air_l_bind_let_names(al_car(Args), Env)
                                                                    end,
                                                                    S1_3 = al_cdr(Pr),
                                                                    Bdy = al_cdr(Args),
                                                                    case (Bdy =:= nil orelse Bdy =:= []) of
                                                                        true ->
                                                                            Nc_5 = case ((Mode =:= tail) andalso (MaxCnt < 1)) of
                                                                                true -> 1;
                                                                                false -> MaxCnt
                                                                            end,
                                                                            xa_air_l_infer_retcnt_loop(S1_3, FnRetMap, HasMv, Nc_5);
                                                                        false ->
                                                                            xa_air_l_infer_retcnt_loop(
                                                                                xa_air_l_push_seq_mode(Bdy, Mode, Nenv, InCatch, S1_3),
                                                                                FnRetMap,
                                                                                HasMv,
                                                                                MaxCnt
                                                                            )
                                                                    end
                                                            end;
                                                            false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                                                true -> case ((Args =:= nil orelse Args =:= []) orelse
                                                                    al_null(al_cdr(Args)) orelse
                                                                    (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                                                    true -> xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, MaxCnt);
                                                                    false ->
                                                                        Vars = al_car(Args),
                                                                        Prod = al_nth(1, Args),
                                                                        Bdy_1 = al_cdr(al_cdr(Args)),
                                                                        Nenv_1 = xa_air_l_bind_sym_names(Vars, Env),
                                                                        S1_4 = case al_truthy(InCatch) of
                                                                            true -> al_cons(['scan-ret', Prod, Env, true], Rem);
                                                                            false -> Rem
                                                                        end,
                                                                        case (Bdy_1 =:= nil orelse Bdy_1 =:= []) of
                                                                            true ->
                                                                                Nc_6 = case ((Mode =:= tail) andalso (MaxCnt < 1)) of
                                                                                    true -> 1;
                                                                                    false -> MaxCnt
                                                                                end,
                                                                                xa_air_l_infer_retcnt_loop(S1_4, FnRetMap, HasMv, Nc_6);
                                                                            false ->
                                                                                xa_air_l_infer_retcnt_loop(
                                                                                    xa_air_l_push_seq_mode(Bdy_1, Mode, Nenv_1, InCatch, S1_4),
                                                                                    FnRetMap,
                                                                                    HasMv,
                                                                                    MaxCnt
                                                                                )
                                                                        end
                                                                end;
                                                                false -> case (Hn =:= "if") of
                                                                    true -> case al_null(al_cdr(Args)) of
                                                                        true -> xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, MaxCnt);
                                                                        false ->
                                                                            S1_5 = case al_truthy(InCatch) of
                                                                                true -> al_cons(['scan-ret', al_nth(0, Args), Env, true], Rem);
                                                                                false -> Rem
                                                                            end,
                                                                            S2 = al_cons([Mode, al_nth(1, Args), Env, InCatch], S1_5),
                                                                            HasEls = al_pairp(al_cdr(al_cdr(Args))),
                                                                            S3 = case al_truthy(HasEls) of
                                                                                true -> al_cons([Mode, al_nth(2, Args), Env, InCatch], S2);
                                                                                false -> S2
                                                                            end,
                                                                            Nc_7 = case ((not al_truthy(HasEls)) andalso (Mode =:= tail) andalso (MaxCnt < 1)) of
                                                                                true -> 1;
                                                                                false -> MaxCnt
                                                                            end,
                                                                            xa_air_l_infer_retcnt_loop(S3, FnRetMap, HasMv, Nc_7)
                                                                    end;
                                                                    false -> case (Hn =:= "cond") of
                                                                        true -> case (Args =:= nil orelse Args =:= []) of
                                                                            true ->
                                                                                Nc_8 = case ((Mode =:= tail) andalso (MaxCnt < 1)) of
                                                                                    true -> 1;
                                                                                    false -> MaxCnt
                                                                                end,
                                                                                xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, Nc_8);
                                                                            false ->
                                                                                xa_air_l_infer_retcnt_loop(
                                                                                    xa_air_l_push_cond_clauses(Args, Mode, Env, InCatch, Rem),
                                                                                    FnRetMap,
                                                                                    HasMv,
                                                                                    MaxCnt
                                                                                )
                                                                        end;
                                                                        false -> case (Hn =:= "case") of
                                                                            true -> case (Args =:= nil orelse Args =:= []) of
                                                                                true -> xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, MaxCnt);
                                                                                false ->
                                                                                    S1_6 = case al_truthy(InCatch) of
                                                                                        true -> al_cons(['scan-ret', al_car(Args), Env, true], Rem);
                                                                                        false -> Rem
                                                                                    end,
                                                                                    Cr = xa_air_l_push_case_clauses(al_cdr(Args), Mode, Env, InCatch, S1_6, nil),
                                                                                    Nc_9 = case ((al_null(al_cdr(Args)) orelse al_truthy(al_car(Cr))) andalso
                                                                                        (Mode =:= tail) andalso
                                                                                        (MaxCnt < 1)) of
                                                                                        true -> 1;
                                                                                        false -> MaxCnt
                                                                                    end,
                                                                                    xa_air_l_infer_retcnt_loop(al_cdr(Cr), FnRetMap, HasMv, Nc_9)
                                                                            end;
                                                                            false -> case ((Hn =:= "and") orelse (Hn =:= "or")) of
                                                                                true -> case (Args =:= nil orelse Args =:= []) of
                                                                                    true ->
                                                                                        Nc_10 = case ((Mode =:= tail) andalso (MaxCnt < 1)) of
                                                                                            true -> 1;
                                                                                            false -> MaxCnt
                                                                                        end,
                                                                                        xa_air_l_infer_retcnt_loop(Rem, FnRetMap, HasMv, Nc_10);
                                                                                    false ->
                                                                                        xa_air_l_infer_retcnt_loop(
                                                                                            xa_air_l_push_seq_mode(Args, Mode, Env, InCatch, Rem),
                                                                                            FnRetMap,
                                                                                            HasMv,
                                                                                            MaxCnt
                                                                                        )
                                                                                end;
                                                                                false -> case ((Hn =:= "->>") andalso al_truthy(InCatch) andalso al_pairp(al_cdr(Args))) of
                                                                                    true -> -1;
                                                                                    false -> case (Hn =:= "->>") of
                                                                                        true -> xa_air_l_infer_retcnt_thread(Mode, Args, Env, InCatch, Rem, FnRetMap, HasMv, MaxCnt);
                                                                                        false -> xa_air_l_infer_retcnt_call(Mode, Args, Env, InCatch, Hn, Rem, FnRetMap, HasMv, MaxCnt)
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

%% Seed a lexical shadowing set with parameter names from either string names or `(name ...)` descriptors.
xa_air_l_seed_param_names_set(Params, M) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> M;
        false ->
            It = al_car(Params),
            xa_air_l_seed_param_names_set(
                al_cdr(Params),
                xa_sb_put(
                    case is_list(It) of
                        true -> It;
                        false -> al_nth(0, It)
                    end,
                    true,
                    M
                )
            )
    end.

%% Infer the return-value arity of a single expression in tail position.
xa_air_l_infer_expr_retcnt(Expr, Env, FnRetMap) ->
    xa_air_l_infer_retcnt_loop([[tail, Expr, Env, nil]], FnRetMap, nil, 0).

%% Infer the return-value arity of a function or lambda from its tail body expression and parameter shadowing set.
xa_air_l_infer_fn_retcnt(Body, Params, FnRetMap) ->
    LastB = al_car(lists:reverse(Body)),
    Env0 = xa_air_l_seed_param_names_set(Params, #{}),
    xa_air_l_infer_expr_retcnt(LastB, Env0, FnRetMap).

%% Initialize the function return-count map from parsed top-level definition records.
xa_air_l_fnsigs_to_retmap_defs(Defs, M) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> M;
        false ->
            D = al_car(Defs),
            xa_air_l_fnsigs_to_retmap_defs(al_cdr(Defs), xa_sb_put(al_nth(0, D), al_nth(2, D), M))
    end.

%% The prefilter must admit every call the fixed-point pass could widen.
xa_air_l_call_can_mv_p(Hn, Env, MvSet, FnRetMap) ->
    case (not (xa_air_l_infer_call_retcnt(Hn, Env, FnRetMap) =:= 1)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not (Hn =:= nil orelse Hn =:= [])) of
                true ->
                    case (not al_truthy(xa_bi_alias_p(Hn))) of true -> xa_sb_has_p(Hn, MvSet); false -> nil end;
                false -> nil
            end
    end.

%% Prefilter helper checking whether a call (including `funcall`/`apply` of a candidate callee) may yield multiple values.
xa_air_l_call_can_mv_p_args(Hn, Args, Env, MvSet, FnRetMap) ->
    case (not (xa_air_l_infer_call_retcnt_args(Hn, Args, Env, FnRetMap) =:= 1)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case (not (Hn =:= nil orelse Hn =:= [])) of
                true ->
                    case (not al_truthy(xa_bi_alias_p(Hn))) of true -> xa_sb_has_p(Hn, MvSet); false -> nil end;
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    begin
                        Bn = case ((not (Hn =:= nil orelse Hn =:= [])) andalso al_truthy(xa_bi_alias_p(Hn))) of
                            true -> xa_bi_name(Hn);
                            false -> Hn
                        end,
                        case ((Bn =:= "funcall") orelse (Bn =:= "apply")) of
                            true ->
                                case (is_list(Args) andalso Args =/= []) of
                                    true ->
                                        case is_atom(al_car(Args)) of
                                            true ->
                                                begin
                                                    Tnm = al_str(al_car(Args)),
                                                    case (not al_truthy(xa_bi_alias_p(Tnm))) of true -> xa_sb_has_p(Tnm, MvSet); false -> nil end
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

%% Fast prefilter worklist checking whether an expression can return multiple values or forward a dynamic
%% multi-value tail call.
xa_air_l_expr_can_mv_loop(Stk, MvSet, FnRetMap) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Mode = al_nth(0, It),
            E = al_nth(1, It),
            Env = al_nth(2, It),
            InCatch = al_nth(3, It),
            case ((not (is_list(E) andalso E =/= [])) orelse (not al_truthy(xa_air_proper_list_p(E)))) of
                true -> xa_air_l_expr_can_mv_loop(Rem, MvSet, FnRetMap);
                false -> case (not is_atom(al_car(E))) of
                    true -> case (Mode =:= tail) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case InCatch of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_air_l_expr_can_mv_loop(Rem, MvSet, FnRetMap)
                            end
                    end;
                    false -> Hn = al_str(al_car(E)),
                    Args = al_cdr(E),
                    case ((Hn =:= "quote") orelse (Hn =:= "lambda") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_air_l_expr_can_mv_loop(Rem, MvSet, FnRetMap);
                        false -> case ((Hn =:= "__xa_while") orelse
                            (Hn =:= "__xa_raw_f64_struct") orelse
                            (Hn =:= "__xa_raw_f64_ref") orelse
                            (Hn =:= "__xa_raw_i64_struct") orelse
                            (Hn =:= "__xa_raw_i64_ref") orelse
                            (Hn =:= "__xa_plain_vec_p") orelse
                            (Hn =:= "__xa_raw_f64_struct_p") orelse
                            (Hn =:= "__xa_raw_i64_struct_p") orelse
                            (Hn =:= "__xa_lam_ret")) of
                            true -> xa_air_l_expr_can_mv_loop(
                                case al_truthy(InCatch) of
                                    true -> xa_air_l_push_all_mode(Args, 'scan-ret', Env, true, Rem);
                                    false -> Rem
                                end,
                                MvSet,
                                FnRetMap
                            );
                            false -> case (Hn =:= "__xa_setq") of
                                true -> xa_air_l_expr_can_mv_loop(
                                    case (al_truthy(InCatch) andalso al_pairp(al_cdr(Args))) of
                                        true -> al_cons(['scan-ret', al_nth(1, Args), Env, true], Rem);
                                        false -> Rem
                                    end,
                                    MvSet,
                                    FnRetMap
                                );
                                false -> case (Hn =:= "__xa_uniq") of
                                    true -> xa_air_l_expr_can_mv_loop(
                                        case al_pairp(al_cdr(Args)) of
                                            true -> al_cons([Mode, al_nth(1, Args), Env, InCatch], Rem);
                                            false -> Rem
                                        end,
                                        MvSet,
                                        FnRetMap
                                    );
                                    false -> case (Hn =:= "values") of
                                        true -> case ((Mode =:= tail) andalso (not (xa_list_len(Args) =:= 1))) of
                                            true -> true;
                                            false ->
                                                xa_air_l_expr_can_mv_loop(
                                                    case al_truthy(InCatch) of
                                                        true -> xa_air_l_push_all_mode(Args, 'scan-ret', Env, true, Rem);
                                                        false -> Rem
                                                    end,
                                                    MvSet,
                                                    FnRetMap
                                                )
                                        end;
                                        false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena") orelse (Hn =:= "and") orelse (Hn =:= "or")) of
                                            true -> xa_air_l_expr_can_mv_loop(
                                                case (Args =:= nil orelse Args =:= []) of
                                                    true -> Rem;
                                                    false -> xa_air_l_push_seq_mode(Args, Mode, Env, InCatch, Rem)
                                                end,
                                                MvSet,
                                                FnRetMap
                                            );
                                            false -> case (Hn =:= "catch-return") of
                                                true -> case ((Mode =:= 'scan-ret') orelse (Args =:= nil orelse Args =:= [])) of
                                                    true -> xa_air_l_expr_can_mv_loop(Rem, MvSet, FnRetMap);
                                                    false -> xa_air_l_expr_can_mv_loop(xa_air_l_push_seq_mode(Args, tail, Env, true, Rem), MvSet, FnRetMap)
                                                end;
                                                false -> case (Hn =:= "return-val") of
                                                    true -> xa_air_l_expr_can_mv_loop(
                                                        case (al_truthy(InCatch) andalso (is_list(Args) andalso Args =/= [])) of
                                                            true -> al_cons([tail, al_car(Args), Env, true], Rem);
                                                            false -> Rem
                                                        end,
                                                        MvSet,
                                                        FnRetMap
                                                    );
                                                    false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                                        true -> case ((Args =:= nil orelse Args =:= []) orelse (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                                            true -> xa_air_l_expr_can_mv_loop(Rem, MvSet, FnRetMap);
                                                            false ->
                                                                SeqP = (Hn =:= "let*"),
                                                                Pr = xa_air_l_push_let_binds(al_car(Args), SeqP, 'scan-ret', Env, InCatch, Rem),
                                                                Nenv = case al_truthy(SeqP) of
                                                                    true -> al_car(Pr);
                                                                    false -> xa_air_l_bind_let_names(al_car(Args), Env)
                                                                end,
                                                                S1 = al_cdr(Pr),
                                                                Bdy = al_cdr(Args),
                                                                xa_air_l_expr_can_mv_loop(
                                                                    case (Bdy =:= nil orelse Bdy =:= []) of
                                                                        true -> S1;
                                                                        false -> xa_air_l_push_seq_mode(Bdy, Mode, Nenv, InCatch, S1)
                                                                    end,
                                                                    MvSet,
                                                                    FnRetMap
                                                                )
                                                        end;
                                                        false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                                            true -> case ((Args =:= nil orelse Args =:= []) orelse
                                                                al_null(al_cdr(Args)) orelse
                                                                (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                                                true -> xa_air_l_expr_can_mv_loop(Rem, MvSet, FnRetMap);
                                                                false ->
                                                                    Nenv_1 = xa_air_l_bind_sym_names(al_car(Args), Env),
                                                                    S1_1 = case al_truthy(InCatch) of
                                                                        true -> al_cons(['scan-ret', al_nth(1, Args), Env, true], Rem);
                                                                        false -> Rem
                                                                    end,
                                                                    Bdy_1 = al_cdr(al_cdr(Args)),
                                                                    xa_air_l_expr_can_mv_loop(
                                                                        case (Bdy_1 =:= nil orelse Bdy_1 =:= []) of
                                                                            true -> S1_1;
                                                                            false -> xa_air_l_push_seq_mode(Bdy_1, Mode, Nenv_1, InCatch, S1_1)
                                                                        end,
                                                                        MvSet,
                                                                        FnRetMap
                                                                    )
                                                            end;
                                                            false -> case (Hn =:= "if") of
                                                                true -> case al_null(al_cdr(Args)) of
                                                                    true -> xa_air_l_expr_can_mv_loop(Rem, MvSet, FnRetMap);
                                                                    false ->
                                                                        S1_2 = case al_truthy(InCatch) of
                                                                            true -> al_cons(['scan-ret', al_nth(0, Args), Env, true], Rem);
                                                                            false -> Rem
                                                                        end,
                                                                        S2 = al_cons([Mode, al_nth(1, Args), Env, InCatch], S1_2),
                                                                        S3 = case al_pairp(al_cdr(al_cdr(Args))) of
                                                                            true -> al_cons([Mode, al_nth(2, Args), Env, InCatch], S2);
                                                                            false -> S2
                                                                        end,
                                                                        xa_air_l_expr_can_mv_loop(S3, MvSet, FnRetMap)
                                                                end;
                                                                false -> case (Hn =:= "cond") of
                                                                    true -> xa_air_l_expr_can_mv_loop(
                                                                        case (Args =:= nil orelse Args =:= []) of
                                                                            true -> Rem;
                                                                            false -> xa_air_l_push_cond_clauses(Args, Mode, Env, InCatch, Rem)
                                                                        end,
                                                                        MvSet,
                                                                        FnRetMap
                                                                    );
                                                                    false -> case (Hn =:= "case") of
                                                                        true -> case (Args =:= nil orelse Args =:= []) of
                                                                            true -> xa_air_l_expr_can_mv_loop(Rem, MvSet, FnRetMap);
                                                                            false ->
                                                                                S1_3 = case al_truthy(InCatch) of
                                                                                    true -> al_cons(['scan-ret', al_car(Args), Env, true], Rem);
                                                                                    false -> Rem
                                                                                end,
                                                                                Cr = xa_air_l_push_case_clauses(al_cdr(Args), Mode, Env, InCatch, S1_3, nil),
                                                                                xa_air_l_expr_can_mv_loop(al_cdr(Cr), MvSet, FnRetMap)
                                                                        end;
                                                                        false -> case (Hn =:= "->>") of
                                                                            true -> case (Args =:= nil orelse Args =:= []) of
                                                                                true -> xa_air_l_expr_can_mv_loop(Rem, MvSet, FnRetMap);
                                                                                false -> case al_null(al_cdr(Args)) of
                                                                                    true -> xa_air_l_expr_can_mv_loop(al_cons([Mode, al_car(Args), Env, InCatch], Rem), MvSet, FnRetMap);
                                                                                    false -> case al_truthy(InCatch) of
                                                                                        true -> true;
                                                                                        false -> case (Mode =:= tail) of
                                                                                            true -> Step = al_car(lists:reverse(al_cdr(Args))),
                                                                                            Head = case (is_list(Step) andalso Step =/= []) of
                                                                                                true -> al_car(Step);
                                                                                                false -> Step
                                                                                            end,
                                                                                            Lhn = case is_atom(Head) of
                                                                                                true -> al_str(Head);
                                                                                                false -> nil
                                                                                            end,
                                                                                            case xa_air_l_call_can_mv_p(Lhn, Env, MvSet, FnRetMap) of
                                                                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                                                _ ->
                                                                                                    xa_air_l_expr_can_mv_loop(Rem, MvSet, FnRetMap)
                                                                                            end;
                                                                                            false -> xa_air_l_expr_can_mv_loop(Rem, MvSet, FnRetMap)
                                                                                        end
                                                                                    end
                                                                                end
                                                                            end;
                                                                            false -> Bn = case al_truthy(xa_bi_alias_p(Hn)) of
                                                                                true -> xa_bi_name(Hn);
                                                                                false -> Hn
                                                                            end,
                                                                            case case (al_truthy(InCatch) orelse (Mode =:= tail)) of
                                                                                true ->
                                                                                    xa_air_l_call_can_mv_p_args(Hn, Args, Env, MvSet, FnRetMap);
                                                                                false -> nil
                                                                            end of
                                                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                                _ ->
                                                                                    case case al_truthy(InCatch) of
                                                                                        true ->
                                                                                            case xa_sb_has_p(Hn, FnRetMap) of
                                                                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                                                                _ ->
                                                                                                    ((Bn =:= "funcall") orelse (Bn =:= "apply"))
                                                                                            end;
                                                                                        false -> nil
                                                                                    end of
                                                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                                        _ ->
                                                                                            xa_air_l_expr_can_mv_loop(
                                                                                                case al_truthy(InCatch) of
                                                                                                    true -> xa_air_l_push_all_mode(Args, 'scan-ret', Env, true, Rem);
                                                                                                    false -> Rem
                                                                                                end,
                                                                                                MvSet,
                                                                                                FnRetMap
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
    end.

%% Collect top-level functions lacking explicit return annotations as candidates for multi-value arity widening.
xa_air_l_build_mv_cand_set(Defs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            D = al_car(Defs),
            xa_air_l_build_mv_cand_set(
                al_cdr(Defs),
                case (al_truthy(al_nth(5, D)) orelse al_truthy(al_nth(8, D))) of
                    true -> Acc;
                    false -> xa_sb_put(al_nth(0, D), true, Acc)
                end
            )
    end.

%% Last proper element of non-empty list `xs` without reversing.
% local
xa_air_l_last_car(Xs) ->
    case al_pairp(al_cdr(Xs)) of
        true -> xa_air_l_last_car(al_cdr(Xs));
        false -> al_car(Xs)
    end.

%% Filter unannotated definitions down to those whose bodies can potentially return multiple values.
xa_air_l_filter_mv_defs(Defs, MvSet, FnRetMap, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Defs),
            IsMain = al_nth(5, D),
            HasRet = al_nth(8, D),
            case (al_truthy(IsMain) orelse al_truthy(HasRet)) of
                true -> xa_air_l_filter_mv_defs(al_cdr(Defs), MvSet, FnRetMap, Acc);
                false ->
                    B = al_nth(4, D),
                    LastB = case (is_list(B) andalso B =/= []) of
                        true -> xa_air_l_last_car(B);
                        false -> nil
                    end,
                    Env0 = xa_air_l_seed_param_names_set(al_nth(9, D), #{}),
                    Keep = xa_air_l_expr_can_mv_loop([[tail, LastB, Env0, nil]], MvSet, FnRetMap),
                    xa_air_l_filter_mv_defs(
                        al_cdr(Defs),
                        MvSet,
                        FnRetMap,
                        case al_truthy(Keep) of
                            true -> al_cons(D, Acc);
                            false -> Acc
                        end
                    )
            end
    end.

%% Run one fixpoint pass updating inferred return counts across candidate multi-value definitions.
xa_air_l_retcnt_fp_pass(Defs, FnRetMap, Changed) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(FnRetMap, Changed);
        false ->
            D = al_car(Defs),
            Fname = al_nth(0, D),
            Params = al_nth(9, D),
            Body = al_nth(4, D),
            IsMain = al_nth(5, D),
            HasRet = al_nth(8, D),
            case (al_truthy(IsMain) orelse al_truthy(HasRet)) of
                true -> xa_air_l_retcnt_fp_pass(al_cdr(Defs), FnRetMap, Changed);
                false ->
                    OldRc = xa_sb_get_val(Fname, FnRetMap),
                    NewRc = xa_air_l_infer_fn_retcnt(Body, Params, FnRetMap),
                    case (OldRc =:= NewRc) of
                        true -> xa_air_l_retcnt_fp_pass(al_cdr(Defs), FnRetMap, Changed);
                        false -> xa_air_l_retcnt_fp_pass(al_cdr(Defs), xa_sb_put(Fname, NewRc, FnRetMap), true)
                    end
            end
    end.

%% Iterate return-count inference until fixpoint or the iteration bound is reached.
xa_air_l_retcnt_fp_loop(Defs, FnRetMap, Iters) ->
    case (Iters =< 0) of
        true -> FnRetMap;
        false ->
            Res = xa_air_l_retcnt_fp_pass(Defs, FnRetMap, nil),
            case al_null(al_cdr(Res)) of
                true -> al_car(Res);
                false -> xa_air_l_retcnt_fp_loop(Defs, al_car(Res), al_wrap((Iters - 1)))
            end
    end.

%% Write converged return counts back into parsed definition records and the module signature table; a sig's fifth
%% element marks callees that return exactly `rc` values on every path (see `xa-air-l-exact-mv-loop`).
xa_air_l_apply_retcnt_defs(Defs, FnRetMap, ExactM, FnSigs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> [FnSigs, lists:reverse(Acc)];
        false ->
            D = al_car(Defs),
            Fname = al_nth(0, D),
            Rc = xa_sb_get_val(Fname, FnRetMap),
            Ex = xa_sb_get_val(Fname, ExactM),
            OldSig = xa_sb_get_val(Fname, FnSigs),
            Same = ((Rc =:= al_nth(2, D)) andalso
                (Ex =:= nil orelse Ex =:= []) andalso
                (is_list(OldSig) andalso OldSig =/= []) andalso
                (xa_list_len(OldSig) >= 5) andalso
                al_null(al_nth(4, OldSig))),
            case al_truthy(Same) of
                true -> xa_air_l_apply_retcnt_defs(al_cdr(Defs), FnRetMap, ExactM, FnSigs, al_cons(D, Acc));
                false -> xa_air_l_apply_retcnt_upd(D, Fname, Rc, Ex, al_cdr(Defs), FnRetMap, ExactM, FnSigs, Acc)
            end
    end.

%% Optional trailing fields of a def record from index `k` on (`kst` at 11, struct guard info at 12), or nil.
xa_air_l_def_tail(D, K) ->
    case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> case (K =< 0) of
            true -> D;
            false -> xa_air_l_def_tail(al_cdr(D), al_wrap((K - 1)))
        end
    end.

%% Parse a top-level `def`/`defun` form into a normalized definition record with params, return guards,
%% caps, and stripped body.
xa_air_l_parse_def(Form) ->
    case ((not al_truthy(xa_air_proper_list_p(Form))) orelse (xa_list_len(Form) < 4)) of
        true -> xa_air_err("air-lower: malformed def form");
        false ->
            Fname = xa_air_ident_str(al_nth(1, Form)),
            Pforms = al_nth(2, Form),
            Rest = al_cdr(al_cdr(al_cdr(Form))),
            case (Fname =:= nil orelse Fname =:= []) of
                true -> xa_air_err("air-lower: def name must be non-empty symbol");
                false -> case (not al_truthy(xa_air_proper_list_p(Pforms))) of
                    true -> xa_air_err("air-lower: def params must be proper list");
                    false -> Pr = xa_air_l_parse_params_full(Pforms),
                    case al_truthy(xa_air_err_p(Pr)) of
                        true -> Pr;
                        false ->
                            Pinfo = al_cdr(Pr),
                            Params = al_nth(0, Pinfo),
                            Pguards = al_nth(1, Pinfo),
                            RawPnames = al_nth(2, Pinfo),
                            HasRet = case (is_list(Rest) andalso Rest =/= []) of
                                true ->
                                    case al_truthy(xa_air_l_sym_eq(al_car(Rest), "->")) of
                                        true ->
                                            al_pairp(al_cdr(Rest));
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Rawret = case al_truthy(HasRet) of
                                true -> al_nth(1, Rest);
                                false -> nil
                            end,
                            AfterRet = case al_truthy(HasRet) of
                                true -> al_cdr(al_cdr(Rest));
                                false -> Rest
                            end,
                            HasCap = case (is_list(AfterRet) andalso AfterRet =/= []) of
                                true ->
                                    case al_pairp(al_cdr(AfterRet)) of
                                        true ->
                                            case xa_air_l_bang_sym_p(al_car(AfterRet)) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    case al_pairp(al_car(AfterRet)) of
                                                        true ->
                                                            xa_air_l_bang_sym_p(al_car(al_car(AfterRet)));
                                                        false -> nil
                                                    end
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Cr = case al_truthy(HasCap) of
                                true -> xa_air_l_parse_caps(al_car(AfterRet));
                                false -> xa_air_ok(0)
                            end,
                            Body0 = case al_truthy(HasCap) of
                                true -> al_cdr(AfterRet);
                                false -> AfterRet
                            end,
                            Body = xa_air_l_strip_contracts(Body0),
                            case al_truthy(xa_air_err_p(Cr)) of
                                true -> Cr;
                                false -> case (xa_list_len(Params) > 1030) of
                                    true -> xa_air_err(("air-lower: Too many function parameters (max 1030) in " ++ Fname));
                                    false -> case (Body =:= nil orelse Body =:= []) of
                                        true -> xa_air_err(("air-lower: empty body in " ++ Fname));
                                        false -> Retcnt = case al_truthy(HasRet) of
                                            true -> xa_air_l_ret_count_from_type(Rawret);
                                            false -> 1
                                        end,
                                        Rguards = case al_truthy(HasRet) of
                                            true -> xa_air_l_ret_guards_from_type(Rawret);
                                            false -> nil
                                        end,
                                        case (Retcnt > 8) of
                                            true -> xa_air_err("values: more than 8 return values not supported");
                                            false -> xa_air_ok([Fname, Params, Retcnt, al_cdr(Cr), Body, nil, Pguards, Rguards, HasRet, RawPnames])
                                        end
                                    end
                                end
                            end
                    end
                end
            end
    end.

%% Run the multi-value prefilter and fixpoint return-arity inference across all module definitions, then find the
%% exact multi-value functions. Imported signatures (`sigs0` entries no local def overrides, e.g. XAO externs whose
%% dynamic -1 count is unknown) seed the map so a local tail call to them widens the caller exactly as a funcall does.
xa_air_l_resolve_retcnts(Defs0, Sigs0) ->
    Rm0 = xa_air_l_fnsigs_to_retmap_defs(Defs0, xa_air_l_fnsigs_to_retmap(Sigs0)),
    MvSet = xa_air_l_build_mv_cand_set(Defs0, #{}),
    MvDefs = xa_air_l_filter_mv_defs(Defs0, MvSet, Rm0, nil),
    Rm1 = case (MvDefs =:= nil orelse MvDefs =:= []) of
        true -> Rm0;
        false -> xa_air_l_retcnt_fp_loop(MvDefs, Rm0, al_wrap((xa_list_len(MvDefs) + 2)))
    end,
    Ex0 = xa_air_l_exact_cands(MvDefs, Rm1, #{}),
    Ex1 = case (al_len(Ex0) =:= 0) of
        true -> Ex0;
        false -> xa_air_l_exact_fp_loop(MvDefs, Rm1, Sigs0, Ex0, al_wrap((xa_list_len(MvDefs) + 2)))
    end,
    xa_air_l_apply_retcnt_defs(Defs0, Rm1, Ex1, Sigs0, nil).

%% Add the stdlib `get-or`/`map-get-or` markers (`xa-air-l-std-getor-mark`) to the `(fn-sigs defs)` scan result;
%% unchanged in instrumented builds (`--trace`, `--profile`, `--check-contracts`), which keep every call as written.
xa_air_l_std_getor_apply(Sd, Cmod) ->
    case ((not al_null(xa_cmod_trace_fn(Cmod))) orelse
        (not al_null(xa_cmod_xcmprof(Cmod))) orelse
        al_truthy(xa_cmod_contracts_p(Cmod))) of
        true -> Sd;
        false -> [xa_air_l_std_getor_mark(al_nth(1, Sd), al_nth(0, Sd), al_nth(0, Sd)), al_nth(1, Sd)]
    end.

%% True when `body` is the embedded stdlib `get-or`/`map-get-or` body (`src/xa_stdlib_embed.aln`), as written or with
%% the front end's `(if (null c) a b)` -> `(if c b a)` normalization applied.
xa_air_l_std_getor_body_p(Body) ->
    ((Body =:= [
            [
                'if',
                [mapp, m],
                ['let', [[v, ['map-get', m, k]]], ['if', v, v, ['if', ['map-has', m, k], nil, default]]],
                [error, "map-get-or: expected map"]
            ]
        ]) orelse
        (Body =:= [
            [
                'if',
                [null, [mapp, m]],
                [error, "map-get-or: expected map"],
                ['let', [[v, ['map-get', m, k]]], ['if', [null, v], ['if', ['map-has', m, k], nil, default], v]]
            ]
        ])).

%% True when def record `d` is the unmodified stdlib `get-or`/`map-get-or` and no module function shadows a name its
%% body depends on, so a call to it may take the inline HAMT lookup (`xa-air-h2l-emit-get-or`).
xa_air_l_std_getor_p(D, FnSigs) ->
    Nm = al_nth(0, D),
    case ((Nm =:= "get-or") orelse (Nm =:= "map-get-or")) of
        true ->
            case (al_nth(9, D) =:= ["m", "k", "default"]) of
                true ->
                    case (al_nth(6, D) =:= [nil, nil, nil]) of
                        true ->
                            case al_null(al_nth(7, D)) of
                                true ->
                                    case al_null(al_nth(8, D)) of
                                        true ->
                                            case (al_nth(3, D) =:= 0) of
                                                true ->
                                                    case al_truthy(xa_air_l_std_getor_body_p(al_nth(4, D))) of
                                                        true ->
                                                            (not (al_truthy(xa_sb_has_p("if", FnSigs)) orelse
    al_truthy(xa_sb_has_p("let", FnSigs)) orelse
    al_truthy(xa_sb_has_p("null", FnSigs)) orelse
    al_truthy(xa_sb_has_p("mapp", FnSigs)) orelse
    al_truthy(xa_sb_has_p("map-get", FnSigs)) orelse
    al_truthy(xa_sb_has_p("map-has", FnSigs)) orelse
    al_truthy(xa_sb_has_p("error", FnSigs))));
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

%% Signature-table key of the stdlib marker for function `nm` (see `xa-air-l-std-getor-mark`).
xa_air_l_std_getor_key(Nm) ->
    ("(std " ++ (Nm ++ ")")).

%% True when `fn-sigs` carries the stdlib `get-or` marker for callee `fname`.
xa_air_l_std_getor_call_p(Fname, FnSigs) ->
    Sig = xa_sb_get_val(xa_air_l_std_getor_key(Fname), FnSigs),
    ((is_list(Sig) andalso Sig =/= []) andalso
        (xa_list_len(Sig) =:= 7) andalso
        (al_nth(6, Sig) =:= 'std-getor')).

%% Record a marker entry `"(std <name>)"` in `fn-sigs` for each stdlib `get-or`/`map-get-or` def
%% `xa-air-l-std-getor-p` accepts. The entry is shaped like a signature (arity -1, one result, tag `std-getor` at
%% index 6) so whole-table scans stay valid; an existing entry of that name (a function literally named so) is kept.
xa_air_l_std_getor_mark(Defs, Sigs0, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false -> case (al_truthy(xa_air_l_std_getor_p(al_car(Defs), Sigs0)) andalso
            (not al_truthy(xa_sb_has_p(xa_air_l_std_getor_key(al_nth(0, al_car(Defs))), Acc)))) of
            true -> xa_air_l_std_getor_mark(
                al_cdr(Defs),
                Sigs0,
                xa_sb_put(
                    xa_air_l_std_getor_key(al_nth(0, al_car(Defs))),
                    [-1, 1, 0, nil, nil, nil, 'std-getor'],
                    Acc
                )
            );
            false -> xa_air_l_std_getor_mark(al_cdr(Defs), Sigs0, Acc)
        end
    end.

%% Tail-position worklist: t when every path returns exactly `n` values (non-call tails pad to `n`; tail calls must hit an
%% exact local function of count `n`); nil for other user/imported, closure, funcall/apply, `->>` or catch tails.
xa_air_l_exact_mv_loop(Stk, N, FnRetMap, Sigs, ExactM) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            E = al_nth(1, It),
            Env = al_nth(2, It),
            case (not (is_list(E) andalso E =/= [])) of
                true -> xa_air_l_exact_mv_loop(Rem, N, FnRetMap, Sigs, ExactM);
                false -> case ((not al_truthy(xa_air_proper_list_p(E))) orelse (not is_atom(al_car(E)))) of
                    true -> nil;
                    false -> Hn = al_str(al_car(E)),
                    Args = al_cdr(E),
                    case ((Hn =:= "quote") orelse
                        (Hn =:= "lambda") orelse
                        (Hn =:= "values") orelse
                        (Hn =:= "__xa_vec_lit") orelse
                        (Hn =:= "__xa_while") orelse
                        (Hn =:= "__xa_setq") orelse
                        (Hn =:= "__xa_raw_f64_struct") orelse
                        (Hn =:= "__xa_raw_f64_ref") orelse
                        (Hn =:= "__xa_raw_i64_struct") orelse
                        (Hn =:= "__xa_raw_i64_ref") orelse
                        (Hn =:= "__xa_plain_vec_p") orelse
                        (Hn =:= "__xa_raw_f64_struct_p") orelse
                        (Hn =:= "__xa_raw_i64_struct_p") orelse
                        (Hn =:= "__xa_lam_ret")) of
                        true -> xa_air_l_exact_mv_loop(Rem, N, FnRetMap, Sigs, ExactM);
                        false -> case (Hn =:= "__xa_uniq") of
                            true -> xa_air_l_exact_mv_loop(
                                case al_pairp(al_cdr(Args)) of
                                    true -> al_cons([tail, al_nth(1, Args), Env, nil], Rem);
                                    false -> Rem
                                end,
                                N,
                                FnRetMap,
                                Sigs,
                                ExactM
                            );
                            false -> case ((Hn =:= "catch-return") orelse (Hn =:= "return-val") orelse (Hn =:= "->>")) of
                                true -> nil;
                                false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena") orelse (Hn =:= "and") orelse (Hn =:= "or")) of
                                    true -> xa_air_l_exact_mv_loop(xa_air_l_push_seq_mode(Args, tail, Env, nil, Rem), N, FnRetMap, Sigs, ExactM);
                                    false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                        true -> case ((Args =:= nil orelse Args =:= []) orelse (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                            true -> nil;
                                            false ->
                                                xa_air_l_exact_mv_loop(
                                                    xa_air_l_push_seq_mode(al_cdr(Args), tail, xa_air_l_bind_let_names(al_car(Args), Env), nil, Rem),
                                                    N,
                                                    FnRetMap,
                                                    Sigs,
                                                    ExactM
                                                )
                                        end;
                                        false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                            true -> case ((Args =:= nil orelse Args =:= []) orelse
                                                al_null(al_cdr(Args)) orelse
                                                (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                                true -> nil;
                                                false ->
                                                    xa_air_l_exact_mv_loop(
                                                        xa_air_l_push_seq_mode(
                                                            al_cdr(al_cdr(Args)),
                                                            tail,
                                                            xa_air_l_bind_sym_names(al_car(Args), Env),
                                                            nil,
                                                            Rem
                                                        ),
                                                        N,
                                                        FnRetMap,
                                                        Sigs,
                                                        ExactM
                                                    )
                                            end;
                                            false -> case (Hn =:= "if") of
                                                true -> S1 = case al_pairp(al_cdr(Args)) of
                                                    true -> al_cons([tail, al_nth(1, Args), Env, nil], Rem);
                                                    false -> Rem
                                                end,
                                                S2 = case (al_pairp(al_cdr(Args)) andalso al_pairp(al_cdr(al_cdr(Args)))) of
                                                    true -> al_cons([tail, al_nth(2, Args), Env, nil], S1);
                                                    false -> S1
                                                end,
                                                xa_air_l_exact_mv_loop(S2, N, FnRetMap, Sigs, ExactM);
                                                false -> case (Hn =:= "cond") of
                                                    true -> xa_air_l_exact_mv_loop(
                                                        xa_air_l_push_cond_clauses(Args, tail, Env, nil, Rem),
                                                        N,
                                                        FnRetMap,
                                                        Sigs,
                                                        ExactM
                                                    );
                                                    false -> case (Hn =:= "case") of
                                                        true -> case (Args =:= nil orelse Args =:= []) of
                                                            true -> xa_air_l_exact_mv_loop(Rem, N, FnRetMap, Sigs, ExactM);
                                                            false ->
                                                                xa_air_l_exact_mv_loop(
                                                                    al_cdr(xa_air_l_push_case_clauses(al_cdr(Args), tail, Env, nil, Rem, nil)),
                                                                    N,
                                                                    FnRetMap,
                                                                    Sigs,
                                                                    ExactM
                                                                )
                                                        end;
                                                        false -> AliasP = xa_bi_alias_p(Hn),
                                                        Bn = case al_truthy(AliasP) of
                                                            true -> xa_bi_name(Hn);
                                                            false -> Hn
                                                        end,
                                                        case ((not al_truthy(AliasP)) andalso al_truthy(xa_sb_has_p(Hn, Env))) of
                                                            true -> nil;
                                                            false -> case ((not al_truthy(AliasP)) andalso
                                                                (al_truthy(xa_sb_has_p(Hn, FnRetMap)) orelse al_truthy(xa_sb_has_p(Hn, Sigs)))) of
                                                                true -> case (al_truthy(xa_sb_get_val(Hn, ExactM)) andalso (xa_sb_get_val(Hn, FnRetMap) =:= N)) of
                                                                    true -> xa_air_l_exact_mv_loop(Rem, N, FnRetMap, Sigs, ExactM);
                                                                    false -> nil
                                                                end;
                                                                false -> case ((Bn =:= "funcall") orelse (Bn =:= "apply")) of
                                                                    true -> nil;
                                                                    false -> xa_air_l_exact_mv_loop(Rem, N, FnRetMap, Sigs, ExactM)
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

%% Optimistic exact-MV candidates: unannotated non-entry definitions whose inferred return count is >= 2.
xa_air_l_exact_cands(Defs, FnRetMap, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            D = al_car(Defs),
            Rc = xa_sb_get_val(al_nth(0, D), FnRetMap),
            xa_air_l_exact_cands(
                al_cdr(Defs),
                FnRetMap,
                case (is_number(Rc) andalso
                    (Rc >= 2) andalso
                    (not al_truthy(al_nth(5, D))) andalso
                    (not al_truthy(al_nth(8, D)))) of
                    true -> xa_sb_put(al_nth(0, D), true, Acc);
                    false -> Acc
                end
            )
    end.

%% One pass dropping candidates that have an inexact tail position under the current exact set.
xa_air_l_exact_fp_pass(Defs, FnRetMap, Sigs, ExactM, Changed) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(ExactM, Changed);
        false ->
            D = al_car(Defs),
            Fname = al_nth(0, D),
            case (not al_truthy(xa_sb_get_val(Fname, ExactM))) of
                true -> xa_air_l_exact_fp_pass(al_cdr(Defs), FnRetMap, Sigs, ExactM, Changed);
                false ->
                    N = xa_sb_get_val(Fname, FnRetMap),
                    Env0 = xa_air_l_seed_param_names_set(al_nth(9, D), #{}),
                    Ok = xa_air_l_exact_mv_loop(
                        [[tail, al_car(lists:reverse(al_nth(4, D))), Env0, nil]],
                        N,
                        FnRetMap,
                        Sigs,
                        ExactM
                    ),
                    case al_truthy(Ok) of
                        true -> xa_air_l_exact_fp_pass(al_cdr(Defs), FnRetMap, Sigs, ExactM, Changed);
                        false -> xa_air_l_exact_fp_pass(al_cdr(Defs), FnRetMap, Sigs, xa_sb_put(Fname, nil, ExactM), true)
                    end
            end
    end.

%% Iterate the exact-MV pass to its greatest fixpoint (a non-converged bound falls back to no exact functions).
xa_air_l_exact_fp_loop(Defs, FnRetMap, Sigs, ExactM, Iters) ->
    case (Iters =< 0) of
        true -> #{};
        false ->
            Res = xa_air_l_exact_fp_pass(Defs, FnRetMap, Sigs, ExactM, nil),
            case al_null(al_cdr(Res)) of
                true -> al_car(Res);
                false -> xa_air_l_exact_fp_loop(Defs, FnRetMap, Sigs, al_car(Res), al_wrap((Iters - 1)))
            end
    end.

%% Partition top-level forms into function definitions and top-level statements, synthesizing the entry
%% function and resolving return arities.
xa_air_l_scan_top_loop(Forms, FnSigs, DefsRev, TopsRev, TopFnName) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            Tfn = case (is_list(TopFnName) andalso (al_len(TopFnName) > 0)) of
                true -> TopFnName;
                false -> "xa_main"
            end,
            BaseRes = case (TopsRev =:= nil orelse TopsRev =:= []) of
                true -> xa_air_ok([FnSigs, lists:reverse(DefsRev)]);
                false -> case al_truthy(xa_sb_has_p(Tfn, FnSigs)) of
                    true -> xa_air_err(("air-lower: top-level expressions conflict with existing " ++ (Tfn ++ " definition")));
                    false -> MainDef = [Tfn, nil, 1, 0, lists:reverse(TopsRev), true, nil, nil, true, nil],
                    Nsigs = xa_sb_put(Tfn, [0, 1, 0], FnSigs),
                    xa_air_ok([Nsigs, lists:reverse(al_cons(MainDef, DefsRev))])
                end
            end,
            case al_truthy(xa_air_err_p(BaseRes)) of
                true -> BaseRes;
                false -> xa_air_ok(xa_air_l_resolve_retcnts(al_nth(1, al_cdr(BaseRes)), al_nth(0, al_cdr(BaseRes))))
            end;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (is_list(F) andalso F =/= []) of
                true ->
                    Hn = xa_air_l_head_name(F),
                    case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                        true -> Dr = xa_air_l_parse_def(F),
                        case al_truthy(xa_air_err_p(Dr)) of
                            true -> Dr;
                            false ->
                                D = al_cdr(Dr),
                                Fnm = al_nth(0, D),
                                case al_truthy(xa_sb_has_p(Fnm, FnSigs)) of
                                    true -> xa_air_err(("air-lower: duplicate function " ++ Fnm));
                                    false ->
                                        Nsigs_1 = xa_sb_put(Fnm, [xa_list_len(al_nth(1, D)), al_nth(2, D), al_nth(3, D), al_nth(7, D)], FnSigs),
                                        xa_air_l_scan_top_loop(Rem, Nsigs_1, al_cons(D, DefsRev), TopsRev, TopFnName)
                                end
                        end;
                        false -> case (Hn =:= "extern-c") of
                            true -> D_1 = xa_ffi_parse_extern(F),
                            Anm = xa_ffi_ext_alien_name(D_1),
                            Csym = xa_ffi_ext_c_sym(D_1),
                            Ps = xa_ffi_ext_params(D_1),
                            Rty = xa_ffi_ext_ret(D_1),
                            case al_truthy(xa_sb_has_p(Anm, FnSigs)) of
                                true -> xa_air_err(("air-lower: duplicate function " ++ Anm));
                                false ->
                                    Nsigs_2 = xa_sb_put(Anm, [xa_ffi_list_len(Ps), 1, 512, nil, nil, nil, 'extern-c', Csym, Ps, Rty], FnSigs),
                                    xa_air_l_scan_top_loop(Rem, Nsigs_2, DefsRev, TopsRev, TopFnName)
                            end;
                            false -> case ((Hn =:= "export") orelse
                                (Hn =:= "export-c") orelse
                                (Hn =:= "module") orelse
                                (Hn =:= "import") orelse
                                (Hn =:= "declare")) of
                                true -> xa_air_l_scan_top_loop(Rem, FnSigs, DefsRev, TopsRev, TopFnName);
                                false -> xa_air_l_scan_top_loop(Rem, FnSigs, DefsRev, al_cons(F, TopsRev), TopFnName)
                            end
                        end
                    end;
                false -> xa_air_l_scan_top_loop(Rem, FnSigs, DefsRev, al_cons(F, TopsRev), TopFnName)
            end
    end.

%% Verify that every `->>` pipeline step is a callable symbol or proper list and not a special form.
xa_air_l_validate_thread_steps(Steps) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> xa_air_ok(true);
        false ->
            S = al_car(Steps),
            case (is_atom(S) andalso (not (S =:= nil orelse S =:= [])) andalso (not (S =:= true))) of
                true -> case al_truthy(xa_air_l_special_form_p(al_str(S))) of
                    true -> xa_air_err(("air-lower: special form not allowed as ->> step: " ++ al_str(S)));
                    false -> xa_air_l_validate_thread_steps(al_cdr(Steps))
                end;
                false -> case ((is_list(S) andalso S =/= []) andalso al_truthy(xa_air_proper_list_p(S))) of
                    true -> case (is_atom(al_car(S)) andalso al_truthy(xa_air_l_special_form_p(al_str(al_car(S))))) of
                        true -> xa_air_err(("air-lower: special form not allowed as ->> step: " ++ al_str(al_car(S))));
                        false -> xa_air_l_validate_thread_steps(al_cdr(Steps))
                    end;
                    false -> xa_air_err("air-lower: invalid ->> step")
                end
            end
    end.

%% Lower a `quote` datum into an `h.const` immediate or interned module data reference.
xa_air_l_quote_eval(Qval, St) ->
    case (Qval =:= nil orelse Qval =:= []) of
        true -> xa_air_l_emit_nil(St);
        false -> case (Qval =:= true) of
            true -> xa_air_l_emit_t(St);
            false -> case is_number(Qval) of
                true -> xa_air_l_emit_int(Qval, St);
                false -> case is_float(Qval) of
                    true -> xa_air_l_emit_f64(Qval, St);
                    false -> case is_list(Qval) of
                        true -> xa_air_l_emit_str_const(Qval, St);
                        false -> case is_atom(Qval) of
                            true -> xa_air_l_emit_sym(al_str(Qval), St);
                            false -> case (is_tuple(Qval) andalso element(1, Qval) =:= al_vec) of
                                true -> xa_air_l_emit_vec_data_src(Qval, Qval, St);
                                false -> case (is_list(Qval) andalso Qval =/= []) of
                                    true -> case (al_truthy(xa_air_proper_list_p(Qval)) andalso
                                        is_atom(al_car(Qval)) andalso
                                        al_truthy(xa_air_l_sym_eq(al_car(Qval), "__xa_vec_lit"))) of
                                        true -> xa_air_l_emit_vec_data_src(Qval, xa_air_list_to_vec(al_cdr(Qval)), St);
                                        false -> xa_air_l_emit_pair_data_src(Qval, Qval, St)
                                    end;
                                    false -> xa_air_l_emit_nil(St)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Builtins the lowerer expands inline rather than via a runtime `rt_clo_*` symbol. `fixnump` is the whole list:
%% direct calls lower to one `h.is fix` tag test on x86-64 and AArch64, and value-position references synthesize
%% a zero-capture pure lambda `(lambda (__xa_fp_x) (__xa_b_fixnump __xa_fp_x))` so `(map fixnump xs)` and
%% Phase 19 builtin parity work without adding a runtime template entry.
xa_air_l_inline_only_builtin_p(Bnm) ->
    (Bnm =:= "fixnump").

%% Map a single-argument type predicate builtin (e.g. `pairp`, `f64p`) to its AIR `h.is` kind name. `fixnump`
%% and the compiler-synthesized `__xa_fixp` (user code cannot name `__xa_` operators) share the one-op `fix`
%% tag test, so `fixnump` needs no runtime routine and no x86-64 template entry of its own.
xa_air_l_pred_kind(Hn) ->
    case (Hn =:= "pairp") of
        true -> "pair";
        false -> case (Hn =:= "stringp") of
            true -> "string";
            false -> case (Hn =:= "symbolp") of
                true -> "symbol";
                false -> case (Hn =:= "vecp") of
                    true -> "vec";
                    false -> case (Hn =:= "f64p") of
                        true -> "f64";
                        false -> case (Hn =:= "mapp") of
                            true -> "map";
                            false -> case (Hn =:= "pidp") of
                                true -> "pid";
                                false -> case (Hn =:= "slicep") of
                                    true -> "slice";
                                    false -> case (Hn =:= "strbufp") of
                                        true -> "strbuf";
                                        false -> case (Hn =:= "ext-bytes-p") of
                                            true -> "ext-bytes";
                                            false -> case (Hn =:= "mut-bytes-p") of
                                                true -> "mut-bytes";
                                                false -> case (Hn =:= "functionp") of
                                                    true -> "closure";
                                                    false -> case (Hn =:= "i64-vecp") of
                                                        true -> "i64-vec";
                                                        false -> case (Hn =:= "f64-vecp") of
                                                            true -> "f64-vec";
                                                            false -> case (Hn =:= "f32-vecp") of
                                                                true -> "f32-vec";
                                                                false -> case (Hn =:= "i32-vecp") of
                                                                    true -> "i32-vec";
                                                                    false -> case (Hn =:= "u8-vecp") of
                                                                        true -> "u8-vec";
                                                                        false -> case (Hn =:= "futurep") of
                                                                            true -> "future";
                                                                            false -> case ((Hn =:= "fixnump") orelse (Hn =:= "__xa_fixp")) of
                                                                                true -> "fix";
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
    end.

%% Map a binary comparison builtin (generic, fixnum, `eq`, `equal`) to its AIR-H `b1`-producing opcode.
% -spec xa_air_l_cmp_op(string()) -> any().
xa_air_l_cmp_op(Hn) ->
    case (Hn =:= "<") of
        true -> "h.lt";
        false -> case (Hn =:= "<=") of
            true -> "h.le";
            false -> case (Hn =:= ">") of
                true -> "h.gt";
                false -> case ((Hn =:= ">=") orelse (Hn =:= "__xa_contract_nonnegative")) of
                    true -> "h.ge";
                    false -> case (Hn =:= "=") of
                        true -> "h.num.eq";
                        false -> case (Hn =:= "fx<") of
                            true -> "h.fx.lt";
                            false -> case (Hn =:= "fx<=") of
                                true -> "h.fx.le";
                                false -> case (Hn =:= "fx>") of
                                    true -> "h.fx.gt";
                                    false -> case (Hn =:= "fx>=") of
                                        true -> "h.fx.ge";
                                        false -> case (Hn =:= "fx=") of
                                            true -> "h.fx.eq";
                                            false -> case (Hn =:= "eq") of
                                                true -> "h.eq";
                                                false -> case (Hn =:= "equal") of
                                                    true -> "h.equal";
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

%% Map a unary structural builtin (`car`, `cdr`, `vec-len`, `string-length`) to its AIR-H opcode.
% -spec xa_air_l_unary_h_op(string()) -> any().
xa_air_l_unary_h_op(Hn) ->
    case (Hn =:= "car") of
        true -> "h.car";
        false -> case (Hn =:= "cdr") of
            true -> "h.cdr";
            false -> case (Hn =:= "vec-len") of
                true -> "h.vec.len";
                false -> case (Hn =:= "string-length") of
                    true -> "h.str.len";
                    false -> nil
                end
            end
        end
    end.

%% Expand 2-deep cons accessors (`cadr`, `cddr`, `caar`, `cdar`) into ordered pairs of `h.car`/`h.cdr` opcodes.
% -spec xa_air_l_compound_pair_ops(string()) -> any().
xa_air_l_compound_pair_ops(Hn) ->
    case (Hn =:= "cadr") of
        true -> al_cons("h.cdr", "h.car");
        false -> case (Hn =:= "cddr") of
            true -> al_cons("h.cdr", "h.cdr");
            false -> case (Hn =:= "caar") of
                true -> al_cons("h.car", "h.car");
                false -> case (Hn =:= "cdar") of
                    true -> al_cons("h.car", "h.cdr");
                    false -> nil
                end
            end
        end
    end.

%% Map a binary fixnum, pair, vector, string-byte, or map builtin to its AIR-H opcode.
% -spec xa_air_l_binary_h_op(string()) -> any().
xa_air_l_binary_h_op(Hn) ->
    case (Hn =:= "fx+") of
        true -> "h.fx.add";
        false -> case (Hn =:= "fx*") of
            true -> "h.fx.mul";
            false -> case (Hn =:= "fx/") of
                true -> "h.fx.div";
                false -> case (Hn =:= "fxmod") of
                    true -> "h.fx.mod";
                    false -> case (Hn =:= "fxand") of
                        true -> "h.fx.and";
                        false -> case (Hn =:= "fxor") of
                            true -> "h.fx.or";
                            false -> case (Hn =:= "fxxor") of
                                true -> "h.fx.xor";
                                false -> case (Hn =:= "fxshl") of
                                    true -> "h.fx.shl";
                                    false -> case (Hn =:= "fxshr") of
                                        true -> "h.fx.shr";
                                        false -> case (Hn =:= "cons") of
                                            true -> "h.cons";
                                            false -> case (Hn =:= "mod") of
                                                true -> "h.mod";
                                                false -> case (Hn =:= "vec-ref") of
                                                    true -> "h.vec.ref";
                                                    false -> case ((Hn =:= "char-code-at") orelse (Hn =:= "byte")) of
                                                        true -> "h.str.byte";
                                                        false -> case ((Hn =:= "get") orelse (Hn =:= "map-get")) of
                                                            true -> "h.map.get";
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

%% Map a ternary container update builtin (`vec-set`, `map-put`) to its AIR-H opcode.
xa_air_l_ternary_h_op(Hn) ->
    case (Hn =:= "vec-set") of
        true -> "h.vec.set";
        false -> case (Hn =:= "map-put") of
            true -> "h.map.put";
            false -> nil
        end
    end.

%% Map explicit fused arithmetic and binary16 conversions to their pure boxed entry points.
xa_air_l_w13_fp_builtin(Hn) ->
    case (Hn =:= "f64-fma") of
        true -> [3, 3, "rt_b_f64_fma", nil];
        false -> case (Hn =:= "f32-fma") of
            true -> [3, 3, "rt_b_f32_fma", nil];
            false -> case (Hn =:= "f16-bits->f32") of
                true -> [1, 1, "rt_b_f16_bits_to_f32", nil];
                false -> case (Hn =:= "f32->f16-bits") of
                    true -> [1, 1, "rt_b_f32_to_f16_bits", nil];
                    false -> nil
                end
            end
        end
    end.

%% Returns `(list min-args max-args rt-name cap-or-nil)` for `ext-bytes-*` and `ffi-ext-bytes-wrap` builtins, else nil.
% local
xa_air_l_rt_builtin_eb(Hn) ->
    case (Hn =:= "ffi-ext-bytes-wrap") of
        true -> [1, 1, "rt_ffi_ext_bytes_wrap", "ffi"];
        false -> case (Hn =:= "ext-bytes-from-str") of
            true -> [1, 1, "rt_ext_bytes_from_str", nil];
            false -> case (Hn =:= "ext-bytes-len") of
                true -> [1, 1, "rt_ext_bytes_len", nil];
                false -> case (Hn =:= "ext-bytes-u8-at") of
                    true -> [2, 2, "rt_ext_bytes_u8_at", nil];
                    false -> case (Hn =:= "ext-bytes-u16-at") of
                        true -> [2, 2, "rt_ext_bytes_u16_at", nil];
                        false -> case (Hn =:= "ext-bytes-u32-at") of
                            true -> [2, 2, "rt_ext_bytes_u32_at", nil];
                            false -> case (Hn =:= "ext-bytes-i64-at") of
                                true -> [2, 2, "rt_ext_bytes_i64_at", nil];
                                false -> case (Hn =:= "ext-bytes-u64-at") of
                                    true -> [2, 2, "rt_ext_bytes_u64_at", nil];
                                    false -> case (Hn =:= "ext-bytes-slice") of
                                        true -> [3, 3, "rt_ext_bytes_slice", nil];
                                        false -> case (Hn =:= "ext-bytes-to-str") of
                                            true -> [3, 3, "rt_ext_bytes_to_str", nil];
                                            false -> case (Hn =:= "ext-bytes-crc32c") of
                                                true -> [4, 4, "rt_ext_bytes_crc32c", nil];
                                                false -> case (Hn =:= "ext-bytes-eq") of
                                                    true -> [2, 2, "rt_ext_bytes_eq", nil];
                                                    false -> case (Hn =:= "ext-bytes-eq-str-at") of
                                                        true -> [3, 3, "rt_ext_bytes_eq_str_at", nil];
                                                        false -> case (Hn =:= "ext-bytes-cmp-str-range") of
                                                            true -> [4, 4, "rt_ext_bytes_cmp_str_range", nil];
                                                            false -> case (Hn =:= "ext-bytes-f32-dot-at") of
                                                                true -> [4, 4, "rt_ext_bytes_f32_dot_at", nil];
                                                                false -> case (Hn =:= "ext-bytes-f32-l2-at") of
                                                                    true -> [4, 4, "rt_ext_bytes_f32_l2_at", nil];
                                                                    false -> case (Hn =:= "ext-bytes-f32-dot-batch") of
                                                                        true -> [9, 9, "rt_b_ext_bytes_f32_dot_batch", nil];
                                                                        false -> case (Hn =:= "ext-bytes-f32-certify-slab") of
                                                                            true -> [5, 5, "rt_b_ext_bytes_f32_certify_slab", nil];
                                                                            false -> case (Hn =:= "ext-bytes-f32-beam-search") of
                                                                                true -> [4, 4, "rt_b_ext_bytes_f32_beam_search", nil];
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
    end.

%% Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte `< 109` (`_`..`l`), else nil.
xa_air_l_rt_builtin_lo(Hn) ->
    case (Hn =:= "len") of
        true -> [1, 1, "rt_b_len", nil];
        false -> case (Hn =:= "length") of
            true -> [1, 1, "rt_b_length", nil];
            false -> case (Hn =:= "at") of
                true -> [2, 2, "rt_b_at", nil];
                false -> case (Hn =:= "elt") of
                    true -> [2, 2, "rt_b_elt", nil];
                    false -> case (Hn =:= "append") of
                        true -> [0, -1, "rt_b_append", nil];
                        false -> case (Hn =:= "assoc") of
                            true -> [2, 2, "rt_b_assoc", nil];
                            false -> case (Hn =:= "del") of
                                true -> [2, 2, "rt_b_map_del", nil];
                                false -> case (Hn =:= "has") of
                                    true -> [2, 2, "rt_b_map_has", nil];
                                    false -> case (Hn =:= "apply") of
                                        true -> [2, -1, "rt_b_apply", "dyn"];
                                        false -> case (Hn =:= "funcall") of
                                            true -> [1, -1, "rt_b_funcall", "dyn"];
                                            false -> case (Hn =:= "char-code") of
                                                true -> [1, 1, "rt_b_char_code", nil];
                                                false -> case (Hn =:= "int") of
                                                    true -> [1, 1, "rt_b_int", nil];
                                                    false -> case (Hn =:= "f64") of
                                                        true -> [1, 1, "rt_b_f64", nil];
                                                        false -> case (Hn =:= "f64->int") of
                                                            true -> [1, 1, "rt_b_f64_to_int", nil];
                                                            false -> case (Hn =:= "f64->str") of
                                                                true -> [1, 1, "rt_b_f64_to_str", nil];
                                                                false -> case (Hn =:= "f64+") of
                                                                    true -> [2, 2, "rt_b_f64_add", nil];
                                                                    false -> case (Hn =:= "f64-") of
                                                                        true -> [2, 2, "rt_b_f64_sub", nil];
                                                                        false -> case (Hn =:= "f64*") of
                                                                            true -> [2, 2, "rt_b_f64_mul", nil];
                                                                            false -> case (Hn =:= "f64/") of
                                                                                true -> [2, 2, "rt_b_f64_div", nil];
                                                                                false -> case (Hn =:= "f64sqrt") of
                                                                                    true -> [1, 1, "rt_b_f64_sqrt", nil];
                                                                                    false -> case (Hn =:= "f64-floor") of
                                                                                        true -> [1, 1, "rt_b_f64_floor", nil];
                                                                                        false -> case (Hn =:= "f64-ceil") of
                                                                                            true -> [1, 1, "rt_b_f64_ceil", nil];
                                                                                            false -> case (Hn =:= "f64-trunc") of
                                                                                                true -> [1, 1, "rt_b_f64_trunc", nil];
                                                                                                false -> case (Hn =:= "f64<") of
                                                                                                    true -> [2, 2, "rt_b_f64_lt", nil];
                                                                                                    false -> case (Hn =:= "f64>") of
                                                                                                        true -> [2, 2, "rt_b_f64_gt", nil];
                                                                                                        false -> case (Hn =:= "f64=") of
                                                                                                            true -> [2, 2, "rt_b_f64_eq", nil];
                                                                                                            false -> case (Hn =:= "format-sexp") of
                                                                                                                true -> [1, 1, "rt_b_format_sexp", nil];
                                                                                                                false -> case (Hn =:= "ffi-ptr-add") of
                                                                                                                    true -> [2, 2, "rt_ffi_ptr_add", "ffi"];
                                                                                                                    false -> case (Hn =:= "ffi-read-bytes") of
                                                                                                                        true -> [2, 2, "rt_ffi_read_bytes", "ffi"];
                                                                                                                        false -> case (Hn =:= "ffi-write-bytes") of
                                                                                                                            true -> [3, 3, "rt_ffi_write_bytes", "ffi"];
                                                                                                                            false -> case (Hn =:= "ffi-read-str") of
                                                                                                                                true -> [2, 2, "rt_ffi_read_str", "ffi"];
                                                                                                                                false -> case (Hn =:= "ffi-read-cstr") of
                                                                                                                                    true -> [2, 2, "rt_ffi_read_cstr", "ffi"];
                                                                                                                                    false -> case (Hn =:= "ffi-read-i64") of
                                                                                                                                        true -> [2, 2, "rt_ffi_read_i64", "ffi"];
                                                                                                                                        false -> case (Hn =:= "ffi-read-i64-fx") of
                                                                                                                                            true -> [2, 2, "rt_ffi_read_i64_fx", "ffi"];
                                                                                                                                            false -> case (Hn =:= "ffi-write-i64") of
                                                                                                                                                true -> [3, 3, "rt_ffi_write_i64", "ffi"];
                                                                                                                                                false -> case (Hn =:= "ffi-read-i32") of
                                                                                                                                                    true -> [2, 2, "rt_ffi_read_i32", "ffi"];
                                                                                                                                                    false -> case (Hn =:= "ffi-read-u32") of
                                                                                                                                                        true -> [2, 2, "rt_ffi_read_u32", "ffi"];
                                                                                                                                                        false -> case (Hn =:= "ffi-write-i32") of
                                                                                                                                                            true -> [3, 3, "rt_ffi_write_i32", "ffi"];
                                                                                                                                                            false -> case (Hn =:= "ffi-read-f64") of
                                                                                                                                                                true -> [2, 2, "rt_ffi_read_f64", "ffi"];
                                                                                                                                                                false -> case (Hn =:= "ffi-write-f64") of
                                                                                                                                                                    true -> [3, 3, "rt_ffi_write_f64", "ffi"];
                                                                                                                                                                    false -> case (Hn =:= "ffi-read-f32") of
                                                                                                                                                                        true -> [2, 2, "rt_ffi_read_f32", "ffi"];
                                                                                                                                                                        false -> case (Hn =:= "ffi-write-f32") of
                                                                                                                                                                            true -> [3, 3, "rt_ffi_write_f32", "ffi"];
                                                                                                                                                                            false -> case (Hn =:= "ffi-read-u32-be") of
                                                                                                                                                                                true -> [2, 2, "rt_ffi_read_u32_be", "ffi"];
                                                                                                                                                                                false -> case (Hn =:= "ffi-write-u32-be") of
                                                                                                                                                                                    true -> [3, 3, "rt_ffi_write_u32_be", "ffi"];
                                                                                                                                                                                    false -> case (Hn =:= "ffi-read-u64-be") of
                                                                                                                                                                                        true -> [2, 2, "rt_ffi_read_u64_be", "ffi"];
                                                                                                                                                                                        false -> case (Hn =:= "ffi-write-u64-be") of
                                                                                                                                                                                            true -> [3, 3, "rt_ffi_write_u64_be", "ffi"];
                                                                                                                                                                                            false -> case (Hn =:= "ffi-alloc-buf") of
                                                                                                                                                                                                true -> [1, 1, "rt_ffi_alloc_buf", "ffi"];
                                                                                                                                                                                                false -> case (Hn =:= "ffi-free-buf") of
                                                                                                                                                                                                    true -> [2, 2, "rt_ffi_free_buf", "ffi"];
                                                                                                                                                                                                    false -> case (Hn =:= "ffi-state-get") of
                                                                                                                                                                                                        true -> [0, 0, "rt_ffi_state_get", "ffi"];
                                                                                                                                                                                                        false -> case (Hn =:= "ffi-state-set") of
                                                                                                                                                                                                            true -> [1, 1, "rt_ffi_state_set", "ffi"];
                                                                                                                                                                                                            false -> case (Hn =:= "ffi-handle-new") of
                                                                                                                                                                                                                true -> [1, 1, "rt_ffi_handle_new", "ffi"];
                                                                                                                                                                                                                false -> case (Hn =:= "ffi-handle-get") of
                                                                                                                                                                                                                    true -> [1, 1, "rt_ffi_handle_get", "ffi"];
                                                                                                                                                                                                                    false -> case (Hn =:= "ffi-handle-set") of
                                                                                                                                                                                                                        true -> [2, 2, "rt_ffi_handle_set", "ffi"];
                                                                                                                                                                                                                        false -> case (Hn =:= "ffi-handle-take") of
                                                                                                                                                                                                                            true -> [1, 1, "rt_ffi_handle_take", "ffi"];
                                                                                                                                                                                                                            false -> case (Hn =:= "ffi-handle-put") of
                                                                                                                                                                                                                                true -> [2, 2, "rt_ffi_handle_put", "ffi"];
                                                                                                                                                                                                                                false -> case (Hn =:= "ffi-handle-poison") of
                                                                                                                                                                                                                                    true -> [1, 1, "rt_ffi_handle_poison", "ffi"];
                                                                                                                                                                                                                                    false -> case (Hn =:= "ffi-handle-free") of
                                                                                                                                                                                                                                        true -> [1, 1, "rt_ffi_handle_free", "ffi"];
                                                                                                                                                                                                                                        false -> case (Hn =:= "ffi-handle-valid-p") of
                                                                                                                                                                                                                                            true -> [1, 1, "rt_ffi_handle_valid_p", "ffi"];
                                                                                                                                                                                                                                            false -> case (Hn =:= "ffi-secret-alloc") of
                                                                                                                                                                                                                                                true -> [1, 1, "rt_ffi_secret_alloc", "ffi"];
                                                                                                                                                                                                                                                false -> case (Hn =:= "ffi-zeroize!") of
                                                                                                                                                                                                                                                    true -> [2, 2, "rt_ffi_zeroize", "ffi"];
                                                                                                                                                                                                                                                    false -> case (Hn =:= "ffi-read-u8") of
                                                                                                                                                                                                                                                        true -> [2, 2, "rt_ffi_read_u8", "ffi"];
                                                                                                                                                                                                                                                        false -> case (Hn =:= "ffi-write-u8") of
                                                                                                                                                                                                                                                            true -> [3, 3, "rt_ffi_write_u8", "ffi"];
                                                                                                                                                                                                                                                            false -> case (Hn =:= "ffi-memcpy") of
                                                                                                                                                                                                                                                                true -> [3, 3, "rt_ffi_memcpy", "ffi"];
                                                                                                                                                                                                                                                                false -> case (Hn =:= "ffi-memset") of
                                                                                                                                                                                                                                                                    true -> [3, 3, "rt_ffi_memset", "ffi"];
                                                                                                                                                                                                                                                                    false -> case (Hn =:= "ffi-find-json-special") of
                                                                                                                                                                                                                                                                        true -> [3, 3, "rt_ffi_find_json_special", "ffi"];
                                                                                                                                                                                                                                                                        false -> case (Hn =:= "ffi-skip-json-ws") of
                                                                                                                                                                                                                                                                            true -> [3, 3, "rt_ffi_skip_json_ws", "ffi"];
                                                                                                                                                                                                                                                                            false -> case (Hn =:= "ffi-span-eq") of
                                                                                                                                                                                                                                                                                true -> [3, 3, "rt_ffi_span_eq", "ffi"];
                                                                                                                                                                                                                                                                                false -> case (Hn =:= "ffi-copy-at") of
                                                                                                                                                                                                                                                                                    true -> [5, 5, "rt_ffi_copy_at", "ffi"];
                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "ffi-scan-copy-json-str") of
                                                                                                                                                                                                                                                                                        true -> [6, 6, "rt_ffi_scan_copy_json_str", "ffi"];
                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "ffi-parse-i64-to") of
                                                                                                                                                                                                                                                                                            true -> [5, 5, "rt_ffi_parse_i64_to", "ffi"];
                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "ffi-parse-f64-to") of
                                                                                                                                                                                                                                                                                                true -> [5, 5, "rt_ffi_parse_f64_to", "ffi"];
                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "ffi-memeq") of
                                                                                                                                                                                                                                                                                                    true -> [5, 5, "rt_ffi_memeq", "ffi"];
                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "ffi-read-leb128-to") of
                                                                                                                                                                                                                                                                                                        true -> [5, 5, "rt_ffi_read_leb128_to", "ffi"];
                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "ffi-read-zigzag-to") of
                                                                                                                                                                                                                                                                                                            true -> [5, 5, "rt_ffi_read_zigzag_to", "ffi"];
                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "ffi-read-zigzag-array") of
                                                                                                                                                                                                                                                                                                                true -> [5, 5, "rt_ffi_read_zigzag_array", "ffi"];
                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "ffi-write-leb128") of
                                                                                                                                                                                                                                                                                                                    true -> [4, 4, "rt_ffi_write_leb128", "ffi"];
                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "ffi-write-zigzag") of
                                                                                                                                                                                                                                                                                                                        true -> [4, 4, "rt_ffi_write_zigzag", "ffi"];
                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "ffi-write-i64-dec") of
                                                                                                                                                                                                                                                                                                                            true -> [4, 4, "rt_ffi_write_i64_dec", "ffi"];
                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "ffi-write-zigzag-from") of
                                                                                                                                                                                                                                                                                                                                true -> [5, 5, "rt_ffi_write_zigzag_from", "ffi"];
                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "ffi-write-zigzag-array") of
                                                                                                                                                                                                                                                                                                                                    true -> [5, 5, "rt_ffi_write_zigzag_array", "ffi"];
                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "ffi-read-f64-vec") of
                                                                                                                                                                                                                                                                                                                                        true -> [2, 2, "rt_ffi_read_f64_vec", "ffi"];
                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "ffi-read-f64-vec-into!") of
                                                                                                                                                                                                                                                                                                                                            true -> [3, 3, "rt_ffi_read_f64_vec_into", "ffi"];
                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "ffi-write-f64-vec") of
                                                                                                                                                                                                                                                                                                                                                true -> [3, 3, "rt_ffi_write_f64_vec", "ffi"];
                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "ffi-read-i64-vec") of
                                                                                                                                                                                                                                                                                                                                                    true -> [2, 2, "rt_ffi_read_i64_vec", "ffi"];
                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "ffi-write-i64-vec") of
                                                                                                                                                                                                                                                                                                                                                        true -> [3, 3, "rt_ffi_write_i64_vec", "ffi"];
                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "ffi-f64-dot-ptr") of
                                                                                                                                                                                                                                                                                                                                                            true -> [3, 3, "rt_ffi_f64_dot_ptr", "ffi"];
                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "ffi-f64-dot-norm-ptr") of
                                                                                                                                                                                                                                                                                                                                                                true -> [3, 3, "rt_ffi_f64_dot_norm_ptr", "ffi"];
                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "cli-args") of
                                                                                                                                                                                                                                                                                                                                                                    true -> [0, 0, "rt_b_cli_args", "io"];
                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "append-file") of
                                                                                                                                                                                                                                                                                                                                                                        true -> [2, 2, "rt_b_append_file", "fs-rw"];
                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "fd-open") of
                                                                                                                                                                                                                                                                                                                                                                            true -> [3, 3, "rt_b_fd_open", "fs-rw"];
                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "fd-close") of
                                                                                                                                                                                                                                                                                                                                                                                true -> [1, 1, "rt_b_fd_close", "fs-rw"];
                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "fd-size") of
                                                                                                                                                                                                                                                                                                                                                                                    true -> [1, 1, "rt_b_fd_size", "fs-ro"];
                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "fd-pread") of
                                                                                                                                                                                                                                                                                                                                                                                        true -> [3, 3, "rt_b_fd_pread", "fs-ro"];
                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "fd-pwrite") of
                                                                                                                                                                                                                                                                                                                                                                                            true -> [3, 3, "rt_b_fd_pwrite", "fs-rw"];
                                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "fd-write-append") of
                                                                                                                                                                                                                                                                                                                                                                                                true -> [2, 2, "rt_b_fd_write_append", "fs-rw"];
                                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "fd-pread-u8") of
                                                                                                                                                                                                                                                                                                                                                                                                    true -> [3, 3, "rt_b_fd_pread_u8", "fs-ro"];
                                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "fd-pwrite-u8") of
                                                                                                                                                                                                                                                                                                                                                                                                        true -> [5, 5, "rt_b_fd_pwrite_u8", "fs-rw"];
                                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "fd-pwrite-u8-slice") of
                                                                                                                                                                                                                                                                                                                                                                                                            true -> [5, 5, "rt_b_fd_pwrite_u8", "fs-rw"];
                                                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "crc32c-u8-vec") of
                                                                                                                                                                                                                                                                                                                                                                                                                true -> [4, 4, "rt_b_crc32c_u8_vec", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "crc32c-str") of
                                                                                                                                                                                                                                                                                                                                                                                                                    true -> [4, 4, "rt_b_crc32c_str", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "crc32-ieee-u8-vec") of
                                                                                                                                                                                                                                                                                                                                                                                                                        true -> [4, 4, "rt_b_crc32_ieee_u8_vec", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "crc32-ieee-str") of
                                                                                                                                                                                                                                                                                                                                                                                                                            true -> [4, 4, "rt_b_crc32_ieee_str", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "adler32-update") of
                                                                                                                                                                                                                                                                                                                                                                                                                                true -> [4, 4, "rt_b_adler32_update", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "adler32-combine") of
                                                                                                                                                                                                                                                                                                                                                                                                                                    true -> [3, 3, "rt_b_adler32_combine", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "fd-fdatasync") of
                                                                                                                                                                                                                                                                                                                                                                                                                                        true -> [1, 1, "rt_b_fd_fdatasync", "fs-rw"];
                                                                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "fd-ftruncate") of
                                                                                                                                                                                                                                                                                                                                                                                                                                            true -> [2, 2, "rt_b_fd_ftruncate", "fs-rw"];
                                                                                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "fd-fallocate") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                true -> [3, 3, "rt_b_fd_fallocate", "fs-rw"];
                                                                                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "fd-fallocate-keep-size") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                    true -> [3, 3, "rt_b_fd_fallocate_keep_size", "fs-rw"];
                                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "fd-fsync-dir") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                        true -> [1, 1, "rt_b_fd_fsync_dir", "fs-rw"];
                                                                                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "fd-flock") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                            true -> [2, 2, "rt_b_fd_flock", "fs-rw"];
                                                                                                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "fd-mmap-ro") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                true -> [3, 3, "rt_b_fd_mmap_ro", "fs-ro"];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "fd-munmap") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    true -> [1, 1, "rt_b_fd_munmap", "fs-ro"];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "fd-mmap-len") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true -> [1, 1, "rt_b_fd_mmap_len", "fs-ro"];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "fd-mmap-read-u8") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            true -> [3, 3, "rt_b_fd_mmap_read_u8", "fs-ro"];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "fd-mmap-read-i64") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true -> [2, 2, "rt_b_fd_mmap_read_i64", "fs-ro"];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "fd-mmap-read-i64-vec") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    true -> [3, 3, "rt_b_fd_mmap_read_i64_vec", "fs-ro"];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "fd-mmap-read-f64-vec") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true -> [3, 3, "rt_b_fd_mmap_read_f64_vec", "fs-ro"];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "fd-mmap-read-i32-vec") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            true -> [3, 3, "rt_b_fd_mmap_read_i32_vec", "fs-ro"];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "fd-mmap-read-f32-vec") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true -> [3, 3, "rt_b_fd_mmap_read_f32_vec", "fs-ro"];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "bytes-crc32c") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    true -> [3, 3, "rt_b_bytes_crc32c", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "bytes-to-i64-vec") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true -> [3, 3, "rt_b_bytes_to_i64_vec", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "bytes-to-f64-vec") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            true -> [3, 3, "rt_b_bytes_to_f64_vec", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "bytes-to-i32-vec") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true -> [3, 3, "rt_b_bytes_to_i32_vec", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "bytes-to-f32-vec") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    true -> [3, 3, "rt_b_bytes_to_f32_vec", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "bytes-from-tvec") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true -> [3, 3, "rt_b_bytes_from_tvec", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "i32-vec-filter-range") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            true -> [5, 5, "rt_b_i32_vec_filter_range", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "f64-vec-filter-sel") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true -> [5, 5, "rt_b_f64_vec_filter_sel", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "i32-vec-hist") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    true -> [4, 4, "rt_b_i32_vec_hist", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "f64-vec-scatter-add") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true -> [5, 5, "rt_b_f64_vec_scatter_add", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "i64-vec-radix-part8") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            true -> [4, 4, "rt_b_i64_vec_radix_part8", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "i32-vec-pack-cond") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true -> [7, 7, "rt_b_i32_vec_pack_cond", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "i64-vec-count-distinct-sel") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    true -> [2, 2, "rt_b_i64_vec_count_distinct_sel", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "i64-vec-hash-sum") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true -> [4, 4, "rt_b_i64_vec_hash_sum", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "f64-vec-mul-add1") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            true -> [3, 3, "rt_b_f64_vec_mul_add1", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "f64-vec-scatter-add2") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true -> [6, 6, "rt_b_f64_vec_scatter_add2", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "i32-vec-filter-sel") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    true -> [4, 4, "rt_b_i32_vec_filter_sel", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "f64-vec-dot-sel") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true -> [3, 3, "rt_b_f64_vec_dot_sel", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "i32-vec-mask-range") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            true -> [5, 5, "rt_b_i32_vec_mask_range", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "f64-vec-mask-filter") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true -> [6, 6, "rt_b_f64_vec_mask_filter", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "f64-vec-mask-dot") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    true -> [4, 4, "rt_b_f64_vec_mask_dot", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "__xa_b_f64") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true -> [1, 1, "rt_b_f64", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "__xa_slice_chk") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            true -> [3, 3, "rt_slice_chk", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            false -> case (Hn =:= "__xa_str_range_to_str") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true -> [3, 3, "rt_str_range_to_str", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                false -> case (Hn =:= "__xa_str_range_to_sym") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    true -> [3, 3, "rt_str_range_to_sym", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> case (Hn =:= "__xa_map_get_str_range") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true -> [4, 4, "rt_map_get_str_range", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        false -> case (Hn =:= "__xa_str_range_eq") of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            true -> [4, 4, "rt_str_range_eq", nil];
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            false -> case xa_air_l_rt_builtin_eb(Hn) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    xa_air_l_w13_fp_builtin(Hn)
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

%% Returns `(list min-args max-args rt-name cap-or-nil)` for `mut-bytes-*` builtins, else nil.
% local
xa_air_l_rt_builtin_mb(Hn) ->
    case (Hn =:= "mut-bytes-len") of
        true -> [1, 1, "rt_mut_bytes_len", nil];
        false -> case (Hn =:= "mut-bytes-u8-at") of
            true -> [2, 2, "rt_mut_bytes_u8_at", nil];
            false -> case (Hn =:= "mut-bytes-u16-at") of
                true -> [2, 2, "rt_mut_bytes_u16_at", nil];
                false -> case (Hn =:= "mut-bytes-u32-at") of
                    true -> [2, 2, "rt_mut_bytes_u32_at", nil];
                    false -> case (Hn =:= "mut-bytes-i64-at") of
                        true -> [2, 2, "rt_mut_bytes_i64_at", nil];
                        false -> case (Hn =:= "mut-bytes-set-u8!") of
                            true -> [3, 3, "rt_mut_bytes_set_u8", nil];
                            false -> case (Hn =:= "mut-bytes-set-u16!") of
                                true -> [3, 3, "rt_mut_bytes_set_u16", nil];
                                false -> case (Hn =:= "mut-bytes-set-u32!") of
                                    true -> [3, 3, "rt_mut_bytes_set_u32", nil];
                                    false -> case (Hn =:= "mut-bytes-set-i64!") of
                                        true -> [3, 3, "rt_mut_bytes_set_i64", nil];
                                        false -> case (Hn =:= "mut-bytes-fill!") of
                                            true -> [4, 4, "rt_mut_bytes_fill", nil];
                                            false -> case (Hn =:= "mut-bytes-copy-from!") of
                                                true -> [5, 5, "rt_mut_bytes_copy_from", nil];
                                                false -> case (Hn =:= "mut-bytes-swizzle4!") of
                                                    true -> [6, 6, "rt_mut_bytes_swizzle4", nil];
                                                    false -> case (Hn =:= "mut-bytes-color-conv!") of
                                                        true -> [9, 9, "rt_mut_bytes_color_conv", nil];
                                                        false -> case (Hn =:= "mut-bytes-png-unfilter-row!") of
                                                            true -> [9, 9, "rt_mut_bytes_png_unfilter", nil];
                                                            false -> case (Hn =:= "mut-bytes-yuv420-to-rgba!") of
                                                                true -> [9, 9, "rt_mut_bytes_yuv420_to_rgba", nil];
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
    end.

%% Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte in `109..114` (`m`..`r`), else nil.
xa_air_l_rt_builtin_mid(Hn) ->
    case al_truthy(string_eq_at(Hn, 0, "mut-bytes-")) of
        true -> xa_air_l_rt_builtin_mb(Hn);
        false -> case (Hn =:= "nth") of
            true -> [2, 2, "rt_b_nth", nil];
            false -> case (Hn =:= "put") of
                true -> [3, 3, "rt_b_put", nil];
                false -> case (Hn =:= "reverse") of
                    true -> [1, 1, "rt_b_reverse", nil];
                    false -> case (Hn =:= "member") of
                        true -> [2, 2, "rt_b_member", nil];
                        false -> case (Hn =:= "make-map") of
                            true -> [0, 0, "rt_b_make_map", nil];
                            false -> case (Hn =:= "map-has") of
                                true -> [2, 2, "rt_b_map_has", nil];
                                false -> case (Hn =:= "map-del") of
                                    true -> [2, 2, "rt_b_map_del", nil];
                                    false -> case (Hn =:= "map-len") of
                                        true -> [1, 1, "rt_b_map_len", nil];
                                        false -> case (Hn =:= "map-keys") of
                                            true -> [1, 1, "rt_b_map_keys", nil];
                                            false -> case (Hn =:= "map-from-pairs") of
                                                true -> [1, 1, "rt_b_map_from_pairs", nil];
                                                false -> case (Hn =:= "map-merge") of
                                                    true -> [2, 2, "rt_b_map_merge", nil];
                                                    false -> case (Hn =:= "map-fold") of
                                                        true -> [3, 3, "rt_b_map_fold", nil];
                                                        false -> case (Hn =:= "number-to-string") of
                                                            true -> [1, 1, "rt_b_number_to_string", nil];
                                                            false -> case (Hn =:= "numberp") of
                                                                true -> [1, 1, "rt_b_numberp", nil];
                                                                false -> case (Hn =:= "parse-lisp") of
                                                                    true -> [1, 1, "rt_b_parse_lisp", nil];
                                                                    false -> case (Hn =:= "print") of
                                                                        true -> [0, -1, "rt_b_print", "io"];
                                                                        false -> case (Hn =:= "print-err") of
                                                                            true -> [0, -1, "rt_b_print_err", "io"];
                                                                            false -> case (Hn =:= "read-line") of
                                                                                true -> [0, 0, "rt_b_read_line", "io"];
                                                                                false -> case (Hn =:= "proc-spawn") of
                                                                                    true -> [1, 1, "rt_b_proc_spawn", "exec"];
                                                                                    false -> case (Hn =:= "proc-write") of
                                                                                        true -> [2, 2, "rt_b_proc_write", "exec"];
                                                                                        false -> case (Hn =:= "proc-read-line") of
                                                                                            true -> [1, 1, "rt_b_proc_read_line", "exec"];
                                                                                            false -> case (Hn =:= "proc-wait") of
                                                                                                true -> [1, 1, "rt_b_proc_wait", "exec"];
                                                                                                false -> case (Hn =:= "read-file") of
                                                                                                    true -> [1, 1, "rt_b_read_file", "fs-ro"];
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
    end.

%% Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte `>= 115` (`s`..`z`), else nil.
xa_air_l_rt_builtin_hi(Hn) ->
    case (Hn =:= "str") of
        true -> [1, 1, "rt_b_str", nil];
        false -> case (Hn =:= "sym") of
            true -> [1, 1, "rt_b_sym", nil];
            false -> case ((Hn =:= "sub") orelse (Hn =:= "substring")) of
                true -> [3, 3, "rt_b_substring", nil];
                false -> case (Hn =:= "symbol-to-string") of
                    true -> [1, 1, "rt_b_symbol_to_string", nil];
                    false -> case (Hn =:= "string-downcase") of
                        true -> [1, 1, "rt_b_string_downcase", nil];
                        false -> case (Hn =:= "string-to-symbol") of
                            true -> [1, 1, "rt_b_string_to_symbol", nil];
                            false -> case (Hn =:= "string-to-number") of
                                true -> [1, 1, "rt_b_string_to_number", nil];
                                false -> case (Hn =:= "string-ref") of
                                    true -> [2, 2, "rt_b_string_ref", nil];
                                    false -> case (Hn =:= "string-find") of
                                        true -> [3, 3, "rt_b_string_find", nil];
                                        false -> case (Hn =:= "string-eq-at") of
                                            true -> [3, 3, "rt_b_string_eq_at", nil];
                                            false -> case (Hn =:= "string-join") of
                                                true -> [2, 2, "rt_b_string_join", nil];
                                                false -> case (Hn =:= "sha256") of
                                                    true -> [1, 1, "rt_b_sha256", nil];
                                                    false -> case (Hn =:= "sys-argv") of
                                                        true -> [0, 0, "rt_b_sys_argv", "io"];
                                                        false -> case (Hn =:= "sys-time-ns") of
                                                            true -> [0, 0, "rt_b_sys_time_ns", "io"];
                                                            false -> case (Hn =:= "sys-wall-seconds") of
                                                                true -> [0, 0, "rt_b_sys_wall_seconds", "io"];
                                                                false -> case (Hn =:= "sys-random-bytes") of
                                                                    true -> [1, 1, "rt_b_sys_random_bytes", "fs-ro"];
                                                                    false -> case (Hn =:= "secret-slot-random") of
                                                                        true -> [1, 1, "rt_b_secret_slot_random", "fs-ro"];
                                                                        false -> case (Hn =:= "secret-slot-from-ffi") of
                                                                            true -> [2, 2, "rt_b_secret_slot_from_ffi", "ffi"];
                                                                            false -> case (Hn =:= "sys-fd-read-ptr") of
                                                                                true -> [3, 3, "rt_b_sys_fd_read_ptr", "io+ffi"];
                                                                                false -> case (Hn =:= "sys-fd-read-exact-ptr") of
                                                                                    true -> [3, 3, "rt_b_sys_fd_read_exact_ptr", "io+ffi"];
                                                                                    false -> case (Hn =:= "sys-fd-write-ptr") of
                                                                                        true -> [3, 3, "rt_b_sys_fd_write_ptr", "io+ffi"];
                                                                                        false -> case (Hn =:= "sys-fd-read-bytes") of
                                                                                            true -> [2, 2, "rt_b_sys_fd_read_bytes", "io+fs-ro"];
                                                                                            false -> case (Hn =:= "sys-fd-write-bytes") of
                                                                                                true -> [4, 4, "rt_b_sys_fd_write_bytes", "io+fs-rw"];
                                                                                                false -> case (Hn =:= "write-file") of
                                                                                                    true -> [2, 2, "rt_b_write_file", "fs-rw"];
                                                                                                    false -> case (Hn =:= "write-stdout") of
                                                                                                        true -> [1, 1, "rt_b_write_stdout", "io"];
                                                                                                        false -> case (Hn =:= "xa-try") of
                                                                                                            true -> [1, 1, "rt_b_xa_try", "try"];
                                                                                                            false -> case (Hn =:= "uring-probe") of
                                                                                                                true -> [0, 0, "rt_b_uring_probe", "fs-ro"];
                                                                                                                false -> case (Hn =:= "uring-batch-pwrite-sync") of
                                                                                                                    true -> [4, 4, "rt_b_uring_batch_pwrite_sync", "fs-rw"];
                                                                                                                    false -> case (Hn =:= "uring-batch-pread-u8") of
                                                                                                                        true -> [3, 3, "rt_b_uring_batch_pread_u8", "fs-ro"];
                                                                                                                        false -> case (Hn =:= "uring-open") of
                                                                                                                            true -> [1, 1, "rt_b_uring_open", "fs-ro"];
                                                                                                                            false -> case (Hn =:= "uring-close") of
                                                                                                                                true -> [1, 1, "rt_b_uring_close", "fs-ro"];
                                                                                                                                false -> case (Hn =:= "uring-ring-pwrite-sync") of
                                                                                                                                    true -> [5, 5, "rt_b_uring_ring_pwrite_sync", "fs-rw"];
                                                                                                                                    false -> case (Hn =:= "uring-ring-pread-u8") of
                                                                                                                                        true -> [4, 4, "rt_b_uring_ring_pread_u8", "fs-ro"];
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
                            end
                        end
                    end
                end
            end
        end
    end.

%% Returns `(list min-args max-args rt-name cap-or-nil)` or nil, dispatched by first character before general fallback.
xa_air_l_rt_builtin(Hn) ->
    C0 = case (is_list(Hn) andalso (al_len(Hn) > 0)) of
        true -> al_at(Hn, 0);
        false -> 0
    end,
    Hit = case (C0 < 109) of
        true -> xa_air_l_rt_builtin_lo(Hn);
        false -> case (C0 < 115) of
            true -> xa_air_l_rt_builtin_mid(Hn);
            false -> xa_air_l_rt_builtin_hi(Hn)
        end
    end,
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> Hit;
        false ->
            Bi = xa_builtin_info(Hn),
            case (Bi =:= nil orelse Bi =:= []) of
                true -> nil;
                false ->
                    Ar = al_nth(0, Bi),
                    Rt = al_nth(1, Bi),
                    Rng = xa_builtin_arity_range(Hn, Ar),
                    Cap = xa_op_required_cap(Hn),
                    [al_car(Rng), al_cdr(Rng), Rt, Cap]
            end
    end.

%% Left-fold a variadic arithmetic operator over evaluated SSA operands using binary AIR-H instructions.
xa_air_l_fold_binop_loop(Op, Acc, Vnames, St) ->
    case (Vnames =:= nil orelse Vnames =:= []) of
        true -> al_cons(Acc, St);
        false ->
            R = xa_air_l_emit1("v", "val", Op, [[var, Acc], [var, al_car(Vnames)]], St),
            xa_air_l_fold_binop_loop(Op, al_car(R), al_cdr(Vnames), al_cdr(R))
    end.

%% Fold the third and later operands of a direct +, - or * call, tagging each step `(attr vfold t)` so its cold path
%% (rt_add2_fold / rt_sub2_fold / rt_mul2_fold) raises alien-eval's f64-fold diagnostic for a non-f64 operand.
xa_air_l_fold_arith_loop(Op, Acc, Vnames, St) ->
    case (Vnames =:= nil orelse Vnames =:= []) of
        true -> al_cons(Acc, St);
        false ->
            R = xa_air_l_emit1_attrs("v", "val", Op, [[var, Acc], [var, al_car(Vnames)]], [["vfold", true]], St),
            xa_air_l_fold_arith_loop(Op, al_car(R), al_cdr(Vnames), al_cdr(R))
    end.

%% Left-fold a direct 2+ operand +, - or *: the first binary step is a plain AIR-H op (so (+ 1.5 2) still raises
%% "Expected integer") and every later step continues the fold through xa-air-l-fold-arith-loop.
xa_air_l_fold_arith(Op, Vnames, St) ->
    R = xa_air_l_emit1("v", "val", Op, [[var, al_car(Vnames)], [var, al_car(al_cdr(Vnames))]], St),
    xa_air_l_fold_arith_loop(Op, al_car(R), al_cdr(al_cdr(Vnames)), al_cdr(R)).

%% Right-fold reversed evaluated element SSA values into a linked list via `h.cons` instructions.
xa_air_l_build_list_loop(RevVs, TailV, St) ->
    case (RevVs =:= nil orelse RevVs =:= []) of
        true -> al_cons(TailV, St);
        false ->
            R = xa_air_l_emit1("p", "val", "h.cons", [[var, al_car(RevVs)], [var, TailV]], St),
            xa_air_l_build_list_loop(al_cdr(RevVs), al_car(R), al_cdr(R))
    end.

%% Sequentially insert evaluated key/value SSA pairs into a map via `h.map.put` instructions.
xa_air_l_build_map_loop(Vs, CurM, St) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_cons(CurM, St);
        false ->
            K = al_car(Vs),
            V = al_nth(1, Vs),
            R = xa_air_l_emit1("m", "val", "h.map.put", [[var, CurM], [var, K], [var, V]], St),
            xa_air_l_build_map_loop(al_cdr(al_cdr(Vs)), al_car(R), al_cdr(R))
    end.

%% Validate parallel `let` bindings for syntactic well-formedness and duplicate variable names.
xa_air_l_check_let_binds(Bs, Seen) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> xa_air_ok(true);
        false ->
            Bn = xa_air_l_let_bind_name(al_car(Bs)),
            case (Bn =:= nil orelse Bn =:= []) of
                true -> xa_air_err("air-lower: malformed let binding");
                false ->
                    Nm = al_car(Bn),
                    case al_truthy(xa_sb_has_p(Nm, Seen)) of
                        true -> xa_air_err(("air-lower: duplicate let binding " ++ Nm));
                        false -> xa_air_l_check_let_binds(al_cdr(Bs), xa_sb_put(Nm, true, Seen))
                    end
            end
    end.

%% Validate `mv-let`/`bind` target variable symbols, rejecting non-symbols and duplicates.
xa_air_l_check_mv_vars(Vars, Seen) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> xa_air_ok(true);
        false ->
            V = al_car(Vars),
            case (not is_atom(V)) of
                true -> xa_air_err("air-lower: mv-let/bind target must be symbol");
                false ->
                    Nm = xa_air_l_var_sym_str(V),
                    case (Nm =:= nil orelse Nm =:= []) of
                        true -> xa_air_err("air-lower: invalid mv-let/bind variable");
                        false -> case al_truthy(xa_sb_has_p(Nm, Seen)) of
                            true -> xa_air_err(("air-lower: duplicate mv-let/bind variable " ++ Nm));
                            false -> xa_air_l_check_mv_vars(al_cdr(Vars), xa_sb_put(Nm, true, Seen))
                        end
                    end
            end
    end.

%% Resolve an environment entry to its current SSA variable name, dereferencing `(mut key)` slots via state.
xa_air_l_lookup_var(Vh, St) ->
    case ((is_list(Vh) andalso Vh =/= []) andalso (al_car(Vh) =:= mut)) of
        true -> xa_sb_get_val(al_nth(1, Vh), xa_air_l_st_mutvals(St));
        false -> Vh
    end.

%% Bind a lexical variable in the environment, allocating a threaded `(mut key)` slot when the name is
%% mutated by `__xa_setq`.
xa_air_l_bind_lex(Nm, SsaVar, Env, St0) ->
    StD = case al_null(xa_air_l_st_dbg(St0)) of
        true -> St0;
        false -> xa_dws_l_record_local(St0, Nm, SsaVar)
    end,
    St = case al_null(xa_air_l_st_fbip(StD)) of
        true -> StD;
        false -> xa_air_l_uniq_bind(StD, Nm, SsaVar)
    end,
    Sq = xa_air_l_st_setqnames(St),
    case ((Sq =:= nil orelse Sq =:= []) orelse al_null(xa_sb_has_p(Nm, Sq))) of
        true -> al_cons(xa_sb_put(Nm, SsaVar, Env), St);
        false ->
            Mid = xa_air_l_st_mutid(St),
            Mkey = (Nm ++ ("@" ++ al_str(Mid))),
            Nenv = xa_sb_put(Nm, [mut, Mkey], Env),
            St1 = xa_air_l_st_set_mut(
                St,
                xa_append_fast(xa_air_l_st_mutkeys(St), [Mkey]),
                xa_sb_put(Mkey, SsaVar, xa_air_l_st_mutvals(St)),
                al_wrap((Mid + 1))
            ),
            al_cons(Nenv, St1)
    end.

%% Commit all evaluated parallel `let` bindings into the lexical environment and mutable-variable state.
xa_air_l_bind_parallel_env_st(Pairs, Env, St) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> al_cons(Env, St);
        false ->
            P = al_car(Pairs),
            Br = xa_air_l_bind_lex(al_car(P), al_cdr(P), Env, St),
            xa_air_l_bind_parallel_env_st(al_cdr(Pairs), al_car(Br), al_cdr(Br))
    end.

%% Bind `mv-let`/`bind` target variables to produced SSA values, threading mutable slots for `setq`-assigned names.
xa_air_l_bind_mv_env_st(Vars, Vnames, Env, St) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> al_cons(Env, St);
        false ->
            Nm = xa_air_l_var_sym_str(al_car(Vars)),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xa_air_l_bind_mv_env_st(al_cdr(Vars), al_cdr(Vnames), Env, St);
                false ->
                    Br = xa_air_l_bind_lex(Nm, al_car(Vnames), Env, St),
                    xa_air_l_bind_mv_env_st(al_cdr(Vars), al_cdr(Vnames), al_car(Br), al_cdr(Br))
            end
    end.

%% Bind a list of `(name . ssa-var)` pairs directly into an immutable lexical environment.
xa_air_l_bind_parallel_env(Pairs, Env) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Env;
        false ->
            P = al_car(Pairs),
            xa_air_l_bind_parallel_env(al_cdr(Pairs), xa_sb_put(al_car(P), al_cdr(P), Env))
    end.

%% Bind target variable symbols to SSA value names directly into an immutable lexical environment.
xa_air_l_bind_mv_env(Vars, Vnames, Env) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Env;
        false ->
            Nm = xa_air_l_var_sym_str(al_car(Vars)),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xa_air_l_bind_mv_env(al_cdr(Vars), al_cdr(Vnames), Env);
                false -> xa_air_l_bind_mv_env(al_cdr(Vars), al_cdr(Vnames), xa_sb_put(Nm, al_car(Vnames), Env))
            end
    end.

%% Collect `(var <ssa>)` branch arguments for an ordered list of active mutable-variable keys.
xa_air_l_mut_blk_args_keys(Mkeys, Mvals, Acc) ->
    case (Mkeys =:= nil orelse Mkeys =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Mv = xa_sb_get_val(al_car(Mkeys), Mvals),
            xa_air_l_mut_blk_args_keys(
                al_cdr(Mkeys),
                Mvals,
                al_cons([
                    var,
                    case (Mv =:= nil orelse Mv =:= []) of
                        true -> "";
                        false -> Mv
                    end
                ], Acc)
            )
    end.

%% Collect implicit branch arguments for all currently active mutable variables in state.
xa_air_l_mut_blk_args(St) ->
    Mkeys = xa_air_l_st_mutkeys(St),
    case (Mkeys =:= nil orelse Mkeys =:= []) of
        true -> nil;
        false -> xa_air_l_mut_blk_args_keys(Mkeys, xa_air_l_st_mutvals(St), nil)
    end.

%% Rebind active mutable-variable keys to the fresh SSA block parameters of a newly opened block.
xa_air_l_put_mut_params(Mkeys, Mpnames, Mvals) ->
    case ((Mkeys =:= nil orelse Mkeys =:= []) orelse (Mpnames =:= nil orelse Mpnames =:= [])) of
        true -> Mvals;
        false ->
            xa_air_l_put_mut_params(
                al_cdr(Mkeys),
                al_cdr(Mpnames),
                xa_sb_put(al_car(Mkeys), al_car(Mpnames), Mvals)
            )
    end.

%% Open a basic block and append fresh SSA block parameters for all active mutable variables.
xa_air_l_open_blk_mut(Bname, Bparams, Battrs, St) ->
    Mkeys = xa_air_l_st_mutkeys(St),
    case (Mkeys =:= nil orelse Mkeys =:= []) of
        true -> xa_air_l_open_blk(Bname, Bparams, Battrs, St);
        false ->
            Vr = xa_air_l_fresh_vals_loop("mv_", xa_list_len(Mkeys), St, nil),
            Mpnames = al_car(Vr),
            St1 = al_cdr(Vr),
            Mparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(Mpnames, nil), nil),
            Nmvals = xa_air_l_put_mut_params(Mkeys, Mpnames, xa_air_l_st_mutvals(St1)),
            St2 = xa_air_l_st_set_mut(St1, Mkeys, Nmvals, xa_air_l_st_mutid(St1)),
            xa_air_l_open_blk(Bname, xa_append_fast(Bparams, Mparams), Battrs, St2)
    end.

%% Build an unconditional `jump` terminator forwarding explicit arguments plus all active
%% mutable-variable SSA values.
xa_air_l_jump_term(Target, ArgVars, St) ->
    Vargs = xa_air_l_map_vars(ArgVars, nil),
    Margs = xa_air_l_mut_blk_args(St),
    xa_air_mk_term(
        "jump",
        [
            [
                'blk-ref',
                Target,
                case (Margs =:= nil orelse Margs =:= []) of
                    true -> Vargs;
                    false -> xa_append_fast(Vargs, Margs)
                end
            ]
        ],
        nil,
        nil
    ).

%% Build a conditional `br` terminator forwarding all active mutable-variable SSA values along both branches.
xa_air_l_br_term(Cvar, TBlk, FBlk, St) ->
    Margs = xa_air_l_mut_blk_args(St),
    xa_air_mk_term("br", [[var, Cvar], ['blk-ref', TBlk, Margs], ['blk-ref', FBlk, Margs]], nil, nil).

%% Carry a known-struct proof (see `xa-air-l-sacc-note`) from SSA value `v` to its refinement `nv`.
xa_air_l_sacc_copy(V, Nv, St) ->
    Km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(St), 2),
    Hit = case (Km =:= nil orelse Km =:= []) of
        true -> nil;
        false -> xa_sb_get_val(xa_air_l_sacc_key(V), Km)
    end,
    case (is_list(Hit) andalso Hit =/= []) of
        true -> xa_air_l_st_set_fbip_at(St, 2, xa_sb_put(xa_air_l_sacc_key(Nv), Hit, Km));
        false -> St
    end.

%% Emit an `h.refine` flow-sensitive type narrowing instruction at a branch target and rebind the refined variable
%% (the fixnum kind is the bare `fix` fact; every other predicate kind is a `(kind K)` fact). The refinement is the same
%% object, so it inherits the variable's ownership and known-struct facts (`xa-air-l-s1-km-copy`): a raw f64/i64 struct
%% parameter its own body-wrapping guard refines keeps its unchecked, unboxed field reads.
xa_air_l_apply_refine(Bname, RefInfo, Env, St) ->
    case ((not (RefInfo =:= nil orelse RefInfo =:= [])) andalso (Bname =:= al_nth(0, RefInfo))) of
        true ->
            Sym = al_nth(1, RefInfo),
            OrigV = al_nth(2, RefInfo),
            Kind = al_nth(3, RefInfo),
            Rr = xa_air_l_emit1(
                (Sym ++ "_r"),
                "val",
                "h.refine",
                [
                    [var, OrigV],
                    [
                        'imm-fact',
                        case (Kind =:= "fix") of
                            true -> "fix";
                            false -> ["kind", Kind]
                        end
                    ]
                ],
                St
            ),
            al_cons(xa_sb_put(Sym, al_car(Rr), Env), xa_air_l_refine_own_copy(Sym, OrigV, al_car(Rr), xa_air_l_s1_km_copy(OrigV, al_car(Rr), al_cdr(Rr))));
        false -> al_cons(Env, St)
    end.

%% Emit `h.check` runtime guards for each non-nil parameter guard slot on a self-tail-call edge so
%% recursive iterations enforce declared scalar parameter types identically to function entry. A descriptor
%% with no single AIR kind (the `int` union) re-enforces through the same member chain function entry uses.
xa_air_l_apply_pguards_loop(Vnames, Pguards, St, Acc) ->
    case ((Vnames =:= nil orelse Vnames =:= []) orelse (Pguards =:= nil orelse Pguards =:= [])) of
        true -> al_cons(xa_rev_prepend(Acc, Vnames), St);
        false -> case al_null(al_car(Pguards)) of
            true -> xa_air_l_apply_pguards_loop(al_cdr(Vnames), al_cdr(Pguards), St, al_cons(al_car(Vnames), Acc));
            false -> case is_list(xa_air_l_gk_expand(al_car(Pguards))) of
                true -> R = xa_air_l_emit1(
                    "pg",
                    "val",
                    "h.check",
                    [['imm-kind', xa_air_l_gk_expand(al_car(Pguards))], [var, al_car(Vnames)]],
                    St
                ),
                xa_air_l_apply_pguards_loop(al_cdr(Vnames), al_cdr(Pguards), al_cdr(R), al_cons(al_car(R), Acc));
                false -> R_1 = xa_air_l_emit_one_retguard_nonopt(al_car(Vnames), xa_air_l_gk_expand(al_car(Pguards)), St),
                xa_air_l_apply_pguards_loop(al_cdr(Vnames), al_cdr(Pguards), al_cdr(R_1), al_cons(al_car(R_1), Acc))
            end
        end
    end.

%% Build a plain conditional `br` terminator without mutable-variable block arguments for local guard checks.
xa_air_l_emit_br_plain(Cvar, TBlk, FBlk) ->
    xa_air_mk_term("br", [[var, Cvar], ['blk-ref', TBlk, nil], ['blk-ref', FBlk, nil]], nil, nil).

%% Branch to `bok` iff `v` is a plain tag-5 boxed vector (subtag 104 only, rejecting raw structs 120/152), else `btr`.
%% The vec-family test goes through `h.is`, whose own header read is lowered in H->L (so no AIR-H kind window
%% applies), and the subtag read is taken through an `h.refine (kind vec)` justified by that test, keeping the
%% `-5` offset in bounds for `xa-air-verify-mod` even when `v` still carries a disjoint fact such as `(kind pair)`.
xa_air_l_emit_plain_vec_guard_br(V, Bok, Btr, St) ->
    Kr = xa_air_l_emit1("pvk", "b1", "h.is", [['imm-kind', "vec"], [var, V]], St),
    Bh = xa_air_l_fresh_blk("pvh_", al_cdr(Kr)),
    St1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Kr), al_car(Bh), Btr), al_cdr(Bh)),
    St2 = xa_air_l_open_blk(al_car(Bh), nil, nil, St1),
    Vvr = xa_air_l_emit1("pvv", "val", "h.refine", [[var, V], ['imm-fact', ["kind", "vec"]]], St2),
    Hdr = xa_air_l_emit1(
        "pvhd",
        "i64",
        "l.load",
        [['imm-type', "i64"], [var, al_car(Vvr)], ['imm-i', -5]],
        al_cdr(Vvr)
    ),
    Subr = xa_air_l_emit1("pvsb", "i64", "l.and", [[var, al_car(Hdr)], ['imm-i', 248]], al_cdr(Hdr)),
    I104 = xa_air_l_emit1("pv104", "b1", "l.eq", [[var, al_car(Subr)], ['imm-i', 104]], al_cdr(Subr)),
    xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(I104), Bok, Btr), al_cdr(I104)).

%% Mint a guard's success block, reusing the caller's block when a union member supplies one.
xa_air_l_guard_ok_blk(Pfx, Bok0, St) ->
    case (Bok0 =:= nil orelse Bok0 =:= []) of
        true -> xa_air_l_fresh_blk(Pfx, St);
        false -> al_cons(Bok0, St)
    end.

%% Mint a guard's failure block: the caller's next-member block for a union member, else a private trap block.
xa_air_l_guard_fail_blk(Pfx, Bfail, St) ->
    case (Bfail =:= nil orelse Bfail =:= []) of
        true -> xa_air_l_fresh_blk(Pfx, St);
        false -> al_cons(Bfail, St)
    end.

%% Close a guard emitted in trapping mode by raising `Type error` on the cold failure block and opening the
%% success block; a union member (non-nil `bfail`) leaves both blocks to the chain that owns them.
xa_air_l_finish_guard_blks(Bok, Btr, Bfail, St) ->
    case (Bfail =:= nil orelse Bfail =:= []) of
        true ->
            _Th1 = St,
            _Th2 = xa_air_l_open_blk(Btr, nil, ["cold"], _Th1),
            _Th3 = xa_air_l_close_blk(xa_air_mk_term("trap", [['imm-sym', "type"]], nil, nil), _Th2),
            xa_air_l_open_blk(Bok, nil, nil, _Th3);
        false -> St
    end.

%% Emit a runtime return guard validating a `(tuple ...)` plain boxed vector (subtag 104) of exact length `n`.
%% `bok0`/`bfail` are nil for a standalone guard (own success block, trap on failure) and name the chain's
%% blocks when this is one member of a `(or ...)` union guard.
xa_air_l_emit_tup_retguard(V, N, Bok0, Bfail, St) ->
    Bl = xa_air_l_fresh_blk("tgl_", St),
    Okr = xa_air_l_guard_ok_blk("tgok_", Bok0, al_cdr(Bl)),
    Trr = xa_air_l_guard_fail_blk("tgtr_", Bfail, al_cdr(Okr)),
    Bok = al_car(Okr),
    Btr = al_car(Trr),
    case (N =:= nil orelse N =:= []) of
        true ->
            _Th1 = xa_air_l_emit_plain_vec_guard_br(V, Bok, Btr, al_cdr(Trr)),
            _Th2 = xa_air_l_finish_guard_blks(Bok, Btr, Bfail, _Th1),
            al_cons(V, _Th2);
        false ->
            St1 = xa_air_l_emit_plain_vec_guard_br(V, al_car(Bl), Btr, al_cdr(Trr)),
            St2 = xa_air_l_open_blk(al_car(Bl), nil, nil, St1),
            Vvr = xa_air_l_emit1("tgv", "val", "h.refine", [[var, V], ['imm-fact', ["kind", "vec"]]], St2),
            Lnr = xa_air_l_emit1(
                "tgln",
                "i64",
                "l.load",
                [['imm-type', "i64"], [var, al_car(Vvr)], ['imm-i', 3]],
                al_cdr(Vvr)
            ),
            Lck = xa_air_l_emit1("tglk", "b1", "l.eq", [[var, al_car(Lnr)], ['imm-i', N]], al_cdr(Lnr)),
            _Th1_1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Lck), Bok, Btr), al_cdr(Lck)),
            _Th2_1 = xa_air_l_finish_guard_blks(Bok, Btr, Bfail, _Th1_1),
            al_cons(al_car(Vvr), _Th2_1)
    end.

%% Emit a runtime return guard validating a Wave-T9B length-indexed typed vector (`f64-vec` .. `u8-vec`) of
%% exact length `n`: the AIR kind test, then the element count the header stores at +3. The count load runs on
%% the refined value, so its offset stays inside that kind's layout window for `xa-air-verify-mod`.
%% `bok0`/`bfail` are nil for a standalone guard and name the chain's blocks inside a `(or ...)` union guard.
xa_air_l_emit_tvec_retguard(V, Kind, N, Bok0, Bfail, St) ->
    Bl = xa_air_l_fresh_blk("tvl_", St),
    Okr = xa_air_l_guard_ok_blk("tvok_", Bok0, al_cdr(Bl)),
    Trr = xa_air_l_guard_fail_blk("tvtr_", Bfail, al_cdr(Okr)),
    Bok = al_car(Okr),
    Btr = al_car(Trr),
    Kr = xa_air_l_emit1("tvk", "b1", "h.is", [['imm-kind', Kind], [var, V]], al_cdr(Trr)),
    St1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Kr), al_car(Bl), Btr), al_cdr(Kr)),
    St2 = xa_air_l_open_blk(al_car(Bl), nil, nil, St1),
    Vvr = xa_air_l_emit1("tvv", "val", "h.refine", [[var, V], ['imm-fact', ["kind", Kind]]], St2),
    Lnr = xa_air_l_emit1(
        "tvln",
        "i64",
        "l.load",
        [['imm-type', "i64"], [var, al_car(Vvr)], ['imm-i', 3]],
        al_cdr(Vvr)
    ),
    Lck = xa_air_l_emit1("tvlk", "b1", "l.eq", [[var, al_car(Lnr)], ['imm-i', N]], al_cdr(Lnr)),
    _Th1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Lck), Bok, Btr), al_cdr(Lck)),
    _Th2 = xa_air_l_finish_guard_blks(Bok, Btr, Bfail, _Th1),
    al_cons(al_car(Vvr), _Th2).

%% Emit a runtime guard validating an ADT value: a plain boxed vector whose slot-0 fixnum tag lies in
%% `[base, base + nvars)`. Returns the `vec`-refined value so field reads inside the guarded region stay in bounds.
xa_air_l_emit_adt_retguard(V, Base, Nvars, Bok0, Bfail, St) ->
    Bl = xa_air_l_fresh_blk("agl_", St),
    Bt = xa_air_l_fresh_blk("agt_", al_cdr(Bl)),
    Blo = xa_air_l_fresh_blk("aglo_", al_cdr(Bt)),
    Bhi = xa_air_l_fresh_blk("aghi_", al_cdr(Blo)),
    Okr = xa_air_l_guard_ok_blk("agok_", Bok0, al_cdr(Bhi)),
    Trr = xa_air_l_guard_fail_blk("agtr_", Bfail, al_cdr(Okr)),
    Bok = al_car(Okr),
    Btr = al_car(Trr),
    St1 = xa_air_l_emit_plain_vec_guard_br(V, al_car(Bl), Btr, al_cdr(Trr)),
    St2 = xa_air_l_open_blk(al_car(Bl), nil, nil, St1),
    Vvr = xa_air_l_emit1("agv", "val", "h.refine", [[var, V], ['imm-fact', ["kind", "vec"]]], St2),
    Lnr = xa_air_l_emit1(
        "agln",
        "i64",
        "l.load",
        [['imm-type', "i64"], [var, al_car(Vvr)], ['imm-i', 3]],
        al_cdr(Vvr)
    ),
    Lck = xa_air_l_emit1("aglk", "b1", "l.ge", [[var, al_car(Lnr)], ['imm-i', 1]], al_cdr(Lnr)),
    St3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Lck), al_car(Bt), Btr), al_cdr(Lck)),
    St4 = xa_air_l_open_blk(al_car(Bt), nil, nil, St3),
    T0r = xa_air_l_emit1(
        "agtg",
        "val",
        "l.load",
        [['imm-type', "val"], [var, al_car(Vvr)], ['imm-i', 11]],
        St4
    ),
    Fkr = xa_air_l_emit1("agfk", "b1", "h.is", [['imm-kind', "fix"], [var, al_car(T0r)]], al_cdr(T0r)),
    St5 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Fkr), al_car(Blo), Btr), al_cdr(Fkr)),
    St6 = xa_air_l_open_blk(al_car(Blo), nil, nil, St5),
    Tfr = xa_air_l_emit1("agtf", "val", "h.refine", [[var, al_car(T0r)], ['imm-fact', "fix"]], St6),
    Cbr = xa_air_l_emit_int(Base, al_cdr(Tfr)),
    G1r = xa_air_l_emit1("agg1", "b1", "h.fx.ge", [[var, al_car(Tfr)], [var, al_car(Cbr)]], al_cdr(Cbr)),
    St7 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(G1r), al_car(Bhi), Btr), al_cdr(G1r)),
    St8 = xa_air_l_open_blk(al_car(Bhi), nil, nil, St7),
    Cer = xa_air_l_emit_int(al_wrap((Base + Nvars)), St8),
    G2r = xa_air_l_emit1("agg2", "b1", "h.fx.lt", [[var, al_car(Tfr)], [var, al_car(Cer)]], al_cdr(Cer)),
    _Th1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(G2r), Bok, Btr), al_cdr(G2r)),
    _Th2 = xa_air_l_finish_guard_blks(Bok, Btr, Bfail, _Th1),
    al_cons(al_car(Vvr), _Th2).

%% Emit a runtime guard validating a boxed (`struct`) or raw (`raw-f64-struct` / `raw-i64-struct`) struct value:
%% its kind, its exact field count, and its slot-0 tag symbol. The field reads go through an `h.refine` justified
%% by the kind test just branched on, so the header and slot offsets stay in bounds for `xa-air-verify-mod` even
%% when `v` still carries a disjoint fact such as `(kind pair)` (a union member sees exactly that).
xa_air_l_emit_struct_retguard(V, Gk, Bok0, Bfail, St) ->
    IsBoxed = (al_car(Gk) =:= struct),
    Kstr = case (al_car(Gk) =:= 'raw-f64-struct') of
        true -> "raw-f64-struct";
        false -> case (al_car(Gk) =:= 'raw-i64-struct') of
            true -> "raw-i64-struct";
            false -> "vec"
        end
    end,
    Nf = al_nth(1, Gk),
    TsymStr = al_nth(2, Gk),
    Bl = xa_air_l_fresh_blk("sgl_", St),
    Bt = xa_air_l_fresh_blk("sgt_", al_cdr(Bl)),
    Okr = xa_air_l_guard_ok_blk("sgok_", Bok0, al_cdr(Bt)),
    Trr = xa_air_l_guard_fail_blk("sgtr_", Bfail, al_cdr(Okr)),
    Bok = al_car(Okr),
    Btr = al_car(Trr),
    St1 = case al_truthy(IsBoxed) of
        true -> xa_air_l_emit_plain_vec_guard_br(V, al_car(Bl), Btr, al_cdr(Trr));
        false ->
            Kr = xa_air_l_emit1("sgk", "b1", "h.is", [['imm-kind', Kstr], [var, V]], al_cdr(Trr)),
            xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Kr), al_car(Bl), Btr), al_cdr(Kr))
    end,
    St2 = xa_air_l_open_blk(al_car(Bl), nil, nil, St1),
    Vvr = xa_air_l_emit1("sgv", "val", "h.refine", [[var, V], ['imm-fact', ["kind", Kstr]]], St2),
    Sv = al_car(Vvr),
    RawP = (not (al_car(Gk) =:= struct)),
    Lck = case al_truthy(RawP) of
        true ->
            Hdr = xa_air_l_emit1(
                "sghd",
                "i64",
                "l.load",
                [['imm-type', "i64"], [var, Sv], ['imm-i', -5]],
                al_cdr(Vvr)
            ),
            Szr = xa_air_l_emit1("sgsz", "i64", "l.shr", [[var, al_car(Hdr)], ['imm-i', 8]], al_cdr(Hdr)),
            xa_air_l_emit1(
                "sglk",
                "b1",
                "l.eq",
                [[var, al_car(Szr)], ['imm-i', al_wrap((8 * al_wrap((Nf + 2))))]],
                al_cdr(Szr)
            );
        false ->
            Lnr = xa_air_l_emit1("sgln", "i64", "l.load", [['imm-type', "i64"], [var, Sv], ['imm-i', 3]], al_cdr(Vvr)),
            xa_air_l_emit1(
                "sglk",
                "b1",
                "l.eq",
                [[var, al_car(Lnr)], ['imm-i', al_wrap((Nf + 1))]],
                al_cdr(Lnr)
            )
    end,
    St3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Lck), al_car(Bt), Btr), al_cdr(Lck)),
    St4 = xa_air_l_open_blk(al_car(Bt), nil, nil, St3),
    T0r = xa_air_l_emit1(
        "sgt0",
        "val",
        "l.load",
        [
            ['imm-type', "val"],
            [var, Sv],
            [
                'imm-i',
                case al_truthy(RawP) of
                    true -> 3;
                    false -> 11
                end
            ]
        ],
        St4
    ),
    Tgr = xa_air_l_quote_eval(al_sym(TsymStr), al_cdr(T0r)),
    Tck = xa_air_l_emit1("sgtk", "b1", "h.eq", [[var, al_car(T0r)], [var, al_car(Tgr)]], al_cdr(Tgr)),
    _Th1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Tck), Bok, Btr), al_cdr(Tck)),
    _Th2 = xa_air_l_finish_guard_blks(Bok, Btr, Bfail, _Th1),
    al_cons(Sv, _Th2).

%% Emit one non-optional return-type guard (scalar `h.check`, boxed/raw struct, ADT, `pvec`, `tup`, or `(or ...)`
%% union) on `v`; a nested `(opt ...)` descriptor goes back through the nullable wrapper.
xa_air_l_emit_one_retguard_nonopt(V, Gk0, St) ->
    Gk = xa_air_l_gk_expand(Gk0),
    case is_list(Gk) of
        true -> xa_air_l_emit1("rg", "val", "h.check", [['imm-kind', Gk], [var, V]], St);
        false -> case al_truthy(xa_air_l_gk_or_p(Gk)) of
            true -> xa_air_l_emit_or_retguard(V, al_cdr(Gk), St);
            false -> case ((is_list(Gk) andalso Gk =/= []) andalso (al_car(Gk) =:= opt)) of
                true -> xa_air_l_emit_one_retguard(V, Gk, St);
                false -> case ((is_list(Gk) andalso Gk =/= []) andalso (al_car(Gk) =:= adt)) of
                    true -> xa_air_l_emit_adt_retguard(V, al_nth(1, Gk), al_nth(2, Gk), nil, nil, St);
                    false -> case ((is_list(Gk) andalso Gk =/= []) andalso
                        ((al_car(Gk) =:= struct) orelse
                            (al_car(Gk) =:= 'raw-f64-struct') orelse
                            (al_car(Gk) =:= 'raw-i64-struct'))) of
                        true -> xa_air_l_emit_struct_retguard(V, Gk, nil, nil, St);
                        false -> case ((is_list(Gk) andalso Gk =/= []) andalso (al_car(Gk) =:= pvec)) of
                            true -> xa_air_l_emit_pvec_retguard(V, nil, nil, St);
                            false -> case ((is_list(Gk) andalso Gk =/= []) andalso (al_car(Gk) =:= tup)) of
                                true -> xa_air_l_emit_tup_retguard(V, al_nth(1, Gk), nil, nil, St);
                                false -> case al_truthy(xa_air_l_gk_tvec_p(Gk)) of
                                    true -> xa_air_l_emit_tvec_retguard(V, al_nth(1, Gk), al_nth(2, Gk), nil, nil, St);
                                    false -> case al_truthy(xa_air_l_gk_symlit_p(Gk)) of
                                        true -> xa_air_l_emit_symlit_retguard(V, al_nth(1, Gk), nil, nil, St);
                                        false -> case al_truthy(xa_air_l_gk_rec_p(Gk)) of
                                            true -> xa_air_l_emit_rec_retguard(V, al_nth(2, Gk), nil, nil, St);
                                            false -> al_cons(V, St)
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

%% True for a Wave-T12 singleton symbol guard descriptor `(symlit "<name>")`. Carrying it as a first-class return
%% guard (not a body-wrapping `let`) keeps self and same-guard tail calls in tail position.
xa_air_l_gk_symlit_p(Gk) ->
    ((is_list(Gk) andalso Gk =/= []) andalso
        (al_car(Gk) =:= symlit) andalso
        al_pairp(al_cdr(Gk)) andalso
        is_list(al_nth(1, Gk))).

%% Emit a singleton symbol guard: `v` must be `eq` to the interned symbol `nm`, so a wrong symbol and every
%% non-symbol fail. `bok0`/`bfail` are nil for a standalone trapping guard and name the chain's blocks when this
%% is one member of a `(or ...)` union guard.
xa_air_l_emit_symlit_retguard(V, Nm, Bok0, Bfail, St) ->
    Okr = xa_air_l_guard_ok_blk("ylok_", Bok0, St),
    Trr = xa_air_l_guard_fail_blk("yltr_", Bfail, al_cdr(Okr)),
    Bok = al_car(Okr),
    Btr = al_car(Trr),
    Sr = xa_air_l_emit_sym(Nm, al_cdr(Trr)),
    Ck = xa_air_l_emit1("ylk", "b1", "h.eq", [[var, V], [var, al_car(Sr)]], al_cdr(Sr)),
    _Th1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Ck), Bok, Btr), al_cdr(Ck)),
    _Th2 = xa_air_l_finish_guard_blks(Bok, Btr, Bfail, _Th1),
    al_cons(V, _Th2).

%% True for a Wave-T15 record guard descriptor `(rec "<canon>" "<predicate>")`. Equality of two descriptors compares
%% the full canonical shape, so a self or same-record tail call stays a direct tail call.
xa_air_l_gk_rec_p(Gk) ->
    ((is_list(Gk) andalso Gk =/= []) andalso
        (al_car(Gk) =:= rec) andalso
        al_pairp(al_cdr(Gk)) andalso
        is_list(al_nth(1, Gk)) andalso
        al_pairp(al_cdr(al_cdr(Gk))) andalso
        is_list(al_nth(2, Gk))).

%% Emit a record guard: one call to the unit's pure predicate `pname`, which tests `mapp`, the declared keys and
%% field values and closed-record exactness; a nil answer fails. `bok0`/`bfail` are nil for a standalone trapping
%% guard and name the chain's blocks inside a `(or ...)` / `(opt ...)` guard.
xa_air_l_emit_rec_retguard(V, Pname, Bok0, Bfail, St) ->
    Okr = xa_air_l_guard_ok_blk("rcok_", Bok0, St),
    Trr = xa_air_l_guard_fail_blk("rctr_", Bfail, al_cdr(Okr)),
    Bok = al_car(Okr),
    Btr = al_car(Trr),
    Cr = xa_air_l_emit1("rcc", "val", "call", [['imm-sym', Pname], [var, V]], al_cdr(Trr)),
    Nr = xa_air_l_emit1("rcn", "b1", "h.null?", [[var, al_car(Cr)]], al_cdr(Cr)),
    _Th1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Nr), Btr, Bok), al_cdr(Nr)),
    _Th2 = xa_air_l_finish_guard_blks(Bok, Btr, Bfail, _Th1),
    al_cons(V, _Th2).

%% True for a union guard descriptor `(cons 'or members)`: the value must satisfy at least one member.
xa_air_l_gk_or_p(Gk) ->
    ((is_list(Gk) andalso Gk =/= []) andalso (al_car(Gk) =:= 'or')).

%% True for the `int` guard descriptor (spelled `int` or `integer` in source): the Alien integer type, whose
%% values are the 61-bit tagged fixnums and the heap BigInts alike, never an `f64`. It is kept as a descriptor
%% string rather than an AIR kind because no single header kind covers both representations, so the closed-world
%% analysis can still reason about it while `xa-air-l-gk-expand` turns it into a test at every emission site.
xa_air_l_gk_int_p(Gk) ->
    (is_list(Gk) andalso ((Gk =:= "int") orelse (Gk =:= "integer"))).

%% Expand a scalar guard descriptor into one an emitter can lower directly: `int` becomes the `(or fix bigint)`
%% union matching `integerp` (a BigInt argument must never trap), `num` the `number` kind matching `numberp`
%% (fixnum, BigInt or `f64`), and every other descriptor passes through untouched. Both expansions use only
%% kinds `h.is` already lowers, so x86-64 and AArch64, `-O1` and `-O2` enforce the identical test.
xa_air_l_gk_expand(Gk) ->
    case al_truthy(xa_air_l_gk_int_p(Gk)) of
        true -> ['or', "fix", "bigint"];
        false -> case (is_list(Gk) andalso (Gk =:= "num")) of
            true -> "number";
            false -> Gk
        end
    end.

%% True for the kinds the `int` guard accepts: a tagged fixnum, a heap BigInt, or the union `"int"` (never `f64`).
xa_air_l_int_kind_p(K) ->
    ((K =:= "fix") orelse (K =:= "bigint") orelse (K =:= "int")).

%% True for the head symbol of a composite guard descriptor, so a descriptor carried as the cdr of a dotted
%% `(cons 'opt inner)` is recognized as the whole inner descriptor and never read as a one-element list.
xa_air_l_gk_head_p(H) ->
    ((H =:= 'or') orelse
        (H =:= opt) orelse
        (H =:= pvec) orelse
        (H =:= tup) orelse
        (H =:= adt) orelse
        (H =:= tvec) orelse
        (H =:= symlit) orelse
        (H =:= rec) orelse
        (H =:= struct) orelse
        (H =:= 'raw-f64-struct') orelse
        (H =:= 'raw-i64-struct')).

%% Inner descriptor of a nullable guard descriptor, accepting the canonical `(list 'opt inner)` spelling and the
%% dotted `(cons 'opt inner)` one a normalized `(? T)` type carries.
xa_air_l_gk_opt_inner(Gk) ->
    D = al_cdr(Gk),
    case (not (is_list(D) andalso D =/= [])) of
        true -> D;
        false -> case al_truthy(xa_air_l_gk_head_p(al_car(D))) of
            true -> D;
            false -> case al_null(al_cdr(D)) of
                true -> al_car(D);
                false -> D
            end
        end
    end.

%% True for an AIR kind name `h.is` can test (exactly the names `xa-air-h2l-kind-spec` lowers); an unknown name
%% would lower to a constant-false test, so a guard naming one is elided instead of rejecting every value.
xa_air_l_kind_testable_p(K) ->
    (is_list(K) andalso (not al_null(xa_air_h2l_kind_spec(K)))).

%% Emit an unconditional jump to `blk`, used when a guard descriptor carries no runtime check.
xa_air_l_emit_guard_jump(V, Blk, St) ->
    al_cons(V, xa_air_l_close_blk(xa_air_mk_term("jump", [['blk-ref', Blk, nil]], nil, nil), St)).

%% Emit a scalar kind test on `v` branching to `bok` or `bfail` (the non-trapping `h.is` form of `h.check`).
xa_air_l_emit_kind_test_br(V, K, Bok, Bfail, St) ->
    case al_null(xa_air_l_kind_testable_p(K)) of
        true -> xa_air_l_emit_guard_jump(V, Bok, St);
        false ->
            Kr = xa_air_l_emit1("mgk", "b1", "h.is", [['imm-kind', K], [var, V]], St),
            al_cons(V, xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Kr), Bok, Bfail), al_cdr(Kr)))
    end.

%% Emit a nullable guard test: `nil` short-circuits to `bok`, any other value must satisfy `inner`.
xa_air_l_emit_opt_test_br(V, Inner, Bok, Bfail, St) ->
    Knil = xa_air_l_emit1("ogn", "b1", "h.null?", [[var, V]], St),
    Bchk = xa_air_l_fresh_blk("ogc_", al_cdr(Knil)),
    St1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Knil), Bok, al_car(Bchk)), al_cdr(Bchk)),
    xa_air_l_emit_guard_test_br(V, Inner, Bok, Bfail, xa_air_l_open_blk(al_car(Bchk), nil, nil, St1)).

%% Emit one guard descriptor as a test on `v` branching to `bok` (passes) or `bfail` (fails), never trapping:
%% the building block union members chain through. An unrecognized descriptor jumps to `bok` (no check).
xa_air_l_emit_guard_test_br(V, Gk0, Bok, Bfail, St) ->
    Gk = xa_air_l_gk_expand(Gk0),
    case (Gk =:= 1) of
        true -> xa_air_l_emit_kind_test_br(V, "fix", Bok, Bfail, St);
        false -> case is_list(Gk) of
            true -> xa_air_l_emit_kind_test_br(V, Gk, Bok, Bfail, St);
            false -> case (not (is_list(Gk) andalso Gk =/= [])) of
                true -> xa_air_l_emit_guard_jump(V, Bok, St);
                false -> case (al_car(Gk) =:= 'or') of
                    true -> xa_air_l_emit_or_members_br(V, al_cdr(Gk), Bok, Bfail, St);
                    false -> case (al_car(Gk) =:= opt) of
                        true -> xa_air_l_emit_opt_test_br(V, xa_air_l_gk_opt_inner(Gk), Bok, Bfail, St);
                        false -> case (al_car(Gk) =:= adt) of
                            true -> xa_air_l_emit_adt_retguard(V, al_nth(1, Gk), al_nth(2, Gk), Bok, Bfail, St);
                            false -> case ((al_car(Gk) =:= struct) orelse
                                (al_car(Gk) =:= 'raw-f64-struct') orelse
                                (al_car(Gk) =:= 'raw-i64-struct')) of
                                true -> xa_air_l_emit_struct_retguard(V, Gk, Bok, Bfail, St);
                                false -> case (al_car(Gk) =:= pvec) of
                                    true -> xa_air_l_emit_pvec_retguard(V, Bok, Bfail, St);
                                    false -> case (al_car(Gk) =:= tup) of
                                        true -> xa_air_l_emit_tup_retguard(V, al_nth(1, Gk), Bok, Bfail, St);
                                        false -> case (al_car(Gk) =:= tvec) of
                                            true -> xa_air_l_emit_tvec_retguard(V, al_nth(1, Gk), al_nth(2, Gk), Bok, Bfail, St);
                                            false -> case al_truthy(xa_air_l_gk_symlit_p(Gk)) of
                                                true -> xa_air_l_emit_symlit_retguard(V, al_nth(1, Gk), Bok, Bfail, St);
                                                false -> case al_truthy(xa_air_l_gk_rec_p(Gk)) of
                                                    true -> xa_air_l_emit_rec_retguard(V, al_nth(2, Gk), Bok, Bfail, St);
                                                    false -> xa_air_l_emit_guard_jump(V, Bok, St)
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

%% Emit a short-circuiting chain of union member tests: the first member that accepts `v` jumps to `bok`, and
%% the last member's failure falls through to `bfail`. An empty member list carries no check.
xa_air_l_emit_or_members_br(V, Ms, Bok, Bfail, St) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> xa_air_l_emit_guard_jump(V, Bok, St);
        false -> case al_null(al_cdr(Ms)) of
            true -> xa_air_l_emit_guard_test_br(V, al_car(Ms), Bok, Bfail, St);
            false -> Bn = xa_air_l_fresh_blk("orn_", St),
            R = xa_air_l_emit_guard_test_br(V, al_car(Ms), Bok, al_car(Bn), al_cdr(Bn)),
            xa_air_l_emit_or_members_br(
                V,
                al_cdr(Ms),
                Bok,
                Bfail,
                xa_air_l_open_blk(al_car(Bn), nil, nil, al_cdr(R))
            )
        end
    end.

%% Emit a refined `(or "fix" "bigint")` (`int`) guard joining `h.refine fix` and `h.refine bigint` into a
%% block parameter so H->L multi-pred kind inference proves `"int"` (non-string) without extra runtime checks.
xa_air_l_emit_int_retguard(V, St) ->
    Bf = xa_air_l_fresh_blk("orfx_", St),
    Bn = xa_air_l_fresh_blk("orn_", al_cdr(Bf)),
    Bb = xa_air_l_fresh_blk("orbg_", al_cdr(Bn)),
    Bok = xa_air_l_fresh_blk("orok_", al_cdr(Bb)),
    Btr = xa_air_l_fresh_blk("ortr_", al_cdr(Bok)),
    Vr = xa_air_l_fresh_val("ori_", al_cdr(Btr)),
    Kf = xa_air_l_emit1("mgk", "b1", "h.is", [['imm-kind', "fix"], [var, V]], al_cdr(Vr)),
    St1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Kf), al_car(Bf), al_car(Bn)), al_cdr(Kf)),
    Rf = xa_air_l_emit1(
        "rfx",
        "val",
        "h.refine",
        [[var, V], ['imm-fact', "fix"]],
        xa_air_l_open_blk(al_car(Bf), nil, nil, St1)
    ),
    St2 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [['blk-ref', al_car(Bok), [[var, al_car(Rf)]]]], nil, nil),
        al_cdr(Rf)
    ),
    Kb = xa_air_l_emit1(
        "mgk",
        "b1",
        "h.is",
        [['imm-kind', "bigint"], [var, V]],
        xa_air_l_open_blk(al_car(Bn), nil, nil, St2)
    ),
    St3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Kb), al_car(Bb), al_car(Btr)), al_cdr(Kb)),
    Rb = xa_air_l_emit1(
        "rbg",
        "val",
        "h.refine",
        [[var, V], ['imm-fact', ["kind", "bigint"]]],
        xa_air_l_open_blk(al_car(Bb), nil, ["cold"], St3)
    ),
    St4 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [['blk-ref', al_car(Bok), [[var, al_car(Rb)]]]], nil, nil),
        al_cdr(Rb)
    ),
    _Th1 = St4,
    _Th2 = xa_air_l_open_blk(al_car(Btr), nil, ["cold"], _Th1),
    _Th3 = xa_air_l_close_blk(xa_air_mk_term("trap", [['imm-sym', "type"]], nil, nil), _Th2),
    _Th4 = xa_air_l_open_blk(al_car(Bok), [[al_car(Vr), "val", nil]], nil, _Th3),
    al_cons(al_car(Vr), _Th4).

%% Emit a union return guard: `v` must satisfy at least one member descriptor, else it raises `Type error`.
%% The result keeps the unrefined value because each member proves a different kind on its own edge.
xa_air_l_emit_or_retguard(V, Ms, St) ->
    case ((Ms =:= ["fix", "bigint"]) orelse (Ms =:= ["bigint", "fix"])) of
        true -> xa_air_l_emit_int_retguard(V, St);
        false ->
            Bok = xa_air_l_fresh_blk("orok_", St),
            Btr = xa_air_l_fresh_blk("ortr_", al_cdr(Bok)),
            R = xa_air_l_emit_or_members_br(V, Ms, al_car(Bok), al_car(Btr), al_cdr(Btr)),
            _Th1 = al_cdr(R),
            _Th2 = xa_air_l_open_blk(al_car(Btr), nil, ["cold"], _Th1),
            _Th3 = xa_air_l_close_blk(xa_air_mk_term("trap", [['imm-sym', "type"]], nil, nil), _Th2),
            _Th4 = xa_air_l_open_blk(al_car(Bok), nil, nil, _Th3),
            al_cons(V, _Th4)
    end.

%% Emit one return-type guard on `v`, handling optional `(? T)` (`(opt inner-gk)`) by short-circuiting `nil`.
xa_air_l_emit_one_retguard(V, Gk, St) ->
    case ((is_list(Gk) andalso Gk =/= []) andalso (al_car(Gk) =:= opt)) of
        true ->
            Knil = xa_air_l_emit1("ogn", "b1", "h.null?", [[var, V]], St),
            Bchk = xa_air_l_fresh_blk("ogc_", al_cdr(Knil)),
            Bok = xa_air_l_fresh_blk("ogok_", al_cdr(Bchk)),
            St1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Knil), al_car(Bok), al_car(Bchk)), al_cdr(Bok)),
            St2 = xa_air_l_open_blk(al_car(Bchk), nil, nil, St1),
            Ir = xa_air_l_emit_one_retguard_nonopt(V, xa_air_l_gk_opt_inner(Gk), St2),
            _Th1 = xa_air_l_close_blk(xa_air_mk_term("jump", [['blk-ref', al_car(Bok), nil]], nil, nil), al_cdr(Ir)),
            _Th2 = xa_air_l_open_blk(al_car(Bok), nil, nil, _Th1),
            al_cons(V, _Th2);
        false -> xa_air_l_emit_one_retguard_nonopt(V, Gk, St)
    end.

%% Emit a full AIR-H return guard validating all `xa-pvec-ok-p` invariants (N-10) on value `v`:
%% 5-slot plain vec tagged `'__pvec`, fixnum `cnt >= 0`, fixnum `shift` in `{5,10,...,60}`,
%% 32-slot `tail` vec, and `nil` or 32-slot `root` vec. `bok0`/`bfail` name the chain's blocks when this is
%% one member of a `(or ...)` union guard, and are nil for a standalone trapping guard.
xa_air_l_emit_pvec_retguard(V, Bok0, Bfail, St) ->
    Bl = xa_air_l_fresh_blk("pvl_", St),
    Bt = xa_air_l_fresh_blk("pvt_", al_cdr(Bl)),
    Bc = xa_air_l_fresh_blk("pvc_", al_cdr(Bt)),
    Bcg = xa_air_l_fresh_blk("pvcg_", al_cdr(Bc)),
    Bs = xa_air_l_fresh_blk("pvs_", al_cdr(Bcg)),
    Bsg = xa_air_l_fresh_blk("pvsg_", al_cdr(Bs)),
    Bsl = xa_air_l_fresh_blk("pvsl_", al_cdr(Bsg)),
    Bsm = xa_air_l_fresh_blk("pvsm_", al_cdr(Bsl)),
    Btl = xa_air_l_fresh_blk("pvtl_", al_cdr(Bsm)),
    Btll = xa_air_l_fresh_blk("pvtll_", al_cdr(Btl)),
    Br = xa_air_l_fresh_blk("pvr_", al_cdr(Btll)),
    Brv = xa_air_l_fresh_blk("pvrv_", al_cdr(Br)),
    Brvl = xa_air_l_fresh_blk("pvrvl_", al_cdr(Brv)),
    Okr = xa_air_l_guard_ok_blk("pvok_", Bok0, al_cdr(Brvl)),
    Trr = xa_air_l_guard_fail_blk("pvtr_", Bfail, al_cdr(Okr)),
    Bok = al_car(Okr),
    Btr = al_car(Trr),
    St1 = xa_air_l_emit_plain_vec_guard_br(V, al_car(Bl), Btr, al_cdr(Trr)),
    St2 = xa_air_l_open_blk(al_car(Bl), nil, nil, St1),
    Lnr = xa_air_l_emit1("pvln", "val", "h.vec.len", [[var, V]], St2),
    C5 = xa_air_l_emit_int(5, al_cdr(Lnr)),
    Lck = xa_air_l_emit1("pvlk", "b1", "h.fx.eq", [[var, al_car(Lnr)], [var, al_car(C5)]], al_cdr(C5)),
    St3 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Lck), al_car(Bt), Btr), al_cdr(Lck)),
    St4 = xa_air_l_open_blk(al_car(Bt), nil, nil, St3),
    C0 = xa_air_l_emit_int(0, St4),
    T0r = xa_air_l_emit1("pvt0", "val", "h.vec.ref", [[var, V], [var, al_car(C0)]], al_cdr(C0)),
    Tgr = xa_air_l_quote_eval('__pvec', al_cdr(T0r)),
    Tck = xa_air_l_emit1("pvtk", "b1", "h.eq", [[var, al_car(T0r)], [var, al_car(Tgr)]], al_cdr(Tgr)),
    St5 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Tck), al_car(Bc), Btr), al_cdr(Tck)),
    St6 = xa_air_l_open_blk(al_car(Bc), nil, nil, St5),
    C1 = xa_air_l_emit_int(1, St6),
    Cntr = xa_air_l_emit1("pvcnt", "val", "h.vec.ref", [[var, V], [var, al_car(C1)]], al_cdr(C1)),
    Cfix = xa_air_l_emit1("pvcf", "b1", "h.is", [['imm-kind', "fix"], [var, al_car(Cntr)]], al_cdr(Cntr)),
    St7 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Cfix), al_car(Bcg), Btr), al_cdr(Cfix)),
    St8 = xa_air_l_open_blk(al_car(Bcg), nil, nil, St7),
    Z0 = xa_air_l_emit_int(0, St8),
    Cge = xa_air_l_emit1("pvcg", "b1", "h.fx.ge", [[var, al_car(Cntr)], [var, al_car(Z0)]], al_cdr(Z0)),
    St9 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Cge), al_car(Bs), Btr), al_cdr(Cge)),
    St10 = xa_air_l_open_blk(al_car(Bs), nil, nil, St9),
    C2 = xa_air_l_emit_int(2, St10),
    Shfr = xa_air_l_emit1("pvshf", "val", "h.vec.ref", [[var, V], [var, al_car(C2)]], al_cdr(C2)),
    Sfix = xa_air_l_emit1("pvsf", "b1", "h.is", [['imm-kind', "fix"], [var, al_car(Shfr)]], al_cdr(Shfr)),
    St11 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Sfix), al_car(Bsg), Btr), al_cdr(Sfix)),
    St12 = xa_air_l_open_blk(al_car(Bsg), nil, nil, St11),
    K5 = xa_air_l_emit_int(5, St12),
    Sge5 = xa_air_l_emit1("pvsg5", "b1", "h.fx.ge", [[var, al_car(Shfr)], [var, al_car(K5)]], al_cdr(K5)),
    St13 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Sge5), al_car(Bsl), Btr), al_cdr(Sge5)),
    St14 = xa_air_l_open_blk(al_car(Bsl), nil, nil, St13),
    K60 = xa_air_l_emit_int(60, St14),
    Sle60 = xa_air_l_emit1("pvsl60", "b1", "h.fx.le", [[var, al_car(Shfr)], [var, al_car(K60)]], al_cdr(K60)),
    St15 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Sle60), al_car(Bsm), Btr), al_cdr(Sle60)),
    St16 = xa_air_l_open_blk(al_car(Bsm), nil, nil, St15),
    K60b = xa_air_l_emit_int(60, St16),
    Seq60 = xa_air_l_emit1("pvse60", "b1", "h.fx.eq", [[var, al_car(Shfr)], [var, al_car(K60b)]], al_cdr(K60b)),
    Bmask = xa_air_l_fresh_blk("pvmk_", al_cdr(Seq60)),
    St17 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Seq60), al_car(Btl), al_car(Bmask)), al_cdr(Bmask)),
    St18 = xa_air_l_open_blk(al_car(Bmask), nil, nil, St17),
    Km = xa_air_l_emit_int(37191016277640224, St18),
    K1 = xa_air_l_emit_int(1, al_cdr(Km)),
    Shr1 = xa_air_l_emit1("pvshr", "val", "h.fx.shr", [[var, al_car(Km)], [var, al_car(Shfr)]], al_cdr(K1)),
    And1 = xa_air_l_emit1("pvand", "val", "h.fx.and", [[var, al_car(Shr1)], [var, al_car(K1)]], al_cdr(Shr1)),
    Meq1 = xa_air_l_emit1("pvmeq", "b1", "h.fx.eq", [[var, al_car(And1)], [var, al_car(K1)]], al_cdr(And1)),
    St19 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Meq1), al_car(Btl), Btr), al_cdr(Meq1)),
    St20 = xa_air_l_open_blk(al_car(Btl), nil, nil, St19),
    C4 = xa_air_l_emit_int(4, St20),
    Tlr = xa_air_l_emit1("pvtl", "val", "h.vec.ref", [[var, V], [var, al_car(C4)]], al_cdr(C4)),
    Tlvec = xa_air_l_emit1("pvtlv", "b1", "h.is", [['imm-kind', "vec"], [var, al_car(Tlr)]], al_cdr(Tlr)),
    St21 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Tlvec), al_car(Btll), Btr), al_cdr(Tlvec)),
    St22 = xa_air_l_open_blk(al_car(Btll), nil, nil, St21),
    Tlln = xa_air_l_emit1("pvtll", "val", "h.vec.len", [[var, al_car(Tlr)]], St22),
    K32a = xa_air_l_emit_int(32, al_cdr(Tlln)),
    Tllck = xa_air_l_emit1("pvtlk", "b1", "h.fx.eq", [[var, al_car(Tlln)], [var, al_car(K32a)]], al_cdr(K32a)),
    St23 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Tllck), al_car(Br), Btr), al_cdr(Tllck)),
    St24 = xa_air_l_open_blk(al_car(Br), nil, nil, St23),
    C3 = xa_air_l_emit_int(3, St24),
    Rtr = xa_air_l_emit1("pvrt", "val", "h.vec.ref", [[var, V], [var, al_car(C3)]], al_cdr(C3)),
    Rtnil = xa_air_l_emit1("pvrn", "b1", "h.null?", [[var, al_car(Rtr)]], al_cdr(Rtr)),
    St25 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Rtnil), Bok, al_car(Brv)), al_cdr(Rtnil)),
    St26 = xa_air_l_open_blk(al_car(Brv), nil, nil, St25),
    Rtvec = xa_air_l_emit1("pvrv", "b1", "h.is", [['imm-kind', "vec"], [var, al_car(Rtr)]], St26),
    St27 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Rtvec), al_car(Brvl), Btr), al_cdr(Rtvec)),
    St28 = xa_air_l_open_blk(al_car(Brvl), nil, nil, St27),
    Rtln = xa_air_l_emit1("pvrl", "val", "h.vec.len", [[var, al_car(Rtr)]], St28),
    K32b = xa_air_l_emit_int(32, al_cdr(Rtln)),
    Rtlck = xa_air_l_emit1("pvrlk", "b1", "h.fx.eq", [[var, al_car(Rtln)], [var, al_car(K32b)]], al_cdr(K32b)),
    _Th1 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Rtlck), Bok, Btr), al_cdr(Rtlck)),
    _Th2 = xa_air_l_finish_guard_blks(Bok, Btr, Bfail, _Th1),
    al_cons(V, _Th2).

%% Emit return type guards for each non-nil guard slot before a function returns.
xa_air_l_apply_retguards_loop(Rvars, Rguards, St, Acc) ->
    case ((Rvars =:= nil orelse Rvars =:= []) orelse (Rguards =:= nil orelse Rguards =:= [])) of
        true -> al_cons(xa_rev_prepend(Acc, Rvars), St);
        false -> case al_null(al_car(Rguards)) of
            true -> xa_air_l_apply_retguards_loop(al_cdr(Rvars), al_cdr(Rguards), St, al_cons(al_car(Rvars), Acc));
            false -> R = xa_air_l_emit_one_retguard(al_car(Rvars), al_car(Rguards), St),
            xa_air_l_apply_retguards_loop(al_cdr(Rvars), al_cdr(Rguards), al_cdr(R), al_cons(al_car(R), Acc))
        end
    end.

%% Classify the current function's tail-call return guard for `rt_tail_guard`: nil (var-results, direct tailcall),
%% `"any"` (MV truncation only), `"<kind>"` (primitive type guard + truncation, which `(pid M)` normalizes into),
%% or `'unsupported` (struct/ADT/`pvec`/tuple/union/MV, all composite checks that need a full post-call guard, and
%% any raw `f64` return, whose caller reads an FP register that no tagged-`val` tail callee writes).
xa_air_l_tail_retguard_kind(St) ->
    Rcnt = xa_air_l_st_retcnt(St),
    Rguards = xa_air_l_st_retguards(St),
    case ((Rcnt < 0) andalso (Rguards =:= nil orelse Rguards =:= [])) of
        true -> nil;
        false -> case (xa_air_l_rcc_cur_rty(St) =:= "f64") of
            true -> unsupported;
            false -> case (Rcnt =:= 1) of
                true -> case (Rguards =:= nil orelse Rguards =:= []) of
                    true -> "any";
                    false -> case al_null(al_cdr(Rguards)) of
                        true -> G0 = al_car(Rguards),
                        case (G0 =:= nil orelse G0 =:= []) of
                            true -> "any";
                            false -> case (G0 =:= "strbuf") of
                                true -> unsupported;
                                false -> case al_truthy(xa_air_l_gk_int_p(G0)) of
                                    true -> unsupported;
                                    false -> case is_list(G0) of
                                        true -> G0;
                                        false -> unsupported
                                    end
                                end
                            end
                        end;
                        false -> unsupported
                    end
                end;
                false -> unsupported
            end
        end
    end.

%% Extract the static or dynamic (`"call"` / join / handler) result-count metadata carried by a lowered
%% value result.
xa_air_l_result_count(Vres) ->
    Count = al_nth(3, Vres),
    case (not (Count =:= nil orelse Count =:= [])) of
        true -> Count;
        false -> case (al_car(Vres) =:= ok) of
            true -> 1;
            false -> xa_list_len(al_nth(1, Vres))
        end
    end.

%% Emit `h.catch.exit` on normal or local-return exit from `catch-return`, attaching result-count
%% metadata for multi-value handlers.
xa_air_l_emit_catch_exit(Handler, Vres, St) ->
    case (Handler =:= nil orelse Handler =:= []) of
        true -> xa_air_l_emit_0("h.catch.exit", nil, St);
        false ->
            Count = xa_air_l_result_count(Vres),
            Args = case (Count =:= "call") of
                true -> [[var, al_car(al_nth(1, Vres))]];
                false -> nil
            end,
            Attrs = [["catch-result-count", Count]],
            xa_air_l_emit_inst(xa_air_mk_inst(nil, "h.catch.exit", Args, nil, nil, Attrs), St)
    end.

%% Coerce a lowered expression result to the caller's expected value arity, or emit return guards and
%% close the block with `ret` in tail position.
xa_air_l_finish_val(Vres, InTail, WantMv, St) ->
    case ((al_car(Vres) =:= err) orelse (al_car(Vres) =:= term)) of
        true -> al_cons(Vres, St);
        false -> case (InTail =:= nil orelse InTail =:= []) of
            true -> Tag = al_car(Vres),
            case ((Tag =:= ok) andalso (WantMv > 1)) of
                true -> Pr = xa_air_l_pad_vals_loop([al_nth(1, Vres)], WantMv, St, nil),
                al_cons([mv, al_car(Pr), nil, 1], al_cdr(Pr));
                false -> case ((Tag =:= mv) andalso (WantMv =:= 1)) of
                    true -> Vs = al_nth(1, Vres),
                    case (is_list(Vs) andalso Vs =/= []) of
                        true -> al_cons([ok, al_car(Vs)], St);
                        false ->
                            Nr = xa_air_l_emit_nil(St),
                            al_cons([ok, al_car(Nr)], al_cdr(Nr))
                    end;
                    false -> al_cons(Vres, St)
                end
            end;
            false -> Rcnt = xa_air_l_st_retcnt(St),
            Vs_1 = case (al_car(Vres) =:= ok) of
                true -> [al_nth(1, Vres)];
                false -> al_nth(1, Vres)
            end,
            Pr_1 = case (Rcnt < 0) of
                true -> al_cons(Vs_1, St);
                false -> case (xa_list_len(Vs_1) < Rcnt) of
                    true -> xa_air_l_pad_vals_loop(Vs_1, Rcnt, St, nil);
                    false -> al_cons(xa_air_l_take_n(Vs_1, Rcnt, nil), St)
                end
            end,
            Rguards = xa_air_l_st_retguards(St),
            Gr0 = case (Rguards =:= nil orelse Rguards =:= []) of
                true -> Pr_1;
                false -> xa_air_l_apply_retguards_loop(al_car(Pr_1), Rguards, al_cdr(Pr_1), nil)
            end,
            Gr = case ((Rcnt =:= 1) andalso
                al_pairp(al_car(Gr0)) andalso
                (xa_air_l_rcc_cur_rty(al_cdr(Gr0)) =:= "f64")) of
                true ->
                    U = xa_air_l_emit1("ur", "f64", "h.f64.unbox", [[var, al_car(al_car(Gr0))]], al_cdr(Gr0)),
                    al_cons([al_car(U)], al_cdr(U));
                false -> Gr0
            end,
            Rvars = al_car(Gr),
            St1 = al_cdr(Gr),
            Attrs = case (Rcnt < 0) of
                true ->
                    case al_null(al_nth(3, Vres)) of
                        true -> al_nth(2, Vres);
                        false -> [["catch-result-count", al_nth(3, Vres)]]
                    end;
                false -> nil
            end,
            Term = xa_air_mk_term("ret", xa_air_l_map_vars(Rvars, nil), nil, Attrs),
            al_cons([term], xa_air_l_close_blk(Term, St1))
        end
    end.

%% True when every non-nil caller return guard slot is implied by the callee's own (identical) declared guard,
%% i.e. a tail call may skip the caller's guard because the callee checks its result itself.
xa_air_l_ret_guards_covered_p(Caller, Callee) ->
    case (Caller =:= nil orelse Caller =:= []) of
        true -> true;
        false -> case (Callee =:= nil orelse Callee =:= []) of
            true -> nil;
            false -> case (al_null(al_car(Caller)) orelse (al_car(Caller) =:= al_car(Callee))) of
                true -> xa_air_l_ret_guards_covered_p(al_cdr(Caller), al_cdr(Callee));
                false -> nil
            end
        end
    end.

%% Slow path of `xa-air-l-apply-retcnt-defs`: rebuilds `d` and updates `fn-sigs` when `rc` or `exact-m` changed.
% local
xa_air_l_apply_retcnt_upd(D, Fname, Rc, Ex, Rest, FnRetMap, ExactM, FnSigs, Acc) ->
    Params = al_nth(1, D),
    Caps = al_nth(3, D),
    Fbip = case (xa_list_len(D) > 10) of
        true -> al_nth(10, D);
        false -> nil
    end,
    Nd = case (Rc =:= al_nth(2, D)) of
        true -> D;
        false ->
            xa_append_fast(
                [
                    Fname,
                    Params,
                    Rc,
                    Caps,
                    al_nth(4, D),
                    al_nth(5, D),
                    al_nth(6, D),
                    al_nth(7, D),
                    al_nth(8, D),
                    al_nth(9, D),
                    Fbip
                ],
                xa_air_l_def_tail(D, 11)
            )
    end,
    Nsigs = xa_sb_put(Fname, [xa_list_len(Params), Rc, Caps, al_nth(7, D), Ex], FnSigs),
    xa_air_l_apply_retcnt_defs(Rest, FnRetMap, ExactM, Nsigs, al_cons(Nd, Acc)).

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

