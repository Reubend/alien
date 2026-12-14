% [Alien pure view (erlang) | 260 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_loop_lsr_cold_dom_p/5, xa_air_opt_loop_lsr_csp_scan/6, xa_air_opt_loop_lsr_inst_clob_mask/2, xa_air_opt_loop_lsr_clob/9, xa_air_opt_loop_lsr_hdr_gp/2, xa_air_opt_loop_lsr_canon_var/3, xa_air_opt_loop_lsr_remat_p/1, xa_air_opt_loop_lsr_inv_gp/2, xa_air_opt_ptw_order_dump/1, xa_air_opt_no_sb2_fn/1, xa_air_opt_no_sb2_fns/2, xa_air_opt_no_sb2_mod/1, xa_air_r5_collect_inc_args/4, xa_air_r5_dom_children/3, xa_air_r5_has_hot_pred_m/2, xa_air_r5_ll_used_pfx/2, xa_air_r5_collect_jb_inc/4, xa_air_r5_has_lh_p/3, xa_air_r5ub_ops_has_var/2, xa_air_r5_has_lenload_p/3, xa_air_r5_scan_flags/4, xa_air_r19_nn_bparams/8, xa_air_opt_r3_drop_dup_bce_fn/1, xa_air_r19ll_rets_cover_p/6, xa_air_opt_r19_sentinel_bce_fn/1, xa_air_opt_r19_simd_early_exit_fn/1, xa_air_r20_add_nn_map/2, xa_air_r20_add_nn_inbounds_p/8, xa_air_opt_r20_dup_disp_fn/1, xa_air_r20_rf_edge_rm/8, xa_air_r19_inl_pwf_text/1, xa_air_r19_verify_text/1, xa_air_opt_kd_drw/6, xa_air_opt_kd_rem_st/6, xa_air_opt_kd_umagic/4, xa_air_opt_kd_div_rw/3, xa_air_opt_kd_rem_selftest/0, xa_air_r17sf_pred_ents/5, xa_air_opt_r17_unroll_const_fn/1, xa_air_opt_r17_untag_select_fn/1, xa_air_opt_r17_stlf_sink_fn/1, xa_air_r13sg_wg_direct_p/5, xa_air_r13sg_sink_a_fb/4, xa_air_opt_r17_inv_bparam_fn/1, xa_air_opt_r17_ret_param_fns/1]).

%% True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block.
% -spec xa_air_opt_loop_lsr_cold_dom_p(integer(), integer(), any(), any(), integer()) -> any().
xa_air_opt_loop_lsr_cold_dom_p(B, H, Blocks, Idom, Fuel) ->
    At = xa_air_blk_attrs(al_at(Blocks, B)),
    P = maps:get(B, Idom, nil),
    case (al_truthy(xa_air_opt_licm_tag_p(At, "cold")) orelse
        al_truthy(xa_air_opt_licm_tag_p(At, "pwf-cold"))) of
        true -> true;
        false -> case ((B =:= H) orelse (Fuel =< 0) orelse (P =:= nil orelse P =:= []) orelse (P =:= B)) of
            true -> nil;
            false -> xa_air_opt_loop_lsr_cold_dom_p(P, H, Blocks, Idom, al_wrap((Fuel - 1)))
        end
    end.

%% Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints).
% -spec xa_air_opt_loop_lsr_csp_scan(any(), integer(), integer(), integer(), any(), integer()) -> any().
xa_air_opt_loop_lsr_csp_scan(Blocks, B, Nb, I, Insts, Ni) ->
    case (I < Ni) of
        true -> Op = xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Insts, I))),
        case (not ((Op =:= "h.catch.enter") orelse (Op =:= "h.arena.enter") orelse (Op =:= "h.arena.exit"))) of
            true ->
                xa_air_opt_loop_lsr_csp_scan(Blocks, B, Nb, al_wrap((I + 1)), Insts, Ni);
            false -> nil
        end;
        false -> case (B >= Nb) of
            true -> true;
            false -> Blk = al_at(Blocks, B),
            Is = xa_air_blk_insts(Blk),
            case (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "handler"))) of
                true ->
                    xa_air_opt_loop_lsr_csp_scan(Blocks, al_wrap((B + 1)), Nb, 0, Is, al_len(Is));
                false -> nil
            end
        end
    end.

%% Bit position (bits 0..7) of one x86-64 caller-saved GPR in `rax/rcx/rdx/rsi/rdi/r8/r9/r10`, or 0 for non-GPR/reserved.
% local
% -spec xa_air_opt_loop_lsr_reg_bit(any()) -> integer().
xa_air_opt_loop_lsr_reg_bit(R) ->
    case (R =:= "rax") of
        true -> 1;
        false -> case (R =:= "rcx") of
            true -> 2;
            false -> case (R =:= "rdx") of
                true -> 4;
                false -> case (R =:= "rsi") of
                    true -> 8;
                    false -> case (R =:= "rdi") of
                        true -> 16;
                        false -> case (R =:= "r8") of
                            true -> 32;
                            false -> case (R =:= "r9") of
                                true -> 64;
                                false -> case (R =:= "r10") of
                                    true -> 128;
                                    false -> 0
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Union bitmask (0..255) of caller-saved GPRs in register list `rs` (`'all` means all 8 caller-saved GPRs).
% local
% -spec xa_air_opt_loop_lsr_regs_mask(any(), integer()) -> integer().
xa_air_opt_loop_lsr_regs_mask(Rs, M) ->
    case (Rs =:= all) of
        true -> 255;
        false -> case ((Rs =:= nil orelse Rs =:= []) orelse (M =:= 255)) of
            true -> M;
            false -> xa_air_opt_loop_lsr_regs_mask(al_cdr(Rs), (M bor xa_air_opt_loop_lsr_reg_bit(al_car(Rs))))
        end
    end.

%% Popcount of an 8-bit caller-saved GPR clobber bitmask (0..8).
% local
% -spec xa_air_opt_loop_lsr_pop8(integer(), integer()) -> integer().
xa_air_opt_loop_lsr_pop8(M, Acc) ->
    case (M =:= 0) of
        true -> Acc;
        false -> xa_air_opt_loop_lsr_pop8((M band al_wrap((M - 1))), al_wrap((Acc + 1)))
    end.

%% Caller-saved GPR clobber bitmask (0..255) for `ins` derived from x86-64 backend constraints; `csp-here` applies
%% only in `cold` blocks of CSP-eligible functions.
% -spec xa_air_opt_loop_lsr_inst_clob_mask(any(), any()) -> integer().
xa_air_opt_loop_lsr_inst_clob_mask(Ins, CspHere) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    Ln = al_len(Op),
    C0 = case (Ln > 0) of
        true -> al_at(Op, 0);
        false -> 0
    end,
    case (C0 =:= 108) of
        true -> C2 = case (Ln > 2) of
            true -> al_at(Op, 2);
            false -> 0
        end,
        case ((C2 =:= 105) andalso
            (Op =:= "l.isa") andalso
            al_truthy(begin
                Ka = xa_air_v_get_attr(xa_air_inst_attrs(Ins), "isa"),
                ((is_list(Ka) andalso Ka =/= []) andalso
                    ((al_cdr(Ka) =:= "a64-hvc0") orelse (al_cdr(Ka) =:= "a64-smc0")))
            end)) of
            true -> 255;
            false -> xa_air_opt_loop_lsr_regs_mask(xa_be_x64_mir_l_clobbers(Op, C2, xa_air_inst_args(Ins), all), 0)
        end;
        false -> case (C0 =:= 118) of
            true -> 0;
            false -> case (C0 =:= 104) of
                true -> Info = xa_air_op_info(Op),
                case ((Info =:= nil orelse Info =:= []) orelse (not ((al_nth(5, Info) band 497) =:= 0))) of
                    true -> 255;
                    false -> 0
                end;
                false -> case (C0 =:= 99) of
                    true -> case ((Op =:= "call.ext") orelse (Op =:= "call.ext.raw") orelse (Op =:= "call.clo")) of
                        true -> 255;
                        false -> case (Op =:= "call.rt") of
                            true -> As = xa_air_inst_args(Ins),
                            Nm = xa_air_v_callee_name(As),
                            Na = xa_list_len(As),
                            Nd = xa_list_len(xa_air_inst_dsts(Ins)),
                            case ((Nm =:= "rt_w1d_hash_seed") andalso (Na =:= 1) andalso (Nd =:= 1)) of
                                true -> 0;
                                false -> case (((Nm =:= "rt_w1d_in_nursery") orelse (Nm =:= "rt_w1d_vec_writable")) andalso
                                    (Na =:= 2) andalso
                                    (Nd =:= 1)) of
                                    true -> 128;
                                    false -> case (al_truthy(CspHere) andalso
                                        (not (is_list(Nm) andalso al_truthy(xa_be_x64_rt_nogc_p(Nm)))) andalso
                                        (not al_truthy(xa_air_opt_l_dp_nogc_call_p(Op, xa_air_inst_attrs(Ins))))) of
                                        true -> 0;
                                        false -> 255
                                    end
                                end
                            end;
                            false -> case (al_truthy(CspHere) andalso ((Op =:= "call") orelse (Op =:= "call.u"))) of
                                true -> 0;
                                false -> 255
                            end
                        end
                    end;
                    false -> 255
                end
            end
        end
    end.

%% Distinct caller-saved GPR clobber count (0..8) from the union of clobbered registers across `bids`.
% -spec xa_air_opt_loop_lsr_clob(any(), any(), any(), any(), integer(), integer(), any(), integer(), any()) -> integer().
xa_air_opt_loop_lsr_clob(Bids, Fn, Blocks, Csp, Mask, I, Insts, Ni, CspHere) ->
    case (Mask =:= 255) of
        true -> 8;
        false -> case (I < Ni) of
            true -> xa_air_opt_loop_lsr_clob(
                Bids,
                Fn,
                Blocks,
                Csp,
                (Mask bor xa_air_opt_loop_lsr_inst_clob_mask(al_at(Insts, I), CspHere)),
                al_wrap((I + 1)),
                Insts,
                Ni,
                CspHere
            );
            false -> case (Bids =:= nil orelse Bids =:= []) of
                true -> xa_air_opt_loop_lsr_pop8(Mask, 0);
                false -> Blk = al_at(Blocks, al_car(Bids)),
                Dc = xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold"),
                Fa = xa_air_fn_attrs(Fn),
                Is = xa_air_blk_insts(Blk),
                Csp1 = case (al_truthy(Dc) andalso (Csp =:= unk)) of
                    true ->
                        case (not al_truthy(xa_air_opt_licm_tag_p(Fa, "isr"))) of
                            true ->
                                case (not al_truthy(xa_air_opt_licm_tag_p(Fa, "acr-preempt"))) of
                                    true ->
                                        xa_air_opt_loop_lsr_csp_scan(Blocks, 0, al_len(Blocks), 0, nil, 0);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> Csp
                end,
                xa_air_opt_loop_lsr_clob(
                    al_cdr(Bids),
                    Fn,
                    Blocks,
                    Csp1,
                    Mask,
                    0,
                    Is,
                    al_len(Is),
                    case al_truthy(Dc) of true -> Csp1; false -> nil end
                )
            end
        end
    end.

%% True when AIR type `ty` occupies a GPR (`'gp` class or materialized `b1`; excludes FP and SIMD).
% local
xa_air_opt_loop_lsr_gp_ty_p(Ty) ->
    ((xa_air_opt_licm_rclass(Ty) =:= gp) orelse (Ty =:= "b1")).

%% Number of GPR-occupying header parameters in `ps` (includes materialized `b1`; excludes FP and SIMD).
% -spec xa_air_opt_loop_lsr_hdr_gp(any(), integer()) -> integer().
xa_air_opt_loop_lsr_hdr_gp(Ps, N) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> N;
        false ->
            xa_air_opt_loop_lsr_hdr_gp(
                al_cdr(Ps),
                case al_truthy(xa_air_opt_loop_lsr_gp_ty_p(al_nth(1, al_car(Ps)))) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops.
% -spec xa_air_opt_loop_lsr_canon_var(any(), any(), integer()) -> any().
xa_air_opt_loop_lsr_canon_var(Vn, Fx, D) ->
    Ins = case (D >= 8) of
        true -> nil;
        false -> xa_air_opt_loop_def(Vn, Fx)
    end,
    case (Ins =:= nil orelse Ins =:= []) of
        true -> Vn;
        false ->
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((is_list(As) andalso As =/= []) andalso
                al_truthy(xa_air_opt_licm_var_p(al_car(As))) andalso
                ((Op =:= "l.val.bits") orelse
                    (Op =:= "l.fix.word") orelse
                    (Op =:= "l.copy") orelse
                    (Op =:= "h.refine"))) of
                true -> xa_air_opt_loop_lsr_canon_var(al_nth(1, al_car(As)), Fx, al_wrap((D + 1)));
                false -> Vn
            end
    end.

%% True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR.
xa_air_opt_loop_lsr_remat_p(Ins) ->
    case (not (Ins =:= nil orelse Ins =:= [])) of
        true ->
            begin
                Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
                As = xa_air_inst_args(Ins),
                case case (Op =:= "h.const") of
                    true ->
                        case (is_list(As) andalso As =/= []) of
                            true ->
                                case al_pairp(al_car(As)) of
                                    true ->
                                        begin
                                            Tg = al_car(al_car(As)),
                                            ((Tg =:= 'imm-nil') orelse
                                                (Tg =:= 'imm-t') orelse
                                                ((Tg =:= 'imm-i') andalso
                                                    is_number(al_nth(1, al_car(As))) andalso
                                                    (al_nth(1, al_car(As)) >= -268435456) andalso
                                                    (al_nth(1, al_car(As)) < 268435456)))
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (Op =:= "l.add") of true -> xa_air_opt_licm_no_vars_p(As); false -> nil end
                end
            end;
        false -> nil
    end.

%% Collects successor block IDs referenced by `ops` (`blk-ref` and `sw-arm` targets) into `(seen . acc)`.
% local
xa_air_opt_loop_lsr_succs_ops(Ops, Blkidx, Seen, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            A = al_car(Ops),
            Bn = case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'blk-ref')) of
                true -> al_nth(1, A);
                false -> case ((is_list(A) andalso A =/= []) andalso
                    (al_car(A) =:= 'sw-arm') andalso
                    al_pairp(al_nth(2, A)) andalso
                    (al_car(al_nth(2, A)) =:= 'blk-ref')) of
                    true -> al_nth(1, al_nth(2, A));
                    false -> nil
                end
            end,
            Tid = case (Bn =:= nil orelse Bn =:= []) of
                true -> nil;
                false -> maps:get(Bn, Blkidx, nil)
            end,
            case (is_number(Tid) andalso (not maps:is_key(Tid, Seen))) of
                true -> xa_air_opt_loop_lsr_succs_ops(al_cdr(Ops), Blkidx, al_put(Seen, Tid, true), al_cons(Tid, Acc));
                false -> xa_air_opt_loop_lsr_succs_ops(al_cdr(Ops), Blkidx, Seen, Acc)
            end
    end.

%% Collects all CFG successor IDs of block `blk` (both terminator targets and abnormal instruction `blk-ref` targets).
% local
% -spec xa_air_opt_loop_lsr_blk_succs(any(), any(), integer(), list(), integer(), any(), any()) -> any().
xa_air_opt_loop_lsr_blk_succs(Blk, Blkidx, I, Insts, Ni, Seen, Acc) ->
    case (I < Ni) of
        true ->
            R = xa_air_opt_loop_lsr_succs_ops(xa_air_inst_args(al_at(Insts, I)), Blkidx, Seen, Acc),
            xa_air_opt_loop_lsr_blk_succs(Blk, Blkidx, al_wrap((I + 1)), Insts, Ni, al_car(R), al_cdr(R));
        false ->
            Tm = xa_air_blk_term(Blk),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> Acc;
                false -> al_cdr(xa_air_opt_loop_lsr_succs_ops(xa_air_term_args(Tm), Blkidx, Seen, Acc))
            end
    end.

%% Prepends unvisited successors `ss` to `wl` and marks them in `reach`, returning `(wl . reach)`.
% local
xa_air_opt_loop_lsr_add_unseen(Ss, Wl, Reach) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> al_cons(Wl, Reach);
        false -> case maps:is_key(al_car(Ss), Reach) of
            true -> xa_air_opt_loop_lsr_add_unseen(al_cdr(Ss), Wl, Reach);
            false -> xa_air_opt_loop_lsr_add_unseen(al_cdr(Ss), al_cons(al_car(Ss), Wl), al_put(Reach, al_car(Ss), true))
        end
    end.

%% Collects blocks reachable from header `h` up to `cap`, returning `(reach . succ-m)` or nil on cap overflow.
% local
% -spec xa_air_opt_loop_lsr_reach(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_loop_lsr_reach(Wl, Blocks, Blkidx, Reach, SuccM, Cap) ->
    case (al_len(Reach) > Cap) of
        true -> nil;
        false -> case (Wl =:= nil orelse Wl =:= []) of
            true -> al_cons(Reach, SuccM);
            false -> B = al_car(Wl),
            Blk = al_at(Blocks, B),
            Is = xa_air_blk_insts(Blk),
            Ss = xa_air_opt_loop_lsr_blk_succs(Blk, Blkidx, 0, Is, al_len(Is), #{}, nil),
            Pr = xa_air_opt_loop_lsr_add_unseen(Ss, al_cdr(Wl), Reach),
            xa_air_opt_loop_lsr_reach(al_car(Pr), Blocks, Blkidx, al_cdr(Pr), al_put(SuccM, B, Ss), Cap)
        end
    end.

%% Filters `rpo` to blocks in `reach`, reversing into reverse-RPO order.
% local
xa_air_opt_loop_lsr_rev_reach(Rpo, Reach, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Acc;
        false -> case maps:is_key(al_car(Rpo), Reach) of
            true -> xa_air_opt_loop_lsr_rev_reach(al_cdr(Rpo), Reach, al_cons(al_car(Rpo), Acc));
            false -> xa_air_opt_loop_lsr_rev_reach(al_cdr(Rpo), Reach, Acc)
        end
    end.

%% Records upward-exposed `'var` reads from `ops` (including `blk-ref`/`sw-arm` edge args) not in `defs`.
% local
xa_air_opt_loop_lsr_ops_uses(Ops, Defs, Uses) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Uses;
        false ->
            A = al_car(Ops),
            case al_truthy(xa_air_opt_licm_var_p(A)) of
                true -> Vn = al_nth(1, A),
                xa_air_opt_loop_lsr_ops_uses(
                    al_cdr(Ops),
                    Defs,
                    case (maps:is_key(Vn, Defs) orelse maps:is_key(Vn, Uses)) of
                        true -> Uses;
                        false -> al_put(Uses, Vn, true)
                    end
                );
                false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'blk-ref')) of
                    true -> xa_air_opt_loop_lsr_ops_uses(xa_append_fast(al_nth(2, A), al_cdr(Ops)), Defs, Uses);
                    false -> case ((is_list(A) andalso A =/= []) andalso
                        (al_car(A) =:= 'sw-arm') andalso
                        al_pairp(al_nth(2, A)) andalso
                        (al_car(al_nth(2, A)) =:= 'blk-ref')) of
                        true -> xa_air_opt_loop_lsr_ops_uses(xa_append_fast(al_nth(2, al_nth(2, A)), al_cdr(Ops)), Defs, Uses);
                        false -> xa_air_opt_loop_lsr_ops_uses(al_cdr(Ops), Defs, Uses)
                    end
                end
            end
    end.

%% Scans `insts[i..ni)` forward, recording upward-exposed reads in `uses` and definitions in `defs`.
% local
% -spec xa_air_opt_loop_lsr_blk_ud(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_loop_lsr_blk_ud(Insts, I, Ni, Uses, Defs) ->
    case (I >= Ni) of
        true -> al_cons(Uses, Defs);
        false ->
            Ins = al_at(Insts, I),
            U1 = xa_air_opt_loop_lsr_ops_uses(xa_air_inst_args(Ins), Defs, Uses),
            D1 = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_inst_dsts(Ins), nil), Defs),
            xa_air_opt_loop_lsr_blk_ud(Insts, al_wrap((I + 1)), Ni, U1, D1)
    end.

%% Builds `(uses . defs)` map for every block in `rbids` (params in `defs`, terminator/exit edge args in `uses`).
% local
xa_air_opt_loop_lsr_ud_map(Rbids, Blocks, Acc) ->
    case (Rbids =:= nil orelse Rbids =:= []) of
        true -> Acc;
        false ->
            B = al_car(Rbids),
            Blk = al_at(Blocks, B),
            Is = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Pd = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_blk_params(Blk), nil), #{}),
            Ud = xa_air_opt_loop_lsr_blk_ud(Is, 0, al_len(Is), #{}, Pd),
            U2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> al_car(Ud);
                false -> xa_air_opt_loop_lsr_ops_uses(xa_air_term_args(Tm), al_cdr(Ud), al_car(Ud))
            end,
            xa_air_opt_loop_lsr_ud_map(al_cdr(Rbids), Blocks, al_put(Acc, B, al_cons(U2, al_cdr(Ud))))
    end.

%% Unions `lin[s] \ defs` for every successor `s` in `ss` into `acc`.
% local
xa_air_opt_loop_lsr_succs_in(Ss, Lin, Defs, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false ->
            Li = maps:get(al_car(Ss), Lin, nil),
            xa_air_opt_loop_lsr_succs_in(
                al_cdr(Ss),
                Lin,
                Defs,
                case (Li =:= nil orelse Li =:= []) of
                    true -> Acc;
                    false -> xa_air_opt_licm_lv_union(maps:keys(Li), Li, Defs, Acc)
                end
            )
    end.

%% One backward CFG liveness pass over `rbids`: `lin[b] = uses[b] U ((U_{s in succs[b]} lin[s]) \ defs[b])`.
% local
xa_air_opt_loop_lsr_live_pass(Rbids, UdM, SuccM, Lin, Chg) ->
    case (Rbids =:= nil orelse Rbids =:= []) of
        true -> al_cons(Lin, Chg);
        false ->
            B = al_car(Rbids),
            Ud = maps:get(B, UdM, nil),
            Old = maps:get(B, Lin, nil),
            In1 = xa_air_opt_loop_lsr_succs_in(maps:get(B, SuccM, nil), Lin, al_cdr(Ud), al_car(Ud)),
            Grew = ((Old =:= nil orelse Old =:= []) orelse (not (al_len(In1) =:= al_len(Old)))),
            xa_air_opt_loop_lsr_live_pass(
                al_cdr(Rbids),
                UdM,
                SuccM,
                al_put(Lin, B, In1),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Grew end
            )
    end.

%% Iterates backward CFG liveness to a fixpoint over `rbids` (returns nil if cap `lim` is exceeded).
% local
% -spec xa_air_opt_loop_lsr_live_fix(any(), any(), any(), any(), integer(), integer()) -> any().
xa_air_opt_loop_lsr_live_fix(Rbids, UdM, SuccM, Lin, K, Lim) ->
    R = xa_air_opt_loop_lsr_live_pass(Rbids, UdM, SuccM, Lin, nil),
    case (not al_truthy(al_cdr(R))) of
        true -> al_car(R);
        false -> case (K >= Lim) of
            true -> nil;
            false -> xa_air_opt_loop_lsr_live_fix(Rbids, UdM, SuccM, al_car(R), al_wrap((K + 1)), Lim)
        end
    end.

%% Counts distinct canonicalized non-rematerializable GPR values in `ks` defined outside loop `lp`.
%% Materialized `b1` values occupy `raw-int` GPRs across the loop (only intra-block flag-resident compares stay in
%% RFLAGS, and those are defined inside `lp` rather than crossing from outside `lp` into header `h`).
% local
% -spec xa_air_opt_loop_lsr_count_gp(any(), any(), any(), any()) -> integer().
xa_air_opt_loop_lsr_count_gp(Ks, Lp, Fx, Inv) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_len(Inv);
        false ->
            U = xa_air_opt_loop_lsr_canon_var(al_car(Ks), Fx, 0),
            Vt = al_at(Fx, 2),
            St = case ((not maps:is_key(U, Inv)) andalso
                al_truthy(xa_air_opt_loop_lsr_gp_ty_p(xa_air_opt_licm_type_of(U, Vt)))) of
                true -> xa_air_opt_licm_site(U, Vt, al_at(Fx, 0));
                false -> nil
            end,
            Add = ((is_list(St) andalso St =/= []) andalso
                (not maps:is_key(al_nth(0, St), al_at(Lp, 1))) andalso
                (not al_truthy(xa_air_opt_loop_lsr_remat_p(al_nth(1, St))))),
            xa_air_opt_loop_lsr_count_gp(
                al_cdr(Ks),
                Lp,
                Fx,
                case al_truthy(Add) of
                    true -> al_put(Inv, U, true);
                    false -> Inv
                end
            )
    end.

%% Counts distinct meaningful `'gp` values live-through loop `lp` (live-in at header `h` via CFG liveness).
%% Fails closed to 8 if the reachable CFG exceeds the liveness budget.
% -spec xa_air_opt_loop_lsr_inv_gp(any(), any()) -> integer().
xa_air_opt_loop_lsr_inv_gp(Lp, Fx) ->
    H = al_at(Lp, 0),
    Blocks = al_at(Fx, 0),
    Blkidx = al_at(Fx, 1),
    Rr = xa_air_opt_loop_lsr_reach([H], Blocks, Blkidx, al_put(#{}, H, true), #{}, 512),
    case (Rr =:= nil orelse Rr =:= []) of
        true -> 8;
        false ->
            Rb0 = xa_air_opt_loop_lsr_rev_reach(al_at(Fx, 4), al_car(Rr), nil),
            Rbids = case (xa_list_len(Rb0) =:= al_len(al_car(Rr))) of
                true -> Rb0;
                false -> maps:keys(al_car(Rr))
            end,
            UdM = xa_air_opt_loop_lsr_ud_map(Rbids, Blocks, #{}),
            Lin = xa_air_opt_loop_lsr_live_fix(Rbids, UdM, al_cdr(Rr), #{}, 0, 32),
            case (Lin =:= nil orelse Lin =:= []) of
                true -> 8;
                false ->
                    Lh = maps:get(H, Lin, nil),
                    case (Lh =:= nil orelse Lh =:= []) of
                        true -> 0;
                        false -> xa_air_opt_loop_lsr_count_gp(maps:keys(Lh), Lp, Fx, #{})
                    end
            end
    end.

%% Applies `xa-air-m4b-opt-l-fn-pre` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
% local
xa_air_opt_r4_m4b_pre_loop(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_r4_m4b_pre_loop(al_cdr(Fns), al_cons(xa_air_m4b_opt_l_fn_pre(al_car(Fns)), Acc))
    end.

%% Applies `xa-air-m4b-opt-l-fn-post-ro` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
% local
xa_air_opt_r4_m4b_post_loop(Fns, RoFns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_r4_m4b_post_loop(
                al_cdr(Fns),
                RoFns,
                al_cons(xa_air_m4b_opt_l_fn_post_ro(al_car(Fns), RoFns), Acc)
            )
    end.

%% Debugging entry (`alien-compiler --call xa-air-opt-ptw-order-dump --file-arg f.air`): dumps `(std-pre m4b-pre std-post m4b-post)`
%% printed AIR-L strings to verify shift-factoring pass order and parity across both the standard and M4b pipelines.
xa_air_opt_ptw_order_dump(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> al_cdr(Pr);
        false ->
            M = al_cdr(Pr),
            Nm = xa_air_mod_name(M),
            Md = xa_air_mod_data(M),
            At = xa_air_mod_attrs(M),
            Fns0 = xa_air_opt_kd_mod_pass(xa_air_mod_funcs(M), Md),
            Sp = xa_air_opt_l_fns_pre_loop(Fns0, nil),
            Mp = xa_air_opt_r4_m4b_pre_loop(Fns0, nil),
            So = xa_air_ptw_post_fns_data(xa_air_ptw_mod_pass_safe(Sp, Md), Md),
            M0 = xa_air_ipa_svnm_promote_x64(xa_air_opt_l_inline_ro_loop_fns(xa_air_ipa_len_range_l_mod(xa_air_ptw_mod_pass_safe(Mp, Md), Md))),
            Mo = xa_air_opt_r2_post_mod_data(
                xa_air_opt_l_inline_straight_mod(xa_air_opt_r4_m4b_post_loop(M0, xa_air_pwf_ro_fns(M0, #{}), nil)),
                Md
            ),
            [
                xa_air_print_mod(xa_air_mk_mod(Nm, Md, Sp, At)),
                xa_air_print_mod(xa_air_mk_mod(Nm, Md, Mp, At)),
                xa_air_print_mod(xa_air_mk_mod(Nm, Md, So, At)),
                xa_air_print_mod(xa_air_mk_mod(Nm, Md, Mo, At))
            ]
    end.

%% Collect `sb-m` (`var -> t` for `(l.tc.load (type i64) (sym sandbox))`) and `cmp-m` (`var -> 'f|'t` for `==2` / `!=2`).
% local
% -spec xa_air_nosb2_scan_insts(any(), integer(), integer(), any(), any()) -> any().
xa_air_nosb2_scan_insts(Insts, I, N, SbM, CmpM) ->
    case (I >= N) of
        true -> al_cons(SbM, CmpM);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_truthy(xa_air_opt_licm_sandbox_tc_p(Op, As))) of
                true -> xa_air_nosb2_scan_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    al_put(SbM, xa_air_v_dst_name(al_car(Ds)), true),
                    CmpM
                );
                false -> case ((is_list(Ds) andalso Ds =/= []) andalso
                    al_null(al_cdr(Ds)) andalso
                    ((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                    (is_list(As) andalso As =/= []) andalso
                    al_pairp(al_cdr(As)) andalso
                    al_null(al_cdr(al_cdr(As))) andalso
                    al_truthy(begin
                        A0 = al_nth(0, As),
                        A1 = al_nth(1, As),
                        (((xa_air_v_op_tag(A0) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(A0), SbM) andalso
                                (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(A1) =:= 2)) orelse
                            ((xa_air_v_op_tag(A1) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(A1), SbM) andalso
                                (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(A0) =:= 2)))
                    end)) of
                    true -> xa_air_nosb2_scan_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        SbM,
                        al_put(CmpM, xa_air_v_dst_name(al_car(Ds)), case (Op =:= "l.eq") of
                            true -> f;
                            false -> true
                        end)
                    );
                    false -> xa_air_nosb2_scan_insts(Insts, al_wrap((I + 1)), N, SbM, CmpM)
                end
            end
    end.

%% Scan all blocks of a function for `sandbox == 2` / `sandbox != 2` comparisons (two passes handle reverse block order).
% local
% -spec xa_air_nosb2_scan_blks(any(), integer(), integer(), any(), any()) -> any().
xa_air_nosb2_scan_blks(Blks, B, Nb, SbM, CmpM) ->
    case (B >= Nb) of
        true -> al_cons(SbM, CmpM);
        false ->
            Is = xa_air_blk_insts(al_at(Blks, B)),
            R = xa_air_nosb2_scan_insts(Is, 0, al_len(Is), SbM, CmpM),
            xa_air_nosb2_scan_blks(Blks, al_wrap((B + 1)), Nb, al_car(R), al_cdr(R))
    end.

%% Rewrite `l.eq/l.ne sb 2` instructions to constant comparisons (`0 == 1` / `0 == 0`) for any non-branch uses (e.g. `l.select`).
% local
% -spec xa_air_nosb2_rw_insts(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_nosb2_rw_insts(Insts, I, N, CmpM, Acc, Chg) ->
    case (I >= N) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Chg);
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            K = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> maps:get(xa_air_v_dst_name(al_car(Ds)), CmpM, nil);
                false -> nil
            end,
            case (K =:= nil orelse K =:= []) of
                true -> xa_air_nosb2_rw_insts(Insts, al_wrap((I + 1)), N, CmpM, al_cons(Ins, Acc), Chg);
                false ->
                    Nins = xa_air_mk_inst(
                        Ds,
                        "l.eq",
                        [
                            ['imm-i', 0],
                            [
                                'imm-i',
                                case (K =:= true) of
                                    true -> 0;
                                    false -> 1
                                end
                            ]
                        ],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    xa_air_nosb2_rw_insts(Insts, al_wrap((I + 1)), N, CmpM, al_cons(Nins, Acc), true)
            end
    end.

%% Rewrite `(br c t-tgt f-tgt)` to `(jump f-tgt)` / `(jump t-tgt)` when `c` is in `cmp-m` (strict 3-arg `br` arity check).
% local
xa_air_nosb2_rw_term(Tm, CmpM) ->
    case ((Tm =:= nil orelse Tm =:= []) orelse (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
        true -> [Tm];
        false ->
            As = xa_air_term_args(Tm),
            Ok3 = ((is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                al_pairp(al_cdr(al_cdr(As))) andalso
                al_null(al_cdr(al_cdr(al_cdr(As))))),
            C = case al_truthy(Ok3) of
                true -> al_car(As);
                false -> nil
            end,
            K = case ((not (C =:= nil orelse C =:= [])) andalso (xa_air_v_op_tag(C) =:= var)) of
                true -> maps:get(xa_air_v_op_arg1(C), CmpM, nil);
                false -> nil
            end,
            case (K =:= nil orelse K =:= []) of
                true -> [Tm];
                false ->
                    al_cons(xa_air_mk_term(
    "jump",
    [
        case (K =:= true) of
            true -> al_nth(1, As);
            false -> al_nth(2, As)
        end
    ],
    xa_air_term_src(Tm),
    xa_air_term_attrs(Tm)
), true)
            end
    end.

%% Rewrite all blocks of `fn` using `cmp-m`.
% local
% -spec xa_air_nosb2_rw_blks(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_nosb2_rw_blks(Blks, B, Nb, CmpM, Acc, Chg) ->
    case (B >= Nb) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Chg);
        false ->
            Blk = al_at(Blks, B),
            Is = xa_air_blk_insts(Blk),
            Ri = xa_air_nosb2_rw_insts(Is, 0, al_len(Is), CmpM, nil, nil),
            Rt = xa_air_nosb2_rw_term(xa_air_blk_term(Blk), CmpM),
            C1 = case al_cdr(Ri) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Rt) end,
            Nb1 = case al_truthy(C1) of
                true ->
                    xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_car(Ri),
                        al_car(Rt),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_nosb2_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                CmpM,
                al_cons(Nb1, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> C1 end
            )
    end.

%% Fold `(l.tc.load sandbox) == 2` -> false in one AIR-L function, then clean up CFG & dead code.
xa_air_opt_no_sb2_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    S0 = xa_air_nosb2_scan_blks(Blks, 0, Nb, #{}, #{}),
    S1 = case (al_len(al_car(S0)) =:= 0) of
        true -> S0;
        false -> xa_air_nosb2_scan_blks(Blks, 0, Nb, al_car(S0), al_cdr(S0))
    end,
    CmpM = al_cdr(S1),
    case (al_len(CmpM) =:= 0) of
        true -> Fn;
        false ->
            Rw = xa_air_nosb2_rw_blks(Blks, 0, Nb, CmpM, nil, nil),
            case (not al_truthy(al_cdr(Rw))) of
                true -> Fn;
                false -> xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, al_car(Rw)))
            end
    end.

%% Fold `(l.tc.load sandbox) == 2` -> false across a list of AIR-L functions.
xa_air_opt_no_sb2_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_no_sb2_fns(al_cdr(Fns), al_cons(xa_air_opt_no_sb2_fn(al_car(Fns)), Acc))
    end.

%% Public entry: fold unreachable `sandbox == 2` checks across a non-JIT, non-sandbox AIR-L module.
xa_air_opt_no_sb2_mod(Lmod) ->
    xa_air_mk_mod(
        xa_air_mod_name(Lmod),
        xa_air_mod_data(Lmod),
        xa_air_opt_no_sb2_fns(xa_air_mod_funcs(Lmod), nil),
        xa_air_mod_attrs(Lmod)
    ).

%% O(nb) incoming-edge argument collector (`blk-name -> (arg-list ...)`), replacing O(nb^2) all-block scans in `m8` & `r11ss`.
% local
xa_air_r5_inc_ops(Ops, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> M;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= 'blk-ref') of
                true -> Tnm = al_str(xa_air_v_op_arg1(O)),
                xa_air_r5_inc_ops(al_cdr(Ops), al_put(M, Tnm, al_cons(xa_air_v_op_arg2(O), maps:get(Tnm, M, nil))));
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r5_inc_ops(al_cons(al_nth(2, O), al_cdr(Ops)), M);
                    false -> xa_air_r5_inc_ops(al_cdr(Ops), M)
                end
            end
    end.

% -spec xa_air_r5_collect_inc_args(list(), integer(), integer(), any()) -> any().
xa_air_r5_collect_inc_args(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            xa_air_r5_collect_inc_args(
                Blks,
                al_wrap((B + 1)),
                Nb,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> M;
                    false -> xa_air_r5_inc_ops(xa_air_term_args(Tm), M)
                end
            )
    end.

%% Build `idom[b] -> ascending list of direct dom-tree children` in O(nb) for fast dominated-subtree walks.
% -spec xa_air_r5_dom_children(integer(), any(), any()) -> any().
xa_air_r5_dom_children(B, Idom, M) ->
    case (B =< 0) of
        true -> M;
        false ->
            P = maps:get(B, Idom, nil),
            xa_air_r5_dom_children(
                al_wrap((B - 1)),
                Idom,
                case (P =:= nil orelse P =:= []) of
                    true -> M;
                    false -> al_put(M, P, al_cons(B, maps:get(P, M, nil)))
                end
            )
    end.

%% O(deg_in) check whether any predecessor of `b` in `preds-m` is non-cold (`not cold` and `not pwf-cold`).
% -spec xa_air_r5_has_hot_pred_m(list(), any()) -> boolean().
xa_air_r5_has_hot_pred_m(Blks, Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            At = xa_air_blk_attrs(al_at(Blks, al_car(Ps))),
            case ((not al_truthy(xa_air_v_has_attr_p(At, "cold"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "pwf-cold")))) of
                true -> true;
                false -> xa_air_r5_has_hot_pred_m(Blks, al_cdr(Ps))
            end
    end.

%% O(|m|) unordered `map-fold` collecting already-used `"ll<N>#"` prefixes from `blkidx` or `valtbl`.
xa_air_r5_ll_used_pfx(M, Acc) ->
    al_map_fold(fun(U, K, _V) -> S = case is_list(K) of
        true -> K;
        false -> al_str(K)
    end,
    case ((al_len(S) >= 4) andalso al_truthy(string_eq_at(S, 0, "ll"))) of
        true ->
            P = string_find(S, "#", 2),
            case (P >= 2) of
                true -> al_put(U, al_sub(S, 0, al_wrap((P + 1))), true);
                false -> U
            end;
        false -> U
    end end, Acc, M).

%% O(nb) `jump`/`br`-only incoming edge collector: maps `bname -> 'bad` on self-edge or non-jump/br ref, else list of edge arg-lists.
% local
xa_air_r5_jb_mark_bad(Ops, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> M;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= 'blk-ref') of
                true -> xa_air_r5_jb_mark_bad(al_cdr(Ops), al_put(M, al_str(xa_air_v_op_arg1(O)), bad));
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r5_jb_mark_bad(al_cons(al_nth(2, O), al_cdr(Ops)), M);
                    false -> xa_air_r5_jb_mark_bad(al_cdr(Ops), M)
                end
            end
    end.

% local
% -spec xa_air_r5_jb_add_ref(any(), string(), any()) -> any().
xa_air_r5_jb_add_ref(Ref, Bnm, M) ->
    case (not (xa_air_v_op_tag(Ref) =:= 'blk-ref')) of
        true -> M;
        false ->
            Tnm = al_str(xa_air_v_op_arg1(Ref)),
            case (Tnm =:= Bnm) of
                true -> al_put(M, Tnm, bad);
                false -> case (maps:get(Tnm, M, nil) =:= bad) of
                    true -> M;
                    false -> al_put(M, Tnm, al_cons(xa_air_v_op_arg2(Ref), maps:get(Tnm, M, nil)))
                end
            end
    end.

% -spec xa_air_r5_collect_jb_inc(list(), integer(), integer(), any()) -> any().
xa_air_r5_collect_jb_inc(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_air_r5_collect_jb_inc(Blks, al_wrap((B + 1)), Nb, M);
                false ->
                    Bnm = al_str(xa_air_blk_name(Blk)),
                    Top = al_str(xa_air_term_op(Tm)),
                    Tas = xa_air_term_args(Tm),
                    xa_air_r5_collect_jb_inc(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        case ((Top =:= "jump") andalso (xa_list_len(Tas) =:= 1)) of
                            true -> xa_air_r5_jb_add_ref(al_nth(0, Tas), Bnm, M);
                            false -> case ((Top =:= "br") andalso (xa_list_len(Tas) =:= 3)) of
                                true -> xa_air_r5_jb_add_ref(al_nth(2, Tas), Bnm, xa_air_r5_jb_add_ref(al_nth(1, Tas), Bnm, M));
                                false -> xa_air_r5_jb_mark_bad(Tas, M)
                            end
                        end
                    )
            end
    end.

%% True when any block in `blks[b..nb)` carries the `"loop-header"` attribute (shared R3/R5 fast guard).
% -spec xa_air_r5_has_lh_p(list(), integer(), integer()) -> boolean().
xa_air_r5_has_lh_p(Blks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blks, B)), "loop-header")) of
            true -> true;
            false -> xa_air_r5_has_lh_p(Blks, al_wrap((B + 1)), Nb)
        end
    end.

%% Allocation-free tail-recursive check whether operand list `ops` references SSA variable `pnm`.
% -spec xa_air_r5ub_ops_has_var(any(), any()) -> boolean().
xa_air_r5ub_ops_has_var(Ops, Pnm) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= var) andalso (xa_air_v_op_arg1(A) =:= Pnm)) of
                true -> true;
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r5ub_ops_has_var(xa_append_fast(xa_air_v_op_arg2(A), al_cdr(Ops)), Pnm);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r5ub_ops_has_var(al_cons(al_nth(2, A), al_cdr(Ops)), Pnm);
                        false -> xa_air_r5ub_ops_has_var(al_cdr(Ops), Pnm)
                    end
                end
            end
    end.

%% True when `iv[i..n)` contains an `(l.load (type i64) _ (i 3))` vector-length load.
% local
% -spec xa_air_r5_iv_has_lenload_p(list(), integer(), integer()) -> boolean().
xa_air_r5_iv_has_lenload_p(Iv, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            As = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.load") andalso
                (xa_list_len(As) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, As)) =:= 3)) of
                true -> true;
                false -> xa_air_r5_iv_has_lenload_p(Iv, al_wrap((I + 1)), N)
            end
    end.

%% True when any block in `blks[b..nb)` contains an `(l.load (type i64) _ (i 3))` vector-length load.
% -spec xa_air_r5_has_lenload_p(list(), integer(), integer()) -> boolean().
xa_air_r5_has_lenload_p(Blks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            case al_truthy(xa_air_r5_iv_has_lenload_p(Iv, 0, al_len(Iv))) of
                true -> true;
                false -> xa_air_r5_has_lenload_p(Blks, al_wrap((B + 1)), Nb)
            end
    end.

%% Single-pass opcode bitmask scan for `xa-air-opt-r5-post-fn` fast-path guards (zero map allocations).
%% Bits: 1=loop-header, 2=l.load i64 3, 4=l.sar, 8=l.shl, 16=l.ult, 32=l.ge -2^31, 64=trunc/sext/loadx/storex, 128=cold.
% local
% -spec xa_air_r5_scan_iv(list(), integer(), integer(), integer()) -> integer().
xa_air_r5_scan_iv(Iv, I, N, Fl) ->
    case ((I >= N) orelse ((Fl band 126) =:= 126)) of
        true -> Fl;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            F1 = case (Op =:= "l.sar") of
                true -> (Fl bor 4);
                false -> case (Op =:= "l.shl") of
                    true -> (Fl bor 8);
                    false -> case (Op =:= "l.ult") of
                        true -> (Fl bor 16);
                        false -> case ((Op =:= "l.trunc") orelse
                            (Op =:= "l.sext") orelse
                            (Op =:= "l.loadx") orelse
                            (Op =:= "l.storex")) of
                            true -> (Fl bor 64);
                            false -> case ((Op =:= "l.load") andalso
                                (xa_list_len(As) =:= 3) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(2, As)) =:= 3)) of
                                true -> (Fl bor 2);
                                false -> case ((Op =:= "l.ge") andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) =:= -2147483648)) of
                                    true -> (Fl bor 32);
                                    false -> Fl
                                end
                            end
                        end
                    end
                end
            end,
            xa_air_r5_scan_iv(Iv, al_wrap((I + 1)), N, F1)
    end.

%% Accumulate `xa-air-r5-scan-iv` bits plus `"loop-header"` (1) and `"cold"` (128) across `blks[b..nb)`.
% -spec xa_air_r5_scan_flags(list(), integer(), integer(), integer()) -> integer().
xa_air_r5_scan_flags(Blks, B, Nb, Fl) ->
    case ((B >= Nb) orelse (Fl =:= 255)) of
        true -> Fl;
        false ->
            Blk = al_at(Blks, B),
            At = xa_air_blk_attrs(Blk),
            Iv = xa_air_blk_insts(Blk),
            F1 = case al_truthy(xa_air_v_has_attr_p(At, "loop-header")) of
                true -> (Fl bor 1);
                false -> Fl
            end,
            F2 = case al_truthy(xa_air_v_has_attr_p(At, "cold")) of
                true -> (F1 bor 128);
                false -> F1
            end,
            xa_air_r5_scan_flags(Blks, al_wrap((B + 1)), Nb, xa_air_r5_scan_iv(Iv, 0, al_len(Iv), F2))
    end.

%% Checks `iv[i..n)` for redundant-BCE collapse: `'slow` requires read-only pure non-trapping non-`l.ult` non-SIMD ops; `'fast` forbids `v.*` ops.
% local
% -spec xa_air_r3db_iv_ok_p(list(), integer(), integer(), any()) -> boolean().
xa_air_r3db_iv_ok_p(Iv, I, N, Mode) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            case ((al_len(Op) >= 2) andalso (al_sub(Op, 0, 2) =:= "v.")) of
                true -> nil;
                false -> case (Mode =:= fast) of
                    true -> xa_air_r3db_iv_ok_p(Iv, al_wrap((I + 1)), N, Mode);
                    false -> Info = xa_air_op_info(Op),
                    case ((Info =:= nil orelse Info =:= []) orelse
                        al_truthy(xa_air_v_any_call_op_p(Op)) orelse
                        (Op =:= "l.ult") orelse
                        (not ((al_nth(4, Info) band 510) =:= 0)) orelse
                        (not ((al_nth(5, Info) band 2031) =:= 0))) of
                        true -> nil;
                        false -> xa_air_r3db_iv_ok_p(Iv, al_wrap((I + 1)), N, Mode)
                    end
                end
            end
    end.

%% Pushes target block indices from terminator operand list `as` onto `wl`.
% local
xa_air_r3db_targs(As, Bi, Wl) ->
    case (As =:= nil orelse As =:= []) of
        true -> Wl;
        false -> case (al_pairp(al_car(As)) andalso (al_car(al_car(As)) =:= 'blk-ref')) of
            true -> Ti = maps:get(al_nth(1, al_car(As)), Bi, nil),
            xa_air_r3db_targs(
                al_cdr(As),
                Bi,
                case (Ti =:= nil orelse Ti =:= []) of
                    true -> Wl;
                    false -> al_cons(Ti, Wl)
                end
            );
            false -> case (al_pairp(al_car(As)) andalso (al_car(al_car(As)) =:= 'sw-arm')) of
                true -> xa_air_r3db_targs(al_cons(al_nth(2, al_car(As)), al_cdr(As)), Bi, Wl);
                false -> xa_air_r3db_targs(al_cdr(As), Bi, Wl)
            end
        end
    end.

%% Verifies every block reachable from `wl` satisfies `mode` (`'slow` forbids traps/calls/side-effects/`l.ult`/SIMD; `'fast` forbids SIMD).
% local
% -spec xa_air_r3db_reach_ok_p(any(), any(), list(), any(), any()) -> boolean().
xa_air_r3db_reach_ok_p(Wl, Seen, Blocks, Bi, Mode) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Wl), Seen) of
            true -> xa_air_r3db_reach_ok_p(al_cdr(Wl), Seen, Blocks, Bi, Mode);
            false -> B = al_car(Wl),
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            case (not al_truthy(xa_air_r3db_iv_ok_p(Iv, 0, al_len(Iv), Mode))) of
                true -> nil;
                false -> case ((Top =:= "jump") orelse (Top =:= "br") orelse (Top =:= "switch")) of
                    true -> xa_air_r3db_reach_ok_p(
                        xa_air_r3db_targs(xa_air_term_args(Tm), Bi, al_cdr(Wl)),
                        al_put(Seen, B, true),
                        Blocks,
                        Bi,
                        Mode
                    );
                    false -> case ((Top =:= "ret") orelse
                        (Top =:= "tailcall") orelse
                        (Top =:= "tailcall.u") orelse
                        ((Mode =:= fast) andalso ((Top =:= "trap") orelse (Top =:= "unreachable")))) of
                        true -> xa_air_r3db_reach_ok_p(al_cdr(Wl), al_put(Seen, B, true), Blocks, Bi, Mode);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Collapses redundant BCE-versioning dispatches whose slow fallback loop is already trap-free and `l.ult`-free.
% local
% -spec xa_air_r3db_scan(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r3db_scan(Blocks, D, Nb, Bi, Acc, Chg) ->
    case (D >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blocks
end, Chg);
        false ->
            Blk = al_at(Blocks, D),
            Tm = xa_air_blk_term(Blk),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            R1 = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "br") andalso
                (xa_list_len(Tas) =:= 3) andalso
                al_null(xa_air_term_attrs(Tm))) of
                true -> al_nth(1, Tas);
                false -> nil
            end,
            R2 = case (R1 =:= nil orelse R1 =:= []) of
                true -> nil;
                false -> al_nth(2, Tas)
            end,
            Si = case ((is_list(R1) andalso R1 =/= []) andalso (al_car(R1) =:= 'blk-ref')) of
                true -> maps:get(al_nth(1, R1), Bi, nil);
                false -> nil
            end,
            Ti = case ((is_list(R2) andalso R2 =/= []) andalso
                (al_car(R2) =:= 'blk-ref') andalso
                al_null(al_nth(2, R2))) of
                true -> maps:get(al_nth(1, R2), Bi, nil);
                false -> nil
            end,
            Tb = case ((not (Si =:= nil orelse Si =:= [])) andalso
                (not (Ti =:= nil orelse Ti =:= [])) andalso
                (not (Ti =:= D)) andalso
                (not (Si =:= D)) andalso
                (not (Ti =:= Si))) of
                true -> al_at(Blocks, Ti);
                false -> nil
            end,
            Ttm = case ((not (Tb =:= nil orelse Tb =:= [])) andalso
                al_null(xa_air_blk_params(Tb)) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Tb), "lv-wdisp"))) andalso
                al_truthy(xa_air_r3db_iv_ok_p(xa_air_blk_insts(Tb), 0, al_len(xa_air_blk_insts(Tb)), slow))) of
                true -> xa_air_blk_term(Tb);
                false -> nil
            end,
            Ttas = case ((not (Ttm =:= nil orelse Ttm =:= [])) andalso
                (al_str(xa_air_term_op(Ttm)) =:= "br") andalso
                (xa_list_len(xa_air_term_args(Ttm)) =:= 3) andalso
                al_null(xa_air_term_attrs(Ttm))) of
                true -> xa_air_term_args(Ttm);
                false -> nil
            end,
            Fr = case (Ttas =:= nil orelse Ttas =:= []) of
                true -> nil;
                false -> al_nth(1, Ttas)
            end,
            Sr2 = case (Ttas =:= nil orelse Ttas =:= []) of
                true -> nil;
                false -> al_nth(2, Ttas)
            end,
            Fi = case ((is_list(Fr) andalso Fr =/= []) andalso
                (al_car(Fr) =:= 'blk-ref') andalso
                (is_list(Sr2) andalso Sr2 =/= []) andalso
                (al_car(Sr2) =:= 'blk-ref') andalso
                (al_nth(1, Sr2) =:= al_nth(1, R1)) andalso
                (al_nth(2, Sr2) =:= al_nth(2, R1)) andalso
                (al_nth(2, Fr) =:= al_nth(2, R1))) of
                true -> maps:get(al_nth(1, Fr), Bi, nil);
                false -> nil
            end,
            Fb = case ((not (Fi =:= nil orelse Fi =:= [])) andalso
                (not (Fi =:= Si)) andalso
                (not (Fi =:= Ti)) andalso
                (not (Fi =:= D))) of
                true -> al_at(Blocks, Fi);
                false -> nil
            end,
            Hit = case (not (Fb =:= nil orelse Fb =:= [])) of
                true ->
                    case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Fb), "lv-bce-fh")) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Fb), "lv-wfh"))) of
                                true ->
                                    case al_truthy(xa_air_r3db_reach_ok_p([Si], #{}, Blocks, Bi, slow)) of
                                        true ->
                                            xa_air_r3db_reach_ok_p([Fi], #{}, Blocks, Bi, fast);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Nbk = case al_truthy(Hit) of
                true ->
                    xa_air_mk_blk(
                        D,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_blk_insts(Blk),
                        xa_air_mk_term("jump", [R1], xa_air_term_src(Tm), nil),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_r3db_scan(
                Blocks,
                al_wrap((D + 1)),
                Nb,
                Bi,
                al_cons(Nbk, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Hit end
            )
    end.

%% Propagate `nn-m` exclusive upper bounds `0 <= v < C` into non-entry, non-handler, non-inst-target `i64` block
%% parameters `p` when EVERY incoming edge `pred -> b` passes either `p` itself (inductive self-copy), an immediate
%% in `[0, 67108863]`, or a var `v` proven `< C_e` on `pred -> b` (via `xa-air-r17sf-edge-ult-lim`), with >= 1 non-self edge.
%% Return `-1` on unproven or unrecognized edge, `-2` if all refs to `tbnm` in `ops` were self-copies, or `hi > 0`.
%% Starts with `best = -3` ("not yet seen") so any listed predecessor with no recognized ref to `tbnm` fails closed (`-1`).
% local
% -spec xa_air_r19nn_edge_lim(integer(), integer(), string(), integer(), string(), list(), any(), any(), any(), any(), integer()) -> integer().
xa_air_r19nn_edge_lim(P, Tb, Tbnm, J, Pnm, Blks, Bi, DefM, M, Idom, Nb) ->
    Tm = xa_air_blk_term(al_at(Blks, P)),
    Tas = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    xa_air_r19nn_ops_lim(Tas, P, Tb, Tbnm, J, Pnm, Blks, Bi, DefM, M, Idom, Nb, -3).

% local
% -spec xa_air_r19nn_ops_lim(any(), integer(), integer(), string(), integer(), string(), list(), any(), any(), any(), any(), integer(), integer()) -> integer().
xa_air_r19nn_ops_lim(Ops, P, Tb, Tbnm, J, Pnm, Blks, Bi, DefM, M, Idom, Nb, Best) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true ->
            case (Best =:= -3) of
                true -> -1;
                false -> Best
            end;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Tbnm)) of
                true -> As = xa_air_v_op_arg2(A),
                case (not (J < xa_list_len(As))) of
                    true -> -1;
                    false ->
                        Op = al_nth(J, As),
                        Ot = xa_air_v_op_tag(Op),
                        El = case ((Ot =:= var) andalso (xa_air_v_op_arg1(Op) =:= Pnm)) of
                            true -> -2;
                            false -> case ((Ot =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Op))) andalso
                                (xa_air_v_op_arg1(Op) >= 0) andalso
                                (xa_air_v_op_arg1(Op) < 67108864)) of
                                true -> al_wrap((xa_air_v_op_arg1(Op) + 1));
                                false -> case (Ot =:= var) of
                                    true -> xa_air_r17sf_edge_ult_lim(P, Tb, xa_air_v_op_arg1(Op), Blks, Bi, DefM, M, Idom, Nb);
                                    false -> -1
                                end
                            end
                        end,
                        case (El =:= -1) of
                            true -> -1;
                            false -> case (El =:= -2) of
                                true -> xa_air_r19nn_ops_lim(
                                    al_cdr(Ops),
                                    P,
                                    Tb,
                                    Tbnm,
                                    J,
                                    Pnm,
                                    Blks,
                                    Bi,
                                    DefM,
                                    M,
                                    Idom,
                                    Nb,
                                    case (Best =:= -3) of
                                        true -> -2;
                                        false -> Best
                                    end
                                );
                                false -> xa_air_r19nn_ops_lim(
                                    al_cdr(Ops),
                                    P,
                                    Tb,
                                    Tbnm,
                                    J,
                                    Pnm,
                                    Blks,
                                    Bi,
                                    DefM,
                                    M,
                                    Idom,
                                    Nb,
                                    case (El > Best) of
                                        true -> El;
                                        false -> Best
                                    end
                                )
                            end
                        end
                end;
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_r19nn_ops_lim(
                        al_cons(al_nth(2, A), al_cdr(Ops)),
                        P,
                        Tb,
                        Tbnm,
                        J,
                        Pnm,
                        Blks,
                        Bi,
                        DefM,
                        M,
                        Idom,
                        Nb,
                        Best
                    );
                    false -> xa_air_r19nn_ops_lim(al_cdr(Ops), P, Tb, Tbnm, J, Pnm, Blks, Bi, DefM, M, Idom, Nb, Best)
                end
            end
    end.

% local
% -spec xa_air_r19nn_preds_lim(any(), integer(), string(), integer(), string(), list(), any(), any(), any(), any(), integer(), integer()) -> integer().
xa_air_r19nn_preds_lim(Ps, Tb, Tbnm, J, Pnm, Blks, Bi, DefM, M, Idom, Nb, Hi) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Hi;
        false ->
            El = xa_air_r19nn_edge_lim(al_car(Ps), Tb, Tbnm, J, Pnm, Blks, Bi, DefM, M, Idom, Nb),
            case (El =:= -1) of
                true -> -1;
                false -> case (El =:= -2) of
                    true -> xa_air_r19nn_preds_lim(al_cdr(Ps), Tb, Tbnm, J, Pnm, Blks, Bi, DefM, M, Idom, Nb, Hi);
                    false -> xa_air_r19nn_preds_lim(
                        al_cdr(Ps),
                        Tb,
                        Tbnm,
                        J,
                        Pnm,
                        Blks,
                        Bi,
                        DefM,
                        M,
                        Idom,
                        Nb,
                        case (El > Hi) of
                            true -> El;
                            false -> Hi
                        end
                    )
                end
            end
    end.

% local
% -spec xa_air_r19nn_ps(any(), integer(), integer(), string(), any(), list(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_r19nn_ps(Ps, J, B, Bnm, Preds, Blks, Bi, DefM, Idom, Nb, M, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(M, Chg);
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            Pty = al_str(xa_air_v_param_type(P)),
            case ((not (Pty =:= "i64")) orelse maps:is_key(Pnm, M)) of
                true -> xa_air_r19nn_ps(al_cdr(Ps), al_wrap((J + 1)), B, Bnm, Preds, Blks, Bi, DefM, Idom, Nb, M, Chg);
                false ->
                    Hl = xa_air_r19nn_preds_lim(Preds, B, Bnm, J, Pnm, Blks, Bi, DefM, M, Idom, Nb, -2),
                    case (Hl > 0) of
                        true ->
                            xa_air_r19nn_ps(
                                al_cdr(Ps),
                                al_wrap((J + 1)),
                                B,
                                Bnm,
                                Preds,
                                Blks,
                                Bi,
                                DefM,
                                Idom,
                                Nb,
                                al_put(M, Pnm, al_cons(al_cons(B, Hl), maps:get(Pnm, M, nil))),
                                true
                            );
                        false -> xa_air_r19nn_ps(al_cdr(Ps), al_wrap((J + 1)), B, Bnm, Preds, Blks, Bi, DefM, Idom, Nb, M, Chg)
                    end
            end
    end.

% local
% -spec xa_air_r19nn_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r19nn_blks(Blks, B, Nb, Bi, PredsM, DefM, Idom, It, M, Chg) ->
    case (B >= Nb) of
        true -> al_cons(M, Chg);
        false ->
            Blk = al_at(Blks, B),
            Bnm = al_str(xa_air_blk_name(Blk)),
            Ps = xa_air_blk_params(Blk),
            Pr = maps:get(B, PredsM, nil),
            case ((B =:= 0) orelse
                (Ps =:= nil orelse Ps =:= []) orelse
                (Pr =:= nil orelse Pr =:= []) orelse
                maps:is_key(Bnm, It) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) of
                true -> xa_air_r19nn_blks(Blks, al_wrap((B + 1)), Nb, Bi, PredsM, DefM, Idom, It, M, Chg);
                false ->
                    R = xa_air_r19nn_ps(Ps, 0, B, Bnm, Pr, Blks, Bi, DefM, Idom, Nb, M, Chg),
                    xa_air_r19nn_blks(Blks, al_wrap((B + 1)), Nb, Bi, PredsM, DefM, Idom, It, al_car(R), al_cdr(R))
            end
    end.

% -spec xa_air_r19_nn_bparams(list(), integer(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r19_nn_bparams(Blks, Nb, Bi, PredsM, DefM, Idom, M, Rem) ->
    case (Rem =< 0) of
        true -> M;
        false ->
            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
            R = xa_air_r19nn_blks(Blks, 1, Nb, Bi, PredsM, DefM, Idom, It, M, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_r19_nn_bparams(Blks, Nb, Bi, PredsM, DefM, Idom, al_car(R), al_wrap((Rem - 1)));
                false -> al_car(R)
            end
    end.

%% Public entry: drop duplicate BCE-free loop clones left behind when post-IPA dominator propagation clears the fallback loop.
xa_air_opt_r3_drop_dup_bce_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (Nb < 4) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            R = xa_air_r3db_scan(Blocks, 0, Nb, xa_air_fn_blkidx(Fn), nil, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> Fn;
                false ->
                    Out = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, al_car(R))),
                    case al_truthy(xa_air_opt_loop_fn_ok_p(Out)) of
                        true -> Out;
                        false -> Fn
                    end
            end
    end.

% local
% -spec xa_air_r19sb_u64_ge_p(integer(), integer()) -> boolean().
xa_air_r19sb_u64_ge_p(S, N) ->
    ((N > 0) andalso ((S < 0) orelse (S >= N))).

%% Match `(l.eq v (i S))` or `(l.ne v (i S))` (either arg order) -> `(is-ne v-nm S)` or nil.
% local
xa_air_r19sb_match_cmp(Ins) ->
    case ((Ins =:= nil orelse Ins =:= []) orelse (not al_null(xa_air_inst_facts(Ins)))) of
        true -> nil;
        false ->
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso (xa_list_len(As) =:= 2)) of
                true ->
                    A0 = al_nth(0, As),
                    A1 = al_nth(1, As),
                    Ne = (Op =:= "l.ne"),
                    case ((xa_air_v_op_tag(A0) =:= var) andalso
                        (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1)))) of
                        true -> [Ne, xa_air_v_op_arg1(A0), xa_air_v_op_arg1(A1)];
                        false -> case ((xa_air_v_op_tag(A1) =:= var) andalso
                            (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0)))) of
                            true -> [Ne, xa_air_v_op_arg1(A1), xa_air_v_op_arg1(A0)];
                            false -> nil
                        end
                    end;
                false -> nil
            end
    end.

%% Check whether all var args in `ops` are strictly defined in blocks dominating `hbid` (`db != hbid`).
% local
% -spec xa_air_r19sb_ops_sdom_p(any(), integer(), any(), any(), integer()) -> boolean().
xa_air_r19sb_ops_sdom_p(Ops, Hbid, Vt, Idom, Nb) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case (not (Tg =:= var)) of
                true -> xa_air_r19sb_ops_sdom_p(al_cdr(Ops), Hbid, Vt, Idom, Nb);
                false -> Ve = maps:get(xa_air_v_op_arg1(Op), Vt, nil),
                Db = case (Ve =:= nil orelse Ve =:= []) of
                    true -> -1;
                    false -> al_nth(3, Ve)
                end,
                case (is_number(Db) andalso
                    (Db >= 0) andalso
                    (not (Db =:= Hbid)) andalso
                    al_truthy(xa_air_r1_dom_p(Db, Hbid, Idom, Nb))) of
                    true -> xa_air_r19sb_ops_sdom_p(al_cdr(Ops), Hbid, Vt, Idom, Nb);
                    false -> nil
                end
            end
    end.

%% Find param index of `xnm` in `ps` (directly if `i64`, or via `l.val.bits p` if `val`!) -> `(pidx . is-val)` or nil.
% local
% -spec xa_air_r19sb_find_xp(any(), string(), any(), integer()) -> any().
xa_air_r19sb_find_xp(Ps, Xnm, DefM, J) ->
    Ins = maps:get(Xnm, DefM, nil),
    VbP = ((not (Ins =:= nil orelse Ins =:= [])) andalso
        (al_str(xa_air_inst_op(Ins)) =:= "l.val.bits") andalso
        al_pairp(xa_air_inst_args(Ins)) andalso
        (xa_air_v_op_tag(al_car(xa_air_inst_args(Ins))) =:= var)),
    Tgt = case al_truthy(VbP) of
        true -> xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins)));
        false -> Xnm
    end,
    xa_air_r19sb_pidx_l(Ps, Tgt, VbP, J).

% local
% -spec xa_air_r19sb_pidx_l(any(), string(), any(), integer()) -> any().
xa_air_r19sb_pidx_l(Ps, Tgt, VbP, J) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            P = al_car(Ps),
            case ((xa_air_v_param_name(P) =:= Tgt) andalso
                (al_str(xa_air_v_param_type(P)) =:= case al_truthy(VbP) of
                    true -> "val";
                    false -> "i64"
                end)) of
                true -> al_cons(J, VbP);
                false -> xa_air_r19sb_pidx_l(al_cdr(Ps), Tgt, VbP, al_wrap((J + 1)))
            end
    end.

%% Extract `i64` var compared against `S` corresponding to edge argument `a-op` (either `a-op` itself if `i64`,
%% or `w` if `a-op = (l.fix.word w)` with explicit `(attr tag0 t)` when `vb-p`!).
% local
xa_air_r19sb_edge_vnm(AOp, VbP, DefM) ->
    case (not (xa_air_v_op_tag(AOp) =:= var)) of
        true -> nil;
        false ->
            Vn = xa_air_v_op_arg1(AOp),
            case (not al_truthy(VbP)) of
                true -> Vn;
                false ->
                    Ins = maps:get(Vn, DefM, nil),
                    case ((not (Ins =:= nil orelse Ins =:= [])) andalso
                        al_truthy(xa_air_opt_r16_fixword_tag0_p(Ins)) andalso
                        al_pairp(xa_air_inst_args(Ins)) andalso
                        (xa_air_v_op_tag(al_car(xa_air_inst_args(Ins))) =:= var)) of
                        true -> xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins)));
                        false -> nil
                    end
            end
    end.

%% Inspect predecessor `pb` of `hnm` (multi-param header, checked arg at `pidx`):
%% return `('guard pb s e-ref h-ref)` or `('maybe pb a-op vnm)` or nil.
% local
% -spec xa_air_r19sb_chk_pred(integer(), list(), string(), integer(), any(), integer(), any()) -> any().
xa_air_r19sb_chk_pred(Pb, Blks, Hnm, Pidx, VbP, N, DefM) ->
    Blk = al_at(Blks, Pb),
    Tm = xa_air_blk_term(Blk),
    Top = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    Tas = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case ((Top =:= "br") andalso
        (xa_list_len(Tas) =:= 3) andalso
        al_null(xa_air_term_attrs(Tm)) andalso
        (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) of
        true -> R1 = al_nth(1, Tas),
        R2 = al_nth(2, Tas),
        T1 = case (xa_air_v_op_tag(R1) =:= 'blk-ref') of
            true -> al_str(xa_air_v_op_arg1(R1));
            false -> ""
        end,
        T2 = case (xa_air_v_op_tag(R2) =:= 'blk-ref') of
            true -> al_str(xa_air_v_op_arg1(R2));
            false -> ""
        end,
        In1 = (T1 =:= Hnm),
        In2 = (T2 =:= Hnm),
        case ((al_truthy(In1) andalso al_truthy(In2)) orelse
            ((not al_truthy(In1)) andalso (not al_truthy(In2)))) of
            true -> nil;
            false ->
                Href = case al_truthy(In1) of
                    true -> R1;
                    false -> R2
                end,
                Eref = case al_truthy(In1) of
                    true -> R2;
                    false -> R1
                end,
                Has = xa_air_v_op_arg2(Href),
                A0 = case (Pidx < xa_list_len(Has)) of
                    true -> al_nth(Pidx, Has);
                    false -> nil
                end,
                Vnm = case (A0 =:= nil orelse A0 =:= []) of
                    true -> nil;
                    false -> xa_air_r19sb_edge_vnm(A0, VbP, DefM)
                end,
                Cm = xa_air_r19sb_match_cmp(maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil)),
                case ((not (Vnm =:= nil orelse Vnm =:= [])) andalso
                    (not (Cm =:= nil orelse Cm =:= [])) andalso
                    (al_nth(1, Cm) =:= Vnm) andalso
                    (al_nth(0, Cm) =:= In1) andalso
                    al_truthy(xa_air_r19sb_u64_ge_p(al_nth(2, Cm), N))) of
                    true -> [guard, Pb, al_nth(2, Cm), Eref, Href];
                    false ->
                        case (not (A0 =:= nil orelse A0 =:= [])) of
                            true -> ['maybe', Pb, A0, Vnm];
                            false -> nil
                        end
                end
        end;
        false -> case ((Top =:= "jump") andalso
            (xa_list_len(Tas) =:= 1) andalso
            al_null(xa_air_term_attrs(Tm)) andalso
            (xa_air_v_op_tag(al_car(Tas)) =:= 'blk-ref') andalso
            (al_str(xa_air_v_op_arg1(al_car(Tas))) =:= Hnm)) of
            true -> Has_1 = xa_air_v_op_arg2(al_car(Tas)),
            case (Pidx < xa_list_len(Has_1)) of
                true ->
                    A0_1 = al_nth(Pidx, Has_1),
                    ['maybe', Pb, A0_1, xa_air_r19sb_edge_vnm(A0_1, VbP, DefM)];
                false -> nil
            end;
            false -> nil
        end
    end.

% local
% -spec xa_air_r19sb_all_preds(any(), list(), string(), integer(), any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r19sb_all_preds(Ps, Blks, Hnm, Pidx, VbP, N, DefM, SCur, ECur, Gs, Ms) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            case ((Gs =:= nil orelse Gs =:= []) orelse (ECur =:= nil orelse ECur =:= [])) of
                true -> nil;
                false -> [SCur, ECur, Gs, Ms]
            end;
        false ->
            R = xa_air_r19sb_chk_pred(al_car(Ps), Blks, Hnm, Pidx, VbP, N, DefM),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> case (al_car(R) =:= guard) of
                    true -> Sv = al_nth(2, R),
                    Er = al_nth(3, R),
                    case ((ECur =:= nil orelse ECur =:= []) orelse ((Sv =:= SCur) andalso (Er =:= ECur))) of
                        true -> xa_air_r19sb_all_preds(al_cdr(Ps), Blks, Hnm, Pidx, VbP, N, DefM, Sv, Er, al_cons(R, Gs), Ms);
                        false -> nil
                    end;
                    false -> xa_air_r19sb_all_preds(al_cdr(Ps), Blks, Hnm, Pidx, VbP, N, DefM, SCur, ECur, Gs, al_cons(R, Ms))
                end
            end
    end.

%% Verify every non-sentinel-guarded predecessor's argument `a0` / `vnm` provably satisfies `!= s`.
% local
% -spec xa_air_r19sb_maybes_ok_p(any(), integer(), any(), any(), integer()) -> boolean().
xa_air_r19sb_maybes_ok_p(Ms, S, NnM, Idom, Nb) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false ->
            M = al_car(Ms),
            Pb = al_nth(1, M),
            A0 = al_nth(2, M),
            Vnm = al_nth(3, M),
            Tg = xa_air_v_op_tag(A0),
            case ((Tg =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0))) andalso
                (not (xa_air_v_op_arg1(A0) =:= S))) of
                true -> xa_air_r19sb_maybes_ok_p(al_cdr(Ms), S, NnM, Idom, Nb);
                false -> case (not (Vnm =:= nil orelse Vnm =:= [])) of
                    true -> Du = xa_air_r17sf_dom_ub(maps:get(Vnm, NnM, nil), Pb, Idom, Nb, -1),
                    case ((Du >= 0) andalso ((S < 0) orelse (S > Du))) of
                        true -> xa_air_r19sb_maybes_ok_p(al_cdr(Ms), S, NnM, Idom, Nb);
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

% local
% -spec xa_air_r19sb_apply_guards(any(), list(), any()) -> any().
xa_air_r19sb_apply_guards(Gs, Blks, Edits) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> Edits;
        false ->
            G = al_car(Gs),
            Pb = al_nth(1, G),
            Href = al_nth(4, G),
            Blk = al_at(Blks, Pb),
            Tm = xa_air_blk_term(Blk),
            xa_air_r19sb_apply_guards(
                al_cdr(Gs),
                Blks,
                al_put(Edits, Pb, xa_air_mk_blk(
                    Pb,
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_air_blk_insts(Blk),
                    xa_air_mk_term("jump", [Href], xa_air_term_src(Tm), nil),
                    xa_air_blk_attrs(Blk)
                ))
            )
    end.

%% True when NO sentinel-guarded predecessor `pb` in `gs` loses dominance over exit block `ebid` when edges
%% move to `b -> CheckSent -> ebid` (if `pb` already dominates `b`, it still dominates `ebid` through `b`!).
% local
% -spec xa_air_r19sb_no_gdom_p(any(), integer(), integer(), any(), integer()) -> boolean().
xa_air_r19sb_no_gdom_p(Gs, B, Ebid, Idom, Nb) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> true;
        false ->
            Pb = al_nth(1, al_car(Gs)),
            case (al_truthy(xa_air_r1_dom_p(Pb, Ebid, Idom, Nb)) andalso
                (not al_truthy(xa_air_r1_dom_p(Pb, B, Idom, Nb)))) of
                true -> nil;
                false -> xa_air_r19sb_no_gdom_p(al_cdr(Gs), B, Ebid, Idom, Nb)
            end
    end.

%% True when `H`'s parameter facts remain sound once sentinel `v == S` enters `H` (forbids facts on `ps[pidx]`
%% other than `fix` for `vb-p`, and forbids `(range ...)` facts on any other parameter of `H`).
% local
% -spec xa_air_r19sb_ps_safe_p(any(), integer(), integer(), any()) -> boolean().
xa_air_r19sb_ps_safe_p(Ps, J, Pidx, VbP) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            Fs = xa_air_v_param_facts(al_car(Ps)),
            case al_truthy(case (J =:= Pidx) of
                true ->
                    case (Fs =:= nil orelse Fs =:= []) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(VbP) of
                                true ->
                                    (al_null(al_cdr(Fs)) andalso (al_str(al_car(Fs)) =:= "fix"));
                                false -> nil
                            end
                    end;
                false -> (not al_truthy(xa_air_v_has_fact_p(Fs, "range")))
            end) of
                true -> xa_air_r19sb_ps_safe_p(al_cdr(Ps), al_wrap((J + 1)), Pidx, VbP);
                false -> nil
            end
    end.

%% Try sentinel-fused BCE on non-entry multi-pred block `b > 0` (`block 0` receives external caller args!).
% local
% -spec xa_air_r19sb_try_hdr(integer(), list(), integer(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r19sb_try_hdr(B, Blks, Nb, PredsM, Vt, Bi, DefM, NnM, Idom, It, Seq) ->
    Blk = al_at(Blks, B),
    At = xa_air_blk_attrs(Blk),
    Ps = xa_air_blk_params(Blk),
    Iv = xa_air_blk_insts(Blk),
    K = al_len(Iv),
    Tm = xa_air_blk_term(Blk),
    Hnm = al_str(xa_air_blk_name(Blk)),
    Pr = maps:get(B, PredsM, nil),
    case (not ((B > 0) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) andalso
        (not maps:is_key(Hnm, It)) andalso
        (is_list(Ps) andalso Ps =/= []) andalso
        (is_list(Pr) andalso Pr =/= []) andalso
        al_pairp(al_cdr(Pr)) andalso
        (K >= 1) andalso
        (K =< 8) andalso
        al_truthy(xa_air_r19sb_pure_pre_p(Iv, 0, al_wrap((K - 1)))) andalso
        (not (Tm =:= nil orelse Tm =:= [])) andalso
        (al_str(xa_air_term_op(Tm)) =:= "br") andalso
        al_null(xa_air_term_attrs(Tm)) andalso
        (xa_list_len(xa_air_term_args(Tm)) =:= 3))) of
        true -> nil;
        false ->
            Ins = al_at(Iv, al_wrap((K - 1))),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Tas = xa_air_term_args(Tm),
            COp = al_nth(0, Tas),
            TRef = al_nth(1, Tas),
            FRef = al_nth(2, Tas),
            case (not ((Op =:= "l.ult") andalso
                (xa_list_len(As) =:= 2) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) > 0) andalso
                (xa_air_v_op_tag(COp) =:= var) andalso
                (xa_air_v_op_arg1(COp) =:= xa_air_v_dst_name(al_car(Ds))) andalso
                (xa_air_v_op_tag(FRef) =:= 'blk-ref'))) of
                true -> nil;
                false ->
                    Xnm = xa_air_v_op_arg1(al_nth(0, As)),
                    Xp = xa_air_r19sb_find_xp(Ps, Xnm, DefM, 0),
                    case (Xp =:= nil orelse Xp =:= []) of
                        true -> nil;
                        false ->
                            Pidx = al_car(Xp),
                            VbP = al_cdr(Xp),
                            N = xa_air_v_op_arg1(al_nth(1, As)),
                            Ar = xa_air_r19sb_all_preds(Pr, Blks, Hnm, Pidx, VbP, N, DefM, 0, nil, nil, nil),
                            Ebid = case ((not (Ar =:= nil orelse Ar =:= [])) andalso (xa_air_v_op_tag(al_nth(1, Ar)) =:= 'blk-ref')) of
                                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Ar))), Bi, nil);
                                false -> nil
                            end,
                            case ((Ar =:= nil orelse Ar =:= []) orelse
                                (Ebid =:= nil orelse Ebid =:= []) orelse
                                (not al_truthy(xa_air_r19sb_ps_safe_p(Ps, 0, Pidx, VbP))) orelse
                                (not al_truthy(xa_air_r19sb_no_gdom_p(al_nth(2, Ar), B, Ebid, Idom, Nb))) orelse
                                (not al_truthy(xa_air_r19sb_maybes_ok_p(al_nth(3, Ar), al_nth(0, Ar), NnM, Idom, Nb))) orelse
                                (not al_truthy(xa_air_r19sb_ops_sdom_p(xa_air_v_op_arg2(al_nth(1, Ar)), B, Vt, Idom, Nb)))) of
                                true -> nil;
                                false ->
                                    Sv = al_nth(0, Ar),
                                    Eref = al_nth(1, Ar),
                                    Gs = al_nth(2, Ar),
                                    CsBnm = ("_r19sb_chk_" ++ al_str(Seq)),
                                    CsVnm = ("_r19sb_eq_" ++ al_str(Seq)),
                                    case (maps:is_key(CsVnm, Vt) orelse maps:is_key(CsBnm, Bi)) of
                                        true -> nil;
                                        false ->
                                            CsBlk = xa_air_mk_blk(
                                                -1,
                                                CsBnm,
                                                nil,
                                                al_vec([xa_air_mk_inst([[CsVnm, "b1"]], "l.eq", [[var, Xnm], ['imm-i', Sv]], nil, xa_air_inst_src(Ins), nil)]),
                                                xa_air_mk_term("br", [[var, CsVnm], Eref, FRef], xa_air_term_src(Tm), nil),
                                                ["cold"]
                                            ),
                                            NhBlk = xa_air_mk_blk(
                                                B,
                                                Hnm,
                                                Ps,
                                                Iv,
                                                xa_air_mk_term("br", [COp, TRef, ['blk-ref', CsBnm, nil]], xa_air_term_src(Tm), nil),
                                                At
                                            ),
                                            Ed0 = xa_air_r19sb_apply_guards(Gs, Blks, al_put(#{}, B, NhBlk)),
                                            al_cons(Ed0, CsBlk)
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r19sb_pure_pre_p(list(), integer(), integer()) -> boolean().
xa_air_r19sb_pure_pre_p(Iv, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                ((Op =:= "l.add") orelse
                    (Op =:= "l.sub") orelse
                    (Op =:= "l.shl") orelse
                    (Op =:= "l.sar") orelse
                    (Op =:= "l.shr") orelse
                    (Op =:= "l.and") orelse
                    (Op =:= "l.or") orelse
                    (Op =:= "l.xor") orelse
                    (Op =:= "l.val.bits") orelse
                    (Op =:= "l.fix.word") orelse
                    (Op =:= "h.const"))) of
                true -> xa_air_r19sb_pure_pre_p(Iv, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Sound return-fact coverage for leaf-loop inlining: if `cfn` is proven header-safe / non-resizing (`allow-fbip-p = t`)
%% and a `ret` returns param 0 (`p0nm`), its inlined result IS caller's `arg0` with unmodified `(kind K)` & `(len-is N)`!
% local
xa_air_r19ll_lk_facts(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fs),
            xa_air_r19ll_lk_facts(
                al_cdr(Fs),
                case ((is_list(F) andalso F =/= []) andalso
                    ((al_str(al_car(F)) =:= "kind") orelse (al_str(al_car(F)) =:= "len-is"))) of
                    true -> al_cons(F, Acc);
                    false -> Acc
                end
            )
    end.

% local
% -spec xa_air_r19ll_rets_loop(list(), integer(), integer(), any(), string(), any(), any()) -> boolean().
xa_air_r19ll_rets_loop(Cblks, B, Nb, Cvaltbl, P0nm, A0Lk, NeedFacts) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Tm = xa_air_blk_term(al_at(Cblks, B)),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "ret")) of
                true ->
                    Rv = al_car(xa_air_term_args(Tm)),
                    Hf0 = xa_air_opt_ll_arg_facts(Rv, Cvaltbl, Cblks),
                    Hf = case ((is_list(A0Lk) andalso A0Lk =/= []) andalso
                        (xa_air_v_op_tag(Rv) =:= var) andalso
                        (xa_air_v_op_arg1(Rv) =:= P0nm)) of
                        true -> xa_append_fast(A0Lk, Hf0);
                        false -> Hf0
                    end,
                    case al_truthy(xa_air_opt_ll_facts_cover_p(NeedFacts, Hf)) of
                        true -> xa_air_r19ll_rets_loop(Cblks, al_wrap((B + 1)), Nb, Cvaltbl, P0nm, A0Lk, NeedFacts);
                        false -> nil
                    end;
                false -> xa_air_r19ll_rets_loop(Cblks, al_wrap((B + 1)), Nb, Cvaltbl, P0nm, A0Lk, NeedFacts)
            end
    end.

%% True when every incoming edge to callee block 0 passes param 0 (`p0nm`) unchanged.
% local
% -spec xa_air_r19ll_p0_edges_self_p(any(), string()) -> boolean().
xa_air_r19ll_p0_edges_self_p(Eds, P0nm) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> true;
        false ->
            Op = al_cdr(al_car(Eds)),
            case ((xa_air_v_op_tag(Op) =:= var) andalso (xa_air_v_op_arg1(Op) =:= P0nm)) of
                true -> xa_air_r19ll_p0_edges_self_p(al_cdr(Eds), P0nm);
                false -> nil
            end
    end.

% -spec xa_air_r19ll_rets_cover_p(any(), list(), any(), any(), any(), any()) -> boolean().
xa_air_r19ll_rets_cover_p(Cfn, Cblks, Cargs, CallerVt, CallerBlks, NeedFacts) ->
    case (NeedFacts =:= nil orelse NeedFacts =:= []) of
        true -> true;
        false ->
            Cnb = al_len(Cblks),
            Cps = xa_air_fn_params(Cfn),
            P0nm = case (is_list(Cps) andalso Cps =/= []) of
                true -> xa_air_v_param_name(al_car(Cps));
                false -> ""
            end,
            A0Lk = case ((is_list(Cargs) andalso Cargs =/= []) andalso
                (al_len(P0nm) > 0) andalso
                al_truthy(xa_air_r19ll_p0_edges_self_p(
                    xa_air_uiv_in_edges(Cblks, 0, Cnb, al_str(xa_air_blk_name(al_at(Cblks, 0))), 0, nil),
                    P0nm
                )) andalso
                al_truthy(xa_air_r18lp_hdr_safe_p_ex(Cfn, Cblks, Cnb, #{}, true))) of
                true -> xa_air_r19ll_lk_facts(xa_air_opt_ll_arg_facts(al_car(Cargs), CallerVt, CallerBlks), nil);
                false -> nil
            end,
            xa_air_r19ll_rets_loop(Cblks, 0, Cnb, xa_air_fn_valtbl(Cfn), P0nm, A0Lk, NeedFacts)
    end.

%% True when no block reachable from `tbid` (without passing through `bid`) references any param name in `bp-m`.
% local
% -spec xa_air_r19sb_tbid_no_bps_p(integer(), integer(), list(), any(), any()) -> boolean().
xa_air_r19sb_tbid_no_bps_p(Tbid, Bid, Blks, Bi, BpM) ->
    xa_air_r19sb_bfs_nobp([Tbid], Bid, Blks, Bi, BpM, #{}).

% local
% -spec xa_air_r19sb_bfs_nobp(any(), integer(), list(), any(), any(), any()) -> boolean().
xa_air_r19sb_bfs_nobp(Wl, Bid, Blks, Bi, BpM, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false ->
            Cur = al_car(Wl),
            case ((Cur =:= Bid) orelse maps:is_key(Cur, Seen)) of
                true -> xa_air_r19sb_bfs_nobp(al_cdr(Wl), Bid, Blks, Bi, BpM, Seen);
                false -> Blk = al_at(Blks, Cur),
                Iv = xa_air_blk_insts(Blk),
                Tm = xa_air_blk_term(Blk),
                case (al_truthy(xa_air_r19ve_iv_no_forb_p(Iv, 0, al_len(Iv), BpM)) andalso
                    ((Tm =:= nil orelse Tm =:= []) orelse
                        al_truthy(xa_air_r19ve_ops_no_forb_p(xa_air_term_args(Tm), BpM)))) of
                    true ->
                        xa_air_r19sb_bfs_nobp(
                            case (Tm =:= nil orelse Tm =:= []) of
                                true -> al_cdr(Wl);
                                false -> xa_air_r3db_targs(xa_air_term_args(Tm), Bi, al_cdr(Wl))
                            end,
                            Bid,
                            Blks,
                            Bi,
                            BpM,
                            al_put(Seen, Cur, true)
                        );
                    false -> nil
                end
            end
    end.

%% Build `bps[i] -> bargs[i]` substitution map when lengths match, else nil.
% local
xa_air_r19sb_bp_sm(Bps, Bargs, Sm) ->
    case ((Bps =:= nil orelse Bps =:= []) andalso (Bargs =:= nil orelse Bargs =:= [])) of
        true -> Sm;
        false -> case ((Bps =:= nil orelse Bps =:= []) orelse (Bargs =:= nil orelse Bargs =:= [])) of
            true -> nil;
            false -> xa_air_r19sb_bp_sm(
                al_cdr(Bps),
                al_cdr(Bargs),
                al_put(Sm, xa_air_v_param_name(al_car(Bps)), al_car(Bargs))
            )
        end
    end.

%% Header-first sentinel-fused BCE: `H` checks `(l.eq x (i S)) -> br c E (B bargs...)` (or `l.ne -> B E`),
%% and `B` (0 or more params, pure ALU prefix + last inst `(l.ult x (i N))`) checks `(l.ult x (i N)) -> br u Body Slow`
%% with `N > 0 && (S < 0 || S >= N)`.
%% - If `B` has 0 params and 1 pred (`H`): moves `B`'s prefix + `l.ult` into `H`, moves `l.eq` into cold `B`.
%% - Otherwise (`bk == 1`, `B` does NOT dominate `Body` when `B` has params so `Body` cannot directly reference
%%   `B`'s params!): clones `l.ult` into `H` -> `br cu Body[bps->bargs] CheckSent`, where cold `CheckSent` does
%%   `(l.eq x (i S)) -> br c E (B bargs...)` (preserving `B` & `Slow` dominance 100%!).
% local
% -spec xa_air_r19sb_try_hfirst(integer(), list(), integer(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r19sb_try_hfirst(B, Blks, Nb, PredsM, Vt, Bi, UcM, Idom, It, Seq) ->
    Blk = al_at(Blks, B),
    At = xa_air_blk_attrs(Blk),
    Iv = xa_air_blk_insts(Blk),
    K = al_len(Iv),
    Tm = xa_air_blk_term(Blk),
    Hnm = al_str(xa_air_blk_name(Blk)),
    case (not (al_truthy(xa_air_v_has_attr_p(At, "loop-header")) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) andalso
        (not maps:is_key(Hnm, It)) andalso
        (K >= 1) andalso
        (not (Tm =:= nil orelse Tm =:= [])) andalso
        (al_str(xa_air_term_op(Tm)) =:= "br") andalso
        al_null(xa_air_term_attrs(Tm)) andalso
        (xa_list_len(xa_air_term_args(Tm)) =:= 3))) of
        true -> nil;
        false ->
            Ci = al_at(Iv, al_wrap((K - 1))),
            Cds = xa_air_inst_dsts(Ci),
            Cm = xa_air_r19sb_match_cmp(Ci),
            Tas = xa_air_term_args(Tm),
            Cdnm = case ((is_list(Cds) andalso Cds =/= []) andalso al_null(al_cdr(Cds))) of
                true -> xa_air_v_dst_name(al_car(Cds));
                false -> ""
            end,
            case (not ((not (Cm =:= nil orelse Cm =:= [])) andalso
                (al_len(Cdnm) > 0) andalso
                (maps:get(Cdnm, UcM, nil) =:= 1) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Tas)) =:= Cdnm))) of
                true -> nil;
                false ->
                    IsNe = al_nth(0, Cm),
                    Xnm = al_nth(1, Cm),
                    Sv = al_nth(2, Cm),
                    Eref = case al_truthy(IsNe) of
                        true -> al_nth(2, Tas);
                        false -> al_nth(1, Tas)
                    end,
                    Bref = case al_truthy(IsNe) of
                        true -> al_nth(1, Tas);
                        false -> al_nth(2, Tas)
                    end,
                    Bnm = case (xa_air_v_op_tag(Bref) =:= 'blk-ref') of
                        true -> al_str(xa_air_v_op_arg1(Bref));
                        false -> ""
                    end,
                    Bargs = case (xa_air_v_op_tag(Bref) =:= 'blk-ref') of
                        true -> xa_air_v_op_arg2(Bref);
                        false -> nil
                    end,
                    Bid = case (al_len(Bnm) > 0) of
                        true -> maps:get(Bnm, Bi, nil);
                        false -> nil
                    end,
                    case ((Bid =:= nil orelse Bid =:= []) orelse
                        (Bid =:= B) orelse
                        maps:is_key(Bnm, It) orelse
                        ((xa_air_v_op_tag(Eref) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Eref)) =:= Bnm))) of
                        true -> nil;
                        false ->
                            Bblk = al_at(Blks, Bid),
                            Bat = xa_air_blk_attrs(Bblk),
                            Bps = xa_air_blk_params(Bblk),
                            Biv = xa_air_blk_insts(Bblk),
                            Bk = al_len(Biv),
                            Btm = xa_air_blk_term(Bblk),
                            OnePred = ((Bps =:= nil orelse Bps =:= []) andalso
                                (xa_list_len(maps:get(Bid, PredsM, nil)) =:= 1) andalso
                                (not al_truthy(xa_air_v_has_attr_p(Bat, "loop-header")))),
                            BpSm = case (Bps =:= nil orelse Bps =:= []) of
                                true -> #{};
                                false -> xa_air_r19sb_bp_sm(Bps, Bargs, #{})
                            end,
                            case (not ((not (BpSm =:= nil orelse BpSm =:= [])) andalso
                                (not al_truthy(xa_air_v_has_attr_p(Bat, "handler"))) andalso
                                (Bk >= 1) andalso
                                (Bk =< 8) andalso
                                (al_truthy(OnePred) orelse (Bk =:= 1)) andalso
                                al_truthy(xa_air_r19sb_pure_pre_p(Biv, 0, al_wrap((Bk - 1)))) andalso
                                (not (Btm =:= nil orelse Btm =:= [])) andalso
                                (al_str(xa_air_term_op(Btm)) =:= "br") andalso
                                al_null(xa_air_term_attrs(Btm)) andalso
                                (xa_list_len(xa_air_term_args(Btm)) =:= 3))) of
                                true -> nil;
                                false ->
                                    Ui = al_at(Biv, al_wrap((Bk - 1))),
                                    Uas = xa_air_inst_args(Ui),
                                    Uds = xa_air_inst_dsts(Ui),
                                    Btas = xa_air_term_args(Btm),
                                    Tref0 = al_nth(1, Btas),
                                    Tbid = case (xa_air_v_op_tag(Tref0) =:= 'blk-ref') of
                                        true -> maps:get(al_str(xa_air_v_op_arg1(Tref0)), Bi, nil);
                                        false -> nil
                                    end,
                                    Udnm = case ((is_list(Uds) andalso Uds =/= []) andalso al_null(al_cdr(Uds))) of
                                        true -> xa_air_v_dst_name(al_car(Uds));
                                        false -> ""
                                    end,
                                    case (not ((al_str(xa_air_inst_op(Ui)) =:= "l.ult") andalso
                                        (xa_list_len(Uas) =:= 2) andalso
                                        (al_len(Udnm) > 0) andalso
                                        (maps:get(Udnm, UcM, nil) =:= 1) andalso
                                        (xa_air_v_op_tag(al_nth(0, Uas)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Uas)) =:= Xnm) andalso
                                        (xa_air_v_op_tag(al_nth(1, Uas)) =:= 'imm-i') andalso
                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Uas)))) andalso
                                        al_truthy(xa_air_r19sb_u64_ge_p(Sv, xa_air_v_op_arg1(al_nth(1, Uas)))) andalso
                                        (xa_air_v_op_tag(al_nth(0, Btas)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Btas)) =:= Udnm) andalso
                                        (not (Tbid =:= nil orelse Tbid =:= [])) andalso
                                        (not (Tbid =:= Bid)) andalso
                                        ((Bps =:= nil orelse Bps =:= []) orelse
                                            ((not maps:is_key(Xnm, xa_air_r18al_pnames(Bps, #{}))) andalso
                                                ((not al_truthy(xa_air_r1_dom_p(Bid, Tbid, Idom, Nb))) orelse
                                                    al_truthy(xa_air_r19sb_tbid_no_bps_p(Tbid, Bid, Blks, Bi, xa_air_r18al_pnames(Bps, #{})))))))) of
                                        true -> nil;
                                        false ->
                                            case al_truthy(OnePred) of
                                                true ->
                                                    HivPre = xa_air_opt_ll_vec_slice(Iv, 0, al_wrap((K - 1)), nil),
                                                    NhIv = xa_air_opt_licm_vec_append(HivPre, 0, al_len(HivPre), xa_air_vec_to_list(Biv, 0, Bk, nil), nil),
                                                    NhBlk = xa_air_mk_blk(
                                                        B,
                                                        Hnm,
                                                        xa_air_blk_params(Blk),
                                                        NhIv,
                                                        xa_air_mk_term("br", [al_nth(0, Btas), Tref0, ['blk-ref', Bnm, nil]], xa_air_term_src(Tm), nil),
                                                        At
                                                    ),
                                                    NbAt = case al_truthy(xa_air_v_has_attr_p(Bat, "cold")) of
                                                        true -> Bat;
                                                        false -> al_cons("cold", Bat)
                                                    end,
                                                    NbBlk = xa_air_mk_blk(
                                                        Bid,
                                                        Bnm,
                                                        nil,
                                                        al_vec([Ci]),
                                                        xa_air_mk_term(
                                                            "br",
                                                            [
                                                                al_nth(0, Tas),
                                                                case al_truthy(IsNe) of
                                                                    true -> al_nth(2, Btas);
                                                                    false -> Eref
                                                                end,
                                                                case al_truthy(IsNe) of
                                                                    true -> Eref;
                                                                    false -> al_nth(2, Btas)
                                                                end
                                                            ],
                                                            xa_air_term_src(Btm),
                                                            nil
                                                        ),
                                                        NbAt
                                                    ),
                                                    [al_put(al_put(#{}, B, NhBlk), Bid, NbBlk)];
                                                false ->
                                                    CsBnm = ("_r19sb_hf_" ++ al_str(Seq)),
                                                    CuVnm = ("_r19sb_hu_" ++ al_str(Seq)),
                                                    Tref1 = case (Bps =:= nil orelse Bps =:= []) of
                                                        true -> Tref0;
                                                        false -> ['blk-ref', xa_air_v_op_arg1(Tref0), xa_air_opt_subst_ops(xa_air_v_op_arg2(Tref0), BpSm, nil)]
                                                    end,
                                                    FTgt = case (Bps =:= nil orelse Bps =:= []) of
                                                        true -> al_nth(2, Btas);
                                                        false -> Bref
                                                    end,
                                                    case (maps:is_key(CuVnm, Vt) orelse maps:is_key(CsBnm, Bi)) of
                                                        true -> nil;
                                                        false ->
                                                            Nui = xa_air_mk_inst([[CuVnm, "b1"]], "l.ult", Uas, nil, xa_air_inst_src(Ui), nil),
                                                            HivPre_1 = xa_air_opt_ll_vec_slice(Iv, 0, al_wrap((K - 1)), nil),
                                                            NhIv_1 = xa_air_opt_licm_vec_append(HivPre_1, 0, al_len(HivPre_1), [Nui], nil),
                                                            NhBlk_1 = xa_air_mk_blk(
                                                                B,
                                                                Hnm,
                                                                xa_air_blk_params(Blk),
                                                                NhIv_1,
                                                                xa_air_mk_term("br", [[var, CuVnm], Tref1, ['blk-ref', CsBnm, nil]], xa_air_term_src(Tm), nil),
                                                                At
                                                            ),
                                                            CsBlk = xa_air_mk_blk(
                                                                -1,
                                                                CsBnm,
                                                                nil,
                                                                al_vec([Ci]),
                                                                xa_air_mk_term(
                                                                    "br",
                                                                    [
                                                                        al_nth(0, Tas),
                                                                        case al_truthy(IsNe) of
                                                                            true -> FTgt;
                                                                            false -> Eref
                                                                        end,
                                                                        case al_truthy(IsNe) of
                                                                            true -> Eref;
                                                                            false -> FTgt
                                                                        end
                                                                    ],
                                                                    xa_air_term_src(Btm),
                                                                    nil
                                                                ),
                                                                ["cold"]
                                                            ),
                                                            al_cons(al_put(#{}, B, NhBlk_1), CsBlk)
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_vec_to_list(list(), integer(), integer(), any()) -> any().
xa_air_vec_to_list(V, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_air_vec_to_list(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Acc))
    end.

% local
% -spec xa_air_r19sb_scan(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_r19sb_scan(Blks, B, Nb, PredsM, Vt, Bi, UcM, DefM, NnM, Idom, It, Seq) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            H0 = xa_air_r19sb_try_hfirst(B, Blks, Nb, PredsM, Vt, Bi, UcM, Idom, It, Seq),
            Hit = case (not (H0 =:= nil orelse H0 =:= [])) of
                true -> H0;
                false -> xa_air_r19sb_try_hdr(B, Blks, Nb, PredsM, Vt, Bi, DefM, NnM, Idom, It, Seq)
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false ->
                    xa_air_r19sb_scan(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        PredsM,
                        Vt,
                        Bi,
                        UcM,
                        DefM,
                        NnM,
                        Idom,
                        It,
                        al_wrap((Seq + 1))
                    )
            end
    end.

% local
% -spec xa_air_r19sb_rounds(any(), integer()) -> any().
xa_air_r19sb_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Vt = xa_air_fn_valtbl(Fn),
            Bi = xa_air_fn_blkidx(Fn),
            Pri = xa_air_opt_blks_pri(Blks, Bi),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            case (not (xa_list_len(Rpo) =:= Nb)) of
                true -> Fn;
                false ->
                    DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
                    UcM = xa_air_opt_count_uses_blks(Blks, 0, Nb, #{}),
                    Nn0 = xa_air_r17sf_scan_nn(
                        Blks,
                        0,
                        Nb,
                        Bi,
                        PredsM,
                        DefM,
                        xa_air_r17sf_param_nn(xa_air_fn_params(Fn), #{})
                    ),
                    NnM = xa_air_r17sf_scan_nn_joins(Blks, 0, Nb, Bi, PredsM, DefM, Idom, Nn0),
                    It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                    Hit = xa_air_r19sb_scan(Blks, 0, Nb, PredsM, Vt, Bi, UcM, DefM, NnM, Idom, It, 0),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Fn;
                        false ->
                            Bv1 = xa_air_r2_apply_edits(Blks, 0, Nb, al_car(Hit), nil),
                            Bv2 = case al_null(al_cdr(Hit)) of
                                true -> Bv1;
                                false -> xa_air_opt_licm_vec_append(Bv1, 0, al_len(Bv1), [al_cdr(Hit)], nil)
                            end,
                            Nf = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, Bv2)),
                            case al_truthy(xa_air_opt_loop_fn_ok_p(Nf)) of
                                true -> xa_air_r19sb_rounds(Nf, al_wrap((Rem - 1)));
                                false -> Fn
                            end
                    end
            end
    end.

xa_air_opt_r19_sentinel_bce_fn(Fn) ->
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "wproof-body"))) of
        true -> Fn;
        false -> xa_air_r19sb_rounds(Fn, 4)
    end.

% local
% -spec xa_air_r19ve_seed_op_p(string()) -> boolean().
xa_air_r19ve_seed_op_p(Op) ->
    ((Op =:= "l.sar") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.mul") orelse
        (Op =:= "l.cvt.f64.i64") orelse
        (Op =:= "l.fadd") orelse
        (Op =:= "l.fsub") orelse
        (Op =:= "l.fmul") orelse
        (Op =:= "l.fdiv") orelse
        (Op =:= "l.bitcast") orelse
        (Op =:= "h.const") orelse
        (Op =:= "l.val.bits")).

% local
% -spec xa_air_r19ve_in_op_p(string()) -> boolean().
xa_air_r19ve_in_op_p(Op) ->
    ((Op =:= "l.fadd") orelse
        (Op =:= "l.fsub") orelse
        (Op =:= "l.fmul") orelse
        (Op =:= "l.bitcast")).

% local
% -spec xa_air_r19ve_post_op_p(string()) -> boolean().
xa_air_r19ve_post_op_p(Op) ->
    ((Op =:= "l.val.bits") orelse
        (Op =:= "l.fix.word") orelse
        (Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.mul") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge") orelse
        (Op =:= "l.select") orelse
        (Op =:= "h.const")).

% local
% -spec xa_air_r19ve_iv_ok_p(list(), integer(), integer(), any()) -> boolean().
xa_air_r19ve_iv_ok_p(Iv, I, N, Kind) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_truthy(case (Kind =:= seed) of
                    true -> xa_air_r19ve_seed_op_p(Op);
                    false -> case (Kind =:= in) of
                        true -> case al_truthy(xa_air_r19ve_in_op_p(Op)) of
                            true ->
                                (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "f64");
                            false -> nil
                        end;
                        false -> xa_air_r19ve_post_op_p(Op)
                    end
                end)) of
                true -> xa_air_r19ve_iv_ok_p(Iv, al_wrap((I + 1)), N, Kind);
                false -> nil
            end
    end.

% local
xa_air_r19ve_blk_defset(Blk, M) ->
    M1 = xa_air_r18al_pnames(xa_air_blk_params(Blk), M),
    Iv = xa_air_blk_insts(Blk),
    xa_air_r19ve_iv_defset(Iv, 0, al_len(Iv), M1).

% local
% -spec xa_air_r19ve_iv_defset(list(), integer(), integer(), any()) -> any().
xa_air_r19ve_iv_defset(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ds = xa_air_inst_dsts(al_at(Iv, I)),
            xa_air_r19ve_iv_defset(
                Iv,
                al_wrap((I + 1)),
                N,
                case (is_list(Ds) andalso Ds =/= []) of
                    true -> al_put(M, xa_air_v_dst_name(al_car(Ds)), true);
                    false -> M
                end
            )
    end.

%% Match constant-exit block (`lim_exit` or `esc_exit`): returns `(const-inst . arg-op)` or nil.
% local
% -spec xa_air_r19ve_const_exit(any(), string()) -> any().
xa_air_r19ve_const_exit(Blk, PostNm) ->
    Iv = xa_air_blk_insts(Blk),
    K = al_len(Iv),
    Tm = xa_air_blk_term(Blk),
    Tas = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case (not (al_null(xa_air_blk_params(Blk)) andalso
        (not (Tm =:= nil orelse Tm =:= [])) andalso
        (al_str(xa_air_term_op(Tm)) =:= "jump") andalso
        al_null(xa_air_term_attrs(Tm)) andalso
        (xa_list_len(Tas) =:= 1) andalso
        (xa_air_v_op_tag(al_car(Tas)) =:= 'blk-ref') andalso
        (al_str(xa_air_v_op_arg1(al_car(Tas))) =:= PostNm) andalso
        (xa_list_len(xa_air_v_op_arg2(al_car(Tas))) =:= 1))) of
        true -> nil;
        false ->
            Rv = al_car(xa_air_v_op_arg2(al_car(Tas))),
            case ((K =:= 0) andalso (xa_air_v_op_tag(Rv) =:= 'imm-i')) of
                true -> al_cons(nil, Rv);
                false -> case ((K =:= 1) andalso
                    (al_str(xa_air_inst_op(al_at(Iv, 0))) =:= "h.const") andalso
                    (xa_air_v_op_tag(Rv) =:= var) andalso
                    (xa_air_v_dst_name(al_car(xa_air_inst_dsts(al_at(Iv, 0)))) =:= xa_air_v_op_arg1(Rv))) of
                    true -> al_cons(al_at(Iv, 0), Rv);
                    false -> nil
                end
            end
    end.

%% Find `iv_idx` (the single `i64` param in `h_in`, with all other params `f64`) -> `iv_idx` or `-1`.
% local
% -spec xa_air_r19ve_hin_iv_idx(any(), integer(), integer()) -> integer().
xa_air_r19ve_hin_iv_idx(Ps, J, IvI) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> IvI;
        false ->
            Ty = al_str(xa_air_v_param_type(al_car(Ps))),
            case (Ty =:= "f64") of
                true -> xa_air_r19ve_hin_iv_idx(al_cdr(Ps), al_wrap((J + 1)), IvI);
                false -> case ((Ty =:= "i64") andalso (IvI < 0)) of
                    true -> xa_air_r19ve_hin_iv_idx(al_cdr(Ps), al_wrap((J + 1)), J);
                    false -> -1
                end
            end
    end.

%% Collect post-body DAG block indices starting from `wl` (stopping at `h_out`), verifying acyclicity and purity.
% local
% -spec xa_air_r19ve_post_dag(any(), list(), any(), integer(), any(), any(), any()) -> any().
xa_air_r19ve_post_dag(Wl, Blks, Bi, HOut, ForbM, Seen, Ord) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> lists:reverse(Ord);
        false ->
            B = al_car(Wl),
            case (B =:= HOut) of
                true -> xa_air_r19ve_post_dag(al_cdr(Wl), Blks, Bi, HOut, ForbM, Seen, Ord);
                false -> case maps:is_key(B, ForbM) of
                    true -> nil;
                    false -> case maps:is_key(B, Seen) of
                        true -> xa_air_r19ve_post_dag(al_cdr(Wl), Blks, Bi, HOut, ForbM, Seen, Ord);
                        false -> case (xa_list_len(Ord) >= 16) of
                            true -> nil;
                            false -> Blk = al_at(Blks, B),
                            At = xa_air_blk_attrs(Blk),
                            Iv = xa_air_blk_insts(Blk),
                            Tm = xa_air_blk_term(Blk),
                            Top = case (Tm =:= nil orelse Tm =:= []) of
                                true -> "";
                                false -> al_str(xa_air_term_op(Tm))
                            end,
                            case (al_truthy(xa_air_v_has_attr_p(At, "loop-header")) orelse
                                al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                                (not al_truthy(xa_air_r19ve_iv_ok_p(Iv, 0, al_len(Iv), post))) orelse
                                (not ((Top =:= "jump") orelse (Top =:= "br"))) orelse
                                (not al_null(xa_air_term_attrs(Tm)))) of
                                true -> nil;
                                false ->
                                    Nxt = xa_air_r3db_targs(xa_air_term_args(Tm), Bi, al_cdr(Wl)),
                                    xa_air_r19ve_post_dag(Nxt, Blks, Bi, HOut, ForbM, al_put(Seen, B, true), al_cons(B, Ord))
                            end
                        end
                    end
                end
            end
    end.

%% Verify post-body DAG has no internal cycles (3-color DFS on small <=16-node DAG) and no extra block params.
% local
% -spec xa_air_r19ve_post_acyc_p(any(), list(), any(), integer(), integer()) -> boolean().
xa_air_r19ve_post_acyc_p(PBlks, Blks, Bi, HOut, PostB) ->
    xa_air_r19ve_post_acyc_l(PBlks, Blks, Bi, HOut, PostB, #{}).

% local
% -spec xa_air_r19ve_post_acyc_l(any(), list(), any(), integer(), integer(), any()) -> boolean().
xa_air_r19ve_post_acyc_l(Rem, Blks, Bi, HOut, PostB, St) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> true;
        false ->
            B = al_car(Rem),
            case ((not (B =:= PostB)) andalso al_pairp(xa_air_blk_params(al_at(Blks, B)))) of
                true -> nil;
                false ->
                    S1 = xa_air_r19ve_dfs(B, Blks, Bi, HOut, St),
                    case (S1 =:= nil orelse S1 =:= []) of
                        true -> nil;
                        false -> xa_air_r19ve_post_acyc_l(al_cdr(Rem), Blks, Bi, HOut, PostB, S1)
                    end
            end
    end.

% local
% -spec xa_air_r19ve_dfs(integer(), list(), any(), integer(), any()) -> any().
xa_air_r19ve_dfs(B, Blks, Bi, HOut, St) ->
    case (B =:= HOut) of
        true -> St;
        false -> case (maps:get(B, St, nil) =:= done) of
            true -> St;
            false -> case (maps:get(B, St, nil) =:= gray) of
                true -> nil;
                false -> Tm = xa_air_blk_term(al_at(Blks, B)),
                Ts = xa_air_r3db_targs(xa_air_term_args(Tm), Bi, nil),
                S1 = xa_air_r19ve_dfs_list(Ts, Blks, Bi, HOut, al_put(St, B, gray)),
                case (S1 =:= nil orelse S1 =:= []) of
                    true -> nil;
                    false -> al_put(S1, B, done)
                end
            end
        end
    end.

% local
% -spec xa_air_r19ve_dfs_list(any(), list(), any(), integer(), any()) -> any().
xa_air_r19ve_dfs_list(Ts, Blks, Bi, HOut, St) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> St;
        false ->
            S1 = xa_air_r19ve_dfs(al_car(Ts), Blks, Bi, HOut, St),
            case (S1 =:= nil orelse S1 =:= []) of
                true -> nil;
                false -> xa_air_r19ve_dfs_list(al_cdr(Ts), Blks, Bi, HOut, S1)
            end
    end.

%% Check whether operand `op` in post-body equals `x_var + step` (or `l.fix.word(x_var + step)` if `x-val-p`).
%% Returns `step > 0`, `0` if outer-invariant, or `-1` if unknown.
% local
% -spec xa_air_r19ve_next_x_step(any(), string(), any(), any(), any()) -> integer().
xa_air_r19ve_next_x_step(Op, Xnm, XValP, DefM, InvM) ->
    case (not (xa_air_v_op_tag(Op) =:= var)) of
        true -> -1;
        false ->
            Vn = xa_air_v_op_arg1(Op),
            case maps:is_key(Vn, InvM) of
                true -> 0;
                false ->
                    Ins0 = maps:get(Vn, DefM, nil),
                    Ins = case (al_truthy(XValP) andalso
                        (not (Ins0 =:= nil orelse Ins0 =:= [])) andalso
                        (al_str(xa_air_inst_op(Ins0)) =:= "l.fix.word") andalso
                        al_pairp(xa_air_inst_args(Ins0)) andalso
                        (xa_air_v_op_tag(al_car(xa_air_inst_args(Ins0))) =:= var)) of
                        true -> maps:get(xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins0))), DefM, nil);
                        false -> Ins0
                    end,
                    case ((not (Ins =:= nil orelse Ins =:= [])) andalso
                        (al_str(xa_air_inst_op(Ins)) =:= "l.add") andalso
                        (xa_list_len(xa_air_inst_args(Ins)) =:= 2)) of
                        true ->
                            A0 = al_nth(0, xa_air_inst_args(Ins)),
                            A1 = al_nth(1, xa_air_inst_args(Ins)),
                            case ((xa_air_v_op_tag(A0) =:= var) andalso
                                (xa_air_v_op_arg1(A0) =:= Xnm) andalso
                                (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1))) andalso
                                (xa_air_v_op_arg1(A1) > 0)) of
                                true -> xa_air_v_op_arg1(A1);
                                false -> case ((xa_air_v_op_tag(A1) =:= var) andalso
                                    (xa_air_v_op_arg1(A1) =:= Xnm) andalso
                                    (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0))) andalso
                                    (xa_air_v_op_arg1(A0) > 0)) of
                                    true -> xa_air_v_op_arg1(A0);
                                    false -> -1
                                end
                            end;
                        false -> -1
                    end
            end
    end.

%% Check all `H_out` jump edges from `p-blks`: return uniform `step > 0` or `-1`.
% local
% -spec xa_air_r19ve_post_step(any(), list(), string(), string(), any(), any(), any(), integer()) -> integer().
xa_air_r19ve_post_step(PBlks, Blks, Hnm, Xnm, XValP, DefM, InvM, St) ->
    case (PBlks =:= nil orelse PBlks =:= []) of
        true -> St;
        false ->
            Blk = al_at(Blks, al_car(PBlks)),
            Tm = xa_air_blk_term(Blk),
            Top = al_str(xa_air_term_op(Tm)),
            Tas = xa_air_term_args(Tm),
            case (not (Top =:= "jump")) of
                true ->
                    case al_truthy(xa_air_r19ve_br_no_hout_p(Tas, Hnm)) of
                        true -> xa_air_r19ve_post_step(al_cdr(PBlks), Blks, Hnm, Xnm, XValP, DefM, InvM, St);
                        false -> -1
                    end;
                false ->
                    Ref = al_car(Tas),
                    case (not (al_str(xa_air_v_op_arg1(Ref)) =:= Hnm)) of
                        true -> xa_air_r19ve_post_step(al_cdr(PBlks), Blks, Hnm, Xnm, XValP, DefM, InvM, St);
                        false ->
                            As = xa_air_v_op_arg2(Ref),
                            K = case (is_list(As) andalso As =/= []) of
                                true -> xa_air_r19ve_next_x_step(al_car(As), Xnm, XValP, DefM, InvM);
                                false -> -1
                            end,
                            case (K < 0) of
                                true -> -1;
                                false -> case (K =:= 0) of
                                    true -> xa_air_r19ve_post_step(al_cdr(PBlks), Blks, Hnm, Xnm, XValP, DefM, InvM, St);
                                    false -> case ((St =< 0) orelse (St =:= K)) of
                                        true -> xa_air_r19ve_post_step(al_cdr(PBlks), Blks, Hnm, Xnm, XValP, DefM, InvM, K);
                                        false -> -1
                                    end
                                end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r19ve_br_no_hout_p(any(), string()) -> boolean().
xa_air_r19ve_br_no_hout_p(Tas, Hnm) ->
    ((not (al_str(xa_air_v_op_arg1(al_nth(1, Tas))) =:= Hnm)) andalso
        (not (al_str(xa_air_v_op_arg1(al_nth(2, Tas))) =:= Hnm))).

%% Verify no block in `p-blks` references any variable in `forb-vars` (inner-loop/seed defs).
% local
% -spec xa_air_r19ve_ops_no_forb_p(any(), any()) -> boolean().
xa_air_r19ve_ops_no_forb_p(Ops, ForbVars) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= var) of
                true -> case maps:is_key(xa_air_v_op_arg1(A), ForbVars) of
                    true -> nil;
                    false -> xa_air_r19ve_ops_no_forb_p(al_cdr(Ops), ForbVars)
                end;
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r19ve_ops_no_forb_p(xa_append_fast(xa_air_v_op_arg2(A), al_cdr(Ops)), ForbVars);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r19ve_ops_no_forb_p(al_cons(al_nth(2, A), al_cdr(Ops)), ForbVars);
                        false -> xa_air_r19ve_ops_no_forb_p(al_cdr(Ops), ForbVars)
                    end
                end
            end
    end.

% local
% -spec xa_air_r19ve_post_vars_ok_p(any(), list(), any()) -> boolean().
xa_air_r19ve_post_vars_ok_p(PBlks, Blks, ForbVars) ->
    case (PBlks =:= nil orelse PBlks =:= []) of
        true -> true;
        false ->
            Blk = al_at(Blks, al_car(PBlks)),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            case (al_truthy(xa_air_r19ve_iv_no_forb_p(Iv, 0, al_len(Iv), ForbVars)) andalso
                al_truthy(xa_air_r19ve_ops_no_forb_p(xa_air_term_args(Tm), ForbVars))) of
                true -> xa_air_r19ve_post_vars_ok_p(al_cdr(PBlks), Blks, ForbVars);
                false -> nil
            end
    end.

% local
% -spec xa_air_r19ve_iv_no_forb_p(list(), integer(), integer(), any()) -> boolean().
xa_air_r19ve_iv_no_forb_p(Iv, I, N, ForbVars) ->
    case (I >= N) of
        true -> true;
        false ->
            case al_truthy(xa_air_r19ve_ops_no_forb_p(xa_air_inst_args(al_at(Iv, I)), ForbVars)) of
                true -> xa_air_r19ve_iv_no_forb_p(Iv, al_wrap((I + 1)), N, ForbVars);
                false -> nil
            end
    end.

%% Verify `seed-b` insts depend only on `inv-m` + `xnm` + `seed-b`-local defs; collect x-tainted set.
% local
% -spec xa_air_r19ve_seed_taint(list(), integer(), integer(), string(), any(), any(), any()) -> any().
xa_air_r19ve_seed_taint(Iv, I, N, Xnm, InvM, LocM, TntM) ->
    case (I >= N) of
        true -> TntM;
        false ->
            Ins = al_at(Iv, I),
            As = xa_air_inst_args(Ins),
            Dnm = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
            case (not al_truthy(xa_air_r19ve_ops_in_p(As, InvM, LocM, Xnm))) of
                true -> nil;
                false ->
                    Tnt = xa_air_r19ve_ops_tnt_p(As, Xnm, TntM),
                    xa_air_r19ve_seed_taint(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Xnm,
                        InvM,
                        al_put(LocM, Dnm, true),
                        case al_truthy(Tnt) of
                            true -> al_put(TntM, Dnm, true);
                            false -> TntM
                        end
                    )
            end
    end.

% local
% -spec xa_air_r19ve_ops_in_p(any(), any(), any(), string()) -> boolean().
xa_air_r19ve_ops_in_p(Ops, InvM, LocM, Xnm) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            A = al_car(Ops),
            case ((not (xa_air_v_op_tag(A) =:= var)) orelse
                al_truthy(begin
                    Vn = xa_air_v_op_arg1(A),
                    ((Vn =:= Xnm) orelse maps:is_key(Vn, InvM) orelse maps:is_key(Vn, LocM))
                end)) of
                true -> xa_air_r19ve_ops_in_p(al_cdr(Ops), InvM, LocM, Xnm);
                false -> nil
            end
    end.

% local
% -spec xa_air_r19ve_ops_tnt_p(any(), string(), any()) -> boolean().
xa_air_r19ve_ops_tnt_p(Ops, Xnm, TntM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            A = al_car(Ops),
            case ((xa_air_v_op_tag(A) =:= var) andalso
                al_truthy(begin
                    Vn = xa_air_v_op_arg1(A),
                    ((Vn =:= Xnm) orelse maps:is_key(Vn, TntM))
                end)) of
                true -> true;
                false -> xa_air_r19ve_ops_tnt_p(al_cdr(Ops), Xnm, TntM)
            end
    end.

%% Collect ALL external `f64` vars referenced by `in-body` & `h-in` init args: `(seed-var . inv-f64-list)` or nil.
% local
xa_air_r19ve_in_ext_ops(Ops, LocM, TntM, Vt, SdV, InvAcc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(SdV, InvAcc);
        false ->
            A = al_car(Ops),
            case (not (xa_air_v_op_tag(A) =:= var)) of
                true -> xa_air_r19ve_in_ext_ops(al_cdr(Ops), LocM, TntM, Vt, SdV, InvAcc);
                false ->
                    Vn = xa_air_v_op_arg1(A),
                    case maps:is_key(Vn, LocM) of
                        true -> xa_air_r19ve_in_ext_ops(al_cdr(Ops), LocM, TntM, Vt, SdV, InvAcc);
                        false -> case (not (al_str(xa_air_v_op_type(A, Vt)) =:= "f64")) of
                            true -> nil;
                            false -> case maps:is_key(Vn, TntM) of
                                true -> case ((SdV =:= nil orelse SdV =:= []) orelse (SdV =:= Vn)) of
                                    true -> xa_air_r19ve_in_ext_ops(al_cdr(Ops), LocM, TntM, Vt, Vn, InvAcc);
                                    false -> nil
                                end;
                                false -> xa_air_r19ve_in_ext_ops(
                                    al_cdr(Ops),
                                    LocM,
                                    TntM,
                                    Vt,
                                    SdV,
                                    case al_truthy(xa_air_r19ve_mem_str_p(Vn, InvAcc)) of
                                        true -> InvAcc;
                                        false -> al_cons(Vn, InvAcc)
                                    end
                                )
                            end
                        end
                    end
            end
    end.

% local
% -spec xa_air_r19ve_mem_str_p(string(), any()) -> boolean().
xa_air_r19ve_mem_str_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= S) of
            true -> true;
            false -> xa_air_r19ve_mem_str_p(S, al_cdr(Xs))
        end
    end.

% local
% -spec xa_air_r19ve_in_ext_iv(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r19ve_in_ext_iv(Iv, I, N, LocM, TntM, Vt, SdV, InvAcc) ->
    case (I >= N) of
        true -> al_cons(SdV, InvAcc);
        false ->
            Ins = al_at(Iv, I),
            Dnm = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
            R = xa_air_r19ve_in_ext_ops(xa_air_inst_args(Ins), LocM, TntM, Vt, SdV, InvAcc),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    xa_air_r19ve_in_ext_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        al_put(LocM, Dnm, true),
                        TntM,
                        Vt,
                        al_car(R),
                        al_cdr(R)
                    )
            end
    end.

%% Rename & clone `seed-b` x-tainted insts for lane `j`.
% local
% -spec xa_air_r19ve_clone_seed(list(), integer(), integer(), string(), any(), any(), any()) -> any().
xa_air_r19ve_clone_seed(Iv, I, N, Sfx, TntM, Sm, Acc) ->
    case (I >= N) of
        true -> al_cons(lists:reverse(Acc), Sm);
        false ->
            Ins = al_at(Iv, I),
            D0 = al_car(xa_air_inst_dsts(Ins)),
            Dnm = xa_air_v_dst_name(D0),
            case (not maps:is_key(Dnm, TntM)) of
                true -> xa_air_r19ve_clone_seed(Iv, al_wrap((I + 1)), N, Sfx, TntM, Sm, Acc);
                false ->
                    Nnm = ("_r19s" ++ Sfx ++ "_" ++ Dnm),
                    Nas = xa_air_opt_subst_ops(xa_air_inst_args(Ins), Sm, nil),
                    Ni = xa_air_mk_inst(
                        [[Nnm, xa_air_v_dst_type(D0)]],
                        xa_air_inst_op(Ins),
                        Nas,
                        nil,
                        xa_air_inst_src(Ins),
                        nil
                    ),
                    xa_air_r19ve_clone_seed(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Sfx,
                        TntM,
                        al_put(Sm, Dnm, [var, Nnm]),
                        al_cons(Ni, Acc)
                    )
            end
    end.

%% Collect pure constant/bitcast `f64` insts from `seed-b` and optional `in-pre` into `v_pre`.
% local
% -spec xa_air_r19ve_collect_consts(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r19ve_collect_consts(Iv, I, N, TntM, NeedM, Sm, Acc) ->
    case (I >= N) of
        true -> al_cons(Acc, Sm);
        false ->
            Ins = al_at(Iv, I),
            D0 = al_car(xa_air_inst_dsts(Ins)),
            Dnm = xa_air_v_dst_name(D0),
            case (maps:is_key(Dnm, TntM) orelse (not maps:is_key(Dnm, NeedM))) of
                true -> xa_air_r19ve_collect_consts(Iv, al_wrap((I + 1)), N, TntM, NeedM, Sm, Acc);
                false ->
                    Nnm = ("_r19c_" ++ Dnm),
                    Ni = xa_air_mk_inst(
                        [[Nnm, xa_air_v_dst_type(D0)]],
                        xa_air_inst_op(Ins),
                        xa_air_opt_subst_ops(xa_air_inst_args(Ins), Sm, nil),
                        nil,
                        xa_air_inst_src(Ins),
                        nil
                    ),
                    xa_air_r19ve_collect_consts(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        TntM,
                        NeedM,
                        al_put(Sm, Dnm, [var, Nnm]),
                        al_cons(Ni, Acc)
                    )
            end
    end.

%% Reverse-pass complete transitive backward dependency closure over straight-line block `iv[k..0]`:
%% any untainted inst whose dst is in `m` pulls ALL its var operands into `m`, preserving exact SSA dominance!
% local
% -spec xa_air_r19ve_need_closure(list(), integer(), any(), any()) -> any().
xa_air_r19ve_need_closure(Iv, K, TntM, M) ->
    case (K < 0) of
        true -> M;
        false ->
            Ins = al_at(Iv, K),
            Dnm = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
            xa_air_r19ve_need_closure(
                Iv,
                al_wrap((K - 1)),
                TntM,
                case (maps:is_key(Dnm, TntM) orelse maps:is_key(Dnm, M)) of
                    true -> xa_air_r19ve_ops_varset(xa_air_inst_args(Ins), M);
                    false -> M
                end
            )
    end.

% local
xa_air_r19ve_ops_varset(Ops, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> M;
        false ->
            A = al_car(Ops),
            xa_air_r19ve_ops_varset(
                al_cdr(Ops),
                case (xa_air_v_op_tag(A) =:= var) of
                    true -> al_put(M, xa_air_v_op_arg1(A), true);
                    false -> M
                end
            )
    end.

%% Emit `(v.broadcast (type (vec f64 4)) v)` for every var in `inv-f64s` -> `(insts-rev . vmap)`.
% local
xa_air_r19ve_bcast_invs(Invs, Csm, Vmap, Acc) ->
    case (Invs =:= nil orelse Invs =:= []) of
        true -> al_cons(Acc, Vmap);
        false ->
            Vn = al_car(Invs),
            SrcOp = begin
                M = maps:get(Vn, Csm, nil),
                case (M =:= nil orelse M =:= []) of
                    true -> [var, Vn];
                    false -> M
                end
            end,
            Bnm = ("_r19b_" ++ Vn),
            V4 = [vec, "f64", 4],
            Bi = xa_air_mk_inst([[Bnm, V4]], "v.broadcast", [['imm-type', V4], SrcOp], nil, nil, nil),
            xa_air_r19ve_bcast_invs(al_cdr(Invs), Csm, al_put(Vmap, Vn, [var, Bnm]), al_cons(Bi, Acc))
    end.

%% Vectorize `in-body` insts `0..n-2` (`l.fadd->v.add`, `l.fsub->v.sub`, `l.fmul->v.mul`, `l.bitcast->v.broadcast`).
% local
% -spec xa_air_r19ve_vec_body(list(), integer(), integer(), any(), any()) -> any().
xa_air_r19ve_vec_body(Iv, I, N, Vmap, Acc) ->
    case (I >= N) of
        true -> al_cons(lists:reverse(Acc), Vmap);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Dnm = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
            V4 = [vec, "f64", 4],
            Vnm = ("_r19v_" ++ Dnm),
            case (Op =:= "l.bitcast") of
                true ->
                    Snm = ("_r19vs_" ++ Dnm),
                    I0 = xa_air_mk_inst([[Snm, "f64"]], "l.bitcast", xa_air_inst_args(Ins), nil, xa_air_inst_src(Ins), nil),
                    I1 = xa_air_mk_inst(
                        [[Vnm, V4]],
                        "v.broadcast",
                        [['imm-type', V4], [var, Snm]],
                        nil,
                        xa_air_inst_src(Ins),
                        nil
                    ),
                    xa_air_r19ve_vec_body(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        al_put(Vmap, Dnm, [var, Vnm]),
                        [I1 | al_cons(I0, Acc)]
                    );
                false ->
                    Vop = case (Op =:= "l.fadd") of
                        true -> "v.add";
                        false -> case (Op =:= "l.fsub") of
                            true -> "v.sub";
                            false -> "v.mul"
                        end
                    end,
                    Nas = xa_air_opt_subst_ops(xa_air_inst_args(Ins), Vmap, nil),
                    Vi = xa_air_mk_inst([[Vnm, V4]], Vop, Nas, nil, xa_air_inst_src(Ins), nil),
                    xa_air_r19ve_vec_body(Iv, al_wrap((I + 1)), N, al_put(Vmap, Dnm, [var, Vnm]), al_cons(Vi, Acc))
            end
    end.

% local
% -spec xa_air_r19ve_hin_vparams(any(), any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r19ve_hin_vparams(Ps, InArgs, J, IvI, Vmap, PAcc, AAcc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [lists:reverse(PAcc), Vmap, lists:reverse(AAcc)];
        false ->
            case (J =:= IvI) of
                true -> xa_air_r19ve_hin_vparams(al_cdr(Ps), al_cdr(InArgs), al_wrap((J + 1)), IvI, Vmap, PAcc, AAcc);
                false ->
                    Pnm = xa_air_v_param_name(al_car(Ps)),
                    Vnm = ("_r19vp_" ++ Pnm),
                    Ia = al_car(InArgs),
                    Iva = maps:get(xa_air_v_op_arg1(Ia), Vmap, nil),
                    xa_air_r19ve_hin_vparams(
                        al_cdr(Ps),
                        al_cdr(InArgs),
                        al_wrap((J + 1)),
                        IvI,
                        al_put(Vmap, Pnm, [var, Vnm]),
                        al_cons([Vnm, [vec, "f64", 4]], PAcc),
                        al_cons(Iva, AAcc)
                    )
            end
    end.

% local
% -spec xa_air_r19ve_latch_vargs(any(), integer(), integer(), any(), any()) -> any().
xa_air_r19ve_latch_vargs(OrigArgs, J, IvI, Vmap, Acc) ->
    case (OrigArgs =:= nil orelse OrigArgs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            case (J =:= IvI) of
                true -> xa_air_r19ve_latch_vargs(al_cdr(OrigArgs), al_wrap((J + 1)), IvI, Vmap, Acc);
                false ->
                    xa_air_r19ve_latch_vargs(
                        al_cdr(OrigArgs),
                        al_wrap((J + 1)),
                        IvI,
                        Vmap,
                        al_cons(al_car(xa_air_opt_subst_ops([al_car(OrigArgs)], Vmap, nil)), Acc)
                    )
            end
    end.

% local
% -spec xa_air_r19ve_clone_p_ps(any(), string(), any(), any()) -> any().
xa_air_r19ve_clone_p_ps(Ps, Sfx, Sm, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Acc), Sm);
        false ->
            P = al_car(Ps),
            Nm = xa_air_v_param_name(P),
            Nnm = (Sfx ++ Nm),
            Ty = xa_air_v_param_type(P),
            Fs = xa_air_v_param_facts(P),
            Np = case (Fs =:= nil orelse Fs =:= []) of
                true -> [Nnm, Ty];
                false -> [Nnm, Ty, Fs]
            end,
            xa_air_r19ve_clone_p_ps(al_cdr(Ps), Sfx, al_put(Sm, Nm, [var, Nnm]), al_cons(Np, Acc))
    end.

% local
% -spec xa_air_r19ve_clone_p_maps(any(), list(), string(), any(), any()) -> any().
xa_air_r19ve_clone_p_maps(PBlks, Blks, Sfx, Vren, Bren) ->
    case (PBlks =:= nil orelse PBlks =:= []) of
        true -> al_cons(Vren, Bren);
        false ->
            Blk = al_at(Blks, al_car(PBlks)),
            Bnm = al_str(xa_air_blk_name(Blk)),
            Iv = xa_air_blk_insts(Blk),
            V1 = xa_air_r19ve_clone_p_iv_m(Iv, 0, al_len(Iv), Sfx, Vren),
            xa_air_r19ve_clone_p_maps(al_cdr(PBlks), Blks, Sfx, V1, al_put(Bren, Bnm, (Sfx ++ Bnm)))
    end.

% local
% -spec xa_air_r19ve_clone_p_iv_m(list(), integer(), integer(), string(), any()) -> any().
xa_air_r19ve_clone_p_iv_m(Iv, I, N, Sfx, Vren) ->
    case (I >= N) of
        true -> Vren;
        false ->
            Dnm = xa_air_v_dst_name(al_car(xa_air_inst_dsts(al_at(Iv, I)))),
            xa_air_r19ve_clone_p_iv_m(Iv, al_wrap((I + 1)), N, Sfx, al_put(Vren, Dnm, [var, (Sfx ++ Dnm)]))
    end.

% local
% -spec xa_air_r19ve_clone_p_blk(integer(), integer(), list(), string(), string(), any(), any(), any(), integer(), any(), any(), any(), string(), string()) -> any().
xa_air_r19ve_clone_p_blk(Pb, PostB, Blks, Hnm, Xnm, XValP, DefM, InvM, J, PEntryPs, Vren, Bren, NextTgt, VtosNm) ->
    Blk = al_at(Blks, Pb),
    Bnm = al_str(xa_air_blk_name(Blk)),
    Iv = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    Top = al_str(xa_air_term_op(Tm)),
    Tas = xa_air_term_args(Tm),
    Niv = xa_air_opt_bw_ren_insts(Iv, 0, Vren, Bren, nil),
    Ntm = case ((Top =:= "jump") andalso (al_str(xa_air_v_op_arg1(al_car(Tas))) =:= Hnm)) of
        true ->
            Oas = xa_air_v_op_arg2(al_car(Tas)),
            IsStep = (xa_air_r19ve_next_x_step(al_car(Oas), Xnm, XValP, DefM, InvM) > 0),
            Ras = xa_air_opt_subst_ops(Oas, Vren, nil),
            case al_truthy(IsStep) of
                true ->
                    xa_air_mk_term(
                        "jump",
                        [
                            [
                                'blk-ref',
                                NextTgt,
                                case (J < 3) of
                                    true -> al_cdr(Ras);
                                    false -> Ras
                                end
                            ]
                        ],
                        xa_air_term_src(Tm),
                        nil
                    );
                false -> xa_air_mk_term("jump", [['blk-ref', VtosNm, Ras]], xa_air_term_src(Tm), nil)
            end;
        false -> xa_air_opt_bw_ren_term(Tm, Vren, Bren, "", nil)
    end,
    xa_air_mk_blk(
        -1,
        maps:get(Bnm, Bren, nil),
        case (Pb =:= PostB) of
            true -> PEntryPs;
            false -> nil
        end,
        Niv,
        Ntm,
        nil
    ).

% local
% -spec xa_air_r19ve_clone_p_lane(any(), integer(), list(), string(), string(), any(), any(), any(), integer(), any(), any(), any(), string(), string(), any()) -> any().
xa_air_r19ve_clone_p_lane(PBlks, PostB, Blks, Hnm, Xnm, XValP, DefM, InvM, J, PEntryPs, Vren, Bren, NextTgt, VtosNm, Acc) ->
    case (PBlks =:= nil orelse PBlks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_r19ve_clone_p_lane(
                al_cdr(PBlks),
                PostB,
                Blks,
                Hnm,
                Xnm,
                XValP,
                DefM,
                InvM,
                J,
                PEntryPs,
                Vren,
                Bren,
                NextTgt,
                VtosNm,
                al_cons(xa_air_r19ve_clone_p_blk(
                    al_car(PBlks),
                    PostB,
                    Blks,
                    Hnm,
                    Xnm,
                    XValP,
                    DefM,
                    InvM,
                    J,
                    PEntryPs,
                    Vren,
                    Bren,
                    NextTgt,
                    VtosNm
                ), Acc)
            )
    end.

% local
% -spec xa_air_r19ve_emit_lane_res(integer(), string(), string(), any(), any(), any()) -> any().
xa_air_r19ve_emit_lane_res(J, Mfin, RTy, CEsc, CLim, Acc) ->
    Sn = ("_r19m_s" ++ al_str(J)),
    An = ("_r19m_a" ++ al_str(J)),
    Cn = ("_r19m_c" ++ al_str(J)),
    Rn = ("_r19m_r" ++ al_str(J)),
    I0 = case (J =:= 0) of
        true -> nil;
        false -> xa_air_mk_inst([[Sn, "i64"]], "l.shr", [[var, Mfin], ['imm-i', J]], nil, nil, nil)
    end,
    A0 = case (J =:= 0) of
        true -> [var, Mfin];
        false -> [var, Sn]
    end,
    I1 = xa_air_mk_inst([[An, "i64"]], "l.and", [A0, ['imm-i', 1]], nil, nil, nil),
    I2 = xa_air_mk_inst([[Cn, "b1"]], "l.ne", [[var, An], ['imm-i', 0]], nil, nil, nil),
    I3 = xa_air_mk_inst([[Rn, RTy]], "l.select", [[var, Cn], CEsc, CLim], nil, nil, nil),
    A1 = case (I0 =:= nil orelse I0 =:= []) of
        true -> Acc;
        false -> al_cons(I0, Acc)
    end,
    [Rn | [I3 | [I2 | al_cons(I1, A1)]]].

% local
xa_air_r19ve_strset(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xa_air_r19ve_strset(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

% local
% -spec xa_air_r19ve_build_pl(integer(), any(), integer(), list(), string(), string(), string(), string(), any(), any(), any(), any(), string(), string(), string(), string(), string()) -> any().
xa_air_r19ve_build_pl(J, PBlks, PostB, Blks, Hnm, Xnm, P0Nm, PRnm, StPs, XValP, DefM, InvM, XjNm, XjVnm, RjNm, NextTgt, VtosNm) ->
    Sfx = ("_r19p" ++ al_str(J) ++ "_"),
    Pr = xa_air_r19ve_clone_p_ps(StPs, Sfx, #{}, nil),
    V0 = al_put(al_put(al_put(al_cdr(Pr), Xnm, [var, XjNm]), P0Nm, [var, XjVnm]), PRnm, [var, RjNm]),
    Ms = xa_air_r19ve_clone_p_maps(PBlks, Blks, Sfx, V0, #{}),
    xa_air_r19ve_clone_p_lane(
        PBlks,
        PostB,
        Blks,
        Hnm,
        Xnm,
        XValP,
        DefM,
        InvM,
        J,
        al_car(Pr),
        al_car(Ms),
        al_cdr(Ms),
        NextTgt,
        VtosNm,
        nil
    ).

% local
% -spec xa_air_r19ve_emit_pre(list(), any()) -> any().
xa_air_r19ve_emit_pre(Blks, M) ->
    PreB = al_nth(0, M),
    HOut = al_nth(1, M),
    SeedB = al_nth(2, M),
    InPre = al_nth(3, M),
    LimV = al_nth(13, M),
    Step = al_nth(14, M),
    InvF64s = al_nth(23, M),
    TntM = al_nth(24, M),
    BPre = al_at(Blks, PreB),
    BHout = al_at(Blks, HOut),
    BSeed = al_at(Blks, SeedB),
    Siv = xa_air_blk_insts(BSeed),
    Sn = al_len(Siv),
    PreRef = al_car(xa_air_term_args(xa_air_blk_term(BPre))),
    InitArgs = xa_air_v_op_arg2(PreRef),
    IpIv = case (InPre >= 0) of
        true -> xa_air_blk_insts(al_at(Blks, InPre));
        false -> nil
    end,
    Need1 = case (IpIv =:= nil orelse IpIv =:= []) of
        true -> xa_air_r19ve_strset(InvF64s, #{});
        false -> xa_air_r19ve_need_closure(IpIv, al_wrap((al_len(IpIv) - 1)), #{}, xa_air_r19ve_strset(InvF64s, #{}))
    end,
    Need0 = xa_air_r19ve_need_closure(Siv, al_wrap((Sn - 1)), TntM, Need1),
    C0 = xa_air_r19ve_collect_consts(Siv, 0, Sn, TntM, Need0, #{}, nil),
    C1 = case (IpIv =:= nil orelse IpIv =:= []) of
        true -> C0;
        false -> xa_air_r19ve_collect_consts(IpIv, 0, al_len(IpIv), #{}, Need0, al_cdr(C0), al_car(C0))
    end,
    Bc = xa_air_r19ve_bcast_invs(InvF64s, al_cdr(C1), #{}, al_car(C1)),
    Step4 = al_wrap((4 * Step)),
    VpreIv = xa_air_list_to_vec(lists:reverse(al_cons(xa_air_mk_inst([["_r19v_lim", "i64"]], "l.sub", [[var, LimV], ['imm-i', Step4]], nil, nil, nil), al_car(Bc)))),
    BVpre = xa_air_mk_blk(
        -1,
        "_r19v_pre",
        nil,
        VpreIv,
        xa_air_mk_term("jump", [['blk-ref', "_r19v_hdr", InitArgs]], nil, nil),
        nil
    ),
    BSel = xa_air_mk_blk(
        -1,
        "_r19v_sel",
        nil,
        al_vec([xa_air_mk_inst([["_r19v_hx", "b1"]], "l.cpu.has", [['imm-sym', "avx2-fma"]], nil, nil, nil)]),
        xa_air_mk_term("br", [[var, "_r19v_hx"], ['blk-ref', "_r19v_grd", nil], PreRef], nil, nil),
        ["lv-avx2"]
    ),
    BVgrd = xa_air_mk_blk(
        -1,
        "_r19v_grd",
        nil,
        al_vec([xa_air_mk_inst([["_r19v_gv", "b1"]], "l.ge", [[var, LimV], ['imm-i', Step4]], nil, nil, nil)]),
        xa_air_mk_term("br", [[var, "_r19v_gv"], ['blk-ref', "_r19v_pre", nil], PreRef], nil, nil),
        nil
    ),
    BPre1 = xa_air_mk_blk(
        PreB,
        xa_air_blk_name(BPre),
        xa_air_blk_params(BPre),
        xa_air_blk_insts(BPre),
        xa_air_mk_term("jump", [['blk-ref', "_r19v_sel", nil]], xa_air_term_src(xa_air_blk_term(BPre)), nil),
        xa_air_blk_attrs(BPre)
    ),
    [BPre1, BSel, BVgrd, BVpre, al_cdr(C1), al_cdr(Bc), BHout].

%% Emit the complete `lv-avx2` 4-wide lockstep vectorized function from verified match record `m`.
% local
% -spec xa_air_r19ve_emit(any(), list(), integer(), any()) -> any().
xa_air_r19ve_emit(Fn, Blks, Nb, M) ->
    Ep = xa_air_r19ve_emit_pre(Blks, M),
    BPre1 = al_nth(0, Ep),
    BSel = al_nth(1, Ep),
    BVgrd = al_nth(2, Ep),
    BVpre = al_nth(3, Ep),
    Csm = al_nth(4, Ep),
    Bmap = al_nth(5, Ep),
    BHout = al_nth(6, Ep),
    PreB = al_nth(0, M),
    SeedB = al_nth(2, M),
    InPre = al_nth(3, M),
    HIn = al_nth(4, M),
    InBody = al_nth(5, M),
    InLatch = al_nth(6, M),
    LimEx = al_nth(7, M),
    EscEx = al_nth(8, M),
    PostB = al_nth(9, M),
    PBlks = al_nth(10, M),
    Xnm = al_nth(11, M),
    XValP = al_nth(12, M),
    Step = al_nth(14, M),
    IvI = al_nth(15, M),
    Iv0 = al_nth(16, M),
    IvLim = al_nth(17, M),
    IvStep = al_nth(18, M),
    CmpOp = al_nth(19, M),
    CmpL = al_nth(20, M),
    CmpR = al_nth(21, M),
    SdV = al_nth(22, M),
    TntM = al_nth(24, M),
    DefM = al_nth(25, M),
    InvM = al_nth(26, M),
    BSeed = al_at(Blks, SeedB),
    BHin = al_at(Blks, HIn),
    BIb = al_at(Blks, InBody),
    BIl = al_at(Blks, InLatch),
    BPost = al_at(Blks, PostB),
    Hnm = al_str(xa_air_blk_name(BHout)),
    PsOut = xa_air_blk_params(BHout),
    P0Nm = xa_air_v_param_name(al_car(PsOut)),
    VhPr = xa_air_r19ve_clone_p_ps(PsOut, "_r19vh_", #{}, nil),
    VhPs = al_car(VhPr),
    VhP0 = xa_air_v_param_name(al_car(VhPs)),
    VhPvars = xa_air_r16a4_pvars(VhPs, nil),
    Vl0Nm = case al_truthy(XValP) of
        true -> "_r19vh_l0";
        false -> VhP0
    end,
    VhIv = case al_truthy(XValP) of
        true ->
            al_vec([
                xa_air_mk_inst([[Vl0Nm, "i64"]], "l.val.bits", [[var, VhP0]], nil, nil, nil),
                xa_air_mk_inst([["_r19vh_ok", "b1"]], "l.le", [[var, Vl0Nm], [var, "_r19v_lim"]], nil, nil, nil)
            ]);
        false -> al_vec([xa_air_mk_inst([["_r19vh_ok", "b1"]], "l.le", [[var, Vl0Nm], [var, "_r19v_lim"]], nil, nil, nil)])
    end,
    BVh = xa_air_mk_blk(
        -1,
        "_r19v_hdr",
        VhPs,
        VhIv,
        xa_air_mk_term(
            "br",
            [[var, "_r19vh_ok"], ['blk-ref', "_r19v_bdy", nil], ['blk-ref', "_r19v_tos", VhPvars]],
            nil,
            nil
        ),
        ["loop-header"]
    ),
    VtPr = xa_air_r19ve_clone_p_ps(PsOut, "_r19vt_", #{}, nil),
    BVtos = xa_air_mk_blk(
        -1,
        "_r19v_tos",
        al_car(VtPr),
        al_vec([xa_air_mk_inst(nil, "v.zeroupper", nil, nil, nil, nil)]),
        xa_air_mk_term("jump", [['blk-ref', Hnm, xa_air_r16a4_pvars(al_car(VtPr), nil)]], nil, nil),
        nil
    ),
    Xi1 = xa_air_mk_inst([["_r19v_x1", "i64"]], "l.add", [[var, Vl0Nm], ['imm-i', Step]], nil, nil, nil),
    Xi2 = xa_air_mk_inst(
        [["_r19v_x2", "i64"]],
        "l.add",
        [[var, Vl0Nm], ['imm-i', al_wrap((2 * Step))]],
        nil,
        nil,
        nil
    ),
    Xi3 = xa_air_mk_inst(
        [["_r19v_x3", "i64"]],
        "l.add",
        [[var, Vl0Nm], ['imm-i', al_wrap((3 * Step))]],
        nil,
        nil,
        nil
    ),
    Siv = xa_air_blk_insts(BSeed),
    Sn = al_len(Siv),
    Sd0 = xa_air_r19ve_clone_seed(Siv, 0, Sn, "0", TntM, al_put(Csm, Xnm, [var, Vl0Nm]), nil),
    Sd1 = xa_air_r19ve_clone_seed(Siv, 0, Sn, "1", TntM, al_put(Csm, Xnm, [var, "_r19v_x1"]), nil),
    Sd2 = xa_air_r19ve_clone_seed(Siv, 0, Sn, "2", TntM, al_put(Csm, Xnm, [var, "_r19v_x2"]), nil),
    Sd3 = xa_air_r19ve_clone_seed(Siv, 0, Sn, "3", TntM, al_put(Csm, Xnm, [var, "_r19v_x3"]), nil),
    V2 = [vec, "f64", 2],
    V4 = [vec, "f64", 4],
    PkIs = [
        xa_air_mk_inst(
            [["_r19v_plo", V2]],
            "v.pack",
            [['imm-type', V2], maps:get(SdV, al_cdr(Sd0), nil), maps:get(SdV, al_cdr(Sd1), nil)],
            nil,
            nil,
            nil
        ),
        xa_air_mk_inst(
            [["_r19v_phi", V2]],
            "v.pack",
            [['imm-type', V2], maps:get(SdV, al_cdr(Sd2), nil), maps:get(SdV, al_cdr(Sd3), nil)],
            nil,
            nil,
            nil
        ),
        xa_air_mk_inst(
            [["_r19v_sd", V4]],
            "v.pack",
            [['imm-type', V4], [var, "_r19v_plo"], [var, "_r19v_phi"]],
            nil,
            nil,
            nil
        )
    ],
    InPreBlk = case (InPre >= 0) of
        true -> al_at(Blks, InPre);
        false -> BSeed
    end,
    HinInitArgs = xa_air_v_op_arg2(al_car(xa_air_term_args(xa_air_blk_term(InPreBlk)))),
    VpR = xa_air_r19ve_hin_vparams(
        xa_air_blk_params(BHin),
        HinInitArgs,
        0,
        IvI,
        al_put(Bmap, SdV, [var, "_r19v_sd"]),
        nil,
        nil
    ),
    VbIs = xa_append_fast(
        [Xi1, Xi2, Xi3],
        xa_append_fast(
            al_car(Sd0),
            xa_append_fast(al_car(Sd1), xa_append_fast(al_car(Sd2), xa_append_fast(al_car(Sd3), PkIs)))
        )
    ),
    BVb = xa_air_mk_blk(
        -1,
        "_r19v_bdy",
        nil,
        xa_air_list_to_vec(VbIs),
        xa_air_mk_term(
            "jump",
            [['blk-ref', "_r19v_inh", xa_append_fast(al_nth(2, VpR), [['imm-i', Iv0], ['imm-i', 0]])]],
            nil,
            nil
        ),
        nil
    ),
    VinhPs = xa_append_fast(al_nth(0, VpR), [["_r19v_iv", "i64"], ["_r19v_mk", "i64"]]),
    BVinh = xa_air_mk_blk(
        -1,
        "_r19v_inh",
        VinhPs,
        al_vec([xa_air_mk_inst([["_r19v_ic", "b1"]], "l.ge", [[var, "_r19v_iv"], ['imm-i', IvLim]], nil, nil, nil)]),
        xa_air_mk_term(
            "br",
            [[var, "_r19v_ic"], ['blk-ref', "_r19v_ind", [[var, "_r19v_mk"]]], ['blk-ref', "_r19v_inb", nil]],
            nil,
            nil
        ),
        ["loop-header"]
    ),
    IbIv = xa_air_blk_insts(BIb),
    IbN = al_wrap((al_len(IbIv) - 1)),
    Vbr = xa_air_r19ve_vec_body(IbIv, 0, IbN, al_nth(1, VpR), nil),
    Vm2 = al_cdr(Vbr),
    VlOp = al_car(xa_air_opt_subst_ops([CmpL], Vm2, nil)),
    VrOp = al_car(xa_air_opt_subst_ops([CmpR], Vm2, nil)),
    CmpAs = case (CmpOp =:= "ogt") of
        true -> [VlOp, VrOp];
        false -> [VrOp, VlOp]
    end,
    TailIs = [
        xa_air_mk_inst([["_r19v_gt", V4]], "v.cmpgt", CmpAs, nil, nil, nil),
        xa_air_mk_inst(
            [["_r19v_cm", "i64"]],
            "v.movemask",
            [['imm-type', V4], [var, "_r19v_gt"]],
            nil,
            nil,
            nil
        ),
        xa_air_mk_inst([["_r19v_am", "i64"]], "l.or", [[var, "_r19v_mk"], [var, "_r19v_cm"]], nil, nil, nil),
        xa_air_mk_inst([["_r19v_a15", "b1"]], "l.eq", [[var, "_r19v_am"], ['imm-i', 15]], nil, nil, nil)
    ],
    BVinb = xa_air_mk_blk(
        -1,
        "_r19v_inb",
        nil,
        xa_air_list_to_vec(xa_append_fast(al_car(Vbr), TailIs)),
        xa_air_mk_term(
            "br",
            [[var, "_r19v_a15"], ['blk-ref', "_r19v_ind", [[var, "_r19v_am"]]], ['blk-ref', "_r19v_inl", nil]],
            nil,
            nil
        ),
        nil
    ),
    IlArgs = xa_air_v_op_arg2(al_car(xa_air_term_args(xa_air_blk_term(BIl)))),
    BVinl = xa_air_mk_blk(
        -1,
        "_r19v_inl",
        nil,
        al_vec([
            xa_air_mk_inst(
                [["_r19v_iv1", "i64"]],
                "l.add",
                [[var, "_r19v_iv"], ['imm-i', IvStep]],
                nil,
                nil,
                nil
            )
        ]),
        xa_air_mk_term(
            "jump",
            [
                [
                    'blk-ref',
                    "_r19v_inh",
                    xa_append_fast(
                        xa_air_r19ve_latch_vargs(IlArgs, 0, IvI, Vm2, nil),
                        [[var, "_r19v_iv1"], [var, "_r19v_am"]]
                    )
                ]
            ],
            nil,
            nil
        ),
        nil
    ),
    PParam = al_car(xa_air_blk_params(BPost)),
    PRnm = xa_air_v_param_name(PParam),
    PRty = al_str(xa_air_v_param_type(PParam)),
    CeI = al_car(EscEx),
    ClI = al_car(LimEx),
    CeOp = case (CeI =:= nil orelse CeI =:= []) of
        true -> al_cdr(EscEx);
        false -> [var, "_r19v_ce"]
    end,
    ClOp = case (ClI =:= nil orelse ClI =:= []) of
        true -> al_cdr(LimEx);
        false -> [var, "_r19v_cl"]
    end,
    Di0 = begin
        A0 = case (CeI =:= nil orelse CeI =:= []) of
            true -> nil;
            false ->
                [
                    xa_air_mk_inst(
                        [["_r19v_ce", PRty]],
                        "h.const",
                        xa_air_inst_args(CeI),
                        xa_air_inst_facts(CeI),
                        nil,
                        nil
                    )
                ]
        end,
        A1 = case (ClI =:= nil orelse ClI =:= []) of
            true -> A0;
            false ->
                al_cons(xa_air_mk_inst(
    [["_r19v_cl", PRty]],
    "h.const",
    xa_air_inst_args(ClI),
    xa_air_inst_facts(ClI),
    nil,
    nil
), A0)
        end,
        case al_truthy(XValP) of
            true ->
                [xa_air_mk_inst(
    [["_r19v_x3v", "val"]],
    "l.fix.word",
    [[var, "_r19v_x3"]],
    nil,
    nil,
    [["tag0", true]]
) | [xa_air_mk_inst(
    [["_r19v_x2v", "val"]],
    "l.fix.word",
    [[var, "_r19v_x2"]],
    nil,
    nil,
    [["tag0", true]]
) | al_cons(xa_air_mk_inst(
    [["_r19v_x1v", "val"]],
    "l.fix.word",
    [[var, "_r19v_x1"]],
    nil,
    nil,
    [["tag0", true]]
), A1)]];
            false -> A1
        end
    end,
    Lr0 = xa_air_r19ve_emit_lane_res(0, "_r19v_mf", PRty, CeOp, ClOp, Di0),
    Lr1 = xa_air_r19ve_emit_lane_res(1, "_r19v_mf", PRty, CeOp, ClOp, al_cdr(Lr0)),
    Lr2 = xa_air_r19ve_emit_lane_res(2, "_r19v_mf", PRty, CeOp, ClOp, al_cdr(Lr1)),
    Lr3 = xa_air_r19ve_emit_lane_res(3, "_r19v_mf", PRty, CeOp, ClOp, al_cdr(Lr2)),
    PostNm = al_str(xa_air_blk_name(BPost)),
    BVind = xa_air_mk_blk(
        -1,
        "_r19v_ind",
        [["_r19v_mf", "i64"]],
        xa_air_list_to_vec(lists:reverse(al_cdr(Lr3))),
        xa_air_mk_term("jump", [['blk-ref', ("_r19p0_" ++ PostNm), al_cdr(VhPvars)]], nil, nil),
        nil
    ),
    P0Blks = xa_air_r19ve_build_pl(
        0,
        PBlks,
        PostB,
        Blks,
        Hnm,
        Xnm,
        P0Nm,
        PRnm,
        al_cdr(PsOut),
        XValP,
        DefM,
        InvM,
        Vl0Nm,
        VhP0,
        al_car(Lr0),
        ("_r19p1_" ++ PostNm),
        "_r19v_tos"
    ),
    P1Blks = xa_air_r19ve_build_pl(
        1,
        PBlks,
        PostB,
        Blks,
        Hnm,
        Xnm,
        P0Nm,
        PRnm,
        al_cdr(PsOut),
        XValP,
        DefM,
        InvM,
        "_r19v_x1",
        case al_truthy(XValP) of
            true -> "_r19v_x1v";
            false -> "_r19v_x1"
        end,
        al_car(Lr1),
        ("_r19p2_" ++ PostNm),
        "_r19v_tos"
    ),
    P2Blks = xa_air_r19ve_build_pl(
        2,
        PBlks,
        PostB,
        Blks,
        Hnm,
        Xnm,
        P0Nm,
        PRnm,
        al_cdr(PsOut),
        XValP,
        DefM,
        InvM,
        "_r19v_x2",
        case al_truthy(XValP) of
            true -> "_r19v_x2v";
            false -> "_r19v_x2"
        end,
        al_car(Lr2),
        ("_r19p3_" ++ PostNm),
        "_r19v_tos"
    ),
    P3Blks = xa_air_r19ve_build_pl(
        3,
        PBlks,
        PostB,
        Blks,
        Hnm,
        Xnm,
        P0Nm,
        PRnm,
        al_cdr(PsOut),
        XValP,
        DefM,
        InvM,
        "_r19v_x3",
        case al_truthy(XValP) of
            true -> "_r19v_x3v";
            false -> "_r19v_x3"
        end,
        al_car(Lr3),
        "_r19v_hdr",
        "_r19v_tos"
    ),
    Bv0 = xa_air_r2_apply_edits(Blks, 0, Nb, al_put(#{}, PreB, BPre1), nil),
    Extra = xa_append_fast(
        [BSel, BVgrd, BVpre, BVh, BVtos, BVb, BVinh, BVinb, BVinl, BVind],
        xa_append_fast(P0Blks, xa_append_fast(P1Blks, xa_append_fast(P2Blks, P3Blks)))
    ),
    Bv1 = xa_air_opt_licm_vec_append(Bv0, 0, al_len(Bv0), Extra, nil),
    xa_air_opt_lv_avx2_eff(xa_air_opt_rebuild_fn(Fn, Bv1)).

%% Structural matcher for R19-1 -> match list (27 elems) or nil.
% local
% -spec xa_air_r19ve_match(any(), list(), integer()) -> any().
xa_air_r19ve_match(Fn, Blks, Nb) ->
    Vt = xa_air_fn_valtbl(Fn),
    Bi = xa_air_fn_blkidx(Fn),
    Pri = xa_air_opt_blks_pri(Blks, Bi),
    PredsM = al_nth(0, Pri),
    DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
    B0 = al_at(Blks, 0),
    T0 = xa_air_blk_term(B0),
    case (not ((Nb >= 8) andalso
        (xa_list_len(al_nth(1, Pri)) =:= Nb) andalso
        (not (T0 =:= nil orelse T0 =:= [])) andalso
        (al_str(xa_air_term_op(T0)) =:= "jump") andalso
        al_null(xa_air_term_attrs(T0)) andalso
        (xa_list_len(xa_air_term_args(T0)) =:= 1) andalso
        (xa_air_v_op_tag(al_car(xa_air_term_args(T0))) =:= 'blk-ref'))) of
        true -> nil;
        false ->
            HOut = maps:get(al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(T0)))), Bi, nil),
            case ((HOut =:= nil orelse HOut =:= []) orelse (HOut =:= 0)) of
                true -> nil;
                false ->
                    BHout = al_at(Blks, HOut),
                    PsOut = xa_air_blk_params(BHout),
                    IvH = xa_air_blk_insts(BHout),
                    Th = xa_air_blk_term(BHout),
                    Kh = al_len(IvH),
                    InvM = xa_air_r19ve_blk_defset(B0, xa_air_r18al_pnames(xa_air_fn_params(Fn), #{})),
                    case (not (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(BHout), "loop-header")) andalso
                        (is_list(PsOut) andalso PsOut =/= []) andalso
                        al_pairp(al_cdr(PsOut)) andalso
                        (not (Th =:= nil orelse Th =:= [])) andalso
                        (al_str(xa_air_term_op(Th)) =:= "br") andalso
                        al_null(xa_air_term_attrs(Th)) andalso
                        (xa_list_len(xa_air_term_args(Th)) =:= 3) andalso
                        ((Kh =:= 1) orelse (Kh =:= 2)))) of
                        true -> nil;
                        false ->
                            P0Nm = xa_air_v_param_name(al_car(PsOut)),
                            P0Ty = al_str(xa_air_v_param_type(al_car(PsOut))),
                            XValP = ((Kh =:= 2) andalso
                                (P0Ty =:= "val") andalso
                                (al_str(xa_air_inst_op(al_at(IvH, 0))) =:= "l.val.bits") andalso
                                (xa_air_v_op_tag(al_car(xa_air_inst_args(al_at(IvH, 0)))) =:= var) andalso
                                (xa_air_v_op_arg1(al_car(xa_air_inst_args(al_at(IvH, 0)))) =:= P0Nm)),
                            Xnm = case al_truthy(XValP) of
                                true -> xa_air_v_dst_name(al_car(xa_air_inst_dsts(al_at(IvH, 0))));
                                false -> case ((Kh =:= 1) andalso (P0Ty =:= "i64")) of
                                    true -> P0Nm;
                                    false -> ""
                                end
                            end,
                            Ci = al_at(IvH, al_wrap((Kh - 1))),
                            Cas = xa_air_inst_args(Ci),
                            Thas = xa_air_term_args(Th),
                            SeedRef = al_nth(2, Thas),
                            ExitRef = al_nth(1, Thas),
                            case (not ((al_len(Xnm) > 0) andalso
                                (al_str(xa_air_inst_op(Ci)) =:= "l.ge") andalso
                                (xa_list_len(Cas) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, Cas)) =:= Xnm) andalso
                                (xa_air_v_op_tag(al_nth(1, Cas)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_nth(1, Cas)), InvM) andalso
                                (xa_air_v_op_tag(al_nth(0, Thas)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, Thas)) =:= xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ci)))) andalso
                                al_null(xa_air_v_op_arg2(ExitRef)) andalso
                                al_null(xa_air_v_op_arg2(SeedRef)))) of
                                true -> nil;
                                false ->
                                    xa_air_r19ve_match_inner(
                                        Fn,
                                        Blks,
                                        Nb,
                                        Vt,
                                        Bi,
                                        PredsM,
                                        DefM,
                                        InvM,
                                        HOut,
                                        maps:get(al_str(xa_air_v_op_arg1(SeedRef)), Bi, nil),
                                        Xnm,
                                        XValP,
                                        xa_air_v_op_arg1(al_nth(1, Cas))
                                    )
                            end
                    end
            end
    end.

% local
% -spec xa_air_r19ve_match_inner(any(), list(), integer(), any(), any(), any(), any(), any(), integer(), any(), string(), any(), string()) -> any().
xa_air_r19ve_match_inner(Fn, Blks, Nb, Vt, Bi, PredsM, DefM, InvM, HOut, SeedB, Xnm, XValP, LimV) ->
    case ((SeedB =:= nil orelse SeedB =:= []) orelse
        (not (xa_list_len(maps:get(SeedB, PredsM, nil)) =:= 1))) of
        true -> nil;
        false ->
            BSeed = al_at(Blks, SeedB),
            Siv = xa_air_blk_insts(BSeed),
            Ts = xa_air_blk_term(BSeed),
            case (not (al_null(xa_air_blk_params(BSeed)) andalso
                al_truthy(xa_air_r19ve_iv_ok_p(Siv, 0, al_len(Siv), seed)) andalso
                (not (Ts =:= nil orelse Ts =:= [])) andalso
                (al_str(xa_air_term_op(Ts)) =:= "jump") andalso
                al_null(xa_air_term_attrs(Ts)))) of
                true -> nil;
                false ->
                    TntM = xa_air_r19ve_seed_taint(Siv, 0, al_len(Siv), Xnm, InvM, #{}, #{}),
                    Nxt0 = maps:get(al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Ts)))), Bi, nil),
                    IsHin0 = case (not (Nxt0 =:= nil orelse Nxt0 =:= [])) of
                        true ->
                            xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blks, Nxt0)), "loop-header");
                        false -> nil
                    end,
                    InPre = case al_truthy(IsHin0) of
                        true -> -1;
                        false ->
                            case ((not (Nxt0 =:= nil orelse Nxt0 =:= [])) andalso
                                (xa_list_len(maps:get(Nxt0, PredsM, nil)) =:= 1)) of
                                true -> Nxt0;
                                false -> -1
                            end
                    end,
                    HIn = case al_truthy(IsHin0) of
                        true -> Nxt0;
                        false -> case (InPre >= 0) of
                            true -> Tp = xa_air_blk_term(al_at(Blks, InPre)),
                            case ((not (Tp =:= nil orelse Tp =:= [])) andalso
                                (al_str(xa_air_term_op(Tp)) =:= "jump") andalso
                                al_null(xa_air_term_attrs(Tp)) andalso
                                al_truthy(xa_air_r19ve_iv_ok_p(
                                    xa_air_blk_insts(al_at(Blks, InPre)),
                                    0,
                                    al_len(xa_air_blk_insts(al_at(Blks, InPre))),
                                    seed
                                ))) of
                                true -> maps:get(al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Tp)))), Bi, nil);
                                false -> nil
                            end;
                            false -> nil
                        end
                    end,
                    case ((TntM =:= nil orelse TntM =:= []) orelse
                        (HIn =:= nil orelse HIn =:= []) orelse
                        (not (xa_list_len(maps:get(HIn, PredsM, nil)) =:= 2))) of
                        true -> nil;
                        false ->
                            BHin = al_at(Blks, HIn),
                            Hps = xa_air_blk_params(BHin),
                            Hiv = xa_air_blk_insts(BHin),
                            Th = xa_air_blk_term(BHin),
                            IvI = xa_air_r19ve_hin_iv_idx(Hps, 0, -1),
                            InPreBlk = case (InPre >= 0) of
                                true -> al_at(Blks, InPre);
                                false -> BSeed
                            end,
                            HInits = xa_air_v_op_arg2(al_car(xa_air_term_args(xa_air_blk_term(InPreBlk)))),
                            Iv0Op = case ((IvI >= 0) andalso (xa_list_len(HInits) =:= xa_list_len(Hps))) of
                                true -> al_nth(IvI, HInits);
                                false -> nil
                            end,
                            case (not (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(BHin), "loop-header")) andalso
                                (IvI >= 0) andalso
                                (xa_list_len(Hps) >= 2) andalso
                                (xa_list_len(Hps) =< 7) andalso
                                (not (Iv0Op =:= nil orelse Iv0Op =:= [])) andalso
                                (xa_air_v_op_tag(Iv0Op) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Iv0Op))) andalso
                                (al_len(Hiv) =:= 1) andalso
                                (al_str(xa_air_inst_op(al_at(Hiv, 0))) =:= "l.ge") andalso
                                (not (Th =:= nil orelse Th =:= [])) andalso
                                (al_str(xa_air_term_op(Th)) =:= "br") andalso
                                al_null(xa_air_term_attrs(Th)))) of
                                true -> nil;
                                false ->
                                    IvNm = xa_air_v_param_name(al_nth(IvI, Hps)),
                                    Iv0 = xa_air_v_op_arg1(Iv0Op),
                                    Hcas = xa_air_inst_args(al_at(Hiv, 0)),
                                    Htas = xa_air_term_args(Th),
                                    LimExB = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Htas))), Bi, nil),
                                    InBody = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Htas))), Bi, nil),
                                    case (not ((xa_air_v_op_tag(al_nth(0, Hcas)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Hcas)) =:= IvNm) andalso
                                        (xa_air_v_op_tag(al_nth(1, Hcas)) =:= 'imm-i') andalso
                                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Hcas)))) andalso
                                        (xa_air_v_op_arg1(al_nth(1, Hcas)) > Iv0) andalso
                                        (xa_air_v_op_tag(al_nth(0, Htas)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Htas)) =:= xa_air_v_dst_name(al_car(xa_air_inst_dsts(al_at(Hiv, 0))))) andalso
                                        (not (LimExB =:= nil orelse LimExB =:= [])) andalso
                                        (not (InBody =:= nil orelse InBody =:= [])) andalso
                                        (xa_list_len(maps:get(LimExB, PredsM, nil)) =:= 1) andalso
                                        (xa_list_len(maps:get(InBody, PredsM, nil)) =:= 1))) of
                                        true -> nil;
                                        false ->
                                            xa_air_r19ve_match_body(
                                                Fn,
                                                Blks,
                                                Nb,
                                                Vt,
                                                Bi,
                                                PredsM,
                                                DefM,
                                                InvM,
                                                HOut,
                                                SeedB,
                                                InPre,
                                                HIn,
                                                LimExB,
                                                InBody,
                                                Xnm,
                                                XValP,
                                                LimV,
                                                IvI,
                                                IvNm,
                                                Iv0,
                                                xa_air_v_op_arg1(al_nth(1, Hcas)),
                                                HInits,
                                                TntM
                                            )
                                    end
                            end
                    end
            end
    end.

%% Verify every non-`iv` `h-in` init arg is a `'var` and every `in-pre` inst/init-arg avoids `in-pre`'s own params.
% local
% -spec xa_air_r19ve_all_vars_p(any()) -> boolean().
xa_air_r19ve_all_vars_p(Ops) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false -> case (xa_air_v_op_tag(al_car(Ops)) =:= var) of
            true -> xa_air_r19ve_all_vars_p(al_cdr(Ops));
            false -> nil
        end
    end.

%% Require every `l.bitcast` inside `in-body` to be strictly a constant `(l.bitcast (type f64) (i K))`
%% with ZERO variable operands (never lane-varying or referencing non-dominating scalar `H_in` params!).
% local
% -spec xa_air_r19ve_bitcast_imm_ok_p(list(), integer(), integer()) -> boolean().
xa_air_r19ve_bitcast_imm_ok_p(Iv, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "l.bitcast") andalso
                (not ((xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "f64") andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')))) of
                true -> nil;
                false -> xa_air_r19ve_bitcast_imm_ok_p(Iv, al_wrap((I + 1)), N)
            end
    end.

% local
% -spec xa_air_r19ve_inpre_clean_p(list(), integer(), any(), any(), any()) -> boolean().
xa_air_r19ve_inpre_clean_p(Blks, InPre, HInits, InvM, SeedUntM) ->
    IpBlk = case (InPre >= 0) of
        true -> al_at(Blks, InPre);
        false -> nil
    end,
    IpPs = case (IpBlk =:= nil orelse IpBlk =:= []) of
        true -> #{};
        false -> xa_air_r18al_pnames(xa_air_blk_params(IpBlk), #{})
    end,
    Iv = case (IpBlk =:= nil orelse IpBlk =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(IpBlk)
    end,
    case ((IpBlk =:= nil orelse IpBlk =:= []) orelse
        al_truthy(xa_air_r19ve_iv_no_forb_p(Iv, 0, al_len(Iv), IpPs))) of
        true ->
            case al_truthy(xa_air_r19ve_ops_no_forb_p(HInits, IpPs)) of
                true ->
                    case (IpBlk =:= nil orelse IpBlk =:= []) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_r19ve_unt_ops_ok_p(Iv, 0, al_len(Iv), InvM, SeedUntM)
                    end;
                false -> nil
            end;
        false -> nil
    end.

% local
% -spec xa_air_r19ve_unt_ops_ok_p(list(), integer(), integer(), any(), any()) -> boolean().
xa_air_r19ve_unt_ops_ok_p(Iv, I, N, InvM, LocM) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Dnm = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
            case al_truthy(xa_air_r19ve_ops_in_p(xa_air_inst_args(Ins), InvM, LocM, "")) of
                true -> xa_air_r19ve_unt_ops_ok_p(Iv, al_wrap((I + 1)), N, InvM, al_put(LocM, Dnm, true));
                false -> nil
            end
    end.

% local
% -spec xa_air_r19ve_unt_set(list(), integer(), integer(), any(), any()) -> any().
xa_air_r19ve_unt_set(Iv, I, N, TntM, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Dnm = xa_air_v_dst_name(al_car(xa_air_inst_dsts(al_at(Iv, I)))),
            xa_air_r19ve_unt_set(
                Iv,
                al_wrap((I + 1)),
                N,
                TntM,
                case maps:is_key(Dnm, TntM) of
                    true -> M;
                    false -> al_put(M, Dnm, true)
                end
            )
    end.

% local
% -spec xa_air_r19ve_match_body(any(), list(), integer(), any(), any(), any(), any(), any(), integer(), integer(), integer(), integer(), integer(), integer(), string(), any(), string(), integer(), string(), integer(), integer(), any(), any()) -> any().
xa_air_r19ve_match_body(Fn, Blks, Nb, Vt, Bi, PredsM, DefM, InvM, HOut, SeedB, InPre, HIn, LimExB, InBody, Xnm, XValP, LimV, IvI, IvNm, Iv0, IvLim, HInits, TntM) ->
    BIb = al_at(Blks, InBody),
    Ibv = xa_air_blk_insts(BIb),
    Ibk = al_len(Ibv),
    Tib = xa_air_blk_term(BIb),
    case (not (al_null(xa_air_blk_params(BIb)) andalso
        (Ibk >= 2) andalso
        (Ibk =< 24) andalso
        al_truthy(xa_air_r19ve_iv_ok_p(Ibv, 0, al_wrap((Ibk - 1)), in)) andalso
        al_truthy(xa_air_r19ve_bitcast_imm_ok_p(Ibv, 0, al_wrap((Ibk - 1)))) andalso
        (not (Tib =:= nil orelse Tib =:= [])) andalso
        (al_str(xa_air_term_op(Tib)) =:= "br") andalso
        al_null(xa_air_term_attrs(Tib)))) of
        true -> nil;
        false ->
            Fci = al_at(Ibv, al_wrap((Ibk - 1))),
            Fcas = xa_air_inst_args(Fci),
            FcOk = ((al_str(xa_air_inst_op(Fci)) =:= "l.fcmp") andalso
                (xa_list_len(Fcas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Fcas)) =:= 'imm-sym') andalso
                ((al_str(xa_air_v_op_arg1(al_nth(0, Fcas))) =:= "ogt") orelse
                    (al_str(xa_air_v_op_arg1(al_nth(0, Fcas))) =:= "olt")) andalso
                (xa_air_v_op_tag(al_nth(1, Fcas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, Fcas)) =:= var) andalso
                (al_str(xa_air_v_op_type(al_nth(1, Fcas), Vt)) =:= "f64") andalso
                (al_str(xa_air_v_op_type(al_nth(2, Fcas), Vt)) =:= "f64") andalso
                (xa_air_v_op_tag(al_nth(0, xa_air_term_args(Tib))) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, xa_air_term_args(Tib))) =:= xa_air_v_dst_name(al_car(xa_air_inst_dsts(Fci))))),
            EscExB = case al_truthy(FcOk) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, xa_air_term_args(Tib)))), Bi, nil);
                false -> nil
            end,
            InLatch = case al_truthy(FcOk) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(2, xa_air_term_args(Tib)))), Bi, nil);
                false -> nil
            end,
            case ((EscExB =:= nil orelse EscExB =:= []) orelse
                (InLatch =:= nil orelse InLatch =:= []) orelse
                (not (xa_list_len(maps:get(EscExB, PredsM, nil)) =:= 1)) orelse
                (not (xa_list_len(maps:get(InLatch, PredsM, nil)) =:= 1))) of
                true -> nil;
                false ->
                    BIl = al_at(Blks, InLatch),
                    Ilv = xa_air_blk_insts(BIl),
                    Til = xa_air_blk_term(BIl),
                    IlAs = case (al_null(xa_air_blk_params(BIl)) andalso
                        (al_len(Ilv) =:= 1) andalso
                        (not (Til =:= nil orelse Til =:= [])) andalso
                        (al_str(xa_air_term_op(Til)) =:= "jump") andalso
                        al_null(xa_air_term_attrs(Til)) andalso
                        (al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Til)))) =:= al_str(xa_air_blk_name(al_at(Blks, HIn))))) of
                        true -> xa_air_v_op_arg2(al_car(xa_air_term_args(Til)));
                        false -> nil
                    end,
                    IvStep = case (is_list(IlAs) andalso IlAs =/= []) of
                        true -> xa_air_r19ve_next_x_step(al_nth(IvI, IlAs), IvNm, nil, DefM, #{});
                        false -> -1
                    end,
                    TLex = xa_air_blk_term(al_at(Blks, LimExB)),
                    PostB = case ((not (TLex =:= nil orelse TLex =:= [])) andalso (al_str(xa_air_term_op(TLex)) =:= "jump")) of
                        true -> maps:get(al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(TLex)))), Bi, nil);
                        false -> nil
                    end,
                    PostNm = case (PostB =:= nil orelse PostB =:= []) of
                        true -> "";
                        false -> al_str(xa_air_blk_name(al_at(Blks, PostB)))
                    end,
                    LimEx = case (PostB =:= nil orelse PostB =:= []) of
                        true -> nil;
                        false -> xa_air_r19ve_const_exit(al_at(Blks, LimExB), PostNm)
                    end,
                    EscEx = case (PostB =:= nil orelse PostB =:= []) of
                        true -> nil;
                        false -> xa_air_r19ve_const_exit(al_at(Blks, EscExB), PostNm)
                    end,
                    case ((IvStep =< 0) orelse
                        (IvStep > 65536) orelse
                        (Iv0 < -1048576) orelse
                        (IvLim > 1048576) orelse
                        (LimEx =:= nil orelse LimEx =:= []) orelse
                        (EscEx =:= nil orelse EscEx =:= []) orelse
                        (not (xa_list_len(xa_air_blk_params(al_at(Blks, PostB))) =:= 1)) orelse
                        (not (xa_list_len(maps:get(PostB, PredsM, nil)) =:= 2))) of
                        true -> nil;
                        false ->
                            HinLoc = xa_air_r18al_pnames(xa_air_blk_params(al_at(Blks, HIn)), #{}),
                            IbLoc = xa_air_r19ve_iv_defset(Ibv, 0, al_wrap((Ibk - 1)), HinLoc),
                            SInits = xa_air_r19ve_drop_nth(HInits, 0, IvI, nil),
                            SLatch = xa_air_r19ve_drop_nth(IlAs, 0, IvI, nil),
                            SeedUnt = xa_air_r19ve_unt_set(
                                xa_air_blk_insts(al_at(Blks, SeedB)),
                                0,
                                al_len(xa_air_blk_insts(al_at(Blks, SeedB))),
                                TntM,
                                #{}
                            ),
                            E0 = case (al_truthy(xa_air_r19ve_all_vars_p(SInits)) andalso
                                al_truthy(xa_air_r19ve_all_vars_p(SLatch)) andalso
                                al_truthy(xa_air_r19ve_inpre_clean_p(Blks, InPre, SInits, InvM, SeedUnt))) of
                                true -> xa_air_r19ve_in_ext_iv(Ibv, 0, al_wrap((Ibk - 1)), HinLoc, TntM, Vt, nil, nil);
                                false -> nil
                            end,
                            E1 = case (E0 =:= nil orelse E0 =:= []) of
                                true -> nil;
                                false -> xa_air_r19ve_in_ext_ops([al_nth(1, Fcas), al_nth(2, Fcas)], IbLoc, TntM, Vt, al_car(E0), al_cdr(E0))
                            end,
                            E1b = case (E1 =:= nil orelse E1 =:= []) of
                                true -> nil;
                                false -> xa_air_r19ve_in_ext_ops(SLatch, IbLoc, TntM, Vt, al_car(E1), al_cdr(E1))
                            end,
                            E2 = case (E1b =:= nil orelse E1b =:= []) of
                                true -> nil;
                                false -> xa_air_r19ve_in_ext_ops(SInits, #{}, TntM, Vt, al_car(E1b), al_cdr(E1b))
                            end,
                            ForbB = al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(#{}, 0, true), SeedB, true), InPre, true), HIn, true), InBody, true), InLatch, true), LimExB, true), EscExB, true),
                            PBlks = case ((E2 =:= nil orelse E2 =:= []) orelse al_null(al_car(E2))) of
                                true -> nil;
                                false -> xa_air_r19ve_post_dag([PostB], Blks, Bi, HOut, ForbB, #{}, nil)
                            end,
                            ForbV = xa_air_r19ve_forb_vars(
                                Blks,
                                [SeedB, HIn, InBody, InLatch, LimExB, EscExB],
                                case (InPre >= 0) of
                                    true -> xa_air_r19ve_blk_defset(al_at(Blks, InPre), #{});
                                    false -> #{}
                                end
                            ),
                            P0Fix = case (not al_truthy(XValP)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_air_v_has_fact_p(xa_air_v_param_facts(al_car(xa_air_blk_params(al_at(Blks, HOut)))), "fix")
                            end,
                            Step = case (al_truthy(P0Fix) andalso
                                (is_list(PBlks) andalso PBlks =/= []) andalso
                                al_truthy(xa_air_r19ve_post_acyc_p(PBlks, Blks, Bi, HOut, PostB)) andalso
                                al_truthy(xa_air_r19ve_post_vars_ok_p(PBlks, Blks, ForbV))) of
                                true ->
                                    xa_air_r19ve_post_step(
                                        PBlks,
                                        Blks,
                                        al_str(xa_air_blk_name(al_at(Blks, HOut))),
                                        Xnm,
                                        XValP,
                                        DefM,
                                        InvM,
                                        0
                                    );
                                false -> -1
                            end,
                            case ((Step =< 0) orelse
                                (Step > 65536) orelse
                                (al_truthy(XValP) andalso (not ((Step band 7) =:= 0)))) of
                                true -> nil;
                                false ->
                                    [
                                        0,
                                        HOut,
                                        SeedB,
                                        InPre,
                                        HIn,
                                        InBody,
                                        InLatch,
                                        LimEx,
                                        EscEx,
                                        PostB,
                                        PBlks,
                                        Xnm,
                                        XValP,
                                        LimV,
                                        Step,
                                        IvI,
                                        Iv0,
                                        IvLim,
                                        IvStep,
                                        al_str(xa_air_v_op_arg1(al_nth(0, Fcas))),
                                        al_nth(1, Fcas),
                                        al_nth(2, Fcas),
                                        al_car(E2),
                                        al_cdr(E2),
                                        TntM,
                                        DefM,
                                        InvM
                                    ]
                            end
                    end
            end
    end.

% local
% -spec xa_air_r19ve_drop_nth(any(), integer(), integer(), any()) -> any().
xa_air_r19ve_drop_nth(Xs, J, Skip, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_r19ve_drop_nth(
                al_cdr(Xs),
                al_wrap((J + 1)),
                Skip,
                case (J =:= Skip) of
                    true -> Acc;
                    false -> al_cons(al_car(Xs), Acc)
                end
            )
    end.

% local
% -spec xa_air_r19ve_forb_vars(list(), any(), any()) -> any().
xa_air_r19ve_forb_vars(Blks, Bs, M) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> M;
        false -> xa_air_r19ve_forb_vars(Blks, al_cdr(Bs), xa_air_r19ve_blk_defset(al_at(Blks, al_car(Bs)), M))
    end.

xa_air_opt_r19_simd_early_exit_fn(Fn) ->
    At = xa_air_fn_attrs(Fn),
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    Bi = xa_air_fn_blkidx(Fn),
    Vt = xa_air_fn_valtbl(Fn),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (Nb < 8) orelse
        (Nb > 48) orelse
        al_truthy(xa_air_v_has_attr_p(At, "opt-size")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "wproof-body")) orelse
        al_truthy(xa_air_v_has_attr_p(At, "ffi-export")) orelse
        al_truthy(xa_air_opt_lv_avx2_p(Fn)) orelse
        al_truthy(xa_air_opt_has_handler_p(Blks, 0, Nb)) orelse
        (not al_truthy(xa_air_opt_bw_pfx_free_m(Bi, "_r19"))) orelse
        (not al_truthy(xa_air_opt_bw_pfx_free_m(Vt, "_r19")))) of
        true -> Fn;
        false ->
            M = xa_air_r19ve_match(Fn, Blks, Nb),
            case (M =:= nil orelse M =:= []) of
                true -> Fn;
                false ->
                    Out = xa_air_opt_l_cfg_dce(xa_air_r19ve_emit(Fn, Blks, Nb, M)),
                    case al_truthy(xa_air_opt_loop_fn_ok_p(Out)) of
                        true -> Out;
                        false -> Fn
                    end
            end
    end.

% local
xa_air_r20_add_nn_build(Ks, DefM, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            R = al_car(Ks),
            Ins = maps:get(R, DefM, nil),
            Op = case (Ins =:= nil orelse Ins =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Ins))
            end,
            As = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ins)
            end,
            case ((Op =:= "l.add") andalso (xa_list_len(As) =:= 2)) of
                true ->
                    A0 = al_nth(0, As),
                    A1 = al_nth(1, As),
                    Pr = case ((xa_air_v_op_tag(A0) =:= var) andalso
                        (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A1))) andalso
                        (xa_air_v_op_arg1(A1) > 0) andalso
                        (xa_air_v_op_arg1(A1) =< 65536)) of
                        true -> al_cons(xa_air_v_op_arg1(A0), xa_air_v_op_arg1(A1));
                        false -> case ((xa_air_v_op_tag(A1) =:= var) andalso
                            (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(A0))) andalso
                            (xa_air_v_op_arg1(A0) > 0) andalso
                            (xa_air_v_op_arg1(A0) =< 65536)) of
                            true -> al_cons(xa_air_v_op_arg1(A1), xa_air_v_op_arg1(A0));
                            false -> nil
                        end
                    end,
                    case (Pr =:= nil orelse Pr =:= []) of
                        true -> xa_air_r20_add_nn_build(al_cdr(Ks), DefM, M);
                        false ->
                            K = (al_car(Pr) ++ (":" ++ al_str(al_cdr(Pr)))),
                            Prev = maps:get(K, M, nil),
                            xa_air_r20_add_nn_build(al_cdr(Ks), DefM, al_put(M, K, al_cons(R, Prev)))
                    end;
                false -> xa_air_r20_add_nn_build(al_cdr(Ks), DefM, M)
            end
    end.

xa_air_r20_add_nn_map(NnM, DefM) ->
    xa_air_r20_add_nn_build(maps:keys(NnM), DefM, #{}).

% local
% -spec xa_air_r20_add_nn_check(any(), integer(), any(), any(), integer(), integer()) -> boolean().
xa_air_r20_add_nn_check(Rs, B, NnM, Idom, Nb, EndB) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false ->
            R = al_car(Rs),
            Ub = xa_air_r17sf_dom_ub(maps:get(R, NnM, nil), B, Idom, Nb, -1),
            case ((Ub >= 0) andalso
                (Ub =< 268435456) andalso
                (al_wrap((11 + al_wrap((al_wrap((4 * Ub)) + 4)))) =< EndB)) of
                true -> true;
                false -> xa_air_r20_add_nn_check(al_cdr(Rs), B, NnM, Idom, Nb, EndB)
            end
    end.

% -spec xa_air_r20_add_nn_inbounds_p(string(), integer(), integer(), integer(), any(), any(), any(), integer()) -> boolean().
xa_air_r20_add_nn_inbounds_p(Idx, Xo, B, EndB, NnM, AddNnM, Idom, Nb) ->
    case ((Xo =< 11) orelse (not ((al_wrap((Xo - 11)) band 3) =:= 0))) of
        true -> nil;
        false ->
            C = (al_wrap((Xo - 11)) bsr 2),
            Rs = maps:get((Idx ++ (":" ++ al_str(C))), AddNnM, nil),
            case (Rs =:= nil orelse Rs =:= []) of
                true -> nil;
                false -> xa_air_r20_add_nn_check(Rs, B, NnM, Idom, Nb, EndB)
            end
    end.

% local
% -spec xa_air_r20dd_pure_ld_p(string()) -> boolean().
xa_air_r20dd_pure_ld_p(Op) ->
    ((Op =:= "l.load") orelse
        (Op =:= "l.loadx") orelse
        (Op =:= "l.val.bits") orelse
        (Op =:= "l.fix.word") orelse
        (Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.mul") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.lshr") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.trunc") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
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
        (Op =:= "l.select")).

% local
% -spec xa_air_r20dd_iv_info(list(), integer(), integer(), any(), any()) -> any().
xa_air_r20dd_iv_info(Iv, I, N, HasLd, HasSt) ->
    case (I >= N) of
        true -> al_cons(HasLd, HasSt);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            case (not al_truthy(xa_air_r20dd_pure_ld_p(Op))) of
                true -> nil;
                false ->
                    xa_air_r20dd_iv_info(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        case HasLd of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                ((Op =:= "l.load") orelse (Op =:= "l.loadx"))
                        end,
                        case HasSt of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> nil end
                    )
            end
    end.

% local
% -spec xa_air_r20dd_has_st_p(list(), integer(), integer()) -> boolean().
xa_air_r20dd_has_st_p(Iv, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Iv, I))),
            case ((Op =:= "l.store") orelse (Op =:= "l.storex")) of
                true -> true;
                false -> xa_air_r20dd_has_st_p(Iv, al_wrap((I + 1)), N)
            end
    end.

% local
% -spec xa_air_r20dd_collect_defs(any(), list(), integer(), integer(), any()) -> any().
xa_air_r20dd_collect_defs(Ps, Iv, I, N, M) ->
    case (is_list(Ps) andalso Ps =/= []) of
        true -> xa_air_r20dd_collect_defs(al_cdr(Ps), Iv, I, N, al_put(M, xa_air_v_param_name(al_car(Ps)), true));
        false -> case (I >= N) of
            true -> M;
            false -> Ds = xa_air_inst_dsts(al_at(Iv, I)),
            xa_air_r20dd_collect_defs(
                nil,
                Iv,
                al_wrap((I + 1)),
                N,
                case (is_list(Ds) andalso Ds =/= []) of
                    true -> al_put(M, xa_air_v_dst_name(al_car(Ds)), true);
                    false -> M
                end
            )
        end
    end.

% local
% -spec xa_air_r20dd_ops_no_def_p(any(), any()) -> boolean().
xa_air_r20dd_ops_no_def_p(Ops, Dm) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= var) andalso maps:is_key(xa_air_v_op_arg1(A), Dm)) of
                true -> nil;
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r20dd_ops_no_def_p(xa_append_fast(xa_air_v_op_arg2(A), al_cdr(Ops)), Dm);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r20dd_ops_no_def_p(al_cons(al_nth(2, A), al_cdr(Ops)), Dm);
                        false -> xa_air_r20dd_ops_no_def_p(al_cdr(Ops), Dm)
                    end
                end
            end
    end.

%% True when no `("len-of" v)` fact in `fs` references a variable in `dm`.
% local
% -spec xa_air_r20dd_facts_no_def_p(any(), any()) -> boolean().
xa_air_r20dd_facts_no_def_p(Fs, Dm) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_car(al_car(Fs)) =:= "len-of") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            maps:is_key(al_nth(1, al_car(Fs)), Dm)) of
            true -> nil;
            false -> xa_air_r20dd_facts_no_def_p(al_cdr(Fs), Dm)
        end
    end.

%% True when no block parameter in `ps` carries a `("len-of" v)` fact referencing `dm`.
% local
% -spec xa_air_r20dd_params_no_def_p(any(), any()) -> boolean().
xa_air_r20dd_params_no_def_p(Ps, Dm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_r20dd_facts_no_def_p(xa_air_v_param_facts(al_car(Ps)), Dm)) of
            true -> xa_air_r20dd_params_no_def_p(al_cdr(Ps), Dm);
            false -> nil
        end
    end.

% local
% -spec xa_air_r20dd_iv_no_def_p(list(), integer(), integer(), any()) -> boolean().
xa_air_r20dd_iv_no_def_p(Iv, I, N, Dm) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            case (al_truthy(xa_air_r20dd_ops_no_def_p(xa_air_inst_args(Ins), Dm)) andalso
                al_truthy(xa_air_r20dd_facts_no_def_p(xa_air_inst_facts(Ins), Dm))) of
                true -> xa_air_r20dd_iv_no_def_p(Iv, al_wrap((I + 1)), N, Dm);
                false -> nil
            end
    end.

% local
% -spec xa_air_r20dd_defs_local_p(list(), integer(), integer(), integer(), integer(), any()) -> boolean().
xa_air_r20dd_defs_local_p(Blks, B, Nb, D1, D2, Dm) ->
    case (B >= Nb) of
        true -> true;
        false ->
            case ((B =:= D1) orelse (B =:= D2)) of
                true -> xa_air_r20dd_defs_local_p(Blks, al_wrap((B + 1)), Nb, D1, D2, Dm);
                false ->
                    Blk = al_at(Blks, B),
                    Iv = xa_air_blk_insts(Blk),
                    Tm = xa_air_blk_term(Blk),
                    case (al_truthy(xa_air_r20dd_params_no_def_p(xa_air_blk_params(Blk), Dm)) andalso
                        al_truthy(xa_air_r20dd_iv_no_def_p(Iv, 0, al_len(Iv), Dm)) andalso
                        ((Tm =:= nil orelse Tm =:= []) orelse
                            al_truthy(xa_air_r20dd_ops_no_def_p(xa_air_term_args(Tm), Dm)))) of
                        true -> xa_air_r20dd_defs_local_p(Blks, al_wrap((B + 1)), Nb, D1, D2, Dm);
                        false -> nil
                    end
            end
    end.

%% Find the unique SSA def of `D` used outside `D` (returning `'none` if 0, var-name str if 1 used ONLY inside
%% sole-pred successor `d2` and NOT in `D`'s other branch args, or `'many` if >= 2 or used outside `d2`).
% local
xa_air_r20dd_ops_ext_def(Ops, Dm, Found) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Found;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= var) andalso maps:is_key(xa_air_v_op_arg1(A), Dm)) of
                true -> V = xa_air_v_op_arg1(A),
                case (Found =:= none) of
                    true -> xa_air_r20dd_ops_ext_def(al_cdr(Ops), Dm, V);
                    false -> case (is_list(Found) andalso (Found =:= V)) of
                        true -> xa_air_r20dd_ops_ext_def(al_cdr(Ops), Dm, Found);
                        false -> many
                    end
                end;
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r20dd_ops_ext_def(xa_append_fast(xa_air_v_op_arg2(A), al_cdr(Ops)), Dm, Found);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r20dd_ops_ext_def(al_cons(al_nth(2, A), al_cdr(Ops)), Dm, Found);
                        false -> xa_air_r20dd_ops_ext_def(al_cdr(Ops), Dm, Found)
                    end
                end
            end
    end.

%% Track any `("len-of" v)` fact referent in `dm` into the unique-external-def lattice (`'none`, var-str, `'many`).
% local
xa_air_r20dd_facts_ext_def(Fs, Dm, Found) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Found;
        false ->
            F = al_car(Fs),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= "len-of") andalso
                al_pairp(al_cdr(F)) andalso
                maps:is_key(al_nth(1, F), Dm)) of
                true ->
                    V = al_nth(1, F),
                    case (Found =:= none) of
                        true -> xa_air_r20dd_facts_ext_def(al_cdr(Fs), Dm, V);
                        false -> case (is_list(Found) andalso (Found =:= V)) of
                            true -> xa_air_r20dd_facts_ext_def(al_cdr(Fs), Dm, Found);
                            false -> many
                        end
                    end;
                false -> xa_air_r20dd_facts_ext_def(al_cdr(Fs), Dm, Found)
            end
    end.

% local
% -spec xa_air_r20dd_iv_ext_def(list(), integer(), integer(), any(), any()) -> any().
xa_air_r20dd_iv_ext_def(Iv, I, N, Dm, Found) ->
    case (I >= N) of
        true -> Found;
        false ->
            Ins = al_at(Iv, I),
            F1 = xa_air_r20dd_ops_ext_def(xa_air_inst_args(Ins), Dm, Found),
            F2 = case (F1 =:= many) of
                true -> many;
                false -> xa_air_r20dd_facts_ext_def(xa_air_inst_facts(Ins), Dm, F1)
            end,
            case (F2 =:= many) of
                true -> many;
                false -> xa_air_r20dd_iv_ext_def(Iv, al_wrap((I + 1)), N, Dm, F2)
            end
    end.

% local
xa_air_r20dd_blk_ext_def(Blk, Dm, Found) ->
    Iv = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    F1 = xa_air_r20dd_iv_ext_def(Iv, 0, al_len(Iv), Dm, Found),
    case ((F1 =:= many) orelse (Tm =:= nil orelse Tm =:= [])) of
        true -> F1;
        false -> xa_air_r20dd_ops_ext_def(xa_air_term_args(Tm), Dm, F1)
    end.

% local
% -spec xa_air_r20dd_try_d2_param(integer(), integer(), list(), integer(), any(), any(), any(), any()) -> any().
xa_air_r20dd_try_d2_param(Cand, D1, Blks, Nb, PredsM, It, Dm1, OtherRef) ->
    case ((Cand =:= nil orelse Cand =:= []) orelse (Cand =< 0) orelse (Cand =:= D1)) of
        true -> nil;
        false ->
            Blk = al_at(Blks, Cand),
            At = xa_air_blk_attrs(Blk),
            Ps = maps:get(Cand, PredsM, nil),
            case ((is_list(Ps) andalso Ps =/= []) andalso
                al_null(al_cdr(Ps)) andalso
                (al_car(Ps) =:= D1) andalso
                al_null(xa_air_blk_params(Blk)) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "cold"))) andalso
                (not maps:is_key(al_str(xa_air_blk_name(Blk)), It)) andalso
                al_truthy(xa_air_r20dd_defs_local_p(Blks, 0, Nb, D1, Cand, Dm1)) andalso
                al_truthy(xa_air_r20dd_ops_no_def_p(xa_air_v_op_arg2(OtherRef), Dm1))) of
                true ->
                    V = xa_air_r20dd_blk_ext_def(Blk, Dm1, none),
                    case is_list(V) of
                        true -> al_cons(Cand, V);
                        false -> nil
                    end;
                false -> nil
            end
    end.

% local
% -spec xa_air_r20dd_find_st_preds(any(), integer(), integer(), string(), list(), any()) -> any().
xa_air_r20dd_find_st_preds(Ps, D1, D2, D1nm, Blks, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Blk = al_at(Blks, P),
            At = xa_air_blk_attrs(Blk),
            Tm = xa_air_blk_term(Blk),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Ok = case (not (P =:= D1)) of
                true ->
                    case (not (P =:= D2)) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(At, "cold"))) of
                                true ->
                                    case (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) of
                                        true ->
                                            case (not (Tm =:= nil orelse Tm =:= [])) of
                                                true ->
                                                    case (al_str(xa_air_term_op(Tm)) =:= "jump") of
                                                        true ->
                                                            case al_null(xa_air_term_attrs(Tm)) of
                                                                true ->
                                                                    case (xa_list_len(Tas) =:= 1) of
                                                                        true ->
                                                                            case (xa_air_v_op_tag(al_car(Tas)) =:= 'blk-ref') of
                                                                                true ->
                                                                                    case (al_str(xa_air_v_op_arg1(al_car(Tas))) =:= D1nm) of
                                                                                        true ->
                                                                                            xa_air_r20dd_has_st_p(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)));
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
            end,
            xa_air_r20dd_find_st_preds(
                al_cdr(Ps),
                D1,
                D2,
                D1nm,
                Blks,
                case al_truthy(Ok) of
                    true -> al_cons(P, Acc);
                    false -> Acc
                end
            )
    end.

% local
% -spec xa_air_r20dd_find_cand(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r20dd_find_cand(Blks, B, Nb, Bi, PredsM, It) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            At = xa_air_blk_attrs(Blk),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Bnm = al_str(xa_air_blk_name(Blk)),
            Ps = maps:get(B, PredsM, nil),
            case (not ((B > 0) andalso
                (is_list(Ps) andalso Ps =/= []) andalso
                al_pairp(al_cdr(Ps)) andalso
                (xa_list_len(Ps) =< 64) andalso
                (al_len(Iv) >= 1) andalso
                (al_len(Iv) =< 8) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "handler"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "cold"))) andalso
                (not maps:is_key(Bnm, It)) andalso
                (not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "br") andalso
                al_null(xa_air_term_attrs(Tm)) andalso
                (xa_list_len(Tas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref'))) of
                true -> xa_air_r20dd_find_cand(Blks, al_wrap((B + 1)), Nb, Bi, PredsM, It);
                false ->
                    Ii = xa_air_r20dd_iv_info(Iv, 0, al_len(Iv), nil, nil),
                    case ((Ii =:= nil orelse Ii =:= []) orelse (not al_truthy(al_car(Ii)))) of
                        true -> xa_air_r20dd_find_cand(Blks, al_wrap((B + 1)), Nb, Bi, PredsM, It);
                        false ->
                            Dm1 = xa_air_r20dd_collect_defs(xa_air_blk_params(Blk), Iv, 0, al_len(Iv), #{}),
                            Loc0 = xa_air_r20dd_defs_local_p(Blks, 0, Nb, B, -1, Dm1),
                            D2p = case al_truthy(Loc0) of
                                true -> nil;
                                false ->
                                    T1 = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                                    T2 = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
                                    DiffP = ((not (T1 =:= nil orelse T1 =:= [])) andalso
                                        (not (T2 =:= nil orelse T2 =:= [])) andalso
                                        (not (T1 =:= T2))),
                                    R1 = case al_truthy(DiffP) of
                                        true -> xa_air_r20dd_try_d2_param(T1, B, Blks, Nb, PredsM, It, Dm1, al_nth(2, Tas));
                                        false -> nil
                                    end,
                                    case (not (R1 =:= nil orelse R1 =:= [])) of
                                        true -> R1;
                                        false ->
                                            case al_truthy(DiffP) of
                                                true -> xa_air_r20dd_try_d2_param(T2, B, Blks, Nb, PredsM, It, Dm1, al_nth(1, Tas));
                                                false -> nil
                                            end
                                    end
                            end,
                            D2 = case (D2p =:= nil orelse D2p =:= []) of
                                true -> -1;
                                false -> al_car(D2p)
                            end,
                            Vout = case (D2p =:= nil orelse D2p =:= []) of
                                true -> "";
                                false -> al_cdr(D2p)
                            end,
                            LocOk = case Loc0 of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    (not (D2p =:= nil orelse D2p =:= []))
                            end,
                            Sps = case al_truthy(LocOk) of
                                true -> xa_air_r20dd_find_st_preds(Ps, B, D2, Bnm, Blks, nil);
                                false -> nil
                            end,
                            case (al_truthy(LocOk) andalso (is_list(Sps) andalso Sps =/= []) andalso (xa_list_len(Sps) =< 48)) of
                                true -> [B, D2, Vout, Sps];
                                false -> xa_air_r20dd_find_cand(Blks, al_wrap((B + 1)), Nb, Bi, PredsM, It)
                            end
                    end
            end
    end.

% local
xa_air_r20dd_bind_ps(Ps, Args, Sm) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Sm;
        false ->
            xa_air_r20dd_bind_ps(
                al_cdr(Ps),
                al_cdr(Args),
                al_put(Sm, xa_air_v_param_name(al_car(Ps)), al_car(Args))
            )
    end.

% local
% -spec xa_air_r20dd_clone_iv(list(), integer(), integer(), any(), string(), any()) -> any().
xa_air_r20dd_clone_iv(Iv, I, N, Sm, Pfx, Acc) ->
    case (I >= N) of
        true -> al_cons(lists:reverse(Acc), Sm);
        false ->
            Ins = al_at(Iv, I),
            Ds = xa_air_inst_dsts(Ins),
            Nargs = xa_air_opt_subst_ops(xa_air_inst_args(Ins), Sm, nil),
            Fs = xa_air_inst_facts(Ins),
            Nfacts = case ((is_list(Fs) andalso Fs =/= []) andalso al_truthy(xa_air_opt_subst_facts_need_p(Fs, Sm))) of
                true -> xa_air_opt_subst_facts(Fs, Sm, nil);
                false -> Fs
            end,
            Dr = case (is_list(Ds) andalso Ds =/= []) of
                true ->
                    Onm = xa_air_v_dst_name(al_car(Ds)),
                    Nnm = (Pfx ++ Onm),
                    al_cons([[Nnm, xa_air_v_dst_type(al_car(Ds))]], al_put(Sm, Onm, [var, Nnm]));
                false -> al_cons(Ds, Sm)
            end,
            Nins = xa_air_mk_inst(
                al_car(Dr),
                xa_air_inst_op(Ins),
                Nargs,
                Nfacts,
                xa_air_inst_src(Ins),
                xa_air_inst_attrs(Ins)
            ),
            xa_air_r20dd_clone_iv(Iv, al_wrap((I + 1)), N, al_cdr(Dr), Pfx, al_cons(Nins, Acc))
    end.

% local
% -spec xa_air_r20dd_rw_br_ref(any(), string(), string(), any()) -> any().
xa_air_r20dd_rw_br_ref(Ref, D2nm, Vout, Sm) ->
    Tnm = al_str(xa_air_v_op_arg1(Ref)),
    Nargs0 = xa_air_opt_subst_ops(xa_air_v_op_arg2(Ref), Sm, nil),
    Nargs = case ((not (D2nm =:= "")) andalso (Tnm =:= D2nm) andalso (not (Vout =:= ""))) of
        true ->
            Vop = al_car(xa_air_opt_subst_ops([[var, Vout]], Sm, nil)),
            xa_append_fast(Nargs0, [Vop]);
        false -> Nargs0
    end,
    ['blk-ref', Tnm, Nargs].

% local
% -spec xa_air_r20dd_apply_preds(any(), integer(), string(), string(), list(), integer(), integer(), any()) -> any().
xa_air_r20dd_apply_preds(Sps, D1, D2nm, Vout, Blks, Rd, K, Edits) ->
    case (Sps =:= nil orelse Sps =:= []) of
        true -> Edits;
        false ->
            P = al_car(Sps),
            Pblk = al_at(Blks, P),
            Piv = xa_air_blk_insts(Pblk),
            D1blk = al_at(Blks, D1),
            D1iv = xa_air_blk_insts(D1blk),
            D1tm = xa_air_blk_term(D1blk),
            Jargs = xa_air_v_op_arg2(al_car(xa_air_term_args(xa_air_blk_term(Pblk)))),
            Sm0 = xa_air_r20dd_bind_ps(xa_air_blk_params(D1blk), Jargs, #{}),
            Pfx = ("_r20d" ++ (al_str(Rd) ++ ("x" ++ (al_str(K) ++ "_")))),
            C1 = xa_air_r20dd_clone_iv(D1iv, 0, al_len(D1iv), Sm0, Pfx, nil),
            Sm1 = al_cdr(C1),
            D1tas = xa_air_term_args(D1tm),
            Nc1 = al_car(xa_air_opt_subst_ops([al_nth(0, D1tas)], Sm1, nil)),
            Ntm1 = xa_air_mk_term(
                "br",
                [
                    Nc1,
                    xa_air_r20dd_rw_br_ref(al_nth(1, D1tas), D2nm, Vout, Sm1),
                    xa_air_r20dd_rw_br_ref(al_nth(2, D1tas), D2nm, Vout, Sm1)
                ],
                xa_air_term_src(D1tm),
                nil
            ),
            Niv1 = xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_gvn_prefix(Piv, 0, al_len(Piv), nil)), al_car(C1))),
            Npblk = xa_air_mk_blk(P, xa_air_blk_name(Pblk), xa_air_blk_params(Pblk), Niv1, Ntm1, xa_air_blk_attrs(Pblk)),
            xa_air_r20dd_apply_preds(
                al_cdr(Sps),
                D1,
                D2nm,
                Vout,
                Blks,
                Rd,
                al_wrap((K + 1)),
                al_put(Edits, P, Npblk)
            )
    end.

% local
% -spec xa_air_r20dd_one(any(), integer()) -> any().
xa_air_r20dd_one(Fn, Rd) ->
    At = xa_air_fn_attrs(Fn),
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    Bi = xa_air_fn_blkidx(Fn),
    Vt = xa_air_fn_valtbl(Fn),
    P0 = ("_r20d" ++ (al_str(Rd) ++ "x")),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (Nb < 6) orelse
        al_truthy(xa_air_v_has_attr_p(At, "opt-size"))) of
        true -> Fn;
        false ->
            PredsM = al_nth(0, xa_air_opt_blks_pri(Blks, Bi)),
            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
            Hit = xa_air_r20dd_find_cand(Blks, 1, Nb, Bi, PredsM, It),
            case ((Hit =:= nil orelse Hit =:= []) orelse
                (not al_truthy(xa_air_opt_bw_pfx_free_m(Bi, P0))) orelse
                (not al_truthy(xa_air_opt_bw_pfx_free_m(Vt, P0)))) of
                true -> Fn;
                false ->
                    D1 = al_nth(0, Hit),
                    D2 = al_nth(1, Hit),
                    Vout = al_nth(2, Hit),
                    Sps = al_nth(3, Hit),
                    D2nm = case (D2 >= 0) of
                        true -> al_str(xa_air_blk_name(al_at(Blks, D2)));
                        false -> ""
                    end,
                    Ed0 = xa_air_r20dd_apply_preds(Sps, D1, D2nm, Vout, Blks, Rd, 0, #{}),
                    Ed1 = case (D2 < 0) of
                        true -> Ed0;
                        false ->
                            D1blk = al_at(Blks, D1),
                            D1tm = xa_air_blk_term(D1blk),
                            D1tas = xa_air_term_args(D1tm),
                            Ntm1 = xa_air_mk_term(
                                "br",
                                [
                                    al_nth(0, D1tas),
                                    xa_air_r20dd_rw_br_ref(al_nth(1, D1tas), D2nm, Vout, #{}),
                                    xa_air_r20dd_rw_br_ref(al_nth(2, D1tas), D2nm, Vout, #{})
                                ],
                                xa_air_term_src(D1tm),
                                xa_air_term_attrs(D1tm)
                            ),
                            Nd1 = xa_air_mk_blk(
                                D1,
                                xa_air_blk_name(D1blk),
                                xa_air_blk_params(D1blk),
                                xa_air_blk_insts(D1blk),
                                Ntm1,
                                xa_air_blk_attrs(D1blk)
                            ),
                            D2blk = al_at(Blks, D2),
                            Vpnm = (P0 ++ "_p"),
                            Vty = xa_air_v_op_type([var, Vout], Vt),
                            D2ps = xa_append_fast(xa_air_blk_params(D2blk), [[Vpnm, Vty]]),
                            D2sm = al_put(#{}, Vout, [var, Vpnm]),
                            Nd2 = al_at(xa_air_opt_apply_subst_blks(
    xa_air_list_to_vec(
        [
            xa_air_mk_blk(
                D2,
                D2nm,
                D2ps,
                xa_air_blk_insts(D2blk),
                xa_air_blk_term(D2blk),
                xa_air_blk_attrs(D2blk)
            )
        ]
    ),
    0,
    1,
    D2sm,
    nil
), 0),
                            al_put(al_put(Ed0, D1, Nd1), D2, Nd2)
                    end,
                    B1 = xa_air_r2_apply_edits(Blks, 0, Nb, Ed1, nil),
                    Out = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B1)),
                    case al_truthy(xa_air_opt_loop_fn_ok_p(Out)) of
                        true -> Out;
                        false -> Fn
                    end
            end
    end.

% local
% -spec xa_air_r20dd_rounds(any(), integer(), integer()) -> any().
xa_air_r20dd_rounds(Fn, Rd, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Nfn = xa_air_r20dd_one(Fn, Rd),
            case (Nfn =:= Fn) of
                true -> Fn;
                false -> xa_air_r20dd_rounds(Nfn, al_wrap((Rd + 1)), al_wrap((Rem - 1)))
            end
    end.

xa_air_opt_r20_dup_disp_fn(Fn) ->
    xa_air_r20dd_rounds(Fn, 0, 3).

% local
% -spec xa_air_r20rf_isect(any(), integer(), integer()) -> any().
xa_air_r20rf_isect(Old, Lo, Hi) ->
    L1 = case (is_list(Old) andalso Old =/= []) of
        true ->
            case (al_car(Old) > Lo) of
                true -> al_car(Old);
                false -> Lo
            end;
        false -> Lo
    end,
    H1 = case (is_list(Old) andalso Old =/= []) of
        true ->
            case (al_cdr(Old) < Hi) of
                true -> al_cdr(Old);
                false -> Hi
            end;
        false -> Hi
    end,
    case (L1 =< H1) of
        true -> al_cons(L1, H1);
        false -> Old
    end.

%% True when any operand in `ops` is a `blk-ref` targeting `bnm` (e.g. `h.catch.enter (blk h)`).
% local
% -spec xa_air_r20rf_ops_has_blk_p(any(), string()) -> boolean().
xa_air_r20rf_ops_has_blk_p(Ops, Bnm) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= 'blk-ref') andalso
            (al_str(xa_air_v_op_arg1(al_car(Ops))) =:= Bnm)) of
            true -> true;
            false -> xa_air_r20rf_ops_has_blk_p(al_cdr(Ops), Bnm)
        end
    end.

%% True when any instruction in `iv` carries an instruction-level branch/unwind edge to `bnm`.
% local
% -spec xa_air_r20rf_inst_has_blk_p(list(), integer(), integer(), string()) -> boolean().
xa_air_r20rf_inst_has_blk_p(Iv, I, N, Bnm) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_r20rf_ops_has_blk_p(xa_air_inst_args(al_at(Iv, I)), Bnm)) of
            true -> true;
            false -> xa_air_r20rf_inst_has_blk_p(Iv, al_wrap((I + 1)), N, Bnm)
        end
    end.

% -spec xa_air_r20_rf_edge_rm(integer(), list(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r20_rf_edge_rm(B, Blks, Bi, PredsM, DefM, Vt, OutRmM, Idom) ->
    Idb = maps:get(B, Idom, nil),
    Rm0 = case ((B > 0) andalso (not (Idb =:= nil orelse Idb =:= [])) andalso maps:is_key(Idb, OutRmM)) of
        true -> maps:get(Idb, OutRmM, nil);
        false -> #{}
    end,
    Ps = maps:get(B, PredsM, nil),
    Bblk = case (B > 0) of
        true -> al_at(Blks, B);
        false -> nil
    end,
    case (not ((B > 0) andalso
        (is_list(Ps) andalso Ps =/= []) andalso
        al_null(al_cdr(Ps)) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Bblk), "handler"))))) of
        true -> Rm0;
        false ->
            P = al_car(Ps),
            Pblk = al_at(Blks, P),
            Tm = xa_air_blk_term(Pblk),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case (not ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "br") andalso
                (xa_list_len(Tas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref'))) of
                true -> Rm0;
                false ->
                    Tb = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                    Fb = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
                    Piv = xa_air_blk_insts(Pblk),
                    case ((Tb =:= nil orelse Tb =:= []) orelse
                        (Fb =:= nil orelse Fb =:= []) orelse
                        (Tb =:= Fb) orelse
                        ((not (B =:= Tb)) andalso (not (B =:= Fb))) orelse
                        al_truthy(xa_air_r20rf_inst_has_blk_p(Piv, 0, al_len(Piv), al_str(xa_air_blk_name(Bblk))))) of
                        true -> Rm0;
                        false ->
                            IsT = (B =:= Tb),
                            Ci = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil),
                            Cop = case (Ci =:= nil orelse Ci =:= []) of
                                true -> "";
                                false -> al_str(xa_air_inst_op(Ci))
                            end,
                            Cas = case (Ci =:= nil orelse Ci =:= []) of
                                true -> nil;
                                false -> xa_air_inst_args(Ci)
                            end,
                            case (not ((xa_list_len(Cas) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                                (al_str(xa_air_v_op_type(al_nth(0, Cas), Vt)) =:= "i64") andalso
                                (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))))) of
                                true -> Rm0;
                                false ->
                                    X = xa_air_v_op_arg1(al_nth(0, Cas)),
                                    K = xa_air_v_op_arg1(al_nth(1, Cas)),
                                    Old = maps:get(X, Rm0, nil),
                                    Nr = case ((Cop =:= "l.ult") andalso al_truthy(IsT) andalso (K > 0)) of
                                        true -> al_cons(0, al_wrap((K - 1)));
                                        false -> case ((Cop =:= "l.ule") andalso al_truthy(IsT) andalso (K >= 0)) of
                                            true -> al_cons(0, K);
                                            false -> case ((Cop =:= "l.eq") andalso al_truthy(IsT)) of
                                                true -> al_cons(K, K);
                                                false -> case (not (is_list(Old) andalso Old =/= [])) of
                                                    true -> nil;
                                                    false -> case ((Cop =:= "l.lt") andalso al_truthy(IsT) andalso (K > al_car(Old))) of
                                                        true -> al_cons(al_car(Old), al_wrap((K - 1)));
                                                        false -> case ((Cop =:= "l.lt") andalso (not al_truthy(IsT))) of
                                                            true -> al_cons(K, al_cdr(Old));
                                                            false -> case ((Cop =:= "l.le") andalso al_truthy(IsT)) of
                                                                true -> al_cons(al_car(Old), K);
                                                                false -> case ((Cop =:= "l.le") andalso (not al_truthy(IsT)) andalso (K < al_cdr(Old))) of
                                                                    true -> al_cons(al_wrap((K + 1)), al_cdr(Old));
                                                                    false -> case ((Cop =:= "l.ge") andalso al_truthy(IsT)) of
                                                                        true -> al_cons(K, al_cdr(Old));
                                                                        false -> case ((Cop =:= "l.ge") andalso (not al_truthy(IsT)) andalso (K > al_car(Old))) of
                                                                            true -> al_cons(al_car(Old), al_wrap((K - 1)));
                                                                            false -> case ((Cop =:= "l.gt") andalso al_truthy(IsT) andalso (K < al_cdr(Old))) of
                                                                                true -> al_cons(al_wrap((K + 1)), al_cdr(Old));
                                                                                false -> case ((Cop =:= "l.gt") andalso (not al_truthy(IsT))) of
                                                                                    true -> al_cons(al_car(Old), K);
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
                                    end,
                                    case (Nr =:= nil orelse Nr =:= []) of
                                        true -> Rm0;
                                        false -> al_put(Rm0, X, xa_air_r20rf_isect(Old, al_car(Nr), al_cdr(Nr)))
                                    end
                            end
                    end
            end
    end.

%% Direct AIR-L text wrapper for `xa-air-opt-r16-inl-leaf-pwf-fns` (tags functions `mod-local` and runs full AIR verifier).
% -spec xa_air_r19_inl_pwf_text(string()) -> string().
xa_air_r19_inl_pwf_text(Txt) ->
    Pr = xa_air_parse_str(Txt),
    case al_null(al_car(Pr)) of
        true -> error(al_cdr(Pr));
        false ->
            M = al_cdr(Pr),
            Fns = xa_air_r7m_tag_ml(xa_air_mod_funcs(M), nil),
            Out = xa_air_opt_r16_inl_leaf_pwf_fns(Fns, xa_air_r3_ptw_twins_map(Fns)),
            Nm = xa_air_mk_mod(xa_air_mod_name(M), xa_air_mod_data(M), Out, xa_air_mod_attrs(M)),
            Vr = xa_air_verify_mod(Nm),
            case al_truthy(al_car(Vr)) of
                true -> xa_air_print_mod(Nm);
                false -> error(xa_air_drv_join_errs(al_nth(1, Vr), ""))
            end
    end.

%% Fail-closed AIR-L module verifier wrapper for unit tests: returns `"OK"` iff `txt` parses and passes `xa-air-verify-mod`.
% -spec xa_air_r19_verify_text(string()) -> string().
xa_air_r19_verify_text(Txt) ->
    Pr = xa_air_parse_str(Txt),
    case al_null(al_car(Pr)) of
        true -> ("PARSE-ERR:" ++ al_str(al_cdr(Pr)));
        false ->
            Vr = xa_air_verify_mod(al_cdr(Pr)),
            case al_truthy(al_car(Vr)) of
                true -> "OK";
                false -> ("VERIFY-ERR:" ++ xa_air_drv_join_errs(al_nth(1, Vr), ""))
            end
    end.

%% Division rewrite record `(op t u32-p a_hi d-or-nil names-ok)` for `xa-air-opt-kd-div-rw`: d is the constant
%% divisor when interval `rb` is a point, and names-ok is true when none of the multiply-high temporaries
%% `_kdu_q_<dn>`, `_kdu_h_<dn>`, `_kdu_p_<dn>` already names a value in `valtbl` (distinct prefixes and the unique
%% destination `dn` keep the temporaries of different rewrites apart).
xa_air_opt_kd_drw(Opstr, U32P, Ra, Rb, Dn, Valtbl) ->
    Sdn = al_str(Dn),
    [
        Opstr,
        true,
        U32P,
        al_cdr(Ra),
        case (al_car(Rb) == al_cdr(Rb)) of
            true -> al_car(Rb);
            false -> nil
        end,
        ((not (Valtbl =:= nil orelse Valtbl =:= [])) andalso
            (not (maps:is_key(("_kdu_q_" ++ Sdn), Valtbl) orelse
                maps:is_key(("_kdu_h_" ++ Sdn), Valtbl) orelse
                maps:is_key(("_kdu_p_" ++ Sdn), Valtbl))))
    ].

%% Range-aware remainder step for `xa-air-opt-kd-step-inst` (state vec: rng loc fold cmp vbits div mul div-rw): a
%% truncating `l.srem`/`l.urem` of a dividend in [0, a_hi] by a divisor in [b_lo >= 1, b_hi] equals the unsigned
%% remainder and lies in [0, min(a_hi, b_hi - 1)], so record that interval (folding the floor sign fix) and mark the
%% instruction for `xa-air-opt-kd-div-rw` (`xa-air-opt-kd-drw`).
xa_air_opt_kd_rem_st(St, Dn, Opstr, Ra, Rb, Valtbl) ->
    case ((is_list(Ra) andalso Ra =/= []) andalso
        (is_list(Rb) andalso Rb =/= []) andalso
        (al_car(Ra) >= 0) andalso
        (al_car(Rb) >= 1)) of
        true ->
            Bm1 = (al_cdr(Rb) - 1),
            Rr = al_cons(0, case (al_cdr(Ra) < Bm1) of
    true -> al_cdr(Ra);
    false -> Bm1
end),
            al_vec([
                al_put(al_at(St, 0), Dn, Rr),
                al_put(al_at(St, 1), Dn, Rr),
                al_at(St, 2),
                al_at(St, 3),
                al_at(St, 4),
                al_at(St, 5),
                al_at(St, 6),
                al_put(al_at(St, 7), Dn, xa_air_opt_kd_drw(Opstr, nil, Ra, Rb, Dn, Valtbl))
            ]);
        false -> St
    end.

%% Smallest shift s in [s, 63] whose magic m = ceil(2^(64+s)/d) fits 64 bits and satisfies x' * (m*d - 2^(64+s)) <
%% 2^(64+s) (`p` = 2^(64+s)) for x' = (floor(xmax/d) + 1)*d - 1 >= xmax, as `(s . m)`, else nil. Then floor(x*m / 2^(64+s))
%% = floor(x/d) for every x in [0, x']: with x = q*d + r and e = m*d - 2^(64+s), x*m / 2^(64+s) = q + (r + x*e / 2^(64+s)) / d
%% and r + x*e / 2^(64+s) < d. Using x' (not xmax) matches the leaf C-ABI check `xa-be-leaf-iv-gm-ineq` exactly.
% -spec xa_air_opt_kd_umagic(any(), any(), integer(), any()) -> any().
xa_air_opt_kd_umagic(D, Xmax, S, P) ->
    case (S > 63) of
        true -> nil;
        false ->
            M = (al_div(P, D) + case (al_mod(P, D) == 0) of
    true -> 0;
    false -> 1
end),
            E = ((M * D) - P),
            Xr = (((al_div(Xmax, D) + 1) * D) - 1),
            case (M >= 18446744073709551616) of
                true -> nil;
                false -> case ((Xr * E) < P) of
                    true -> al_cons(S, M);
                    false -> xa_air_opt_kd_umagic(D, Xmax, al_wrap((S + 1)), (P * 2))
                end
            end
    end.

%% Rewrite one range-proven division `ins` for `xa-air-opt-kd-rw-insts` from `drw` (`xa-air-opt-kd-drw`). A constant
%% non-power-of-two divisor d >= 3 with a bounded magic and free temporary names becomes q = umulh(a, m) [>> s]
%% (rem: a - q*d), returned as a reversed instruction list (no add/shift fixup and no sign fix: the dividend is proven
%% in [0, a_hi]). Otherwise `l.udiv`/`l.urem` with `nz` (plus `u32` for 32-bit quotient operands), or nil if unchanged.
xa_air_opt_kd_div_rw(Ins, Opstr, Drw) ->
    Dsts = xa_air_inst_dsts(Ins),
    Args = xa_air_inst_args(Ins),
    Src = xa_air_inst_src(Ins),
    Attrs0 = xa_air_inst_attrs(Ins),
    RemP = ((Opstr =:= "l.srem") orelse (Opstr =:= "l.urem")),
    Xmax = al_nth(3, Drw),
    D = al_nth(4, Drw),
    Mg = case (al_truthy(al_nth(5, Drw)) andalso
        is_number(D) andalso
        (not is_float(D)) andalso
        (D >= 3) andalso
        (xa_air_opt_u64_pow2_exp(D) < 1) andalso
        is_number(Xmax) andalso
        (not is_float(Xmax)) andalso
        (Xmax >= D)) of
        true -> xa_air_opt_kd_umagic(D, Xmax, 0, 18446744073709551616);
        false -> nil
    end,
    case (is_number(D) andalso
        (not is_float(D)) andalso
        (D >= 1) andalso
        is_number(Xmax) andalso
        (not is_float(Xmax)) andalso
        (Xmax >= 0) andalso
        (Xmax < D)) of
        true -> xa_air_mk_inst(
            Dsts,
            "l.add",
            [
                case al_truthy(RemP) of
                    true -> al_nth(0, Args);
                    false -> ['imm-i', 0]
                end,
                ['imm-i', 0]
            ],
            xa_air_inst_facts(Ins),
            Src,
            nil
        );
        false -> case (not (Mg =:= nil orelse Mg =:= [])) of
            true -> Dn = al_str(xa_air_v_dst_name(al_car(Dsts))),
            A0 = al_nth(0, Args),
            S = al_car(Mg),
            Fa = xa_air_opt_attrs_del(xa_air_opt_attrs_del(Attrs0, "nz"), "u32"),
            Qn = case al_truthy(RemP) of
                true -> ("_kdu_q_" ++ Dn);
                false -> nil
            end,
            QDsts = case al_truthy(RemP) of
                true -> [[Qn, "i64"]];
                false -> Dsts
            end,
            Hn = ("_kdu_h_" ++ Dn),
            Qi = case (S =:= 0) of
                true ->
                    [
                        xa_air_mk_inst(
                            QDsts,
                            "l.umulh",
                            [A0, ['imm-i', xa_air_opt_i64_wrap(al_cdr(Mg))]],
                            case al_truthy(RemP) of
                                true -> nil;
                                false -> xa_air_inst_facts(Ins)
                            end,
                            Src,
                            case al_truthy(RemP) of
                                true -> nil;
                                false -> Fa
                            end
                        )
                    ];
                false ->
                    [
                        xa_air_mk_inst(
                            QDsts,
                            "l.shr",
                            [[var, Hn], ['imm-i', S]],
                            case al_truthy(RemP) of
                                true -> nil;
                                false -> xa_air_inst_facts(Ins)
                            end,
                            Src,
                            case al_truthy(RemP) of
                                true -> nil;
                                false -> Fa
                            end
                        ),
                        xa_air_mk_inst(
                            [[Hn, "i64"]],
                            "l.umulh",
                            [A0, ['imm-i', xa_air_opt_i64_wrap(al_cdr(Mg))]],
                            nil,
                            Src,
                            nil
                        )
                    ]
            end,
            case (not al_truthy(RemP)) of
                true -> Qi;
                false ->
                    Pn = ("_kdu_p_" ++ Dn),
                    [xa_air_mk_inst(Dsts, "l.sub", [A0, [var, Pn]], xa_air_inst_facts(Ins), Src, Fa) | al_cons(xa_air_mk_inst([[Pn, "i64"]], "l.mul", [[var, Qn], ['imm-i', D]], nil, Src, nil), Qi)]
            end;
            false -> U32P = al_nth(2, Drw),
            HasNz = xa_air_opt_tags_has_p(Attrs0, "nz"),
            HasU32 = xa_air_opt_tags_has_p(Attrs0, "u32"),
            case ((Opstr =:= "l.sdiv") orelse
                (Opstr =:= "l.srem") orelse
                (not al_truthy(HasNz)) orelse
                (al_truthy(U32P) andalso (not al_truthy(HasU32)))) of
                true ->
                    A1 = case al_truthy(HasNz) of
                        true -> Attrs0;
                        false -> xa_air_opt_attrs_set(Attrs0, "nz", true)
                    end,
                    A2 = case (al_truthy(U32P) andalso (not al_truthy(HasU32))) of
                        true -> xa_air_opt_attrs_set(A1, "u32", true);
                        false -> A1
                    end,
                    xa_air_mk_inst(
                        Dsts,
                        case al_truthy(RemP) of
                            true -> "l.urem";
                            false -> "l.udiv"
                        end,
                        Args,
                        xa_air_inst_facts(Ins),
                        Src,
                        A2
                    );
                false -> nil
            end
        end
    end.

%% Count of `op` instructions in function `f` of optimized module `m`, or -1 when optimization failed.
% local
xa_air_opt_kd_rem_st_n(M, F, Op) ->
    case (M =:= nil orelse M =:= []) of
        true -> -1;
        false -> xa_air_opt_loop_st_n(M, F, Op)
    end.

%% True when `xa-air-opt-kd-umagic` finds a magic for (d, xmax) and floor(x*m / 2^(64+s)) = floor(x/d) at each x in xs.
% local
xa_air_opt_kd_umagic_ok(D, Xmax, Xs) ->
    Mg = xa_air_opt_kd_umagic(D, Xmax, 0, 18446744073709551616),
    case (not (Mg =:= nil orelse Mg =:= [])) of
        true ->
            xa_air_opt_kd_umagic_pts(D, al_cdr(Mg), xa_air_opt_kb_pow2(al_wrap((64 + al_car(Mg)))), Xs);
        false -> nil
    end.

%% True when floor(x*m / p) = floor(x/d) for every x in xs.
% local
xa_air_opt_kd_umagic_pts(D, M, P, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_div((al_car(Xs) * M), P) == al_div(al_car(Xs), D)) of
                true ->
                    xa_air_opt_kd_umagic_pts(D, M, P, al_cdr(Xs));
                false -> nil
            end
    end.

%% AIR-L self-test for range-proven remainder narrowing and bounded-dividend magic (`xa-air-opt-kd-rem-st`,
%% `xa-air-opt-kd-div-rw`): non-negative `l.srem` by a positive variable divisor becomes `l.urem` with its floor sign
%% fix folded; constant divisors become a fixup-free `l.umulh` sequence; unbounded or negative-divisor forms stay signed.
xa_air_opt_kd_rem_selftest() ->
    Src = ("(air-module kr_st\n" ++ "  (func kr_rem_var ((x i64) (y i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" ++ "    (block e ((x i64) (y i64)) (= (m i64) (l.and x (i 4095))) (= (b i64) (l.and y (i 255)))\n" ++ "      (= (d i64) (l.add b (i 1))) (= (r i64) (l.srem m d)) (= (a i64) (l.sar r (i 63)))\n" ++ "      (= (o i64) (l.add r a)) (ret o)))\n" ++ "  (func kr_rem_const ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" ++ "    (block e ((x i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i 100)))\n" ++ "      (= (a i64) (l.sar r (i 63))) (= (k i64) (l.and a (i 100))) (= (o i64) (l.add r k)) (ret o)))\n" ++ "  (func kr_div_wide ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" ++ "    (block e ((x i64)) (= (m i64) (l.and x (i 1152921504606846975))) (= (q i64) (l.sdiv m (i 7))) (ret q)))\n" ++ "  (func kr_rem_signed ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" ++ "    (block e ((x i64)) (= (r i64) (l.srem x (i 100))) (ret r)))\n" ++ "  (func kr_rem_negd ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" ++ "    (block e ((x i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i -7))) (ret r)))\n" ++ "  (func kr_small ((x i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" ++ "    (block e ((x i64)) (= (m i64) (l.and x (i 63))) (= (r i64) (l.srem m (i 100))) (= (q i64) (l.sdiv m (i 100)))\n" ++ "      (= (o i64) (l.add r q)) (ret o)))\n" ++ "  (func kr_name_clash ((x i64) (_kdu_q_r i64)) -> (i64) (attrs (effects div trap) loop-opt)\n" ++ "    (block e ((x i64) (_kdu_q_r i64)) (= (m i64) (l.and x (i 4095))) (= (r i64) (l.srem m (i 100)))\n" ++ "      (= (o i64) (l.add r _kdu_q_r)) (ret o))))\n"),
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> [("kr-parse: " ++ al_str(al_cdr(Pr)))];
        false ->
            M0 = al_cdr(Pr),
            Lo = xa_air_opt_l_mod(M0),
            M = case al_truthy(xa_air_err_p(Lo)) of
                true -> nil;
                false -> al_cdr(Lo)
            end,
            V1 = case (M =:= nil orelse M =:= []) of
                true -> [nil, nil];
                false -> xa_air_verify_mod_opts(M, true)
            end,
            xa_air_opt_licm_st_fails(
                [
                    xa_air_opt_licm_st_check((not al_null(al_car(V1))), "kr-out-verify"),
                    xa_air_opt_licm_st_check(
                        ((xa_air_opt_kd_rem_st_n(M, "kr_rem_var", "l.urem") =:= 1) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_rem_var", "l.srem") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_rem_var", "l.sar") =:= 0)),
                        "kr-rem-var-urem-floor-fix-folded"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_opt_kd_rem_st_n(M, "kr_rem_const", "l.umulh") =:= 1) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_rem_const", "l.srem") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_rem_const", "l.urem") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_rem_const", "l.mulh") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_rem_const", "l.sar") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_rem_const", "l.shr") =:= 0)),
                        "kr-rem-const-bounded-magic"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_opt_kd_rem_st_n(M, "kr_div_wide", "l.umulh") =:= 1) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_div_wide", "l.sdiv") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_div_wide", "l.udiv") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_div_wide", "l.sub") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_div_wide", "l.add") =:= 0)),
                        "kr-div-wide-fixup-free-magic"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_opt_kd_rem_st_n(M, "kr_rem_signed", "l.umulh") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_rem_signed", "l.urem") =:= 0)),
                        "kr-rem-unbounded-stays-signed"
                    ),
                    xa_air_opt_licm_st_check(
                        case (xa_air_opt_kd_rem_st_n(M, "kr_name_clash", "l.srem") =:= 0) of
                            true ->
                                case (xa_air_opt_kd_rem_st_n(M, "kr_name_clash", "l.shr") >= 1) of
                                    true ->
                                        case (not al_null(xa_air_opt_kd_drw(
                                            "l.srem",
                                            nil,
                                            al_cons(0, 9),
                                            al_cons(100, 100),
                                            "r",
                                            al_put(#{}, "_kdu_q_r", true)
                                        ))) of
                                            true ->
                                                case al_null(al_nth(5, xa_air_opt_kd_drw(
                                                    "l.srem",
                                                    nil,
                                                    al_cons(0, 9),
                                                    al_cons(100, 100),
                                                    "r",
                                                    al_put(#{}, "_kdu_q_r", true)
                                                ))) of
                                                    true ->
                                                        al_nth(5, xa_air_opt_kd_drw("l.srem", nil, al_cons(0, 9), al_cons(100, 100), "r", al_put(#{}, "x", true)));
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        "kr-temp-name-clash-falls-back"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_opt_kd_rem_st_n(M, "kr_small", "l.umulh") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_small", "l.mulh") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_small", "l.srem") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_small", "l.sdiv") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_small", "l.urem") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_small", "l.udiv") =:= 0)),
                        "kr-dividend-below-divisor-folds"
                    ),
                    xa_air_opt_licm_st_check(
                        begin
                            W63 = 9223372036854775807,
                            case (al_car(xa_air_opt_kd_umagic(100, 1023, 0, 18446744073709551616)) =:= 0) of
                                true ->
                                    case al_truthy(xa_air_opt_kd_umagic_ok(100, 1023, [0, 99, 100, 101, 1023])) of
                                        true ->
                                            case al_truthy(xa_air_opt_kd_umagic_ok(7, 1152921504606846975, [0, 6, 7, 8, 1152921504606846975])) of
                                                true ->
                                                    case al_truthy(xa_air_opt_kd_umagic_ok(100, W63, [0, 99, 100, (W63 - 1), W63])) of
                                                        true ->
                                                            case al_null(xa_air_opt_kd_umagic((W63 - 1), W63, 0, 18446744073709551616)) of
                                                                true ->
                                                                    case al_truthy(xa_air_opt_kd_umagic_ok(3, W63, [0, 2, 3, (W63 - 1), W63])) of
                                                                        true ->
                                                                            (al_cdr(xa_air_opt_kd_umagic(100, W63, 0, 18446744073709551616)) >= 9223372036854775808);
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
                        end,
                        "kr-umagic-exact-at-bounds"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_opt_kd_rem_st_n(M, "kr_rem_negd", "l.umulh") =:= 0) andalso
                            (xa_air_opt_kd_rem_st_n(M, "kr_rem_negd", "l.urem") =:= 0)),
                        "kr-rem-neg-divisor-stays-signed"
                    )
                ],
                nil
            )
    end.

%% Phi-translation helpers for R17-2 `xa-air-r17sf-blks-rpo` (drops stale entries naming rebound target params).
% local
% -spec xa_air_r17sf_edge_args(any(), string()) -> any().
xa_air_r17sf_edge_args(Ops, Bnm) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= 'blk-ref') andalso
            (al_str(xa_air_v_op_arg1(al_car(Ops))) =:= Bnm)) of
            true -> xa_air_v_op_arg2(al_car(Ops));
            false -> case (xa_air_v_op_tag(al_car(Ops)) =:= 'sw-arm') of
                true -> xa_air_r17sf_edge_args(al_cons(al_nth(2, al_car(Ops)), al_cdr(Ops)), Bnm);
                false -> xa_air_r17sf_edge_args(al_cdr(Ops), Bnm)
            end
        end
    end.

% local
xa_air_r17sf_edge_map(Ps, Args, M) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> M;
        false ->
            xa_air_r17sf_edge_map(
                al_cdr(Ps),
                al_cdr(Args),
                case (xa_air_v_op_tag(al_car(Args)) =:= var) of
                    true -> al_put(M, xa_air_v_op_arg1(al_car(Args)), xa_air_v_param_name(al_car(Ps)));
                    false -> M
                end
            )
    end.

% local
xa_air_r17sf_xlat_nm(X, Em, Bps) ->
    case (not is_list(X)) of
        true -> X;
        false -> case maps:is_key(X, Em) of
            true -> maps:get(X, Em, nil);
            false -> case (xa_air_r17sp_find_pidx(Bps, X, 0) >= 0) of
                true -> stale;
                false -> X
            end
        end
    end.

% local
% -spec xa_air_r17sf_bp_p(any(), any()) -> boolean().
xa_air_r17sf_bp_p(X, Bps) ->
    (is_list(X) andalso (xa_air_r17sp_find_pidx(Bps, X, 0) >= 0)).

% local
xa_air_r17sf_xlat_ents(Ents, Em, Bps, Acc) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Ents),
            Ev = al_nth(3, E),
            Vv = (xa_air_v_op_tag(Ev) =:= var),
            Vn = case al_truthy(Vv) of
                true -> xa_air_v_op_arg1(Ev);
                false -> nil
            end,
            Eb1 = xa_air_r17sf_xlat_nm(al_nth(0, E), Em, Bps),
            Ei1 = xa_air_r17sf_xlat_nm(al_nth(1, E), Em, Bps),
            Ev1 = case al_truthy(Vv) of
                true -> xa_air_r17sf_xlat_nm(Vn, Em, Bps);
                false -> nil
            end,
            Ne = [
                Eb1,
                Ei1,
                al_nth(2, E),
                case al_truthy(Vv) of
                    true -> [var, Ev1];
                    false -> Ev
                end
            ],
            A1 = case ((Eb1 =:= stale) orelse (Ei1 =:= stale) orelse (Ev1 =:= stale)) of
                true -> Acc;
                false -> al_cons(Ne, Acc)
            end,
            OOk = (not ((Ne =:= E) orelse
    al_truthy(xa_air_r17sf_bp_p(al_nth(0, E), Bps)) orelse
    al_truthy(xa_air_r17sf_bp_p(al_nth(1, E), Bps)) orelse
    al_truthy(xa_air_r17sf_bp_p(Vn, Bps)))),
            xa_air_r17sf_xlat_ents(
                al_cdr(Ents),
                Em,
                Bps,
                case al_truthy(OOk) of
                    true -> al_cons(E, A1);
                    false -> A1
                end
            )
    end.

% local
% -spec xa_air_r17sf_edge_cnt(any(), string(), integer()) -> integer().
xa_air_r17sf_edge_cnt(Ops, Bnm, K) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> K;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= 'blk-ref') andalso
            (al_str(xa_air_v_op_arg1(al_car(Ops))) =:= Bnm)) of
            true -> xa_air_r17sf_edge_cnt(al_cdr(Ops), Bnm, al_wrap((K + 1)));
            false -> case (xa_air_v_op_tag(al_car(Ops)) =:= 'sw-arm') of
                true -> xa_air_r17sf_edge_cnt(al_cons(al_nth(2, al_car(Ops)), al_cdr(Ops)), Bnm, K);
                false -> xa_air_r17sf_edge_cnt(al_cdr(Ops), Bnm, K)
            end
        end
    end.

% -spec xa_air_r17sf_pred_ents(integer(), list(), string(), any(), any()) -> any().
xa_air_r17sf_pred_ents(P, Blks, Bnm, Bps, OutM) ->
    Pe = maps:get(P, OutM, nil),
    case ((Pe =:= nil orelse Pe =:= []) orelse (Bps =:= nil orelse Bps =:= [])) of
        true -> Pe;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, P)),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case (not (xa_air_r17sf_edge_cnt(Tas, Bnm, 0) =:= 1)) of
                true -> nil;
                false ->
                    xa_air_r17sf_xlat_ents(
                        Pe,
                        xa_air_r17sf_edge_map(Bps, xa_air_r17sf_edge_args(Tas, Bnm), #{}),
                        Bps,
                        nil
                    )
            end
    end.

%% R17-6: Small Constant-Trip-Count (2..4) Counted-Loop Full Unroller (`xa-air-opt-r17-unroll-const-fn`).
% local
% -spec xa_air_r17cu_insts_ok_p(list(), integer(), integer()) -> boolean().
xa_air_r17cu_insts_ok_p(Iv, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Iv, I))),
            case ((Op =:= "call") orelse
                (Op =:= "call.u") orelse
                (Op =:= "call.clo") orelse
                (Op =:= "call.ext") orelse
                (Op =:= "call.ext.raw") orelse
                (Op =:= "tailcall")) of
                true -> nil;
                false -> xa_air_r17cu_insts_ok_p(Iv, al_wrap((I + 1)), N)
            end
    end.

%% BFS interior loop body `B` from `body-b`, stopping at `hbid` (<= 24 blocks, <= 80 insts, call-free).
% local
% -spec xa_air_r17cu_bfs(any(), list(), any(), integer(), integer(), any(), integer(), integer()) -> any().
xa_air_r17cu_bfs(Wl, Blks, Bi, Hbid, ExitB, Bset, NbIn, Ni) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> [Bset, Ni];
        false ->
            B = al_car(Wl),
            case ((B =:= Hbid) orelse maps:is_key(B, Bset)) of
                true -> xa_air_r17cu_bfs(al_cdr(Wl), Blks, Bi, Hbid, ExitB, Bset, NbIn, Ni);
                false -> case ((B =:= 0) orelse (B =:= ExitB) orelse (NbIn >= 24)) of
                    true -> nil;
                    false -> Blk = al_at(Blks, B),
                    At = xa_air_blk_attrs(Blk),
                    Iv = xa_air_blk_insts(Blk),
                    N1 = al_wrap((Ni + al_len(Iv))),
                    Tm = xa_air_blk_term(Blk),
                    Top = case (Tm =:= nil orelse Tm =:= []) of
                        true -> "";
                        false -> al_str(xa_air_term_op(Tm))
                    end,
                    case ((N1 > 80) orelse
                        al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                        al_truthy(xa_air_v_has_attr_p(At, "loop-header")) orelse
                        (not al_truthy(xa_air_r17cu_insts_ok_p(Iv, 0, al_len(Iv)))) orelse
                        (not ((Top =:= "jump") orelse
                            (Top =:= "br") orelse
                            (Top =:= "switch") orelse
                            (Top =:= "trap") orelse
                            (Top =:= "unreachable")))) of
                        true -> nil;
                        false ->
                            xa_air_r17cu_bfs(
                                xa_rev_prepend(xa_air_r3db_targs(xa_air_term_args(Tm), Bi, nil), al_cdr(Wl)),
                                Blks,
                                Bi,
                                Hbid,
                                ExitB,
                                al_put(Bset, B, true),
                                al_wrap((NbIn + 1)),
                                N1
                            )
                    end
                end
            end
    end.

%% Inspect terminator edges of block `b` targeting `hnm`, `body-b`, or `bset`; returns `(list lo lbid largs)` or nil.
% local
% -spec xa_air_r17cu_scan_ops(any(), integer(), any(), string(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r17cu_scan_ops(Ops, B, InB, Hnm, BodyB, Bset, Bi, Lo, Lbid, Largs) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> [Lo, Lbid, Largs];
        false ->
            A = al_car(Ops),
            case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                true -> xa_air_r17cu_scan_ops(
                    al_cons(al_nth(2, A), al_cdr(Ops)),
                    B,
                    InB,
                    Hnm,
                    BodyB,
                    Bset,
                    Bi,
                    Lo,
                    Lbid,
                    Largs
                );
                false -> case (xa_air_v_op_tag(A) =:= 'blk-ref') of
                    true -> Tnm = al_str(xa_air_v_op_arg1(A)),
                    Tid = maps:get(Tnm, Bi, nil),
                    Ea = xa_air_v_op_arg2(A),
                    case (((not al_truthy(InB)) andalso
                            (not (Tid =:= nil orelse Tid =:= [])) andalso
                            maps:is_key(Tid, Bset)) orelse
                        (al_truthy(InB) andalso (not (Tid =:= nil orelse Tid =:= [])) andalso (Tid =:= BodyB))) of
                        true -> nil;
                        false -> case (not (Tnm =:= Hnm)) of
                            true -> xa_air_r17cu_scan_ops(al_cdr(Ops), B, InB, Hnm, BodyB, Bset, Bi, Lo, Lbid, Largs);
                            false -> case al_truthy(InB) of
                                true -> case ((Lbid >= 0) orelse (Ea =:= nil orelse Ea =:= [])) of
                                    true -> nil;
                                    false -> xa_air_r17cu_scan_ops(al_cdr(Ops), B, InB, Hnm, BodyB, Bset, Bi, Lo, B, Ea)
                                end;
                                false -> case ((is_list(Ea) andalso Ea =/= []) andalso
                                    (xa_air_v_op_tag(al_car(Ea)) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_car(Ea)))) andalso
                                    (xa_air_v_op_arg1(al_car(Ea)) >= -1048576) andalso
                                    (xa_air_v_op_arg1(al_car(Ea)) =< 1048576) andalso
                                    ((Lo =:= nil orelse Lo =:= []) orelse (Lo =:= xa_air_v_op_arg1(al_car(Ea))))) of
                                    true -> xa_air_r17cu_scan_ops(
                                        al_cdr(Ops),
                                        B,
                                        InB,
                                        Hnm,
                                        BodyB,
                                        Bset,
                                        Bi,
                                        xa_air_v_op_arg1(al_car(Ea)),
                                        Lbid,
                                        Largs
                                    );
                                    false -> nil
                                end
                            end
                        end
                    end;
                    false -> xa_air_r17cu_scan_ops(al_cdr(Ops), B, InB, Hnm, BodyB, Bset, Bi, Lo, Lbid, Largs)
                end
            end
    end.

% local
% -spec xa_air_r17cu_scan_edges(list(), integer(), integer(), integer(), string(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r17cu_scan_edges(Blks, B, Nb, Hbid, Hnm, BodyB, Bset, Bi, Lo, Lbid, Largs) ->
    case (B >= Nb) of
        true -> [Lo, Lbid, Largs];
        false ->
            case (B =:= Hbid) of
                true -> xa_air_r17cu_scan_edges(Blks, al_wrap((B + 1)), Nb, Hbid, Hnm, BodyB, Bset, Bi, Lo, Lbid, Largs);
                false ->
                    Tm = xa_air_blk_term(al_at(Blks, B)),
                    InB = maps:is_key(B, Bset),
                    R = case (Tm =:= nil orelse Tm =:= []) of
                        true -> [Lo, Lbid, Largs];
                        false -> xa_air_r17cu_scan_ops(xa_air_term_args(Tm), B, InB, Hnm, BodyB, Bset, Bi, Lo, Lbid, Largs)
                    end,
                    case (R =:= nil orelse R =:= []) of
                        true -> nil;
                        false ->
                            xa_air_r17cu_scan_edges(
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Hbid,
                                Hnm,
                                BodyB,
                                Bset,
                                Bi,
                                al_nth(0, R),
                                al_nth(1, R),
                                al_nth(2, R)
                            )
                    end
            end
    end.

% local
xa_air_r17cu_add_ps(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_air_r17cu_add_ps(al_cdr(Ps), al_put(M, xa_air_v_param_name(al_car(Ps)), true))
    end.

% local
xa_air_r17cu_add_ds(Ds, M) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> M;
        false -> xa_air_r17cu_add_ds(al_cdr(Ds), al_put(M, xa_air_v_dst_name(al_car(Ds)), true))
    end.

% local
% -spec xa_air_r17cu_add_iv(list(), integer(), integer(), any()) -> any().
xa_air_r17cu_add_iv(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false -> xa_air_r17cu_add_iv(Iv, al_wrap((I + 1)), N, xa_air_r17cu_add_ds(xa_air_inst_dsts(al_at(Iv, I)), M))
    end.

% local
% -spec xa_air_r17cu_body_defs(list(), any(), any()) -> any().
xa_air_r17cu_body_defs(Blks, Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            Blk = al_at(Blks, al_car(Ks)),
            M1 = xa_air_r17cu_add_ps(xa_air_blk_params(Blk), M),
            xa_air_r17cu_body_defs(
                Blks,
                al_cdr(Ks),
                xa_air_r17cu_add_iv(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), M1)
            )
    end.

% local
% -spec xa_air_r17cu_ops_free_p(any(), any()) -> boolean().
xa_air_r17cu_ops_free_p(Ops, BadM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= var) of
                true -> case maps:is_key(xa_air_v_op_arg1(A), BadM) of
                    true -> nil;
                    false -> xa_air_r17cu_ops_free_p(al_cdr(Ops), BadM)
                end;
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r17cu_ops_free_p(xa_append_fast(xa_air_v_op_arg2(A), al_cdr(Ops)), BadM);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r17cu_ops_free_p(al_cons(al_nth(2, A), al_cdr(Ops)), BadM);
                        false -> xa_air_r17cu_ops_free_p(al_cdr(Ops), BadM)
                    end
                end
            end
    end.

% local
% -spec xa_air_r17cu_iv_free_p(list(), integer(), integer(), any()) -> boolean().
xa_air_r17cu_iv_free_p(Iv, I, N, BadM) ->
    case (I >= N) of
        true -> true;
        false ->
            case al_truthy(xa_air_r17cu_ops_free_p(xa_air_inst_args(al_at(Iv, I)), BadM)) of
                true -> xa_air_r17cu_iv_free_p(Iv, al_wrap((I + 1)), N, BadM);
                false -> nil
            end
    end.

% local
% -spec xa_air_r17cu_ext_clean_p(list(), integer(), integer(), integer(), any(), any()) -> boolean().
xa_air_r17cu_ext_clean_p(Blks, B, Nb, Hbid, Bset, BadM) ->
    case (B >= Nb) of
        true -> true;
        false ->
            case ((B =:= Hbid) orelse maps:is_key(B, Bset)) of
                true -> xa_air_r17cu_ext_clean_p(Blks, al_wrap((B + 1)), Nb, Hbid, Bset, BadM);
                false ->
                    Blk = al_at(Blks, B),
                    Iv = xa_air_blk_insts(Blk),
                    Tm = xa_air_blk_term(Blk),
                    case (al_truthy(xa_air_r17cu_iv_free_p(Iv, 0, al_len(Iv), BadM)) andalso
                        ((Tm =:= nil orelse Tm =:= []) orelse
                            al_truthy(xa_air_r17cu_ops_free_p(xa_air_term_args(Tm), BadM)))) of
                        true -> xa_air_r17cu_ext_clean_p(Blks, al_wrap((B + 1)), Nb, Hbid, Bset, BadM);
                        false -> nil
                    end
            end
    end.

% local
% -spec xa_air_r17cu_map_hps(any(), string(), any()) -> any().
xa_air_r17cu_map_hps(Ps, Pfx, Vm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Vm;
        false ->
            Nm = xa_air_v_param_name(al_car(Ps)),
            xa_air_r17cu_map_hps(al_cdr(Ps), Pfx, al_put(Vm, Nm, [var, (Pfx ++ Nm)]))
    end.

% local
% -spec xa_air_r17cu_map_ds(any(), string(), any()) -> any().
xa_air_r17cu_map_ds(Ds, Pfx, Vm) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Vm;
        false ->
            Nm = xa_air_v_dst_name(al_car(Ds)),
            xa_air_r17cu_map_ds(al_cdr(Ds), Pfx, al_put(Vm, Nm, [var, (Pfx ++ Nm)]))
    end.

% local
% -spec xa_air_r17cu_map_iv(list(), integer(), integer(), string(), any()) -> any().
xa_air_r17cu_map_iv(Iv, I, N, Pfx, Vm) ->
    case (I >= N) of
        true -> Vm;
        false ->
            xa_air_r17cu_map_iv(
                Iv,
                al_wrap((I + 1)),
                N,
                Pfx,
                xa_air_r17cu_map_ds(xa_air_inst_dsts(al_at(Iv, I)), Pfx, Vm)
            )
    end.

% local
% -spec xa_air_r17cu_map_blks(list(), any(), string(), any(), any()) -> any().
xa_air_r17cu_map_blks(Blks, Ks, Pfx, Vm, Bm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Vm, Bm);
        false ->
            Blk = al_at(Blks, al_car(Ks)),
            Bnm = al_str(xa_air_blk_name(Blk)),
            Vm2 = xa_air_r17cu_map_iv(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                Pfx,
                xa_air_r17cu_map_hps(xa_air_blk_params(Blk), Pfx, Vm)
            ),
            xa_air_r17cu_map_blks(Blks, al_cdr(Ks), Pfx, Vm2, al_put(Bm, Bnm, (Pfx ++ Bnm)))
    end.

% local
% -spec xa_air_r17cu_iter_maps(list(), any(), string(), string(), integer(), any(), any(), any()) -> any().
xa_air_r17cu_iter_maps(Blks, Ks, Pfx, P0, IvVal, HpsRest, Vmap, Bmap) ->
    xa_air_r17cu_map_blks(
        Blks,
        Ks,
        Pfx,
        xa_air_r17cu_map_hps(HpsRest, Pfx, al_put(Vmap, P0, ['imm-i', IvVal])),
        Bmap
    ).

% local
% -spec xa_air_r17cu_ren_ps(any(), string(), any(), any()) -> any().
xa_air_r17cu_ren_ps(Ps, Pfx, Vm, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Nm = (Pfx ++ xa_air_v_param_name(P)),
            Ty = al_nth(1, P),
            Np = case (xa_list_len(P) >= 3) of
                true -> [Nm, Ty, xa_air_opt_subst_facts(al_nth(2, P), Vm, nil)];
                false -> [Nm, Ty]
            end,
            xa_air_r17cu_ren_ps(al_cdr(Ps), Pfx, Vm, al_cons(Np, Acc))
    end.

% local
% -spec xa_air_r17cu_ren_ds(any(), string(), any()) -> any().
xa_air_r17cu_ren_ds(Ds, Pfx, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ds),
            xa_air_r17cu_ren_ds(al_cdr(Ds), Pfx, al_cons([(Pfx ++ xa_air_v_dst_name(D)), al_nth(1, D)], Acc))
    end.

% local
% -spec xa_air_r17cu_ren_iv(list(), integer(), integer(), string(), any(), any()) -> any().
xa_air_r17cu_ren_iv(Iv, I, N, Pfx, Vm, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            S = xa_air_opt_subst_inst(al_at(Iv, I), Vm),
            xa_air_r17cu_ren_iv(
                Iv,
                al_wrap((I + 1)),
                N,
                Pfx,
                Vm,
                al_cons(xa_air_mk_inst(
                    xa_air_r17cu_ren_ds(xa_air_inst_dsts(S), Pfx, nil),
                    xa_air_inst_op(S),
                    xa_air_inst_args(S),
                    xa_air_inst_facts(S),
                    xa_air_inst_src(S),
                    xa_air_inst_attrs(S)
                ), Acc)
            )
    end.

% local
% -spec xa_air_r17cu_ren_ref(any(), any(), string(), string(), any()) -> any().
xa_air_r17cu_ren_ref(A, Bm, Hnm, NextTgt, FinalIv) ->
    Tnm = al_str(xa_air_v_op_arg1(A)),
    Ea = xa_air_v_op_arg2(A),
    case (Tnm =:= Hnm) of
        true -> [
            'blk-ref',
            NextTgt,
            case (FinalIv =:= nil orelse FinalIv =:= []) of
                true -> al_cdr(Ea);
                false -> al_cons(['imm-i', FinalIv], al_cdr(Ea))
            end
        ];
        false -> case maps:is_key(Tnm, Bm) of
            true -> ['blk-ref', maps:get(Tnm, Bm, nil), Ea];
            false -> A
        end
    end.

% local
% -spec xa_air_r17cu_ren_ops(any(), any(), string(), string(), any(), any()) -> any().
xa_air_r17cu_ren_ops(Ops, Bm, Hnm, NextTgt, FinalIv, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Ops),
            case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                true -> xa_air_r17cu_ren_ops(
                    al_cdr(Ops),
                    Bm,
                    Hnm,
                    NextTgt,
                    FinalIv,
                    al_cons(['sw-arm', al_nth(1, A), xa_air_r17cu_ren_ref(al_nth(2, A), Bm, Hnm, NextTgt, FinalIv)], Acc)
                );
                false -> case (xa_air_v_op_tag(A) =:= 'blk-ref') of
                    true -> xa_air_r17cu_ren_ops(
                        al_cdr(Ops),
                        Bm,
                        Hnm,
                        NextTgt,
                        FinalIv,
                        al_cons(xa_air_r17cu_ren_ref(A, Bm, Hnm, NextTgt, FinalIv), Acc)
                    );
                    false -> xa_air_r17cu_ren_ops(al_cdr(Ops), Bm, Hnm, NextTgt, FinalIv, al_cons(A, Acc))
                end
            end
    end.

% local
% -spec xa_air_r17cu_clone_iter(list(), any(), integer(), any(), string(), any(), any(), string(), string(), any(), any()) -> any().
xa_air_r17cu_clone_iter(Blks, Ks, BodyB, HpsRest, Pfx, Vm, Bm, Hnm, NextTgt, FinalIv, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            B = al_car(Ks),
            Blk = al_at(Blks, B),
            Bnm = maps:get(al_str(xa_air_blk_name(Blk)), Bm, nil),
            Ps = xa_air_r17cu_ren_ps(
                case (B =:= BodyB) of
                    true -> HpsRest;
                    false -> xa_air_blk_params(Blk)
                end,
                Pfx,
                Vm,
                nil
            ),
            Niv = xa_air_r17cu_ren_iv(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Pfx, Vm, nil),
            Tm0 = xa_air_opt_subst_term(xa_air_blk_term(Blk), Vm),
            Ntm = xa_air_mk_term(
                xa_air_term_op(Tm0),
                xa_air_r17cu_ren_ops(xa_air_term_args(Tm0), Bm, Hnm, NextTgt, FinalIv, nil),
                xa_air_term_src(Tm0),
                xa_air_term_attrs(Tm0)
            ),
            xa_air_r17cu_clone_iter(
                Blks,
                al_cdr(Ks),
                BodyB,
                HpsRest,
                Pfx,
                Vm,
                Bm,
                Hnm,
                NextTgt,
                FinalIv,
                al_cons(xa_air_mk_blk(0, Bnm, Ps, Niv, Ntm, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

% local
% -spec xa_air_r17cu_clone_all(list(), any(), integer(), string(), string(), any(), integer(), integer(), integer(), integer(), string(), string(), any()) -> any().
xa_air_r17cu_clone_all(Blks, Ks, BodyB, BodyNm, P0, HpsRest, Lo, Step, K, Trip, Hnm, BasePfx, Acc) ->
    case (K >= Trip) of
        true -> lists:reverse(Acc);
        false ->
            Pfx = (BasePfx ++ (al_str(K) ++ "_")),
            Mps = xa_air_r17cu_iter_maps(Blks, Ks, Pfx, P0, al_wrap((Lo + al_wrap((K * Step)))), HpsRest, #{}, #{}),
            LastP = (al_wrap((K + 1)) =:= Trip),
            NextTgt = case al_truthy(LastP) of
                true -> Hnm;
                false -> (BasePfx ++ (al_str(al_wrap((K + 1))) ++ ("_" ++ BodyNm)))
            end,
            FinalIv = case al_truthy(LastP) of
                true -> al_wrap((Lo + al_wrap((Trip * Step))));
                false -> nil
            end,
            xa_air_r17cu_clone_all(
                Blks,
                Ks,
                BodyB,
                BodyNm,
                P0,
                HpsRest,
                Lo,
                Step,
                al_wrap((K + 1)),
                Trip,
                Hnm,
                BasePfx,
                xa_air_r17cu_clone_iter(
                    Blks,
                    Ks,
                    BodyB,
                    HpsRest,
                    Pfx,
                    al_car(Mps),
                    al_cdr(Mps),
                    Hnm,
                    NextTgt,
                    FinalIv,
                    Acc
                )
            )
    end.

% local
xa_air_r17cu_drop_lh(At, Acc) ->
    case (At =:= nil orelse At =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_str(al_car(At)) =:= "loop-header") of
            true -> xa_air_r17cu_drop_lh(al_cdr(At), Acc);
            false -> xa_air_r17cu_drop_lh(al_cdr(At), al_cons(al_car(At), Acc))
        end
    end.

% local
% -spec xa_air_r17cu_rw_outer(list(), integer(), integer(), integer(), string(), any(), any(), string(), any()) -> any().
xa_air_r17cu_rw_outer(Blks, B, Nb, Hbid, Hnm, Bset, ExitRef, B0Nm, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            case maps:is_key(B, Bset) of
                true -> xa_air_r17cu_rw_outer(Blks, al_wrap((B + 1)), Nb, Hbid, Hnm, Bset, ExitRef, B0Nm, Acc);
                false -> case (B =:= Hbid) of
                    true -> Blk = al_at(Blks, B),
                    xa_air_r17cu_rw_outer(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Hbid,
                        Hnm,
                        Bset,
                        ExitRef,
                        B0Nm,
                        al_cons(xa_air_mk_blk(
                            0,
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            al_vec([]),
                            xa_air_mk_term("jump", [ExitRef], nil, nil),
                            xa_air_r17cu_drop_lh(xa_air_blk_attrs(Blk), nil)
                        ), Acc)
                    );
                    false -> Blk_1 = al_at(Blks, B),
                    Tm = xa_air_blk_term(Blk_1),
                    Ntm = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false ->
                            xa_air_mk_term(
                                xa_air_term_op(Tm),
                                xa_air_r17cu_ren_ops(xa_air_term_args(Tm), #{}, Hnm, B0Nm, nil, nil),
                                xa_air_term_src(Tm),
                                xa_air_term_attrs(Tm)
                            )
                    end,
                    xa_air_r17cu_rw_outer(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Hbid,
                        Hnm,
                        Bset,
                        ExitRef,
                        B0Nm,
                        al_cons(xa_air_mk_blk(
                            0,
                            xa_air_blk_name(Blk_1),
                            xa_air_blk_params(Blk_1),
                            xa_air_blk_insts(Blk_1),
                            Ntm,
                            xa_air_blk_attrs(Blk_1)
                        ), Acc)
                    )
                end
            end
    end.

%% Find first unrollable small constant-trip-count (2..4) loop header in `b..nb-1` and unroll it, or return `fn`.
% local
% -spec xa_air_r17cu_try_blks(any(), list(), integer(), integer(), any(), any(), integer()) -> any().
xa_air_r17cu_try_blks(Fn, Blks, B, Nb, Bi, DefM, Uid) ->
    case (B >= Nb) of
        true -> Fn;
        false ->
            Blk = al_at(Blks, B),
            At = xa_air_blk_attrs(Blk),
            Hps = xa_air_blk_params(Blk),
            Hiv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case ((B =:= 0) orelse
                (not al_truthy(xa_air_v_has_attr_p(At, "loop-header"))) orelse
                al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                al_truthy(xa_air_v_has_attr_p(At, "cold")) orelse
                (Hps =:= nil orelse Hps =:= []) orelse
                (not (al_len(Hiv) =:= 1)) orelse
                (Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                (not (xa_list_len(Tas) =:= 3)) orelse
                (not (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) orelse
                (not (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) orelse
                (not (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref'))) of
                true -> xa_air_r17cu_try_blks(Fn, Blks, al_wrap((B + 1)), Nb, Bi, DefM, Uid);
                false ->
                    P0 = xa_air_v_param_name(al_car(Hps)),
                    P0Ty = al_str(al_nth(1, al_car(Hps))),
                    Cins = al_at(Hiv, 0),
                    Cop = al_str(xa_air_inst_op(Cins)),
                    Cas = xa_air_inst_args(Cins),
                    Cds = xa_air_inst_dsts(Cins),
                    Cnm = case (is_list(Cds) andalso Cds =/= []) of
                        true -> xa_air_v_dst_name(al_car(Cds));
                        false -> ""
                    end,
                    IsGe = (Cop =:= "l.ge"),
                    IsLt = (Cop =:= "l.lt"),
                    CmpOk = case (P0Ty =:= "i64") of
                        true ->
                            case (al_truthy(IsGe) orelse al_truthy(IsLt)) of
                                true ->
                                    case (Cnm =:= xa_air_v_op_arg1(al_nth(0, Tas))) of
                                        true ->
                                            case (xa_list_len(Cas) =:= 2) of
                                                true ->
                                                    case (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) of
                                                        true ->
                                                            case (xa_air_v_op_arg1(al_nth(0, Cas)) =:= P0) of
                                                                true ->
                                                                    case (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') of
                                                                        true ->
                                                                            case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) of
                                                                                true ->
                                                                                    (xa_air_v_op_arg1(al_nth(1, Cas)) =< 1048576);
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
                    end,
                    case (not al_truthy(CmpOk)) of
                        true -> xa_air_r17cu_try_blks(Fn, Blks, al_wrap((B + 1)), Nb, Bi, DefM, Uid);
                        false ->
                            Hi = xa_air_v_op_arg1(al_nth(1, Cas)),
                            Hnm = al_str(xa_air_blk_name(Blk)),
                            ExitRef = case al_truthy(IsGe) of
                                true -> al_nth(1, Tas);
                                false -> al_nth(2, Tas)
                            end,
                            BodyRef = case al_truthy(IsGe) of
                                true -> al_nth(2, Tas);
                                false -> al_nth(1, Tas)
                            end,
                            ExitB = maps:get(al_str(xa_air_v_op_arg1(ExitRef)), Bi, nil),
                            BodyB = maps:get(al_str(xa_air_v_op_arg1(BodyRef)), Bi, nil),
                            OkT = case (not (ExitB =:= nil orelse ExitB =:= [])) of
                                true ->
                                    case (not (BodyB =:= nil orelse BodyB =:= [])) of
                                        true ->
                                            case (not (ExitB =:= B)) of
                                                true ->
                                                    case (not (BodyB =:= B)) of
                                                        true ->
                                                            case (not (ExitB =:= BodyB)) of
                                                                true ->
                                                                    case al_null(xa_air_v_op_arg2(BodyRef)) of
                                                                        true ->
                                                                            case al_null(xa_air_blk_params(al_at(Blks, BodyB))) of
                                                                                true ->
                                                                                    xa_air_r17cu_ops_free_p([ExitRef], al_put(#{}, Cnm, true));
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
                            Bf = case al_truthy(OkT) of
                                true -> xa_air_r17cu_bfs([BodyB], Blks, Bi, B, ExitB, #{}, 0, 0);
                                false -> nil
                            end,
                            case (Bf =:= nil orelse Bf =:= []) of
                                true -> xa_air_r17cu_try_blks(Fn, Blks, al_wrap((B + 1)), Nb, Bi, DefM, Uid);
                                false ->
                                    Bset = al_nth(0, Bf),
                                    Er = xa_air_r17cu_scan_edges(Blks, 0, Nb, B, Hnm, BodyB, Bset, Bi, nil, -1, nil),
                                    Lo = case (Er =:= nil orelse Er =:= []) of
                                        true -> nil;
                                        false -> al_nth(0, Er)
                                    end,
                                    Lbid = case (Er =:= nil orelse Er =:= []) of
                                        true -> -1;
                                        false -> al_nth(1, Er)
                                    end,
                                    Largs = case (Er =:= nil orelse Er =:= []) of
                                        true -> nil;
                                        false -> al_nth(2, Er)
                                    end,
                                    Step = case ((not (Lo =:= nil orelse Lo =:= [])) andalso
                                        (Lbid >= 0) andalso
                                        (al_str(xa_air_term_op(xa_air_blk_term(al_at(Blks, Lbid)))) =:= "jump") andalso
                                        (xa_list_len(Largs) =:= xa_list_len(Hps)) andalso
                                        (xa_air_v_op_tag(al_car(Largs)) =:= var)) of
                                        true ->
                                            Sins = maps:get(xa_air_v_op_arg1(al_car(Largs)), DefM, nil),
                                            Sop = case (Sins =:= nil orelse Sins =:= []) of
                                                true -> "";
                                                false -> al_str(xa_air_inst_op(Sins))
                                            end,
                                            Sas = case (Sins =:= nil orelse Sins =:= []) of
                                                true -> nil;
                                                false -> xa_air_inst_args(Sins)
                                            end,
                                            case ((Sop =:= "l.add") andalso
                                                (xa_list_len(Sas) =:= 2) andalso
                                                (xa_air_v_op_tag(al_nth(0, Sas)) =:= var) andalso
                                                (xa_air_v_op_arg1(al_nth(0, Sas)) =:= P0) andalso
                                                (xa_air_v_op_tag(al_nth(1, Sas)) =:= 'imm-i') andalso
                                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Sas))))) of
                                                true -> xa_air_v_op_arg1(al_nth(1, Sas));
                                                false -> case ((Sop =:= "l.add") andalso
                                                    (xa_list_len(Sas) =:= 2) andalso
                                                    (xa_air_v_op_tag(al_nth(1, Sas)) =:= var) andalso
                                                    (xa_air_v_op_arg1(al_nth(1, Sas)) =:= P0) andalso
                                                    (xa_air_v_op_tag(al_nth(0, Sas)) =:= 'imm-i') andalso
                                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, Sas))))) of
                                                    true -> xa_air_v_op_arg1(al_nth(0, Sas));
                                                    false -> 0
                                                end
                                            end;
                                        false -> 0
                                    end,
                                    Trip = case ((Step > 0) andalso (Step =< 64) andalso (Lo < Hi)) of
                                        true -> al_wrap((al_div(al_wrap((al_wrap((Hi - Lo)) - 1)), Step) + 1));
                                        false -> 0
                                    end,
                                    Ks = maps:keys(Bset),
                                    Bdefs = case ((Trip >= 2) andalso (Trip =< 4)) of
                                        true -> xa_air_r17cu_body_defs(Blks, Ks, al_put(#{}, Cnm, true));
                                        false -> nil
                                    end,
                                    case ((Bdefs =:= nil orelse Bdefs =:= []) orelse
                                        (not al_truthy(xa_air_r17cu_ext_clean_p(Blks, 0, Nb, B, Bset, Bdefs))) orelse
                                        (not al_truthy(xa_air_r17cu_ext_clean_p(Blks, 0, Nb, B, #{}, al_put(#{}, Cnm, true)))) orelse
                                        (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, al_put(#{}, P0, ['imm-i', Lo]))))) of
                                        true -> xa_air_r17cu_try_blks(Fn, Blks, al_wrap((B + 1)), Nb, Bi, DefM, Uid);
                                        false ->
                                            BodyNm = al_str(xa_air_blk_name(al_at(Blks, BodyB))),
                                            BasePfx = xa_air_r17cu_fresh_pfx(("_cu" ++ al_str(Uid) ++ "_"), BodyNm, Bi, xa_air_fn_valtbl(Fn), 0),
                                            Clones = xa_air_r17cu_clone_all(
                                                Blks,
                                                Ks,
                                                BodyB,
                                                BodyNm,
                                                P0,
                                                al_cdr(Hps),
                                                Lo,
                                                Step,
                                                0,
                                                Trip,
                                                Hnm,
                                                BasePfx,
                                                nil
                                            ),
                                            Outer = xa_air_r17cu_rw_outer(Blks, 0, Nb, B, Hnm, Bset, ExitRef, (BasePfx ++ ("0_" ++ BodyNm)), nil),
                                            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, xa_air_list_to_vec(xa_append_fast(Outer, Clones))))
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r17cu_fresh_pfx(string(), string(), any(), any(), integer()) -> string().
xa_air_r17cu_fresh_pfx(Stem, BodyNm, Bi, Vt, K) ->
    Pfx = (Stem ++ (al_str(K) ++ "_")),
    Probe = (Pfx ++ ("0_" ++ BodyNm)),
    case (maps:is_key(Probe, Bi) orelse maps:is_key(Probe, Vt)) of
        true -> xa_air_r17cu_fresh_pfx(Stem, BodyNm, Bi, Vt, al_wrap((K + 1)));
        false -> Pfx
    end.

% local
% -spec xa_air_r17cu_rounds(any(), integer(), integer()) -> any().
xa_air_r17cu_rounds(Fn, Rem, Uid) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            F1 = xa_air_r17cu_try_blks(
                Fn,
                Blks,
                1,
                Nb,
                xa_air_fn_blkidx(Fn),
                al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
                Uid
            ),
            case (F1 =:= Fn) of
                true -> Fn;
                false -> xa_air_r17cu_rounds(F1, al_wrap((Rem - 1)), al_wrap((Uid + 1)))
            end
    end.

%% Unroll up to 8 small constant-trip-count (`2..4`) counted loops in `fn` (skipped on `opt-size`).
xa_air_opt_r17_unroll_const_fn(Fn) ->
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "opt-size"))) of
        true -> Fn;
        false -> xa_air_r17cu_rounds(Fn, 8, 0)
    end.

%% Extract the known tagged-fixnum `i64` bit word of `val` operand `op` via `def-m`, or nil.
% local
xa_air_r17us_fix_word(Op, DefM) ->
    case (not (xa_air_v_op_tag(Op) =:= var)) of
        true -> nil;
        false ->
            Ins = maps:get(xa_air_v_op_arg1(Op), DefM, nil),
            Iop = case (Ins =:= nil orelse Ins =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Ins))
            end,
            Ias = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ins)
            end,
            case ((Iop =:= "l.fix.word") andalso (xa_list_len(Ias) =:= 1)) of
                true -> al_nth(0, Ias);
                false -> case ((Iop =:= "h.const") andalso
                    (xa_list_len(Ias) =:= 1) andalso
                    (xa_air_v_op_tag(al_nth(0, Ias)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, Ias)))) andalso
                    (xa_air_v_op_arg1(al_nth(0, Ias)) >= -1048576) andalso
                    (xa_air_v_op_arg1(al_nth(0, Ias)) =< 1048576)) of
                    true -> ['imm-i', al_wrap((xa_air_v_op_arg1(al_nth(0, Ias)) bsl 3))];
                    false -> nil
                end
            end
    end.

%% Step 1: hoist untagged `i64` select alongside `val` `(l.select c a b)` and map `(l.val.bits v_sel) -> _r17us_`.
% local
% -spec xa_air_r17us_hoist_iv(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r17us_hoist_iv(Iv, I, N, DefM, Vt, SelW, SubM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                SelW,
                SubM,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case ((Op =:= "l.select") andalso
                (xa_list_len(As) =:= 3) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (al_str(al_nth(1, al_car(Ds))) =:= "val") andalso
                al_null(xa_air_inst_attrs(Ins))) of
                true -> Wa = xa_air_r17us_fix_word(al_nth(1, As), DefM),
                Wb = case (Wa =:= nil orelse Wa =:= []) of
                    true -> nil;
                    false -> xa_air_r17us_fix_word(al_nth(2, As), DefM)
                end,
                Dnm = xa_air_v_dst_name(al_car(Ds)),
                case ((Wb =:= nil orelse Wb =:= []) orelse maps:is_key(Dnm, SelW)) of
                    true -> xa_air_r17us_hoist_iv(Iv, al_wrap((I + 1)), N, DefM, Vt, SelW, SubM, al_cons(Ins, Acc), Chg);
                    false ->
                        Wnm = xa_air_opt_loop_fresh_blk("_r17us_", Dnm, 0, Vt, #{}),
                        Wins = xa_air_mk_inst([[Wnm, "i64"]], "l.select", [al_nth(0, As), Wa, Wb], nil, nil, nil),
                        xa_air_r17us_hoist_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            DefM,
                            Vt,
                            al_put(SelW, Dnm, Wnm),
                            SubM,
                            [Wins | al_cons(Ins, Acc)],
                            true
                        )
                end;
                false -> case ((Op =:= "l.val.bits") andalso
                    (xa_list_len(As) =:= 1) andalso
                    (is_list(Ds) andalso Ds =/= []) andalso
                    al_null(al_cdr(Ds)) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    al_null(xa_air_inst_facts(Ins)) andalso
                    al_null(xa_air_inst_attrs(Ins))) of
                    true -> V = xa_air_v_op_arg1(al_nth(0, As)),
                    Fw = case maps:is_key(V, SelW) of
                        true -> [var, maps:get(V, SelW, nil)];
                        false -> xa_air_r17us_fix_word(al_nth(0, As), DefM)
                    end,
                    case (Fw =:= nil orelse Fw =:= []) of
                        true -> xa_air_r17us_hoist_iv(Iv, al_wrap((I + 1)), N, DefM, Vt, SelW, SubM, al_cons(Ins, Acc), Chg);
                        false ->
                            xa_air_r17us_hoist_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                DefM,
                                Vt,
                                SelW,
                                al_put(SubM, xa_air_v_dst_name(al_car(Ds)), Fw),
                                Acc,
                                true
                            )
                    end;
                    false -> xa_air_r17us_hoist_iv(Iv, al_wrap((I + 1)), N, DefM, Vt, SelW, SubM, al_cons(Ins, Acc), Chg)
                end
            end
    end.

% local
% -spec xa_air_r17us_hoist_blks(any(), list(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r17us_hoist_blks(Rpo, Blks, DefM, Vt, SelW, SubM, Edits, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [xa_air_r2_apply_edits(Blks, 0, al_len(Blks), Edits, nil), SubM, Chg];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            R = xa_air_r17us_hoist_iv(Iv, 0, al_len(Iv), DefM, Vt, SelW, #{}, nil, nil),
            Bchg = al_nth(3, R),
            Edits1 = case al_truthy(Bchg) of
                true ->
                    al_put(Edits, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_nth(0, R),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
                false -> Edits
            end,
            Sm1 = case (al_len(al_nth(2, R)) =:= 0) of
                true -> SubM;
                false -> xa_air_r2m_merge_map(maps:keys(al_nth(2, R)), al_nth(2, R), SubM)
            end,
            xa_air_r17us_hoist_blks(
                al_cdr(Rpo),
                Blks,
                DefM,
                Vt,
                al_nth(1, R),
                Sm1,
                Edits1,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Bchg end
            )
    end.

%% Helper: match `(var v)` mapped in `unsc-m` (`v -> (unscaled-var . (lo . hi))`) OR `(imm-i 8*K)`.
% local
xa_air_r17us_unsc_op(Op, UnscM) ->
    case ((xa_air_v_op_tag(Op) =:= 'imm-i') andalso
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Op))) andalso
        ((xa_air_v_op_arg1(Op) band 7) =:= 0) andalso
        (xa_air_v_op_arg1(Op) >= -8388608) andalso
        (xa_air_v_op_arg1(Op) =< 8388608)) of
        true -> K = (xa_air_v_op_arg1(Op) bsr 3),
        [['imm-i', K], K, K];
        false -> case ((xa_air_v_op_tag(Op) =:= var) andalso maps:is_key(xa_air_v_op_arg1(Op), UnscM)) of
            true -> maps:get(xa_air_v_op_arg1(Op), UnscM, nil);
            false -> nil
        end
    end.

%% Step 2: unscale `shl 3` chains (`l.add 8*D`, `l.gt 8*C`, `l.select 8*K`, `l.sar 3`), CSE duplicate `l.select`,
%% and track exact `[lo, hi]` intervals to fold provably-true `l.ge _ -2^31` & `sext(trunc(v)) == v` branches.
% local
% -spec xa_air_r17us_unsc_iv(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r17us_unsc_iv(Iv, I, N, Vt, UnscM, RngM, GtM, TruM, SelM, SubM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                UnscM,
                RngM,
                GtM,
                TruM,
                SelM,
                SubM,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dnm = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> ""
            end,
            D64 = ((not (Dnm =:= "")) andalso (al_str(al_nth(1, al_car(Ds))) =:= "i64")),
            case ((Op =:= "l.sext") andalso
                (xa_list_len(As) =:= 2) andalso
                al_truthy(D64) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i32")) of
                true -> Rm1 = al_put(RngM, Dnm, al_cons(-2147483648, 2147483647)),
                Rm2 = case ((xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    maps:is_key(("tr:" ++ xa_air_v_op_arg1(al_nth(1, As))), RngM)) of
                    true -> al_put(Rm1, ("sx:" ++ Dnm), maps:get(("tr:" ++ xa_air_v_op_arg1(al_nth(1, As))), RngM, nil));
                    false -> Rm1
                end,
                xa_air_r17us_unsc_iv(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    Vt,
                    UnscM,
                    Rm2,
                    GtM,
                    TruM,
                    SelM,
                    SubM,
                    al_cons(Ins, Acc),
                    Chg
                );
                false -> case ((Op =:= "l.shl") andalso
                    (xa_list_len(As) =:= 2) andalso
                    al_truthy(D64) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= 3) andalso
                    maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), RngM) andalso
                    al_truthy(begin
                        Rg = maps:get(xa_air_v_op_arg1(al_nth(0, As)), RngM, nil),
                        ((al_car(Rg) >= -1152921504606846976) andalso (al_cdr(Rg) =< 1152921504606846975))
                    end)) of
                    true -> Rg_1 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), RngM, nil),
                    Lo = al_car(Rg_1),
                    Hi = al_cdr(Rg_1),
                    Rm1_1 = case ((Lo >= 0) andalso (Hi =< 67108864)) of
                        true -> al_put(RngM, Dnm, al_cons(al_wrap((Lo bsl 3)), al_wrap((Hi bsl 3))));
                        false -> RngM
                    end,
                    xa_air_r17us_unsc_iv(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Vt,
                        al_put(UnscM, Dnm, [al_nth(0, As), Lo, Hi]),
                        Rm1_1,
                        GtM,
                        TruM,
                        SelM,
                        SubM,
                        al_cons(Ins, Acc),
                        Chg
                    );
                    false -> case ((Op =:= "l.shl") andalso
                        (xa_list_len(As) =:= 2) andalso
                        al_truthy(D64) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 6) andalso
                        al_null(xa_air_inst_facts(Ins)) andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), RngM) andalso
                        (al_car(maps:get(xa_air_v_op_arg1(al_nth(0, As)), RngM, nil)) >= -2147483648) andalso
                        (al_cdr(maps:get(xa_air_v_op_arg1(al_nth(0, As)), RngM, nil)) =< 2147483647)) of
                        true -> S3 = xa_air_opt_loop_fresh_blk("_r17s3_", Dnm, 0, Vt, #{}),
                        I3 = xa_air_mk_inst([[S3, "i64"]], "l.shl", [al_nth(0, As), ['imm-i', 3]], nil, nil, nil),
                        V0 = xa_air_v_op_arg1(al_nth(0, As)),
                        Rg_2 = maps:get(V0, RngM, nil),
                        Lo3 = al_wrap((al_car(Rg_2) bsl 3)),
                        Hi3 = al_wrap((al_cdr(Rg_2) bsl 3)),
                        xa_air_r17us_unsc_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Vt,
                            al_put(UnscM, Dnm, [[var, S3], Lo3, Hi3]),
                            al_put(RngM, S3, al_cons(Lo3, Hi3)),
                            GtM,
                            TruM,
                            SelM,
                            SubM,
                            [Ins | al_cons(I3, Acc)],
                            true
                        );
                        false -> case ((Op =:= "l.add") andalso
                            (xa_list_len(As) =:= 2) andalso
                            al_truthy(D64) andalso
                            al_null(xa_air_inst_facts(Ins)) andalso
                            (((xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), UnscM) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) orelse
                                ((xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), UnscM) andalso
                                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i')))) of
                            true -> V0p = (xa_air_v_op_tag(al_nth(0, As)) =:= var),
                            Vnm = xa_air_v_op_arg1(
                                case al_truthy(V0p) of
                                    true -> al_nth(0, As);
                                    false -> al_nth(1, As)
                                end
                            ),
                            K8 = xa_air_v_op_arg1(
                                case al_truthy(V0p) of
                                    true -> al_nth(1, As);
                                    false -> al_nth(0, As)
                                end
                            ),
                            Ui = maps:get(Vnm, UnscM, nil),
                            case (al_truthy(xa_air_s3_fixnum_p(K8)) andalso
                                ((K8 band 7) =:= 0) andalso
                                (K8 >= -8192) andalso
                                (K8 =< 8192) andalso
                                (al_nth(1, Ui) >= -1099511627776) andalso
                                (al_nth(2, Ui) =< 1099511627776)) of
                                true ->
                                    D = (K8 bsr 3),
                                    Lo1 = (al_nth(1, Ui) + D),
                                    Hi1 = (al_nth(2, Ui) + D),
                                    Unm = xa_air_opt_loop_fresh_blk("_r17ua_", Dnm, 0, Vt, #{}),
                                    Uins = xa_air_mk_inst([[Unm, "i64"]], "l.add", [al_nth(0, Ui), ['imm-i', D]], nil, nil, nil),
                                    xa_air_r17us_unsc_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        Vt,
                                        al_put(UnscM, Dnm, [[var, Unm], Lo1, Hi1]),
                                        al_put(RngM, Unm, al_cons(Lo1, Hi1)),
                                        GtM,
                                        TruM,
                                        SelM,
                                        SubM,
                                        [Ins | al_cons(Uins, Acc)],
                                        true
                                    );
                                false ->
                                    xa_air_r17us_unsc_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        Vt,
                                        UnscM,
                                        RngM,
                                        GtM,
                                        TruM,
                                        SelM,
                                        SubM,
                                        al_cons(Ins, Acc),
                                        Chg
                                    )
                            end;
                            false -> case ((Op =:= "l.add") andalso
                                (xa_list_len(As) =:= 2) andalso
                                al_truthy(D64) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), RngM) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) >= -1024) andalso
                                (xa_air_v_op_arg1(al_nth(1, As)) =< 1024) andalso
                                al_truthy(begin
                                    Rg_3 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), RngM, nil),
                                    ((al_car(Rg_3) >= -4611686018427387904) andalso (al_cdr(Rg_3) =< 4611686018427387903))
                                end)) of
                                true -> Rg_4 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), RngM, nil),
                                D_1 = xa_air_v_op_arg1(al_nth(1, As)),
                                xa_air_r17us_unsc_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    Vt,
                                    UnscM,
                                    al_put(RngM, Dnm, al_cons((al_car(Rg_4) + D_1), (al_cdr(Rg_4) + D_1))),
                                    GtM,
                                    TruM,
                                    SelM,
                                    SubM,
                                    al_cons(Ins, Acc),
                                    Chg
                                );
                                false -> case ((Op =:= "l.gt") andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    (not (Dnm =:= "")) andalso
                                    al_null(xa_air_inst_facts(Ins)) andalso
                                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                    (al_str(xa_air_v_op_type(al_nth(0, As), Vt)) =:= "i64") andalso
                                    maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), UnscM) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                    ((xa_air_v_op_arg1(al_nth(1, As)) band 7) =:= 0) andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) >= -8388608) andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) =< 8388608)) of
                                    true -> Vnm_1 = xa_air_v_op_arg1(al_nth(0, As)),
                                    Ui_1 = maps:get(Vnm_1, UnscM, nil),
                                    C = (xa_air_v_op_arg1(al_nth(1, As)) bsr 3),
                                    Nins = xa_air_mk_inst(Ds, "l.gt", [al_nth(0, Ui_1), ['imm-i', C]], nil, xa_air_inst_src(Ins), nil),
                                    Unm_1 = case (xa_air_v_op_tag(al_nth(0, Ui_1)) =:= var) of
                                        true -> xa_air_v_op_arg1(al_nth(0, Ui_1));
                                        false -> Vnm_1
                                    end,
                                    xa_air_r17us_unsc_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        Vt,
                                        UnscM,
                                        RngM,
                                        al_put(al_put(GtM, Dnm, al_cons(Vnm_1, C)), ("u:" ++ Dnm), al_cons(Unm_1, C)),
                                        TruM,
                                        SelM,
                                        SubM,
                                        al_cons(Nins, Acc),
                                        true
                                    );
                                    false -> case ((Op =:= "l.select") andalso
                                        (xa_list_len(As) =:= 3) andalso
                                        al_truthy(D64) andalso
                                        al_null(xa_air_inst_facts(Ins))) of
                                        true -> Ua = xa_air_r17us_unsc_op(al_nth(1, As), UnscM),
                                        Ub = xa_air_r17us_unsc_op(al_nth(2, As), UnscM),
                                        AOp = case ((xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                            maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), SubM)) of
                                            true -> maps:get(xa_air_v_op_arg1(al_nth(1, As)), SubM, nil);
                                            false -> al_nth(1, As)
                                        end,
                                        BOp = case ((xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                                            maps:is_key(xa_air_v_op_arg1(al_nth(2, As)), SubM)) of
                                            true -> maps:get(xa_air_v_op_arg1(al_nth(2, As)), SubM, nil);
                                            false -> al_nth(2, As)
                                        end,
                                        Ckey = [al_nth(0, As), AOp, BOp],
                                        case maps:is_key(Ckey, SelM) of
                                            true -> Hit = maps:get(Ckey, SelM, nil),
                                            Hn = al_car(Hit),
                                            Hr = al_cdr(Hit),
                                            xa_air_r17us_unsc_iv(
                                                Iv,
                                                al_wrap((I + 1)),
                                                N,
                                                Vt,
                                                UnscM,
                                                case (Hr =:= nil orelse Hr =:= []) of
                                                    true -> RngM;
                                                    false -> al_put(RngM, Dnm, Hr)
                                                end,
                                                GtM,
                                                TruM,
                                                SelM,
                                                al_put(SubM, Dnm, [var, Hn]),
                                                Acc,
                                                true
                                            );
                                            false -> case ((not (Ua =:= nil orelse Ua =:= [])) andalso (not (Ub =:= nil orelse Ub =:= []))) of
                                                true -> Gi = case (xa_air_v_op_tag(al_nth(0, As)) =:= var) of
                                                    true -> maps:get(xa_air_v_op_arg1(al_nth(0, As)), GtM, nil);
                                                    false -> nil
                                                end,
                                                BHi = case ((not (Gi =:= nil orelse Gi =:= [])) andalso
                                                    (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                                                    (al_car(Gi) =:= xa_air_v_op_arg1(al_nth(2, As))) andalso
                                                    (al_cdr(Gi) < al_nth(2, Ub))) of
                                                    true -> al_cdr(Gi);
                                                    false -> al_nth(2, Ub)
                                                end,
                                                Lo_1 = case (al_nth(1, Ua) < al_nth(1, Ub)) of
                                                    true -> al_nth(1, Ua);
                                                    false -> al_nth(1, Ub)
                                                end,
                                                Hi_1 = case (al_nth(2, Ua) > BHi) of
                                                    true -> al_nth(2, Ua);
                                                    false -> BHi
                                                end,
                                                Unm_2 = xa_air_opt_loop_fresh_blk("_r17ue_", Dnm, 0, Vt, #{}),
                                                Ukey = [al_nth(0, As), al_nth(0, Ua), al_nth(0, Ub)],
                                                Uins_1 = xa_air_mk_inst(
                                                    [[Unm_2, "i64"]],
                                                    "l.select",
                                                    [al_nth(0, As), al_nth(0, Ua), al_nth(0, Ub)],
                                                    nil,
                                                    nil,
                                                    nil
                                                ),
                                                xa_air_r17us_unsc_iv(
                                                    Iv,
                                                    al_wrap((I + 1)),
                                                    N,
                                                    Vt,
                                                    al_put(UnscM, Dnm, [[var, Unm_2], Lo_1, Hi_1]),
                                                    al_put(RngM, Unm_2, al_cons(Lo_1, Hi_1)),
                                                    GtM,
                                                    TruM,
                                                    al_put(SelM, Ukey, [Unm_2 | al_cons(Lo_1, Hi_1)]),
                                                    SubM,
                                                    [Ins | al_cons(Uins_1, Acc)],
                                                    true
                                                );
                                                false -> case ((xa_air_v_op_tag(AOp) =:= 'imm-i') andalso
                                                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(AOp))) andalso
                                                    (xa_air_v_op_tag(BOp) =:= var) andalso
                                                    maps:is_key(xa_air_v_op_arg1(BOp), RngM)) of
                                                    true -> Ka = xa_air_v_op_arg1(AOp),
                                                    Bn = xa_air_v_op_arg1(BOp),
                                                    Br = maps:get(Bn, RngM, nil),
                                                    Gi_1 = case (xa_air_v_op_tag(al_nth(0, As)) =:= var) of
                                                        true -> maps:get(("u:" ++ xa_air_v_op_arg1(al_nth(0, As))), GtM, nil);
                                                        false -> nil
                                                    end,
                                                    BHi_1 = case ((not (Gi_1 =:= nil orelse Gi_1 =:= [])) andalso
                                                        (al_car(Gi_1) =:= Bn) andalso
                                                        (al_cdr(Gi_1) < al_cdr(Br))) of
                                                        true -> al_cdr(Gi_1);
                                                        false -> al_cdr(Br)
                                                    end,
                                                    Lo_2 = case (Ka < al_car(Br)) of
                                                        true -> Ka;
                                                        false -> al_car(Br)
                                                    end,
                                                    Hi_2 = case (Ka > BHi_1) of
                                                        true -> Ka;
                                                        false -> BHi_1
                                                    end,
                                                    xa_air_r17us_unsc_iv(
                                                        Iv,
                                                        al_wrap((I + 1)),
                                                        N,
                                                        Vt,
                                                        UnscM,
                                                        al_put(RngM, Dnm, al_cons(Lo_2, Hi_2)),
                                                        GtM,
                                                        TruM,
                                                        al_put(SelM, Ckey, [Dnm | al_cons(Lo_2, Hi_2)]),
                                                        SubM,
                                                        al_cons(Ins, Acc),
                                                        Chg
                                                    );
                                                    false -> xa_air_r17us_unsc_iv(
                                                        Iv,
                                                        al_wrap((I + 1)),
                                                        N,
                                                        Vt,
                                                        UnscM,
                                                        RngM,
                                                        GtM,
                                                        TruM,
                                                        SelM,
                                                        SubM,
                                                        al_cons(Ins, Acc),
                                                        Chg
                                                    )
                                                end
                                            end
                                        end;
                                        false -> case ((Op =:= "l.sar") andalso
                                            (xa_list_len(As) =:= 2) andalso
                                            al_truthy(D64) andalso
                                            al_null(xa_air_inst_facts(Ins)) andalso
                                            al_null(xa_air_inst_attrs(Ins)) andalso
                                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                            maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), UnscM) andalso
                                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                            (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                                            true -> Ui_2 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), UnscM, nil),
                                            xa_air_r17us_unsc_iv(
                                                Iv,
                                                al_wrap((I + 1)),
                                                N,
                                                Vt,
                                                UnscM,
                                                al_put(RngM, Dnm, al_cons(al_nth(1, Ui_2), al_nth(2, Ui_2))),
                                                GtM,
                                                TruM,
                                                SelM,
                                                al_put(SubM, Dnm, al_nth(0, Ui_2)),
                                                Acc,
                                                true
                                            );
                                            false -> case ((Op =:= "l.ult") andalso
                                                (xa_list_len(As) =:= 2) andalso
                                                (not (Dnm =:= "")) andalso
                                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                                (al_str(xa_air_v_op_type(al_nth(0, As), Vt)) =:= "i64") andalso
                                                maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), RngM) andalso
                                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                                (xa_air_v_op_arg1(al_nth(1, As)) > 0) andalso
                                                al_truthy(begin
                                                    Rg_5 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), RngM, nil),
                                                    ((al_car(Rg_5) >= 0) andalso (al_cdr(Rg_5) < xa_air_v_op_arg1(al_nth(1, As))))
                                                end)) of
                                                true -> xa_air_r17us_unsc_iv(
                                                    Iv,
                                                    al_wrap((I + 1)),
                                                    N,
                                                    Vt,
                                                    UnscM,
                                                    RngM,
                                                    GtM,
                                                    al_put(TruM, Dnm, true),
                                                    SelM,
                                                    SubM,
                                                    al_cons(Ins, Acc),
                                                    Chg
                                                );
                                                false -> case ((Op =:= "l.ge") andalso
                                                    (xa_list_len(As) =:= 2) andalso
                                                    (not (Dnm =:= "")) andalso
                                                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                                    (al_str(xa_air_v_op_type(al_nth(0, As), Vt)) =:= "i64") andalso
                                                    maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), RngM) andalso
                                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                                    (xa_air_v_op_arg1(al_nth(1, As)) =:= -2147483648) andalso
                                                    (al_car(maps:get(xa_air_v_op_arg1(al_nth(0, As)), RngM, nil)) >= -2147483648)) of
                                                    true -> xa_air_r17us_unsc_iv(
                                                        Iv,
                                                        al_wrap((I + 1)),
                                                        N,
                                                        Vt,
                                                        UnscM,
                                                        RngM,
                                                        GtM,
                                                        al_put(TruM, Dnm, true),
                                                        SelM,
                                                        SubM,
                                                        al_cons(Ins, Acc),
                                                        Chg
                                                    );
                                                    false -> case ((Op =:= "l.trunc") andalso
                                                        (xa_list_len(As) =:= 2) andalso
                                                        (not (Dnm =:= "")) andalso
                                                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                                                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                                                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                                        (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i64") andalso
                                                        maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), RngM) andalso
                                                        (al_car(maps:get(xa_air_v_op_arg1(al_nth(1, As)), RngM, nil)) >= -2147483648) andalso
                                                        (al_cdr(maps:get(xa_air_v_op_arg1(al_nth(1, As)), RngM, nil)) =< 2147483647)) of
                                                        true -> xa_air_r17us_unsc_iv(
                                                            Iv,
                                                            al_wrap((I + 1)),
                                                            N,
                                                            Vt,
                                                            UnscM,
                                                            al_put(RngM, ("tr:" ++ Dnm), xa_air_v_op_arg1(al_nth(1, As))),
                                                            GtM,
                                                            TruM,
                                                            SelM,
                                                            SubM,
                                                            al_cons(Ins, Acc),
                                                            Chg
                                                        );
                                                        false -> case ((Op =:= "l.eq") andalso
                                                            (xa_list_len(As) =:= 2) andalso
                                                            (not (Dnm =:= "")) andalso
                                                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                                            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                                            al_truthy(begin
                                                                S0 = maps:get(("sx:" ++ xa_air_v_op_arg1(al_nth(0, As))), RngM, nil),
                                                                S1 = maps:get(("sx:" ++ xa_air_v_op_arg1(al_nth(1, As))), RngM, nil),
                                                                (((not (S0 =:= nil orelse S0 =:= [])) andalso (S0 =:= xa_air_v_op_arg1(al_nth(1, As)))) orelse
                                                                    ((not (S1 =:= nil orelse S1 =:= [])) andalso (S1 =:= xa_air_v_op_arg1(al_nth(0, As)))))
                                                            end)) of
                                                            true -> xa_air_r17us_unsc_iv(
                                                                Iv,
                                                                al_wrap((I + 1)),
                                                                N,
                                                                Vt,
                                                                UnscM,
                                                                RngM,
                                                                GtM,
                                                                al_put(TruM, Dnm, true),
                                                                SelM,
                                                                SubM,
                                                                al_cons(Ins, Acc),
                                                                Chg
                                                            );
                                                            false -> xa_air_r17us_unsc_iv(
                                                                Iv,
                                                                al_wrap((I + 1)),
                                                                N,
                                                                Vt,
                                                                UnscM,
                                                                RngM,
                                                                GtM,
                                                                TruM,
                                                                SelM,
                                                                SubM,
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
    end.

%% Seed `rng-m` at block `b` from its immediate-dominator's `br (l.ult x:i64 C) b _` edge (`0 <= x <= C - 1`) when `b` has sole pred `sp`.
% local
% -spec xa_air_r17us_seed_br_rng(integer(), integer(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_r17us_seed_br_rng(B, Sp, Blks, Bi, PredsM, DefM, Vt, Ir) ->
    Ps = maps:get(B, PredsM, nil),
    case (not ((Sp >= 0) andalso
        (is_list(Ps) andalso Ps =/= []) andalso
        al_null(al_cdr(Ps)) andalso
        (al_car(Ps) =:= Sp))) of
        true -> Ir;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, Sp)),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case ((Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                (not (xa_list_len(Tas) =:= 3)) orelse
                (not (xa_air_v_op_tag(al_nth(0, Tas)) =:= var)) orelse
                (not (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref')) orelse
                (not (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref'))) of
                true -> Ir;
                false ->
                    Tb = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                    Fb = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
                    Cins = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil),
                    Cop = case (Cins =:= nil orelse Cins =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Cins))
                    end,
                    Cas = case (Cins =:= nil orelse Cins =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Cins)
                    end,
                    case ((Cop =:= "l.ult") andalso
                        (xa_list_len(Cas) =:= 2) andalso
                        (not (Tb =:= nil orelse Tb =:= [])) andalso
                        (Tb =:= B) andalso
                        (not (Tb =:= Fb)) andalso
                        (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                        (al_str(xa_air_v_op_type(al_nth(0, Cas), Vt)) =:= "i64") andalso
                        (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))) andalso
                        (xa_air_v_op_arg1(al_nth(1, Cas)) > 0) andalso
                        (xa_air_v_op_arg1(al_nth(1, Cas)) =< 67108864)) of
                        true -> al_put(Ir, xa_air_v_op_arg1(al_nth(0, Cas)), al_cons(0, al_wrap((xa_air_v_op_arg1(al_nth(1, Cas)) - 1))));
                        false -> Ir
                    end
            end
    end.

% local
% -spec xa_air_r17us_unsc_blks(any(), list(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r17us_unsc_blks(Rpo, Blks, Bi, PredsM, Idom, DefM, Vt, OutU, OutR, OutG, OutT, OutS, SubM, Edits, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [xa_air_r2_apply_edits(Blks, 0, al_len(Blks), Edits, nil), SubM, Chg];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Sp = case ((B > 0) andalso maps:is_key(B, Idom)) of
                true -> maps:get(B, Idom, nil);
                false -> -1
            end,
            Iu = case ((Sp >= 0) andalso maps:is_key(Sp, OutU)) of
                true -> maps:get(Sp, OutU, nil);
                false -> #{}
            end,
            Ir0 = case ((Sp >= 0) andalso maps:is_key(Sp, OutR)) of
                true -> maps:get(Sp, OutR, nil);
                false -> #{}
            end,
            Ir = xa_air_r17us_seed_br_rng(B, Sp, Blks, Bi, PredsM, DefM, Vt, Ir0),
            Ig = case ((Sp >= 0) andalso maps:is_key(Sp, OutG)) of
                true -> maps:get(Sp, OutG, nil);
                false -> #{}
            end,
            It = case ((Sp >= 0) andalso maps:is_key(Sp, OutT)) of
                true -> maps:get(Sp, OutT, nil);
                false -> #{}
            end,
            Is = case ((Sp >= 0) andalso maps:is_key(Sp, OutS)) of
                true -> maps:get(Sp, OutS, nil);
                false -> #{}
            end,
            R = xa_air_r17us_unsc_iv(Iv, 0, al_len(Iv), Vt, Iu, Ir, Ig, It, Is, #{}, nil, nil),
            TM = al_nth(4, R),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            FoldBr = ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "br") andalso
                (xa_list_len(Tas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(0, Tas)), TM)),
            Ntm = case al_truthy(FoldBr) of
                true -> xa_air_mk_term("jump", [al_nth(1, Tas)], xa_air_term_src(Tm), xa_air_term_attrs(Tm));
                false -> Tm
            end,
            Bchg = case al_nth(7, R) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> FoldBr end,
            Edits1 = case al_truthy(Bchg) of
                true ->
                    al_put(Edits, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_nth(0, R),
    Ntm,
    xa_air_blk_attrs(Blk)
));
                false -> Edits
            end,
            Sm1 = case (al_len(al_nth(6, R)) =:= 0) of
                true -> SubM;
                false -> xa_air_r2m_merge_map(maps:keys(al_nth(6, R)), al_nth(6, R), SubM)
            end,
            xa_air_r17us_unsc_blks(
                al_cdr(Rpo),
                Blks,
                Bi,
                PredsM,
                Idom,
                DefM,
                Vt,
                al_put(OutU, B, al_nth(1, R)),
                al_put(OutR, B, al_nth(2, R)),
                al_put(OutG, B, al_nth(3, R)),
                al_put(OutT, B, TM),
                al_put(OutS, B, al_nth(5, R)),
                Sm1,
                Edits1,
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bchg end
            )
    end.

%% Apply R17-7 tagged-fixnum `l.select` unboxing + unscaled `i32` range-check elision to `fn`.
xa_air_opt_r17_untag_select_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Vt = xa_air_fn_valtbl(Fn),
            Bi = xa_air_fn_blkidx(Fn),
            Pri = xa_air_opt_blks_pri(Blks, Bi),
            Rpo = al_nth(1, Pri),
            DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
            R1 = case (xa_list_len(Rpo) =:= Nb) of
                true -> xa_air_r17us_hoist_blks(Rpo, Blks, DefM, Vt, #{}, #{}, #{}, nil);
                false -> nil
            end,
            F1 = case ((R1 =:= nil orelse R1 =:= []) orelse (not al_truthy(al_nth(2, R1)))) of
                true -> Fn;
                false ->
                    Sm0 = al_nth(1, R1),
                    N0 = al_len(Sm0),
                    Sm = case (N0 =:= 0) of
                        true -> Sm0;
                        false -> xa_air_r2m_flatten(maps:keys(Sm0), Sm0, al_wrap((N0 + 2)), #{})
                    end,
                    case ((Sm =:= nil orelse Sm =:= []) orelse
                        ((al_len(Sm) > 0) andalso (not al_truthy(xa_air_r2u_facts_clean_p(Fn, Blks, Sm))))) of
                        true -> Fn;
                        false ->
                            B2 = case (al_len(Sm) =:= 0) of
                                true -> al_nth(0, R1);
                                false -> xa_air_opt_apply_subst_blks(al_nth(0, R1), 0, Nb, Sm, nil)
                            end,
                            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, B2))
                    end
            end,
            Blks2 = xa_air_fn_blocks(F1),
            Nb2 = al_len(Blks2),
            Vt2 = xa_air_fn_valtbl(F1),
            Bi2 = xa_air_fn_blkidx(F1),
            Pri2 = xa_air_opt_blks_pri(Blks2, Bi2),
            Rpo2 = al_nth(1, Pri2),
            DefM2 = al_nth(0, xa_air_r1_scan_blks(Blks2, 0, Nb2, #{}, #{}, #{}, #{})),
            R2 = case (xa_list_len(Rpo2) =:= Nb2) of
                true ->
                    xa_air_r17us_unsc_blks(
                        Rpo2,
                        Blks2,
                        Bi2,
                        al_nth(0, Pri2),
                        al_nth(2, Pri2),
                        DefM2,
                        Vt2,
                        #{},
                        #{},
                        #{},
                        #{},
                        #{},
                        #{},
                        #{},
                        nil
                    );
                false -> nil
            end,
            case ((R2 =:= nil orelse R2 =:= []) orelse (not al_truthy(al_nth(2, R2)))) of
                true -> F1;
                false ->
                    Sm0_1 = al_nth(1, R2),
                    N0_1 = al_len(Sm0_1),
                    Sm_1 = case (N0_1 =:= 0) of
                        true -> Sm0_1;
                        false -> xa_air_r2m_flatten(maps:keys(Sm0_1), Sm0_1, al_wrap((N0_1 + 2)), #{})
                    end,
                    case ((Sm_1 =:= nil orelse Sm_1 =:= []) orelse
                        ((al_len(Sm_1) > 0) andalso (not al_truthy(xa_air_r2u_facts_clean_p(F1, Blks2, Sm_1))))) of
                        true -> F1;
                        false ->
                            B2_1 = case (al_len(Sm_1) =:= 0) of
                                true -> al_nth(0, R2);
                                false -> xa_air_opt_apply_subst_blks(al_nth(0, R2), 0, Nb2, Sm_1, nil)
                            end,
                            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(F1, B2_1))
                    end
            end
    end.

%% R17-8: Disjoint-Store Reordering for Cross-Edge STLF (`xa-air-opt-r17-stlf-sink-fn`).
% local
% -spec xa_air_r17ss_hdr_load(list(), integer(), integer()) -> any().
xa_air_r17ss_hdr_load(Iv, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "l.loadx") andalso
                (xa_list_len(As) =:= 5) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(3, As)) =:= 4) andalso
                (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(4, As))))) of
                true -> [xa_air_v_op_arg1(al_nth(1, As)), xa_air_v_op_arg1(al_nth(2, As)), xa_air_v_op_arg1(al_nth(4, As))];
                false -> case al_truthy(xa_air_r17sp_pure_op_p(Op)) of
                    true -> xa_air_r17ss_hdr_load(Iv, al_wrap((I + 1)), N);
                    false -> nil
                end
            end
    end.

% local
% -spec xa_air_r17ss_find_stx(list(), integer(), integer(), string(), string(), integer(), integer()) -> integer().
xa_air_r17ss_find_stx(Iv, I, N, Base, Idx, Off, Best) ->
    case (I >= N) of
        true -> Best;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Hit = ((Op =:= "l.storex") andalso
                (xa_list_len(As) =:= 6) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= Base) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(2, As)) =:= Idx) andalso
                (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(3, As)) =:= 4) andalso
                (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(4, As)) =:= Off)),
            xa_air_r17ss_find_stx(
                Iv,
                al_wrap((I + 1)),
                N,
                Base,
                Idx,
                Off,
                case al_truthy(Hit) of
                    true -> I;
                    false -> Best
                end
            )
    end.

% local
% -spec xa_air_r17ss_tail_ok_p(list(), integer(), integer(), string(), string(), integer(), any(), list(), integer()) -> boolean().
xa_air_r17ss_tail_ok_p(Iv, I, N, Base, Idx, Off, DefM, Blks, Nb) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case al_truthy(xa_air_r17sp_pure_op_p(Op)) of
                true -> xa_air_r17ss_tail_ok_p(Iv, al_wrap((I + 1)), N, Base, Idx, Off, DefM, Blks, Nb);
                false -> case ((Op =:= "l.store") andalso
                    (xa_list_len(As) =:= 4) andalso
                    al_null(xa_air_inst_attrs(Ins)) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= Base) andalso
                    (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As)))) andalso
                    al_truthy(xa_air_r17sp_stride_disj_p(Idx, Off, xa_air_v_op_arg1(al_nth(2, As)), DefM, Blks, Nb))) of
                    true -> xa_air_r17ss_tail_ok_p(Iv, al_wrap((I + 1)), N, Base, Idx, Off, DefM, Blks, Nb);
                    false -> nil
                end
            end
    end.

% local
% -spec xa_air_r17ss_move_end(list(), integer(), integer(), integer(), any()) -> any().
xa_air_r17ss_move_end(Iv, I, N, K, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(al_cons(al_at(Iv, K), Acc)));
        false ->
            xa_air_r17ss_move_end(
                Iv,
                al_wrap((I + 1)),
                N,
                K,
                case (I =:= K) of
                    true -> Acc;
                    false -> al_cons(al_at(Iv, I), Acc)
                end
            )
    end.

% local
% -spec xa_air_r17ss_scan_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r17ss_scan_blks(Blks, B, Nb, Bi, DefM, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blks
end, Chg);
        false ->
            Blk = al_at(Blks, B),
            At = xa_air_blk_attrs(Blk),
            Tm = xa_air_blk_term(Blk),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Nblk = case (al_truthy(xa_air_v_has_attr_p(At, "cold")) orelse
                (Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "jump")) orelse
                (not (xa_list_len(Tas) =:= 1)) orelse
                (not (xa_air_v_op_tag(al_car(Tas)) =:= 'blk-ref'))) of
                true -> Blk;
                false ->
                    Ti = maps:get(al_str(xa_air_v_op_arg1(al_car(Tas))), Bi, nil),
                    Targs = xa_air_v_op_arg2(al_car(Tas)),
                    Hblk = case (Ti =:= nil orelse Ti =:= []) of
                        true -> nil;
                        false -> al_at(Blks, Ti)
                    end,
                    Hl = case (Hblk =:= nil orelse Hblk =:= []) of
                        true -> nil;
                        false -> xa_air_r17ss_hdr_load(xa_air_blk_insts(Hblk), 0, al_len(xa_air_blk_insts(Hblk)))
                    end,
                    Pk = case (Hl =:= nil orelse Hl =:= []) of
                        true -> -1;
                        false -> xa_air_r17sp_find_pidx(xa_air_blk_params(Hblk), al_nth(1, Hl), 0)
                    end,
                    Aop = case ((Pk >= 0) andalso (Pk < xa_list_len(Targs))) of
                        true -> al_nth(Pk, Targs);
                        false -> nil
                    end,
                    case ((Aop =:= nil orelse Aop =:= []) orelse (not (xa_air_v_op_tag(Aop) =:= var))) of
                        true -> Blk;
                        false ->
                            Iv = xa_air_blk_insts(Blk),
                            Ni = al_len(Iv),
                            Base = al_nth(0, Hl),
                            Idx = xa_air_v_op_arg1(Aop),
                            Off = al_nth(2, Hl),
                            K = xa_air_r17ss_find_stx(Iv, 0, Ni, Base, Idx, Off, -1),
                            case ((K >= 0) andalso
                                (K < al_wrap((Ni - 1))) andalso
                                al_truthy(xa_air_r17ss_tail_ok_p(Iv, al_wrap((K + 1)), Ni, Base, Idx, Off, DefM, Blks, Nb))) of
                                true ->
                                    xa_air_mk_blk(
                                        B,
                                        xa_air_blk_name(Blk),
                                        xa_air_blk_params(Blk),
                                        xa_air_r17ss_move_end(Iv, 0, Ni, K, nil),
                                        Tm,
                                        At
                                    );
                                false -> Blk
                            end
                    end
            end,
            xa_air_r17ss_scan_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Bi,
                DefM,
                al_cons(Nblk, Acc),
                case Chg of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not (Nblk =:= Blk))
                end
            )
    end.

%% Sink proven-disjoint `l.storex` to block end before `jump H` when `H` leads with matching `l.loadx`.
xa_air_opt_r17_stlf_sink_fn(Fn) ->
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse (al_len(xa_air_fn_blocks(Fn)) < 3)) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            R = xa_air_r17ss_scan_blks(
                Blks,
                0,
                Nb,
                xa_air_fn_blkidx(Fn),
                al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
                nil,
                nil
            ),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_opt_rebuild_fn(Fn, al_car(R));
                false -> Fn
            end
    end.

%% True when `b -> (tb, fb)` is an `r3-win-guard` fast/slow split so `r13-scale-guard` may route `false` straight to `fb`.
% -spec xa_air_r13sg_wg_direct_p(list(), integer(), integer(), integer(), any()) -> boolean().
xa_air_r13sg_wg_direct_p(Blks, B, Tb, Fb, Pc) ->
    case (maps:get(Fb, Pc, nil) =:= 1) of
        true ->
            case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blks, B)), "r3wg-done")) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blks, Tb)), "cold"))) of
                        true ->
                            case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blks, Fb)), "r3wg-done")) of
                                true ->
                                    xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blks, Fb)), "cold");
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Prepend `ains` onto sole-pred slow block `fb` in `ed` when `direct-f` drops `_r13sg_c` and `fb` still uses `anm`.
% -spec xa_air_r13sg_sink_a_fb(any(), list(), integer(), any()) -> any().
xa_air_r13sg_sink_a_fb(Ed, Blks, Fb, Ains) ->
    Fblk = al_at(Blks, Fb),
    Fiv = xa_air_blk_insts(Fblk),
    al_put(Ed, Fb, xa_air_mk_blk(
    Fb,
    xa_air_blk_name(Fblk),
    xa_air_blk_params(Fblk),
    xa_air_list_to_vec(al_cons(Ains, lists:reverse(xa_air_opt_gvn_prefix(Fiv, 0, al_len(Fiv), nil)))),
    xa_air_blk_term(Fblk),
    xa_air_blk_attrs(Fblk)
)).

%% R17-9: Greatest-Fixed-Point Loop-Invariant Block-Parameter Elimination (`xa-air-opt-r17-inv-bparam-fn`).
% local
% -spec xa_air_r17ip_fact_in_p(any(), any()) -> boolean().
xa_air_r17ip_fact_in_p(F, Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_car(Fs) =:= F) of
            true -> true;
            false -> xa_air_r17ip_fact_in_p(F, al_cdr(Fs))
        end
    end.

% local
% -spec xa_air_r17ip_facts_cover_p(any(), any()) -> boolean().
xa_air_r17ip_facts_cover_p(Pfs, Rfs) ->
    case (Pfs =:= nil orelse Pfs =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_r17ip_fact_in_p(al_car(Pfs), Rfs)) of
            true -> xa_air_r17ip_facts_cover_p(al_cdr(Pfs), Rfs);
            false -> nil
        end
    end.

% local
% -spec xa_air_r17ip_seed_ps(any(), string(), any(), any(), any()) -> any().
xa_air_r17ip_seed_ps(Ps, Rty, Rfs, Vt, EqM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> EqM;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_param_name(P),
            Pfs = xa_air_v_val_facts(Pnm, Vt),
            Ok = case (al_str(al_nth(1, P)) =:= Rty) of
                true ->
                    case (not al_truthy(xa_air_v_has_fact_p(Pfs, "unique"))) of
                        true ->
                            xa_air_r17ip_facts_cover_p(Pfs, Rfs);
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_r17ip_seed_ps(
                al_cdr(Ps),
                Rty,
                Rfs,
                Vt,
                case al_truthy(Ok) of
                    true -> al_put(EqM, Pnm, true);
                    false -> EqM
                end
            )
    end.

% local
% -spec xa_air_r17ip_seed_blks(list(), integer(), integer(), string(), any(), any(), any(), any()) -> any().
xa_air_r17ip_seed_blks(Blks, B, Nb, Rty, Rfs, Vt, It, EqM) ->
    case (B >= Nb) of
        true -> EqM;
        false ->
            Blk = al_at(Blks, B),
            Eq1 = case (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
                maps:is_key(al_str(xa_air_blk_name(Blk)), It)) of
                true -> EqM;
                false -> xa_air_r17ip_seed_ps(xa_air_blk_params(Blk), Rty, Rfs, Vt, EqM)
            end,
            xa_air_r17ip_seed_blks(Blks, al_wrap((B + 1)), Nb, Rty, Rfs, Vt, It, Eq1)
    end.

% local
xa_air_r17ip_drop_args(Ps, Args, EqM, Chg) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> al_cons(EqM, Chg);
        false ->
            Pnm = xa_air_v_param_name(al_car(Ps)),
            A = al_car(Args),
            case (maps:is_key(Pnm, EqM) andalso
                (not ((xa_air_v_op_tag(A) =:= var) andalso maps:is_key(xa_air_v_op_arg1(A), EqM)))) of
                true -> xa_air_r17ip_drop_args(al_cdr(Ps), al_cdr(Args), maps:remove(Pnm, EqM), true);
                false -> xa_air_r17ip_drop_args(al_cdr(Ps), al_cdr(Args), EqM, Chg)
            end
    end.

% local
% -spec xa_air_r17ip_drop_ops(any(), list(), any(), any(), any()) -> any().
xa_air_r17ip_drop_ops(Ops, Blks, Bi, EqM, Chg) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(EqM, Chg);
        false ->
            A = al_car(Ops),
            case (xa_air_v_op_tag(A) =:= 'blk-ref') of
                true -> Tid = maps:get(al_str(xa_air_v_op_arg1(A)), Bi, nil),
                R = case (Tid =:= nil orelse Tid =:= []) of
                    true -> al_cons(EqM, Chg);
                    false -> xa_air_r17ip_drop_args(xa_air_blk_params(al_at(Blks, Tid)), xa_air_v_op_arg2(A), EqM, Chg)
                end,
                xa_air_r17ip_drop_ops(al_cdr(Ops), Blks, Bi, al_car(R), al_cdr(R));
                false -> case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                    true -> xa_air_r17ip_drop_ops(al_cons(al_nth(2, A), al_cdr(Ops)), Blks, Bi, EqM, Chg);
                    false -> xa_air_r17ip_drop_ops(al_cdr(Ops), Blks, Bi, EqM, Chg)
                end
            end
    end.

% local
% -spec xa_air_r17ip_fp_round(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r17ip_fp_round(Blks, B, Nb, Bi, EqM, Chg) ->
    case (B >= Nb) of
        true -> al_cons(EqM, Chg);
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            R = case (Tm =:= nil orelse Tm =:= []) of
                true -> al_cons(EqM, Chg);
                false -> xa_air_r17ip_drop_ops(xa_air_term_args(Tm), Blks, Bi, EqM, Chg)
            end,
            xa_air_r17ip_fp_round(Blks, al_wrap((B + 1)), Nb, Bi, al_car(R), al_cdr(R))
    end.

% local
% -spec xa_air_r17ip_fp(list(), integer(), any(), any(), integer()) -> any().
xa_air_r17ip_fp(Blks, Nb, Bi, EqM, Rem) ->
    case (Rem =< 0) of
        true -> #{};
        false ->
            R = xa_air_r17ip_fp_round(Blks, 0, Nb, Bi, EqM, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> al_car(R);
                false -> xa_air_r17ip_fp(Blks, Nb, Bi, al_car(R), al_wrap((Rem - 1)))
            end
    end.

% local
% -spec xa_air_r17ip_filter_ps(any(), any(), string(), any()) -> any().
xa_air_r17ip_filter_ps(Ps, EqM, Root, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pnm = xa_air_v_param_name(al_car(Ps)),
            xa_air_r17ip_filter_ps(
                al_cdr(Ps),
                EqM,
                Root,
                case (maps:is_key(Pnm, EqM) andalso (not (Pnm =:= Root))) of
                    true -> Acc;
                    false -> al_cons(al_car(Ps), Acc)
                end
            )
    end.

% local
% -spec xa_air_r17ip_filter_args(any(), any(), any(), string(), any()) -> any().
xa_air_r17ip_filter_args(Ps, Args, EqM, Root, Acc) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            Pnm = xa_air_v_param_name(al_car(Ps)),
            xa_air_r17ip_filter_args(
                al_cdr(Ps),
                al_cdr(Args),
                EqM,
                Root,
                case (maps:is_key(Pnm, EqM) andalso (not (Pnm =:= Root))) of
                    true -> Acc;
                    false -> al_cons(al_car(Args), Acc)
                end
            )
    end.

% local
% -spec xa_air_r17ip_rw_ops(any(), list(), any(), any(), string(), any()) -> any().
xa_air_r17ip_rw_ops(Ops, Blks, Bi, EqM, Root, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Ops),
            case (xa_air_v_op_tag(A) =:= 'blk-ref') of
                true -> Tid = maps:get(al_str(xa_air_v_op_arg1(A)), Bi, nil),
                Na = case ((Tid =:= nil orelse Tid =:= []) orelse (Tid =:= 0)) of
                    true -> A;
                    false ->
                        [
                            'blk-ref',
                            xa_air_v_op_arg1(A),
                            xa_air_r17ip_filter_args(xa_air_blk_params(al_at(Blks, Tid)), xa_air_v_op_arg2(A), EqM, Root, nil)
                        ]
                end,
                xa_air_r17ip_rw_ops(al_cdr(Ops), Blks, Bi, EqM, Root, al_cons(Na, Acc));
                false -> case ((xa_air_v_op_tag(A) =:= 'sw-arm') andalso (xa_air_v_op_tag(al_nth(2, A)) =:= 'blk-ref')) of
                    true -> R = al_nth(2, A),
                    Tid_1 = maps:get(al_str(xa_air_v_op_arg1(R)), Bi, nil),
                    Nr = case ((Tid_1 =:= nil orelse Tid_1 =:= []) orelse (Tid_1 =:= 0)) of
                        true -> R;
                        false ->
                            [
                                'blk-ref',
                                xa_air_v_op_arg1(R),
                                xa_air_r17ip_filter_args(xa_air_blk_params(al_at(Blks, Tid_1)), xa_air_v_op_arg2(R), EqM, Root, nil)
                            ]
                    end,
                    xa_air_r17ip_rw_ops(al_cdr(Ops), Blks, Bi, EqM, Root, al_cons(['sw-arm', al_nth(1, A), Nr], Acc));
                    false -> xa_air_r17ip_rw_ops(al_cdr(Ops), Blks, Bi, EqM, Root, al_cons(A, Acc))
                end
            end
    end.

% local
% -spec xa_air_r17ip_rw_blks(list(), integer(), integer(), any(), any(), string(), any()) -> any().
xa_air_r17ip_rw_blks(Blks, B, Nb, Bi, EqM, Root, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            Nps = case (B =:= 0) of
                true -> xa_air_blk_params(Blk);
                false -> xa_air_r17ip_filter_ps(xa_air_blk_params(Blk), EqM, Root, nil)
            end,
            Ntm = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_r17ip_rw_ops(xa_air_term_args(Tm), Blks, Bi, EqM, Root, nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
            end,
            xa_air_r17ip_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Bi,
                EqM,
                Root,
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Nps, xa_air_blk_insts(Blk), Ntm, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

% local
% -spec xa_air_r17ip_mk_sub(any(), string(), any()) -> any().
xa_air_r17ip_mk_sub(Ks, Root, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            xa_air_r17ip_mk_sub(
                al_cdr(Ks),
                Root,
                case (al_car(Ks) =:= Root) of
                    true -> M;
                    false -> al_put(M, al_car(Ks), [var, Root])
                end
            )
    end.

% local
% -spec xa_air_r17ip_try_roots(any(), any(), integer()) -> any().
xa_air_r17ip_try_roots(Fn, Roots, Pidx) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Bi = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            B0nm = al_str(xa_air_blk_name(al_at(Blks, 0))),
            P = al_car(Roots),
            Root = xa_air_v_param_name(P),
            Rty = al_str(al_nth(1, P)),
            Rfs = xa_air_v_val_facts(Root, Vt),
            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
            Eq0 = case ((Rty =:= "val") andalso
                (not al_truthy(xa_air_v_has_fact_p(Rfs, "fix"))) andalso
                (not (Rfs =:= nil orelse Rfs =:= [])) andalso
                al_truthy(xa_air_r17rp_b0_inv_p(Blks, 0, Nb, B0nm, Pidx, Root))) of
                true -> xa_air_r17ip_seed_blks(Blks, 1, Nb, Rty, Rfs, Vt, It, al_put(#{}, Root, true));
                false -> #{}
            end,
            Eq1 = case (al_len(Eq0) =< 1) of
                true -> Eq0;
                false -> xa_air_r17ip_fp(Blks, Nb, Bi, Eq0, 16)
            end,
            Sm = case (al_len(Eq1) =< 1) of
                true -> #{};
                false -> xa_air_r17ip_mk_sub(maps:keys(Eq1), Root, #{})
            end,
            case (al_len(Sm) =:= 0) of
                true -> xa_air_r17ip_try_roots(Fn, al_cdr(Roots), al_wrap((Pidx + 1)));
                false ->
                    xa_air_r17ip_try_roots(
                        xa_air_opt_rebuild_fn(
                            Fn,
                            xa_air_opt_apply_subst_blks(xa_air_r17ip_rw_blks(Blks, 0, Nb, Bi, Eq1, Root, nil), 0, Nb, Sm, nil)
                        ),
                        al_cdr(Roots),
                        al_wrap((Pidx + 1))
                    )
            end
    end.

%% True when `blks` contains at least one backedge (`tid <= b`) (acyclic DAGs use `l-dead-bparam`).
% local
% -spec xa_air_r17ip_ops_back_p(any(), integer(), any()) -> boolean().
xa_air_r17ip_ops_back_p(Ops, B, Bi) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            A = al_car(Ops),
            case (xa_air_v_op_tag(A) =:= 'blk-ref') of
                true -> Tid = maps:get(al_str(xa_air_v_op_arg1(A)), Bi, nil),
                case ((not (Tid =:= nil orelse Tid =:= [])) andalso (Tid =< B)) of
                    true -> true;
                    false -> xa_air_r17ip_ops_back_p(al_cdr(Ops), B, Bi)
                end;
                false -> case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                    true -> xa_air_r17ip_ops_back_p(al_cons(al_nth(2, A), al_cdr(Ops)), B, Bi);
                    false -> xa_air_r17ip_ops_back_p(al_cdr(Ops), B, Bi)
                end
            end
    end.

% local
% -spec xa_air_r17ip_has_loop_p(list(), integer(), integer(), any()) -> boolean().
xa_air_r17ip_has_loop_p(Blks, B, Nb, Bi) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                al_truthy(xa_air_r17ip_ops_back_p(xa_air_term_args(Tm), B, Bi))) of
                true -> true;
                false -> xa_air_r17ip_has_loop_p(Blks, al_wrap((B + 1)), Nb, Bi)
            end
    end.

%% Collapse loop-invariant non-fix typed `val` container block-parameter cycles back to entry params.
xa_air_opt_r17_inv_bparam_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case ((not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (Nb < 3) orelse
        (not al_truthy(xa_air_r17ip_has_loop_p(Blks, 0, Nb, xa_air_fn_blkidx(Fn))))) of
        true -> Fn;
        false -> xa_air_r17ip_try_roots(Fn, xa_air_blk_params(al_at(Blks, 0)), 0)
    end.

%% R17-10: No-Alloc Leaf Return-Parameter Propagation (`xa-air-opt-r17-ret-param-fns`).
% local
% -spec xa_air_r17rp_noalloc_iv(list(), integer(), integer()) -> boolean().
xa_air_r17rp_noalloc_iv(Iv, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case (Op =:= "call.rt") of
                true -> case ((xa_list_len(As) =:= 1) andalso
                    (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                    al_truthy(begin
                        Sn = al_str(xa_air_v_op_arg1(al_car(As))),
                        ((Sn =:= "rt_err_i32_rng") orelse
                            (Sn =:= "rt_err_u8_rng") orelse
                            (Sn =:= "rt_prim_oob") orelse
                            (Sn =:= "rt_div_zero"))
                    end)) of
                    true -> xa_air_r17rp_noalloc_iv(Iv, al_wrap((I + 1)), N);
                    false -> nil
                end;
                false -> case (al_truthy(string_eq_at(Op, 0, "call")) orelse
                    al_truthy(string_eq_at(Op, 0, "l.alloc")) orelse
                    (al_truthy(string_eq_at(Op, 0, "h.")) andalso (not (Op =:= "h.const")))) of
                    true -> nil;
                    false -> xa_air_r17rp_noalloc_iv(Iv, al_wrap((I + 1)), N)
                end
            end
    end.

% local
% -spec xa_air_r17rp_fn_k(list(), integer(), integer(), any(), integer()) -> integer().
xa_air_r17rp_fn_k(Blks, B, Nb, Pmap, Cur) ->
    case (B >= Nb) of
        true -> Cur;
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case ((not al_truthy(xa_air_r17rp_noalloc_iv(Iv, 0, al_len(Iv)))) orelse
                al_truthy(xa_air_v_tailcall_op_p(Top))) of
                true -> -1;
                false -> case (Top =:= "ret") of
                    true -> case ((xa_list_len(Tas) =:= 1) andalso
                        (xa_air_v_op_tag(al_car(Tas)) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_car(Tas)), Pmap)) of
                        true ->
                            K = maps:get(xa_air_v_op_arg1(al_car(Tas)), Pmap, nil),
                            case ((Cur < 0) orelse (Cur =:= K)) of
                                true -> xa_air_r17rp_fn_k(Blks, al_wrap((B + 1)), Nb, Pmap, K);
                                false -> -1
                            end;
                        false -> -1
                    end;
                    false -> xa_air_r17rp_fn_k(Blks, al_wrap((B + 1)), Nb, Pmap, Cur)
                end
            end
    end.

% local
% -spec xa_air_r17rp_pmap(any(), integer(), any()) -> any().
xa_air_r17rp_pmap(Ps, K, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_air_r17rp_pmap(al_cdr(Ps), al_wrap((K + 1)), al_put(M, xa_air_v_param_name(al_car(Ps)), K))
    end.

% local
% -spec xa_air_r17rp_b0_ops_inv_p(any(), string(), integer(), string()) -> boolean().
xa_air_r17rp_b0_ops_inv_p(Ops, B0nm, K, Pnm) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            A = al_car(Ops),
            case ((xa_air_v_op_tag(A) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= B0nm)) of
                true -> Ea = xa_air_v_op_arg2(A),
                case ((K < xa_list_len(Ea)) andalso (al_nth(K, Ea) =:= [var, Pnm])) of
                    true -> xa_air_r17rp_b0_ops_inv_p(al_cdr(Ops), B0nm, K, Pnm);
                    false -> nil
                end;
                false -> case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                    true -> xa_air_r17rp_b0_ops_inv_p(al_cons(al_nth(2, A), al_cdr(Ops)), B0nm, K, Pnm);
                    false -> xa_air_r17rp_b0_ops_inv_p(al_cdr(Ops), B0nm, K, Pnm)
                end
            end
    end.

% local
% -spec xa_air_r17rp_b0_inv_p(list(), integer(), integer(), string(), integer(), string()) -> boolean().
xa_air_r17rp_b0_inv_p(Blks, B, Nb, B0nm, K, Pnm) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            case ((Tm =:= nil orelse Tm =:= []) orelse
                al_truthy(xa_air_r17rp_b0_ops_inv_p(xa_air_term_args(Tm), B0nm, K, Pnm))) of
                true -> xa_air_r17rp_b0_inv_p(Blks, al_wrap((B + 1)), Nb, B0nm, K, Pnm);
                false -> nil
            end
    end.

% local
xa_air_r17rp_scan_fns(Fns, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false ->
            Fn = al_car(Fns),
            At = xa_air_fn_attrs(Fn),
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Ps = xa_air_fn_params(Fn),
            Ok = case al_truthy(xa_air_v_has_attr_p(At, "sv-nomv")) of
                true ->
                    ((not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(At, "wproof-body"))) andalso
                        (xa_list_len(xa_air_fn_rets(Fn)) =:= 1) andalso
                        (Nb >= 1));
                false -> nil
            end,
            K0 = case al_truthy(Ok) of
                true -> xa_air_r17rp_fn_k(Blks, 0, Nb, xa_air_r17rp_pmap(Ps, 0, #{}), -1);
                false -> -1
            end,
            K = case ((K0 >= 0) andalso
                (K0 < xa_list_len(Ps)) andalso
                al_truthy(xa_air_r17rp_b0_inv_p(
                    Blks,
                    0,
                    Nb,
                    al_str(xa_air_blk_name(al_at(Blks, 0))),
                    K0,
                    xa_air_v_param_name(al_nth(K0, Ps))
                ))) of
                true -> K0;
                false -> -1
            end,
            xa_air_r17rp_scan_fns(
                al_cdr(Fns),
                case (K >= 0) of
                    true -> al_put(M, al_str(xa_air_fn_name(Fn)), K);
                    false -> M
                end
            )
    end.

% local
% -spec xa_air_r17rp_sub_iv(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r17rp_sub_iv(Iv, I, N, RpM, Vt, Sm) ->
    case (I >= N) of
        true -> Sm;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                maps:is_key(al_str(xa_air_v_op_arg1(al_car(As))), RpM)) of
                true ->
                    K = maps:get(al_str(xa_air_v_op_arg1(al_car(As))), RpM, nil),
                    Cargs = al_cdr(As),
                    A = case (K < xa_list_len(Cargs)) of
                        true -> al_nth(K, Cargs);
                        false -> nil
                    end,
                    Dnm = xa_air_v_dst_name(al_car(Ds)),
                    Dty = al_str(al_nth(1, al_car(Ds))),
                    case ((not (A =:= nil orelse A =:= [])) andalso
                        (xa_air_v_op_tag(A) =:= var) andalso
                        al_truthy(begin
                            V = xa_air_v_op_arg1(A),
                            Dfs = xa_air_v_val_facts(Dnm, Vt),
                            Vfs = xa_air_v_val_facts(V, Vt),
                            case (not (V =:= Dnm)) of
                                true ->
                                    case (al_str(xa_air_v_op_type(A, Vt)) =:= Dty) of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_fact_p(Vfs, "unique"))) of
                                                true ->
                                                    case (not al_truthy(xa_air_v_has_fact_p(Dfs, "unique"))) of
                                                        true ->
                                                            xa_air_r17ip_facts_cover_p(Dfs, Vfs);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end)) of
                        true -> xa_air_r17rp_sub_iv(Iv, al_wrap((I + 1)), N, RpM, Vt, al_put(Sm, Dnm, A));
                        false -> xa_air_r17rp_sub_iv(Iv, al_wrap((I + 1)), N, RpM, Vt, Sm)
                    end;
                false -> xa_air_r17rp_sub_iv(Iv, al_wrap((I + 1)), N, RpM, Vt, Sm)
            end
    end.

% local
% -spec xa_air_r17rp_sub_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r17rp_sub_blks(Blks, B, Nb, RpM, Vt, Sm) ->
    case (B >= Nb) of
        true -> Sm;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r17rp_sub_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                RpM,
                Vt,
                xa_air_r17rp_sub_iv(Iv, 0, al_len(Iv), RpM, Vt, Sm)
            )
    end.

% local
xa_air_r17rp_apply_fns(Fns, RpM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Sm0 = case al_truthy(xa_air_opt_loop_enabled_p(Fn)) of
                true -> xa_air_r17rp_sub_blks(Blks, 0, Nb, RpM, xa_air_fn_valtbl(Fn), #{});
                false -> #{}
            end,
            N0 = al_len(Sm0),
            Sm = case (N0 =:= 0) of
                true -> Sm0;
                false -> xa_air_r2m_flatten(maps:keys(Sm0), Sm0, al_wrap((N0 + 2)), #{})
            end,
            Fn1 = case ((Sm =:= nil orelse Sm =:= []) orelse (al_len(Sm) =:= 0)) of
                true -> Fn;
                false -> xa_air_opt_r17_inv_bparam_fn(xa_air_opt_rebuild_fn(Fn, xa_air_opt_apply_subst_blks(Blks, 0, Nb, Sm, nil)))
            end,
            xa_air_r17rp_apply_fns(al_cdr(Fns), RpM, al_cons(Fn1, Acc))
    end.

%% Substitute uses of `d = (call g a0..ak..)` with `a_k` for no-alloc `sv-nomv` leaves always returning invariant param `k`.
xa_air_opt_r17_ret_param_fns(Fns) ->
    RpM = xa_air_r17rp_scan_fns(Fns, #{}),
    case (al_len(RpM) =:= 0) of
        true -> Fns;
        false -> xa_air_r17rp_apply_fns(Fns, RpM, nil)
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

