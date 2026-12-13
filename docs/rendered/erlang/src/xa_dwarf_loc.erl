% [Alien pure view (erlang) | 119 fns, 0 structs | 0 effectful]
% effects: pmap=1
-module(alien_mod).
-export([xa_dwl_param_name/1, xa_dwl_f64_type_p/1, xa_dwl_f64_fn_p/2, xa_dwl_any_f64_p/1, xa_dwl_params/1, xa_dwl_params_loop/2, xa_dwl_inv_all_mask/1, xa_dwl_param_idx/3, xa_dwl_sh_add_pat/2, xa_dwl_sh_add_list/2, xa_dwl_inv_push_exprs/3, xa_dwl_inv_push_let/4, xa_dwl_inv_push_letstar/3, xa_dwl_inv_push_case/3, xa_dwl_inv_push_cond/3, xa_dwl_inv_check_call/5, xa_dwl_inv_walk/5, xa_dwl_fn_inv/3, xa_dwl_call_mask/0, xa_dwl_call_mask_a64/0, xa_dwl_bit/1, xa_dwl_a64_bit/1, xa_dwl_a64_w1/1, xa_dwl_reg/2, xa_dwl_rm/2, xa_dwl_opreg/2, xa_dwl_rm_write/2, xa_dwl_effect/3, xa_dwl_eff_pfx/3, xa_dwl_eff_alu/3, xa_dwl_eff_grp/4, xa_dwl_eff_1b/3, xa_dwl_eff_op/4, xa_dwl_eff_0f/4, xa_dwl_eff_a64_br/1, xa_dwl_eff_a64_imm/1, xa_dwl_eff_a64_reg/1, xa_dwl_eff_a64_ldst/1, xa_dwl_eff_a64_fp/1, xa_dwl_effect_a64/1, xa_dwl_decode_all/6, xa_dwl_x64_rbp_disp/5, xa_dwl_x64_fp_mov/4, xa_dwl_a64_fp_mem_ops/4, xa_dwl_slot_add/3, xa_dwl_slot_kill_rng/4, xa_dwl_slot_kill_inst/9, xa_dwl_slots_inter/3, xa_dwl_slot_has_p/2, xa_dwl_df_init_ps/5, xa_dwl_df_init/3, xa_dwl_ps_kill_varying/4, xa_dwl_st_kill_varying/2, xa_dwl_ps_meet/4, xa_dwl_st_meet/2, xa_dwl_apply_spills/3, xa_dwl_apply_loads/4, xa_dwl_step_one_p/13, xa_dwl_step_ps/14, xa_dwl_step_inst/7, xa_dwl_df_edge/4, xa_dwl_df_edges/6, xa_dwl_x64_pause_p/5, xa_dwl_df_sweep/12, xa_dwl_df_fix/10, xa_dwl_low/2, xa_dwl_not/2, xa_dwl_cs_pref_mask/1, xa_dwl_home_valid_p/2, xa_dwl_pick_home/3, xa_dwl_emit_step/7, xa_dwl_emit_init/2, xa_dwl_emit_finish/2, xa_dwl_emit_sweep/9, xa_dwl_jt_rel_list/4, xa_dwl_target_counts/2, xa_dwl_fn_locs_jt_inv/8, xa_dwl_fn_locs_jt/6, xa_dwl_fn_locs/5, xa_dwl_dwreg/2, xa_dwl_ptr_type_p/1, xa_dwl_expr/2, xa_dwl_expr_ptr/2, xa_dwl_home_expr/3, xa_dwl_loclist/5, xa_dwl_fn_params/7, xa_dwl_cu_params/9, xa_dwl_local_expr/3, xa_dwl_s8/1, xa_dwl_s32/2, xa_dwl_x64_pfx/4, xa_dwl_x64_fp_store_p/5, xa_dwl_x64_rbp_hit_p/8, xa_dwl_a64_fp_store_p/5, xa_dwl_a64_track_x1617/4, xa_dwl_fp_write_mask_x64/3, xa_dwl_fp_write_mask_a64/1, xa_dwl_prev_map/6, xa_dwl_inst_writes_loc_p/5, xa_dwl_jt_addrs/5, xa_dwl_add_jt_targets/4, xa_dwl_nofall_set/5, xa_dwl_frame_teardown_p/2, xa_dwl_local_end_off/10, xa_dwl_a64_prev_x1617/6, xa_dwl_mem_written_p/11, xa_dwl_find_fn_entry/2, xa_dwl_one_loclist/5, xa_dwl_try_one_var/10, xa_dwl_collect_raw_vars/11, xa_dwl_clip_outer/5, xa_dwl_resolve_shadows/3, xa_dwl_emit_var_locs/6, xa_dwl_fn_vars/13, xa_dwl_param_loc_rels/6, xa_dwl_param_type_key/1, xa_dwl_fn_ptypes/2, xa_dwl_fn_params_rel/10, xa_dwl_cu_all/15]).

%% Name of one parameter spec (a symbol, or `(name type ...)`), or nil for `&`-markers and destructuring patterns.
xa_dwl_param_name(P) ->
    case is_atom(P) of
        true -> N = al_str(P),
        case ((al_len(N) =:= 0) orelse (al_at(N, 0) =:= 38)) of
            true -> nil;
            false -> N
        end;
        false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
            true -> xa_dwl_param_name(al_car(P));
            false -> nil
        end
    end.

%% True when a type-table parameter type is an FP/SIMD type (passed in xmm/v0..v7 rather than GPRs; aliases are
%% already resolved there; a refinement keeps the base type at its head).
xa_dwl_f64_type_p(Ty) ->
    case is_list(Ty) of
        true -> ((Ty =:= "f64") orelse
            (Ty =:= "f32") orelse
            (Ty =:= "f64x2") orelse
            (Ty =:= "f32x4") orelse
            (Ty =:= "i64x2") orelse
            (Ty =:= "i32x4") orelse
            (Ty =:= "i16x8") orelse
            (Ty =:= "i8x16"));
        false -> case is_atom(Ty) of
            true -> xa_dwl_f64_type_p(al_str(Ty));
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> xa_dwl_f64_type_p(al_car(Ty));
                false -> nil
            end
        end
    end.

%% True when function `name` has an `f64` parameter according to the type table `ftypes` (name -> `(ptypes . rtype)`).
xa_dwl_f64_fn_p(Name, Ftypes) ->
    Hit = case (Ftypes =:= nil orelse Ftypes =:= []) of
        true -> nil;
        false -> xa_sb_get(Name, Ftypes)
    end,
    case (is_list(Hit) andalso Hit =/= []) of
        true ->
            case al_pairp(al_cdr(Hit)) of true -> xa_dwl_any_f64_p(al_car(al_cdr(Hit))); false -> nil end;
        false -> nil
    end.

%% True when a parameter type list holds an `f64`.
xa_dwl_any_f64_p(Tys) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_dwl_f64_type_p(al_car(Tys))) of
            true -> true;
            false -> xa_dwl_any_f64_p(al_cdr(Tys))
        end
    end.

%% Parameter names of the function table entry `rec`, or nil (none, or not describable).
xa_dwl_params(Rec) ->
    case ((is_list(Rec) andalso Rec =/= []) andalso
        al_pairp(al_cdr(Rec)) andalso
        al_pairp(al_cdr(al_cdr(Rec)))) of
        true -> xa_dwl_params_loop(al_nth(2, Rec), nil);
        false -> nil
    end.

%% Collect the names of the parameter specs `ps`; nil as soon as one cannot be described.
xa_dwl_params_loop(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> N = xa_dwl_param_name(al_car(Ps)),
            case (N =:= nil orelse N =:= []) of
                true -> nil;
                false -> xa_dwl_params_loop(al_cdr(Ps), al_cons(N, Acc))
            end
        end
    end.

%% Bitmask of bits `0..min(n,30)-1` for loop-invariant parameter tracking.
xa_dwl_inv_all_mask(N) ->
    C = case (N < 30) of
        true -> N;
        false -> 30
    end,
    case (C =< 0) of
        true -> 0;
        false -> al_wrap((al_wrap((1 bsl (C band 63))) - 1))
    end.

%% Index of parameter name `nm` in `pnames` starting at `k`, or -1 when absent.
xa_dwl_param_idx(Nm, Pnames, K) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> -1;
        false -> case (Nm =:= al_car(Pnames)) of
            true -> K;
            false -> xa_dwl_param_idx(Nm, al_cdr(Pnames), al_wrap((K + 1)))
        end
    end.

%% Add one bound parameter/variable name from pattern `pat` into shadow map `sh`.
xa_dwl_sh_add_pat(Pat, Sh) ->
    case is_atom(Pat) of
        true -> al_put(Sh, al_str(Pat), true);
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
            true -> al_put(Sh, al_str(al_car(Pat)), true);
            false -> Sh
        end
    end.

%% Add every bound name in parameter/variable list `ps` into shadow map `sh`.
xa_dwl_sh_add_list(Ps, Sh) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Sh;
        false -> xa_dwl_sh_add_list(al_cdr(Ps), xa_dwl_sh_add_pat(al_car(Ps), Sh))
    end.

%% Push each expression in `es` paired with shadow map `sh` onto worklist `wl`.
xa_dwl_inv_push_exprs(Es, Sh, Wl) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> Wl;
        false -> xa_dwl_inv_push_exprs(al_cdr(Es), Sh, al_cons(al_cons(al_car(Es), Sh), Wl))
    end.

%% Push `let` binding init expressions under outer `sh` and collect bound names into `sh1`: `(wl . sh1)`.
xa_dwl_inv_push_let(Bnds, Sh, Wl, Sh1) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_cons(Wl, Sh1);
        false ->
            B = al_car(Bnds),
            case (is_list(B) andalso B =/= []) of
                true ->
                    xa_dwl_inv_push_let(
                        al_cdr(Bnds),
                        Sh,
                        xa_dwl_inv_push_exprs(al_cdr(B), Sh, Wl),
                        xa_dwl_sh_add_pat(al_car(B), Sh1)
                    );
                false -> xa_dwl_inv_push_let(al_cdr(Bnds), Sh, Wl, xa_dwl_sh_add_pat(B, Sh1))
            end
    end.

%% Push `let*` binding init expressions sequentially under cumulative `sh`: `(wl . sh1)`.
xa_dwl_inv_push_letstar(Bnds, Sh, Wl) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_cons(Wl, Sh);
        false ->
            B = al_car(Bnds),
            case (is_list(B) andalso B =/= []) of
                true ->
                    xa_dwl_inv_push_letstar(
                        al_cdr(Bnds),
                        xa_dwl_sh_add_pat(al_car(B), Sh),
                        xa_dwl_inv_push_exprs(al_cdr(B), Sh, Wl)
                    );
                false -> xa_dwl_inv_push_letstar(al_cdr(Bnds), xa_dwl_sh_add_pat(B, Sh), Wl)
            end
    end.

%% Push `case` clause bodies (skipping datum tags) under `sh` onto `wl`.
xa_dwl_inv_push_case(Cls, Sh, Wl) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Wl;
        false ->
            C = al_car(Cls),
            xa_dwl_inv_push_case(
                al_cdr(Cls),
                Sh,
                case (is_list(C) andalso C =/= []) of
                    true -> xa_dwl_inv_push_exprs(al_cdr(C), Sh, Wl);
                    false -> Wl
                end
            )
    end.

%% Push `cond` clause expressions under `sh` onto `wl`.
xa_dwl_inv_push_cond(Cls, Sh, Wl) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Wl;
        false ->
            C = al_car(Cls),
            xa_dwl_inv_push_cond(
                al_cdr(Cls),
                Sh,
                case (is_list(C) andalso C =/= []) of
                    true -> xa_dwl_inv_push_exprs(C, Sh, Wl);
                    false -> Wl
                end
            )
    end.

%% Clear bit `k` in `inv` for every self-call argument that is not the unshadowed parameter `p_k` (0 on arity mismatch).
xa_dwl_inv_check_call(Args, Pnames, K, Sh, Inv) ->
    case ((Args =:= nil orelse Args =:= []) andalso (Pnames =:= nil orelse Pnames =:= [])) of
        true -> Inv;
        false -> case ((not (is_list(Args) andalso Args =/= [])) orelse (not (is_list(Pnames) andalso Pnames =/= []))) of
            true -> 0;
            false -> A = al_car(Args),
            Pn = al_car(Pnames),
            Same = (is_atom(A) andalso (al_str(A) =:= Pn) andalso (not maps:is_key(Pn, Sh))),
            Inv1 = case (al_truthy(Same) orelse (K >= 30)) of
                true -> Inv;
                false -> (Inv band (xa_dwl_bit(K) bxor 1073741823))
            end,
            xa_dwl_inv_check_call(al_cdr(Args), al_cdr(Pnames), al_wrap((K + 1)), Sh, Inv1)
        end
    end.

%% Iterative tail-recursive AST walk computing `(inv-mask . mut-mask)` for function `fname` with `pnames`.
%% A parameter stays in `inv-mask` only if never `setq`'d and passed unchanged in every self-call; fails closed.
xa_dwl_inv_walk(Wl, Fname, Pnames, Inv, Mut) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> al_cons(Inv, Mut);
        false ->
            Item = al_car(Wl),
            Expr = al_car(Item),
            Sh = al_cdr(Item),
            Rest = al_cdr(Wl),
            case (not (is_list(Expr) andalso Expr =/= [])) of
                true -> xa_dwl_inv_walk(Rest, Fname, Pnames, Inv, Mut);
                false -> case is_atom(al_car(Expr)) of
                    true -> Hn = string:lowercase(al_str(al_car(Expr))),
                    Args = al_cdr(Expr),
                    case (Hn =:= "quote") of
                        true -> xa_dwl_inv_walk(Rest, Fname, Pnames, Inv, Mut);
                        false -> case ((Hn =:= "setq") orelse (Hn =:= "__xa_setq")) of
                            true -> Vs = case ((is_list(Args) andalso Args =/= []) andalso is_atom(al_car(Args))) of
                                true -> al_str(al_car(Args));
                                false -> nil
                            end,
                            Idx = case ((not (Vs =:= nil orelse Vs =:= [])) andalso (not maps:is_key(Vs, Sh))) of
                                true -> xa_dwl_param_idx(Vs, Pnames, 0);
                                false -> -1
                            end,
                            Bit = case ((Idx >= 0) andalso (Idx < 30)) of
                                true -> xa_dwl_bit(Idx);
                                false -> 0
                            end,
                            Inv1 = (Inv band (Bit bxor 1073741823)),
                            Mut1 = (Mut bor Bit),
                            Wl1 = case (is_list(Args) andalso Args =/= []) of
                                true -> xa_dwl_inv_push_exprs(al_cdr(Args), Sh, Rest);
                                false -> Rest
                            end,
                            xa_dwl_inv_walk(Wl1, Fname, Pnames, Inv1, Mut1);
                            false -> case ((Hn =:= "let") orelse (Hn =:= "par-let")) of
                                true -> case (is_list(Args) andalso Args =/= []) of
                                    true ->
                                        Lr = xa_dwl_inv_push_let(al_car(Args), Sh, Rest, Sh),
                                        Wl1_1 = xa_dwl_inv_push_exprs(al_cdr(Args), al_cdr(Lr), al_car(Lr)),
                                        xa_dwl_inv_walk(Wl1_1, Fname, Pnames, Inv, Mut);
                                    false -> xa_dwl_inv_walk(Rest, Fname, Pnames, Inv, Mut)
                                end;
                                false -> case (Hn =:= "let*") of
                                    true -> case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            Lr_1 = xa_dwl_inv_push_letstar(al_car(Args), Sh, Rest),
                                            Wl1_2 = xa_dwl_inv_push_exprs(al_cdr(Args), al_cdr(Lr_1), al_car(Lr_1)),
                                            xa_dwl_inv_walk(Wl1_2, Fname, Pnames, Inv, Mut);
                                        false -> xa_dwl_inv_walk(Rest, Fname, Pnames, Inv, Mut)
                                    end;
                                    false -> case ((Hn =:= "lambda") orelse (Hn =:= "fn")) of
                                        true -> case (is_list(Args) andalso Args =/= []) of
                                            true ->
                                                Wl1_3 = xa_dwl_inv_push_exprs(al_cdr(Args), xa_dwl_sh_add_list(al_car(Args), Sh), Rest),
                                                xa_dwl_inv_walk(Wl1_3, Fname, Pnames, Inv, Mut);
                                            false -> xa_dwl_inv_walk(Rest, Fname, Pnames, Inv, Mut)
                                        end;
                                        false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind") orelse (Hn =:= "multiple-value-bind")) of
                                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                true ->
                                                    Wl1_4 = al_cons(al_cons(al_car(al_cdr(Args)), Sh), Rest),
                                                    Wl2 = xa_dwl_inv_push_exprs(al_cdr(al_cdr(Args)), xa_dwl_sh_add_list(al_car(Args), Sh), Wl1_4),
                                                    xa_dwl_inv_walk(Wl2, Fname, Pnames, Inv, Mut);
                                                false -> xa_dwl_inv_walk(Rest, Fname, Pnames, Inv, Mut)
                                            end;
                                            false -> case (Hn =:= "case") of
                                                true -> case (is_list(Args) andalso Args =/= []) of
                                                    true ->
                                                        xa_dwl_inv_walk(
                                                            xa_dwl_inv_push_case(al_cdr(Args), Sh, al_cons(al_cons(al_car(Args), Sh), Rest)),
                                                            Fname,
                                                            Pnames,
                                                            Inv,
                                                            Mut
                                                        );
                                                    false -> xa_dwl_inv_walk(Rest, Fname, Pnames, Inv, Mut)
                                                end;
                                                false -> case (Hn =:= "cond") of
                                                    true -> xa_dwl_inv_walk(xa_dwl_inv_push_cond(Args, Sh, Rest), Fname, Pnames, Inv, Mut);
                                                    false -> case ((Hn =:= "funcall") orelse (Hn =:= "apply")) of
                                                        true -> Inv1_1 = case ((is_list(Args) andalso Args =/= []) andalso
                                                            is_atom(al_car(Args)) andalso
                                                            (string:lowercase(al_str(al_car(Args))) =:= Fname) andalso
                                                            (not maps:is_key(al_str(al_car(Args)), Sh))) of
                                                            true -> 0;
                                                            false -> Inv
                                                        end,
                                                        xa_dwl_inv_walk(xa_dwl_inv_push_exprs(Args, Sh, Rest), Fname, Pnames, Inv1_1, Mut);
                                                        false -> Inv1_2 = case ((Hn =:= Fname) andalso (not maps:is_key(al_str(al_car(Expr)), Sh))) of
                                                            true -> xa_dwl_inv_check_call(Args, Pnames, 0, Sh, Inv);
                                                            false -> Inv
                                                        end,
                                                        xa_dwl_inv_walk(xa_dwl_inv_push_exprs(Args, Sh, Rest), Fname, Pnames, Inv1_2, Mut)
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> xa_dwl_inv_walk(
                        xa_dwl_inv_push_exprs(al_cdr(Expr), Sh, al_cons(al_cons(al_car(Expr), Sh), Rest)),
                        Fname,
                        Pnames,
                        Inv,
                        Mut
                    )
                end
            end
    end.

%% Compute `(inv-mask . mut-mask)` for function `fname` from its `funs` record `rec` and `pnames`; fails closed `(0 . 0)`.
xa_dwl_fn_inv(Fname, Rec, Pnames) ->
    case (is_list(Fname) andalso
        (is_list(Rec) andalso Rec =/= []) andalso
        al_pairp(al_cdr(Rec)) andalso
        al_pairp(al_cdr(al_cdr(Rec))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Rec)))) andalso
        (not al_null(al_nth(3, Rec)))) of
        true ->
            xa_dwl_inv_walk(
                [al_cons(al_nth(3, Rec), #{})],
                string:lowercase(Fname),
                Pnames,
                xa_dwl_inv_all_mask(al_len(Pnames)),
                0
            );
        false -> al_cons(0, 0)
    end.

%% Mask of the x86-64 registers a call may change: rax, rcx, rdx, rsi, rdi and r8-r11 (rbx, r14 and r15 are
%% preserved, r12, r13, rbp and rsp pinned).
xa_dwl_call_mask() ->
    4039.

%% Mask of the AArch64 registers a call may change: x0..x18, x26, x27 and x30 (x19..x25, x28 and x29 survive calls).
xa_dwl_call_mask_a64() ->
    1275592703.

%% Bit of hardware register `r`.
xa_dwl_bit(R) ->
    al_wrap((1 bsl (R band 63))).

%% Bit of AArch64 GPR `r` (0 for xzr/sp = 31).
xa_dwl_a64_bit(R) ->
    case ((R < 0) orelse (R >= 31)) of
        true -> 0;
        false -> al_wrap((1 bsl (R band 63)))
    end.

%% Write-mask effect for a single AArch64 destination GPR `r` (xzr/sp writes no tracked register).
xa_dwl_a64_w1(R) ->
    [1, xa_dwl_a64_bit(R)].

%% ModRM reg field extended by REX.R.
xa_dwl_reg(M, Rex) ->
    (((M bsr 3) band 7) bor case ((Rex band 4) =:= 0) of
    true -> 0;
    false -> 8
end).

%% ModRM rm field extended by REX.B.
xa_dwl_rm(M, Rex) ->
    ((M band 7) bor case ((Rex band 1) =:= 0) of
    true -> 0;
    false -> 8
end).

%% Register in the low three opcode bits, extended by REX.B.
xa_dwl_opreg(Op, Rex) ->
    ((Op band 7) bor case ((Rex band 1) =:= 0) of
    true -> 0;
    false -> 8
end).

%% Write effect on the rm operand: its register when the operand is a register (mod 3), nothing for memory.
xa_dwl_rm_write(M, Rex) ->
    [
        1,
        case ((M bsr 6) =:= 3) of
            true -> xa_dwl_bit(xa_dwl_rm(M, Rex));
            false -> 0
        end
    ].

%% Effect of the instruction `[i, end)` of `s` (decoded length known).
xa_dwl_effect(S, I, End) ->
    xa_dwl_eff_pfx(S, I, End).

%% Skip legacy prefixes, then a REX byte, and classify the opcode.
xa_dwl_eff_pfx(S, I, End) ->
    case (I >= End) of
        true -> [4];
        false ->
            B = al_at(S, I),
            case al_truthy(xa_dwc_legacy_pfx_p(B)) of
                true -> xa_dwl_eff_pfx(S, al_wrap((I + 1)), End);
                false -> case ((B >= 64) andalso (B =< 79)) of
                    true -> xa_dwl_eff_op(S, al_wrap((I + 1)), End, B);
                    false -> xa_dwl_eff_op(S, I, End, 0)
                end
            end
    end.

%% ALU block `00`-`3F`: rows 0-6 write their destination, `cmp` (row 7) writes nothing.
xa_dwl_eff_alu(Op, M, Rex) ->
    Lo = (Op band 7),
    case (Lo >= 6) of
        true -> [4];
        false -> case ((Op band 56) =:= 56) of
            true -> [1, 0];
            false -> case (Lo < 2) of
                true -> xa_dwl_rm_write(M, Rex);
                false -> case (Lo < 4) of
                    true -> [1, xa_dwl_bit(xa_dwl_reg(M, Rex))];
                    false -> [1, 1]
                end
            end
        end
    end.

%% Groups `F6`/`F7` (test, not, neg, mul/imul/div/idiv) and `FE`/`FF` (inc, dec, call, jmp, push) by ModRM reg `g`.
xa_dwl_eff_grp(Op, G, M, Rex) ->
    case (Op < 254) of
        true -> case (G < 2) of
            true -> [1, 0];
            false -> case (G < 4) of
                true -> xa_dwl_rm_write(M, Rex);
                false -> [1, 5]
            end
        end;
        false -> case (G < 2) of
            true -> xa_dwl_rm_write(M, Rex);
            false -> case (G < 4) of
                true -> [3];
                false -> case (G < 6) of
                    true -> [0];
                    false -> case (G =:= 6) of
                        true -> [1, 0];
                        false -> [4]
                    end
                end
            end
        end
    end.

%% One-byte opcodes `40`-`FF`.
xa_dwl_eff_1b(Op, M, Rex) ->
    W = (not ((Rex band 8) =:= 0)),
    Mod3 = ((M bsr 6) =:= 3),
    Reg = xa_dwl_reg(M, Rex),
    case ((Op >= 80) andalso (Op =< 87)) of
        true -> [1, 0];
        false -> case ((Op >= 88) andalso (Op =< 95)) of
            true -> [1, xa_dwl_bit(xa_dwl_opreg(Op, Rex))];
            false -> case ((Op =:= 104) orelse
                (Op =:= 106) orelse
                (Op =:= 132) orelse
                (Op =:= 133) orelse
                (Op =:= 168) orelse
                (Op =:= 169)) of
                true -> [1, 0];
                false -> case ((Op =:= 105) orelse (Op =:= 107) orelse (Op =:= 138) orelse (Op =:= 141)) of
                    true -> [1, xa_dwl_bit(Reg)];
                    false -> case ((Op >= 112) andalso (Op =< 127)) of
                        true -> [1, 0];
                        false -> case ((Op >= 128) andalso (Op =< 131)) of
                            true -> case (((M bsr 3) band 7) =:= 7) of
                                true -> [1, 0];
                                false -> xa_dwl_rm_write(M, Rex)
                            end;
                            false -> case ((Op =:= 134) orelse (Op =:= 135)) of
                                true -> [
                                    1,
                                    (xa_dwl_bit(Reg) bor case al_truthy(Mod3) of
                                        true -> xa_dwl_bit(xa_dwl_rm(M, Rex));
                                        false -> 0
                                    end)
                                ];
                                false -> case (Op =:= 136) of
                                    true -> xa_dwl_rm_write(M, Rex);
                                    false -> case (Op =:= 137) of
                                        true -> case (al_truthy(Mod3) andalso al_truthy(W)) of
                                            true -> [2, xa_dwl_rm(M, Rex), Reg];
                                            false -> xa_dwl_rm_write(M, Rex)
                                        end;
                                        false -> case (Op =:= 139) of
                                            true -> case (al_truthy(Mod3) andalso al_truthy(W)) of
                                                true -> [2, Reg, xa_dwl_rm(M, Rex)];
                                                false -> [1, xa_dwl_bit(Reg)]
                                            end;
                                            false -> case ((Op >= 144) andalso (Op =< 151)) of
                                                true -> R = xa_dwl_opreg(Op, Rex),
                                                case (R =:= 0) of
                                                    true -> [1, 0];
                                                    false -> [1, (1 bor xa_dwl_bit(R))]
                                                end;
                                                false -> case (Op =:= 152) of
                                                    true -> [1, 1];
                                                    false -> case (Op =:= 153) of
                                                        true -> [1, 4];
                                                        false -> case ((Op >= 176) andalso (Op =< 191)) of
                                                            true -> [1, xa_dwl_bit(xa_dwl_opreg(Op, Rex))];
                                                            false -> case ((Op =:= 192) orelse
                                                                (Op =:= 193) orelse
                                                                ((Op >= 208) andalso (Op =< 211)) orelse
                                                                (Op =:= 198) orelse
                                                                (Op =:= 199)) of
                                                                true -> xa_dwl_rm_write(M, Rex);
                                                                false -> case ((Op =:= 194) orelse
                                                                    (Op =:= 195) orelse
                                                                    (Op =:= 204) orelse
                                                                    (Op =:= 205) orelse
                                                                    (Op =:= 233) orelse
                                                                    (Op =:= 235)) of
                                                                    true -> [0];
                                                                    false -> case (Op =:= 201) of
                                                                        true -> [1, 48];
                                                                        false -> case (Op =:= 232) of
                                                                            true -> [3];
                                                                            false -> case ((Op =:= 246) orelse (Op =:= 247) orelse (Op =:= 254) orelse (Op =:= 255)) of
                                                                                true -> xa_dwl_eff_grp(Op, ((M bsr 3) band 7), M, Rex);
                                                                                false -> [4]
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Opcode at `i` (after prefixes and REX `rex`).
xa_dwl_eff_op(S, I, End, Rex) ->
    case (I >= End) of
        true -> [4];
        false ->
            Op = al_at(S, I),
            M = case (al_wrap((I + 1)) < End) of
                true -> al_at(S, al_wrap((I + 1)));
                false -> 0
            end,
            case (Op =:= 15) of
                true -> xa_dwl_eff_0f(S, al_wrap((I + 1)), End, Rex);
                false -> case (Op < 64) of
                    true -> xa_dwl_eff_alu(Op, M, Rex);
                    false -> xa_dwl_eff_1b(Op, M, Rex)
                end
            end
    end.

%% Two-byte opcodes `0F xx`: the general-register forms used by the code generator and the SSE forms whose only
%% destination is a vector register (or memory or flags).
xa_dwl_eff_0f(S, I, End, Rex) ->
    case (I >= End) of
        true -> [4];
        false ->
            Op = al_at(S, I),
            M = case (al_wrap((I + 1)) < End) of
                true -> al_at(S, al_wrap((I + 1)));
                false -> 0
            end,
            Reg = xa_dwl_reg(M, Rex),
            case (Op =:= 5) of
                true -> [1, 2051];
                false -> case (Op =:= 11) of
                    true -> [0];
                    false -> case ((Op =:= 31) orelse (Op =:= 163) orelse ((Op >= 128) andalso (Op =< 143))) of
                        true -> [1, 0];
                        false -> case (Op =:= 49) of
                            true -> [1, 5];
                            false -> case (Op =:= 162) of
                                true -> [1, 15];
                                false -> case (((Op >= 64) andalso (Op =< 79)) orelse
                                    (Op =:= 175) orelse
                                    (Op =:= 182) orelse
                                    (Op =:= 183) orelse
                                    (Op =:= 190) orelse
                                    (Op =:= 191) orelse
                                    (Op =:= 188) orelse
                                    (Op =:= 189) orelse
                                    (Op =:= 184) orelse
                                    (Op =:= 44) orelse
                                    (Op =:= 45) orelse
                                    (Op =:= 80) orelse
                                    (Op =:= 197) orelse
                                    (Op =:= 215)) of
                                    true -> [1, xa_dwl_bit(Reg)];
                                    false -> case (((Op >= 144) andalso (Op =< 159)) orelse
                                        (Op =:= 171) orelse
                                        (Op =:= 179) orelse
                                        (Op =:= 187) orelse
                                        (Op =:= 164) orelse
                                        (Op =:= 165) orelse
                                        (Op =:= 172) orelse
                                        (Op =:= 173) orelse
                                        (Op =:= 126)) of
                                        true -> xa_dwl_rm_write(M, Rex);
                                        false -> case (Op =:= 186) of
                                            true -> case (((M bsr 3) band 7) =:= 4) of
                                                true -> [1, 0];
                                                false -> xa_dwl_rm_write(M, Rex)
                                            end;
                                            false -> case ((Op >= 200) andalso (Op =< 207)) of
                                                true -> [1, xa_dwl_bit(xa_dwl_opreg(Op, Rex))];
                                                false -> case ((Op =:= 16) orelse
                                                    (Op =:= 17) orelse
                                                    (Op =:= 40) orelse
                                                    (Op =:= 41) orelse
                                                    (Op =:= 46) orelse
                                                    (Op =:= 47) orelse
                                                    ((Op >= 81) andalso (Op =< 95)) orelse
                                                    (Op =:= 110) orelse
                                                    (Op =:= 194) orelse
                                                    (Op =:= 198) orelse
                                                    (Op =:= 214) orelse
                                                    (Op =:= 127) orelse
                                                    (Op =:= 111)) of
                                                    true -> [1, 0];
                                                    false -> [4]
                                                end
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

%% AArch64 branch, exception and system register effects.
xa_dwl_eff_a64_br(W) ->
    case ((W band 4227858432) =:= 335544320) of
        true -> [0];
        false -> case ((W band 4227858432) =:= 2483027968) of
            true -> [3];
            false -> case (((W band 4278190096) =:= 1409286144) orelse
                ((W band 2113929216) =:= 872415232) orelse
                ((W band 2113929216) =:= 905969664)) of
                true -> [1, 0];
                false -> case ((W band 4294966303) =:= 3592355840) of
                    true -> [0];
                    false -> case ((W band 4294966303) =:= 3594452992) of
                        true -> [3];
                        false -> case ((W band 4294966303) =:= 3596550144) of
                            true -> [0];
                            false -> case (((W band 4292870175) =:= 3558866944) orelse ((W bsr 16) =:= 0)) of
                                true -> [0];
                                false -> case ((((W band 4294967071) =:= 3573751839) andalso (W =< 3573751999)) orelse
                                    ((W band 4294967103) =:= 3573752863) orelse
                                    (W =:= 3573752479) orelse
                                    ((W band 4294963231) =:= 3573755935)) of
                                    true -> [1, 0];
                                    false -> case ((W band 4293918720) =:= 3576692736) of
                                        true -> xa_dwl_a64_w1((W band 31));
                                        false -> [4]
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% AArch64 data-processing immediate register effects.
xa_dwl_eff_a64_imm(W) ->
    Rd = (W band 31),
    Rn = ((W bsr 5) band 31),
    case (((W band 4294966272) =:= 2432696320) andalso (Rd < 31) andalso (Rn < 31)) of
        true -> [2, Rd, Rn];
        false -> case (((W band 520093696) =:= 268435456) orelse
            ((W band 520093696) =:= 285212672) orelse
            ((W band 528482304) =:= 301989888) orelse
            ((W band 528482304) =:= 310378496) orelse
            ((W band 528482304) =:= 318767104) orelse
            ((W band 528482304) =:= 327155712)) of
            true -> xa_dwl_a64_w1(Rd);
            false -> [4]
        end
    end.

%% AArch64 data-processing register effects (GPR instructions).
xa_dwl_eff_a64_reg(W) ->
    Rd = (W band 31),
    Rm = ((W bsr 16) band 31),
    case ((W band 4292935648) =:= 2852127712) of
        true -> case ((Rd < 31) andalso (Rm < 31)) of
            true -> [2, Rd, Rm];
            false -> xa_dwl_a64_w1(Rd)
        end;
        false -> case ((W band 534773760) =:= 440401920) of
            true -> [1, 0];
            false -> xa_dwl_a64_w1(Rd)
        end
    end.

%% AArch64 load/store register effects (pairs, single-reg unscaled/scaled/reg-offset, literals).
xa_dwl_eff_a64_ldst(W) ->
    Rt = (W band 31),
    Rn = ((W bsr 5) band 31),
    Rt2 = ((W bsr 10) band 31),
    V = (not ((W band 67108864) =:= 0)),
    case ((W band 973078528) =:= 671088640) of
        true -> Load = (not ((W band 4194304) =:= 0)),
        Idx = ((W bsr 23) band 3),
        Wb = ((Idx =:= 1) orelse (Idx =:= 3)),
        M0 = case (al_truthy(Load) andalso (not al_truthy(V))) of
            true -> (xa_dwl_a64_bit(Rt) bor xa_dwl_a64_bit(Rt2));
            false -> 0
        end,
        [
            1,
            case al_truthy(Wb) of
                true -> (M0 bor xa_dwl_a64_bit(Rn));
                false -> M0
            end
        ];
        false -> case (((W band 991952896) =:= 941621248) andalso (not ((W band 3072) =:= 2048))) of
            true -> [4];
            false -> case (((W band 989855744) =:= 939524096) orelse ((W band 989855744) =:= 956301312)) of
                true -> Opc = ((W bsr 22) band 3),
                Wb_1 = ((W band 18875392) =:= 1024),
                M0_1 = case ((not al_truthy(V)) andalso (not (Opc =:= 0))) of
                    true -> xa_dwl_a64_bit(Rt);
                    false -> 0
                end,
                [
                    1,
                    case al_truthy(Wb_1) of
                        true -> (M0_1 bor xa_dwl_a64_bit(Rn));
                        false -> M0_1
                    end
                ];
                false -> case ((W band 989855744) =:= 402653184) of
                    true -> case al_truthy(V) of
                        true -> [1, 0];
                        false -> xa_dwl_a64_w1(Rt)
                    end;
                    false -> [4]
                end
            end
        end
    end.

%% AArch64 scalar FP and Advanced SIMD register effects (vector-only ops write no GPR; FP/SIMD-to-GPR writes Rd).
xa_dwl_eff_a64_fp(W) ->
    case (((W band 1595935744) =:= 505415680) orelse
        ((W band 1595964416) =:= 505430016) orelse
        ((W band 1593835520) =:= 520093696) orelse
        ((W band 1595935744) =:= 505416704) orelse
        ((W band 1595939840) =:= 505417728) orelse
        ((W band 1595948032) =:= 505421824)) of
        true -> [1, 0];
        false -> case ((W band 520093696) =:= 234881024) of
            true -> case (((W band 3219192832) =:= 234892288) orelse ((W band 3219192832) =:= 234896384)) of
                true -> xa_dwl_a64_w1((W band 31));
                false -> [1, 0]
            end;
            false -> xa_dwl_a64_w1((W band 31))
        end
    end.

%% General-register effect of one 32-bit AArch64 instruction word `w`.
xa_dwl_effect_a64(W) ->
    Op0 = ((W bsr 25) band 15),
    case ((Op0 band 14) =:= 10) of
        true -> xa_dwl_eff_a64_br(W);
        false -> case ((Op0 band 14) =:= 8) of
            true -> xa_dwl_eff_a64_imm(W);
            false -> case ((Op0 band 5) =:= 4) of
                true -> xa_dwl_eff_a64_ldst(W);
                false -> case ((Op0 band 7) =:= 5) of
                    true -> xa_dwl_eff_a64_reg(W);
                    false -> case ((Op0 band 7) =:= 7) of
                        true -> xa_dwl_eff_a64_fp(W);
                        false -> case ((W bsr 16) =:= 0) of
                            true -> [0];
                            false -> [4]
                        end
                    end
                end
            end
        end
    end.

%% Decode every instruction in `[i, end)` of `s` into `(ok . ascending-rel-pk-list)`.
xa_dwl_decode_all(S, I, End, Base, Acc, A64) ->
    case (I >= End) of
        true -> al_cons((I =:= End), lists:reverse(Acc));
        false ->
            Pk = case al_truthy(A64) of
                true -> xa_dwa_decode(S, I, End);
                false -> xa_dwc_decode(S, I, End)
            end,
            case (Pk =:= 0) of
                true -> [nil];
                false ->
                    xa_dwl_decode_all(
                        S,
                        al_wrap((I + xa_dwc_pk_len(Pk))),
                        End,
                        Base,
                        al_cons(al_cons(al_wrap((I - Base)), Pk), Acc),
                        A64
                    )
            end
    end.

%% Extract exact signed displacement `disp` when x86-64 ModRM `m` at `mi` addresses `[rbp + disp]` with no index.
xa_dwl_x64_rbp_disp(S, Mi, End, M, Rex) ->
    Md = (M bsr 6),
    Rm = (M band 7),
    case (not ((Rex band 1) =:= 0)) of
        true -> nil;
        false -> case (Rm =:= 5) of
            true -> case ((Md =:= 1) andalso (al_wrap((Mi + 1)) < End)) of
                true -> xa_dwl_s8(al_at(S, al_wrap((Mi + 1))));
                false -> case ((Md =:= 2) andalso (al_wrap((Mi + 4)) < End)) of
                    true -> xa_dwl_s32(S, al_wrap((Mi + 1)));
                    false -> nil
                end
            end;
            false -> case ((Rm =:= 4) andalso ((Md =:= 1) orelse (Md =:= 2)) andalso (al_wrap((Mi + 1)) < End)) of
                true -> Sib = al_at(S, al_wrap((Mi + 1))),
                case ((not ((Sib band 7) =:= 5)) orelse
                    (not ((Rex band 2) =:= 0)) orelse
                    (not (((Sib bsr 3) band 7) =:= 4))) of
                    true -> nil;
                    false -> case ((Md =:= 1) andalso (al_wrap((Mi + 2)) < End)) of
                        true -> xa_dwl_s8(al_at(S, al_wrap((Mi + 2))));
                        false -> case ((Md =:= 2) andalso (al_wrap((Mi + 5)) < End)) of
                            true -> xa_dwl_s32(S, al_wrap((Mi + 2)));
                            false -> nil
                        end
                    end
                end;
                false -> nil
            end
        end
    end.

%% Decode x86-64 64-bit `mov %reg, disp(%rbp)` (want-op = 137) or `mov disp(%rbp), %reg` (want-op = 139): `(reg . disp)` or nil.
xa_dwl_x64_fp_mov(S, I, End, WantOp) ->
    Pf = xa_dwl_x64_pfx(S, I, End, nil),
    Oi = al_at(Pf, 0),
    Rex = al_at(Pf, 1),
    case ((al_wrap((Oi + 1)) >= End) orelse ((Rex band 8) =:= 0) orelse (not (al_at(S, Oi) =:= WantOp))) of
        true -> nil;
        false ->
            Mi = al_wrap((Oi + 1)),
            M = al_at(S, Mi),
            D = xa_dwl_x64_rbp_disp(S, Mi, End, M, Rex),
            case (D =:= nil orelse D =:= []) of
                true -> nil;
                false -> al_cons(xa_dwl_reg(M, Rex), D)
            end
    end.

%% Decode AArch64 64-bit GPR store (`stur`/`str`/`stp`) or load (`ldur`/`ldr`/`ldp`) relative to `x29`/`x16`/`x17`:
%% returns list of `(reg . fp-off)` pairs or nil.
xa_dwl_a64_fp_mem_ops(W, X16o, X17o, LoadP) ->
    Rn = ((W bsr 5) band 31),
    Boff = case (Rn =:= 29) of
        true -> 0;
        false -> case (Rn =:= 16) of
            true -> X16o;
            false -> case (Rn =:= 17) of
                true -> X17o;
                false -> nil
            end
        end
    end,
    case (Boff =:= nil orelse Boff =:= []) of
        true -> nil;
        false ->
            Rt = (W band 31),
            Rt2 = ((W bsr 10) band 31),
            case ((W band 4292873216) =:= case al_truthy(LoadP) of
                true -> 4164943872;
                false -> 4160749568
            end) of
                true -> Imm9 = ((W bsr 12) band 511),
                D = al_wrap((Boff + case (Imm9 >= 256) of
    true -> al_wrap((Imm9 - 512));
    false -> Imm9
end)),
                case ((not al_truthy(LoadP)) orelse (Rt < 31)) of
                    true -> [al_cons(Rt, D)];
                    false -> nil
                end;
                false -> case ((W band 4290772992) =:= case al_truthy(LoadP) of
                    true -> 4181721088;
                    false -> 4177526784
                end) of
                    true -> D_1 = al_wrap((Boff + al_wrap((8 * ((W bsr 10) band 4095))))),
                    case ((not al_truthy(LoadP)) orelse (Rt < 31)) of
                        true -> [al_cons(Rt, D_1)];
                        false -> nil
                    end;
                    false -> case ((W band 4290772992) =:= case al_truthy(LoadP) of
                        true -> 2839543808;
                        false -> 2835349504
                    end) of
                        true -> Imm7 = ((W bsr 15) band 127),
                        D_2 = al_wrap((Boff + al_wrap((8 * case (Imm7 >= 64) of
    true -> al_wrap((Imm7 - 128));
    false -> Imm7
end)))),
                        A1 = case ((not al_truthy(LoadP)) orelse (Rt2 < 31)) of
                            true -> [al_cons(Rt2, al_wrap((D_2 + 8)))];
                            false -> nil
                        end,
                        case ((not al_truthy(LoadP)) orelse (Rt < 31)) of
                            true -> al_cons(al_cons(Rt, D_2), A1);
                            false -> A1
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Insert integer `x` into ascending deduplicated list `xs`.
xa_dwl_slot_add(Xs, X, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_dwc_rev_onto(Acc, [X]);
        false -> case (al_car(Xs) =:= X) of
            true -> xa_dwc_rev_onto(Acc, Xs);
            false -> case (al_car(Xs) > X) of
                true -> xa_dwc_rev_onto(Acc, al_cons(X, Xs));
                false -> xa_dwl_slot_add(al_cdr(Xs), X, al_cons(al_car(Xs), Acc))
            end
        end
    end.

%% Remove any slot in `xs` overlapping `[lo, hi)`.
xa_dwl_slot_kill_rng(Xs, Lo, Hi, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(Xs) < Hi) andalso (al_wrap((al_car(Xs) + 8)) > Lo)) of
            true -> xa_dwl_slot_kill_rng(al_cdr(Xs), Lo, Hi, Acc);
            false -> xa_dwl_slot_kill_rng(al_cdr(Xs), Lo, Hi, al_cons(al_car(Xs), Acc))
        end
    end.

%% Remove any slot in `xs` that instruction `[i, end)` / `w` may overwrite.
xa_dwl_slot_kill_inst(Xs, S, I, End, W, X16o, X17o, A64, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sl = al_car(Xs),
            Hit = case al_truthy(A64) of
                true -> xa_dwl_a64_fp_store_p(W, Sl, X16o, X17o, nil);
                false -> xa_dwl_x64_fp_store_p(S, I, End, Sl, nil)
            end,
            xa_dwl_slot_kill_inst(
                al_cdr(Xs),
                S,
                I,
                End,
                W,
                X16o,
                X17o,
                A64,
                case al_truthy(Hit) of
                    true -> Acc;
                    false -> al_cons(Sl, Acc)
                end
            )
    end.

%% Intersect two ascending integer lists `a` and `b`.
xa_dwl_slots_inter(A, B, Acc) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_car(A) =:= al_car(B)) of
            true -> xa_dwl_slots_inter(al_cdr(A), al_cdr(B), al_cons(al_car(A), Acc));
            false -> case (al_car(A) < al_car(B)) of
                true -> xa_dwl_slots_inter(al_cdr(A), B, Acc);
                false -> xa_dwl_slots_inter(A, al_cdr(B), Acc)
            end
        end
    end.

%% True when integer `x` occurs in ascending list `xs`.
xa_dwl_slot_has_p(Xs, X) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= X) of
            true -> true;
            false -> case (al_car(Xs) > X) of
                true -> nil;
                false -> xa_dwl_slot_has_p(al_cdr(Xs), X)
            end
        end
    end.

%% Build initial multi-block parameter list for `n` parameters (`(reg-mask . mem-slots)` per param),
%% dropping any parameter marked mutated by `setq` in `mut-mask`.
xa_dwl_df_init_ps(K, N, Acc, A64, MutMask) ->
    case (K >= N) of
        true -> lists:reverse(Acc);
        false ->
            MutP = ((K < 30) andalso (not ((MutMask band xa_dwl_bit(K)) =:= 0))),
            R = case al_truthy(MutP) of
                true -> -1;
                false -> case al_truthy(A64) of
                    true -> case (K < 8) of
                        true -> K;
                        false -> -1
                    end;
                    false -> case (K < 6) of
                        true -> al_nth(K, [7, 6, 2, 1, 8, 9]);
                        false -> -1
                    end
                end
            end,
            xa_dwl_df_init_ps(
                al_wrap((K + 1)),
                N,
                al_cons([case (R < 0) of
                    true -> 0;
                    false -> xa_dwl_bit(R)
                end], Acc),
                A64,
                MutMask
            )
    end.

%% Initial dataflow state `#(fp-ok x16o x17o params)` at function entry.
xa_dwl_df_init(N, A64, MutMask) ->
    al_vec([nil, nil, nil, xa_dwl_df_init_ps(0, N, nil, A64, MutMask)]).

%% Drop entry-value homes for every parameter `k` not proven loop-invariant in `inv-mask`.
xa_dwl_ps_kill_varying(Ps, K, InvMask, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Keep = ((K < 30) andalso (not ((InvMask band xa_dwl_bit(K)) =:= 0))),
            xa_dwl_ps_kill_varying(
                al_cdr(Ps),
                al_wrap((K + 1)),
                InvMask,
                al_cons(case al_truthy(Keep) of
                    true -> al_car(Ps);
                    false -> [0]
                end, Acc)
            )
    end.

%% Clear non-invariant parameter homes on dataflow state `st` when crossing a backward branch edge.
xa_dwl_st_kill_varying(St, InvMask) ->
    case (St =:= nil orelse St =:= []) of
        true -> nil;
        false ->
            al_vec([
                al_at(St, 0),
                al_at(St, 1),
                al_at(St, 2),
                xa_dwl_ps_kill_varying(al_at(St, 3), 0, InvMask, nil)
            ])
    end.

%% Meet two parameter lists component-wise (intersection of reg-masks and, when `fp`, mem-slots).
xa_dwl_ps_meet(A, B, Fp, Acc) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            P1 = al_car(A),
            P2 = al_car(B),
            xa_dwl_ps_meet(
                al_cdr(A),
                al_cdr(B),
                Fp,
                al_cons(al_cons((al_car(P1) band al_car(P2)), case al_truthy(Fp) of
                    true -> xa_dwl_slots_inter(al_cdr(P1), al_cdr(P2), nil);
                    false -> nil
                end), Acc)
            )
    end.

%% Meet two dataflow states `a` and `b` (nil is top / unreached).
xa_dwl_st_meet(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> B;
        false -> case (B =:= nil orelse B =:= []) of
            true -> A;
            false -> Fp = case al_truthy(al_at(A, 0)) of true -> al_at(B, 0); false -> nil end,
            al_vec([
                Fp,
                case (al_truthy(Fp) andalso (al_at(A, 1) =:= al_at(B, 1))) of
                    true -> al_at(A, 1);
                    false -> nil
                end,
                case (al_truthy(Fp) andalso (al_at(A, 2) =:= al_at(B, 2))) of
                    true -> al_at(A, 2);
                    false -> nil
                end,
                xa_dwl_ps_meet(al_at(A, 3), al_at(B, 3), Fp, nil)
            ])
        end
    end.

%% Apply spill pairs `spills` (`(reg . fp-off)`) to one parameter `(mask . slots)`.
xa_dwl_apply_spills(Mask, Slots, Spills) ->
    case (Spills =:= nil orelse Spills =:= []) of
        true -> Slots;
        false ->
            Sp = al_car(Spills),
            R = al_car(Sp),
            D = al_cdr(Sp),
            S1 = xa_dwl_slot_kill_rng(Slots, D, al_wrap((D + 8)), nil),
            S2 = case ((R >= 0) andalso (R < 31) andalso (not ((Mask band xa_dwl_bit(R)) =:= 0))) of
                true -> xa_dwl_slot_add(S1, D, nil);
                false -> S1
            end,
            xa_dwl_apply_spills(Mask, S2, al_cdr(Spills))
    end.

%% Apply reload pairs `loads` (`(dst . fp-off)`) to one parameter `(mask . slots)`, returning updated `mask`.
xa_dwl_apply_loads(Mask, Slots, Loads, A64) ->
    case (Loads =:= nil orelse Loads =:= []) of
        true -> Mask;
        false ->
            Ld = al_car(Loads),
            R = al_car(Ld),
            D = al_cdr(Ld),
            M1 = (Mask band xa_dwl_not(xa_dwl_bit(R), A64)),
            M2 = case al_truthy(xa_dwl_slot_has_p(Slots, D)) of
                true -> (M1 bor xa_dwl_bit(R));
                false -> M1
            end,
            xa_dwl_apply_loads(M2, Slots, al_cdr(Loads), A64)
    end.

%% Transfer one parameter `(mask . slots)` through a single instruction's decoded effects.
xa_dwl_step_one_p(P, Eff, FpOk, ClearMem, Spills, Loads, S, I, End, W, X16o, X17o, A64) ->
    M0 = al_car(P),
    S0 = case (al_truthy(ClearMem) orelse (not al_truthy(FpOk))) of
        true -> nil;
        false -> al_cdr(P)
    end,
    K = al_car(Eff),
    case (K =:= 4) of
        true -> [0];
        false -> S1 = case (not al_truthy(FpOk)) of
            true -> nil;
            false -> case (not (Spills =:= nil orelse Spills =:= [])) of
                true -> xa_dwl_apply_spills(M0, S0, Spills);
                false -> case (S0 =:= nil orelse S0 =:= []) of
                    true -> nil;
                    false -> xa_dwl_slot_kill_inst(S0, S, I, End, W, X16o, X17o, A64, nil)
                end
            end
        end,
        M1 = case (not (Loads =:= nil orelse Loads =:= [])) of
            true -> xa_dwl_apply_loads(M0, S0, Loads, A64);
            false -> case (K =:= 1) of
                true -> (M0 band xa_dwl_not(al_car(al_cdr(Eff)), A64));
                false -> case (K =:= 2) of
                    true -> Dstb = xa_dwl_bit(al_car(al_cdr(Eff))),
                    case ((M0 band xa_dwl_bit(al_nth(2, Eff))) =:= 0) of
                        true -> (M0 band xa_dwl_not(Dstb, A64));
                        false -> ((M0 band xa_dwl_not(Dstb, A64)) bor Dstb)
                    end;
                    false -> case (K =:= 3) of
                        true -> (M0 band xa_dwl_not(
    case al_truthy(A64) of
        true -> xa_dwl_call_mask_a64();
        false -> xa_dwl_call_mask()
    end,
    A64
));
                        false -> M0
                    end
                end
            end
        end,
        al_cons(M1, S1)
    end.

%% Transfer all parameters in `ps` through one instruction.
xa_dwl_step_ps(Ps, Eff, FpOk, ClearMem, Spills, Loads, S, I, End, W, X16o, X17o, A64, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_dwl_step_ps(
                al_cdr(Ps),
                Eff,
                FpOk,
                ClearMem,
                Spills,
                Loads,
                S,
                I,
                End,
                W,
                X16o,
                X17o,
                A64,
                al_cons(xa_dwl_step_one_p(al_car(Ps), Eff, FpOk, ClearMem, Spills, Loads, S, I, End, W, X16o, X17o, A64), Acc)
            )
    end.

%% Transfer full dataflow state `st` across instruction `[rel, nxt)` (`pk`): returns `(post-st . call-p)`.
xa_dwl_step_inst(St, S, Off, Rel, Nxt, Pk, A64) ->
    I = al_wrap((Off + Rel)),
    End = al_wrap((Off + Nxt)),
    W = case al_truthy(A64) of
        true -> xa_dwa_word(S, I);
        false -> 0
    end,
    Eff = case al_truthy(A64) of
        true -> xa_dwl_effect_a64(W);
        false -> xa_dwl_effect(S, I, End)
    end,
    Kind = xa_dwc_pk_kind(Pk),
    Fp0 = al_at(St, 0),
    X16o = al_at(St, 1),
    X17o = al_at(St, 2),
    SetupP = (Kind =:= 5),
    TdP = case (not al_truthy(SetupP)) of true -> xa_dwl_frame_teardown_p(Pk, A64); false -> nil end,
    Fp1 = case al_truthy(SetupP) of
        true -> true;
        false -> case al_truthy(TdP) of
            true -> nil;
            false -> Fp0
        end
    end,
    ClearMem = case SetupP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case TdP of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (not al_truthy(Fp1))
            end
    end,
    Spills = case (al_truthy(Fp0) andalso (not al_truthy(ClearMem))) of
        true ->
            case al_truthy(A64) of
                true -> xa_dwl_a64_fp_mem_ops(W, X16o, X17o, nil);
                false ->
                    Mv = xa_dwl_x64_fp_mov(S, I, End, 137),
                    case (Mv =:= nil orelse Mv =:= []) of
                        true -> nil;
                        false -> [Mv]
                    end
            end;
        false -> nil
    end,
    Loads = case (al_truthy(Fp0) andalso (not al_truthy(ClearMem))) of
        true ->
            case al_truthy(A64) of
                true -> xa_dwl_a64_fp_mem_ops(W, X16o, X17o, true);
                false ->
                    Mv_1 = xa_dwl_x64_fp_mov(S, I, End, 139),
                    case (Mv_1 =:= nil orelse Mv_1 =:= []) of
                        true -> nil;
                        false -> [Mv_1]
                    end
            end;
        false -> nil
    end,
    Ps1 = xa_dwl_step_ps(al_at(St, 3), Eff, Fp1, ClearMem, Spills, Loads, S, I, End, W, X16o, X17o, A64, nil),
    Nx = case (al_truthy(A64) andalso al_truthy(Fp1) andalso (not al_truthy(SetupP))) of
        true -> xa_dwl_a64_track_x1617(W, Eff, X16o, X17o);
        false -> [nil]
    end,
    al_cons(al_vec([Fp1, al_car(Nx), al_cdr(Nx), Ps1]), (al_car(Eff) =:= 3)).

%% Propagate edge state `edge` into `in-map` at target `tg`: returns `(in-map1 . changed-p)`.
xa_dwl_df_edge(InMap, Tg, Edge, Changed) ->
    Old = maps:get(Tg, InMap, nil),
    Nv = xa_dwl_st_meet(Old, Edge),
    case (Old =:= Nv) of
        true -> al_cons(InMap, Changed);
        false -> al_cons(al_put(InMap, Tg, Nv), true)
    end.

%% Propagate edge state `edge` from `rel` to every jump-table target in `tgs`, killing loop-varying parameters
%% on backward edges (`tg <= rel`): returns `(in-map1 . changed-p)`.
xa_dwl_df_edges(InMap, Tgs, Edge, Rel, InvMask, Changed) ->
    case (Tgs =:= nil orelse Tgs =:= []) of
        true -> al_cons(InMap, Changed);
        false ->
            Tg = al_car(Tgs),
            E1 = case (Tg =< Rel) of
                true -> xa_dwl_st_kill_varying(Edge, InvMask);
                false -> Edge
            end,
            R = xa_dwl_df_edge(InMap, Tg, E1, Changed),
            xa_dwl_df_edges(al_car(R), al_cdr(Tgs), Edge, Rel, InvMask, al_cdr(R))
    end.

%% True when x86-64 instruction at `off + rel` of length `ln` is the 2-byte `pause` (`F3 90`) trap tail.
xa_dwl_x64_pause_p(S, Off, Rel, Ln, A64) ->
    ((not al_truthy(A64)) andalso
        (Ln =:= 2) andalso
        (al_at(S, al_wrap((Off + Rel))) =:= 243) andalso
        (al_at(S, al_wrap((Off + al_wrap((Rel + 1))))) =:= 144)).

%% One forward dataflow sweep over ascending `decs`: returns `(in-map1 . changed-p)`.
%% Any backward edge (`tg <= rel`) kills entry-value homes for parameters not proven loop-invariant in `inv-mask`.
xa_dwl_df_sweep(Decs, S, Off, Fnlen, Tgts, JtRels, InMap, Cur, PrevCall, Changed, InvMask, A64) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> al_cons(InMap, Changed);
        false ->
            D = al_car(Decs),
            Rel = al_car(D),
            Pk = al_cdr(D),
            Ln = xa_dwc_pk_len(Pk),
            Nxt = al_wrap((Rel + Ln)),
            TgtP = maps:is_key(Rel, Tgts),
            St = xa_dwl_st_meet(Cur, maps:get(Rel, InMap, nil)),
            case (St =:= nil orelse St =:= []) of
                true -> xa_dwl_df_sweep(al_cdr(Decs), S, Off, Fnlen, Tgts, JtRels, InMap, nil, nil, Changed, InvMask, A64);
                false ->
                    R0 = case al_truthy(TgtP) of
                        true -> xa_dwl_df_edge(InMap, Rel, St, Changed);
                        false -> al_cons(InMap, Changed)
                    end,
                    Im0 = al_car(R0),
                    Ch0 = al_cdr(R0),
                    Sr = xa_dwl_step_inst(St, S, Off, Rel, Nxt, Pk, A64),
                    Post = al_car(Sr),
                    Kind = xa_dwc_pk_kind(Pk),
                    TrapPause = case al_truthy(PrevCall) of
                        true ->
                            case (not al_truthy(TgtP)) of true -> xa_dwl_x64_pause_p(S, Off, Rel, Ln, A64); false -> nil end;
                        false -> nil
                    end,
                    Tg = case ((Kind =:= 9) orelse (Kind =:= 10)) of
                        true -> xa_dwc_ev_target(D, Fnlen, A64);
                        false -> -1
                    end,
                    R1 = case (Tg >= 0) of
                        true -> xa_dwl_df_edge(
                            Im0,
                            Tg,
                            case (Tg =< Rel) of
                                true -> xa_dwl_st_kill_varying(Post, InvMask);
                                false -> Post
                            end,
                            Ch0
                        );
                        false -> case (Kind =:= 11) of
                            true -> xa_dwl_df_edges(Im0, JtRels, Post, Rel, InvMask, Ch0);
                            false -> al_cons(Im0, Ch0)
                        end
                    end,
                    Cur2 = case (al_truthy(TrapPause) orelse
                        (Kind =:= 8) orelse
                        (Kind =:= 9) orelse
                        (Kind =:= 11) orelse
                        (Kind =:= 12)) of
                        true -> nil;
                        false -> Post
                    end,
                    xa_dwl_df_sweep(
                        al_cdr(Decs),
                        S,
                        Off,
                        Fnlen,
                        Tgts,
                        JtRels,
                        al_car(R1),
                        Cur2,
                        (Kind =:= 18),
                        al_cdr(R1),
                        InvMask,
                        A64
                    )
            end
    end.

%% Iterate `xa-dwl-df-sweep` until fixed point (at most `left` passes); returns converged `in-map` or nil.
xa_dwl_df_fix(Decs, S, Off, Fnlen, Tgts, JtRels, InMap, Left, InvMask, A64) ->
    R = xa_dwl_df_sweep(Decs, S, Off, Fnlen, Tgts, JtRels, InMap, nil, nil, nil, InvMask, A64),
    case (not al_truthy(al_cdr(R))) of
        true -> al_car(R);
        false -> case (Left =< 0) of
            true -> nil;
            false -> xa_dwl_df_fix(Decs, S, Off, Fnlen, Tgts, JtRels, al_car(R), al_wrap((Left - 1)), InvMask, A64)
        end
    end.

%% Lowest register of a non-zero mask.
xa_dwl_low(Mask, R) ->
    case ((Mask band xa_dwl_bit(R)) =:= 0) of
        true -> xa_dwl_low(Mask, al_wrap((R + 1)));
        false -> R
    end.

%% Complement of `x` within the target's general-purpose register bits (16 on x86-64, 31 on AArch64).
xa_dwl_not(X, A64) ->
    All = case al_truthy(A64) of
        true -> 2147483647;
        false -> 65535
    end,
    ((X bxor All) band All).

%% Bitmask of preferred callee-saved GPRs for parameter home selection (`rbx/r14/r15` on x64; `x19..x25` on AArch64).
xa_dwl_cs_pref_mask(A64) ->
    case al_truthy(A64) of
        true -> 66584576;
        false -> 49160
    end.

%% True when `home` (integer GPR or `(mem . fp-off)`) is still valid in parameter state `p` (`(mask . slots)`).
xa_dwl_home_valid_p(Home, P) ->
    case (Home =:= nil orelse Home =:= []) of
        true -> nil;
        false -> case is_number(Home) of
            true -> (not ((al_car(P) band xa_dwl_bit(Home)) =:= 0));
            false -> case ((is_list(Home) andalso Home =/= []) andalso (al_car(Home) =:= mem)) of
                true -> xa_dwl_slot_has_p(al_cdr(P), al_cdr(Home));
                false -> nil
            end
        end
    end.

%% Choose the best home for parameter state `p`: keep `cur-home` if still valid, else prefer callee-saved GPR,
%% else lowest GPR, else first frame slot, else nil.
xa_dwl_pick_home(CurHome, P, A64) ->
    case al_truthy(xa_dwl_home_valid_p(CurHome, P)) of
        true -> CurHome;
        false -> M = al_car(P),
        Csm = (M band xa_dwl_cs_pref_mask(A64)),
        case (not (Csm =:= 0)) of
            true -> xa_dwl_low(Csm, 0);
            false -> case (not (M =:= 0)) of
                true -> xa_dwl_low(M, 0);
                false -> case al_pairp(al_cdr(P)) of
                    true -> al_cons(mem, al_car(al_cdr(P)));
                    false -> nil
                end
            end
        end
    end.

%% Update per-parameter range accumulators `#(home start end ranges)` for instruction `[rel, nxt)` with state `ps`.
%% Splits contiguous ranges at branch targets (`tgt-p`) so no single `.debug_loc` entry straddles an incoming branch.
xa_dwl_emit_step(Accs, Ps, Rel, Nxt, TgtP, A64, Out) ->
    case (Accs =:= nil orelse Accs =:= []) of
        true -> lists:reverse(Out);
        false ->
            A = al_car(Accs),
            Ch = al_at(A, 0),
            Cs = al_at(A, 1),
            Ce = al_at(A, 2),
            Rs = al_at(A, 3),
            Nh = case (Ps =:= nil orelse Ps =:= []) of
                true -> nil;
                false -> xa_dwl_pick_home(Ch, al_car(Ps), A64)
            end,
            Na = case ((not (Nh =:= nil orelse Nh =:= [])) andalso
                (Nh =:= Ch) andalso
                (Ce =:= Rel) andalso
                (not al_truthy(TgtP))) of
                true -> al_vec([Ch, Cs, Nxt, Rs]);
                false -> Rs1 = case ((not (Ch =:= nil orelse Ch =:= [])) andalso (Cs < Ce)) of
                    true -> al_cons([Cs, Ce, Ch], Rs);
                    false -> Rs
                end,
                case (Nh =:= nil orelse Nh =:= []) of
                    true -> al_vec([nil, 0, 0, Rs1]);
                    false -> al_vec([Nh, Rel, Nxt, Rs1])
                end
            end,
            xa_dwl_emit_step(
                al_cdr(Accs),
                case (Ps =:= nil orelse Ps =:= []) of
                    true -> nil;
                    false -> al_cdr(Ps)
                end,
                Rel,
                Nxt,
                TgtP,
                A64,
                al_cons(Na, Out)
            )
    end.

%% Build initial empty range accumulators for `n` parameters.
xa_dwl_emit_init(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_dwl_emit_init(al_wrap((N - 1)), al_cons(al_vec([nil, 0, 0, nil]), Acc))
    end.

%% Finalize per-parameter range accumulators into ascending `(begin end home)` lists.
xa_dwl_emit_finish(Accs, Out) ->
    case (Accs =:= nil orelse Accs =:= []) of
        true -> lists:reverse(Out);
        false ->
            A = al_car(Accs),
            Rs = case ((not al_null(al_at(A, 0))) andalso (al_at(A, 1) < al_at(A, 2))) of
                true -> al_cons([al_at(A, 1), al_at(A, 2), al_at(A, 0)], al_at(A, 3));
                false -> al_at(A, 3)
            end,
            xa_dwl_emit_finish(al_cdr(Accs), al_cons(lists:reverse(Rs), Out))
    end.

%% Single linear emission pass over `decs` using converged `in-map`, returning per-parameter range lists.
xa_dwl_emit_sweep(Decs, S, Off, Tgts, InMap, Cur, PrevCall, Accs, A64) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> xa_dwl_emit_finish(Accs, nil);
        false ->
            D = al_car(Decs),
            Rel = al_car(D),
            Pk = al_cdr(D),
            Ln = xa_dwc_pk_len(Pk),
            Nxt = al_wrap((Rel + Ln)),
            TgtP = maps:is_key(Rel, Tgts),
            St = xa_dwl_st_meet(Cur, maps:get(Rel, InMap, nil)),
            case (St =:= nil orelse St =:= []) of
                true ->
                    xa_dwl_emit_sweep(
                        al_cdr(Decs),
                        S,
                        Off,
                        Tgts,
                        InMap,
                        nil,
                        nil,
                        xa_dwl_emit_step(Accs, nil, Rel, Nxt, TgtP, A64, nil),
                        A64
                    );
                false ->
                    Sr = xa_dwl_step_inst(St, S, Off, Rel, Nxt, Pk, A64),
                    EffSt = case al_truthy(al_cdr(Sr)) of
                        true -> al_car(Sr);
                        false -> St
                    end,
                    Accs1 = xa_dwl_emit_step(Accs, al_at(EffSt, 3), Rel, Nxt, TgtP, A64, nil),
                    Kind = xa_dwc_pk_kind(Pk),
                    TrapPause = case al_truthy(PrevCall) of
                        true ->
                            case (not al_truthy(TgtP)) of true -> xa_dwl_x64_pause_p(S, Off, Rel, Ln, A64); false -> nil end;
                        false -> nil
                    end,
                    Cur2 = case (al_truthy(TrapPause) orelse
                        (Kind =:= 8) orelse
                        (Kind =:= 9) orelse
                        (Kind =:= 11) orelse
                        (Kind =:= 12)) of
                        true -> nil;
                        false -> al_car(Sr)
                    end,
                    xa_dwl_emit_sweep(al_cdr(Decs), S, Off, Tgts, InMap, Cur2, (Kind =:= 18), Accs1, A64)
            end
    end.

%% Collect function-relative jump-table target offsets from sorted absolute `jts` within `[flo, fhi)`.
xa_dwl_jt_rel_list(Jts, Flo, Fhi, Acc) ->
    case ((Jts =:= nil orelse Jts =:= []) orelse (al_car(Jts) >= Fhi)) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Jts) < Flo) of
            true -> xa_dwl_jt_rel_list(al_cdr(Jts), Flo, Fhi, Acc);
            false -> xa_dwl_jt_rel_list(al_cdr(Jts), Flo, Fhi, al_cons(al_wrap((al_car(Jts) - Flo)), Acc))
        end
    end.

%% Count occurrences of each internal branch target offset in `xs`.
xa_dwl_target_counts(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            K = al_car(Xs),
            C = maps:get(K, M, nil),
            xa_dwl_target_counts(
                al_cdr(Xs),
                al_put(M, K, case (C =:= nil orelse C =:= []) of
                    true -> 1;
                    false -> al_wrap((C + 1))
                end)
            )
    end.

%% Per-parameter ascending `(begin end home)` ranges of `n` parameters across all basic blocks of `[off, off+fnlen)`,
%% killing non-invariant parameters on backward edges (`inv-mask`) and `setq`-mutated parameters at entry (`mut-mask`).
xa_dwl_fn_locs_jt_inv(S, Off, Fnlen, N, A64, JtRels, InvMask, MutMask) ->
    case ((N =< 0) orelse (Fnlen =< 0)) of
        true -> nil;
        false ->
            Dec = xa_dwl_decode_all(S, Off, al_wrap((Off + Fnlen)), Off, nil, A64),
            case (not al_truthy(al_car(Dec))) of
                true -> nil;
                false ->
                    Decs = al_cdr(Dec),
                    Tlist0 = xa_dwc_fn_targets(Decs, Fnlen, nil, A64),
                    Tlist = xa_dwc_dedup(xa_dwc_isort((Tlist0 ++ JtRels)), -1, nil),
                    case (not al_truthy(xa_dwc_fn_check_targets(S, Off, al_wrap((Off + Fnlen)), Off, Tlist, A64))) of
                        true -> nil;
                        false ->
                            Tgts = xa_dwl_target_counts(Tlist, #{}),
                            Im0 = al_put(#{}, 0, xa_dwl_df_init(N, A64, MutMask)),
                            Im = xa_dwl_df_fix(Decs, S, Off, Fnlen, Tgts, JtRels, Im0, 12, InvMask, A64),
                            case (Im =:= nil orelse Im =:= []) of
                                true -> nil;
                                false -> xa_dwl_emit_sweep(Decs, S, Off, Tgts, Im, nil, nil, xa_dwl_emit_init(N, nil), A64)
                            end
                    end
            end
    end.

%% Per-parameter ascending `(begin end home)` ranges of `n` parameters across all basic blocks of `[off, off+fnlen)`
%% (fails closed on backward edges when loop invariance is unknown).
xa_dwl_fn_locs_jt(S, Off, Fnlen, N, A64, JtRels) ->
    xa_dwl_fn_locs_jt_inv(S, Off, Fnlen, N, A64, JtRels, 0, 0).

%% Per-parameter ascending `(begin end home)` ranges (offsets in the function) of `n` parameters of the
%% function `[off, off+fnlen)` of `s`, or nil when its code does not decode.
xa_dwl_fn_locs(S, Off, Fnlen, N, A64) ->
    xa_dwl_fn_locs_jt(S, Off, Fnlen, N, A64, nil).

%% DWARF register number of hardware register `r`: on AArch64 x0..x30 map directly to 0..30; on x86-64
%% rax 0, rdx 1, rcx 2, rbx 3, rsi 4, rdi 5, rbp 6, rsp 7, r8-r15.
xa_dwl_dwreg(R, A64) ->
    case al_truthy(A64) of
        true -> R;
        false -> case (R >= 8) of
            true -> R;
            false -> al_nth(R, [0, 2, 1, 3, 7, 6, 4, 5])
        end
    end.

%% True when DWARF type key `ty` names a tagged heap struct/ADT pointer (`struct:*` or `data:*`).
xa_dwl_ptr_type_p(Ty) ->
    case is_list(Ty) of
        true ->
            case xa_dw_prefix_p(Ty, "struct:") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_dw_prefix_p(Ty, "data:")
            end;
        false -> nil
    end.

%% Location expression of a value in register `r`: the tagged word, shown untagged (`word >> 3`) when it is a fixnum
%% (low three bits clear), as a computed value.
xa_dwl_expr(R, A64) ->
    xa_dwc_bytes(lists:reverse([al_wrap((112 + xa_dwl_dwreg(R, A64))), 0, 18, 55, 26, 40, 2, 0, 51, 38, 159])).

%% Location expression of a tagged heap pointer in register `r`: clears the 3-bit low heap tag (`word & ~7`)
%% before `DW_OP_stack_value` so `DW_TAG_pointer_type` dereferences (`p *p`) read the real heap object.
xa_dwl_expr_ptr(R, A64) ->
    xa_dwc_bytes(lists:reverse([al_wrap((112 + xa_dwl_dwreg(R, A64))), 0, 55, 32, 26, 159])).

%% Location expression for a parameter home (`r` GPR integer or `(mem . fp-off)` frame-pointer slot).
xa_dwl_home_expr(Home, A64, PtrP) ->
    case ((is_list(Home) andalso Home =/= []) andalso (al_car(Home) =:= mem)) of
        true -> Base = (xa_dw_u8(
    case al_truthy(A64) of
        true -> 141;
        false -> 118
    end
) ++ xa_dw_sleb(al_cdr(Home))),
        case al_truthy(PtrP) of
            true -> (Base ++ xa_dwc_bytes(lists:reverse([6, 55, 32, 26, 159])));
            false -> (Base ++ xa_dwc_bytes(lists:reverse([6, 18, 55, 26, 40, 2, 0, 51, 38, 159])))
        end;
        false -> case al_truthy(PtrP) of
            true -> xa_dwl_expr_ptr(Home, A64);
            false -> xa_dwl_expr(Home, A64)
        end
    end.

%% Location-list bytes of ranges `rs` in a function at address `base`, terminated by the end-of-list entry.
xa_dwl_loclist(Rs, Base, Acc, A64, PtrP) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> xa_dw_join(lists:reverse(al_cons(xa_dw_join([xa_dw_u64(0), xa_dw_u64(0)]), Acc)));
        false ->
            R = al_car(Rs),
            E = xa_dwl_home_expr(al_nth(2, R), A64, PtrP),
            xa_dwl_loclist(
                al_cdr(Rs),
                Base,
                al_cons(xa_dw_join(
                    [
                        xa_dw_u64(al_wrap((Base + al_nth(0, R)))),
                        xa_dw_u64(al_wrap((Base + al_nth(1, R)))),
                        xa_dw_u16(al_len(E)),
                        E
                    ]
                ), Acc),
                A64,
                PtrP
            )
    end.

%% Parameter entries `(name . loclist-offset-or-nil)` of one function, appending its lists to `loc` (reversed byte
%% strings, `pos` bytes so far); returns `(entries pos . loc)`.
xa_dwl_fn_params(Names, Ranges, Base, Pos, Loc, Acc, A64) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> [lists:reverse(Acc) | al_cons(Pos, Loc)];
        false ->
            Rs = case (is_list(Ranges) andalso Ranges =/= []) of
                true -> al_car(Ranges);
                false -> nil
            end,
            case (Rs =:= nil orelse Rs =:= []) of
                true ->
                    xa_dwl_fn_params(
                        al_cdr(Names),
                        case (is_list(Ranges) andalso Ranges =/= []) of
                            true -> al_cdr(Ranges);
                            false -> nil
                        end,
                        Base,
                        Pos,
                        Loc,
                        al_cons([al_car(Names)], Acc),
                        A64
                    );
                false ->
                    Ll = xa_dwl_loclist(Rs, Base, nil, A64, nil),
                    xa_dwl_fn_params(
                        al_cdr(Names),
                        al_cdr(Ranges),
                        Base,
                        al_wrap((Pos + al_len(Ll))),
                        al_cons(Ll, Loc),
                        al_cons(al_cons(al_car(Names), Pos), Acc),
                        A64
                    )
            end
    end.

%% Parameter information of the user records `fs` over the image `img` (mapped at `vb`), the function table `funs`
%% and the type table `ftypes`: `(start->entries . debug-loc-bytes)`.
xa_dwl_cu_params(Fs, Funs, Ftypes, Img, Vb, M, Pos, Loc, A64) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(M, xa_dw_join(lists:reverse(Loc)));
        false ->
            F = al_car(Fs),
            Rec = case (al_truthy(al_at(F, 3)) andalso
                (al_at(F, 6) =:= 0) andalso
                (not al_truthy(xa_dwl_f64_fn_p(al_at(F, 2), Ftypes)))) of
                true -> xa_sb_get_val(al_at(F, 2), Funs);
                false -> nil
            end,
            Names = case (Rec =:= nil orelse Rec =:= []) of
                true -> nil;
                false -> xa_dwl_params(Rec)
            end,
            case (Names =:= nil orelse Names =:= []) of
                true -> xa_dwl_cu_params(al_cdr(Fs), Funs, Ftypes, Img, Vb, M, Pos, Loc, A64);
                false ->
                    Im = xa_dwl_fn_inv(al_at(F, 2), Rec, Names),
                    Rngs = xa_dwl_fn_locs_jt_inv(
                        Img,
                        al_wrap((al_at(F, 0) - Vb)),
                        al_wrap((al_at(F, 1) - al_at(F, 0))),
                        al_len(Names),
                        A64,
                        nil,
                        al_car(Im),
                        al_cdr(Im)
                    ),
                    R = xa_dwl_fn_params(Names, Rngs, al_at(F, 0), Pos, Loc, nil, A64),
                    xa_dwl_cu_params(
                        al_cdr(Fs),
                        Funs,
                        Ftypes,
                        Img,
                        Vb,
                        al_put(M, al_at(F, 0), al_car(R)),
                        al_car(al_cdr(R)),
                        al_cdr(al_cdr(R)),
                        A64
                    )
            end
    end.

%% DWARF 4 location expression bytes for local variable type `vty` (`"val"`, `"i64"`, `"f64"`, `"b1"`, or
%% `"struct:*"`/`"data:*"`) at resolved location `xloc` (`(gpr . r)`, `(xmm . r)`, `(fpr . r)`, or `(mem . fp-off)`).
xa_dwl_local_expr(Vty, Xloc, A64) ->
    Tag = al_car(Xloc),
    Val = al_cdr(Xloc),
    PtrP = xa_dwl_ptr_type_p(Vty),
    case (Tag =:= gpr) of
        true -> case al_truthy(PtrP) of
            true -> xa_dwl_expr_ptr(Val, A64);
            false -> case (Vty =:= "val") of
                true -> xa_dwl_expr(Val, A64);
                false -> xa_dw_u8(al_wrap((80 + xa_dwl_dwreg(Val, A64))))
            end
        end;
        false -> case ((Tag =:= xmm) orelse (Tag =:= fpr)) of
            true -> Dwr = case al_truthy(A64) of
                true -> al_wrap((64 + Val));
                false -> al_wrap((17 + Val))
            end,
            case (Dwr < 32) of
                true -> xa_dw_u8(al_wrap((80 + Dwr)));
                false -> (xa_dw_u8(144) ++ xa_dw_uleb(Dwr))
            end;
            false -> case (Tag =:= mem) of
                true -> Fb = (xa_dw_u8(145) ++ xa_dw_sleb(al_wrap((Val - 16)))),
                case al_truthy(PtrP) of
                    true -> (Fb ++ xa_dwc_bytes(lists:reverse([6, 55, 32, 26, 159])));
                    false -> case (Vty =:= "val") of
                        true -> (Fb ++ xa_dwc_bytes(lists:reverse([6, 18, 55, 26, 40, 2, 0, 51, 38, 159])));
                        false -> Fb
                    end
                end;
                false -> ""
            end
        end
    end.

%% Sign-extend an 8-bit unsigned byte `b`.
xa_dwl_s8(B) ->
    case (B >= 128) of
        true -> al_wrap((B - 256));
        false -> B
    end.

%% Read a signed 32-bit little-endian integer at byte offset `i` of `s`.
xa_dwl_s32(S, I) ->
    U = (al_at(S, I) bor (al_wrap((al_at(S, al_wrap((I + 1))) bsl 8)) bor (al_wrap((al_at(S, al_wrap((I + 2))) bsl 16)) bor al_wrap((al_at(S, al_wrap((I + 3))) bsl 24))))),
    case (U >= 2147483648) of
        true -> al_wrap((U - 4294967296));
        false -> U
    end.

%% Skip x86-64 legacy prefixes and optional REX byte: returns `#(op-idx rex has-f2f3)`.
xa_dwl_x64_pfx(S, I, End, F2f3) ->
    case (I >= End) of
        true -> al_vec([I, 0, F2f3]);
        false ->
            B = al_at(S, I),
            case al_truthy(xa_dwc_legacy_pfx_p(B)) of
                true -> xa_dwl_x64_pfx(
                    S,
                    al_wrap((I + 1)),
                    End,
                    case F2f3 of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((B =:= 242) orelse (B =:= 243))
                    end
                );
                false -> case ((B >= 64) andalso (B =< 79)) of
                    true -> al_vec([al_wrap((I + 1)), B, F2f3]);
                    false -> al_vec([I, 0, F2f3])
                end
            end
    end.

%% True when x86-64 instruction `[i, end)` of `s` may store to frame slot `[rbp + val, rbp + val + 8)`.
%% When `def-p` is nil (clobber check), unknown/VEX/indexed stores fail closed as t; when `def-p` is t
%% (defining-store check), only proven overlapping stores to `[rbp + disp]` return t.
xa_dwl_x64_fp_store_p(S, I, End, Val, DefP) ->
    Pf = xa_dwl_x64_pfx(S, I, End, nil),
    Oi = al_at(Pf, 0),
    Rex = al_at(Pf, 1),
    F2f3 = al_at(Pf, 2),
    case (Oi >= End) of
        true -> nil;
        false ->
            Op = al_at(S, Oi),
            case ((Op =:= 196) orelse (Op =:= 197)) of
                true -> (not al_truthy(DefP));
                false -> case (Op =:= 15) of
                    true -> case (al_wrap((Oi + 2)) >= End) of
                        true -> nil;
                        false ->
                            Op2 = al_at(S, al_wrap((Oi + 1))),
                            Mi = al_wrap((Oi + 2)),
                            M = al_at(S, Mi),
                            case ((Op2 =:= 56) orelse (Op2 =:= 58)) of
                                true -> (not al_truthy(DefP));
                                false ->
                                    IsW = ((Op2 =:= 17) orelse
                                        (Op2 =:= 19) orelse
                                        (Op2 =:= 23) orelse
                                        (Op2 =:= 41) orelse
                                        (Op2 =:= 43) orelse
                                        (Op2 =:= 126) orelse
                                        (Op2 =:= 127) orelse
                                        (Op2 =:= 214) orelse
                                        (Op2 =:= 231) orelse
                                        (Op2 =:= 171) orelse
                                        (Op2 =:= 179) orelse
                                        (Op2 =:= 187) orelse
                                        (Op2 =:= 186) orelse
                                        (Op2 =:= 164) orelse
                                        (Op2 =:= 165) orelse
                                        (Op2 =:= 172) orelse
                                        (Op2 =:= 173) orelse
                                        (Op2 =:= 176) orelse
                                        (Op2 =:= 177) orelse
                                        (Op2 =:= 192) orelse
                                        (Op2 =:= 193) orelse
                                        (Op2 =:= 199) orelse
                                        ((Op2 >= 144) andalso (Op2 =< 159))),
                                    Sz = case ((Op2 =:= 41) orelse
                                        (Op2 =:= 43) orelse
                                        (Op2 =:= 127) orelse
                                        (Op2 =:= 231) orelse
                                        ((Op2 =:= 17) andalso (not al_truthy(F2f3)))) of
                                        true -> 16;
                                        false -> 8
                                    end,
                                    case al_truthy(IsW) of
                                        true -> xa_dwl_x64_rbp_hit_p(S, Mi, End, M, Rex, Val, Sz, DefP);
                                        false -> nil
                                    end
                            end
                    end;
                    false -> case (al_wrap((Oi + 1)) >= End) of
                        true -> nil;
                        false ->
                            Mi_1 = al_wrap((Oi + 1)),
                            M_1 = al_at(S, Mi_1),
                            G = ((M_1 bsr 3) band 7),
                            IsW_1 = (((Op < 56) andalso ((Op band 7) < 2)) orelse
                                ((Op >= 128) andalso (Op =< 131) andalso (not (G =:= 7))) orelse
                                (Op =:= 134) orelse
                                (Op =:= 135) orelse
                                (Op =:= 136) orelse
                                (Op =:= 137) orelse
                                ((Op =:= 143) andalso (G =:= 0)) orelse
                                (Op =:= 192) orelse
                                (Op =:= 193) orelse
                                (Op =:= 198) orelse
                                (Op =:= 199) orelse
                                ((Op >= 208) andalso (Op =< 211)) orelse
                                (((Op =:= 246) orelse (Op =:= 247)) andalso ((G =:= 2) orelse (G =:= 3))) orelse
                                (((Op =:= 254) orelse (Op =:= 255)) andalso (G < 2))),
                            case al_truthy(IsW_1) of
                                true -> xa_dwl_x64_rbp_hit_p(S, Mi_1, End, M_1, Rex, Val, 8, DefP);
                                false -> nil
                            end
                    end
                end
            end
    end.

%% True when ModRM `m` at `mi` targets `[rbp + disp]` overlapping `[rbp + val, rbp + val + 8)` with store width `sz`.
xa_dwl_x64_rbp_hit_p(S, Mi, End, M, Rex, Val, Sz, DefP) ->
    Md = (M bsr 6),
    Rm = (M band 7),
    case (not ((Rex band 1) =:= 0)) of
        true -> nil;
        false -> case (Rm =:= 5) of
            true -> case ((Md =:= 1) andalso (al_wrap((Mi + 1)) < End)) of
                true -> D = xa_dwl_s8(al_at(S, al_wrap((Mi + 1)))),
                ((D < al_wrap((Val + 8))) andalso (al_wrap((D + Sz)) > Val));
                false -> case ((Md =:= 2) andalso (al_wrap((Mi + 4)) < End)) of
                    true -> D_1 = xa_dwl_s32(S, al_wrap((Mi + 1))),
                    ((D_1 < al_wrap((Val + 8))) andalso (al_wrap((D_1 + Sz)) > Val));
                    false -> nil
                end
            end;
            false -> case ((Rm =:= 4) andalso ((Md =:= 1) orelse (Md =:= 2)) andalso (al_wrap((Mi + 1)) < End)) of
                true -> Sib = al_at(S, al_wrap((Mi + 1))),
                case (not ((Sib band 7) =:= 5)) of
                    true -> nil;
                    false -> case (not (((Rex band 2) =:= 0) andalso (((Sib bsr 3) band 7) =:= 4))) of
                        true -> (not al_truthy(DefP));
                        false -> case ((Md =:= 1) andalso (al_wrap((Mi + 2)) < End)) of
                            true -> D_2 = xa_dwl_s8(al_at(S, al_wrap((Mi + 2)))),
                            ((D_2 < al_wrap((Val + 8))) andalso (al_wrap((D_2 + Sz)) > Val));
                            false -> case ((Md =:= 2) andalso (al_wrap((Mi + 5)) < End)) of
                                true -> D_3 = xa_dwl_s32(S, al_wrap((Mi + 2))),
                                ((D_3 < al_wrap((Val + 8))) andalso (al_wrap((D_3 + Sz)) > Val));
                                false -> nil
                            end
                        end
                    end
                end;
                false -> nil
            end
        end
    end.

%% True when 32-bit AArch64 instruction `w` may store to frame slot `[x29 + val, x29 + val + 8)`.
%% Tracks `x16`/`x17` relative to `x29` via `x16o`/`x17o`; fails closed as `(not def-p)` on untracked base or writeback.
xa_dwl_a64_fp_store_p(W, Val, X16o, X17o, DefP) ->
    Op0 = ((W bsr 25) band 15),
    case (not ((Op0 band 5) =:= 4)) of
        true -> nil;
        false ->
            Rn = ((W bsr 5) band 31),
            V = (not ((W band 67108864) =:= 0)),
            HasB = ((Rn =:= 29) orelse (Rn =:= 16) orelse (Rn =:= 17)),
            Boff = case (Rn =:= 29) of
                true -> 0;
                false -> case (Rn =:= 16) of
                    true -> X16o;
                    false -> case (Rn =:= 17) of
                        true -> X17o;
                        false -> nil
                    end
                end
            end,
            case (not al_truthy(HasB)) of
                true -> nil;
                false -> case ((W band 973078528) =:= 671088640) of
                    true -> case (not ((W band 4194304) =:= 0)) of
                        true -> nil;
                        false -> case (Boff =:= nil orelse Boff =:= []) of
                            true -> (not al_truthy(DefP));
                            false -> Imm7 = ((W bsr 15) band 127),
                            Si7 = case (Imm7 >= 64) of
                                true -> al_wrap((Imm7 - 128));
                                false -> Imm7
                            end,
                            Opc = ((W bsr 30) band 3),
                            Sc = case al_truthy(V) of
                                true -> al_wrap((4 bsl (Opc band 63)));
                                false -> case (Opc =:= 2) of
                                    true -> 8;
                                    false -> 4
                                end
                            end,
                            D = al_wrap((Boff + al_wrap((Si7 * Sc)))),
                            ((D < al_wrap((Val + 8))) andalso (al_wrap((D + al_wrap((2 * Sc)))) > Val))
                        end
                    end;
                    false -> case ((W band 989855744) =:= 939524096) of
                        true -> Opc_1 = ((W bsr 22) band 3),
                        case (not ((Opc_1 =:= 0) orelse (al_truthy(V) andalso (Opc_1 =:= 2)))) of
                            true -> nil;
                            false -> case ((Boff =:= nil orelse Boff =:= []) orelse (not ((W band 3072) =:= 0))) of
                                true -> (not al_truthy(DefP));
                                false -> Imm9 = ((W bsr 12) band 511),
                                D_1 = al_wrap((Boff + case (Imm9 >= 256) of
    true -> al_wrap((Imm9 - 512));
    false -> Imm9
end)),
                                Sz = case (al_truthy(V) andalso (Opc_1 =:= 2)) of
                                    true -> 16;
                                    false -> al_wrap((1 bsl (((W bsr 30) band 3) band 63)))
                                end,
                                ((D_1 < al_wrap((Val + 8))) andalso (al_wrap((D_1 + Sz)) > Val))
                            end
                        end;
                        false -> case ((W band 989855744) =:= 956301312) of
                            true -> Opc_2 = ((W bsr 22) band 3),
                            case (not ((Opc_2 =:= 0) orelse (al_truthy(V) andalso (Opc_2 =:= 2)))) of
                                true -> nil;
                                false -> case (Boff =:= nil orelse Boff =:= []) of
                                    true -> (not al_truthy(DefP));
                                    false -> Imm12 = ((W bsr 10) band 4095),
                                    Sz_1 = case (al_truthy(V) andalso (Opc_2 =:= 2)) of
                                        true -> 16;
                                        false -> al_wrap((1 bsl (((W bsr 30) band 3) band 63)))
                                    end,
                                    D_2 = al_wrap((Boff + al_wrap((Imm12 * Sz_1)))),
                                    ((D_2 < al_wrap((Val + 8))) andalso (al_wrap((D_2 + Sz_1)) > Val))
                                end
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Update tracked `(x16-off . x17-off)` offsets relative to `x29` after 32-bit AArch64 instruction `w` with `eff`.
xa_dwl_a64_track_x1617(W, Eff, X16o, X17o) ->
    K = al_car(Eff),
    Wm = case (K =:= 1) of
        true -> al_car(al_cdr(Eff));
        false -> case (K =:= 2) of
            true -> xa_dwl_a64_bit(al_car(al_cdr(Eff)));
            false -> -1
        end
    end,
    N16 = case ((Wm < 0) orelse (not ((Wm band 65536) =:= 0))) of
        true -> nil;
        false -> X16o
    end,
    N17 = case ((Wm < 0) orelse (not ((Wm band 131072) =:= 0))) of
        true -> nil;
        false -> X17o
    end,
    Hi9 = (W band 4286578688),
    IsAdd = (Hi9 =:= 2432696320),
    IsSub = (Hi9 =:= 3506438144),
    case (not (al_truthy(IsAdd) orelse al_truthy(IsSub))) of
        true -> al_cons(N16, N17);
        false ->
            Rd = (W band 31),
            Rn = ((W bsr 5) band 31),
            case (not ((Rd =:= 16) orelse (Rd =:= 17))) of
                true -> al_cons(N16, N17);
                false ->
                    Base = case (Rn =:= 29) of
                        true -> 0;
                        false -> case (Rn =:= 16) of
                            true -> X16o;
                            false -> case (Rn =:= 17) of
                                true -> X17o;
                                false -> nil
                            end
                        end
                    end,
                    Imm12 = ((W bsr 10) band 4095),
                    Sh = ((W bsr 22) band 1),
                    Mag = case (Sh =:= 1) of
                        true -> al_wrap((Imm12 bsl 12));
                        false -> Imm12
                    end,
                    Nv = case (Base =:= nil orelse Base =:= []) of
                        true -> nil;
                        false -> case al_truthy(IsAdd) of
                            true -> al_wrap((Base + Mag));
                            false -> al_wrap((Base - Mag))
                        end
                    end,
                    case (Rd =:= 16) of
                        true -> al_cons(Nv, N17);
                        false -> al_cons(N16, Nv)
                    end
            end
    end.

%% Bitmask of XMM registers written by x86-64 instruction `[i, end)` of `s`, or -1 when unknown/VEX.
xa_dwl_fp_write_mask_x64(S, I, End) ->
    Pf = xa_dwl_x64_pfx(S, I, End, nil),
    Oi = al_at(Pf, 0),
    Rex = al_at(Pf, 1),
    F2f3 = al_at(Pf, 2),
    case (Oi >= End) of
        true -> 0;
        false ->
            Op = al_at(S, Oi),
            case ((Op =:= 196) orelse (Op =:= 197)) of
                true -> -1;
                false -> case (not (Op =:= 15)) of
                    true -> 0;
                    false -> case (al_wrap((Oi + 2)) >= End) of
                        true -> 0;
                        false -> Op2 = al_at(S, al_wrap((Oi + 1))),
                        M = al_at(S, al_wrap((Oi + 2))),
                        Reg = xa_dwl_reg(M, Rex),
                        Mod3 = ((M bsr 6) =:= 3),
                        case ((Op2 =:= 16) orelse
                            ((Op2 >= 18) andalso (Op2 =< 22)) orelse
                            (Op2 =:= 40) orelse
                            (Op2 =:= 42) orelse
                            ((Op2 >= 81) andalso (Op2 =< 95)) orelse
                            (Op2 =:= 110) orelse
                            (Op2 =:= 111) orelse
                            ((Op2 =:= 126) andalso al_truthy(F2f3)) orelse
                            (Op2 =:= 194) orelse
                            (Op2 =:= 198) orelse
                            ((Op2 >= 208) andalso (Op2 =< 213)) orelse
                            ((Op2 >= 216) andalso (Op2 =< 255))) of
                            true -> xa_dwl_bit(Reg);
                            false -> case ((Op2 =:= 17) orelse (Op2 =:= 41) orelse (Op2 =:= 127) orelse (Op2 =:= 214)) of
                                true -> case al_truthy(Mod3) of
                                    true -> xa_dwl_bit(xa_dwl_rm(M, Rex));
                                    false -> 0
                                end;
                                false -> case (Op2 =:= 126) of
                                    true -> 0;
                                    false -> case ((Op2 =:= 46) orelse
                                        (Op2 =:= 47) orelse
                                        (Op2 =:= 44) orelse
                                        (Op2 =:= 45) orelse
                                        (Op2 =:= 80) orelse
                                        (Op2 =:= 197) orelse
                                        (Op2 =:= 215) orelse
                                        (Op2 =:= 5) orelse
                                        (Op2 =:= 11) orelse
                                        (Op2 =:= 31) orelse
                                        (Op2 =:= 49) orelse
                                        (Op2 =:= 162) orelse
                                        (Op2 =:= 163) orelse
                                        ((Op2 >= 64) andalso (Op2 =< 79)) orelse
                                        ((Op2 >= 128) andalso (Op2 =< 159)) orelse
                                        (Op2 =:= 164) orelse
                                        (Op2 =:= 165) orelse
                                        (Op2 =:= 171) orelse
                                        (Op2 =:= 172) orelse
                                        (Op2 =:= 173) orelse
                                        (Op2 =:= 175) orelse
                                        (Op2 =:= 179) orelse
                                        (Op2 =:= 182) orelse
                                        (Op2 =:= 183) orelse
                                        (Op2 =:= 184) orelse
                                        (Op2 =:= 186) orelse
                                        (Op2 =:= 187) orelse
                                        (Op2 =:= 188) orelse
                                        (Op2 =:= 189) orelse
                                        (Op2 =:= 190) orelse
                                        (Op2 =:= 191) orelse
                                        ((Op2 >= 200) andalso (Op2 =< 207))) of
                                        true -> 0;
                                        false -> -1
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Bitmask of AArch64 FP/SIMD registers `v0..v31` written by 32-bit instruction `w`, or -1 when unknown.
xa_dwl_fp_write_mask_a64(W) ->
    Op0 = ((W bsr 25) band 15),
    case ((Op0 band 7) =:= 7) of
        true -> case (((W band 4280351751) =:= 505421824) orelse ((W band 4280290304) =:= 505414656)) of
            true -> 0;
            false -> al_wrap((1 bsl ((W band 31) band 63)))
        end;
        false -> case ((Op0 band 5) =:= 4) of
            true -> case ((W band 67108864) =:= 0) of
                true -> 0;
                false ->
                    Rt = (W band 31),
                    Rt2 = ((W bsr 10) band 31),
                    case ((W band 973078528) =:= 671088640) of
                        true -> case (not ((W band 4194304) =:= 0)) of
                            true -> (al_wrap((1 bsl (Rt band 63))) bor al_wrap((1 bsl (Rt2 band 63))));
                            false -> 0
                        end;
                        false -> case (((W band 989855744) =:= 939524096) orelse ((W band 989855744) =:= 956301312)) of
                            true -> Opc = ((W bsr 22) band 3),
                            case ((Opc =:= 0) orelse (Opc =:= 2)) of
                                true -> 0;
                                false -> al_wrap((1 bsl (Rt band 63)))
                            end;
                            false -> case ((W band 989855744) =:= 402653184) of
                                true -> al_wrap((1 bsl (Rt band 63)));
                                false -> -1
                            end
                        end
                    end
            end;
            false -> 0
        end
    end.

%% Map each instruction's end offset `nxt` to its start offset `rel` across `[off, off + fnlen)`.
xa_dwl_prev_map(S, Off, Fnlen, Rel, M, A64) ->
    case (Rel >= Fnlen) of
        true -> M;
        false ->
            Pk = case al_truthy(A64) of
                true -> xa_dwa_decode(S, al_wrap((Off + Rel)), al_wrap((Off + Fnlen)));
                false -> xa_dwc_decode(S, al_wrap((Off + Rel)), al_wrap((Off + Fnlen)))
            end,
            case (Pk =:= 0) of
                true -> M;
                false ->
                    Nxt = al_wrap((Rel + xa_dwc_pk_len(Pk))),
                    xa_dwl_prev_map(S, Off, Fnlen, Nxt, al_put(M, Nxt, Rel), A64)
            end
    end.

%% True when the single machine instruction `[i, end)` of `s` writes the register in `xloc` (`gpr`/`xmm`/`fpr`),
%% or unconditionally true for `mem` locations.
xa_dwl_inst_writes_loc_p(S, I, End, Xloc, A64) ->
    Tag = al_car(Xloc),
    case (Tag =:= mem) of
        true -> true;
        false -> case (Tag =:= gpr) of
            true -> R = al_cdr(Xloc),
            Bit = case al_truthy(A64) of
                true -> xa_dwl_a64_bit(R);
                false -> xa_dwl_bit(R)
            end,
            Eff = case al_truthy(A64) of
                true -> xa_dwl_effect_a64(xa_dwa_word(S, I));
                false -> xa_dwl_effect(S, I, End)
            end,
            K = al_car(Eff),
            case (K =:= 1) of
                true -> (not ((al_car(al_cdr(Eff)) band Bit) =:= 0));
                false -> case (K =:= 2) of
                    true -> (al_car(al_cdr(Eff)) =:= R);
                    false -> case (K =:= 3) of
                        true -> case (R =:= 0) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case al_truthy(A64) of
                                    true -> (R =:= 1);
                                    false -> (R =:= 2)
                                end
                        end;
                        false -> nil
                    end
                end
            end;
            false -> R_1 = al_cdr(Xloc),
            W = case al_truthy(A64) of
                true -> xa_dwa_word(S, I);
                false -> 0
            end,
            Eff_1 = case al_truthy(A64) of
                true -> xa_dwl_effect_a64(W);
                false -> xa_dwl_effect(S, I, End)
            end,
            Fpm = case al_truthy(A64) of
                true -> xa_dwl_fp_write_mask_a64(W);
                false -> xa_dwl_fp_write_mask_x64(S, I, End)
            end,
            case (al_car(Eff_1) =:= 3) of
                true -> (R_1 =:= 0);
                false -> case (Fpm < 0) of
                    true -> nil;
                    false -> (not ((Fpm band al_wrap((1 bsl (R_1 band 63)))) =:= 0))
                end
            end
        end
    end.

%% Collect sorted addresses of jump-table landing labels (`xjta_`/`xjtd_`/`xjtb_`) in `tbl` within `[lo, hi)`.
xa_dwl_jt_addrs(Lbls, Tbl, Lo, Hi, Acc) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> xa_dwc_isort(Acc);
        false ->
            L = al_car(Lbls),
            case (is_list(L) andalso
                (al_truthy(xa_dw_prefix_p(L, "xjta_")) orelse
                    al_truthy(xa_dw_prefix_p(L, "xjtd_")) orelse
                    al_truthy(xa_dw_prefix_p(L, "xjtb_")))) of
                true ->
                    A = xa_dw_lbl_addr(maps:get(L, Tbl, nil)),
                    xa_dwl_jt_addrs(
                        al_cdr(Lbls),
                        Tbl,
                        Lo,
                        Hi,
                        case (is_number(A) andalso (A >= Lo) andalso (A < Hi)) of
                            true -> al_cons(A, Acc);
                            false -> Acc
                        end
                    );
                false -> xa_dwl_jt_addrs(al_cdr(Lbls), Tbl, Lo, Hi, Acc)
            end
    end.

%% Mark any jump-table landing addresses in `jts` falling within `[flo, fhi)` as internal branch targets in `tcnt`.
xa_dwl_add_jt_targets(Jts, Flo, Fhi, Tcnt) ->
    case ((Jts =:= nil orelse Jts =:= []) orelse (al_car(Jts) >= Fhi)) of
        true -> Tcnt;
        false -> case (al_car(Jts) < Flo) of
            true -> xa_dwl_add_jt_targets(al_cdr(Jts), Flo, Fhi, Tcnt);
            false -> Rel = al_wrap((al_car(Jts) - Flo)),
            xa_dwl_add_jt_targets(
                al_cdr(Jts),
                Flo,
                Fhi,
                al_put(Tcnt, Rel, al_wrap((case maps:is_key(Rel, Tcnt) of
                    true -> maps:get(Rel, Tcnt, nil);
                    false -> 0
                end + 1)))
            )
        end
    end.

%% Collect offsets immediately following no-fall-through instructions in decoded list `decs` of `[off, off+fnlen)`.
xa_dwl_nofall_set(S, Off, Decs, M, A64) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> M;
        false ->
            D = al_car(Decs),
            Rel = al_car(D),
            Pk = al_cdr(D),
            Nxt = al_wrap((Rel + xa_dwc_pk_len(Pk))),
            Eff = case al_truthy(A64) of
                true -> xa_dwl_effect_a64(xa_dwa_word(S, al_wrap((Off + Rel))));
                false -> xa_dwl_effect(S, al_wrap((Off + Rel)), al_wrap((Off + Nxt)))
            end,
            xa_dwl_nofall_set(
                S,
                Off,
                al_cdr(Decs),
                case (al_car(Eff) =:= 0) of
                    true -> al_put(M, Nxt, true);
                    false -> M
                end,
                A64
            )
    end.

%% True when decoded instruction `pk` tears down or modifies the frame pointer (`rbp`/`x29`).
xa_dwl_frame_teardown_p(Pk, A64) ->
    Kind = xa_dwc_pk_kind(Pk),
    case al_truthy(A64) of
        true ->
            ((Kind =:= 5) orelse
                (Kind =:= 6) orelse
                (Kind =:= 14) orelse
                (Kind =:= 15) orelse
                (Kind =:= 20));
        false ->
            ((Kind =:= 5) orelse
                (Kind =:= 6) orelse
                (Kind =:= 7) orelse
                (Kind =:= 14) orelse
                (Kind =:= 15) orelse
                (Kind =:= 17) orelse
                ((Kind =:= 2) andalso (xa_dwc_pk_arg(Pk) =:= 5)))
    end.

%% Walk final machine code `[off + i, off + fnlen)` to find the sound end offset of a local variable at `xloc`,
%% stopping at overwrites (GPR/FPR/frame-slot), calls, frame teardown, unknown ops, terminators, and branch targets.
xa_dwl_local_end_off(S, Off, Fnlen, I, StartOff, Tcnt, Xloc, X16o, X17o, A64) ->
    case ((I >= Fnlen) orelse ((I > StartOff) andalso is_map(Tcnt) andalso maps:is_key(I, Tcnt))) of
        true -> I;
        false ->
            Pk = case al_truthy(A64) of
                true -> xa_dwa_decode(S, al_wrap((Off + I)), al_wrap((Off + Fnlen)));
                false -> xa_dwc_decode(S, al_wrap((Off + I)), al_wrap((Off + Fnlen)))
            end,
            case (Pk =:= 0) of
                true -> I;
                false ->
                    Nxt = al_wrap((I + xa_dwc_pk_len(Pk))),
                    Tag = al_car(Xloc),
                    W = case al_truthy(A64) of
                        true -> xa_dwa_word(S, al_wrap((Off + I)));
                        false -> 0
                    end,
                    Eff = case al_truthy(A64) of
                        true -> xa_dwl_effect_a64(W);
                        false -> xa_dwl_effect(S, al_wrap((Off + I)), al_wrap((Off + Nxt)))
                    end,
                    K = al_car(Eff),
                    case (Tag =:= mem) of
                        true -> Td = xa_dwl_frame_teardown_p(Pk, A64),
                        case (al_truthy(Td) orelse (K =:= 4)) of
                            true -> I;
                            false -> case (K =:= 0) of
                                true -> Nxt;
                                false -> case al_truthy(case al_truthy(A64) of
                                    true -> xa_dwl_a64_fp_store_p(W, al_cdr(Xloc), X16o, X17o, nil);
                                    false -> xa_dwl_x64_fp_store_p(S, al_wrap((Off + I)), al_wrap((Off + Nxt)), al_cdr(Xloc), nil)
                                end) of
                                    true -> I;
                                    false -> Nx = case al_truthy(A64) of
                                        true -> xa_dwl_a64_track_x1617(W, Eff, X16o, X17o);
                                        false -> nil
                                    end,
                                    xa_dwl_local_end_off(
                                        S,
                                        Off,
                                        Fnlen,
                                        Nxt,
                                        StartOff,
                                        Tcnt,
                                        Xloc,
                                        case al_truthy(A64) of
                                            true -> al_car(Nx);
                                            false -> nil
                                        end,
                                        case al_truthy(A64) of
                                            true -> al_cdr(Nx);
                                            false -> nil
                                        end,
                                        A64
                                    )
                                end
                            end
                        end;
                        false -> case (K =:= 4) of
                            true -> I;
                            false -> case (K =:= 0) of
                                true -> Nxt;
                                false -> case (Tag =:= gpr) of
                                    true -> R = al_cdr(Xloc),
                                    Bit = case al_truthy(A64) of
                                        true -> xa_dwl_a64_bit(R);
                                        false -> xa_dwl_bit(R)
                                    end,
                                    Cs = xa_dws_cs_gpr_p(R, A64),
                                    case ((K =:= 3) andalso (not al_truthy(Cs))) of
                                        true -> I;
                                        false -> case ((K =:= 1) andalso (not ((al_car(al_cdr(Eff)) band Bit) =:= 0))) of
                                            true -> I;
                                            false -> case ((K =:= 2) andalso (al_car(al_cdr(Eff)) =:= R)) of
                                                true -> I;
                                                false -> xa_dwl_local_end_off(S, Off, Fnlen, Nxt, StartOff, Tcnt, Xloc, X16o, X17o, A64)
                                            end
                                        end
                                    end;
                                    false -> R_1 = al_cdr(Xloc),
                                    CsFp = case al_truthy(A64) of true -> ((R_1 >= 8) andalso (R_1 =< 15)); false -> nil end,
                                    Fpm = case al_truthy(A64) of
                                        true -> xa_dwl_fp_write_mask_a64(W);
                                        false -> xa_dwl_fp_write_mask_x64(S, al_wrap((Off + I)), al_wrap((Off + Nxt)))
                                    end,
                                    case ((K =:= 3) andalso (not al_truthy(CsFp))) of
                                        true -> I;
                                        false -> case ((Fpm < 0) orelse (not ((Fpm band al_wrap((1 bsl (R_1 band 63)))) =:= 0))) of
                                            true -> I;
                                            false -> xa_dwl_local_end_off(S, Off, Fnlen, Nxt, StartOff, Tcnt, Xloc, X16o, X17o, A64)
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Recover `(x16o . x17o)` offsets relative to `x29` from up to two straight-line AArch64 instructions before `rel`.
xa_dwl_a64_prev_x1617(S, Off, Rel, Tcnt, Nofall, Pmap) ->
    P1 = case (is_map(Pmap) andalso
        (not (is_map(Tcnt) andalso maps:is_key(Rel, Tcnt))) andalso
        (not (is_map(Nofall) andalso maps:is_key(Rel, Nofall)))) of
        true -> maps:get(Rel, Pmap, nil);
        false -> nil
    end,
    case (not is_number(P1)) of
        true -> [nil];
        false ->
            P2 = case ((not (is_map(Tcnt) andalso maps:is_key(P1, Tcnt))) andalso
                (not (is_map(Nofall) andalso maps:is_key(P1, Nofall)))) of
                true -> maps:get(P1, Pmap, nil);
                false -> nil
            end,
            St0 = case is_number(P2) of
                true ->
                    W2 = xa_dwa_word(S, al_wrap((Off + P2))),
                    xa_dwl_a64_track_x1617(W2, xa_dwl_effect_a64(W2), nil, nil);
                false -> [nil]
            end,
            W1 = xa_dwa_word(S, al_wrap((Off + P1))),
            xa_dwl_a64_track_x1617(W1, xa_dwl_effect_a64(W1), al_car(St0), al_cdr(St0))
    end.

%% True when a proven straight-line store to frame slot `[fp + val, fp + val + 8)` precedes `cur` within `steps`
%% instructions without crossing a branch target, call, frame teardown, or unknown instruction.
xa_dwl_mem_written_p(S, Off, Fnlen, Cur, Soff, Val, Tcnt, Nofall, Pmap, A64, Steps) ->
    case ((Steps =< 0) orelse
        ((Cur < Soff) andalso
            ((is_map(Tcnt) andalso maps:is_key(Cur, Tcnt)) orelse
                (is_map(Nofall) andalso maps:is_key(Cur, Nofall))))) of
        true -> nil;
        false ->
            Prel = case is_map(Pmap) of
                true -> maps:get(Cur, Pmap, nil);
                false -> nil
            end,
            case (not is_number(Prel)) of
                true -> nil;
                false ->
                    Pk = case al_truthy(A64) of
                        true -> xa_dwa_decode(S, al_wrap((Off + Prel)), al_wrap((Off + Fnlen)));
                        false -> xa_dwc_decode(S, al_wrap((Off + Prel)), al_wrap((Off + Fnlen)))
                    end,
                    case ((Pk =:= 0) orelse al_truthy(xa_dwl_frame_teardown_p(Pk, A64))) of
                        true -> nil;
                        false ->
                            W = case al_truthy(A64) of
                                true -> xa_dwa_word(S, al_wrap((Off + Prel)));
                                false -> 0
                            end,
                            Eff = case al_truthy(A64) of
                                true -> xa_dwl_effect_a64(W);
                                false -> xa_dwl_effect(S, al_wrap((Off + Prel)), al_wrap((Off + Cur)))
                            end,
                            K = al_car(Eff),
                            case ((K =:= 0) orelse (K =:= 3) orelse (K =:= 4)) of
                                true -> nil;
                                false -> case al_truthy(case al_truthy(A64) of
                                    true ->
                                        Xo = xa_dwl_a64_prev_x1617(S, Off, Prel, Tcnt, Nofall, Pmap),
                                        xa_dwl_a64_fp_store_p(W, Val, al_car(Xo), al_cdr(Xo), true);
                                    false -> xa_dwl_x64_fp_store_p(S, al_wrap((Off + Prel)), al_wrap((Off + Cur)), Val, true)
                                end) of
                                    true -> true;
                                    false -> xa_dwl_mem_written_p(S, Off, Fnlen, Prel, Soff, Val, Tcnt, Nofall, Pmap, A64, al_wrap((Steps - 1)))
                                end
                            end
                    end
            end
    end.

%% Find the first label in `lbls` that has an entry in `m`, returning `(lbl . val)` or nil.
xa_dwl_find_fn_entry(Lbls, M) ->
    case ((Lbls =:= nil orelse Lbls =:= []) orelse (not is_map(M))) of
        true -> nil;
        false -> case maps:is_key(al_car(Lbls), M) of
            true -> al_cons(al_car(Lbls), maps:get(al_car(Lbls), M, nil));
            false -> xa_dwl_find_fn_entry(al_cdr(Lbls), M)
        end
    end.

%% Append one `.debug_loc` single-range list `(saddr, eaddr, expr)` at offset `pos`, returning `(bytes . relocs)`.
xa_dwl_one_loclist(Saddr, Eaddr, Expr, Pos, Rel1) ->
    Bytes = xa_dw_join([xa_dw_u64(Saddr), xa_dw_u64(Eaddr), xa_dw_u16(al_len(Expr)), Expr, xa_dw_u64(0), xa_dw_u64(0)]),
    Rels = case (Rel1 =:= nil orelse Rel1 =:= []) of
        true -> nil;
        false -> [al_cons(al_wrap((Pos + 8)), Rel1), al_cons(Pos, Rel1)]
    end,
    al_cons(Bytes, Rels).

%% Validate one local record `rec` at its `xdbg_vs_*` start address, verifying branch-target, no-fall-through, and
%% preceding-instruction register/frame-slot write checks; returns `#(nm file line vty saddr eaddr expr nil)` or nil.
xa_dwl_try_one_var(Rec, Fstarts, Flo, Fhi, Img, Vb, Tcnt, Nofall, Pmap, A64) ->
    Idx = al_at(Rec, 0),
    Saddr = case is_map(Fstarts) of
        true -> maps:get(Idx, Fstarts, nil);
        false -> nil
    end,
    case ((not is_number(Saddr)) orelse (Saddr < Flo) orelse (Saddr >= Fhi)) of
        true -> nil;
        false ->
            Soff = al_wrap((Saddr - Flo)),
            case ((is_map(Tcnt) andalso maps:is_key(Soff, Tcnt)) orelse
                (is_map(Nofall) andalso maps:is_key(Soff, Nofall))) of
                true -> nil;
                false ->
                    Xloc = al_at(Rec, 5),
                    Off = al_wrap((Flo - Vb)),
                    Fnlen = al_wrap((Fhi - Flo)),
                    Prel = case is_map(Pmap) of
                        true -> maps:get(Soff, Pmap, nil);
                        false -> nil
                    end,
                    WOk = case (al_car(Xloc) =:= mem) of
                        true -> xa_dwl_mem_written_p(Img, Off, Fnlen, Soff, Soff, al_cdr(Xloc), Tcnt, Nofall, Pmap, A64, 4);
                        false ->
                            case is_number(Prel) of
                                true ->
                                    xa_dwl_inst_writes_loc_p(Img, al_wrap((Off + Prel)), al_wrap((Off + Soff)), Xloc, A64);
                                false -> nil
                            end
                    end,
                    case (not al_truthy(WOk)) of
                        true -> nil;
                        false ->
                            Eoff = xa_dwl_local_end_off(Img, Off, Fnlen, Soff, Soff, Tcnt, Xloc, nil, nil, A64),
                            Eaddr = al_wrap((Flo + Eoff)),
                            Expr = xa_dwl_local_expr(al_at(Rec, 4), Xloc, A64),
                            case ((Eaddr =< Saddr) orelse (Eaddr > Fhi) orelse (al_len(Expr) =:= 0)) of
                                true -> nil;
                                false -> al_vec([al_at(Rec, 1), al_at(Rec, 2), al_at(Rec, 3), al_at(Rec, 4), Saddr, Eaddr, Expr, nil])
                            end
                    end
            end
    end.

%% Collect raw local variable records for one function, falling back to the boxed `val` record (slot 7) if an
%% unboxed candidate fails machine-byte verification.
xa_dwl_collect_raw_vars(Recs, Fstarts, Flo, Fhi, Img, Vb, Tcnt, Nofall, Pmap, A64, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Rec = al_car(Recs),
            Hit0 = xa_dwl_try_one_var(Rec, Fstarts, Flo, Fhi, Img, Vb, Tcnt, Nofall, Pmap, A64),
            Fb = case ((Hit0 =:= nil orelse Hit0 =:= []) andalso (al_len(Rec) > 7)) of
                true -> al_at(Rec, 7);
                false -> nil
            end,
            Hit = case (not (Hit0 =:= nil orelse Hit0 =:= [])) of
                true -> Hit0;
                false -> case (is_tuple(Fb) andalso element(1, Fb) =:= al_vec) of
                    true -> xa_dwl_try_one_var(Fb, Fstarts, Flo, Fhi, Img, Vb, Tcnt, Nofall, Pmap, A64);
                    false -> nil
                end
            end,
            xa_dwl_collect_raw_vars(
                al_cdr(Recs),
                Fstarts,
                Flo,
                Fhi,
                Img,
                Vb,
                Tcnt,
                Nofall,
                Pmap,
                A64,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Acc;
                    false -> al_cons(Hit, Acc)
                end
            )
    end.

%% Clip any earlier local record in `done` with the same name as `nm` that overlaps `[inner-s, inner-e)`.
xa_dwl_clip_outer(Done, Nm, InnerS, InnerE, Acc) ->
    case (Done =:= nil orelse Done =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Done),
            case ((al_at(It, 0) =:= Nm) andalso (al_at(It, 4) < InnerE) andalso (al_at(It, 5) > InnerS)) of
                true ->
                    xa_dwl_clip_outer(
                        al_cdr(Done),
                        Nm,
                        InnerS,
                        InnerE,
                        case (al_at(It, 4) < InnerS) of
                            true -> al_cons(al_vec([
                            al_at(It, 0),
                            al_at(It, 1),
                            al_at(It, 2),
                            al_at(It, 3),
                            al_at(It, 4),
                            InnerS,
                            al_at(It, 6),
                            al_at(It, 7)
                        ]), Acc);
                            false -> case (al_at(It, 5) > InnerE) of
                                true -> al_cons(al_vec([
                            al_at(It, 0),
                            al_at(It, 1),
                            al_at(It, 2),
                            al_at(It, 3),
                            InnerE,
                            al_at(It, 5),
                            al_at(It, 6),
                            al_at(It, 7)
                        ]), Acc);
                                false -> Acc
                            end
                        end
                    );
                false -> xa_dwl_clip_outer(al_cdr(Done), Nm, InnerS, InnerE, al_cons(It, Acc))
            end
    end.

%% Resolve shadowed `let` bindings in `raws`: mark each shadowed inner binding for `DW_TAG_lexical_block` and clip
%% any overlapping earlier binding of the same name while preserving disjoint sibling-branch bindings.
xa_dwl_resolve_shadows(Raws, Seen, Done) ->
    case (Raws =:= nil orelse Raws =:= []) of
        true -> Done;
        false ->
            It = al_car(Raws),
            Nm = al_at(It, 0),
            case maps:is_key(Nm, Seen) of
                true ->
                    Done1 = xa_dwl_clip_outer(Done, Nm, al_at(It, 4), al_at(It, 5), nil),
                    Nit = al_vec([
                        al_at(It, 0),
                        al_at(It, 1),
                        al_at(It, 2),
                        al_at(It, 3),
                        al_at(It, 4),
                        al_at(It, 5),
                        al_at(It, 6),
                        true
                    ]),
                    xa_dwl_resolve_shadows(al_cdr(Raws), Seen, (Done1 ++ [Nit]));
                false -> xa_dwl_resolve_shadows(al_cdr(Raws), al_put(Seen, Nm, true), (Done ++ [It]))
            end
    end.

%% Emit `.debug_loc` entries for shadow-resolved local records, producing
%% `#(nm file line vty loc-off expr-or-nil block-p saddr eaddr)`: `(entries pos loc rels)`.
xa_dwl_emit_var_locs(Items, Pos, Loc, Rels, Rel1, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> [lists:reverse(Acc), Pos, Loc, Rels];
        false ->
            It = al_car(Items),
            Saddr = al_at(It, 4),
            Eaddr = al_at(It, 5),
            Ll = xa_dwl_one_loclist(Saddr, Eaddr, al_at(It, 6), Pos, Rel1),
            xa_dwl_emit_var_locs(
                al_cdr(Items),
                al_wrap((Pos + al_len(al_car(Ll)))),
                al_cons(al_car(Ll), Loc),
                (al_cdr(Ll) ++ Rels),
                Rel1,
                al_cons(al_vec([
                    al_at(It, 0),
                    al_at(It, 1),
                    al_at(It, 2),
                    al_at(It, 3),
                    Pos,
                    nil,
                    al_at(It, 7),
                    Saddr,
                    Eaddr
                ]), Acc)
            )
    end.

%% Build `DW_TAG_variable` entries for one function's resolved locals using branch-target, no-fall-through, and
%% preceding-instruction write guards. Fails closed (drops locals) when instruction decoding fails.
xa_dwl_fn_vars(Recs, Fstarts, Flo, Fhi, Img, Vb, Pos, Loc, Rels, A64, Rel1, Jts, Acc) ->
    Off = al_wrap((Flo - Vb)),
    Fnlen = al_wrap((Fhi - Flo)),
    Dec = xa_dwc_fn_decode(Img, Off, al_wrap((Off + Fnlen)), Off, nil, A64),
    case (not al_truthy(al_car(Dec))) of
        true -> [nil, Pos, Loc, Rels];
        false ->
            Decs = lists:reverse(al_cdr(Dec)),
            Tcnt0 = xa_dwl_target_counts(xa_dwc_fn_targets(Decs, Fnlen, nil, A64), #{}),
            Tcnt = xa_dwl_add_jt_targets(Jts, Flo, Fhi, Tcnt0),
            Nofall = xa_dwl_nofall_set(Img, Off, Decs, #{}, A64),
            Pmap = xa_dwl_prev_map(Img, Off, Fnlen, 0, #{}, A64),
            Raws = xa_dwl_collect_raw_vars(Recs, Fstarts, Flo, Fhi, Img, Vb, Tcnt, Nofall, Pmap, A64, nil),
            Resolved = xa_dwl_resolve_shadows(Raws, #{}, nil),
            xa_dwl_emit_var_locs(Resolved, Pos, Loc, Rels, Rel1, Acc)
    end.

%% Parameter location-list relocations for Mach-O 64 (`rel1` non-nil) across ranges `rs` starting at `pos`.
xa_dwl_param_loc_rels(Rs, Pos, Rel1, A64, PtrP, Acc) ->
    case ((Rs =:= nil orelse Rs =:= []) orelse (Rel1 =:= nil orelse Rel1 =:= [])) of
        true -> Acc;
        false ->
            R = al_car(Rs),
            E = xa_dwl_home_expr(al_nth(2, R), A64, PtrP),
            Esz = al_wrap((18 + al_len(E))),
            xa_dwl_param_loc_rels(
                al_cdr(Rs),
                al_wrap((Pos + Esz)),
                Rel1,
                A64,
                PtrP,
                [al_cons(al_wrap((Pos + 8)), Rel1) | al_cons(al_cons(Pos, Rel1), Acc)]
            )
    end.

%% Normalize a type-table parameter type into a DWARF type-map key (`"struct:<name>"`, `"data:<name>"`, or `"val"`).
xa_dwl_param_type_key(Ty) ->
    case is_list(Ty) of
        true -> S = string:lowercase(Ty),
        case (al_truthy(xa_dw_prefix_p(S, "struct:")) orelse al_truthy(xa_dw_prefix_p(S, "data:"))) of
            true -> S;
            false -> "val"
        end;
        false -> case is_atom(Ty) of
            true -> xa_dwl_param_type_key(al_str(Ty));
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> xa_dwl_param_type_key(al_car(Ty));
                false -> "val"
            end
        end
    end.

%% Parameter type-key list for function `name` from `ftypes` (nil when unavailable).
xa_dwl_fn_ptypes(Name, Ftypes) ->
    Hit = case (Ftypes =:= nil orelse Ftypes =:= []) of
        true -> nil;
        false -> xa_sb_get(Name, Ftypes)
    end,
    case ((is_list(Hit) andalso Hit =/= []) andalso
        al_pairp(al_cdr(Hit)) andalso
        al_pairp(al_car(al_cdr(Hit)))) of
        true -> al_car(al_cdr(Hit));
        false -> nil
    end.

%% Like `xa-dwl-fn-params`, also collecting Mach-O 64 `rel1` relocations on `.debug_loc` range entries and
%% carrying per-parameter type keys `(list name loc-off-or-nil ty-key)`.
xa_dwl_fn_params_rel(Names, Ptys, Ranges, Base, Pos, Loc, Rels, Acc, A64, Rel1) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> [lists:reverse(Acc), Pos, Loc, Rels];
        false ->
            Rs = case (is_list(Ranges) andalso Ranges =/= []) of
                true -> al_car(Ranges);
                false -> nil
            end,
            Tk = case (is_list(Ptys) andalso Ptys =/= []) of
                true -> xa_dwl_param_type_key(al_car(Ptys));
                false -> "val"
            end,
            Pt1 = case (is_list(Ptys) andalso Ptys =/= []) of
                true -> al_cdr(Ptys);
                false -> nil
            end,
            case (Rs =:= nil orelse Rs =:= []) of
                true ->
                    xa_dwl_fn_params_rel(
                        al_cdr(Names),
                        Pt1,
                        case (is_list(Ranges) andalso Ranges =/= []) of
                            true -> al_cdr(Ranges);
                            false -> nil
                        end,
                        Base,
                        Pos,
                        Loc,
                        Rels,
                        al_cons([al_car(Names), nil, Tk], Acc),
                        A64,
                        Rel1
                    );
                false ->
                    PtrP = xa_dwl_ptr_type_p(Tk),
                    Ll = xa_dwl_loclist(Rs, Base, nil, A64, PtrP),
                    Pr = xa_dwl_param_loc_rels(Rs, Pos, Rel1, A64, PtrP, Rels),
                    xa_dwl_fn_params_rel(
                        al_cdr(Names),
                        Pt1,
                        al_cdr(Ranges),
                        Base,
                        al_wrap((Pos + al_len(Ll))),
                        al_cons(Ll, Loc),
                        Pr,
                        al_cons([al_car(Names), Pos, Tk], Acc),
                        A64,
                        Rel1
                    )
            end
    end.

%% Compute both formal parameters and local variables for all user records `fs`:
%% returns `#(param-map var-map debug-loc-bytes loc-rels)`.
xa_dwl_cu_all(Fs, Funs, Ftypes, Img, Vb, FnLocalsMap, VarStarts, Jts, A64, Rel1, Pm, Vm, Pos, Loc, Rels) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_vec([Pm, Vm, xa_dw_join(lists:reverse(Loc)), Rels]);
        false ->
            F = al_car(Fs),
            Flo = al_at(F, 0),
            Fhi = al_at(F, 1),
            Jts1 = xa_dws_skip_below(Jts, Flo),
            Rec = case ((not (Funs =:= nil orelse Funs =:= [])) andalso
                al_truthy(al_at(F, 3)) andalso
                (al_at(F, 6) =:= 0) andalso
                (not al_truthy(xa_dwl_f64_fn_p(al_at(F, 2), Ftypes)))) of
                true -> xa_sb_get_val(al_at(F, 2), Funs);
                false -> nil
            end,
            Pnames = case (Rec =:= nil orelse Rec =:= []) of
                true -> nil;
                false -> xa_dwl_params(Rec)
            end,
            Ptys = case (Pnames =:= nil orelse Pnames =:= []) of
                true -> nil;
                false -> xa_dwl_fn_ptypes(al_at(F, 2), Ftypes)
            end,
            Im = case (Pnames =:= nil orelse Pnames =:= []) of
                true -> al_cons(0, 0);
                false -> xa_dwl_fn_inv(al_at(F, 2), Rec, Pnames)
            end,
            Pr = case (Pnames =:= nil orelse Pnames =:= []) of
                true -> [nil, Pos, Loc, Rels];
                false ->
                    xa_dwl_fn_params_rel(
                        Pnames,
                        Ptys,
                        xa_dwl_fn_locs_jt_inv(
                            Img,
                            al_wrap((Flo - Vb)),
                            al_wrap((Fhi - Flo)),
                            al_len(Pnames),
                            A64,
                            xa_dwl_jt_rel_list(Jts1, Flo, Fhi, nil),
                            al_car(Im),
                            al_cdr(Im)
                        ),
                        Flo,
                        Pos,
                        Loc,
                        Rels,
                        nil,
                        A64,
                        Rel1
                    )
            end,
            Pm1 = case al_null(al_nth(0, Pr)) of
                true -> Pm;
                false -> al_put(Pm, Flo, al_nth(0, Pr))
            end,
            Lhit = case (al_truthy(al_at(F, 3)) andalso is_map(FnLocalsMap)) of
                true -> xa_dwl_find_fn_entry(al_at(F, 7), FnLocalsMap);
                false -> nil
            end,
            Vr = case (Lhit =:= nil orelse Lhit =:= []) of
                true -> [nil, al_nth(1, Pr), al_nth(2, Pr), al_nth(3, Pr)];
                false ->
                    xa_dwl_fn_vars(
                        al_cdr(Lhit),
                        case is_map(VarStarts) of
                            true -> maps:get(al_car(Lhit), VarStarts, nil);
                            false -> nil
                        end,
                        Flo,
                        Fhi,
                        Img,
                        Vb,
                        al_nth(1, Pr),
                        al_nth(2, Pr),
                        al_nth(3, Pr),
                        A64,
                        Rel1,
                        Jts1,
                        nil
                    )
            end,
            Vm1 = case al_null(al_nth(0, Vr)) of
                true -> Vm;
                false -> al_put(Vm, Flo, al_nth(0, Vr))
            end,
            xa_dwl_cu_all(
                al_cdr(Fs),
                Funs,
                Ftypes,
                Img,
                Vb,
                FnLocalsMap,
                VarStarts,
                Jts1,
                A64,
                Rel1,
                Pm1,
                Vm1,
                al_nth(1, Vr),
                al_nth(2, Vr),
                al_nth(3, Vr)
            )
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

