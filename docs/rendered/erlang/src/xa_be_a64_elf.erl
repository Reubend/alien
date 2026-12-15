% [Alien pure view (erlang) | 135 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_a64_peep_blk_live_out/8, xa_be_a64_peep_live_all29/2, xa_be_a64_peep_live_solve/6, xa_be_a64_peep_retgt_barrier_p/1, xa_be_a64_peep_fix_lout/4, xa_be_a64_peep_has_retgt_mov_p/3, xa_be_a64_peep_find_retgt_mov/10, xa_be_a64_peep_pref_no_touch_p/5, xa_be_a64_peep_shift_kind/1, xa_be_a64_peep_bwd_fold_add_mem/3, xa_be_a64_peep_c_free_cc_p/1, xa_be_a64_peep_c_free_readers_p/4, xa_be_a64_peep_bwd_fuse2/6, xa_be_a64_peep_bwd_fuse_cset_cmp/5, xa_be_a64_peep_pure_cmp_p/1, xa_be_a64_peep_zload_top/1, xa_be_a64_peep_bwd_fold_addr_middle/4, xa_be_a64_peep_bwd_fuse3/5, xa_be_a64_peep_bwd_blk/9, xa_be_a64_peep_bwd_all/8, xa_be_a64_peep_sink_scan/4, xa_be_a64_peep_sink_find/10, xa_be_a64_peep_splice_fwd/3, xa_be_a64_peep_sink_collect/11, xa_be_a64_peep_sink_apply/3, xa_be_a64_peep_sink_movz/6, xa_be_a64_peep_dce_retarget_ex/4, xa_be_a64_mv_prescan/2, xa_be_a64_mv_split/7, xa_be_a64_mv_nonfp_store_p/1, xa_be_a64_mv_leading_bad_p/2, xa_be_a64_mv_all_preds_t_p/2, xa_be_a64_mv_fwd_init/5, xa_be_a64_mv_fwd_sweep/6, xa_be_a64_mv_fwd_solve/6, xa_be_a64_mv_bwd_blk/5, xa_be_a64_mv_bwd_lout/3, xa_be_a64_peep_mvclr_opt/2, xa_be_a64_peep_loop_test/3, xa_be_a64_peep_loop_latch/5, xa_be_a64_peep_rotate_loops/2, xa_be_a64_peep_strip_dead_blks/1, xa_be_a64_bp_lbl_map/5, xa_be_a64_peep_pair_ldst_bp/3, xa_be_a64_peep_drop_keys/2, xa_be_a64_peep_thread_jmps_bp/2, xa_be_a64_peephole_core_sv_bp/7, xa_be_a64_stream_new/2, xa_be_a64_fn_collect_str_lbls/2, xa_be_a64_fn_has_ext_br_p/2, xa_be_a64_fn_widen_ext_br_loop/3, xa_be_a64_fn_widen_ext_br/3, xa_be_a64_fn_bind_pending/6, xa_be_a64_fn_layout_loop/7, xa_be_a64_fn_has_oob_tbz_p/5, xa_be_a64_fn_widen_bcond_loop/7, xa_be_a64_fn_layout_fixpoint/5, xa_be_a64_fn_enc_rel_br/8, xa_be_a64_fn_encode_loop/8, xa_be_a64_qs_guard_fn_ir/3, xa_be_a64_stream_add_fn_ir/3, xa_be_a64_stream_finish_chunk/1, xa_be_a64_shift_sdefs/3, xa_be_a64_shift_chunks_loop/5, xa_be_a64_resolve_rels_loop/6, xa_be_a64_push_resolved_chunks/4, xa_be_a64_par_merge_packed_parts/6, xa_be_a64_link_runtime_packed/4, xa_be_a64_link_runtime_parts/4, xa_be_a64_rot_run/1, xa_be_a64_pp_zn_cc_p/1, xa_be_a64_pp_fold_and_cmp0/8, xa_be_a64_pp_fold_cset_csel/8, xa_be_a64_pp_cmp0_br/3]).

%% Read a block's 29-bit live-in mask from either a dense `i64-vec` or sparse map (`0` when unset/oob).
% local
xa_be_a64_peep_lin_ref(LinTbl, Bid) ->
    case is_map(LinTbl) of
        true -> V = maps:get(Bid, LinTbl, nil),
        case (V =:= nil orelse V =:= []) of
            true -> 0;
            false -> V
        end;
        false -> case ((Bid >= 0) andalso (Bid < al_len(LinTbl))) of
            true -> V_1 = al_at(LinTbl, Bid),
            case (V_1 < 0) of
                true -> 0;
                false -> V_1
            end;
            false -> 0
        end
    end.

%% Compute the 29-bit `live-out` mask of a block from its successor labels, fallthrough, `trap-live`, `call-use-m`, and `live-in` table.
xa_be_a64_peep_blk_live_out(SuccLbls, ExitLive, FtP, NextBid, LblM, LinM, TrapLive, CallUseM) ->
    M0 = case al_truthy(FtP) of
        true -> (ExitLive bor xa_be_a64_peep_lin_ref(LinM, NextBid));
        false -> ExitLive
    end,
    case (SuccLbls =:= nil orelse SuccLbls =:= []) of
        true -> M0;
        false ->
            L = al_car(SuccLbls),
            Tbid = maps:get(L, LblM, nil),
            case (not (Tbid =:= nil orelse Tbid =:= [])) of
                true -> (M0 bor xa_be_a64_peep_lin_ref(LinM, Tbid));
                false -> case al_truthy(xa_be_a64_peep_noreturn_trap_p(L)) of
                    true -> (M0 bor TrapLive);
                    false -> case ((not (CallUseM =:= nil orelse CallUseM =:= [])) andalso maps:is_key(L, CallUseM)) of
                        true -> V = maps:get(L, CallUseM, nil),
                        (M0 bor (536346624 bor case (is_list(V) andalso V =/= []) of
    true -> al_car(V);
    false -> V
end));
                        false -> 536870911
                    end
                end
            end
    end.

%% Populate `lin-m` with conservative `ALL29` for every block when fixed-point iteration hits its cap.
xa_be_a64_peep_live_all29(RevBlks, LinM) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> LinM;
        false -> xa_be_a64_peep_live_all29(al_cdr(RevBlks), al_put(LinM, al_nth(0, al_car(RevBlks)), 536870911))
    end.

%% Pre-resolve each block's successor bid and constant exit-live mask once before liveness fixpoint sweeps.
% local
xa_be_a64_peep_live_prep(RevBlks, LblM, TrapLive, CallUseM, Acc) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_car(RevBlks),
            Bid = al_nth(0, Blk),
            Bu = al_nth(2, Blk),
            Nkill = (536870911 bxor al_nth(3, Blk)),
            SuccLbls = al_nth(4, Blk),
            ExitLive = al_nth(5, Blk),
            FtBid = case al_truthy(al_nth(6, Blk)) of
                true -> al_wrap((Bid + 1));
                false -> -1
            end,
            Sl = case (SuccLbls =:= nil orelse SuccLbls =:= []) of
                true -> nil;
                false -> al_car(SuccLbls)
            end,
            Tbid0 = case (Sl =:= nil orelse Sl =:= []) of
                true -> nil;
                false -> maps:get(Sl, LblM, nil)
            end,
            TgtBid = case (Tbid0 =:= nil orelse Tbid0 =:= []) of
                true -> -1;
                false -> Tbid0
            end,
            ConstOut = case ((Sl =:= nil orelse Sl =:= []) orelse (not (Tbid0 =:= nil orelse Tbid0 =:= []))) of
                true -> ExitLive;
                false -> case al_truthy(xa_be_a64_peep_noreturn_trap_p(Sl)) of
                    true -> (ExitLive bor TrapLive);
                    false -> case ((not (CallUseM =:= nil orelse CallUseM =:= [])) andalso maps:is_key(Sl, CallUseM)) of
                        true -> V = maps:get(Sl, CallUseM, nil),
                        (ExitLive bor (536346624 bor case (is_list(V) andalso V =/= []) of
    true -> al_car(V);
    false -> V
end));
                        false -> 536870911
                    end
                end
            end,
            xa_be_a64_peep_live_prep(
                al_cdr(RevBlks),
                LblM,
                TrapLive,
                CallUseM,
                al_cons([Bid, Bu, Nkill, FtBid, TgtBid, ConstOut], Acc)
            )
    end.

%% Perform one backward sweep over pre-resolved block summaries `lsums` without re-querying `lbl-m`/`call-use-m`.
% local
xa_be_a64_peep_live_sweep_fast(Lsums, LinM, Changed) ->
    case (Lsums =:= nil orelse Lsums =:= []) of
        true -> al_cons(Changed, LinM);
        false ->
            S = al_car(Lsums),
            Bid = al_nth(0, S),
            Fb = al_nth(3, S),
            Tb = al_nth(4, S),
            M0 = al_nth(5, S),
            M1 = case (Fb >= 0) of
                true ->
                    V = maps:get(Fb, LinM, nil),
                    case (V =:= nil orelse V =:= []) of
                        true -> M0;
                        false -> (M0 bor V)
                    end;
                false -> M0
            end,
            Lout = case (Tb >= 0) of
                true ->
                    V_1 = maps:get(Tb, LinM, nil),
                    case (V_1 =:= nil orelse V_1 =:= []) of
                        true -> M1;
                        false -> (M1 bor V_1)
                    end;
                false -> M1
            end,
            Nlin = ((Lout band al_nth(2, S)) bor al_nth(1, S)),
            Old = maps:get(Bid, LinM, nil),
            case ((not (Old =:= nil orelse Old =:= [])) andalso (Old =:= Nlin)) of
                true -> xa_be_a64_peep_live_sweep_fast(al_cdr(Lsums), LinM, Changed);
                false -> xa_be_a64_peep_live_sweep_fast(al_cdr(Lsums), al_put(LinM, Bid, Nlin), true)
            end
    end.

%% Iterate pre-resolved 29-bit liveness sweeps up to `iters`, falling back safely to `ALL29`.
% local
xa_be_a64_peep_live_solve_fast(Lsums, RevBlks, LinM, Iters) ->
    case (Iters =< 0) of
        true -> xa_be_a64_peep_live_all29(RevBlks, LinM);
        false ->
            R = xa_be_a64_peep_live_sweep_fast(Lsums, LinM, nil),
            case (not al_truthy(al_car(R))) of
                true -> al_cdr(R);
                false -> xa_be_a64_peep_live_solve_fast(Lsums, RevBlks, al_cdr(R), al_wrap((Iters - 1)))
            end
    end.

%% Single tail-recursive dense backward liveness solver updating `!i64-vec` `lv` in place with zero per-sweep allocation.
% local
% !unique: Lv: !i64-vec
% -spec xa_be_a64_peep_live_dense(any(), any(), list(integer()), any(), any(), any()) -> any().
xa_be_a64_peep_live_dense(Cur, Lsums, Lv, Nb, Iters, Chg) ->
    case (Cur =:= nil orelse Cur =:= []) of
        true ->
            case (not al_truthy(Chg)) of
                true -> Lv;
                false -> case (Iters =< 1) of
                    true -> al_vec(lists:duplicate(Nb, 536870911));
                    false -> xa_be_a64_peep_live_dense(Lsums, Lsums, Lv, Nb, al_wrap((Iters - 1)), nil)
                end
            end;
        false ->
            S = al_car(Cur),
            Bid = al_nth(0, S),
            Fb = al_nth(3, S),
            Tb = al_nth(4, S),
            M0 = al_nth(5, S),
            M1 = case ((Fb >= 0) andalso (Fb < Nb)) of
                true ->
                    V = al_at(Lv, Fb),
                    case (V < 0) of
                        true -> M0;
                        false -> (M0 bor V)
                    end;
                false -> M0
            end,
            Lout = case ((Tb >= 0) andalso (Tb < Nb)) of
                true ->
                    V_1 = al_at(Lv, Tb),
                    case (V_1 < 0) of
                        true -> M1;
                        false -> (M1 bor V_1)
                    end;
                false -> M1
            end,
            Nlin = ((Lout band al_nth(2, S)) bor al_nth(1, S)),
            Old = al_at(Lv, Bid),
            case (Old =:= Nlin) of
                true -> xa_be_a64_peep_live_dense(al_cdr(Cur), Lsums, Lv, Nb, Iters, Chg);
                false -> xa_be_a64_peep_live_dense(al_cdr(Cur), Lsums, i64_vec_set(Lv, Bid, Nlin), Nb, Iters, true)
            end
    end.

%% Run bounded backward 29-bit liveness fixed point (dense `!i64-vec` for `<= 256` blocks, sparse map otherwise).
xa_be_a64_peep_live_solve(RevBlks, LblM, LinM, TrapLive, CallUseM, Iters) ->
    Lsums = xa_be_a64_peep_live_prep(RevBlks, LblM, TrapLive, CallUseM, nil),
    Nb = case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> 0;
        false -> al_wrap((al_car(al_car(RevBlks)) + 1))
    end,
    case ((Nb > 0) andalso (Nb =< 256) andalso (al_len(LinM) =:= 0)) of
        true ->
            case (Iters =< 0) of
                true -> al_vec(lists:duplicate(Nb, 536870911));
                false -> xa_be_a64_peep_live_dense(Lsums, Lsums, al_vec(lists:duplicate(Nb, -1)), Nb, Iters, nil)
            end;
        false -> xa_be_a64_peep_live_solve_fast(Lsums, RevBlks, LinM, Iters)
    end.

%% Check whether an instruction is a control-flow or call barrier that cross-insn retargeting must not cross.
xa_be_a64_peep_retgt_barrier_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= svc; AlCase_1 =:= brk -> true;
        _ -> nil
    end.

%% Adjust prefix live masks when splicing out `(mov-rr rd2 d)` and retargeting producer from `d` to `rd2`.
xa_be_a64_peep_fix_lout(PrefLout, Dbit, Rd2bit, Acc) ->
    case (PrefLout =:= nil orelse PrefLout =:= []) of
        true -> Acc;
        false ->
            M = al_car(PrefLout),
            xa_be_a64_peep_fix_lout(
                al_cdr(PrefLout),
                Dbit,
                Rd2bit,
                al_cons(((M band (536870911 bxor Dbit)) bor Rd2bit), Acc)
            )
    end.

%% Zero-alloc read-only check whether a candidate `(mov-rr rd2 d)` exists within `fuel` steps before a barrier.
xa_be_a64_peep_has_retgt_mov_p(D, Out, Fuel) ->
    case ((Out =:= nil orelse Out =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Cand = al_car(Out),
            Op = al_car(Cand),
            case ((Op =:= 'mov-rr') andalso (al_nth(2, Cand) =:= D)) of
                true -> true;
                false -> case al_truthy(xa_be_a64_peep_retgt_barrier_p(Op)) of
                    true -> nil;
                    false -> xa_be_a64_peep_has_retgt_mov_p(D, al_cdr(Out), al_wrap((Fuel - 1)))
                end
            end
    end.

%% Search up to `fuel` non-interfering instructions in `out` for `(mov-rr rd2 d)` with `d` dead after it.
%% Returns `(rd2 new-out new-lout)` or nil.
xa_be_a64_peep_find_retgt_mov(D, Dbit, Out, Lout, BlUse, TrapLive, CallUseM, Fuel, PrefOut, PrefLout) ->
    case ((Out =:= nil orelse Out =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Cand = al_car(Out),
            Op = al_car(Cand),
            Clive = al_car(Lout),
            case ((Op =:= 'mov-rr') andalso (al_nth(2, Cand) =:= D)) of
                true -> Rd2 = al_nth(1, Cand),
                case ((Rd2 >= 0) andalso
                    (Rd2 =< 28) andalso
                    (not (Rd2 =:= D)) andalso
                    ((Clive band Dbit) =:= 0) andalso
                    al_truthy(xa_be_a64_peep_pref_no_touch_p(PrefOut, xa_be_a64_peep_gbit(Rd2), BlUse, TrapLive, CallUseM))) of
                    true ->
                        Rd2bit = xa_be_a64_peep_gbit(Rd2),
                        Nout = xa_obj_wasm_bs(PrefOut, al_cdr(Out)),
                        Nlout = xa_be_a64_peep_fix_lout(PrefLout, Dbit, Rd2bit, al_cdr(Lout)),
                        [Rd2, Nout, Nlout];
                    false -> nil
                end;
                false -> case al_truthy(xa_be_a64_peep_retgt_barrier_p(Op)) of
                    true -> nil;
                    false -> Ud = xa_be_a64_peep_live_ud(Cand, BlUse, TrapLive, CallUseM),
                    Touch = ((Ud band 536870911) bor (Ud bsr 29)),
                    case (not ((Touch band Dbit) =:= 0)) of
                        true -> nil;
                        false ->
                            xa_be_a64_peep_find_retgt_mov(
                                D,
                                Dbit,
                                al_cdr(Out),
                                al_cdr(Lout),
                                BlUse,
                                TrapLive,
                                CallUseM,
                                al_wrap((Fuel - 1)),
                                al_cons(Cand, PrefOut),
                                al_cons(Clive, PrefLout)
                            )
                    end
                end
            end
    end.

%% Verify no instruction in `rev-pref` reads or writes GPR bit `rbit`.
xa_be_a64_peep_pref_no_touch_p(RevPref, Rbit, BlUse, TrapLive, CallUseM) ->
    case (RevPref =:= nil orelse RevPref =:= []) of
        true -> true;
        false ->
            Ud = xa_be_a64_peep_live_ud(al_car(RevPref), BlUse, TrapLive, CallUseM),
            Touch = ((Ud band 536870911) bor (Ud bsr 29)),
            case (not ((Touch band Rbit) =:= 0)) of
                true -> nil;
                false -> xa_be_a64_peep_pref_no_touch_p(al_cdr(RevPref), Rbit, BlUse, TrapLive, CallUseM)
            end
    end.

%% Extract `(sk . sh)` for a pure shift `ubfm`/`sbfm` instruction, or nil.
xa_be_a64_peep_shift_kind(Ins) ->
    Op = al_car(Ins),
    case ((Op =:= ubfm) andalso (al_nth(4, Ins) =:= 63)) of
        true -> al_cons(lsr, al_nth(3, Ins));
        false -> case ((Op =:= sbfm) andalso (al_nth(4, Ins) =:= 63)) of
            true -> al_cons(asr, al_nth(3, Ins));
            false -> case ((Op =:= ubfm) andalso
                (al_nth(3, Ins) >= 1) andalso
                (al_nth(4, Ins) =:= al_wrap((al_nth(3, Ins) - 1)))) of
                true -> al_cons(lsl, al_wrap((64 - al_nth(3, Ins))));
                false -> nil
            end
        end
    end.

%% Map `add-i`/`sub-i` + following load/store with dead address temp into a single folded offset load/store.
xa_be_a64_peep_bwd_fold_add_mem(Ins, Ins1, DDead1) ->
    Op = al_car(Ins),
    D = al_nth(1, Ins),
    Base = al_nth(2, Ins),
    Imm = al_nth(3, Ins),
    Op1 = al_car(Ins1),
    Delta = case (Op =:= 'sub-i') of
        true -> al_wrap((0 - Imm));
        false -> Imm
    end,
    case (not ((D < 29) andalso (Base < 31) andalso (al_nth(2, Ins1) =:= D))) of
        true -> nil;
        false ->
            Lwk = xa_be_a64_peep_load_wk(Op1),
            case ((not (Lwk =:= nil orelse Lwk =:= [])) andalso
                (al_truthy(DDead1) orelse (al_nth(1, Ins1) =:= D))) of
                true ->
                    Sum = al_wrap((Delta + al_nth(3, Ins1))),
                    Sc = xa_be_a64_wk_scale(Lwk),
                    case ((Sum >= 0) andalso (Sum =< al_wrap((4095 * Sc))) andalso (al_mod(Sum, Sc) =:= 0)) of
                        true -> [xa_be_a64_ld_scaled_op(Lwk), al_nth(1, Ins1), Base, Sum];
                        false -> case ((Sum >= -256) andalso (Sum =< 255)) of
                            true -> [xa_be_a64_ld_unscaled_op(Lwk), al_nth(1, Ins1), Base, Sum];
                            false -> nil
                        end
                    end;
                false ->
                    Swk = case Op1 of
                        AlCase_1 when AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x' -> x;
                        AlCase_2 when AlCase_2 =:= 'str-w'; AlCase_2 =:= 'stur-w' -> w;
                        AlCase_3 when AlCase_3 =:= 'str-h'; AlCase_3 =:= 'stur-h' -> h;
                        AlCase_4 when AlCase_4 =:= 'str-b'; AlCase_4 =:= 'stur-b' -> b;
                        _ -> nil
                    end,
                    case ((not (Swk =:= nil orelse Swk =:= [])) andalso
                        al_truthy(DDead1) andalso
                        (not (al_nth(1, Ins1) =:= D))) of
                        true ->
                            Sum_1 = al_wrap((Delta + al_nth(3, Ins1))),
                            Sc_1 = xa_be_a64_wk_scale(Swk),
                            case ((Sum_1 >= 0) andalso (Sum_1 =< al_wrap((4095 * Sc_1))) andalso (al_mod(Sum_1, Sc_1) =:= 0)) of
                                true -> [xa_be_a64_st_scaled_op(Swk), al_nth(1, Ins1), Base, Sum_1];
                                false -> case ((Sum_1 >= -256) andalso (Sum_1 =< 255)) of
                                    true -> [xa_be_a64_st_unscaled_op(Swk), al_nth(1, Ins1), Base, Sum_1];
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end
            end
    end.

%% True when condition `cc` ignores the carry flag (every code except cs/cc/hi/ls), so its outcome is the same after
%% `cmp x, #0` (C=1, V=0) and after `tst`/`ands` (C=0, V=0) of operands with equal N and Z.
xa_be_a64_peep_c_free_cc_p(Cc) ->
    Code = xa_be_a64_cc_code(Cc),
    (not ((Code =:= 2) orelse (Code =:= 3) orelse (Code =:= 8) orelse (Code =:= 9))).

%% Scan up to `fuel` instructions after a `cmp x, #0` that would become `tst`, proving every NZCV reader before the
%% next flag sink uses a carry-free condition and no control transfer carries the flags to an unknown reader
%% (local targets must be in `flag-m`; falling off the block end needs `ft-fdead`). nil when unsure.
xa_be_a64_peep_c_free_readers_p(Rest, FlagM, FtFdead, Fuel) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> FtFdead;
        false -> case (Fuel =< 0) of
            true -> nil;
            false -> Ins = al_car(Rest),
            Op = al_car(Ins),
            case al_truthy(xa_be_a64_peep_flag_sink_p(Op)) of
                true -> true;
                false -> case ((Op =:= bcond) orelse (Op =:= 'bcond-far')) of
                    true -> case (al_truthy(xa_be_a64_peep_c_free_cc_p(al_nth(1, Ins))) andalso
                        ((not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins)))) orelse
                            ((not (FlagM =:= nil orelse FlagM =:= [])) andalso maps:is_key(al_nth(2, Ins), FlagM)))) of
                        true -> xa_be_a64_peep_c_free_readers_p(al_cdr(Rest), FlagM, FtFdead, al_wrap((Fuel - 1)));
                        false -> nil
                    end;
                    false -> case (Op =:= cset) of
                        true -> case al_truthy(xa_be_a64_peep_c_free_cc_p(al_nth(2, Ins))) of
                            true -> xa_be_a64_peep_c_free_readers_p(al_cdr(Rest), FlagM, FtFdead, al_wrap((Fuel - 1)));
                            false -> nil
                        end;
                        false -> case ((Op =:= csel) orelse (Op =:= csinc) orelse (Op =:= csinv) orelse (Op =:= csneg)) of
                            true -> case al_truthy(xa_be_a64_peep_c_free_cc_p(al_nth(4, Ins))) of
                                true -> xa_be_a64_peep_c_free_readers_p(al_cdr(Rest), FlagM, FtFdead, al_wrap((Fuel - 1)));
                                false -> nil
                            end;
                            false -> case (Op =:= 'ccmp-i') of
                                true -> xa_be_a64_peep_c_free_cc_p(al_nth(4, Ins));
                                false -> case al_truthy(xa_be_a64_peep_flag_reader_p(Op)) of
                                    true -> nil;
                                    false -> case (Op =:= b) of
                                        true -> ((not (FlagM =:= nil orelse FlagM =:= [])) andalso maps:is_key(al_nth(1, Ins), FlagM));
                                        false -> case ((Op =:= cbz) orelse (Op =:= cbnz) orelse (Op =:= 'cbz-far') orelse (Op =:= 'cbnz-far')) of
                                            true -> case ((not (FlagM =:= nil orelse FlagM =:= [])) andalso
                                                ((not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins)))) orelse
                                                    maps:is_key(al_nth(2, Ins), FlagM))) of
                                                true -> xa_be_a64_peep_c_free_readers_p(al_cdr(Rest), FlagM, FtFdead, al_wrap((Fuel - 1)));
                                                false -> nil
                                            end;
                                            false -> case ((Op =:= tbz) orelse (Op =:= tbnz) orelse (Op =:= 'tbz-far') orelse (Op =:= 'tbnz-far')) of
                                                true -> case ((not (FlagM =:= nil orelse FlagM =:= [])) andalso
                                                    ((not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(3, Ins)))) orelse
                                                        maps:is_key(al_nth(3, Ins), FlagM))) of
                                                    true -> xa_be_a64_peep_c_free_readers_p(al_cdr(Rest), FlagM, FtFdead, al_wrap((Fuel - 1)));
                                                    false -> nil
                                                end;
                                                false -> case ((Op =:= 'b-far') orelse (Op =:= br) orelse (Op =:= lbl)) of
                                                    true -> nil;
                                                    false -> xa_be_a64_peep_c_free_readers_p(al_cdr(Rest), FlagM, FtFdead, al_wrap((Fuel - 1)))
                                                end
                                            end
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

%% Attempt 2-instruction backward dead-temp fusion between `ins` and `ins1` (`(car out)`), given `d-dead1`; `rest`
%% (the instructions after `ins1`), `flag-m` and `ft-fdead` let flag-changing folds prove the readers unaffected.
xa_be_a64_peep_bwd_fuse2(Ins, Ins1, DDead1, Rest, FlagM, FtFdead) ->
    Op = al_car(Ins),
    Op1 = al_car(Ins1),
    D = al_nth(1, Ins),
    case Op of
        movz -> Imm = al_nth(2, Ins),
        Hw = al_nth(3, Ins),
        case ((Hw =:= 0) andalso al_truthy(DDead1) andalso (Imm =:= 0)) of
            true -> case Op1 of
                AlCase_1 when AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-b' -> case ((al_nth(1, Ins1) =:= D) andalso (not (al_nth(2, Ins1) =:= D))) of
                    true -> [Op1, 31, al_nth(2, Ins1), al_nth(3, Ins1)];
                    false -> nil
                end;
                AlCase_2 when AlCase_2 =:= 'str-rx'; AlCase_2 =:= 'str-rw'; AlCase_2 =:= 'str-rh'; AlCase_2 =:= 'str-rb' -> case ((al_nth(1, Ins1) =:= D) andalso
                    (not (al_nth(2, Ins1) =:= D)) andalso
                    (not (al_nth(3, Ins1) =:= D))) of
                    true -> [Op1, 31, al_nth(2, Ins1), al_nth(3, Ins1), al_nth(4, Ins1)];
                    false -> nil
                end;
                'stp-off' -> case ((not (al_nth(3, Ins1) =:= D)) andalso ((al_nth(1, Ins1) =:= D) orelse (al_nth(2, Ins1) =:= D))) of
                    true ->
                        [
                            'stp-off',
                            case (al_nth(1, Ins1) =:= D) of
                                true -> 31;
                                false -> al_nth(1, Ins1)
                            end,
                            case (al_nth(2, Ins1) =:= D) of
                                true -> 31;
                                false -> al_nth(2, Ins1)
                            end,
                            al_nth(3, Ins1),
                            al_nth(4, Ins1)
                        ];
                    false -> nil
                end;
                'cmp-r' -> case ((al_nth(2, Ins1) =:= D) andalso (not (al_nth(1, Ins1) =:= D)) andalso (al_nth(1, Ins1) < 31)) of
                    true -> ['cmp-i', al_nth(1, Ins1), 0];
                    false -> nil
                end;
                'add-r' -> Dst = al_nth(1, Ins1),
                A = al_nth(2, Ins1),
                B = al_nth(3, Ins1),
                case (not (Dst < 31)) of
                    true -> nil;
                    false -> case ((A =:= D) andalso (not (B =:= D)) andalso (B < 31)) of
                        true -> ['mov-rr', Dst, B];
                        false -> case ((B =:= D) andalso (not (A =:= D)) andalso (A < 31)) of
                            true -> ['mov-rr', Dst, A];
                            false -> nil
                        end
                    end
                end;
                'sub-r' -> Dst_1 = al_nth(1, Ins1),
                A_1 = al_nth(2, Ins1),
                B_1 = al_nth(3, Ins1),
                case ((Dst_1 < 31) andalso (B_1 =:= D) andalso (not (A_1 =:= D)) andalso (A_1 < 31)) of
                    true -> ['mov-rr', Dst_1, A_1];
                    false -> nil
                end;
                _ -> nil
            end;
            false -> case ((Hw =:= 0) andalso (Imm =< 4095)) of
                true -> case Op1 of
                    'cmp-r' -> case (al_truthy(DDead1) andalso
                        (al_nth(2, Ins1) =:= D) andalso
                        (not (al_nth(1, Ins1) =:= D)) andalso
                        (al_nth(1, Ins1) < 31)) of
                        true -> ['cmp-i', al_nth(1, Ins1), Imm];
                        false -> nil
                    end;
                    'add-r' -> Dst_2 = al_nth(1, Ins1),
                    A_2 = al_nth(2, Ins1),
                    B_2 = al_nth(3, Ins1),
                    case ((not (Dst_2 < 31)) orelse (not (al_truthy(DDead1) orelse (Dst_2 =:= D)))) of
                        true -> nil;
                        false -> case ((A_2 =:= D) andalso (not (B_2 =:= D)) andalso (B_2 < 31)) of
                            true -> case (Imm =:= 0) of
                                true -> ['mov-rr', Dst_2, B_2];
                                false -> ['add-i', Dst_2, B_2, Imm]
                            end;
                            false -> case ((B_2 =:= D) andalso (not (A_2 =:= D)) andalso (A_2 < 31)) of
                                true -> case (Imm =:= 0) of
                                    true -> ['mov-rr', Dst_2, A_2];
                                    false -> ['add-i', Dst_2, A_2, Imm]
                                end;
                                false -> nil
                            end
                        end
                    end;
                    'sub-r' -> Dst_3 = al_nth(1, Ins1),
                    A_3 = al_nth(2, Ins1),
                    B_3 = al_nth(3, Ins1),
                    case ((Dst_3 < 31) andalso
                        (al_truthy(DDead1) orelse (Dst_3 =:= D)) andalso
                        (B_3 =:= D) andalso
                        (not (A_3 =:= D)) andalso
                        (A_3 < 31)) of
                        true ->
                            case (Imm =:= 0) of
                                true -> ['mov-rr', Dst_3, A_3];
                                false -> ['sub-i', Dst_3, A_3, Imm]
                            end;
                        false -> nil
                    end;
                    _ -> nil
                end;
                false -> case (((Hw =:= 0) andalso (Imm > 4095) andalso ((Imm band 4095) =:= 0)) orelse
                    ((Hw =:= 1) andalso (Imm >= 1) andalso (Imm =< 255))) of
                    true -> Sh12 = case (Hw =:= 0) of
                        true -> (Imm bsr 12);
                        false -> al_wrap((Imm bsl 4))
                    end,
                    case Op1 of
                        'cmp-r' -> case (al_truthy(DDead1) andalso
                            (al_nth(2, Ins1) =:= D) andalso
                            (not (al_nth(1, Ins1) =:= D)) andalso
                            (al_nth(1, Ins1) < 31)) of
                            true -> ['cmp-i12', al_nth(1, Ins1), Sh12];
                            false -> nil
                        end;
                        'add-r' -> Dst_4 = al_nth(1, Ins1),
                        A_4 = al_nth(2, Ins1),
                        B_4 = al_nth(3, Ins1),
                        case (not ((Dst_4 < 31) andalso (al_truthy(DDead1) orelse (Dst_4 =:= D)))) of
                            true -> nil;
                            false -> case ((A_4 =:= D) andalso (not (B_4 =:= D)) andalso (B_4 < 31)) of
                                true -> ['add-i12', Dst_4, B_4, Sh12];
                                false -> case ((B_4 =:= D) andalso (not (A_4 =:= D)) andalso (A_4 < 31)) of
                                    true -> ['add-i12', Dst_4, A_4, Sh12];
                                    false -> nil
                                end
                            end
                        end;
                        'sub-r' -> Dst_5 = al_nth(1, Ins1),
                        A_5 = al_nth(2, Ins1),
                        B_5 = al_nth(3, Ins1),
                        case ((Dst_5 < 31) andalso
                            (al_truthy(DDead1) orelse (Dst_5 =:= D)) andalso
                            (B_5 =:= D) andalso
                            (not (A_5 =:= D)) andalso
                            (A_5 < 31)) of
                            true -> ['sub-i12', Dst_5, A_5, Sh12];
                            false -> nil
                        end;
                        _ -> nil
                    end;
                    false -> nil
                end
            end
        end;
        movn -> Imm_1 = al_nth(2, Ins),
        Hw_1 = al_nth(3, Ins),
        case (not (Hw_1 =:= 0)) of
            true -> nil;
            false -> case ((Imm_1 =:= 0) andalso
                (Op1 =:= 'eor-r') andalso
                (al_truthy(DDead1) orelse (al_nth(1, Ins1) =:= D))) of
                true -> Dst_6 = al_nth(1, Ins1),
                A_6 = al_nth(2, Ins1),
                B_6 = al_nth(3, Ins1),
                case ((A_6 =:= D) andalso (not (B_6 =:= D)) andalso (B_6 < 31)) of
                    true -> ['mvn-r', Dst_6, B_6];
                    false -> case ((B_6 =:= D) andalso (not (A_6 =:= D)) andalso (A_6 < 31)) of
                        true -> ['mvn-r', Dst_6, A_6];
                        false -> nil
                    end
                end;
                false -> case ((Imm_1 >= 0) andalso (Imm_1 =< 4094)) of
                    true -> K = al_wrap((Imm_1 + 1)),
                    case Op1 of
                        'cmp-r' -> case (al_truthy(DDead1) andalso
                            (al_nth(2, Ins1) =:= D) andalso
                            (not (al_nth(1, Ins1) =:= D)) andalso
                            (al_nth(1, Ins1) < 31)) of
                            true -> ['cmn-i', al_nth(1, Ins1), K];
                            false -> nil
                        end;
                        'add-r' -> Dst_7 = al_nth(1, Ins1),
                        A_7 = al_nth(2, Ins1),
                        B_7 = al_nth(3, Ins1),
                        case (not ((Dst_7 < 31) andalso (al_truthy(DDead1) orelse (Dst_7 =:= D)))) of
                            true -> nil;
                            false -> case ((A_7 =:= D) andalso (not (B_7 =:= D)) andalso (B_7 < 31)) of
                                true -> ['sub-i', Dst_7, B_7, K];
                                false -> case ((B_7 =:= D) andalso (not (A_7 =:= D)) andalso (A_7 < 31)) of
                                    true -> ['sub-i', Dst_7, A_7, K];
                                    false -> nil
                                end
                            end
                        end;
                        'sub-r' -> Dst_8 = al_nth(1, Ins1),
                        A_8 = al_nth(2, Ins1),
                        B_8 = al_nth(3, Ins1),
                        case ((Dst_8 < 31) andalso
                            (al_truthy(DDead1) orelse (Dst_8 =:= D)) andalso
                            (B_8 =:= D) andalso
                            (not (A_8 =:= D)) andalso
                            (A_8 < 31)) of
                            true -> ['add-i', Dst_8, A_8, K];
                            false -> nil
                        end;
                        _ -> nil
                    end;
                    false -> nil
                end
            end
        end;
        cset -> Cc = al_nth(2, Ins),
        case (xa_be_a64_cc_code(Cc) >= 14) of
            true -> nil;
            false ->
                case Op1 of
                    AlCase_3 when AlCase_3 =:= cbz; AlCase_3 =:= cbnz -> case (al_truthy(DDead1) andalso (al_nth(1, Ins1) =:= D)) of
                        true ->
                            [
                                bcond,
                                case (Op1 =:= cbz) of
                                    true -> xa_be_a64_invert_cc(Cc);
                                    false -> Cc
                                end,
                                al_nth(2, Ins1)
                            ];
                        false -> nil
                    end;
                    'add-r' -> Dst_9 = al_nth(1, Ins1),
                    A_9 = al_nth(2, Ins1),
                    B_9 = al_nth(3, Ins1),
                    case (not (al_truthy(DDead1) orelse (Dst_9 =:= D))) of
                        true -> nil;
                        false -> case ((A_9 =:= D) andalso (not (B_9 =:= D)) andalso (B_9 < 31)) of
                            true -> [csinc, Dst_9, B_9, B_9, xa_be_a64_invert_cc(Cc)];
                            false -> case ((B_9 =:= D) andalso (not (A_9 =:= D)) andalso (A_9 < 31)) of
                                true -> [csinc, Dst_9, A_9, A_9, xa_be_a64_invert_cc(Cc)];
                                false -> nil
                            end
                        end
                    end;
                    _ -> nil
                end
        end;
        _ -> xa_be_a64_peep_bwd_fuse2_g2(Ins, Ins1, DDead1, Rest, FlagM, FtFdead, Op, Op1, D)
    end.

%% Dispatch group 2 of `xa-be-a64-peep-bwd-fuse2` covering the `neg-r` through `ubfm sbfm` arms, split out to
%% respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-bwd-fuse2-g3`.
% local
xa_be_a64_peep_bwd_fuse2_g2(Ins, Ins1, DDead1, Rest, FlagM, FtFdead, Op, Op1, D) ->
    case Op of
        'neg-r' -> case ((Op1 =:= csel) andalso (al_truthy(DDead1) orelse (al_nth(1, Ins1) =:= D))) of
            true -> xa_be_a64_peep_fold_csel_op(Ins, Ins1);
            false -> nil
        end;
        'mvn-r' -> S = al_nth(2, Ins),
        case ((Op1 =:= 'and-r') andalso (S < 31) andalso (al_truthy(DDead1) orelse (al_nth(1, Ins1) =:= D))) of
            true -> Dst = al_nth(1, Ins1),
            A = al_nth(2, Ins1),
            B = al_nth(3, Ins1),
            case ((A =:= D) andalso (not (B =:= D)) andalso (B < 31)) of
                true -> ['bic-r', Dst, B, S];
                false -> case ((B =:= D) andalso (not (A =:= D)) andalso (A < 31)) of
                    true -> ['bic-r', Dst, A, S];
                    false -> nil
                end
            end;
            false -> case ((Op1 =:= csel) andalso (al_truthy(DDead1) orelse (al_nth(1, Ins1) =:= D))) of
                true -> xa_be_a64_peep_fold_csel_op(Ins, Ins1);
                false -> nil
            end
        end;
        AlCase_1 when AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i' -> Cf = case ((Op =:= 'add-i') andalso
            (Op1 =:= csel) andalso
            (al_truthy(DDead1) orelse (al_nth(1, Ins1) =:= D))) of
            true -> xa_be_a64_peep_fold_csel_op(Ins, Ins1);
            false -> nil
        end,
        case (not (Cf =:= nil orelse Cf =:= [])) of
            true -> Cf;
            false -> xa_be_a64_peep_bwd_fold_add_mem(Ins, Ins1, DDead1)
        end;
        AlCase_2 when AlCase_2 =:= 'add-r'; AlCase_2 =:= 'add-r-lsl' -> Rn = al_nth(2, Ins),
        Rm = al_nth(3, Ins),
        Sh = case (Op =:= 'add-r-lsl') of
            true -> al_nth(4, Ins);
            false -> 0
        end,
        case (not ((Rn < 31) andalso (Rm < 31) andalso (al_nth(2, Ins1) =:= D) andalso (al_nth(3, Ins1) =:= 0))) of
            true -> nil;
            false ->
                Li = xa_be_a64_peep_load_rx_info(Op1),
                case ((not (Li =:= nil orelse Li =:= [])) andalso
                    al_truthy(case al_truthy(xa_be_a64_peep_fp_rx_op_p(al_car(Li))) of
                        true -> DDead1;
                        false ->
                            case DDead1 of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    (al_nth(1, Ins1) =:= D)
                            end
                    end)) of
                    true ->
                        case (Sh =:= 0) of
                            true -> [al_car(Li), al_nth(1, Ins1), Rn, Rm, 0];
                            false -> case ((al_cdr(Li) > 0) andalso (Sh =:= al_cdr(Li))) of
                                true -> [al_car(Li), al_nth(1, Ins1), Rn, Rm, 1];
                                false -> nil
                            end
                        end;
                    false ->
                        Si = xa_be_a64_peep_store_rx_info(Op1),
                        case ((not (Si =:= nil orelse Si =:= [])) andalso
                            al_truthy(DDead1) andalso
                            (al_truthy(xa_be_a64_peep_fp_rx_op_p(al_car(Si))) orelse (not (al_nth(1, Ins1) =:= D)))) of
                            true ->
                                case (Sh =:= 0) of
                                    true -> [al_car(Si), al_nth(1, Ins1), Rn, Rm, 0];
                                    false -> case ((al_cdr(Si) > 0) andalso (Sh =:= al_cdr(Si))) of
                                        true -> [al_car(Si), al_nth(1, Ins1), Rn, Rm, 1];
                                        false -> nil
                                    end
                                end;
                            false -> nil
                        end
                end
        end;
        AlCase_3 when AlCase_3 =:= 'and-bm'; AlCase_3 =:= 'and-bm0' -> Rn_1 = al_nth(2, Ins),
        Immr = al_nth(3, Ins),
        Imms = al_nth(4, Ins),
        case (not (Rn_1 < 31)) of
            true -> nil;
            false ->
                case Op1 of
                    AlCase_4 when AlCase_4 =:= cbz; AlCase_4 =:= cbnz -> case ((Op =:= 'and-bm') andalso
                        (Imms =:= 0) andalso
                        al_truthy(DDead1) andalso
                        (al_nth(1, Ins1) =:= D)) of
                        true ->
                            [
                                case (Op1 =:= cbz) of
                                    true -> tbz;
                                    false -> tbnz
                                end,
                                Rn_1,
                                (al_wrap((64 - Immr)) band 63),
                                al_nth(2, Ins1)
                            ];
                        false -> nil
                    end;
                    'cmp-i' -> case (al_truthy(DDead1) andalso
                        (al_nth(1, Ins1) =:= D) andalso
                        (al_nth(2, Ins1) =:= 0) andalso
                        al_truthy(xa_be_a64_peep_c_free_readers_p(Rest, FlagM, FtFdead, 16))) of
                        true ->
                            [
                                case (Op =:= 'and-bm') of
                                    true -> 'tst-bm';
                                    false -> 'tst-bm0'
                                end,
                                Rn_1,
                                Immr,
                                Imms
                            ];
                        false -> nil
                    end;
                    ubfm -> case ((Op =:= 'and-bm') andalso
                        (al_nth(2, Ins1) =:= D) andalso
                        (al_nth(4, Ins1) =:= 63) andalso
                        (al_truthy(DDead1) orelse (al_nth(1, Ins1) =:= D))) of
                        true ->
                            R = (al_wrap((64 - Immr)) band 63),
                            W = al_wrap((Imms + 1)),
                            Sh_1 = al_nth(3, Ins1),
                            case ((al_wrap((R + W)) =< 64) andalso (R =< Sh_1) andalso (Sh_1 < al_wrap((R + W)))) of
                                true -> [ubfm, al_nth(1, Ins1), Rn_1, Sh_1, al_wrap((al_wrap((R + W)) - 1))];
                                false -> nil
                            end;
                        false -> nil
                    end;
                    _ -> nil
                end
        end;
        AlCase_5 when AlCase_5 =:= ubfm; AlCase_5 =:= sbfm -> Sk = xa_be_a64_peep_shift_kind(Ins),
        Rn_2 = al_nth(2, Ins),
        case ((Sk =:= nil orelse Sk =:= []) orelse (not (Rn_2 < 31))) of
            true -> nil;
            false -> case (((al_car(Sk) =:= lsr) orelse (al_car(Sk) =:= asr)) andalso
                (Op1 =:= 'and-bm') andalso
                (al_nth(2, Ins1) =:= D) andalso
                (al_nth(3, Ins1) =:= 0) andalso
                (al_truthy(DDead1) orelse (al_nth(1, Ins1) =:= D)) andalso
                (al_wrap((al_cdr(Sk) + al_nth(4, Ins1))) =< 63)) of
                true -> [ubfm, al_nth(1, Ins1), Rn_2, al_cdr(Sk), al_wrap((al_cdr(Sk) + al_nth(4, Ins1)))];
                false -> case ((al_car(Sk) =:= lsl) andalso
                    ((Op1 =:= sbfm) orelse (Op1 =:= ubfm)) andalso
                    (al_nth(2, Ins1) =:= D) andalso
                    (al_nth(4, Ins1) =:= 63) andalso
                    (al_nth(3, Ins1) >= al_cdr(Sk)) andalso
                    (al_truthy(DDead1) orelse (al_nth(1, Ins1) =:= D))) of
                    true -> [Op1, al_nth(1, Ins1), Rn_2, al_wrap((al_nth(3, Ins1) - al_cdr(Sk))), al_wrap((63 - al_cdr(Sk)))];
                    false -> case ((al_car(Sk) =:= asr) andalso
                        (Op1 =:= sbfm) andalso
                        (al_nth(2, Ins1) =:= D) andalso
                        (al_nth(3, Ins1) =:= 0) andalso
                        (al_truthy(DDead1) orelse (al_nth(1, Ins1) =:= D)) andalso
                        (al_wrap((al_cdr(Sk) + al_nth(4, Ins1))) =< 63)) of
                        true -> [sbfm, al_nth(1, Ins1), Rn_2, al_cdr(Sk), al_wrap((al_cdr(Sk) + al_nth(4, Ins1)))];
                        false -> case ((Op1 =:= 'cmp-r') andalso
                            al_truthy(DDead1) andalso
                            (al_nth(2, Ins1) =:= D) andalso
                            (not (al_nth(1, Ins1) =:= D)) andalso
                            (al_nth(1, Ins1) < 31)) of
                            true -> [
                                case al_car(Sk) of
                                    lsl -> 'cmp-r-lsl';
                                    lsr -> 'cmp-r-lsr';
                                    _ -> 'cmp-r-asr'
                                end,
                                al_nth(1, Ins1),
                                Rn_2,
                                al_cdr(Sk)
                            ];
                            false -> case ((Op1 =:= 'tst-r') andalso al_truthy(DDead1)) of
                                true -> A_1 = al_nth(1, Ins1),
                                B_1 = al_nth(2, Ins1),
                                Top = case al_car(Sk) of
                                    lsl -> 'tst-r-lsl';
                                    lsr -> 'tst-r-lsr';
                                    _ -> 'tst-r-asr'
                                end,
                                case ((B_1 =:= D) andalso (not (A_1 =:= D)) andalso (A_1 < 31)) of
                                    true -> [Top, A_1, Rn_2, al_cdr(Sk)];
                                    false -> case ((A_1 =:= D) andalso (not (B_1 =:= D)) andalso (B_1 < 31)) of
                                        true -> [Top, B_1, Rn_2, al_cdr(Sk)];
                                        false -> nil
                                    end
                                end;
                                false -> Mop = xa_be_a64_peep_sh_op(Op1, al_car(Sk)),
                                case ((Mop =:= nil orelse Mop =:= []) orelse
                                    (not (al_truthy(DDead1) orelse (al_nth(1, Ins1) =:= D)))) of
                                    true -> nil;
                                    false ->
                                        Dst_1 = al_nth(1, Ins1),
                                        A_2 = al_nth(2, Ins1),
                                        B_2 = al_nth(3, Ins1),
                                        case ((B_2 =:= D) andalso (not (A_2 =:= D)) andalso (A_2 < 31)) of
                                            true -> [Mop, Dst_1, A_2, Rn_2, al_cdr(Sk)];
                                            false -> case ((not (Op1 =:= 'sub-r')) andalso (A_2 =:= D) andalso (not (B_2 =:= D)) andalso (B_2 < 31)) of
                                                true -> [Mop, Dst_1, B_2, Rn_2, al_cdr(Sk)];
                                                false -> nil
                                            end
                                        end
                                end
                            end
                        end
                    end
                end
            end
        end;
        _ -> xa_be_a64_peep_bwd_fuse2_g3(Ins, Ins1, DDead1, Op, Op1, D)
    end.

%% Dispatch group 3 of `xa-be-a64-peep-bwd-fuse2` covering the `mul` through `adr-lbl` arms, split out to
%% respect the function size cap; it also holds the original fallback.
% local
xa_be_a64_peep_bwd_fuse2_g3(Ins, Ins1, DDead1, Op, Op1, D) ->
    case Op of
        mul -> case (not (al_truthy(DDead1) orelse
            (((Op1 =:= 'add-r') orelse (Op1 =:= 'sub-r')) andalso (al_nth(1, Ins1) =:= D)))) of
            true -> nil;
            false -> case (Op1 =:= 'add-r') of
                true -> Dst = al_nth(1, Ins1),
                A = al_nth(2, Ins1),
                B = al_nth(3, Ins1),
                case ((A =:= D) andalso (not (B =:= D)) andalso (B < 31)) of
                    true -> [madd, Dst, al_nth(2, Ins), al_nth(3, Ins), B];
                    false -> case ((B =:= D) andalso (not (A =:= D)) andalso (A < 31)) of
                        true -> [madd, Dst, al_nth(2, Ins), al_nth(3, Ins), A];
                        false -> nil
                    end
                end;
                false -> case (Op1 =:= 'sub-r') of
                    true -> Dst_1 = al_nth(1, Ins1),
                    A_1 = al_nth(2, Ins1),
                    B_1 = al_nth(3, Ins1),
                    case ((B_1 =:= D) andalso (not (A_1 =:= D)) andalso (A_1 < 31)) of
                        true -> [msub, Dst_1, al_nth(2, Ins), al_nth(3, Ins), A_1];
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end;
        'adr-lbl' -> Lbl = al_nth(2, Ins),
        case (not al_truthy(xa_be_a64_peep_aligned8_lbl_p(Lbl))) of
            true -> nil;
            false ->
                case Op1 of
                    AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x' -> case ((al_nth(2, Ins1) =:= D) andalso
                        (al_nth(3, Ins1) =:= 0) andalso
                        (al_nth(1, Ins1) < 31) andalso
                        (al_truthy(DDead1) orelse (al_nth(1, Ins1) =:= D))) of
                        true -> ['adr-ldr-x', al_nth(1, Ins1), Lbl];
                        false -> nil
                    end;
                    AlCase_2 when AlCase_2 =:= 'str-x'; AlCase_2 =:= 'stur-x' -> case (al_truthy(DDead1) andalso
                        (al_nth(2, Ins1) =:= D) andalso
                        (al_nth(3, Ins1) =:= 0) andalso
                        (not (al_nth(1, Ins1) =:= D))) of
                        true -> ['adr-str-x', al_nth(1, Ins1), D, Lbl];
                        false -> nil
                    end;
                    'add-i' -> case ((al_nth(2, Ins1) =:= D) andalso
                        (al_nth(1, Ins1) < 31) andalso
                        (al_nth(3, Ins1) >= 0) andalso
                        (al_nth(3, Ins1) =< 7) andalso
                        (al_truthy(DDead1) orelse (al_nth(1, Ins1) =:= D))) of
                        true -> ['adr-lbl-add', al_nth(1, Ins1), Lbl, al_nth(3, Ins1)];
                        false -> nil
                    end;
                    _ -> nil
                end
        end;
        _ -> nil
    end.

%% Like `xa-be-a64-peep-flags-dead-blk-p`, but uses `ft-fdead` on block fallthrough and steps past flag-transparent
%% `cbz`/`cbnz`/`tbz`/`tbnz` when the branch target also kills NZCV.
% local
xa_be_a64_peep_flags_dead_blk_ft_p(Rest, FlagM, FtFdead, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false -> case (Rest =:= nil orelse Rest =:= []) of
            true -> FtFdead;
            false -> Ins = al_car(Rest),
            Op = al_car(Ins),
            case al_truthy(xa_be_a64_peep_flag_sink_p(Op)) of
                true -> true;
                false -> case al_truthy(xa_be_a64_peep_flag_reader_p(Op)) of
                    true -> nil;
                    false -> case (Op =:= b) of
                        true -> ((not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins)))) orelse
                            ((not (FlagM =:= nil orelse FlagM =:= [])) andalso maps:is_key(al_nth(1, Ins), FlagM)));
                        false -> case ((Op =:= cbz) orelse (Op =:= cbnz) orelse (Op =:= 'cbz-far') orelse (Op =:= 'cbnz-far')) of
                            true -> Tgt = al_nth(2, Ins),
                            case ((not al_truthy(xa_be_x64_peep_local_lbl_p(Tgt))) orelse
                                ((not (FlagM =:= nil orelse FlagM =:= [])) andalso maps:is_key(Tgt, FlagM))) of
                                true -> xa_be_a64_peep_flags_dead_blk_ft_p(al_cdr(Rest), FlagM, FtFdead, al_wrap((Fuel - 1)));
                                false -> nil
                            end;
                            false -> case ((Op =:= tbz) orelse (Op =:= tbnz) orelse (Op =:= 'tbz-far') orelse (Op =:= 'tbnz-far')) of
                                true -> Tgt_1 = al_nth(3, Ins),
                                case ((not al_truthy(xa_be_x64_peep_local_lbl_p(Tgt_1))) orelse
                                    ((not (FlagM =:= nil orelse FlagM =:= [])) andalso maps:is_key(Tgt_1, FlagM))) of
                                    true -> xa_be_a64_peep_flags_dead_blk_ft_p(al_cdr(Rest), FlagM, FtFdead, al_wrap((Fuel - 1)));
                                    false -> nil
                                end;
                                false -> case ((Op =:= lbl) orelse (Op =:= 'b-far') orelse (Op =:= br)) of
                                    true -> nil;
                                    false -> xa_be_a64_peep_flags_dead_blk_ft_p(al_cdr(Rest), FlagM, FtFdead, al_wrap((Fuel - 1)))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Fold `cset r cc; [neg-r t s;] cmp-i r 0; csel/csinc/csinv/csneg/bcond ... eq/ne` when `r` and NZCV flags are dead.
%% Returns `(fused-ins tail-out tail-lout)` or nil.
xa_be_a64_peep_bwd_fuse_cset_cmp(Ins, Out, Lout, FlagM, FtFdead) ->
    R = al_nth(1, Ins),
    Cc = al_nth(2, Ins),
    case ((R < 0) orelse
        (R > 25) orelse
        (xa_be_a64_cc_code(Cc) >= 14) orelse
        (not ((is_list(Out) andalso Out =/= []) andalso al_pairp(al_cdr(Out))))) of
        true -> nil;
        false ->
            O0 = al_car(Out),
            O1 = al_car(al_cdr(Out)),
            Rbit = xa_be_a64_peep_gbit(R),
            case ((al_car(O0) =:= 'cmp-i') andalso
                (al_nth(1, O0) =:= R) andalso
                (al_nth(2, O0) =:= 0) andalso
                ((al_car(O1) =:= csel) orelse
                    (al_car(O1) =:= csinc) orelse
                    (al_car(O1) =:= csinv) orelse
                    (al_car(O1) =:= csneg)) andalso
                ((al_nth(4, O1) =:= "ne") orelse (al_nth(4, O1) =:= "eq")) andalso
                (not (al_nth(2, O1) =:= R)) andalso
                (not (al_nth(3, O1) =:= R))) of
                true -> LiveAft = al_car(al_cdr(Lout)),
                TailOut = al_cdr(al_cdr(Out)),
                TailLout = al_cdr(al_cdr(Lout)),
                case (((al_nth(1, O1) =:= R) orelse ((LiveAft band Rbit) =:= 0)) andalso
                    al_truthy(xa_be_a64_peep_flags_dead_blk_ft_p(TailOut, FlagM, FtFdead, 16))) of
                    true ->
                        EffCc = case (al_nth(4, O1) =:= "ne") of
                            true -> Cc;
                            false -> xa_be_a64_invert_cc(Cc)
                        end,
                        [[al_car(O1), al_nth(1, O1), al_nth(2, O1), al_nth(3, O1), EffCc], TailOut, TailLout];
                    false -> nil
                end;
                false -> case ((al_car(O0) =:= 'cmp-i') andalso
                    (al_nth(1, O0) =:= R) andalso
                    (al_nth(2, O0) =:= 0) andalso
                    (al_car(O1) =:= bcond) andalso
                    ((al_nth(1, O1) =:= "ne") orelse (al_nth(1, O1) =:= "eq"))) of
                    true -> LiveAft_1 = al_car(al_cdr(Lout)),
                    TailOut_1 = al_cdr(al_cdr(Out)),
                    TailLout_1 = al_cdr(al_cdr(Lout)),
                    Tgt = al_nth(2, O1),
                    case (((LiveAft_1 band Rbit) =:= 0) andalso
                        al_truthy(xa_be_a64_peep_flags_dead_blk_ft_p(TailOut_1, FlagM, FtFdead, 16)) andalso
                        ((not al_truthy(xa_be_x64_peep_local_lbl_p(Tgt))) orelse maps:is_key(Tgt, FlagM))) of
                        true ->
                            EffCc_1 = case (al_nth(1, O1) =:= "ne") of
                                true -> Cc;
                                false -> xa_be_a64_invert_cc(Cc)
                            end,
                            [[bcond, EffCc_1, Tgt], TailOut_1, TailLout_1];
                        false -> nil
                    end;
                    false -> case ((al_car(O0) =:= 'neg-r') andalso
                        al_pairp(al_cdr(al_cdr(Out))) andalso
                        al_truthy(begin
                            O2 = al_car(al_cdr(al_cdr(Out))),
                            ((al_car(O1) =:= 'cmp-i') andalso
                                (al_nth(1, O1) =:= R) andalso
                                (al_nth(2, O1) =:= 0) andalso
                                (al_car(O2) =:= csel) andalso
                                ((al_nth(4, O2) =:= "ne") orelse (al_nth(4, O2) =:= "eq")))
                        end)) of
                        true -> Treg = al_nth(1, O0),
                        Sreg = al_nth(2, O0),
                        O2_1 = al_car(al_cdr(al_cdr(Out))),
                        Dst = al_nth(1, O2_1),
                        A = al_nth(2, O2_1),
                        B = al_nth(3, O2_1),
                        C2 = al_nth(4, O2_1),
                        LiveAft_2 = al_car(al_cdr(al_cdr(Lout))),
                        TailOut_2 = al_cdr(al_cdr(al_cdr(Out))),
                        TailLout_2 = al_cdr(al_cdr(al_cdr(Lout))),
                        case ((Treg >= 0) andalso
                            (Treg =< 25) andalso
                            (not (Treg =:= R)) andalso
                            (not (Sreg =:= R)) andalso
                            (not (Treg =:= Sreg)) andalso
                            (Sreg < 31) andalso
                            ((Dst =:= R) orelse ((LiveAft_2 band Rbit) =:= 0)) andalso
                            ((Dst =:= Treg) orelse ((LiveAft_2 band xa_be_a64_peep_gbit(Treg)) =:= 0)) andalso
                            al_truthy(xa_be_a64_peep_flags_dead_blk_p(TailOut_2, FlagM, 16))) of
                            true ->
                                EffCc_2 = case (C2 =:= "ne") of
                                    true -> Cc;
                                    false -> xa_be_a64_invert_cc(Cc)
                                end,
                                case ((A =:= Treg) andalso (B =:= Sreg)) of
                                    true -> [[csneg, Dst, Sreg, Sreg, xa_be_a64_invert_cc(EffCc_2)], TailOut_2, TailLout_2];
                                    false -> case ((A =:= Sreg) andalso (B =:= Treg)) of
                                        true -> [[csneg, Dst, Sreg, Sreg, EffCc_2], TailOut_2, TailLout_2];
                                        false -> nil
                                    end
                                end;
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Check whether `op` is a pure flag-only compare/test opcode safe to delete when immediately overwritten by a flag sink.
xa_be_a64_peep_pure_cmp_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmp-i12'; AlCase_1 =:= 'cmn-i12'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-r-lsl'; AlCase_1 =:= 'cmp-r-lsr'; AlCase_1 =:= 'cmp-r-asr'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'tst-bm0'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'tst-r-lsl'; AlCase_1 =:= 'tst-r-lsr'; AlCase_1 =:= 'tst-r-asr' -> true;
        _ -> nil
    end.

%% Return the highest zero-extended bit index for a narrow zero-extending load opcode (`ldr-b/h/w`), or -1.
xa_be_a64_peep_zload_top(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldr-rb' -> 7;
        AlCase_2 when AlCase_2 =:= 'ldr-h'; AlCase_2 =:= 'ldur-h'; AlCase_2 =:= 'ldr-rh' -> 15;
        AlCase_3 when AlCase_3 =:= 'ldr-w'; AlCase_3 =:= 'ldur-w'; AlCase_3 =:= 'ldr-rw' -> 31;
        _ -> -1
    end.

%% Fold an address add across one independent ordinary load without changing memory order.
%% The load must neither consume the address temporary nor overwrite either component of the address.
xa_be_a64_peep_bwd_fold_addr_middle(Ins, Mid, Mem, Laft) ->
    D = al_nth(1, Ins),
    Rn = al_nth(2, Ins),
    Rm = al_nth(3, Ins),
    Op = al_car(Mid),
    case ((D >= 0) andalso
        (D =< 25) andalso
        ((not al_null(xa_be_a64_peep_load_wk(Op))) orelse
            al_truthy(case Op of
                AlCase_1 when AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldrsb-rx' -> true;
                _ -> nil
            end)) andalso
        (not (al_nth(1, Mid) =:= Rn)) andalso
        (not (al_nth(1, Mid) =:= Rm)) andalso
        (not (al_nth(1, Mid) =:= D)) andalso
        (not (al_nth(2, Mid) =:= D)) andalso
        ((not al_null(xa_be_a64_peep_load_wk(Op))) orelse (not (al_nth(3, Mid) =:= D))) andalso
        al_pairp(al_cdr(al_cdr(Mem))) andalso
        (al_nth(2, Mem) =:= D)) of
        true -> xa_be_a64_peep_bwd_fuse2(Ins, Mem, ((Laft band xa_be_a64_peep_gbit(D)) =:= 0), nil, nil, nil);
        false -> nil
    end.

%% Fold 3-instruction backward patterns, returning `(kind ins-a ins-b tail-out tail-lout laft)` or nil.
%% Keep independent loads in place when eliding an address calculation or a shifted comparison temporary.
xa_be_a64_peep_bwd_fuse3(Ins, Out, Lout, FlagM, FtFdead) ->
    case (not ((is_list(Out) andalso Out =/= []) andalso al_pairp(al_cdr(Out)))) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            O0 = al_car(Out),
            O1 = al_car(al_cdr(Out)),
            TailOut = al_cdr(al_cdr(Out)),
            TailLout = al_cdr(al_cdr(Lout)),
            case ((Op =:= 'add-r') orelse (Op =:= 'add-r-lsl')) of
                true -> Laft = al_car(al_cdr(Lout)),
                Fused = xa_be_a64_peep_bwd_fold_addr_middle(Ins, O0, O1, Laft),
                case (Fused =:= nil orelse Fused =:= []) of
                    true -> nil;
                    false -> [addr, O0, Fused, TailOut, TailLout, Laft]
                end;
                false -> case (((Op =:= ubfm) orelse (Op =:= sbfm)) andalso
                    (al_car(O0) =:= 'cmp-r') andalso
                    (al_car(O1) =:= bcond)) of
                    true -> D = al_nth(1, Ins),
                    Rn = al_nth(2, Ins),
                    Sk = xa_be_a64_peep_shift_kind(Ins),
                    B = al_nth(2, O0),
                    Cc = al_nth(1, O1),
                    Tgt = al_nth(2, O1),
                    Sw = xa_be_a64_swap_cc(Cc),
                    case ((not (Sk =:= nil orelse Sk =:= [])) andalso
                        (not (Sw =:= nil orelse Sw =:= [])) andalso
                        (D >= 0) andalso
                        (D =< 25) andalso
                        (Rn < 31) andalso
                        (al_nth(1, O0) =:= D) andalso
                        (not (B =:= D)) andalso
                        (B < 31) andalso
                        ((al_car(Lout) band xa_be_a64_peep_gbit(D)) =:= 0) andalso
                        al_truthy(case (TailOut =:= nil orelse TailOut =:= []) of
                            true -> FtFdead;
                            false -> xa_be_a64_peep_flags_dead_blk_p(TailOut, FlagM, 16)
                        end) andalso
                        ((not al_truthy(xa_be_x64_peep_local_lbl_p(Tgt))) orelse maps:is_key(Tgt, FlagM))) of
                        true ->
                            Cop = case al_car(Sk) of
                                lsl -> 'cmp-r-lsl';
                                lsr -> 'cmp-r-lsr';
                                _ -> 'cmp-r-asr'
                            end,
                            [shcmp, [Cop, B, Rn, al_cdr(Sk)], [bcond, Sw, Tgt], TailOut, TailLout, al_car(al_cdr(Lout))];
                        false -> nil
                    end;
                    false -> case (Op =:= mul) of
                        true -> D_1 = al_nth(1, Ins),
                        Rn_1 = al_nth(2, Ins),
                        Rm = al_nth(3, Ins),
                        Op1 = al_car(O1),
                        Laft_1 = al_car(al_cdr(Lout)),
                        case ((D_1 >= 0) andalso
                            (D_1 =< 25) andalso
                            (Rn_1 < 31) andalso
                            (Rm < 31) andalso
                            ((Op1 =:= 'add-r') orelse (Op1 =:= 'sub-r')) andalso
                            al_truthy(xa_be_a64_peep_pure_reg_mid_p(O0)) andalso
                            al_truthy(begin
                                Md = al_nth(1, O0),
                                ((not (Md =:= D_1)) andalso
                                    (not (Md =:= Rn_1)) andalso
                                    (not (Md =:= Rm)) andalso
                                    (not al_truthy(xa_be_a64_peep_mid_reads_p(O0, D_1))))
                            end) andalso
                            ((al_nth(1, O1) =:= D_1) orelse ((Laft_1 band xa_be_a64_peep_gbit(D_1)) =:= 0))) of
                            true ->
                                Fused_1 = xa_be_a64_peep_bwd_fuse2(Ins, O1, ((Laft_1 band xa_be_a64_peep_gbit(D_1)) =:= 0), nil, nil, nil),
                                case (Fused_1 =:= nil orelse Fused_1 =:= []) of
                                    true -> nil;
                                    false -> [madd, O0, Fused_1, TailOut, TailLout, Laft_1]
                                end;
                            false -> nil
                        end;
                        false -> case ((xa_be_a64_peep_zload_top(Op) >= 0) andalso
                            (al_car(O0) =:= ubfm) andalso
                            ((al_car(O1) =:= 'cmp-i') orelse (al_car(O1) =:= 'sub-i'))) of
                            true -> Ztop = xa_be_a64_peep_zload_top(Op),
                            D_2 = al_nth(1, Ins),
                            D2 = al_nth(1, O0),
                            Immr = al_nth(3, O0),
                            Imms = al_nth(4, O0),
                            IsLsl = ((Immr >= 1) andalso (Imms =:= al_wrap((Immr - 1)))),
                            K = case al_truthy(IsLsl) of
                                true -> al_wrap((64 - Immr));
                                false -> 0
                            end,
                            Laft_2 = al_car(al_cdr(Lout)),
                            case ((al_car(O1) =:= 'cmp-i') andalso
                                al_truthy(IsLsl) andalso
                                (D_2 >= 0) andalso
                                (D_2 =< 25) andalso
                                (D2 >= 0) andalso
                                (D2 =< 25) andalso
                                (al_nth(2, O0) =:= D_2) andalso
                                (al_nth(1, O1) =:= D2) andalso
                                (al_wrap((Ztop + K)) =< 62) andalso
                                ((Laft_2 band xa_be_a64_peep_gbit(D2)) =:= 0) andalso
                                al_truthy(begin
                                    Imm = al_nth(2, O1),
                                    case (K >= 12) of
                                        true -> (Imm =:= 0);
                                        false -> ((Imm band al_wrap((al_wrap((1 bsl (K band 63))) - 1))) =:= 0)
                                    end
                                end)) of
                                true -> Imm_1 = al_nth(2, O1),
                                [
                                    zcmp,
                                    Ins,
                                    [
                                        'cmp-i',
                                        D_2,
                                        case (K >= 12) of
                                            true -> 0;
                                            false -> (Imm_1 bsr (K band 63))
                                        end
                                    ],
                                    TailOut,
                                    TailLout,
                                    Laft_2
                                ];
                                false -> case ((al_car(O1) =:= 'sub-i') andalso
                                    al_truthy(IsLsl) andalso
                                    (K < 12) andalso
                                    (D_2 >= 0) andalso
                                    (D_2 =< 25) andalso
                                    (D2 >= 0) andalso
                                    (D2 =< 25) andalso
                                    (al_nth(2, O0) =:= D_2) andalso
                                    (al_nth(2, O1) =:= D2) andalso
                                    (al_wrap((Ztop + K)) =< 62) andalso
                                    ((Laft_2 band xa_be_a64_peep_gbit(D2)) =:= 0) andalso
                                    (is_list(TailOut) andalso TailOut =/= []) andalso
                                    al_pairp(al_cdr(TailOut)) andalso
                                    al_truthy(begin
                                        Dst = al_nth(1, O1),
                                        O2 = al_car(TailOut),
                                        O3 = al_car(al_cdr(TailOut)),
                                        Lo = al_nth(3, O1),
                                        Mask = al_wrap((al_wrap((1 bsl (K band 63))) - 1)),
                                        case (Dst >= 0) of
                                            true ->
                                                case (Dst =< 25) of
                                                    true ->
                                                        case (not (Dst =:= D_2)) of
                                                            true ->
                                                                case (al_car(O2) =:= 'cmp-i') of
                                                                    true ->
                                                                        case (al_nth(1, O2) =:= Dst) of
                                                                            true ->
                                                                                case ((Lo band Mask) =:= 0) of
                                                                                    true ->
                                                                                        case ((al_nth(2, O2) band Mask) =:= 0) of
                                                                                            true ->
                                                                                                case ((al_car(TailLout) band xa_be_a64_peep_gbit(Dst)) =:= 0) of
                                                                                                    true ->
                                                                                                        case (al_car(O3) =:= bcond) of
                                                                                                            true ->
                                                                                                                case al_truthy(begin
                                                                                                                    Cc_1 = al_nth(1, O3),
                                                                                                                    ((Cc_1 =:= "ls") orelse
                                                                                                                        (Cc_1 =:= "hi") orelse
                                                                                                                        (Cc_1 =:= "cc") orelse
                                                                                                                        (Cc_1 =:= "lo") orelse
                                                                                                                        (Cc_1 =:= "cs") orelse
                                                                                                                        (Cc_1 =:= "hs") orelse
                                                                                                                        (Cc_1 =:= "eq") orelse
                                                                                                                        (Cc_1 =:= "ne"))
                                                                                                                end) of
                                                                                                                    true ->
                                                                                                                        begin
                                                                                                                            AfterO3 = al_cdr(al_cdr(TailOut)),
                                                                                                                            Tgt_1 = al_nth(2, O3),
                                                                                                                            case al_truthy(case (AfterO3 =:= nil orelse AfterO3 =:= []) of
                                                                                                                                true -> FtFdead;
                                                                                                                                false -> xa_be_a64_peep_flags_dead_blk_p(AfterO3, FlagM, 16)
                                                                                                                            end) of
                                                                                                                                true ->
                                                                                                                                    ((not al_truthy(xa_be_x64_peep_local_lbl_p(Tgt_1))) orelse maps:is_key(Tgt_1, FlagM));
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
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end
                                    end)) of
                                    true -> Dst_1 = al_nth(1, O1),
                                    O2_1 = al_car(TailOut),
                                    Lo2 = (al_nth(3, O1) bsr (K band 63)),
                                    Span2 = (al_nth(2, O2_1) bsr (K band 63)),
                                    LAfterO2 = al_car(TailLout),
                                    LBeforeO2 = (LAfterO2 bor xa_be_a64_peep_gbit(Dst_1)),
                                    [
                                        zrng,
                                        Ins,
                                        ['sub-i', Dst_1, D_2, Lo2],
                                        al_cons(['cmp-i', Dst_1, Span2], al_cdr(TailOut)),
                                        TailLout,
                                        LBeforeO2
                                    ];
                                    false -> nil
                                end
                            end;
                            false -> case (Op =:= cset) of
                                true -> R = al_nth(1, Ins),
                                Cc_2 = al_nth(2, Ins),
                                case ((R < 0) orelse
                                    (R > 25) orelse
                                    (xa_be_a64_cc_code(Cc_2) >= 14) orelse
                                    (not ((al_car(O0) =:= 'cmp-i') andalso (al_nth(1, O0) =:= R) andalso (al_nth(2, O0) =:= 0)))) of
                                    true -> nil;
                                    false ->
                                        Op1_1 = al_car(O1),
                                        Laft_3 = al_car(al_cdr(Lout)),
                                        case (((Op1_1 =:= csel) orelse (Op1_1 =:= csinc) orelse (Op1_1 =:= csinv) orelse (Op1_1 =:= csneg)) andalso
                                            ((al_nth(4, O1) =:= "ne") orelse (al_nth(4, O1) =:= "eq")) andalso
                                            al_truthy(xa_be_a64_peep_flags_dead_blk_ft_p(TailOut, FlagM, FtFdead, 16))) of
                                            true -> EffCc = case (al_nth(4, O1) =:= "ne") of
                                                true -> Cc_2;
                                                false -> xa_be_a64_invert_cc(Cc_2)
                                            end,
                                            [cset2, Ins, [Op1_1, al_nth(1, O1), al_nth(2, O1), al_nth(3, O1), EffCc], TailOut, TailLout, Laft_3];
                                            false -> case ((Op1_1 =:= bcond) andalso
                                                ((al_nth(1, O1) =:= "ne") orelse (al_nth(1, O1) =:= "eq")) andalso
                                                al_truthy(begin
                                                    Tgt_2 = al_nth(2, O1),
                                                    case al_truthy(xa_be_a64_peep_flags_dead_blk_ft_p(TailOut, FlagM, FtFdead, 16)) of
                                                        true ->
                                                            ((not al_truthy(xa_be_x64_peep_local_lbl_p(Tgt_2))) orelse maps:is_key(Tgt_2, FlagM));
                                                        false -> nil
                                                    end
                                                end)) of
                                                true -> EffCc_1 = case (al_nth(1, O1) =:= "ne") of
                                                    true -> Cc_2;
                                                    false -> xa_be_a64_invert_cc(Cc_2)
                                                end,
                                                [cset2, Ins, [bcond, EffCc_1, al_nth(2, O1)], TailOut, TailLout, Laft_3];
                                                false -> nil
                                            end
                                        end
                                end;
                                false -> case ((Op =:= 'neg-r') orelse
                                    (Op =:= 'mvn-r') orelse
                                    (Op =:= 'add-i') orelse
                                    (Op =:= movz) orelse
                                    (Op =:= movn)) of
                                    true -> xa_be_a64_peep_fold_csel_fuse3(Ins, Out, Lout);
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Drop a redundant exact-equal pure compare `ins` appearing after 1..3 non-flag-writing conditional ops
%% (`cset`/`csel`/`csinc`/`csinv`/`csneg`) that leave `ins`'s operand GPR(s) untouched. Returns `(out . lout)` or nil.
% local
xa_be_a64_peep_drop_dup_cmp_loop(Ins, R1, R2, Out, Lout, Steps, AccO, AccL) ->
    case ((Out =:= nil orelse Out =:= []) orelse (Steps =< 0)) of
        true -> nil;
        false ->
            Cur = al_car(Out),
            Cop = al_car(Cur),
            case (Cur =:= Ins) of
                true -> al_cons(xa_rev_prepend(AccO, al_cdr(Out)), xa_rev_prepend(AccL, al_cdr(Lout)));
                false -> case (((Cop =:= cset) orelse
                        (Cop =:= csel) orelse
                        (Cop =:= csinc) orelse
                        (Cop =:= csinv) orelse
                        (Cop =:= csneg)) andalso
                    (not (al_nth(1, Cur) =:= R1)) andalso
                    (not (al_nth(1, Cur) =:= R2))) of
                    true -> xa_be_a64_peep_drop_dup_cmp_loop(
                        Ins,
                        R1,
                        R2,
                        al_cdr(Out),
                        al_cdr(Lout),
                        al_wrap((Steps - 1)),
                        al_cons(Cur, AccO),
                        al_cons(al_car(Lout), AccL)
                    );
                    false -> nil
                end
            end
    end.

% local
xa_be_a64_peep_drop_dup_cmp(Ins, Out, Lout) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'tst-r' -> xa_be_a64_peep_drop_dup_cmp_loop(Ins, al_nth(1, Ins), al_nth(2, Ins), Out, Lout, 4, nil, nil);
        AlCase_2 when AlCase_2 =:= 'cmp-i'; AlCase_2 =:= 'cmn-i'; AlCase_2 =:= 'tst-bm'; AlCase_2 =:= 'tst-bm0' -> xa_be_a64_peep_drop_dup_cmp_loop(Ins, al_nth(1, Ins), -1, Out, Lout, 4, nil, nil);
        _ -> nil
    end.

%% Compute the distance (`0..4`) to the first `(mov-rr ...)` in `out` before any barrier, or `5` when none exists.
% local
xa_be_a64_peep_mov_dist(Out, Idx) ->
    case ((Out =:= nil orelse Out =:= []) orelse (Idx >= 5)) of
        true -> 5;
        false ->
            Op = al_car(al_car(Out)),
            case (Op =:= 'mov-rr') of
                true -> Idx;
                false -> case al_truthy(xa_be_a64_peep_retgt_barrier_p(Op)) of
                    true -> 5;
                    false -> xa_be_a64_peep_mov_dist(al_cdr(Out), al_wrap((Idx + 1)))
                end
            end
    end.

%% Advance `dmov` when prepending instruction with opcode `op` onto `out`.
% local
xa_be_a64_peep_next_dmov(Op, Dmov) ->
    case (Op =:= 'mov-rr') of
        true -> 0;
        false -> case al_truthy(xa_be_a64_peep_retgt_barrier_p(Op)) of
            true -> 5;
            false -> case (Dmov < 5) of
                true -> al_wrap((Dmov + 1));
                false -> 5
            end
        end
    end.

%% Fast 6-arg backward single-block pass with exact `dmov` tracking and packed `bcfg = (vec bl-use trap-live call-use-m flag-m ft-fdead)`.
% local
xa_be_a64_peep_bwd_blk_fast(RevInsns, Live, Out, Lout, Dmov, Bcfg) ->
    case (RevInsns =:= nil orelse RevInsns =:= []) of
        true -> Out;
        false ->
            Ins = al_car(RevInsns),
            Rem = al_cdr(RevInsns),
            Op = al_car(Ins),
            BlUse = al_at(Bcfg, 0),
            TrapLive = al_at(Bcfg, 1),
            CallUseM = al_at(Bcfg, 2),
            case Op of
                AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'stp-d-off'; AlCase_1 =:= 'stp-q-off'; AlCase_1 =:= 'ldp-off'; AlCase_1 =:= 'ldp-post'; AlCase_1 =:= 'ldp-d-off'; AlCase_1 =:= 'ldp-q-off'; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= svc; AlCase_1 =:= brk; AlCase_1 =:= nop -> Ud = xa_be_a64_peep_live_ud(Ins, BlUse, TrapLive, CallUseM),
                Nlive = ((Live band (536870911 bxor (Ud bsr 29))) bor (Ud band 536870911)),
                xa_be_a64_peep_bwd_blk_fast(
                    Rem,
                    Nlive,
                    al_cons(Ins, Out),
                    al_cons(Live, Lout),
                    xa_be_a64_peep_next_dmov(Op, Dmov),
                    Bcfg
                );
                _ -> case (al_truthy(xa_be_a64_peep_pure_dce_p(Ins)) andalso
                    ((Live band xa_be_a64_peep_gbit(al_car(al_cdr(Ins)))) =:= 0)) of
                    true -> xa_be_a64_peep_bwd_blk_fast(Rem, Live, Out, Lout, Dmov, Bcfg);
                    false -> case ((is_list(Out) andalso Out =/= []) andalso
                        al_truthy(xa_be_a64_peep_pure_cmp_p(Op)) andalso
                        al_truthy(xa_be_a64_peep_flag_sink_p(al_car(al_car(Out))))) of
                        true -> xa_be_a64_peep_bwd_blk_fast(Rem, Live, Out, Lout, Dmov, Bcfg);
                        false -> case ((is_list(Out) andalso Out =/= []) andalso
                            al_truthy(xa_be_a64_peep_pure_cmp_p(Op)) andalso
                            (not al_null(xa_be_a64_peep_drop_dup_cmp(Ins, Out, Lout)))) of
                            true -> Dc = xa_be_a64_peep_drop_dup_cmp(Ins, Out, Lout),
                            Out1 = al_car(Dc),
                            Lout1 = al_cdr(Dc),
                            Ud_1 = xa_be_a64_peep_live_ud(Ins, BlUse, TrapLive, CallUseM),
                            Nlive_1 = ((Live band (536870911 bxor (Ud_1 bsr 29))) bor (Ud_1 band 536870911)),
                            Nout = al_cons(Ins, Out1),
                            xa_be_a64_peep_bwd_blk_fast(
                                Rem,
                                Nlive_1,
                                Nout,
                                al_cons(Live, Lout1),
                                xa_be_a64_peep_mov_dist(Nout, 0),
                                Bcfg
                            );
                            false -> case (Out =:= nil orelse Out =:= []) of
                                true -> Ud_2 = xa_be_a64_peep_live_ud(Ins, BlUse, TrapLive, CallUseM),
                                Nlive_2 = ((Live band (536870911 bxor (Ud_2 bsr 29))) bor (Ud_2 band 536870911)),
                                xa_be_a64_peep_bwd_blk_fast(
                                    Rem,
                                    Nlive_2,
                                    al_cons(Ins, Out),
                                    al_cons(Live, Lout),
                                    xa_be_a64_peep_next_dmov(Op, 5),
                                    Bcfg
                                );
                                false -> FlagM = al_at(Bcfg, 3),
                                FtFdead = al_at(Bcfg, 4),
                                Fr = case (Op =:= cset) of
                                    true -> xa_be_a64_peep_bwd_fuse_cset_cmp(Ins, Out, Lout, FlagM, FtFdead);
                                    false -> nil
                                end,
                                case (not (Fr =:= nil orelse Fr =:= [])) of
                                    true ->
                                        Fins = al_nth(0, Fr),
                                        Tout = al_nth(1, Fr),
                                        Tlout = al_nth(2, Fr),
                                        Laft = case (al_car(al_car(Out)) =:= 'neg-r') of
                                            true -> al_nth(2, Lout);
                                            false -> al_nth(1, Lout)
                                        end,
                                        Ud_3 = xa_be_a64_peep_live_ud(Fins, BlUse, TrapLive, CallUseM),
                                        Nlive_3 = ((Laft band (536870911 bxor (Ud_3 bsr 29))) bor (Ud_3 band 536870911)),
                                        Nout_1 = al_cons(Fins, Tout),
                                        xa_be_a64_peep_bwd_blk_fast(
                                            Rem,
                                            Nlive_3,
                                            Nout_1,
                                            al_cons(Laft, Tlout),
                                            xa_be_a64_peep_mov_dist(Nout_1, 0),
                                            Bcfg
                                        );
                                    false ->
                                        F3 = case al_truthy(case Op of
                                            AlCase_2 when AlCase_2 =:= 'add-r'; AlCase_2 =:= 'add-r-lsl'; AlCase_2 =:= mul; AlCase_2 =:= ubfm; AlCase_2 =:= sbfm; AlCase_2 =:= 'ldr-b'; AlCase_2 =:= 'ldur-b'; AlCase_2 =:= 'ldr-rb'; AlCase_2 =:= 'ldr-h'; AlCase_2 =:= 'ldur-h'; AlCase_2 =:= 'ldr-rh'; AlCase_2 =:= 'ldr-w'; AlCase_2 =:= 'ldur-w'; AlCase_2 =:= 'ldr-rw'; AlCase_2 =:= cset; AlCase_2 =:= 'neg-r'; AlCase_2 =:= 'mvn-r'; AlCase_2 =:= 'add-i'; AlCase_2 =:= movz; AlCase_2 =:= movn -> true;
                                            _ -> nil
                                        end) of
                                            true -> xa_be_a64_peep_bwd_fuse3(Ins, Out, Lout, FlagM, FtFdead);
                                            false -> nil
                                        end,
                                        case (not (F3 =:= nil orelse F3 =:= [])) of
                                            true ->
                                                Ia = al_nth(1, F3),
                                                Ib = al_nth(2, F3),
                                                Tout_1 = al_nth(3, F3),
                                                Tlout_1 = al_nth(4, F3),
                                                Laft_1 = al_nth(5, F3),
                                                Udb = xa_be_a64_peep_live_ud(Ib, BlUse, TrapLive, CallUseM),
                                                Lmid = ((Laft_1 band (536870911 bxor (Udb bsr 29))) bor (Udb band 536870911)),
                                                Uda = xa_be_a64_peep_live_ud(Ia, BlUse, TrapLive, CallUseM),
                                                Nlive_4 = ((Lmid band (536870911 bxor (Uda bsr 29))) bor (Uda band 536870911)),
                                                Nout_2 = [Ia | al_cons(Ib, Tout_1)],
                                                xa_be_a64_peep_bwd_blk_fast(
                                                    Rem,
                                                    Nlive_4,
                                                    Nout_2,
                                                    [Lmid | al_cons(Laft_1, Tlout_1)],
                                                    xa_be_a64_peep_mov_dist(Nout_2, 0),
                                                    Bcfg
                                                );
                                            false ->
                                                F2 = case (al_truthy(case Op of
                                                        AlCase_3 when AlCase_3 =:= movz; AlCase_3 =:= movn; AlCase_3 =:= cset; AlCase_3 =:= 'neg-r'; AlCase_3 =:= 'mvn-r'; AlCase_3 =:= 'add-i'; AlCase_3 =:= 'sub-i'; AlCase_3 =:= 'add-r'; AlCase_3 =:= 'add-r-lsl'; AlCase_3 =:= 'and-bm'; AlCase_3 =:= 'and-bm0'; AlCase_3 =:= ubfm; AlCase_3 =:= sbfm; AlCase_3 =:= mul; AlCase_3 =:= 'adr-lbl' -> true;
                                                        _ -> nil
                                                    end) andalso
                                                    (al_car(al_cdr(Ins)) >= 0) andalso
                                                    (al_car(al_cdr(Ins)) =< 25)) of
                                                    true ->
                                                        xa_be_a64_peep_bwd_fuse2(
                                                            Ins,
                                                            al_car(Out),
                                                            ((al_car(Lout) band xa_be_a64_peep_gbit(al_car(al_cdr(Ins)))) =:= 0),
                                                            al_cdr(Out),
                                                            FlagM,
                                                            FtFdead
                                                        );
                                                    false -> nil
                                                end,
                                                case (not (F2 =:= nil orelse F2 =:= [])) of
                                                    true ->
                                                        Laft_2 = al_car(Lout),
                                                        case ((al_car(F2) =:= 'mov-rr') andalso (al_car(al_cdr(F2)) =:= al_nth(2, F2))) of
                                                            true ->
                                                                Nout_3 = al_cdr(Out),
                                                                xa_be_a64_peep_bwd_blk_fast(
                                                                    Rem,
                                                                    Laft_2,
                                                                    Nout_3,
                                                                    al_cdr(Lout),
                                                                    xa_be_a64_peep_mov_dist(Nout_3, 0),
                                                                    Bcfg
                                                                );
                                                            false ->
                                                                Ud_4 = xa_be_a64_peep_live_ud(F2, BlUse, TrapLive, CallUseM),
                                                                Nlive_5 = ((Laft_2 band (536870911 bxor (Ud_4 bsr 29))) bor (Ud_4 band 536870911)),
                                                                Nout_4 = al_cons(F2, al_cdr(Out)),
                                                                xa_be_a64_peep_bwd_blk_fast(
                                                                    Rem,
                                                                    Nlive_5,
                                                                    Nout_4,
                                                                    al_cons(Laft_2, al_cdr(Lout)),
                                                                    xa_be_a64_peep_mov_dist(Nout_4, 0),
                                                                    Bcfg
                                                                )
                                                        end;
                                                    false ->
                                                        Rm = case ((Dmov < 5) andalso
                                                            al_truthy(xa_be_a64_peep_retargetable_p(Ins)) andalso
                                                            al_truthy(xa_be_a64_peep_has_retgt_mov_p(al_car(al_cdr(Ins)), Out, 5))) of
                                                            true ->
                                                                xa_be_a64_peep_find_retgt_mov(
                                                                    al_car(al_cdr(Ins)),
                                                                    xa_be_a64_peep_gbit(al_car(al_cdr(Ins))),
                                                                    Out,
                                                                    Lout,
                                                                    BlUse,
                                                                    TrapLive,
                                                                    CallUseM,
                                                                    5,
                                                                    nil,
                                                                    nil
                                                                );
                                                            false -> nil
                                                        end,
                                                        case (not (Rm =:= nil orelse Rm =:= [])) of
                                                            true ->
                                                                D = al_car(al_cdr(Ins)),
                                                                Dbit = xa_be_a64_peep_gbit(D),
                                                                Rd2 = al_nth(0, Rm),
                                                                Rd2bit = xa_be_a64_peep_gbit(Rd2),
                                                                Nout_5 = al_nth(1, Rm),
                                                                Nlout = al_nth(2, Rm),
                                                                Rins = [Op | al_cons(Rd2, al_cdr(al_cdr(Ins)))],
                                                                Laft_3 = ((Live band (536870911 bxor Dbit)) bor Rd2bit),
                                                                case ((Op =:= 'mov-rr') andalso (Rd2 =:= al_nth(2, Ins))) of
                                                                    true -> xa_be_a64_peep_bwd_blk_fast(Rem, Laft_3, Nout_5, Nlout, xa_be_a64_peep_mov_dist(Nout_5, 0), Bcfg);
                                                                    false ->
                                                                        Ud_5 = xa_be_a64_peep_live_ud(Rins, BlUse, TrapLive, CallUseM),
                                                                        Nlive_6 = ((Laft_3 band (536870911 bxor (Ud_5 bsr 29))) bor (Ud_5 band 536870911)),
                                                                        Nout1 = al_cons(Rins, Nout_5),
                                                                        xa_be_a64_peep_bwd_blk_fast(
                                                                            Rem,
                                                                            Nlive_6,
                                                                            Nout1,
                                                                            al_cons(Laft_3, Nlout),
                                                                            xa_be_a64_peep_mov_dist(Nout1, 0),
                                                                            Bcfg
                                                                        )
                                                                end;
                                                            false ->
                                                                Ud_6 = xa_be_a64_peep_live_ud(Ins, BlUse, TrapLive, CallUseM),
                                                                Nlive_7 = ((Live band (536870911 bxor (Ud_6 bsr 29))) bor (Ud_6 band 536870911)),
                                                                xa_be_a64_peep_bwd_blk_fast(
                                                                    Rem,
                                                                    Nlive_7,
                                                                    al_cons(Ins, Out),
                                                                    al_cons(Live, Lout),
                                                                    xa_be_a64_peep_next_dmov(Op, Dmov),
                                                                    Bcfg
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
    end.

%% Backward single-block pass performing dead pure-def/dead-cmp elimination, dead-temp fusion, and 0..4-insn retargeting.
xa_be_a64_peep_bwd_blk(RevInsns, Live, Out, Lout, BlUse, TrapLive, CallUseM, FlagM, FtFdead) ->
    xa_be_a64_peep_bwd_blk_fast(
        RevInsns,
        Live,
        Out,
        Lout,
        case (Out =:= nil orelse Out =:= []) of
            true -> 5;
            false -> xa_be_a64_peep_mov_dist(Out, 0)
        end,
        al_vec([BlUse, TrapLive, CallUseM, FlagM, FtFdead])
    ).

%% Rewrite every basic block in `rev-blks` using solved `lin-m` and concatenate blocks back into forward IR order.
xa_be_a64_peep_bwd_all(RevBlks, LblM, LinM, BlUse, TrapLive, CallUseM, FlagM, Acc) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> Acc;
        false ->
            Blk = al_car(RevBlks),
            Bid = al_nth(0, Blk),
            Rins = al_nth(1, Blk),
            Lout = xa_be_a64_peep_blk_live_out(
                al_nth(4, Blk),
                al_nth(5, Blk),
                al_nth(6, Blk),
                al_wrap((Bid + 1)),
                LblM,
                LinM,
                TrapLive,
                CallUseM
            ),
            FtFdead = case (al_truthy(al_nth(6, Blk)) andalso
                (is_list(Rins) andalso Rins =/= []) andalso
                (al_car(al_car(Rins)) =:= bcond)) of
                true -> xa_be_a64_peep_flags_dead_next_p(Acc, FlagM, 16);
                false -> (not al_truthy(al_nth(6, Blk)))
            end,
            Bout = xa_be_a64_peep_bwd_blk(Rins, Lout, nil, nil, BlUse, TrapLive, CallUseM, FlagM, FtFdead),
            xa_be_a64_peep_bwd_all(
                al_cdr(RevBlks),
                LblM,
                LinM,
                BlUse,
                TrapLive,
                CallUseM,
                FlagM,
                xa_append_fast(Bout, Acc)
            )
    end.

%% Mark entry block 0 plus any block with multiple leading labels or a non-local label as forbidden `sink-movz` targets.
% local
xa_be_a64_peep_sink_bad_lbls(Ks, LblM, Seen, Bad) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Bad;
        false ->
            L = al_car(Ks),
            B = maps:get(L, LblM, nil),
            Bad1 = case (maps:is_key(B, Seen) orelse (not al_truthy(xa_be_x64_peep_local_lbl_p(L)))) of
                true -> al_put(Bad, B, true);
                false -> Bad
            end,
            xa_be_a64_peep_sink_bad_lbls(al_cdr(Ks), LblM, al_put(Seen, B, true), Bad1)
    end.

%% Count local branch references, mark fallthrough targets, and detect indirect `br` across `rev-blks` for `sink-movz`.
xa_be_a64_peep_sink_scan(RevBlks, RefCnt, FallM, HasBr) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> [RefCnt, FallM, HasBr];
        false ->
            Blk = al_car(RevBlks),
            Bid = al_nth(0, Blk),
            Rins = al_nth(1, Blk),
            Succs = al_nth(4, Blk),
            FtP = al_nth(6, Blk),
            BrP = case HasBr of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((is_list(Rins) andalso Rins =/= []) andalso (al_car(al_car(Rins)) =:= br))
            end,
            Fm1 = case al_truthy(FtP) of
                true -> al_put(FallM, al_wrap((Bid + 1)), true);
                false -> FallM
            end,
            Rc1 = case (is_list(Succs) andalso Succs =/= []) of
                true ->
                    L = al_car(Succs),
                    C = maps:get(L, RefCnt, nil),
                    al_put(RefCnt, L, case (C =:= nil orelse C =:= []) of
    true -> 1;
    false -> al_wrap((C + 1))
end);
                false -> RefCnt
            end,
            xa_be_a64_peep_sink_scan(al_cdr(RevBlks), Rc1, Fm1, BrP)
    end.

%% Search up to `fuel` instructions before a conditional branch in reversed block `rem` for a dead-on-fallthrough
%% `(movz/movn d imm hw)` (`0 <= d <= 25`) safe to sink into unique target `tbid`; returns `(cons mov-ins new-rem)` or nil.
xa_be_a64_peep_sink_find(Rem, BrRead, FtLive, TgtLive, BlUse, TrapLive, CallUseM, Fuel, MidsTouch, SkippedRev) ->
    case ((Rem =:= nil orelse Rem =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Rem),
            Op = al_car(Ins),
            case ((Op =:= movz) orelse (Op =:= movn)) of
                true -> D = al_car(al_cdr(Ins)),
                Dbit = xa_be_a64_peep_gbit(D),
                case ((D >= 0) andalso
                    (D =< 25) andalso
                    ((BrRead band Dbit) =:= 0) andalso
                    ((MidsTouch band Dbit) =:= 0) andalso
                    ((FtLive band Dbit) =:= 0) andalso
                    (not ((TgtLive band Dbit) =:= 0))) of
                    true -> al_cons(Ins, xa_rev_prepend(SkippedRev, al_cdr(Rem)));
                    false -> nil
                end;
                false -> case (al_truthy(xa_be_a64_peep_pure_cmp_p(Op)) orelse al_truthy(xa_be_a64_peep_pure_reg_mid_p(Ins))) of
                    true -> Ud = xa_be_a64_peep_live_ud(Ins, BlUse, TrapLive, CallUseM),
                    Mt = (MidsTouch bor ((Ud band 536870911) bor (Ud bsr 29))),
                    xa_be_a64_peep_sink_find(
                        al_cdr(Rem),
                        BrRead,
                        FtLive,
                        TgtLive,
                        BlUse,
                        TrapLive,
                        CallUseM,
                        al_wrap((Fuel - 1)),
                        Mt,
                        al_cons(Ins, SkippedRev)
                    );
                    false -> nil
                end
            end
    end.

%% Splice `mov-ins` right after the single leading `(lbl ...)` of forward list `fwd`, returning reversed block instructions.
xa_be_a64_peep_splice_fwd(Fwd, MovIns, Acc) ->
    case ((is_list(Fwd) andalso Fwd =/= []) andalso (al_car(al_car(Fwd)) =:= lbl)) of
        true -> xa_rev_prepend(al_cdr(Fwd), [MovIns | al_cons(al_car(Fwd), Acc)]);
        false -> xa_rev_prepend(Fwd, al_cons(MovIns, Acc))
    end.

%% First pass of `sink-movz`: strip sinkable `movz`/`movn` from source blocks and collect `tbid -> mov-ins` in `splice-m`.
%% Refuses entry block 0, fallthrough targets, multi-label/non-local blocks (`fall-m`), and blocks with no fallthrough successor.
xa_be_a64_peep_sink_collect(RevBlks, MaxBid, LblM, LinM, RefCnt, FallM, BlUse, TrapLive, CallUseM, SpliceM, Acc) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> al_cons(lists:reverse(Acc), SpliceM);
        false ->
            Blk = al_car(RevBlks),
            Bid = al_nth(0, Blk),
            Rins = al_nth(1, Blk),
            Succs = al_nth(4, Blk),
            FtP = al_nth(6, Blk),
            Tgt = case (al_truthy(FtP) andalso
                (Bid < MaxBid) andalso
                (is_list(Succs) andalso Succs =/= []) andalso
                al_null(al_cdr(Succs))) of
                true -> al_car(Succs);
                false -> nil
            end,
            Tbid = case (al_truthy(xa_be_x64_peep_local_lbl_p(Tgt)) andalso (maps:get(Tgt, RefCnt, nil) =:= 1)) of
                true -> maps:get(Tgt, LblM, nil);
                false -> nil
            end,
            case ((not (Tbid =:= nil orelse Tbid =:= [])) andalso
                (not (Tbid =:= Bid)) andalso
                (not maps:is_key(Tbid, FallM)) andalso
                (not maps:is_key(Tbid, SpliceM)) andalso
                (is_list(Rins) andalso Rins =/= []) andalso
                al_pairp(al_cdr(Rins))) of
                true ->
                    Br = al_car(Rins),
                    BrRead = (xa_be_a64_peep_live_ud(Br, BlUse, TrapLive, CallUseM) band 536870911),
                    Fl0 = xa_be_a64_peep_lin_ref(LinM, al_wrap((Bid + 1))),
                    Tl0 = xa_be_a64_peep_lin_ref(LinM, Tbid),
                    Hit = xa_be_a64_peep_sink_find(al_cdr(Rins), BrRead, Fl0, Tl0, BlUse, TrapLive, CallUseM, 3, 0, nil),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true ->
                            xa_be_a64_peep_sink_collect(
                                al_cdr(RevBlks),
                                MaxBid,
                                LblM,
                                LinM,
                                RefCnt,
                                FallM,
                                BlUse,
                                TrapLive,
                                CallUseM,
                                SpliceM,
                                al_cons(Blk, Acc)
                            );
                        false ->
                            Nblk = [Bid, al_cons(Br, al_cdr(Hit)), al_nth(2, Blk), al_nth(3, Blk), Succs, al_nth(5, Blk), FtP],
                            xa_be_a64_peep_sink_collect(
                                al_cdr(RevBlks),
                                MaxBid,
                                LblM,
                                LinM,
                                RefCnt,
                                FallM,
                                BlUse,
                                TrapLive,
                                CallUseM,
                                al_put(SpliceM, Tbid, al_car(Hit)),
                                al_cons(Nblk, Acc)
                            )
                    end;
                false ->
                    xa_be_a64_peep_sink_collect(
                        al_cdr(RevBlks),
                        MaxBid,
                        LblM,
                        LinM,
                        RefCnt,
                        FallM,
                        BlUse,
                        TrapLive,
                        CallUseM,
                        SpliceM,
                        al_cons(Blk, Acc)
                    )
            end
    end.

%% Second pass of `sink-movz`: insert each sunk `movz`/`movn` at the entry of its unique target block.
xa_be_a64_peep_sink_apply(RevBlks, SpliceM, Acc) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_car(RevBlks),
            Bid = al_nth(0, Blk),
            case maps:is_key(Bid, SpliceM) of
                true ->
                    Nrins = xa_be_a64_peep_splice_fwd(lists:reverse(al_nth(1, Blk)), maps:get(Bid, SpliceM, nil), nil),
                    Nblk = [Bid, Nrins, al_nth(2, Blk), al_nth(3, Blk), al_nth(4, Blk), al_nth(5, Blk), al_nth(6, Blk)],
                    xa_be_a64_peep_sink_apply(al_cdr(RevBlks), SpliceM, al_cons(Nblk, Acc));
                false -> xa_be_a64_peep_sink_apply(al_cdr(RevBlks), SpliceM, al_cons(Blk, Acc))
            end
    end.

%% Sink dead-on-fallthrough `movz`/`movn` across `0..2` pure ops + conditional branch into single-label unique-pred targets.
xa_be_a64_peep_sink_movz(RevBlks, LblM, LinM, BlUse, TrapLive, CallUseM) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> RevBlks;
        false ->
            MaxBid = al_nth(0, al_car(RevBlks)),
            Bad0 = xa_be_a64_peep_sink_bad_lbls(maps:keys(LblM), LblM, #{}, al_put(#{}, 0, true)),
            Sc = xa_be_a64_peep_sink_scan(RevBlks, #{}, Bad0, nil),
            case al_truthy(al_nth(2, Sc)) of
                true -> RevBlks;
                false ->
                    Col = xa_be_a64_peep_sink_collect(
                        RevBlks,
                        MaxBid,
                        LblM,
                        LinM,
                        al_nth(0, Sc),
                        al_nth(1, Sc),
                        BlUse,
                        TrapLive,
                        CallUseM,
                        #{},
                        nil
                    ),
                    case (al_len(al_cdr(Col)) =:= 0) of
                        true -> RevBlks;
                        false -> xa_be_a64_peep_sink_apply(al_car(Col), al_cdr(Col), nil)
                    end
            end
    end.

%% Global 29-bit fixnum liveness + backward DCE + cross-insn retargeting + dead-temp fusion + movz sinking pass.
%% Non-catch `bl`/`blr`/traps keep GC roots `x19..x22` and `x26..x28` live (`477630463`/`477626369`; `rt_gc_entry` scans them); catch adds `x23..x25`.
%% `raw-mv-p` keeps `x1..x7` live at every `(ret)` even when `(str-x 31 28 224)` ran earlier in the same block.
xa_be_a64_peep_dce_retarget_ex(Ir, FlagM, CallUseM, RawMvP) ->
    Sp0 = xa_be_a64_peep_split_blks_ex(
        Ir,
        0,
        nil,
        nil,
        nil,
        0,
        0,
        477630463,
        477626369,
        CallUseM,
        RawMvP,
        nil,
        #{},
        nil
    ),
    LadrP = al_nth(2, Sp0),
    BlUse = case al_truthy(LadrP) of
        true -> 536350719;
        false -> 477630463
    end,
    TrapLive = case al_truthy(LadrP) of
        true -> 536346625;
        false -> 477626369
    end,
    Sp = case al_truthy(LadrP) of
        true ->
            xa_be_a64_peep_split_blks_ex(
                Ir,
                0,
                nil,
                nil,
                nil,
                0,
                0,
                536350719,
                536346625,
                CallUseM,
                RawMvP,
                nil,
                #{},
                nil
            );
        false -> Sp0
    end,
    RevBlks = al_nth(0, Sp),
    LblM = al_nth(1, Sp),
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> Ir;
        false -> case (al_null(al_cdr(RevBlks)) andalso al_null(al_nth(4, al_car(RevBlks)))) of
            true -> xa_be_a64_peep_bwd_blk(
                al_nth(1, al_car(RevBlks)),
                al_nth(5, al_car(RevBlks)),
                nil,
                nil,
                BlUse,
                TrapLive,
                CallUseM,
                FlagM,
                true
            );
            false -> LinM = xa_be_a64_peep_live_solve(RevBlks, LblM, #{}, TrapLive, CallUseM, 8),
            Rblks1 = case al_truthy(LadrP) of
                true -> RevBlks;
                false -> xa_be_a64_peep_sink_movz(RevBlks, LblM, LinM, BlUse, TrapLive, CallUseM)
            end,
            xa_be_a64_peep_bwd_all(Rblks1, LblM, LinM, BlUse, TrapLive, CallUseM, FlagM, nil)
        end
    end.

%% Fast pre-scan for `[x28+224]` MV-marker CFG pass: returns `(cons has-clr-p x28-escaped-p)`.
xa_be_a64_mv_prescan(Xs, HasClr) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [HasClr];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 'str-x') andalso
                (al_nth(1, Ins) =:= 31) andalso
                (al_nth(2, Ins) =:= 28) andalso
                (al_nth(3, Ins) =:= 224)) of
                true -> xa_be_a64_mv_prescan(al_cdr(Xs), true);
                false -> case al_truthy(case Op of
                    AlCase_1 when AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'adds-i'; AlCase_1 =:= 'subs-i'; AlCase_1 =:= 'adds-i12'; AlCase_1 =:= 'subs-i12' -> (al_nth(2, Ins) =:= 28);
                    AlCase_2 when AlCase_2 =:= 'add-r'; AlCase_2 =:= 'sub-r'; AlCase_2 =:= 'adds-r'; AlCase_2 =:= 'subs-r'; AlCase_2 =:= 'add-ext'; AlCase_2 =:= 'sub-ext'; AlCase_2 =:= 'add-r-lsl'; AlCase_2 =:= 'add-r-lsr'; AlCase_2 =:= 'add-r-asr'; AlCase_2 =:= 'sub-r-lsl'; AlCase_2 =:= 'sub-r-lsr'; AlCase_2 =:= 'sub-r-asr' -> ((al_nth(2, Ins) =:= 28) orelse (al_nth(3, Ins) =:= 28));
                    AlCase_3 when AlCase_3 =:= 'str-x'; AlCase_3 =:= 'stur-x' -> ((al_nth(1, Ins) =:= 28) andalso (not (al_nth(2, Ins) =:= 29)));
                    _ -> nil
                end) of
                    true -> al_cons(nil, true);
                    false -> xa_be_a64_mv_prescan(al_cdr(Xs), HasClr)
                end
            end
    end.

%% Split IR into basic blocks `(bid fwd-insns succ-lbls ft-p term-kind)` + `(lbl-m . bad-in-m)` for MV-clear CFG analysis.
%% `term-kind`: `'normal`, `'ret`, `'ext-jmp`, `'brk`, `'br`.
xa_be_a64_mv_split(Xs, Bid, CurRev, CurNonlbl, LblM, BadM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            Acc1 = case (CurRev =:= nil orelse CurRev =:= []) of
                true -> Acc;
                false -> al_cons([Bid, lists:reverse(CurRev), nil, nil, 'ext-jmp'], Acc)
            end,
            [lists:reverse(Acc1), LblM, BadM];
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            case Op of
                lbl -> L = al_nth(1, Ins),
                Bm1 = case (not al_truthy(xa_be_x64_peep_local_lbl_p(L))) of
                    true -> al_put(BadM, L, true);
                    false -> BadM
                end,
                case al_truthy(CurNonlbl) of
                    true ->
                        Nbid = al_wrap((Bid + 1)),
                        xa_be_a64_mv_split(
                            R1,
                            Nbid,
                            [Ins],
                            nil,
                            al_put(LblM, L, Nbid),
                            Bm1,
                            al_cons([Bid, lists:reverse(CurRev), nil, true, normal], Acc)
                        );
                    false -> xa_be_a64_mv_split(R1, Bid, al_cons(Ins, CurRev), nil, al_put(LblM, L, Bid), Bm1, Acc)
                end;
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> xa_be_a64_mv_split(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    LblM,
                    BadM,
                    al_cons([Bid, lists:reverse(al_cons(Ins, CurRev)), [al_nth(1, Ins)], nil, normal], Acc)
                );
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far'; AlCase_2 =:= tbz; AlCase_2 =:= 'tbz-far'; AlCase_2 =:= tbnz; AlCase_2 =:= 'tbnz-far' -> Tgt = case ((Op =:= tbz) orelse (Op =:= 'tbz-far') orelse (Op =:= tbnz) orelse (Op =:= 'tbnz-far')) of
                    true -> al_nth(3, Ins);
                    false -> al_nth(2, Ins)
                end,
                xa_be_a64_mv_split(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    LblM,
                    BadM,
                    al_cons([Bid, lists:reverse(al_cons(Ins, CurRev)), [Tgt], true, normal], Acc)
                );
                ret -> xa_be_a64_mv_split(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    LblM,
                    BadM,
                    al_cons([Bid, lists:reverse(al_cons(Ins, CurRev)), nil, nil, ret], Acc)
                );
                brk -> xa_be_a64_mv_split(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    LblM,
                    BadM,
                    al_cons([Bid, lists:reverse(al_cons(Ins, CurRev)), nil, nil, brk], Acc)
                );
                br -> xa_be_a64_mv_split(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    LblM,
                    BadM,
                    al_cons([Bid, lists:reverse(al_cons(Ins, CurRev)), nil, nil, br], Acc)
                );
                AlCase_3 when AlCase_3 =:= 'adr-lbl'; AlCase_3 =:= 'adr-lbl-add'; AlCase_3 =:= 'adr-ldr-x' -> xa_be_a64_mv_split(
                    R1,
                    Bid,
                    al_cons(Ins, CurRev),
                    true,
                    LblM,
                    al_put(BadM, al_nth(2, Ins), true),
                    Acc
                );
                'adr-str-x' -> xa_be_a64_mv_split(
                    R1,
                    Bid,
                    al_cons(Ins, CurRev),
                    true,
                    LblM,
                    al_put(BadM, al_nth(3, Ins), true),
                    Acc
                );
                AlCase_4 when AlCase_4 =:= 'u64-lbl'; AlCase_4 =:= addr -> xa_be_a64_mv_split(
                    R1,
                    Bid,
                    al_cons(Ins, CurRev),
                    true,
                    LblM,
                    al_put(BadM, al_nth(1, Ins), true),
                    Acc
                );
                _ -> xa_be_a64_mv_split(R1, Bid, al_cons(Ins, CurRev), true, LblM, BadM, Acc)
            end
    end.

%% Check whether `ins` is a non-frame store that conservatively clears forward `mvclr`.
xa_be_a64_mv_nonfp_store_p(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'stlr-x'; AlCase_1 =:= 'stlr-w'; AlCase_1 =:= 'stlr-h'; AlCase_1 =:= 'stlr-b'; AlCase_1 =:= 'stlxr-x'; AlCase_1 =:= 'stlxr-w'; AlCase_1 =:= 'stlxr-h'; AlCase_1 =:= 'stlxr-b' -> (not (al_nth(2, Ins) =:= 29));
        AlCase_2 when AlCase_2 =:= 'str-rx'; AlCase_2 =:= 'str-rw'; AlCase_2 =:= 'str-rh'; AlCase_2 =:= 'str-rb'; AlCase_2 =:= 'str-rd'; AlCase_2 =:= 'str-rs'; AlCase_2 =:= 'str-rq'; AlCase_2 =:= 'adr-str-x' -> true;
        AlCase_3 when AlCase_3 =:= 'stp-off'; AlCase_3 =:= 'stp-d-off'; AlCase_3 =:= 'stp-q-off' -> (not (al_nth(3, Ins) =:= 29));
        _ -> nil
    end.

%% Check whether any leading `(lbl ...)` of `fwd` is marked in `bad-m`.
xa_be_a64_mv_leading_bad_p(Fwd, BadM) ->
    case ((Fwd =:= nil orelse Fwd =:= []) orelse (not (al_car(al_car(Fwd)) =:= lbl))) of
        true -> nil;
        false -> case maps:is_key(al_nth(1, al_car(Fwd)), BadM) of
            true -> true;
            false -> xa_be_a64_mv_leading_bad_p(al_cdr(Fwd), BadM)
        end
    end.

%% Check whether all predecessors of `bid` currently have `out[pred] == t`.
xa_be_a64_mv_all_preds_t_p(Ps, OutM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (not al_truthy(maps:get(al_car(Ps), OutM, nil))) of
            true -> nil;
            false -> xa_be_a64_mv_all_preds_t_p(al_cdr(Ps), OutM)
        end
    end.

%% Initialize forward `mvclr` in/out maps optimistically (`t` for non-entry blocks with >=1 pred, else `nil`).
xa_be_a64_mv_fwd_init(Sums, PredsM, BadBids, InM, OutM) ->
    case (Sums =:= nil orelse Sums =:= []) of
        true -> al_cons(InM, OutM);
        false ->
            S = al_car(Sums),
            Bid = al_nth(0, S),
            VIn = ((not maps:is_key(Bid, BadBids)) andalso al_pairp(maps:get(Bid, PredsM, nil))),
            VOut = case al_truthy(VIn) of
                true -> al_nth(2, S);
                false -> al_nth(1, S)
            end,
            xa_be_a64_mv_fwd_init(al_cdr(Sums), PredsM, BadBids, al_put(InM, Bid, VIn), al_put(OutM, Bid, VOut))
    end.

%% One forward monotone sweep updating `in-m` and `out-m`, returning `(list changed-p in-m out-m)`.
xa_be_a64_mv_fwd_sweep(Sums, PredsM, BadBids, InM, OutM, Chg) ->
    case (Sums =:= nil orelse Sums =:= []) of
        true -> [Chg, InM, OutM];
        false ->
            S = al_car(Sums),
            Bid = al_nth(0, S),
            OldIn = maps:get(Bid, InM, nil),
            NewIn = case (not maps:is_key(Bid, BadBids)) of
                true ->
                    case al_pairp(maps:get(Bid, PredsM, nil)) of
                        true ->
                            xa_be_a64_mv_all_preds_t_p(maps:get(Bid, PredsM, nil), OutM);
                        false -> nil
                    end;
                false -> nil
            end,
            NewOut = case al_truthy(NewIn) of
                true -> al_nth(2, S);
                false -> al_nth(1, S)
            end,
            OldOut = maps:get(Bid, OutM, nil),
            case ((OldIn =:= NewIn) andalso (OldOut =:= NewOut)) of
                true -> xa_be_a64_mv_fwd_sweep(al_cdr(Sums), PredsM, BadBids, InM, OutM, Chg);
                false ->
                    xa_be_a64_mv_fwd_sweep(
                        al_cdr(Sums),
                        PredsM,
                        BadBids,
                        al_put(InM, Bid, NewIn),
                        al_put(OutM, Bid, NewOut),
                        true
                    )
            end
    end.

%% Iterate forward `mvclr` fixpoint up to `iters` sweeps, falling back safely to all-nil on non-convergence.
xa_be_a64_mv_fwd_solve(Sums, PredsM, BadBids, InM, OutM, Iters) ->
    case (Iters =< 0) of
        true -> #{};
        false ->
            R = xa_be_a64_mv_fwd_sweep(Sums, PredsM, BadBids, InM, OutM, nil),
            case (not al_truthy(al_nth(0, R))) of
                true -> al_nth(1, R);
                false -> xa_be_a64_mv_fwd_solve(Sums, PredsM, BadBids, al_nth(1, R), al_nth(2, R), al_wrap((Iters - 1)))
            end
    end.

%% Backward `[x28+224]` liveness transfer across one reversed instruction list; drops dead `(str-x 31 28 224)` when `rewrite-p`.
xa_be_a64_mv_bwd_blk(RevInsns, Live, SvM, RewriteP, Out) ->
    case (RevInsns =:= nil orelse RevInsns =:= []) of
        true -> al_cons(Live, Out);
        false ->
            Ins = al_car(RevInsns),
            Op = al_car(Ins),
            case ((Op =:= 'str-x') andalso (al_nth(2, Ins) =:= 28) andalso (al_nth(3, Ins) =:= 224)) of
                true -> IsClr = (al_nth(1, Ins) =:= 31),
                case (al_truthy(RewriteP) andalso al_truthy(IsClr) andalso (not al_truthy(Live))) of
                    true -> xa_be_a64_mv_bwd_blk(al_cdr(RevInsns), nil, SvM, RewriteP, Out);
                    false ->
                        xa_be_a64_mv_bwd_blk(
                            al_cdr(RevInsns),
                            nil,
                            SvM,
                            RewriteP,
                            case al_truthy(RewriteP) of
                                true -> al_cons(Ins, Out);
                                false -> Out
                            end
                        )
                end;
                false -> case ((Op =:= 'stur-x') andalso (al_nth(2, Ins) =:= 28) andalso (al_nth(3, Ins) =:= 224)) of
                    true -> xa_be_a64_mv_bwd_blk(
                        al_cdr(RevInsns),
                        nil,
                        SvM,
                        RewriteP,
                        case al_truthy(RewriteP) of
                            true -> al_cons(Ins, Out);
                            false -> Out
                        end
                    );
                    false -> case (((Op =:= 'ldr-x') orelse (Op =:= 'ldur-x')) andalso
                        (al_nth(2, Ins) =:= 28) andalso
                        (al_nth(3, Ins) =:= 224)) of
                        true -> xa_be_a64_mv_bwd_blk(
                            al_cdr(RevInsns),
                            true,
                            SvM,
                            RewriteP,
                            case al_truthy(RewriteP) of
                                true -> al_cons(Ins, Out);
                                false -> Out
                            end
                        );
                        false -> case ((Op =:= 'ldp-off') andalso
                            (al_nth(3, Ins) =:= 28) andalso
                            ((al_nth(4, Ins) =:= 28) orelse (al_nth(4, Ins) =:= 27))) of
                            true -> xa_be_a64_mv_bwd_blk(
                                al_cdr(RevInsns),
                                true,
                                SvM,
                                RewriteP,
                                case al_truthy(RewriteP) of
                                    true -> al_cons(Ins, Out);
                                    false -> Out
                                end
                            );
                            false -> case (Op =:= bl) of
                                true -> Tgt = al_nth(1, Ins),
                                Nlive = case al_truthy(xa_be_a64_peep_noreturn_trap_p(Tgt)) of
                                    true -> nil;
                                    false -> case (al_truthy(xa_be_a64_peep_rt_sv_p(Tgt)) orelse
                                        ((not (SvM =:= nil orelse SvM =:= [])) andalso
                                            (not (SvM =:= true)) andalso
                                            maps:is_key(Tgt, SvM))) of
                                        true -> nil;
                                        false -> case (is_list(Tgt) andalso al_truthy(xa_be_a64_str_pfx_p(Tgt, "xfn_"))) of
                                            true -> Live;
                                            false -> true
                                        end
                                    end
                                end,
                                xa_be_a64_mv_bwd_blk(
                                    al_cdr(RevInsns),
                                    Nlive,
                                    SvM,
                                    RewriteP,
                                    case al_truthy(RewriteP) of
                                        true -> al_cons(Ins, Out);
                                        false -> Out
                                    end
                                );
                                false -> case ((Op =:= blr) orelse (Op =:= svc)) of
                                    true -> xa_be_a64_mv_bwd_blk(
                                        al_cdr(RevInsns),
                                        true,
                                        SvM,
                                        RewriteP,
                                        case al_truthy(RewriteP) of
                                            true -> al_cons(Ins, Out);
                                            false -> Out
                                        end
                                    );
                                    false -> xa_be_a64_mv_bwd_blk(
                                        al_cdr(RevInsns),
                                        Live,
                                        SvM,
                                        RewriteP,
                                        case al_truthy(RewriteP) of
                                            true -> al_cons(Ins, Out);
                                            false -> Out
                                        end
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Read one block's 1-bit `[x28+224]` live-in boolean from either a dense `i64-vec` or sparse map.
% local
xa_be_a64_mv_lin_p(LinTbl, Bid) ->
    case is_map(LinTbl) of
        true -> (not al_null(maps:get(Bid, LinTbl, nil)));
        false -> ((Bid >= 0) andalso (Bid < al_len(LinTbl)) andalso (not (al_at(LinTbl, Bid) =:= 0)))
    end.

%% Compute backward `[x28+224]` `live-out` for one block.
xa_be_a64_mv_bwd_lout(Blk, LblM, LinM) ->
    Tk = al_nth(4, Blk),
    case (Tk =:= brk) of
        true -> nil;
        false -> case ((Tk =:= ret) orelse (Tk =:= 'ext-jmp') orelse (Tk =:= br)) of
            true -> true;
            false -> FtLive = case al_truthy(al_nth(3, Blk)) of
                true -> xa_be_a64_mv_lin_p(LinM, al_wrap((al_nth(0, Blk) + 1)));
                false -> nil
            end,
            Succs = al_nth(2, Blk),
            case (Succs =:= nil orelse Succs =:= []) of
                true -> FtLive;
                false ->
                    Tbid = maps:get(al_car(Succs), LblM, nil),
                    case (not (Tbid =:= nil orelse Tbid =:= [])) of
                        true -> case FtLive of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_be_a64_mv_lin_p(LinM, Tbid)
                        end;
                        false -> case al_truthy(xa_be_a64_peep_noreturn_trap_p(al_car(Succs))) of
                            true -> FtLive;
                            false -> true
                        end
                    end
            end
        end
    end.

%% Single-pass split for MV-clear CFG analysis storing reversed per-block instructions to avoid repeated `reverse`.
%% Each block is `(bid rev-insns succ-lbls ft-p term-kind)`.
% local
xa_be_a64_mv_split_rev(Xs, Bid, CurRev, CurNonlbl, LblM, BadM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            Acc1 = case (CurRev =:= nil orelse CurRev =:= []) of
                true -> Acc;
                false -> al_cons([Bid, CurRev, nil, nil, 'ext-jmp'], Acc)
            end,
            [Acc1, LblM, BadM];
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            case Op of
                lbl -> L = al_car(al_cdr(Ins)),
                Bm1 = case (not al_truthy(xa_be_x64_peep_local_lbl_p(L))) of
                    true -> al_put(BadM, L, true);
                    false -> BadM
                end,
                case al_truthy(CurNonlbl) of
                    true ->
                        Nbid = al_wrap((Bid + 1)),
                        xa_be_a64_mv_split_rev(
                            R1,
                            Nbid,
                            [Ins],
                            nil,
                            al_put(LblM, L, Nbid),
                            Bm1,
                            al_cons([Bid, CurRev, nil, true, normal], Acc)
                        );
                    false -> xa_be_a64_mv_split_rev(R1, Bid, al_cons(Ins, CurRev), nil, al_put(LblM, L, Bid), Bm1, Acc)
                end;
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> xa_be_a64_mv_split_rev(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    LblM,
                    BadM,
                    al_cons([Bid, al_cons(Ins, CurRev), [al_car(al_cdr(Ins))], nil, normal], Acc)
                );
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far'; AlCase_2 =:= tbz; AlCase_2 =:= 'tbz-far'; AlCase_2 =:= tbnz; AlCase_2 =:= 'tbnz-far' -> Tgt = case ((Op =:= tbz) orelse (Op =:= 'tbz-far') orelse (Op =:= tbnz) orelse (Op =:= 'tbnz-far')) of
                    true -> al_nth(3, Ins);
                    false -> al_nth(2, Ins)
                end,
                xa_be_a64_mv_split_rev(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    LblM,
                    BadM,
                    al_cons([Bid, al_cons(Ins, CurRev), [Tgt], true, normal], Acc)
                );
                ret -> xa_be_a64_mv_split_rev(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    LblM,
                    BadM,
                    al_cons([Bid, al_cons(Ins, CurRev), nil, nil, ret], Acc)
                );
                brk -> xa_be_a64_mv_split_rev(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    LblM,
                    BadM,
                    al_cons([Bid, al_cons(Ins, CurRev), nil, nil, brk], Acc)
                );
                br -> xa_be_a64_mv_split_rev(
                    R1,
                    al_wrap((Bid + 1)),
                    nil,
                    nil,
                    LblM,
                    BadM,
                    al_cons([Bid, al_cons(Ins, CurRev), nil, nil, br], Acc)
                );
                AlCase_3 when AlCase_3 =:= 'adr-lbl'; AlCase_3 =:= 'adr-lbl-add'; AlCase_3 =:= 'adr-ldr-x' -> xa_be_a64_mv_split_rev(
                    R1,
                    Bid,
                    al_cons(Ins, CurRev),
                    true,
                    LblM,
                    al_put(BadM, al_nth(2, Ins), true),
                    Acc
                );
                'adr-str-x' -> xa_be_a64_mv_split_rev(
                    R1,
                    Bid,
                    al_cons(Ins, CurRev),
                    true,
                    LblM,
                    al_put(BadM, al_nth(3, Ins), true),
                    Acc
                );
                AlCase_4 when AlCase_4 =:= 'u64-lbl'; AlCase_4 =:= addr -> xa_be_a64_mv_split_rev(
                    R1,
                    Bid,
                    al_cons(Ins, CurRev),
                    true,
                    LblM,
                    al_put(BadM, al_car(al_cdr(Ins)), true),
                    Acc
                );
                _ -> xa_be_a64_mv_split_rev(R1, Bid, al_cons(Ins, CurRev), true, LblM, BadM, Acc)
            end
    end.

%% Check whether any leading `(lbl ...)` of reversed block `rev-insns` (at the tail of `rev-insns`) is in `bad-m`.
%% Walk `rev-insns` once from end to start, recording the last-seen label badness and the first non-id forward effect:
%% returns `(list has-bad-lbl fwd-eff has-clr-p)` where `fwd-eff` is `'t`, `'nil`, or `'id`.
% local
xa_be_a64_mv_rev_summary(Rins, BadM, SvM, Eff, HasClr) ->
    case (Rins =:= nil orelse Rins =:= []) of
        true -> [nil, Eff, HasClr];
        false ->
            Ins = al_car(Rins),
            Op = al_car(Ins),
            case (Op =:= lbl) of
                true -> case maps:is_key(al_car(al_cdr(Ins)), BadM) of
                    true -> [true, Eff, HasClr];
                    false -> xa_be_a64_mv_rev_summary(al_cdr(Rins), BadM, SvM, Eff, HasClr)
                end;
                false -> case ((Op =:= 'str-x') andalso
                    (al_car(al_cdr(Ins)) =:= 31) andalso
                    (al_nth(2, Ins) =:= 28) andalso
                    (al_nth(3, Ins) =:= 224)) of
                    true -> xa_be_a64_mv_rev_summary(
                        al_cdr(Rins),
                        BadM,
                        SvM,
                        case (Eff =:= id) of
                            true -> true;
                            false -> Eff
                        end,
                        true
                    );
                    false -> case (not (Eff =:= id)) of
                        true -> xa_be_a64_mv_rev_summary(al_cdr(Rins), BadM, SvM, Eff, HasClr);
                        false -> case (Op =:= bl) of
                            true -> Tgt = al_car(al_cdr(Ins)),
                            Ne = case (al_truthy(xa_be_a64_peep_rt_sv_p(Tgt)) orelse
                                ((not (SvM =:= nil orelse SvM =:= [])) andalso
                                    (not (SvM =:= true)) andalso
                                    maps:is_key(Tgt, SvM))) of
                                true -> true;
                                false -> nil
                            end,
                            xa_be_a64_mv_rev_summary(al_cdr(Rins), BadM, SvM, Ne, HasClr);
                            false -> case ((Op =:= blr) orelse (Op =:= svc) orelse al_truthy(xa_be_a64_mv_nonfp_store_p(Ins))) of
                                true -> xa_be_a64_mv_rev_summary(al_cdr(Rins), BadM, SvM, nil, HasClr);
                                false -> xa_be_a64_mv_rev_summary(al_cdr(Rins), BadM, SvM, Eff, HasClr)
                            end
                        end
                    end
                end
            end
    end.

%% Forward MV-marker rewrite returning reversed block instructions directly (avoids double `reverse`).
% local
xa_be_a64_mv_fwd_blk_rev(Insns, Mv, SvM, Acc) ->
    case (Insns =:= nil orelse Insns =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insns),
            Op = al_car(Ins),
            case ((Op =:= 'str-x') andalso
                (al_car(al_cdr(Ins)) =:= 31) andalso
                (al_nth(2, Ins) =:= 28) andalso
                (al_nth(3, Ins) =:= 224)) of
                true -> case al_truthy(Mv) of
                    true -> xa_be_a64_mv_fwd_blk_rev(al_cdr(Insns), true, SvM, Acc);
                    false -> xa_be_a64_mv_fwd_blk_rev(al_cdr(Insns), true, SvM, al_cons(Ins, Acc))
                end;
                false -> case (Op =:= bl) of
                    true -> Tgt = al_car(al_cdr(Ins)),
                    Mv1 = case xa_be_a64_peep_rt_sv_p(Tgt) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((not (SvM =:= nil orelse SvM =:= [])) andalso
                                (not (SvM =:= true)) andalso
                                maps:is_key(Tgt, SvM))
                    end,
                    xa_be_a64_mv_fwd_blk_rev(al_cdr(Insns), Mv1, SvM, al_cons(Ins, Acc));
                    false -> case ((Op =:= blr) orelse (Op =:= svc) orelse al_truthy(xa_be_a64_mv_nonfp_store_p(Ins))) of
                        true -> xa_be_a64_mv_fwd_blk_rev(al_cdr(Insns), nil, SvM, al_cons(Ins, Acc));
                        false -> xa_be_a64_mv_fwd_blk_rev(al_cdr(Insns), Mv, SvM, al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% Build forward summaries, predecessor map, conservative `bad-bids`, and `has-clr` block set in one pass over `rev-blks`.
% local
xa_be_a64_mv_fwd_prep(RevBlks, LblM, BadM, SvM, PredsM, BadBids, ClrM, Sums) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> [PredsM, BadBids, Sums, ClrM];
        false ->
            Blk = al_car(RevBlks),
            Bid = al_nth(0, Blk),
            Rins = al_nth(1, Blk),
            Succs = al_nth(2, Blk),
            FtP = al_nth(3, Blk),
            Sum = xa_be_a64_mv_rev_summary(Rins, BadM, SvM, id, nil),
            BadLblP = al_nth(0, Sum),
            Eff = al_nth(1, Sum),
            HasClr = al_nth(2, Sum),
            R0 = (Eff =:= true),
            R1 = (not (Eff =:= nil)),
            Bb1 = case ((Bid =:= 0) orelse al_truthy(BadLblP)) of
                true -> al_put(BadBids, Bid, true);
                false -> BadBids
            end,
            Cm1 = case al_truthy(HasClr) of
                true -> al_put(ClrM, Bid, true);
                false -> ClrM
            end,
            Pm1 = case al_truthy(FtP) of
                true ->
                    Nb = al_wrap((Bid + 1)),
                    al_put(PredsM, Nb, al_cons(Bid, maps:get(Nb, PredsM, nil)));
                false -> PredsM
            end,
            Pm2 = case (is_list(Succs) andalso Succs =/= []) of
                true ->
                    Tbid = maps:get(al_car(Succs), LblM, nil),
                    case (Tbid =:= nil orelse Tbid =:= []) of
                        true -> Pm1;
                        false -> al_put(Pm1, Tbid, al_cons(Bid, maps:get(Tbid, Pm1, nil)))
                    end;
                false -> Pm1
            end,
            xa_be_a64_mv_fwd_prep(al_cdr(RevBlks), LblM, BadM, SvM, Pm2, Bb1, Cm1, al_cons([Bid, R0, R1], Sums))
    end.

%% Rewrite `rev-blks` forward only on blocks present in `clr-m` (containing `(str-x 31 28 224)`), keeping reversed insns.
% local
xa_be_a64_mv_fwd_rewrite_rev(RevBlks, InM, ClrM, SvM, Acc) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_car(RevBlks),
            Bid = al_nth(0, Blk),
            case (not maps:is_key(Bid, ClrM)) of
                true -> xa_be_a64_mv_fwd_rewrite_rev(al_cdr(RevBlks), InM, ClrM, SvM, al_cons(Blk, Acc));
                false ->
                    Nrins = xa_be_a64_mv_fwd_blk_rev(
                        lists:reverse(al_nth(1, Blk)),
                        (not al_null(maps:get(Bid, InM, nil))),
                        SvM,
                        nil
                    ),
                    Nblk = [Bid, Nrins, al_nth(2, Blk), al_nth(3, Blk), al_nth(4, Blk)],
                    xa_be_a64_mv_fwd_rewrite_rev(al_cdr(RevBlks), InM, ClrM, SvM, al_cons(Nblk, Acc))
            end
    end.

%% Summarize one reversed block's backward `[x28+224]` liveness transfer as `'live`, `'dead`, or `'pass`.
% local
xa_be_a64_mv_bwd_blk_eff(RevInsns, St, SvM) ->
    case (RevInsns =:= nil orelse RevInsns =:= []) of
        true -> St;
        false ->
            Ins = al_car(RevInsns),
            Op = al_car(Ins),
            case ((Op =:= 'str-x') andalso (al_nth(2, Ins) =:= 28) andalso (al_nth(3, Ins) =:= 224)) of
                true -> xa_be_a64_mv_bwd_blk_eff(al_cdr(RevInsns), dead, SvM);
                false -> case ((Op =:= 'stur-x') andalso (al_nth(2, Ins) =:= 28) andalso (al_nth(3, Ins) =:= 224)) of
                    true -> xa_be_a64_mv_bwd_blk_eff(al_cdr(RevInsns), dead, SvM);
                    false -> case (((Op =:= 'ldr-x') orelse (Op =:= 'ldur-x')) andalso
                        (al_nth(2, Ins) =:= 28) andalso
                        (al_nth(3, Ins) =:= 224)) of
                        true -> xa_be_a64_mv_bwd_blk_eff(al_cdr(RevInsns), live, SvM);
                        false -> case ((Op =:= 'ldp-off') andalso
                            (al_nth(3, Ins) =:= 28) andalso
                            ((al_nth(4, Ins) =:= 28) orelse (al_nth(4, Ins) =:= 27))) of
                            true -> xa_be_a64_mv_bwd_blk_eff(al_cdr(RevInsns), live, SvM);
                            false -> case (Op =:= bl) of
                                true -> Tgt = al_car(al_cdr(Ins)),
                                Nst = case al_truthy(xa_be_a64_peep_noreturn_trap_p(Tgt)) of
                                    true -> dead;
                                    false -> case (al_truthy(xa_be_a64_peep_rt_sv_p(Tgt)) orelse
                                        ((not (SvM =:= nil orelse SvM =:= [])) andalso
                                            (not (SvM =:= true)) andalso
                                            maps:is_key(Tgt, SvM))) of
                                        true -> dead;
                                        false -> case (is_list(Tgt) andalso al_truthy(xa_be_a64_str_pfx_p(Tgt, "xfn_"))) of
                                            true -> St;
                                            false -> live
                                        end
                                    end
                                end,
                                xa_be_a64_mv_bwd_blk_eff(al_cdr(RevInsns), Nst, SvM);
                                false -> case ((Op =:= blr) orelse (Op =:= svc)) of
                                    true -> xa_be_a64_mv_bwd_blk_eff(al_cdr(RevInsns), live, SvM);
                                    false -> xa_be_a64_mv_bwd_blk_eff(al_cdr(RevInsns), St, SvM)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Precompute backward liveness summaries `(bid eff ft-bid tgt-bid const-lout)` once per block before fixpoint sweeps.
% local
xa_be_a64_mv_bwd_prep(RevBlks, LblM, SvM, Acc) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_car(RevBlks),
            Bid = al_nth(0, Blk),
            Eff = xa_be_a64_mv_bwd_blk_eff(al_nth(1, Blk), pass, SvM),
            Tk = al_nth(4, Blk),
            FtBid = case ((Tk =:= normal) andalso al_truthy(al_nth(3, Blk))) of
                true -> al_wrap((Bid + 1));
                false -> -1
            end,
            Succs = al_nth(2, Blk),
            Tbid0 = case ((Tk =:= normal) andalso (is_list(Succs) andalso Succs =/= [])) of
                true -> maps:get(al_car(Succs), LblM, nil);
                false -> nil
            end,
            TgtBid = case (Tbid0 =:= nil orelse Tbid0 =:= []) of
                true -> -1;
                false -> Tbid0
            end,
            ConstLout = case (Tk =:= brk) of
                true -> nil;
                false -> case ((Tk =:= ret) orelse (Tk =:= 'ext-jmp') orelse (Tk =:= br)) of
                    true -> true;
                    false -> case ((is_list(Succs) andalso Succs =/= []) andalso
                        (Tbid0 =:= nil orelse Tbid0 =:= []) andalso
                        (not al_truthy(xa_be_a64_peep_noreturn_trap_p(al_car(Succs))))) of
                        true -> true;
                        false -> nil
                    end
                end
            end,
            xa_be_a64_mv_bwd_prep(
                al_cdr(RevBlks),
                LblM,
                SvM,
                al_cons([Bid, Eff, FtBid, TgtBid, ConstLout], Acc)
            )
    end.

%% One backward sweep over precomputed block summaries without rescanning or reversing block instructions.
% local
xa_be_a64_mv_bwd_sweep_sum(Bsums, LinM, Chg) ->
    case (Bsums =:= nil orelse Bsums =:= []) of
        true -> al_cons(Chg, LinM);
        false ->
            Bs = al_car(Bsums),
            Bid = al_nth(0, Bs),
            Eff = al_nth(1, Bs),
            Nlin = case (Eff =:= live) of
                true -> true;
                false -> case (Eff =:= dead) of
                    true -> nil;
                    false -> case al_truthy(al_nth(4, Bs)) of
                        true -> true;
                        false -> Fb = al_nth(2, Bs),
                        Tb = al_nth(3, Bs),
                        (((Fb >= 0) andalso (not al_null(maps:get(Fb, LinM, nil)))) orelse
                            ((Tb >= 0) andalso (not al_null(maps:get(Tb, LinM, nil)))))
                    end
                end
            end,
            Old = (not al_null(maps:get(Bid, LinM, nil))),
            case (Old =:= Nlin) of
                true -> xa_be_a64_mv_bwd_sweep_sum(al_cdr(Bsums), LinM, Chg);
                false -> xa_be_a64_mv_bwd_sweep_sum(al_cdr(Bsums), al_put(LinM, Bid, Nlin), true)
            end
    end.

%% Single tail-recursive dense backward `[x28+224]` liveness solver updating `!i64-vec` `lv` in place.
% local
% !unique: Lv: !i64-vec
% -spec xa_be_a64_mv_bwd_dense(any(), any(), list(integer()), any(), any(), any()) -> any().
xa_be_a64_mv_bwd_dense(Cur, Bsums, Lv, Nb, Iters, Chg) ->
    case (Cur =:= nil orelse Cur =:= []) of
        true ->
            case (not al_truthy(Chg)) of
                true -> Lv;
                false -> case (Iters =< 1) of
                    true -> nil;
                    false -> xa_be_a64_mv_bwd_dense(Bsums, Bsums, Lv, Nb, al_wrap((Iters - 1)), nil)
                end
            end;
        false ->
            Bs = al_car(Cur),
            Bid = al_nth(0, Bs),
            Eff = al_nth(1, Bs),
            Nval = case (Eff =:= live) of
                true -> 1;
                false -> case (Eff =:= dead) of
                    true -> 0;
                    false -> case al_truthy(al_nth(4, Bs)) of
                        true -> 1;
                        false -> Fb = al_nth(2, Bs),
                        Tb = al_nth(3, Bs),
                        case (((Fb >= 0) andalso (Fb < Nb) andalso (not (al_at(Lv, Fb) =:= 0))) orelse
                            ((Tb >= 0) andalso (Tb < Nb) andalso (not (al_at(Lv, Tb) =:= 0)))) of
                            true -> 1;
                            false -> 0
                        end
                    end
                end
            end,
            Old = al_at(Lv, Bid),
            case (Old =:= Nval) of
                true -> xa_be_a64_mv_bwd_dense(al_cdr(Cur), Bsums, Lv, Nb, Iters, Chg);
                false -> xa_be_a64_mv_bwd_dense(al_cdr(Cur), Bsums, i64_vec_set(Lv, Bid, Nval), Nb, Iters, true)
            end
    end.

%% Solve backward `[x28+224]` liveness fixpoint over precomputed summaries (dense `!i64-vec` for `<= 256` blocks).
% local
xa_be_a64_mv_bwd_solve_sum(Bsums, LinM, Iters) ->
    Nb = case (Bsums =:= nil orelse Bsums =:= []) of
        true -> 0;
        false -> al_wrap((al_car(al_car(Bsums)) + 1))
    end,
    case (Iters =< 0) of
        true -> nil;
        false -> case ((Nb > 0) andalso (Nb =< 256) andalso (al_len(LinM) =:= 0)) of
            true -> xa_be_a64_mv_bwd_dense(Bsums, Bsums, al_vec(lists:duplicate(Nb, 0)), Nb, Iters, nil);
            false -> R = xa_be_a64_mv_bwd_sweep_sum(Bsums, LinM, nil),
            case (not al_truthy(al_car(R))) of
                true -> al_cdr(R);
                false -> xa_be_a64_mv_bwd_solve_sum(Bsums, al_cdr(R), al_wrap((Iters - 1)))
            end
        end
    end.

%% Rewrite all reversed blocks backward dropping dead `(str-x 31 28 224)` directly onto forward accumulator `acc`.
% local
xa_be_a64_mv_bwd_emit_rev(RevBlks, LblM, LinM, SvM, Acc) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> Acc;
        false ->
            Blk = al_car(RevBlks),
            Lout = xa_be_a64_mv_bwd_lout(Blk, LblM, LinM),
            Res = xa_be_a64_mv_bwd_blk(al_nth(1, Blk), Lout, SvM, true, Acc),
            xa_be_a64_mv_bwd_emit_rev(al_cdr(RevBlks), LblM, LinM, SvM, al_cdr(Res))
    end.

%% Flatten reversed blocks (each holding reversed instructions) directly onto forward accumulator `acc`.
% local
xa_be_a64_mv_flatten_rev(RevBlks, Acc) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> Acc;
        false -> xa_be_a64_mv_flatten_rev(al_cdr(RevBlks), xa_rev_prepend(al_nth(1, al_car(RevBlks)), Acc))
    end.

%% Forward + backward CFG elimination of redundant and dead `[x28+224]` MV-marker clears (`str xzr, [x28, #224]`).
xa_be_a64_peep_mvclr_opt(Ir, SvM) ->
    Ps = xa_be_a64_mv_prescan(Ir, nil),
    case ((not al_truthy(al_car(Ps))) orelse al_truthy(al_cdr(Ps))) of
        true -> Ir;
        false ->
            Sp = xa_be_a64_mv_split_rev(Ir, 0, nil, nil, #{}, #{}, nil),
            RevBlks = al_nth(0, Sp),
            LblM = al_nth(1, Sp),
            BadM = al_nth(2, Sp),
            case (RevBlks =:= nil orelse RevBlks =:= []) of
                true -> Ir;
                false ->
                    Fp = xa_be_a64_mv_fwd_prep(RevBlks, LblM, BadM, SvM, #{}, #{}, #{}, nil),
                    PredsM = al_nth(0, Fp),
                    BadBids = al_nth(1, Fp),
                    Sums = al_nth(2, Fp),
                    ClrM = al_nth(3, Fp),
                    Fi = xa_be_a64_mv_fwd_init(Sums, PredsM, BadBids, #{}, #{}),
                    FinM = xa_be_a64_mv_fwd_solve(Sums, PredsM, BadBids, al_car(Fi), al_cdr(Fi), 10),
                    RevBlks1 = xa_be_a64_mv_fwd_rewrite_rev(RevBlks, FinM, ClrM, SvM, nil),
                    Bsums = xa_be_a64_mv_bwd_prep(RevBlks1, LblM, SvM, nil),
                    LinM = xa_be_a64_mv_bwd_solve_sum(Bsums, #{}, 10),
                    case (LinM =:= nil orelse LinM =:= []) of
                        true -> xa_be_a64_mv_flatten_rev(RevBlks1, nil);
                        false -> xa_be_a64_mv_bwd_emit_rev(RevBlks1, LblM, LinM, SvM, nil)
                    end
            end
    end.

%% Recognize a short, side-effect-free loop test followed by the fallthrough body label.
xa_be_a64_peep_loop_test(Xs, Fuel, RevTest) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            ExitLbl = xa_be_a64_peep_br_tgt(Ins),
            case (al_truthy(xa_be_x64_peep_local_lbl_p(ExitLbl)) andalso
                (is_list(Rest) andalso Rest =/= []) andalso
                (al_car(al_car(Rest)) =:= lbl) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(Rest)))) andalso
                (not al_truthy(xa_be_a64_peep_leading_lbl_p(Rest, ExitLbl)))) of
                true -> Back = xa_be_a64_peep_invert_br(Ins, al_nth(1, al_car(Rest))),
                case (Back =:= nil orelse Back =:= []) of
                    true -> nil;
                    false -> [RevTest, Back, ExitLbl, Rest]
                end;
                false -> case ((Fuel > 0) andalso al_truthy(xa_be_a64_peep_pure_cmp_p(al_car(Ins)))) of
                    true -> xa_be_a64_peep_loop_test(Rest, al_wrap((Fuel - 1)), al_cons(Ins, RevTest));
                    false -> nil
                end
            end
    end.

%% Find a nearby backedge to the test whose new fallthrough is the original exit.
xa_be_a64_peep_loop_latch(Xs, Hdr, ExitLbl, Fuel, RevBody) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Rest = al_cdr(Xs),
            case ((Op =:= b) andalso
                (al_nth(1, Ins) =:= Hdr) andalso
                al_truthy(xa_be_a64_peep_leading_lbl_p(Rest, ExitLbl))) of
                true -> al_cons(RevBody, Rest);
                false -> case ((Op =:= align8) orelse
                    (Op =:= align16) orelse
                    (Op =:= align32) orelse
                    (Op =:= zeros) orelse
                    (Op =:= 'u64-lbl') orelse
                    (Op =:= addr) orelse
                    (Op =:= u32) orelse
                    (Op =:= u64) orelse
                    ((Op =:= lbl) andalso (not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins)))))) of
                    true -> nil;
                    false -> xa_be_a64_peep_loop_latch(Rest, Hdr, ExitLbl, al_wrap((Fuel - 1)), al_cons(Ins, RevBody))
                end
            end
    end.

%% Zero-alloc prescan checking whether `xs` contains any rotatable loop header before copying.
% local
xa_be_a64_peep_has_rot_loop_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            case ((al_car(Ins) =:= lbl) andalso
                al_truthy(begin
                    Hdr = al_car(al_cdr(Ins)),
                    case al_truthy(xa_be_x64_peep_local_lbl_p(Hdr)) of
                        true ->
                            begin
                                Test = xa_be_a64_peep_loop_test(Rest, 2, nil),
                                ((not (Test =:= nil orelse Test =:= [])) andalso
                                    (not (Hdr =:= al_nth(2, Test))) andalso
                                    (not al_null(xa_be_a64_peep_loop_latch(al_nth(3, Test), Hdr, al_nth(2, Test), 96, nil))))
                            end;
                        false -> nil
                    end
                end)) of
                true -> true;
                false -> xa_be_a64_peep_has_rot_loop_p(Rest)
            end
    end.

%% Rewrite loop headers to their latches after confirming at least one loop qualifies.
% local
xa_be_a64_peep_rotate_loops_go(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            Hdr = case (al_car(Ins) =:= lbl) of
                true -> al_car(al_cdr(Ins));
                false -> nil
            end,
            Test = case al_truthy(xa_be_x64_peep_local_lbl_p(Hdr)) of
                true -> xa_be_a64_peep_loop_test(Rest, 2, nil);
                false -> nil
            end,
            ExitLbl = case (Test =:= nil orelse Test =:= []) of
                true -> nil;
                false -> al_nth(2, Test)
            end,
            Latch = case ((Test =:= nil orelse Test =:= []) orelse (Hdr =:= ExitLbl)) of
                true -> nil;
                false -> xa_be_a64_peep_loop_latch(al_nth(3, Test), Hdr, ExitLbl, 96, nil)
            end,
            case (Latch =:= nil orelse Latch =:= []) of
                true -> xa_be_a64_peep_rotate_loops_go(Rest, al_cons(Ins, Acc));
                false ->
                    Prev = case (Acc =:= nil orelse Acc =:= []) of
                        true -> nil;
                        false -> al_car(al_car(Acc))
                    end,
                    Entry = case al_truthy(case Prev of
                        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= brk -> true;
                        _ -> nil
                    end) of
                        true -> Acc;
                        false -> al_cons([b, Hdr], Acc)
                    end,
                    Body = xa_append_fast(al_car(Latch), Entry),
                    End = al_cons(al_nth(1, Test), xa_append_fast(al_nth(0, Test), al_cons(Ins, Body))),
                    xa_be_a64_peep_rotate_loops_go(al_cdr(Latch), End)
            end
    end.

%% Move the header to its latch: initial entry jumps to the same test, while a body iteration falls into it.
%% The loop's taken edge still tests the same values; no instruction, frame transition or safepoint is duplicated.
xa_be_a64_peep_rotate_loops(Xs, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso (not al_truthy(xa_be_a64_peep_has_rot_loop_p(Xs)))) of
        true -> Xs;
        false -> xa_be_a64_peep_rotate_loops_go(Xs, Acc)
    end.

%% Traverse dense blocks with a visited bitmap; the unknown destination of an indirect branch is handled by the caller.
% local
% !unique: Bits: !i64-vec
% -spec xa_be_a64_peep_reach_bits(any(), any(), any(), any(), list(integer()), any()) -> any().
xa_be_a64_peep_reach_bits(Wl, BlkV, Nb, LblM, Bits, Nseen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> al_cons(Nseen, Bits);
        false ->
            Bid = al_car(Wl),
            Rem = al_cdr(Wl),
            Word = (Bid bsr 5),
            Mask = al_wrap((1 bsl ((Bid band 31) band 63))),
            case ((Bid >= Nb) orelse (not ((al_at(Bits, Word) band Mask) =:= 0))) of
                true -> xa_be_a64_peep_reach_bits(Rem, BlkV, Nb, LblM, Bits, Nseen);
                false ->
                    Blk = al_at(BlkV, Bid),
                    Succs = al_nth(2, Blk),
                    W1 = case al_truthy(al_nth(3, Blk)) of
                        true -> al_cons(al_wrap((Bid + 1)), Rem);
                        false -> Rem
                    end,
                    Tbid = case (Succs =:= nil orelse Succs =:= []) of
                        true -> nil;
                        false -> maps:get(al_car(Succs), LblM, nil)
                    end,
                    W2 = case (Tbid =:= nil orelse Tbid =:= []) of
                        true -> W1;
                        false -> al_cons(Tbid, W1)
                    end,
                    xa_be_a64_peep_reach_bits(
                        W2,
                        BlkV,
                        Nb,
                        LblM,
                        i64_vec_set(Bits, Word, (al_at(Bits, Word) bor Mask)),
                        al_wrap((Nseen + 1))
                    )
            end
    end.

%% Collect roots (entry, public labels, address-taken labels) or bail out on an indirect branch.
% local
xa_be_a64_peep_dead_roots(Blks, BadM, Roots) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> Roots;
        false -> case (al_nth(4, al_car(Blks)) =:= br) of
            true -> nil;
            false -> Blk = al_car(Blks),
            Bid = al_nth(0, Blk),
            RootP = case (Bid =:= 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_a64_mv_leading_bad_p(al_nth(1, Blk), BadM)
            end,
            xa_be_a64_peep_dead_roots(
                al_cdr(Blks),
                BadM,
                case al_truthy(RootP) of
                    true -> al_cons(Bid, Roots);
                    false -> Roots
                end
            )
        end
    end.

%% Reassemble only marked blocks, preserving their original instruction order.
% local
xa_be_a64_peep_emit_reach(Blks, Bits, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> Acc;
        false ->
            Blk = al_car(Blks),
            Bid = al_car(Blk),
            Live = (al_at(Bits, (Bid bsr 5)) band al_wrap((1 bsl ((Bid band 31) band 63)))),
            xa_be_a64_peep_emit_reach(
                al_cdr(Blks),
                Bits,
                case (Live =:= 0) of
                    true -> Acc;
                    false -> xa_append_fast(al_nth(1, Blk), Acc)
                end
            )
    end.

%% Single-pass inductive reachability proof: if every block after an unconditional terminator starts with a
%% non-local label or a label already targeted by an earlier (hence reachable) block, all blocks are reachable.
%% `after-st`: `nil` (normal), `'term` (after unconditional terminator), `'lbl-bad` (unreferenced local lbl after term), `'lbl-ok`.
% local
xa_be_a64_ddb_all_reach_p(Xs, AfterSt, FwdRefs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> (not (AfterSt =:= 'lbl-bad'));
        false ->
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            Op = al_car(Ins),
            case Op of
                lbl -> L = al_car(al_cdr(Ins)),
                Nst = case (AfterSt =:= nil orelse AfterSt =:= []) of
                    true -> nil;
                    false -> case (AfterSt =:= 'lbl-ok') of
                        true -> 'lbl-ok';
                        false -> case ((not al_truthy(xa_be_x64_peep_local_lbl_p(L))) orelse maps:is_key(L, FwdRefs)) of
                            true -> 'lbl-ok';
                            false -> 'lbl-bad'
                        end
                    end
                end,
                xa_be_a64_ddb_all_reach_p(Rest, Nst, FwdRefs);
                br -> true;
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> case ((AfterSt =:= term) orelse (AfterSt =:= 'lbl-bad')) of
                    true -> nil;
                    false ->
                        L_1 = al_car(al_cdr(Ins)),
                        xa_be_a64_ddb_all_reach_p(
                            Rest,
                            term,
                            case maps:is_key(L_1, FwdRefs) of
                                true -> FwdRefs;
                                false -> al_put(FwdRefs, L_1, true)
                            end
                        )
                end;
                AlCase_2 when AlCase_2 =:= ret; AlCase_2 =:= brk -> case ((AfterSt =:= term) orelse (AfterSt =:= 'lbl-bad')) of
                    true -> nil;
                    false -> xa_be_a64_ddb_all_reach_p(Rest, term, FwdRefs)
                end;
                AlCase_3 when AlCase_3 =:= bcond; AlCase_3 =:= 'bcond-far'; AlCase_3 =:= cbz; AlCase_3 =:= 'cbz-far'; AlCase_3 =:= cbnz; AlCase_3 =:= 'cbnz-far'; AlCase_3 =:= 'adr-lbl'; AlCase_3 =:= 'adr-lbl-add'; AlCase_3 =:= 'adr-ldr-x' -> case ((AfterSt =:= term) orelse (AfterSt =:= 'lbl-bad')) of
                    true -> nil;
                    false ->
                        L_2 = al_nth(2, Ins),
                        xa_be_a64_ddb_all_reach_p(
                            Rest,
                            nil,
                            case maps:is_key(L_2, FwdRefs) of
                                true -> FwdRefs;
                                false -> al_put(FwdRefs, L_2, true)
                            end
                        )
                end;
                AlCase_4 when AlCase_4 =:= tbz; AlCase_4 =:= 'tbz-far'; AlCase_4 =:= tbnz; AlCase_4 =:= 'tbnz-far'; AlCase_4 =:= 'adr-str-x' -> case ((AfterSt =:= term) orelse (AfterSt =:= 'lbl-bad')) of
                    true -> nil;
                    false ->
                        L_3 = al_nth(3, Ins),
                        xa_be_a64_ddb_all_reach_p(
                            Rest,
                            nil,
                            case maps:is_key(L_3, FwdRefs) of
                                true -> FwdRefs;
                                false -> al_put(FwdRefs, L_3, true)
                            end
                        )
                end;
                AlCase_5 when AlCase_5 =:= 'u64-lbl'; AlCase_5 =:= addr -> case ((AfterSt =:= term) orelse (AfterSt =:= 'lbl-bad')) of
                    true -> nil;
                    false ->
                        L_4 = al_car(al_cdr(Ins)),
                        xa_be_a64_ddb_all_reach_p(
                            Rest,
                            nil,
                            case maps:is_key(L_4, FwdRefs) of
                                true -> FwdRefs;
                                false -> al_put(FwdRefs, L_4, true)
                            end
                        )
                end;
                _ -> case ((AfterSt =:= term) orelse (AfterSt =:= 'lbl-bad')) of
                    true -> nil;
                    false -> xa_be_a64_ddb_all_reach_p(Rest, nil, FwdRefs)
                end
            end
    end.

%% Strip blocks made unreachable by static branch folding (preserving entry, non-local/address-taken targets, and `br` functions).
xa_be_a64_peep_strip_dead_blks(Ir) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse al_truthy(xa_be_a64_ddb_all_reach_p(Ir, nil, #{}))) of
        true -> Ir;
        false ->
            Sp = xa_be_a64_mv_split(Ir, 0, nil, nil, #{}, #{}, nil),
            Blks = al_nth(0, Sp),
            LblM = al_nth(1, Sp),
            BadM = al_nth(2, Sp),
            case ((Blks =:= nil orelse Blks =:= []) orelse al_null(al_cdr(Blks))) of
                true -> Ir;
                false ->
                    Roots = xa_be_a64_peep_dead_roots(Blks, BadM, nil),
                    case (Roots =:= nil orelse Roots =:= []) of
                        true -> Ir;
                        false ->
                            BlkV = xa_air_list_to_vec(Blks),
                            Nb = al_len(BlkV),
                            Live = xa_be_a64_peep_reach_bits(
                                Roots,
                                BlkV,
                                Nb,
                                LblM,
                                al_vec(lists:duplicate((al_wrap((Nb + 31)) bsr 5), 0)),
                                0
                            ),
                            case (al_car(Live) =:= Nb) of
                                true -> Ir;
                                false -> xa_be_a64_peep_emit_reach(lists:reverse(Blks), al_cdr(Live), nil)
                            end
                    end
            end
    end.

%% Collect block labels whose AIR block carries block parameters (so jump-threading never bypasses `csp-v1` renames).
xa_be_a64_bp_lbl_map(Blks, I, N, BlkLblMap, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            xa_be_a64_bp_lbl_map(
                Blks,
                al_wrap((I + 1)),
                N,
                BlkLblMap,
                case al_pairp(xa_air_blk_params(Blk)) of
                    true -> al_put(Acc, xa_be_x64_block_label(BlkLblMap, I), true);
                    false -> Acc
                end
            )
    end.

%% True when `r1` (tail after a local `(lbl L)`) begins with a threadable label/branch hitting a label in `bp-lbls`.
% local
xa_be_a64_bp_next_hits_p(R1, BpLbls) ->
    case (R1 =:= nil orelse R1 =:= []) of
        true -> nil;
        false ->
            Nxt = al_car(R1),
            Nop = al_car(Nxt),
            Aft = al_cdr(R1),
            Fl = case ((is_list(Aft) andalso Aft =/= []) andalso (al_car(al_car(Aft)) =:= lbl)) of
                true -> al_nth(1, al_car(Aft));
                false -> nil
            end,
            case Nop of
                AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b -> maps:is_key(al_nth(1, Nxt), BpLbls);
                AlCase_2 when AlCase_2 =:= cbz; AlCase_2 =:= cbnz -> (maps:is_key(al_nth(2, Nxt), BpLbls) orelse
                    ((not (Fl =:= nil orelse Fl =:= [])) andalso maps:is_key(Fl, BpLbls)));
                AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= tbnz -> (maps:is_key(al_nth(3, Nxt), BpLbls) orelse
                    ((not (Fl =:= nil orelse Fl =:= [])) andalso maps:is_key(Fl, BpLbls)));
                _ -> nil
            end
    end.

%% True when `(lbl L)` followed by `r1` must be guarded against jump-threading across a block-parameter edge.
% local
xa_be_a64_bp_lbl_guard_p(Ins, R1, BpLbls) ->
    case (al_car(Ins) =:= lbl) of
        true ->
            case (is_list(R1) andalso R1 =/= []) of
                true ->
                    begin
                        Nop = al_car(al_car(R1)),
                        case ((Nop =:= lbl) orelse
                            (Nop =:= b) orelse
                            (Nop =:= cbz) orelse
                            (Nop =:= cbnz) orelse
                            (Nop =:= tbz) orelse
                            (Nop =:= tbnz)) of
                            true ->
                                case maps:is_key(al_nth(1, Ins), BpLbls) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_be_a64_bp_next_hits_p(R1, BpLbls)
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when any local `(lbl L)` in `xs` needs a temporary guard against jump-threading across a block-param edge.
% local
xa_be_a64_bp_guard_needed_p(Xs, BpLbls) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> nil;
        false -> case al_truthy(xa_be_a64_bp_lbl_guard_p(al_car(Xs), al_cdr(Xs), BpLbls)) of
            true -> true;
            false -> xa_be_a64_bp_guard_needed_p(al_cdr(Xs), BpLbls)
        end
    end.

%% Insert sentinel `tok` (`(nop)`) right after every threadable label that enters or leaves a `bp-lbls` edge.
% local
xa_be_a64_bp_guard_insert(Xs, BpLbls, Tok, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            case al_truthy(xa_be_a64_bp_lbl_guard_p(Ins, R1, BpLbls)) of
                true -> xa_be_a64_bp_guard_insert(R1, BpLbls, Tok, [Tok | al_cons(Ins, Acc)]);
                false -> xa_be_a64_bp_guard_insert(R1, BpLbls, Tok, al_cons(Ins, Acc))
            end
    end.

%% Strip sentinel `tok` (by `eq` identity) from `xs`, preserving object identity on every real instruction.
% local
xa_be_a64_bp_guard_strip(Xs, Tok, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            xa_be_a64_bp_guard_strip(
                al_cdr(Xs),
                Tok,
                case (Ins =:= Tok) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

%% Run `xa-be-a64-peep-pair-ldst-ex-bp` while preventing `merge-epilogues` from threading or deduping across any `bp-lbls` edge.
xa_be_a64_peep_pair_ldst_bp(Xs, FpOnly, BpLbls) ->
    case (al_truthy(FpOnly) orelse (BpLbls =:= nil orelse BpLbls =:= []) orelse (al_len(BpLbls) =:= 0)) of
        true -> xa_be_a64_peep_pair_ldst_ex_bp(Xs, nil, FpOnly, BpLbls);
        false ->
            case (not al_truthy(xa_be_a64_bp_guard_needed_p(Xs, BpLbls))) of
                true -> xa_be_a64_peep_pair_ldst_ex_bp(Xs, nil, FpOnly, BpLbls);
                false ->
                    Tok = [nop],
                    xa_be_a64_bp_guard_strip(
                        xa_be_a64_peep_pair_ldst_ex_bp(xa_be_a64_bp_guard_insert(Xs, BpLbls, Tok, nil), nil, FpOnly, BpLbls),
                        Tok,
                        nil
                    )
            end
    end.

%% Keep only entries of `m` whose key and target label(s) are not in `drop-m` (tail-recursive helper over `ks`).
% local
xa_be_a64_peep_drop_keys_loop(Ks, M, DropM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            V = maps:get(K, M, nil),
            Hit = case maps:is_key(K, DropM) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (is_list(V) andalso V =/= []) of
                        true ->
                            (maps:is_key(al_nth(3, V), DropM) orelse
                                ((not al_null(al_nth(4, V))) andalso maps:is_key(al_nth(4, V), DropM)));
                        false -> maps:is_key(V, DropM)
                    end
            end,
            xa_be_a64_peep_drop_keys_loop(
                al_cdr(Ks),
                M,
                DropM,
                case al_truthy(Hit) of
                    true -> Acc;
                    false -> al_put(Acc, K, V)
                end
            )
    end.

%% Return `m` with every key in `drop-m` (or targeting a label in `drop-m`) removed.
xa_be_a64_peep_drop_keys(M, DropM) ->
    case ((M =:= nil orelse M =:= []) orelse
        (DropM =:= nil orelse DropM =:= []) orelse
        (al_len(M) =:= 0) orelse
        (al_len(DropM) =:= 0)) of
        true -> M;
        false -> xa_be_a64_peep_drop_keys_loop(maps:keys(M), M, DropM, #{})
    end.

%% Thread local `L: b M` chains and known-condition branches without bypassing any block-parameter label in `bp-lbls`.
xa_be_a64_peep_thread_jmps_bp(IrList, BpLbls) ->
    R = xa_be_a64_peep_build_jmp_map_ex(IrList, #{}, #{}, nil),
    Jm = xa_be_a64_peep_drop_keys(al_nth(0, R), BpLbls),
    Cm = xa_be_a64_peep_drop_keys(al_nth(1, R), BpLbls),
    HasJm = (al_len(Jm) > 0),
    HasCm = (al_len(Cm) > 0),
    case (al_truthy(HasJm) orelse al_truthy(HasCm) orelse al_truthy(al_nth(2, R))) of
        true ->
            xa_be_a64_peep_rewrite_jmps_ex(
                IrList,
                case al_truthy(HasJm) of
                    true -> Jm;
                    false -> nil
                end,
                case al_truthy(HasCm) of
                    true -> Cm;
                    false -> nil
                end,
                nil
            );
        false -> IrList
    end.

%% Run loop layout, jump-threading (preserving `bp-lbls`), label stripping, forward edge/const/tag/range peephole,
%% unreachable-block stripping, global 29-bit liveness DCE/retarget/fusion/movz-sinking, and CFG `[x28+224]` MV-clear DSE.
%% When `raw-mv-p` is true, suppresses single-GPR `ret1-m` folds and preserves `x1..x7` at every `(ret)`.
xa_be_a64_peephole_core_sv_bp(IrList, SafeSlotMin, HasJtblP, CallUseM, SvM, RawMvP, BpLbls) ->
    case (IrList =:= nil orelse IrList =:= []) of
        true -> IrList;
        false ->
            Ir0 = case al_truthy(HasJtblP) of
                true -> IrList;
                false -> xa_be_a64_peep_rotate_loops(IrList, nil)
            end,
            Ir1 = xa_be_a64_peep_thread_jmps_bp(Ir0, BpLbls),
            Info = xa_be_a64_peep_label_info_ex(Ir1, #{}, #{}, #{}, #{}, #{}),
            Ir1s = xa_be_a64_peep_strip_unref_lbls(Ir1, al_nth(0, Info)),
            X16Ok = (not al_truthy(xa_be_a64_peep_x16_ue_p(Ir1s, nil))),
            Cfg = al_vec([
                al_nth(0, Info),
                al_nth(1, Info),
                case al_truthy(RawMvP) of
                    true -> #{};
                    false -> al_nth(2, Info)
                end,
                al_nth(3, Info),
                SvM,
                X16Ok
            ]),
            Ir2 = xa_be_a64_peep_run_r6(
                Ir1s,
                Cfg,
                SafeSlotMin,
                xa_be_a64_peep_fpd_env(Ir1s, SafeSlotMin),
                0,
                nil,
                nil,
                nil,
                nil,
                nil,
                [nil],
                nil,
                nil,
                #{},
                nil
            ),
            Ir2d = xa_be_a64_peep_strip_dead_blks(Ir2),
            FlagM2 = al_nth(1, xa_be_a64_peep_label_info_ex(Ir2d, #{}, #{}, #{}, #{}, #{})),
            Ir3 = xa_be_a64_peep_dce_retarget_ex(Ir2d, FlagM2, CallUseM, RawMvP),
            xa_be_a64_peep_mvclr_opt(Ir3, SvM)
    end.

%% Streaming & packed AArch64 assembler (fn-local ltbl, *-far external widening, NOP=0xd503201f)
%% Initialize a streaming per-function packed AArch64 assembler state `(pos gtbl acc rels widx sdefs)`.
xa_be_a64_stream_new(StartPos, SeedGtbl) ->
    [
        StartPos,
        case (SeedGtbl =:= nil orelse SeedGtbl =:= []) of
            true -> #{};
            false -> SeedGtbl
        end,
        nil,
        nil,
        0,
        nil
    ].

%% Collect string labels defined inside a single function so inter-function branches can be identified.
xa_be_a64_fn_collect_str_lbls(Forms, Tbl) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Tbl;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= lbl) andalso is_list(al_nth(1, F))) of
                true -> xa_be_a64_fn_collect_str_lbls(al_cdr(Forms), al_put(Tbl, al_nth(1, F), true));
                false -> xa_be_a64_fn_collect_str_lbls(al_cdr(Forms), Tbl)
            end
    end.

%% Check whether any conditional branch targets an external string label outside `fn-str-lbls`.
xa_be_a64_fn_has_ext_br_p(Forms, FnStrLbls) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F = al_car(Forms),
            Op = al_car(F),
            case (((Op =:= bcond) orelse (Op =:= cbz) orelse (Op =:= cbnz)) andalso
                is_list(al_nth(2, F)) andalso
                (not maps:is_key(al_nth(2, F), FnStrLbls))) of
                true -> true;
                false -> case (((Op =:= tbz) orelse (Op =:= tbnz)) andalso
                    is_list(al_nth(3, F)) andalso
                    (not maps:is_key(al_nth(3, F), FnStrLbls))) of
                    true -> true;
                    false -> xa_be_a64_fn_has_ext_br_p(al_cdr(Forms), FnStrLbls)
                end
            end
    end.

%% Pre-widen conditional branches targeting external string labels to `*-far` so chunk linking only needs 26-bit relocs.
xa_be_a64_fn_widen_ext_br_loop(Forms, FnStrLbls, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            Op = al_car(F),
            Nf = case (((Op =:= bcond) orelse (Op =:= cbz) orelse (Op =:= cbnz)) andalso
                is_list(al_nth(2, F)) andalso
                (not maps:is_key(al_nth(2, F), FnStrLbls))) of
                true -> [
                    case Op of
                        bcond -> 'bcond-far';
                        cbz -> 'cbz-far';
                        _ -> 'cbnz-far'
                    end,
                    al_nth(1, F),
                    al_nth(2, F)
                ];
                false -> case (((Op =:= tbz) orelse (Op =:= tbnz)) andalso
                    is_list(al_nth(3, F)) andalso
                    (not maps:is_key(al_nth(3, F), FnStrLbls))) of
                    true -> [
                        case (Op =:= tbz) of
                            true -> 'tbz-far';
                            false -> 'tbnz-far'
                        end,
                        al_nth(1, F),
                        al_nth(2, F),
                        al_nth(3, F)
                    ];
                    false -> F
                end
            end,
            xa_be_a64_fn_widen_ext_br_loop(al_cdr(Forms), FnStrLbls, al_cons(Nf, Acc))
    end.

%% Pre-widen external conditional branches only when present, avoiding list copying on leaf/noguard functions.
xa_be_a64_fn_widen_ext_br(Forms, FnStrLbls, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso
        (not al_truthy(xa_be_a64_fn_has_ext_br_p(Forms, FnStrLbls)))) of
        true -> Forms;
        false -> xa_be_a64_fn_widen_ext_br_loop(Forms, FnStrLbls, Acc)
    end.

%% Bind numeric labels into function-local `ltbl` and string labels into chunk `fn-gtbl` + export `sdefs`.
xa_be_a64_fn_bind_pending(Pending, Pos, Vbase, Ltbl, FnGtbl, Sdefs) ->
    case (Pending =:= nil orelse Pending =:= []) of
        true -> [Ltbl, FnGtbl, Sdefs];
        false ->
            Nm = al_car(Pending),
            Vaddr = (Vbase + Pos),
            case is_number(Nm) of
                true -> case maps:is_key(Nm, Ltbl) of
                    true -> error(("Duplicate AArch64 local label: " ++ al_str(Nm)));
                    false ->
                        xa_be_a64_fn_bind_pending(
                            al_cdr(Pending),
                            Pos,
                            Vbase,
                            al_put(Ltbl, Nm, al_cons(Vaddr, true)),
                            FnGtbl,
                            Sdefs
                        )
                end;
                false -> case maps:is_key(Nm, FnGtbl) of
                    true -> error(("Duplicate AArch64 label: " ++ al_str(Nm)));
                    false -> xa_be_a64_fn_bind_pending(
                        al_cdr(Pending),
                        Pos,
                        Vbase,
                        Ltbl,
                        al_put(FnGtbl, Nm, al_cons(Vaddr, true)),
                        al_cons(al_cons(Nm, Pos), Sdefs)
                    )
                end
            end
    end.

%% Return a reachable in-chunk target label (`lbl` itself or chunk-private veneer `".L_a64ven_<lbl>"`) in `gtbl`
%% within 900 KiB behind `fn-vaddr` for a `< 32 KiB` function so `bcond`/`cbz`/`cbnz` stays 4 bytes (`±1 MiB`).
% local
xa_be_a64_ext_br_short_tgt(Lbl, FnVaddr, Gtbl) ->
    case (Gtbl =:= nil orelse Gtbl =:= []) of
        true -> nil;
        false ->
            E0 = case maps:is_key(Lbl, Gtbl) of
                true -> maps:get(Lbl, Gtbl, nil);
                false -> nil
            end,
            case ((not (E0 =:= nil orelse E0 =:= [])) andalso
                al_truthy(al_cdr(E0)) andalso
                (FnVaddr >= al_car(E0)) andalso
                ((FnVaddr - al_car(E0)) =< 900000)) of
                true -> Lbl;
                false ->
                    Vk = (".L_a64ven_" ++ Lbl),
                    E1 = case maps:is_key(Vk, Gtbl) of
                        true -> maps:get(Vk, Gtbl, nil);
                        false -> nil
                    end,
                    case ((not (E1 =:= nil orelse E1 =:= [])) andalso
                        al_truthy(al_cdr(E1)) andalso
                        (FnVaddr >= al_car(E1)) andalso
                        ((FnVaddr - al_car(E1)) =< 900000)) of
                        true -> Vk;
                        false -> nil
                    end
            end
    end.

%% Compute per-function instruction offsets and bind local/string labels in streaming packed assembly,
%% sizing external `bcond`/`cbz`/`cbnz` to 4 bytes when an in-chunk target/veneer is within 900 KiB in `gtbl-in`, else 8.
% local
xa_be_a64_fn_layout_loop_ext(Forms, Pos, Vbase, Pending, Ltbl, FnGtbl, Sdefs, FnStrLbls, FnVaddr, GtblIn) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            case (Pending =:= nil orelse Pending =:= []) of
                true -> [Pos, Ltbl, FnGtbl, Sdefs];
                false ->
                    Bs = xa_be_a64_fn_bind_pending(Pending, Pos, Vbase, Ltbl, FnGtbl, Sdefs),
                    [Pos, al_nth(0, Bs), al_nth(1, Bs), al_nth(2, Bs)]
            end;
        false ->
            Form = al_car(Forms),
            Op = al_car(Form),
            case (Op =:= lbl) of
                true -> xa_be_a64_fn_layout_loop_ext(
                    al_cdr(Forms),
                    Pos,
                    Vbase,
                    al_cons(al_car(al_cdr(Form)), Pending),
                    Ltbl,
                    FnGtbl,
                    Sdefs,
                    FnStrLbls,
                    FnVaddr,
                    GtblIn
                );
                false -> case ((Op =:= align8) orelse (Op =:= align16) orelse (Op =:= align32)) of
                    true -> Pad = xa_be_a64_align_pad(
                        Pos,
                        case (Op =:= align32) of
                            true -> 32;
                            false -> case (Op =:= align16) of
                                true -> 16;
                                false -> 8
                            end
                        end
                    ),
                    xa_be_a64_fn_layout_loop_ext(
                        al_cdr(Forms),
                        al_wrap((Pos + Pad)),
                        Vbase,
                        Pending,
                        Ltbl,
                        FnGtbl,
                        Sdefs,
                        FnStrLbls,
                        FnVaddr,
                        GtblIn
                    );
                    false -> case (Op =:= zeros) of
                        true -> Cnt = al_car(al_cdr(Form)),
                        Sz = case (Cnt > 0) of
                            true -> xa_be_a64_align_up(Cnt, 4);
                            false -> 0
                        end,
                        xa_be_a64_fn_layout_loop_ext(
                            al_cdr(Forms),
                            al_wrap((Pos + Sz)),
                            Vbase,
                            Pending,
                            Ltbl,
                            FnGtbl,
                            Sdefs,
                            FnStrLbls,
                            FnVaddr,
                            GtblIn
                        );
                        false -> case (not ((Pos band 3) =:= 0)) of
                            true -> error(("Unaligned AArch64 instruction at " ++ al_str(Pos)));
                            false ->
                                Sz_1 = case Op of
                                    AlCase_1 when AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'adr-str-x'; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= 'tbnz-far' -> 8;
                                    'qs-chk' -> 12;
                                    bcond -> Lbl = al_nth(2, Form),
                                    case (is_list(Lbl) andalso (not maps:is_key(Lbl, FnStrLbls))) of
                                        true ->
                                            case ((xa_be_a64_cc_code(al_nth(1, Form)) < 14) andalso
                                                (not al_null(xa_be_a64_ext_br_short_tgt(Lbl, FnVaddr, GtblIn)))) of
                                                true -> 4;
                                                false -> 8
                                            end;
                                        false -> 4
                                    end;
                                    AlCase_2 when AlCase_2 =:= cbz; AlCase_2 =:= cbnz -> Lbl_1 = al_nth(2, Form),
                                    case (is_list(Lbl_1) andalso (not maps:is_key(Lbl_1, FnStrLbls))) of
                                        true ->
                                            case (not al_null(xa_be_a64_ext_br_short_tgt(Lbl_1, FnVaddr, GtblIn))) of
                                                true -> 4;
                                                false -> 8
                                            end;
                                        false -> 4
                                    end;
                                    AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= tbnz -> Lbl_2 = al_nth(3, Form),
                                    case (is_list(Lbl_2) andalso (not maps:is_key(Lbl_2, FnStrLbls))) of
                                        true -> 8;
                                        false -> 4
                                    end;
                                    _ -> 4
                                end,
                                case (Pending =:= nil orelse Pending =:= []) of
                                    true ->
                                        xa_be_a64_fn_layout_loop_ext(
                                            al_cdr(Forms),
                                            al_wrap((Pos + Sz_1)),
                                            Vbase,
                                            nil,
                                            Ltbl,
                                            FnGtbl,
                                            Sdefs,
                                            FnStrLbls,
                                            FnVaddr,
                                            GtblIn
                                        );
                                    false ->
                                        Bs_1 = xa_be_a64_fn_bind_pending(Pending, Pos, Vbase, Ltbl, FnGtbl, Sdefs),
                                        xa_be_a64_fn_layout_loop_ext(
                                            al_cdr(Forms),
                                            al_wrap((Pos + Sz_1)),
                                            Vbase,
                                            nil,
                                            al_nth(0, Bs_1),
                                            al_nth(1, Bs_1),
                                            al_nth(2, Bs_1),
                                            FnStrLbls,
                                            FnVaddr,
                                            GtblIn
                                        )
                                end
                        end
                    end
                end
            end
    end.

%% Compute per-function instruction offsets and bind local/string labels in streaming packed assembly.
xa_be_a64_fn_layout_loop(Forms, Pos, Vbase, Pending, Ltbl, FnGtbl, Sdefs) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            case (Pending =:= nil orelse Pending =:= []) of
                true -> [Pos, Ltbl, FnGtbl, Sdefs];
                false ->
                    Bs = xa_be_a64_fn_bind_pending(Pending, Pos, Vbase, Ltbl, FnGtbl, Sdefs),
                    [Pos, al_nth(0, Bs), al_nth(1, Bs), al_nth(2, Bs)]
            end;
        false ->
            Form = al_car(Forms),
            Op = al_car(Form),
            case (Op =:= lbl) of
                true -> xa_be_a64_fn_layout_loop(
                    al_cdr(Forms),
                    Pos,
                    Vbase,
                    al_cons(al_nth(1, Form), Pending),
                    Ltbl,
                    FnGtbl,
                    Sdefs
                );
                false -> case ((Op =:= align8) orelse (Op =:= align16) orelse (Op =:= align32)) of
                    true -> Pad = xa_be_a64_align_pad(
                        Pos,
                        case (Op =:= align32) of
                            true -> 32;
                            false -> case (Op =:= align16) of
                                true -> 16;
                                false -> 8
                            end
                        end
                    ),
                    xa_be_a64_fn_layout_loop(al_cdr(Forms), al_wrap((Pos + Pad)), Vbase, Pending, Ltbl, FnGtbl, Sdefs);
                    false -> case (Op =:= zeros) of
                        true -> Cnt = al_nth(1, Form),
                        Sz = case (Cnt > 0) of
                            true -> xa_be_a64_align_up(Cnt, 4);
                            false -> 0
                        end,
                        xa_be_a64_fn_layout_loop(al_cdr(Forms), al_wrap((Pos + Sz)), Vbase, Pending, Ltbl, FnGtbl, Sdefs);
                        false -> case (not ((Pos band 3) =:= 0)) of
                            true -> error(("Unaligned AArch64 instruction at " ++ al_str(Pos)));
                            false ->
                                Sz_1 = case Op of
                                    AlCase_1 when AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'adr-str-x'; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= 'tbnz-far' -> 8;
                                    'qs-chk' -> 12;
                                    _ -> 4
                                end,
                                case (Pending =:= nil orelse Pending =:= []) of
                                    true -> xa_be_a64_fn_layout_loop(al_cdr(Forms), al_wrap((Pos + Sz_1)), Vbase, nil, Ltbl, FnGtbl, Sdefs);
                                    false ->
                                        Bs_1 = xa_be_a64_fn_bind_pending(Pending, Pos, Vbase, Ltbl, FnGtbl, Sdefs),
                                        xa_be_a64_fn_layout_loop(
                                            al_cdr(Forms),
                                            al_wrap((Pos + Sz_1)),
                                            Vbase,
                                            nil,
                                            al_nth(0, Bs_1),
                                            al_nth(1, Bs_1),
                                            al_nth(2, Bs_1)
                                        )
                                end
                        end
                    end
                end
            end
    end.

%% Check whether any function-local `tbz`/`tbnz` exceeds ±32 KiB during streaming function layout.
xa_be_a64_fn_has_oob_tbz_p(Forms, Pos, Vbase, Ltbl, FnGtbl) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            Form = al_car(Forms),
            Op = al_car(Form),
            Sz = case (Op =:= zeros) of
                true -> case (al_nth(1, Form) > 0) of
                    true -> xa_be_a64_align_up(al_nth(1, Form), 4);
                    false -> 0
                end;
                false -> xa_be_a64_form_size(Form, Pos)
            end,
            case (((Op =:= tbz) orelse (Op =:= tbnz)) andalso
                al_truthy(begin
                    Lbl = al_nth(3, Form),
                    Tbl = case is_number(Lbl) of
                        true -> Ltbl;
                        false -> FnGtbl
                    end,
                    Delta = (xa_be_a64_lookup_lbl(Lbl, Tbl, true) - (Vbase + Pos)),
                    ((Delta < -32768) orelse (Delta >= 32768))
                end)) of
                true -> true;
                false -> xa_be_a64_fn_has_oob_tbz_p(al_cdr(Forms), (Pos + Sz), Vbase, Ltbl, FnGtbl)
            end
    end.

%% Widen out-of-range function-local `bcond`/`cbz`/`cbnz`/`tbz`/`tbnz` to `*-far` in streaming assembly.
xa_be_a64_fn_widen_bcond_loop(Forms, Pos, Vbase, Ltbl, FnGtbl, Changed, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Changed, lists:reverse(Acc));
        false ->
            Form = al_car(Forms),
            Op = al_car(Form),
            Sz = case (Op =:= zeros) of
                true -> case (al_nth(1, Form) > 0) of
                    true -> xa_be_a64_align_up(al_nth(1, Form), 4);
                    false -> 0
                end;
                false -> xa_be_a64_form_size(Form, Pos)
            end,
            case ((Op =:= bcond) orelse (Op =:= cbz) orelse (Op =:= cbnz)) of
                true -> Lbl = al_nth(2, Form),
                Tbl = case is_number(Lbl) of
                    true -> Ltbl;
                    false -> FnGtbl
                end,
                Tgt = xa_be_a64_lookup_lbl(Lbl, Tbl, true),
                Delta = (Tgt - (Vbase + Pos)),
                case ((Delta < -1048576) orelse (Delta >= 1048576)) of
                    true ->
                        FarOp = case Op of
                            bcond -> 'bcond-far';
                            cbz -> 'cbz-far';
                            _ -> 'cbnz-far'
                        end,
                        xa_be_a64_fn_widen_bcond_loop(
                            al_cdr(Forms),
                            (Pos + Sz),
                            Vbase,
                            Ltbl,
                            FnGtbl,
                            true,
                            al_cons([FarOp, al_nth(1, Form), Lbl], Acc)
                        );
                    false ->
                        xa_be_a64_fn_widen_bcond_loop(
                            al_cdr(Forms),
                            (Pos + Sz),
                            Vbase,
                            Ltbl,
                            FnGtbl,
                            Changed,
                            al_cons(Form, Acc)
                        )
                end;
                false -> case ((Op =:= tbz) orelse (Op =:= tbnz)) of
                    true -> Lbl_1 = al_nth(3, Form),
                    Tbl_1 = case is_number(Lbl_1) of
                        true -> Ltbl;
                        false -> FnGtbl
                    end,
                    Tgt_1 = xa_be_a64_lookup_lbl(Lbl_1, Tbl_1, true),
                    Delta_1 = (Tgt_1 - (Vbase + Pos)),
                    case ((Delta_1 < -32768) orelse (Delta_1 >= 32768)) of
                        true ->
                            FarOp_1 = case (Op =:= tbz) of
                                true -> 'tbz-far';
                                false -> 'tbnz-far'
                            end,
                            xa_be_a64_fn_widen_bcond_loop(
                                al_cdr(Forms),
                                (Pos + Sz),
                                Vbase,
                                Ltbl,
                                FnGtbl,
                                true,
                                al_cons([FarOp_1, al_nth(1, Form), al_nth(2, Form), Lbl_1], Acc)
                            );
                        false ->
                            xa_be_a64_fn_widen_bcond_loop(
                                al_cdr(Forms),
                                (Pos + Sz),
                                Vbase,
                                Ltbl,
                                FnGtbl,
                                Changed,
                                al_cons(Form, Acc)
                            )
                    end;
                    false -> xa_be_a64_fn_widen_bcond_loop(
                        al_cdr(Forms),
                        (Pos + Sz),
                        Vbase,
                        Ltbl,
                        FnGtbl,
                        Changed,
                        al_cons(Form, Acc)
                    )
                end
            end
    end.

%% Run per-function layout + branch-widening fixpoint using split local/global label tables.
xa_be_a64_fn_layout_fixpoint(Forms, StartPos, Vbase, Gtbl, Sdefs) ->
    Lay = xa_be_a64_fn_layout_loop(Forms, StartPos, Vbase, nil, #{}, Gtbl, Sdefs),
    EndPos = al_nth(0, Lay),
    Ltbl = al_nth(1, Lay),
    FnGtbl = al_nth(2, Lay),
    Sdefs1 = al_nth(3, Lay),
    Span = (EndPos - StartPos),
    case (Span < 32768) of
        true -> [EndPos, Ltbl, FnGtbl, Sdefs1, Forms];
        false -> case ((Span < 1048576) andalso
            (not al_truthy(xa_be_a64_fn_has_oob_tbz_p(Forms, StartPos, Vbase, Ltbl, FnGtbl)))) of
            true -> [EndPos, Ltbl, FnGtbl, Sdefs1, Forms];
            false -> Wr = xa_be_a64_fn_widen_bcond_loop(Forms, StartPos, Vbase, Ltbl, FnGtbl, nil, nil),
            case al_truthy(al_car(Wr)) of
                true -> xa_be_a64_fn_layout_fixpoint(al_cdr(Wr), StartPos, Vbase, Gtbl, Sdefs);
                false -> [EndPos, Ltbl, FnGtbl, Sdefs1, Forms]
            end
        end
    end.

%% Encode a `B`/`BL` immediately when its target is already known, else emit a placeholder + `'b26` relocation.
xa_be_a64_fn_enc_rel_br(Base, Lbl, PcVaddr, Ltbl, Gtbl, Widx, Acc, Rels) ->
    IsNum = is_number(Lbl),
    Tbl = case al_truthy(IsNum) of
        true -> Ltbl;
        false -> Gtbl
    end,
    case (al_truthy(IsNum) orelse maps:is_key(Lbl, Tbl)) of
        true ->
            W = xa_be_a64_branch_word(Base, Lbl, PcVaddr, Tbl),
            al_cons(al_cons(xa_pk_u32(W), Acc), Rels);
        false -> [al_cons(xa_pk_u32(0), Acc) | al_cons([b26, Widx, Lbl, Base], Rels)]
    end.

%% Encode a 2-word far conditional branch (`b.!cc +8; b lbl` or `b lbl; nop`) into `(acc . rels)`.
% local
xa_be_a64_fn_enc_bcond_far(Cc, Lbl, Pos, Fenv, Widx, Acc, Rels) ->
    case (xa_be_a64_cc_code(Cc) >= 14) of
        true ->
            Pr = xa_be_a64_fn_enc_rel_br(
                335544320,
                Lbl,
                al_wrap((al_at(Fenv, 0) + Pos)),
                al_at(Fenv, 1),
                al_at(Fenv, 2),
                Widx,
                Acc,
                Rels
            ),
            al_cons(al_cons(xa_pk_u32(3573751839), al_car(Pr)), al_cdr(Pr));
        false ->
            Inv = xa_be_a64_cc_code(xa_be_a64_invert_cc(Cc)),
            W0 = xa_be_a64_u32((1409286144 bor (al_wrap((2 bsl 5)) bor Inv))),
            xa_be_a64_fn_enc_rel_br(
                335544320,
                Lbl,
                al_wrap((al_wrap((al_at(Fenv, 0) + Pos)) + 4)),
                al_at(Fenv, 1),
                al_at(Fenv, 2),
                al_wrap((Widx + 1)),
                al_cons(xa_pk_u32(W0), Acc),
                Rels
            )
    end.

%% Encode `bcond` in streaming assembly, reusing a reachable in-chunk target/veneer (4B) or widening (8B + recording veneer).
%% Returns `(list next-pos acc rels next-widx ven-gtbl)`.
% local
xa_be_a64_fn_enc_bcond_ext(Form, Pos, Fenv, Acc, Rels, Widx, VenGtbl) ->
    Cc = al_car(al_cdr(Form)),
    Lbl = al_nth(2, Form),
    Vbase = al_at(Fenv, 0),
    FnStr = al_at(Fenv, 3),
    case ((not (FnStr =:= nil orelse FnStr =:= [])) andalso
        is_list(Lbl) andalso
        (not maps:is_key(Lbl, FnStr))) of
        true ->
            GtblIn = al_at(Fenv, 5),
            Stgt = case (xa_be_a64_cc_code(Cc) < 14) of
                true -> xa_be_a64_ext_br_short_tgt(Lbl, al_at(Fenv, 4), GtblIn);
                false -> nil
            end,
            case (not (Stgt =:= nil orelse Stgt =:= [])) of
                true ->
                    W = xa_be_a64_inst_word([bcond, Cc, Stgt], al_wrap((Vbase + Pos)), GtblIn),
                    [al_wrap((Pos + 4)), al_cons(xa_pk_u32(W), Acc), Rels, al_wrap((Widx + 1)), VenGtbl];
                false ->
                    Pr = xa_be_a64_fn_enc_bcond_far(Cc, Lbl, Pos, Fenv, Widx, Acc, Rels),
                    Vg1 = case (xa_be_a64_cc_code(Cc) < 14) of
                        true -> al_put(VenGtbl, (".L_a64ven_" ++ Lbl), al_cons(al_wrap((Vbase + al_wrap((Pos + 4)))), true));
                        false -> VenGtbl
                    end,
                    [al_wrap((Pos + 8)), al_car(Pr), al_cdr(Pr), al_wrap((Widx + 2)), Vg1]
            end;
        false ->
            Tbl = case is_number(Lbl) of
                true -> al_at(Fenv, 1);
                false -> al_at(Fenv, 2)
            end,
            W_1 = xa_be_a64_inst_word(Form, al_wrap((Vbase + Pos)), Tbl),
            [al_wrap((Pos + 4)), al_cons(xa_pk_u32(W_1), Acc), Rels, al_wrap((Widx + 1)), VenGtbl]
    end.

%% Encode `cbz`/`cbnz` in streaming assembly, reusing a reachable in-chunk target/veneer (4B) or widening (8B + recording veneer).
%% Returns `(list next-pos acc rels next-widx ven-gtbl)`.
% local
xa_be_a64_fn_enc_cbz_ext(Form, Pos, Fenv, Acc, Rels, Widx, VenGtbl) ->
    Op = al_car(Form),
    Lbl = al_nth(2, Form),
    Vbase = al_at(Fenv, 0),
    FnStr = al_at(Fenv, 3),
    case ((not (FnStr =:= nil orelse FnStr =:= [])) andalso
        is_list(Lbl) andalso
        (not maps:is_key(Lbl, FnStr))) of
        true ->
            GtblIn = al_at(Fenv, 5),
            Stgt = xa_be_a64_ext_br_short_tgt(Lbl, al_at(Fenv, 4), GtblIn),
            case (not (Stgt =:= nil orelse Stgt =:= [])) of
                true ->
                    W = xa_be_a64_inst_word([Op, al_car(al_cdr(Form)), Stgt], al_wrap((Vbase + Pos)), GtblIn),
                    [al_wrap((Pos + 4)), al_cons(xa_pk_u32(W), Acc), Rels, al_wrap((Widx + 1)), VenGtbl];
                false ->
                    InvBase = case (Op =:= cbnz) of
                        true -> 3019898880;
                        false -> 3036676096
                    end,
                    R = xa_be_a64_chk_reg31(al_car(al_cdr(Form)), "cbz rt"),
                    W0 = xa_be_a64_u32((InvBase bor (al_wrap((2 bsl 5)) bor R))),
                    Pr = xa_be_a64_fn_enc_rel_br(
                        335544320,
                        Lbl,
                        al_wrap((al_wrap((Vbase + Pos)) + 4)),
                        al_at(Fenv, 1),
                        al_at(Fenv, 2),
                        al_wrap((Widx + 1)),
                        al_cons(xa_pk_u32(W0), Acc),
                        Rels
                    ),
                    Vg1 = al_put(VenGtbl, (".L_a64ven_" ++ Lbl), al_cons(al_wrap((Vbase + al_wrap((Pos + 4)))), true)),
                    [al_wrap((Pos + 8)), al_car(Pr), al_cdr(Pr), al_wrap((Widx + 2)), Vg1]
            end;
        false ->
            Tbl = case is_number(Lbl) of
                true -> al_at(Fenv, 1);
                false -> al_at(Fenv, 2)
            end,
            W_1 = xa_be_a64_inst_word(Form, al_wrap((Vbase + Pos)), Tbl),
            [al_wrap((Pos + 4)), al_cons(xa_pk_u32(W_1), Acc), Rels, al_wrap((Widx + 1)), VenGtbl]
    end.

%% Compact inner loop encoding one laid-out function into packed 32-bit instruction words plus deferred relocations and updated veneers.
% local
xa_be_a64_fn_encode_loop_env(Forms, Pos, Fenv, Acc, Rels, Widx, VenGtbl) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [Acc, Rels, Widx, VenGtbl];
        false ->
            Form = al_car(Forms),
            Op = al_car(Form),
            case Op of
                lbl -> xa_be_a64_fn_encode_loop_env(al_cdr(Forms), Pos, Fenv, Acc, Rels, Widx, VenGtbl);
                AlCase_1 when AlCase_1 =:= align8; AlCase_1 =:= align16; AlCase_1 =:= align32 -> Pad = xa_be_a64_align_pad(
                    Pos,
                    case (Op =:= align32) of
                        true -> 32;
                        false -> case (Op =:= align16) of
                            true -> 16;
                            false -> 8
                        end
                    end
                ),
                Nw = (Pad bsr 2),
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_wrap((Pos + Pad)),
                    Fenv,
                    xa_be_a64_push_nops_enc(Nw, Acc),
                    Rels,
                    al_wrap((Widx + Nw)),
                    VenGtbl
                );
                zeros -> Cnt = al_car(al_cdr(Form)),
                Nw_1 = case (Cnt > 0) of
                    true -> (xa_be_a64_align_up(Cnt, 4) bsr 2);
                    false -> 0
                end,
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_wrap((Pos + al_wrap((Nw_1 bsl 2)))),
                    Fenv,
                    xa_be_a64_push_nops_enc(Nw_1, Acc),
                    Rels,
                    al_wrap((Widx + Nw_1)),
                    VenGtbl
                );
                'adr-lbl' -> Albl = al_nth(2, Form),
                Arel = case is_number(Albl) of
                    true ->
                        [
                            'adrp2-off',
                            Widx,
                            (xa_be_a64_lookup_lbl(Albl, al_at(Fenv, 1), nil) - al_at(Fenv, 0)),
                            al_car(al_cdr(Form))
                        ];
                    false -> [adrp2, Widx, Albl, al_car(al_cdr(Form))]
                end,
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_wrap((Pos + 8)),
                    Fenv,
                    [xa_pk_u32(0) | al_cons(xa_pk_u32(0), Acc)],
                    al_cons(Arel, Rels),
                    al_wrap((Widx + 2)),
                    VenGtbl
                );
                'adr-lbl-add' -> Albl_1 = al_nth(2, Form),
                Extra = al_cons(al_car(al_cdr(Form)), al_nth(3, Form)),
                Arel_1 = case is_number(Albl_1) of
                    true -> ['adrp2-add-off', Widx, (xa_be_a64_lookup_lbl(Albl_1, al_at(Fenv, 1), nil) - al_at(Fenv, 0)), Extra];
                    false -> ['adrp2-add', Widx, Albl_1, Extra]
                end,
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_wrap((Pos + 8)),
                    Fenv,
                    [xa_pk_u32(0) | al_cons(xa_pk_u32(0), Acc)],
                    al_cons(Arel_1, Rels),
                    al_wrap((Widx + 2)),
                    VenGtbl
                );
                'adr-ldr-x' -> Albl_2 = al_nth(2, Form),
                Arel_2 = case is_number(Albl_2) of
                    true ->
                        [
                            'adrp2-ldr-off',
                            Widx,
                            (xa_be_a64_lookup_lbl(Albl_2, al_at(Fenv, 1), nil) - al_at(Fenv, 0)),
                            al_car(al_cdr(Form))
                        ];
                    false -> ['adrp2-ldr', Widx, Albl_2, al_car(al_cdr(Form))]
                end,
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_wrap((Pos + 8)),
                    Fenv,
                    [xa_pk_u32(0) | al_cons(xa_pk_u32(0), Acc)],
                    al_cons(Arel_2, Rels),
                    al_wrap((Widx + 2)),
                    VenGtbl
                );
                'adr-str-x' -> Albl_3 = al_nth(3, Form),
                Extra_1 = al_cons(al_car(al_cdr(Form)), al_nth(2, Form)),
                Arel_3 = case is_number(Albl_3) of
                    true ->
                        [
                            'adrp2-str-off',
                            Widx,
                            (xa_be_a64_lookup_lbl(Albl_3, al_at(Fenv, 1), nil) - al_at(Fenv, 0)),
                            Extra_1
                        ];
                    false -> ['adrp2-str', Widx, Albl_3, Extra_1]
                end,
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_wrap((Pos + 8)),
                    Fenv,
                    [xa_pk_u32(0) | al_cons(xa_pk_u32(0), Acc)],
                    al_cons(Arel_3, Rels),
                    al_wrap((Widx + 2)),
                    VenGtbl
                );
                'qs-chk' -> WStp = xa_pk_u32(xa_be_a64_inst_word(['stp-pre', 29, 30, 31, -2], 0, nil)),
                WLdp = xa_pk_u32(xa_be_a64_inst_word(['ldp-post', 29, 30, 31, 2], 0, nil)),
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_wrap((Pos + 12)),
                    Fenv,
                    [WLdp | [xa_pk_u32(0) | al_cons(WStp, Acc)]],
                    al_cons(['qs-chk', Widx, al_car(al_cdr(Form)), nil], Rels),
                    al_wrap((Widx + 3)),
                    VenGtbl
                );
                'bcond-far' -> Pr = xa_be_a64_fn_enc_bcond_far(al_car(al_cdr(Form)), al_nth(2, Form), Pos, Fenv, Widx, Acc, Rels),
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_wrap((Pos + 8)),
                    Fenv,
                    al_car(Pr),
                    al_cdr(Pr),
                    al_wrap((Widx + 2)),
                    VenGtbl
                );
                AlCase_2 when AlCase_2 =:= 'cbz-far'; AlCase_2 =:= 'cbnz-far' -> InvBase = case (Op =:= 'cbnz-far') of
                    true -> 3019898880;
                    false -> 3036676096
                end,
                R = xa_be_a64_chk_reg31(al_car(al_cdr(Form)), "cbz rt"),
                W0 = xa_be_a64_u32((InvBase bor (al_wrap((2 bsl 5)) bor R))),
                Pr_1 = xa_be_a64_fn_enc_rel_br(
                    335544320,
                    al_nth(2, Form),
                    al_wrap((al_wrap((al_at(Fenv, 0) + Pos)) + 4)),
                    al_at(Fenv, 1),
                    al_at(Fenv, 2),
                    al_wrap((Widx + 1)),
                    al_cons(xa_pk_u32(W0), Acc),
                    Rels
                ),
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_wrap((Pos + 8)),
                    Fenv,
                    al_car(Pr_1),
                    al_cdr(Pr_1),
                    al_wrap((Widx + 2)),
                    VenGtbl
                );
                AlCase_3 when AlCase_3 =:= 'tbz-far'; AlCase_3 =:= 'tbnz-far' -> InvBase_1 = case (Op =:= 'tbnz-far') of
                    true -> 905969664;
                    false -> 922746880
                end,
                B = xa_be_a64_chk_u(al_nth(2, Form), 63, "tbz bit"),
                B5 = (B bsr 5),
                B40 = (B band 31),
                R_1 = xa_be_a64_chk_reg31(al_car(al_cdr(Form)), "tbz rt"),
                W0_1 = xa_be_a64_u32((InvBase_1 bor (al_wrap((B5 bsl 31)) bor (al_wrap((B40 bsl 19)) bor (al_wrap((2 bsl 5)) bor R_1))))),
                Pr_2 = xa_be_a64_fn_enc_rel_br(
                    335544320,
                    al_nth(3, Form),
                    al_wrap((al_wrap((al_at(Fenv, 0) + Pos)) + 4)),
                    al_at(Fenv, 1),
                    al_at(Fenv, 2),
                    al_wrap((Widx + 1)),
                    al_cons(xa_pk_u32(W0_1), Acc),
                    Rels
                ),
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_wrap((Pos + 8)),
                    Fenv,
                    al_car(Pr_2),
                    al_cdr(Pr_2),
                    al_wrap((Widx + 2)),
                    VenGtbl
                );
                AlCase_4 when AlCase_4 =:= b; AlCase_4 =:= bl -> Base = case (Op =:= b) of
                    true -> 335544320;
                    false -> 2483027968
                end,
                Pr_3 = xa_be_a64_fn_enc_rel_br(
                    Base,
                    al_car(al_cdr(Form)),
                    al_wrap((al_at(Fenv, 0) + Pos)),
                    al_at(Fenv, 1),
                    al_at(Fenv, 2),
                    Widx,
                    Acc,
                    Rels
                ),
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_wrap((Pos + 4)),
                    Fenv,
                    al_car(Pr_3),
                    al_cdr(Pr_3),
                    al_wrap((Widx + 1)),
                    VenGtbl
                );
                bcond -> Er = xa_be_a64_fn_enc_bcond_ext(Form, Pos, Fenv, Acc, Rels, Widx, VenGtbl),
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_nth(0, Er),
                    Fenv,
                    al_nth(1, Er),
                    al_nth(2, Er),
                    al_nth(3, Er),
                    al_nth(4, Er)
                );
                AlCase_5 when AlCase_5 =:= cbz; AlCase_5 =:= cbnz -> Er_1 = xa_be_a64_fn_enc_cbz_ext(Form, Pos, Fenv, Acc, Rels, Widx, VenGtbl),
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_nth(0, Er_1),
                    Fenv,
                    al_nth(1, Er_1),
                    al_nth(2, Er_1),
                    al_nth(3, Er_1),
                    al_nth(4, Er_1)
                );
                AlCase_6 when AlCase_6 =:= tbz; AlCase_6 =:= tbnz -> Lbl = al_nth(3, Form),
                case ((not al_null(al_at(Fenv, 3))) andalso
                    is_list(Lbl) andalso
                    (not maps:is_key(Lbl, al_at(Fenv, 3)))) of
                    true ->
                        InvBase_2 = case (Op =:= tbnz) of
                            true -> 905969664;
                            false -> 922746880
                        end,
                        B_1 = xa_be_a64_chk_u(al_nth(2, Form), 63, "tbz bit"),
                        B5_1 = (B_1 bsr 5),
                        B40_1 = (B_1 band 31),
                        R_2 = xa_be_a64_chk_reg31(al_car(al_cdr(Form)), "tbz rt"),
                        W0_2 = xa_be_a64_u32((InvBase_2 bor (al_wrap((B5_1 bsl 31)) bor (al_wrap((B40_1 bsl 19)) bor (al_wrap((2 bsl 5)) bor R_2))))),
                        Pr_4 = xa_be_a64_fn_enc_rel_br(
                            335544320,
                            Lbl,
                            al_wrap((al_wrap((al_at(Fenv, 0) + Pos)) + 4)),
                            al_at(Fenv, 1),
                            al_at(Fenv, 2),
                            al_wrap((Widx + 1)),
                            al_cons(xa_pk_u32(W0_2), Acc),
                            Rels
                        ),
                        xa_be_a64_fn_encode_loop_env(
                            al_cdr(Forms),
                            al_wrap((Pos + 8)),
                            Fenv,
                            al_car(Pr_4),
                            al_cdr(Pr_4),
                            al_wrap((Widx + 2)),
                            VenGtbl
                        );
                    false ->
                        Tbl = case is_number(Lbl) of
                            true -> al_at(Fenv, 1);
                            false -> al_at(Fenv, 2)
                        end,
                        W = xa_be_a64_inst_word(Form, al_wrap((al_at(Fenv, 0) + Pos)), Tbl),
                        xa_be_a64_fn_encode_loop_env(
                            al_cdr(Forms),
                            al_wrap((Pos + 4)),
                            Fenv,
                            al_cons(xa_pk_u32(W), Acc),
                            Rels,
                            al_wrap((Widx + 1)),
                            VenGtbl
                        )
                end;
                _ -> W_1 = xa_be_a64_inst_word(Form, al_wrap((al_at(Fenv, 0) + Pos)), nil),
                xa_be_a64_fn_encode_loop_env(
                    al_cdr(Forms),
                    al_wrap((Pos + 4)),
                    Fenv,
                    al_cons(xa_pk_u32(W_1), Acc),
                    Rels,
                    al_wrap((Widx + 1)),
                    VenGtbl
                )
            end
    end.

%% Encode one laid-out function into packed 32-bit instruction words plus deferred `'b26`/`'adrp2` relocations,
%% reusing in-chunk veneers for external `bcond`/`cbz`/`cbnz` when `fn-str-lbls` is non-nil.
% local
xa_be_a64_fn_encode_loop_ext(Forms, Pos, Vbase, Ltbl, Gtbl, FnStrLbls, FnVaddr, GtblIn, Acc, Rels, Widx) ->
    xa_be_a64_fn_encode_loop_env(
        Forms,
        Pos,
        al_vec([Vbase, Ltbl, Gtbl, FnStrLbls, FnVaddr, GtblIn]),
        Acc,
        Rels,
        Widx,
        Gtbl
    ).

%% Encode one laid-out function into packed 32-bit instruction words plus deferred `'b26`/`'adrp2` relocations.
xa_be_a64_fn_encode_loop(Forms, Pos, Vbase, Ltbl, Gtbl, Acc, Rels, Widx) ->
    R = xa_be_a64_fn_encode_loop_ext(Forms, Pos, Vbase, Ltbl, Gtbl, nil, 0, nil, Acc, Rels, Widx),
    [al_nth(0, R), al_nth(1, R), al_nth(2, R)].

%% Insert `(qs-chk lbl)` before every `(adr-ldr-x reg lbl)` targeting an exact static quote label in `qsl`;
%% fail closed if any other non-label instruction references a label in `qsl`.
% local
xa_be_a64_qs_guard_lbls_loop(Forms, Qsl, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= 'adr-ldr-x') andalso
                al_truthy(xa_air_dual_str_mem_p(al_nth(2, F), Qsl))) of
                true -> xa_be_a64_qs_guard_lbls_loop(al_cdr(Forms), Qsl, [F | al_cons(['qs-chk', al_nth(2, F)], Acc)]);
                false -> case ((is_list(F) andalso F =/= []) andalso
                    (not (al_car(F) =:= lbl)) andalso
                    al_truthy(xa_qs_ins_has_p(al_cdr(F), Qsl))) of
                    true -> error(("xa-be-a64-qs-guard-fn-ir: unguarded static quote op: " ++ al_str(al_car(F))));
                    false -> xa_be_a64_qs_guard_lbls_loop(al_cdr(Forms), Qsl, al_cons(F, Acc))
                end
            end
    end.

%% Guard static quote loads in one compiled function's IR using the exact static quote labels added between
%% `old-mod` and `new-mod` (`xa-qs-new-lbls`); returns `forms` unchanged when sandboxed or no static quotes exist.
xa_be_a64_qs_guard_fn_ir(Forms, NewMod, OldMod) ->
    case al_truthy(xa_cmod_sandbox_p(NewMod)) of
        true -> Forms;
        false ->
            Qsl = xa_qs_new_lbls(xa_cmod_xcmquos(NewMod), xa_cmod_xcmquos(OldMod), NewMod, nil),
            case (Qsl =:= nil orelse Qsl =:= []) of
                true -> Forms;
                false -> xa_be_a64_qs_guard_lbls_loop(Forms, Qsl, nil)
            end
    end.

%% Assemble one function's IR into a streaming chunk (in-chunk veneer reuse for <32 KiB spans, fixpoint fallback above).
xa_be_a64_stream_add_fn_ir(Forms, Vbase, Sst) ->
    Pos = al_nth(0, Sst),
    Gtbl = al_nth(1, Sst),
    Acc = al_nth(2, Sst),
    Rels = al_nth(3, Sst),
    Widx = al_nth(4, Sst),
    Sdefs = al_nth(5, Sst),
    FnVaddr = (Vbase + Pos),
    FnStrLbls = xa_be_a64_fn_collect_str_lbls(Forms, #{}),
    Lay0 = xa_be_a64_fn_layout_loop_ext(Forms, Pos, Vbase, nil, #{}, Gtbl, Sdefs, FnStrLbls, FnVaddr, Gtbl),
    EndPos0 = al_nth(0, Lay0),
    case ((EndPos0 - Pos) < 32768) of
        true ->
            Enc = xa_be_a64_fn_encode_loop_ext(
                Forms,
                Pos,
                Vbase,
                al_nth(1, Lay0),
                al_nth(2, Lay0),
                FnStrLbls,
                FnVaddr,
                Gtbl,
                Acc,
                Rels,
                Widx
            ),
            [EndPos0, al_nth(3, Enc), al_nth(0, Enc), al_nth(1, Enc), al_nth(2, Enc), al_nth(3, Lay0)];
        false ->
            Pforms = xa_be_a64_fn_widen_ext_br(Forms, FnStrLbls, nil),
            Lay = xa_be_a64_fn_layout_fixpoint(Pforms, Pos, Vbase, Gtbl, Sdefs),
            EndPos = al_nth(0, Lay),
            Ltbl = al_nth(1, Lay),
            Gtbl1 = al_nth(2, Lay),
            Sdefs1 = al_nth(3, Lay),
            Wforms = al_nth(4, Lay),
            Enc_1 = xa_be_a64_fn_encode_loop(Wforms, Pos, Vbase, Ltbl, Gtbl1, Acc, Rels, Widx),
            [EndPos, Gtbl1, al_nth(0, Enc_1), al_nth(1, Enc_1), al_nth(2, Enc_1), Sdefs1]
    end.

%% Pad a streaming code chunk to 32-byte alignment with NOPs and pack its words into an `i64-vec`.
xa_be_a64_stream_finish_chunk(Sst) ->
    Cpos0 = al_nth(0, Sst),
    Acc0 = al_nth(2, Sst),
    Cpad = xa_be_a64_align_pad(Cpos0, 32),
    Nw = al_div(Cpad, 4),
    Cpos = (Cpos0 + Cpad),
    Acc1 = xa_be_a64_push_nops_enc(Nw, Acc0),
    Pvec = al_vec(lists:reverse(Acc1)),
    Rels = lists:reverse(al_nth(3, Sst)),
    Sdefs = lists:reverse(al_nth(5, Sst)),
    [Cpos, Pvec, Rels, Sdefs].

%% Shift a chunk's relative string label offsets by its final virtual base address into the global symbol table.
xa_be_a64_shift_sdefs(Sdefs, Cvbase, Gtbl) ->
    case (Sdefs =:= nil orelse Sdefs =:= []) of
        true -> Gtbl;
        false ->
            Ent = al_car(Sdefs),
            Nm = al_car(Ent),
            Vaddr = (Cvbase + al_cdr(Ent)),
            case maps:is_key(Nm, Gtbl) of
                true -> error(("Duplicate AArch64 label: " ++ al_str(Nm)));
                false -> xa_be_a64_shift_sdefs(al_cdr(Sdefs), Cvbase, al_put(Gtbl, Nm, al_cons(Vaddr, true)))
            end
    end.

%% Place all parallel-compiled packed code chunks contiguously starting at `code-off` and build the global symbol table.
xa_be_a64_shift_chunks_loop(Chunks, Pos, Vbase, Gtbl, RevPlaced) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> [Pos, Gtbl, lists:reverse(RevPlaced)];
        false ->
            Ch = al_car(Chunks),
            Cpos = al_nth(0, Ch),
            Pvec = al_nth(1, Ch),
            Rels = al_nth(2, Ch),
            Sdefs = al_nth(3, Ch),
            Cvbase = (Vbase + Pos),
            Gtbl1 = xa_be_a64_shift_sdefs(Sdefs, Cvbase, Gtbl),
            xa_be_a64_shift_chunks_loop(
                al_cdr(Chunks),
                (Pos + Cpos),
                Vbase,
                Gtbl1,
                al_cons([Pvec, Rels, Cvbase], RevPlaced)
            )
    end.

%% Fail closed when a `'qs-chk` guard relocation was not immediately paired with its static quote load.
% local
xa_be_a64_qs_chk_unpaired(PrevQs) ->
    case (not (PrevQs =:= nil orelse PrevQs =:= [])) of
        true -> error(("xa-be-a64-resolve-rels: unpaired qs-chk guard for: " ++ al_str(al_cdr(PrevQs))));
        false -> nil
    end.

%% Resolve a chunk's `'b26`, `'qs-chk`, `'adrp2`, and `'adrp2-off` relocations into `(word-idx, patched-u32)` pairs.
%% Fails closed if a `'qs-chk` targets a non-static quote or is unpaired, or if any static quote ref is unguarded.
xa_be_a64_resolve_rels_loop(Rels, Cvbase, Tbl3, QsSet, PrevQs, Racc) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true ->
            _U = xa_be_a64_qs_chk_unpaired(PrevQs),
            al_vec(lists:reverse(Racc));
        false ->
            Rel = al_car(Rels),
            Kind = al_nth(0, Rel),
            Widx = al_nth(1, Rel),
            Lbl = al_nth(2, Rel),
            Extra = al_nth(3, Rel),
            Pc = (Cvbase + al_wrap((Widx * 4))),
            case (Kind =:= 'qs-chk') of
                true -> _U_1 = xa_be_a64_qs_chk_unpaired(PrevQs),
                _Q = case maps:is_key(Lbl, QsSet) of
                    true -> nil;
                    false -> error(("xa-be-a64-resolve-rels: unexpected qs-chk for non-static quote: " ++ al_str(Lbl)))
                end,
                Tgt = xa_be_a64_lookup_lbl("xa_qs_chk", Tbl3, true),
                W = xa_be_a64_branch_delta_word(2483027968, (Tgt - (Pc + 4)), "xa_qs_chk"),
                xa_be_a64_resolve_rels_loop(
                    al_cdr(Rels),
                    Cvbase,
                    Tbl3,
                    QsSet,
                    al_cons(Widx, Lbl),
                    [xa_pk_u32(W) | al_cons(al_wrap((Widx + 1)), Racc)]
                );
                false -> case (Kind =:= 'adrp2-ldr') of
                    true -> _G = case maps:is_key(Lbl, QsSet) of
                        true ->
                            case ((not (PrevQs =:= nil orelse PrevQs =:= [])) andalso
                                (al_wrap((al_car(PrevQs) + 3)) =:= Widx) andalso
                                (al_cdr(PrevQs) =:= Lbl)) of
                                true -> nil;
                                false -> error(("xa-be-a64-resolve-rels: unguarded static quote load: " ++ al_str(Lbl)))
                            end;
                        false -> xa_be_a64_qs_chk_unpaired(PrevQs)
                    end,
                    Ws = xa_be_a64_adrp_ldr_words(Extra, Lbl, Pc, Tbl3),
                    xa_be_a64_resolve_rels_loop(
                        al_cdr(Rels),
                        Cvbase,
                        Tbl3,
                        QsSet,
                        nil,
                        [xa_pk_u32(al_cdr(Ws)) | [al_wrap((Widx + 1)) | [xa_pk_u32(al_car(Ws)) | al_cons(Widx, Racc)]]]
                    );
                    false -> _U_2 = xa_be_a64_qs_chk_unpaired(PrevQs),
                    case (Kind =:= b26) of
                        true -> Tgt_1 = xa_be_a64_lookup_lbl(Lbl, Tbl3, true),
                        W_1 = xa_be_a64_branch_delta_word(Extra, (Tgt_1 - Pc), Lbl),
                        xa_be_a64_resolve_rels_loop(
                            al_cdr(Rels),
                            Cvbase,
                            Tbl3,
                            QsSet,
                            nil,
                            [xa_pk_u32(W_1) | al_cons(Widx, Racc)]
                        );
                        false -> case (Kind =:= 'adrp2-off') of
                            true -> Ws_1 = xa_be_a64_adrp_words_addr(Extra, (Cvbase + Lbl), Pc),
                            xa_be_a64_resolve_rels_loop(
                                al_cdr(Rels),
                                Cvbase,
                                Tbl3,
                                QsSet,
                                nil,
                                [xa_pk_u32(al_cdr(Ws_1)) | [al_wrap((Widx + 1)) | [xa_pk_u32(al_car(Ws_1)) | al_cons(Widx, Racc)]]]
                            );
                            false -> case (Kind =:= 'adrp2-add') of
                                true -> _Q_1 = case maps:is_key(Lbl, QsSet) of
                                    true -> error(("xa-be-a64-resolve-rels: unguarded static quote ref: " ++ al_str(Lbl)));
                                    false -> nil
                                end,
                                Ws_2 = xa_be_a64_adrp_add_words(al_car(Extra), Lbl, al_cdr(Extra), Pc, Tbl3),
                                xa_be_a64_resolve_rels_loop(
                                    al_cdr(Rels),
                                    Cvbase,
                                    Tbl3,
                                    QsSet,
                                    nil,
                                    [xa_pk_u32(al_cdr(Ws_2)) | [al_wrap((Widx + 1)) | [xa_pk_u32(al_car(Ws_2)) | al_cons(Widx, Racc)]]]
                                );
                                false -> case (Kind =:= 'adrp2-add-off') of
                                    true -> Ws_3 = xa_be_a64_adrp_add_words_addr(al_car(Extra), (Cvbase + Lbl), al_cdr(Extra), Pc),
                                    xa_be_a64_resolve_rels_loop(
                                        al_cdr(Rels),
                                        Cvbase,
                                        Tbl3,
                                        QsSet,
                                        nil,
                                        [xa_pk_u32(al_cdr(Ws_3)) | [al_wrap((Widx + 1)) | [xa_pk_u32(al_car(Ws_3)) | al_cons(Widx, Racc)]]]
                                    );
                                    false -> case (Kind =:= 'adrp2-ldr-off') of
                                        true -> Ws_4 = xa_be_a64_adrp_ldr_words_addr(Extra, (Cvbase + Lbl), Pc),
                                        xa_be_a64_resolve_rels_loop(
                                            al_cdr(Rels),
                                            Cvbase,
                                            Tbl3,
                                            QsSet,
                                            nil,
                                            [xa_pk_u32(al_cdr(Ws_4)) | [al_wrap((Widx + 1)) | [xa_pk_u32(al_car(Ws_4)) | al_cons(Widx, Racc)]]]
                                        );
                                        false -> case (Kind =:= 'adrp2-str') of
                                            true -> _Q_2 = case maps:is_key(Lbl, QsSet) of
                                                true -> error(("xa-be-a64-resolve-rels: unguarded static quote ref: " ++ al_str(Lbl)));
                                                false -> nil
                                            end,
                                            Ws_5 = xa_be_a64_adrp_str_words(al_car(Extra), al_cdr(Extra), Lbl, Pc, Tbl3),
                                            xa_be_a64_resolve_rels_loop(
                                                al_cdr(Rels),
                                                Cvbase,
                                                Tbl3,
                                                QsSet,
                                                nil,
                                                [xa_pk_u32(al_cdr(Ws_5)) | [al_wrap((Widx + 1)) | [xa_pk_u32(al_car(Ws_5)) | al_cons(Widx, Racc)]]]
                                            );
                                            false -> case (Kind =:= 'adrp2-str-off') of
                                                true -> Ws_6 = xa_be_a64_adrp_str_words_addr(al_car(Extra), al_cdr(Extra), (Cvbase + Lbl), Pc),
                                                xa_be_a64_resolve_rels_loop(
                                                    al_cdr(Rels),
                                                    Cvbase,
                                                    Tbl3,
                                                    QsSet,
                                                    nil,
                                                    [xa_pk_u32(al_cdr(Ws_6)) | [al_wrap((Widx + 1)) | [xa_pk_u32(al_car(Ws_6)) | al_cons(Widx, Racc)]]]
                                                );
                                                false -> _Q_3 = case maps:is_key(Lbl, QsSet) of
                                                    true -> error(("xa-be-a64-resolve-rels: unguarded static quote ref: " ++ al_str(Lbl)));
                                                    false -> nil
                                                end,
                                                Ws_7 = xa_be_a64_adrp_words(Extra, Lbl, Pc, Tbl3),
                                                xa_be_a64_resolve_rels_loop(
                                                    al_cdr(Rels),
                                                    Cvbase,
                                                    Tbl3,
                                                    QsSet,
                                                    nil,
                                                    [xa_pk_u32(al_cdr(Ws_7)) | [al_wrap((Widx + 1)) | [xa_pk_u32(al_car(Ws_7)) | al_cons(Widx, Racc)]]]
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
    end.

%% Attach each placed code chunk's resolved relocation patch vector for streaming ELF emission (avoids cloning `tbl3`).
xa_be_a64_push_resolved_chunks(Placed, Tbl3, QsSet, Acc) ->
    case (Placed =:= nil orelse Placed =:= []) of
        true -> Acc;
        false ->
            Pl = al_car(Placed),
            Pvec = al_nth(0, Pl),
            Rels = al_nth(1, Pl),
            Cvbase = al_nth(2, Pl),
            Acc1 = case (al_len(Pvec) =:= 0) of
                true -> Acc;
                false -> al_cons(al_vec([Pvec, xa_be_a64_resolve_rels_loop(Rels, Cvbase, Tbl3, QsSet, nil, nil)]), Acc)
            end,
            xa_be_a64_push_resolved_chunks(al_cdr(Placed), Tbl3, QsSet, Acc1)
    end.

%% Bind zero-fill runtime buffer labels before resolving packed code and data relocations.
% local
xa_be_a64_bind_bss_labels(Labels, Base, Tbl) ->
    case (Labels =:= nil orelse Labels =:= []) of
        true -> Tbl;
        false ->
            Ent = al_car(Labels),
            xa_be_a64_bind_bss_labels(al_cdr(Labels), Base, al_put(Tbl, al_car(Ent), [(Base + al_cdr(Ent))]))
    end.

%% Link packed code with initialized data and an optional tail of zero-fill runtime buffers.
%% Keep `xa_bss_base` at the original caller-owned BSS, before the separately aligned runtime buffers.
% local
xa_be_a64_par_merge_packed_bss(CodeChunks, DataForms, BssSize, JitNoteP, RtBssSize, RtBssLabels) ->
    al_at(xa_be_a64_par_merge_packed_parts(CodeChunks, DataForms, BssSize, JitNoteP, RtBssSize, RtBssLabels), 0).

%% Linker body of `xa-be-a64-par-merge-packed-bss`: `#(elf labels code-end data-off data-size data-memsize
%% jit-note-p data-vaddr)`, elf being the packed `(total-bytes . chunks)` image; `-g` builds read the layout from it.
xa_be_a64_par_merge_packed_parts(CodeChunks, DataForms, BssSize, JitNoteP, RtBssSize, RtBssLabels) ->
    Vbase = 4194304,
    CodeOff = case al_truthy(JitNoteP) of
        true -> xa_elf_air_jit_code_off();
        false -> xa_elf_code_off()
    end,
    Sh = xa_be_a64_shift_chunks_loop(CodeChunks, CodeOff, Vbase, #{}, nil),
    CodeEnd = al_nth(0, Sh),
    Tbl1 = al_nth(1, Sh),
    Placed = al_nth(2, Sh),
    Dseg = xa_be_a64_data_seg_layout(CodeEnd, Vbase),
    DataOff = al_car(Dseg),
    DataVaddr = al_cdr(Dseg),
    Dlay = xa_be_a64_layout_loop(DataForms, 0, DataVaddr, nil, Tbl1),
    DataSz = al_car(Dlay),
    Tbl2 = al_cdr(Dlay),
    BssPad = xa_be_a64_align_pad(DataSz, 8),
    BssVaddr = ((DataVaddr + DataSz) + BssPad),
    BssEnd = ((DataSz + BssPad) + BssSize),
    RtBssOff = case (RtBssSize =:= 0) of
        true -> BssEnd;
        false -> xa_be_a64_align_up(BssEnd, 16)
    end,
    Tbl3 = xa_be_a64_bind_bss_labels(
        RtBssLabels,
        (DataVaddr + RtBssOff),
        al_put(Tbl2, "xa_bss_base", [BssVaddr])
    ),
    Entry = xa_be_a64_lookup_lbl("_start", Tbl3, true),
    Dmemsz = (RtBssOff + RtBssSize),
    R0 = xa_be_a64_push_ehdr(
        Entry,
        case al_truthy(JitNoteP) of
            true -> 3;
            false -> 2
        end,
        nil
    ),
    R1 = xa_be_a64_push_phdr(5, 0, Vbase, CodeEnd, CodeEnd, 65536, R0),
    R2 = xa_be_a64_push_phdr(6, DataOff, DataVaddr, DataSz, Dmemsz, 65536, R1),
    R2b = xa_push_zeros_raw(
        xa_elf_hdr_pad(
            CodeOff,
            case al_truthy(JitNoteP) of
                true -> 272;
                false -> 176
            end
        ),
        case al_truthy(JitNoteP) of
            true -> xa_push_air_jit_note_raw(Vbase, ("A64_AIR_" ++ "JIT_V01"), R2);
            false -> R2
        end
    ),
    QsSet = xa_be_a64_qs_roots_set(DataForms, nil, #{}),
    R3 = xa_be_a64_push_resolved_chunks(Placed, Tbl3, QsSet, R2b),
    Gap = (DataOff - CodeEnd),
    R4 = xa_push_zeros_raw(Gap, R3),
    R5 = xa_be_a64_encode_loop_ex(DataForms, 0, DataVaddr, Tbl3, nil, R4),
    TotBytes = (DataOff + DataSz),
    al_vec([
        al_cons(TotBytes, lists:reverse(R5)),
        Tbl3,
        CodeEnd,
        DataOff,
        DataSz,
        Dmemsz,
        JitNoteP,
        DataVaddr
    ]).

%% Split allowlisted zero-fill buffers (runtime tables and `xa_qs_cells`) out of both runtime and user data.
% local
xa_be_a64_link_split_data(RtData, UserData) ->
    Rs = xa_rt_bss_split(RtData, lbl, zeros),
    Us = xa_rt_bss_split(UserData, lbl, zeros),
    RSz = al_car(al_cdr(Rs)),
    USz = al_car(al_cdr(Us)),
    UBase = case (USz > 0) of
        true -> xa_be_a64_align_up(RSz, 16);
        false -> RSz
    end,
    BssLbls = case (USz > 0) of
        true -> xa_be_a64_qs_shift_bss_pairs(al_cdr(al_cdr(Us)), UBase, al_cdr(al_cdr(Rs)));
        false -> al_cdr(al_cdr(Rs))
    end,
    [xa_append_fast(al_car(Rs), al_car(Us)), al_wrap((UBase + USz)), BssLbls].

%% Link initialized runtime and user data, moving only allowlisted zero buffers into the RW segment's NOBITS tail.
xa_be_a64_link_runtime_packed(CodeChunks, RtData, UserData, JitNoteP) ->
    Sp = xa_be_a64_link_split_data(RtData, UserData),
    xa_be_a64_par_merge_packed_bss(CodeChunks, al_nth(0, Sp), 0, JitNoteP, al_nth(1, Sp), al_nth(2, Sp)).

%% `xa-be-a64-link-runtime-packed` returning the linker parts of `xa-be-a64-par-merge-packed-parts` (`-g` builds).
xa_be_a64_link_runtime_parts(CodeChunks, RtData, UserData, JitNoteP) ->
    Sp = xa_be_a64_link_split_data(RtData, UserData),
    xa_be_a64_par_merge_packed_parts(
        CodeChunks,
        al_nth(0, Sp),
        0,
        JitNoteP,
        al_nth(1, Sp),
        al_nth(2, Sp)
    ).

%% Count `(cons all-refs uncond-b-refs)` per label across an AArch64 IR list (including inline data label refs).
% local
xa_be_a64_rot_count_refs(Xs, AllM, BM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(AllM, BM);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Tgt = case Op of
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bl; AlCase_1 =:= 'u64-lbl'; AlCase_1 =:= addr -> al_car(al_cdr(Ins));
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far'; AlCase_2 =:= 'adr-lbl'; AlCase_2 =:= 'adr-lbl-add'; AlCase_2 =:= 'adr-ldr-x' -> al_nth(2, Ins);
                AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= 'tbz-far'; AlCase_3 =:= tbnz; AlCase_3 =:= 'tbnz-far'; AlCase_3 =:= 'adr-str-x' -> al_nth(3, Ins);
                _ -> nil
            end,
            xa_be_a64_rot_count_refs(
                al_cdr(Xs),
                case (Tgt =:= nil orelse Tgt =:= []) of
                    true -> AllM;
                    false ->
                        al_put(AllM, Tgt, al_wrap((case maps:is_key(Tgt, AllM) of
                    true -> maps:get(Tgt, AllM, nil);
                    false -> 0
                end + 1)))
                end,
                case ((Op =:= b) andalso (not (Tgt =:= nil orelse Tgt =:= []))) of
                    true ->
                        al_put(BM, Tgt, al_wrap((case maps:is_key(Tgt, BM) of
                    true -> maps:get(Tgt, BM, nil);
                    false -> 0
                end + 1)));
                    false -> BM
                end
            )
    end.

%% True when `ins` is a side-effect-free single-instruction flag setter safe to rotate to a loop back-edge.
% local
xa_be_a64_rot_cmp_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmp-i12'; AlCase_1 =:= 'cmn-i12'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'tst-bm0'; AlCase_1 =:= 'cmp-r-lsl'; AlCase_1 =:= 'cmp-r-lsr'; AlCase_1 =:= 'cmp-r-asr'; AlCase_1 =:= 'tst-r-lsl'; AlCase_1 =:= 'tst-r-lsr'; AlCase_1 =:= 'tst-r-asr' -> true;
        _ -> nil
    end.

%% True when `ins` is a single-instruction zero/bit conditional branch safe to rotate to a loop back-edge.
% local
xa_be_a64_rot_br1_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= tbz; AlCase_1 =:= tbnz -> true;
        _ -> nil
    end.

%% True when `op` is an unconditional terminator so the next `(lbl ...)` is NOT entered by fallthrough.
% local
xa_be_a64_rot_uncond_term_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= brk -> true;
        _ -> nil
    end.

%% True when `xs` contains `(b tgt)` later in the IR list (ensures `tgt` is a genuine loop back-edge).
% local
xa_be_a64_rot_has_b_after_p(Xs, Tgt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= b) andalso (al_car(al_cdr(al_car(Xs))) =:= Tgt)) of
            true -> true;
            false -> xa_be_a64_rot_has_b_after_p(al_cdr(Xs), Tgt)
        end
    end.

%% True when `lh` is a single-pred local loop header referenced solely by one unconditional `(b lh)` back-edge.
% local
xa_be_a64_rot_hdr_ok_p(Lh, AllRefs, BRefs) ->
    case al_truthy(xa_be_x64_peep_local_lbl_p(Lh)) of
        true ->
            (maps:is_key(Lh, AllRefs) andalso
                (maps:get(Lh, AllRefs, nil) =:= 1) andalso
                maps:is_key(Lh, BRefs) andalso
                (maps:get(Lh, BRefs, nil) =:= 1));
        false -> nil
    end.

%% Rotate single-pred top-tested loops into bottom-tested form: handles both `CMP + bcond` and 1-insn
%% `cbz`/`cbnz`/`tbz`/`tbnz` headers in shrink-wrapped `(b Lb) (lbl Lh) ... (lbl Lb)` and fallthrough forms.
% local
xa_be_a64_rot_collect(Xs, AllRefs, BRefs, RotM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), RotM);
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            case ((al_car(Ins) =:= b) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                (al_car(al_car(R1)) =:= lbl) andalso
                al_truthy(xa_be_a64_rot_hdr_ok_p(al_car(al_cdr(al_car(R1))), AllRefs, BRefs)) andalso
                al_pairp(al_cdr(R1)) andalso
                al_truthy(xa_be_a64_rot_cmp_p(al_car(al_cdr(R1)))) andalso
                al_pairp(al_cdr(al_cdr(R1))) andalso
                (al_car(al_nth(2, R1)) =:= bcond) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(R1)))) andalso
                (al_car(al_nth(3, R1)) =:= lbl) andalso
                (al_car(al_cdr(Ins)) =:= al_car(al_cdr(al_nth(3, R1)))) andalso
                (not (al_car(al_cdr(al_car(R1))) =:= al_car(al_cdr(Ins)))) andalso
                (not (al_car(al_cdr(al_car(R1))) =:= al_nth(2, al_nth(2, R1)))) andalso
                al_truthy(begin
                    Cc = al_nth(1, al_nth(2, R1)),
                    ((not (Cc =:= "al")) andalso (not (Cc =:= "nv")))
                end)) of
                true -> Lh = al_car(al_cdr(al_car(R1))),
                CmpIns = al_car(al_cdr(R1)),
                BrIns = al_nth(2, R1),
                Lb = al_car(al_cdr(Ins)),
                InvCc = xa_be_a64_invert_cc(al_nth(1, BrIns)),
                Lx = al_nth(2, BrIns),
                xa_be_a64_rot_collect(
                    al_cdr(al_cdr(al_cdr(R1))),
                    AllRefs,
                    BRefs,
                    al_put(RotM, Lh, [CmpIns, [bcond, InvCc, Lb], [b, Lx]]),
                    Acc
                );
                false -> case ((al_car(Ins) =:= b) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    (al_car(al_car(R1)) =:= lbl) andalso
                    al_truthy(xa_be_a64_rot_hdr_ok_p(al_car(al_cdr(al_car(R1))), AllRefs, BRefs)) andalso
                    al_pairp(al_cdr(R1)) andalso
                    al_truthy(xa_be_a64_rot_br1_p(al_car(al_cdr(R1)))) andalso
                    al_pairp(al_cdr(al_cdr(R1))) andalso
                    (al_car(al_nth(2, R1)) =:= lbl) andalso
                    (al_car(al_cdr(Ins)) =:= al_car(al_cdr(al_nth(2, R1)))) andalso
                    (not (al_car(al_cdr(al_car(R1))) =:= al_car(al_cdr(Ins)))) andalso
                    (not (al_car(al_cdr(al_car(R1))) =:= xa_be_a64_peep_br_tgt(al_car(al_cdr(R1))))) andalso
                    (not al_null(xa_be_a64_peep_invert_br(al_car(al_cdr(R1)), al_car(al_cdr(Ins)))))) of
                    true -> Lh_1 = al_car(al_cdr(al_car(R1))),
                    BrIns_1 = al_car(al_cdr(R1)),
                    Lb_1 = al_car(al_cdr(Ins)),
                    Inv = xa_be_a64_peep_invert_br(BrIns_1, Lb_1),
                    Lx_1 = xa_be_a64_peep_br_tgt(BrIns_1),
                    xa_be_a64_rot_collect(al_cdr(al_cdr(R1)), AllRefs, BRefs, al_put(RotM, Lh_1, [Inv, [b, Lx_1]]), Acc);
                    false -> case ((al_car(Ins) =:= lbl) andalso
                        (is_list(Acc) andalso Acc =/= []) andalso
                        (not al_truthy(xa_be_a64_rot_uncond_term_p(al_car(al_car(Acc))))) andalso
                        al_truthy(xa_be_a64_rot_hdr_ok_p(al_car(al_cdr(Ins)), AllRefs, BRefs)) andalso
                        (is_list(R1) andalso R1 =/= []) andalso
                        al_truthy(xa_be_a64_rot_cmp_p(al_car(R1))) andalso
                        al_pairp(al_cdr(R1)) andalso
                        (al_car(al_car(al_cdr(R1))) =:= bcond) andalso
                        al_truthy(begin
                            Cc_1 = al_nth(1, al_car(al_cdr(R1))),
                            Lh_2 = al_car(al_cdr(Ins)),
                            case (not (Cc_1 =:= "al")) of
                                true ->
                                    case (not (Cc_1 =:= "nv")) of
                                        true ->
                                            case (not (Lh_2 =:= al_nth(2, al_car(al_cdr(R1))))) of
                                                true ->
                                                    xa_be_a64_rot_has_b_after_p(al_cdr(al_cdr(R1)), Lh_2);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end)) of
                        true -> Lh_3 = al_car(al_cdr(Ins)),
                        CmpIns_1 = al_car(R1),
                        BrIns_2 = al_car(al_cdr(R1)),
                        InvCc_1 = xa_be_a64_invert_cc(al_nth(1, BrIns_2)),
                        Lx_2 = al_nth(2, BrIns_2),
                        xa_be_a64_rot_collect(
                            al_cdr(al_cdr(R1)),
                            AllRefs,
                            BRefs,
                            al_put(RotM, Lh_3, [CmpIns_1, [bcond, InvCc_1, Lh_3], [b, Lx_2]]),
                            [Ins | [BrIns_2 | al_cons(CmpIns_1, Acc)]]
                        );
                        false -> case ((al_car(Ins) =:= lbl) andalso
                            (is_list(Acc) andalso Acc =/= []) andalso
                            (not al_truthy(xa_be_a64_rot_uncond_term_p(al_car(al_car(Acc))))) andalso
                            al_truthy(xa_be_a64_rot_hdr_ok_p(al_car(al_cdr(Ins)), AllRefs, BRefs)) andalso
                            (is_list(R1) andalso R1 =/= []) andalso
                            al_truthy(xa_be_a64_rot_br1_p(al_car(R1))) andalso
                            al_truthy(begin
                                Lh_4 = al_car(al_cdr(Ins)),
                                BrIns_3 = al_car(R1),
                                case (not (Lh_4 =:= xa_be_a64_peep_br_tgt(BrIns_3))) of
                                    true ->
                                        case (not al_null(xa_be_a64_peep_invert_br(BrIns_3, Lh_4))) of
                                            true ->
                                                xa_be_a64_rot_has_b_after_p(al_cdr(R1), Lh_4);
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                            end)) of
                            true -> Lh_5 = al_car(al_cdr(Ins)),
                            BrIns_4 = al_car(R1),
                            Inv_1 = xa_be_a64_peep_invert_br(BrIns_4, Lh_5),
                            Lx_3 = xa_be_a64_peep_br_tgt(BrIns_4),
                            xa_be_a64_rot_collect(
                                al_cdr(R1),
                                AllRefs,
                                BRefs,
                                al_put(RotM, Lh_5, [Inv_1, [b, Lx_3]]),
                                [Ins | al_cons(BrIns_4, Acc)]
                            );
                            false -> xa_be_a64_rot_collect(R1, AllRefs, BRefs, RotM, al_cons(Ins, Acc))
                        end
                    end
                end
            end
    end.

%% Substitute rotated `(b Lh)` back-edges using `rot-m` from `xa-be-a64-rot-collect`.
% local
xa_be_a64_rot_apply(Xs, RotM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= b) andalso maps:is_key(al_car(al_cdr(Ins)), RotM)) of
                true -> xa_be_a64_rot_apply(al_cdr(Xs), RotM, xa_rev_prepend(maps:get(al_car(al_cdr(Ins)), RotM, nil), Acc));
                false -> xa_be_a64_rot_apply(al_cdr(Xs), RotM, al_cons(Ins, Acc))
            end
    end.

%% Rotate eligible single-pred top-tested loops in `ir` into bottom-tested form.
xa_be_a64_rot_run(Ir) ->
    Refs = xa_be_a64_rot_count_refs(Ir, #{}, #{}),
    Rc = xa_be_a64_rot_collect(Ir, al_car(Refs), al_cdr(Refs), #{}, nil),
    case (al_len(al_cdr(Rc)) =:= 0) of
        true -> Ir;
        false -> xa_be_a64_rot_apply(al_car(Rc), al_cdr(Rc), nil)
    end.

%% True when ARMv8 condition `cc` depends only on Z and/or N flags (exact for `tst` vs `and + cmp #0`).
xa_be_a64_pp_zn_cc_p(Cc) ->
    ((Cc =:= "eq") orelse
        (Cc =:= "e") orelse
        (Cc =:= "ne") orelse
        (Cc =:= "mi") orelse
        (Cc =:= "pl")).

%% Try folding `(and-bm/and-bm0/and-r d ...); (cmp-i d 0); <Z/N consumer>` using exact global liveness and `flag-m`.
xa_be_a64_pp_fold_and_cmp0(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP) ->
    case ((FlagM =:= nil orelse FlagM =:= []) orelse
        (not (is_list(R1) andalso R1 =/= [])) orelse
        (not al_pairp(al_cdr(R1))) orelse
        (not (al_car(al_car(R1)) =:= 'cmp-i')) orelse
        (not (al_nth(2, al_car(R1)) =:= 0))) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            D = al_nth(1, Ins),
            C0 = al_car(R1),
            Ins2 = al_car(al_cdr(R1)),
            Op2 = al_car(Ins2),
            Tail = al_cdr(al_cdr(R1)),
            case ((not is_number(D)) orelse
                (D >= 31) orelse
                (not (al_nth(1, C0) =:= D)) orelse
                (not al_truthy(xa_be_a64_pp_dead_after_p(D, al_cdr(R1), LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)))) of
                true -> nil;
                false ->
                    TstIns = case ((Op =:= 'and-bm') andalso (al_nth(2, Ins) < 31)) of
                        true -> ['tst-bm', al_nth(2, Ins), al_nth(3, Ins), al_nth(4, Ins)];
                        false -> case ((Op =:= 'and-bm0') andalso (al_nth(2, Ins) < 31)) of
                            true -> ['tst-bm0', al_nth(2, Ins), al_nth(3, Ins), al_nth(4, Ins)];
                            false -> case ((Op =:= 'and-r') andalso (al_nth(2, Ins) < 31) andalso (al_nth(3, Ins) < 31)) of
                                true -> ['tst-r', al_nth(2, Ins), al_nth(3, Ins)];
                                false -> nil
                            end
                        end
                    end,
                    case (TstIns =:= nil orelse TstIns =:= []) of
                        true -> nil;
                        false -> case ((Op2 =:= bcond) andalso
                            al_truthy(xa_be_a64_pp_zn_cc_p(al_nth(1, Ins2))) andalso
                            al_truthy(xa_be_a64_peep_flags_dead_both_p(Tail, al_nth(2, Ins2), FlagM))) of
                            true -> case ((Op =:= 'and-bm') andalso
                                (al_nth(4, Ins) =:= 0) andalso
                                ((al_nth(1, Ins2) =:= "eq") orelse (al_nth(1, Ins2) =:= "e") orelse (al_nth(1, Ins2) =:= "ne"))) of
                                true ->
                                    al_cons([
    case (al_nth(1, Ins2) =:= "ne") of
        true -> tbnz;
        false -> tbz
    end,
    al_nth(2, Ins),
    (al_wrap((64 - al_nth(3, Ins))) band 63),
    al_nth(2, Ins2)
], Tail);
                                false -> al_cons(TstIns, al_cdr(R1))
                            end;
                            false -> case (((Op2 =:= cset) orelse
                                    (Op2 =:= csel) orelse
                                    (Op2 =:= csinc) orelse
                                    (Op2 =:= csinv) orelse
                                    (Op2 =:= csneg)) andalso
                                al_truthy(xa_be_a64_pp_zn_cc_p(
                                    case (Op2 =:= cset) of
                                        true -> al_nth(2, Ins2);
                                        false -> al_nth(4, Ins2)
                                    end
                                )) andalso
                                al_truthy(xa_be_a64_peep_flags_dead_next_p(Tail, FlagM, 32))) of
                                true -> al_cons(TstIns, al_cdr(R1));
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% True when `ins` is a non-flag-touching op that neither reads nor writes GPR `r` (safe between chained `csel*` consumers).
% local
xa_be_a64_pp_chain_skip_p(Ins, R) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i' -> ((not (al_nth(1, Ins) =:= R)) andalso (not (al_nth(2, Ins) =:= R)));
        AlCase_2 when AlCase_2 =:= 'ldur-d'; AlCase_2 =:= 'ldr-d' -> (not (al_nth(2, Ins) =:= R));
        AlCase_3 when AlCase_3 =:= movz; AlCase_3 =:= movk -> (not (al_nth(1, Ins) =:= R));
        _ -> nil
    end.

%% Walk a chain of 1..6 `csel`/`csinc`/`csinv`/`csneg` consumers (with optional non-flag loads/movs) of `(cset r cc); (cmp-i r 0)`.
%% Returns `(cons rewritten-insns-list rest-tail)` when `r` and NZCV both die cleanly at the end of the chain, else nil.
% local
xa_be_a64_pp_cset_chain_loop(Xs, R, Cc, RKilled, Matched, Out, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false -> Ins = al_car(Xs),
        Op = al_car(Ins),
        Rest = al_cdr(Xs),
        case (((Op =:= csel) orelse (Op =:= csinc) orelse (Op =:= csinv) orelse (Op =:= csneg)) andalso
            (not (al_nth(2, Ins) =:= R)) andalso
            (not (al_nth(3, Ins) =:= R)) andalso
            ((al_nth(4, Ins) =:= "ne") orelse (al_nth(4, Ins) =:= "eq") orelse (al_nth(4, Ins) =:= "e"))) of
            true -> Ncc = case (al_nth(4, Ins) =:= "ne") of
                true -> Cc;
                false -> xa_be_a64_invert_cc(Cc)
            end,
            Nins = [Op, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Ncc],
            Rk1 = case RKilled of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (al_nth(1, Ins) =:= R)
            end,
            Out1 = al_cons(Nins, Out),
            case ((al_truthy(Rk1) orelse
                    al_truthy(xa_be_a64_pp_dead_after_p(R, Rest, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32))) andalso
                al_truthy(xa_be_a64_peep_flags_dead_next_p(Rest, FlagM, 32))) of
                true -> al_cons(lists:reverse(Out1), Rest);
                false ->
                    xa_be_a64_pp_cset_chain_loop(
                        Rest,
                        R,
                        Cc,
                        Rk1,
                        true,
                        Out1,
                        LblM,
                        LinM,
                        FlagM,
                        CallUseM,
                        SingleRetP,
                        RawMvP,
                        al_wrap((Fuel - 1))
                    )
            end;
            false -> case (al_truthy(Matched) andalso al_truthy(xa_be_a64_pp_chain_skip_p(Ins, R))) of
                true -> xa_be_a64_pp_cset_chain_loop(
                    Rest,
                    R,
                    Cc,
                    RKilled,
                    true,
                    al_cons(Ins, Out),
                    LblM,
                    LinM,
                    FlagM,
                    CallUseM,
                    SingleRetP,
                    RawMvP,
                    al_wrap((Fuel - 1))
                );
                false -> nil
            end
        end
    end.

%% Try folding `(cset r cc); (cmp-i r 0); <csel* chain>` into direct `csel*` ops when `r` and NZCV die at chain end.
xa_be_a64_pp_fold_cset_csel(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP) ->
    case ((FlagM =:= nil orelse FlagM =:= []) orelse
        (not (is_list(R1) andalso R1 =/= [])) orelse
        (not al_pairp(al_cdr(R1)))) of
        true -> nil;
        false ->
            R = al_nth(1, Ins),
            Cc = al_nth(2, Ins),
            C0 = al_car(R1),
            case ((R < 31) andalso
                (xa_be_a64_cc_code(Cc) < 14) andalso
                (al_car(C0) =:= 'cmp-i') andalso
                (al_nth(1, C0) =:= R) andalso
                (al_nth(2, C0) =:= 0)) of
                true ->
                    xa_be_a64_pp_cset_chain_loop(
                        al_cdr(R1),
                        R,
                        Cc,
                        nil,
                        nil,
                        nil,
                        LblM,
                        LinM,
                        FlagM,
                        CallUseM,
                        SingleRetP,
                        RawMvP,
                        6
                    );
                false -> nil
            end
    end.

%% Fold `(cmp-i x 0)` + `(bcond eff-cc tgt)` into `cbz`/`cbnz`/`tbnz`/`tbz` when `eff-cc` matches, else nil.
xa_be_a64_pp_cmp0_br(CmpIns, EffCc, Tgt) ->
    case ((al_car(CmpIns) =:= 'cmp-i') andalso
        (al_nth(2, CmpIns) =:= 0) andalso
        (al_nth(1, CmpIns) < 31)) of
        true ->
            X = al_nth(1, CmpIns),
            case ((EffCc =:= "eq") orelse (EffCc =:= "e")) of
                true -> [cbz, X, Tgt];
                false -> case (EffCc =:= "ne") of
                    true -> [cbnz, X, Tgt];
                    false -> case (EffCc =:= "lt") of
                        true -> [tbnz, X, 63, Tgt];
                        false -> case (EffCc =:= "ge") of
                            true -> [tbz, X, 63, Tgt];
                            false -> nil
                        end
                    end
                end
            end;
        false -> nil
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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

