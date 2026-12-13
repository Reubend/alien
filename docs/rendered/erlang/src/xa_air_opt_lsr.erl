% [Alien pure view (erlang) | 46 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_loop_lsr_cold_dom_p/5, xa_air_opt_loop_lsr_csp_scan/6, xa_air_opt_loop_lsr_inst_clob_mask/2, xa_air_opt_loop_lsr_clob/9, xa_air_opt_loop_lsr_hdr_gp/2, xa_air_opt_loop_lsr_canon_var/3, xa_air_opt_loop_lsr_remat_p/1, xa_air_opt_loop_lsr_inv_gp/2, xa_air_opt_ptw_order_dump/1, xa_air_opt_no_sb2_fn/1, xa_air_opt_no_sb2_fns/2, xa_air_opt_no_sb2_mod/1, xa_air_r5_has_lh_p/3, xa_air_r5ub_ops_has_var/2, xa_air_r5_has_lenload_p/3, xa_air_r5_scan_flags/4, xa_air_opt_r3_drop_dup_bce_fn/1]).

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

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

