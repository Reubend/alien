% [Alien pure view (erlang) | 157 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_a64_peep_al_has_copy_p/2, xa_be_a64_peep_al_del_copy_loop/4, xa_be_a64_peep_al_del_copy/3, xa_be_a64_peep_al_has_and_p/2, xa_be_a64_peep_al_del_and_loop/3, xa_be_a64_peep_al_del_and/3, xa_be_a64_peep_al_has_slot_reg_p/2, xa_be_a64_peep_al_del_slot_reg_loop/3, xa_be_a64_peep_al_del_slot_reg/3, xa_be_a64_peep_al_has_slot_off_p/2, xa_be_a64_peep_al_del_slot_off_loop/3, xa_be_a64_peep_al_del_slot_off/3, xa_be_a64_peep_al_del_slot_overlap/4, xa_be_a64_peep_count_refs/2, xa_be_a64_peep_first_nonlbl_tail/1, xa_be_a64_peep_build_jmp_map_ex/4, xa_be_a64_peep_resolve_jmp/3, xa_be_a64_peep_rewrite_jmps_ex/4, xa_be_a64_peep_thread_jmps/1, xa_be_a64_peep_strip_unref_lbls_loop/3, xa_be_a64_peep_has_unref_lbl_p/2, xa_be_a64_peep_strip_unref_lbls/2, xa_be_a64_peep_skip_unref_lbls/2, xa_be_a64_peep_flag_sink_p/1, xa_be_a64_peep_flag_reader_p/1, xa_be_a64_peep_flags_dead_next_p/3, xa_be_a64_peep_flags_dead_blk_p/3, xa_be_a64_peep_flags_dead_both_p/3, xa_be_a64_peep_ret1_body_p/3, xa_be_a64_peep_bump_ref/2, xa_be_a64_peep_label_info_ex/6, xa_be_a64_peep_load_rx_info/1, xa_be_a64_peep_store_rx_info/1, xa_be_a64_peep_fp_rx_op_p/1, xa_be_a64_peep_load_wk/1, xa_be_a64_peep_fold_add_load/2, xa_be_a64_peep_invert_br/2, xa_be_a64_peep_br_tgt/1, xa_be_a64_peep_leading_lbl_p/2, xa_be_a64_peep_kills_gpr_p/2, xa_be_a64_peep_fold_mov_op/3, xa_be_a64_peep_not_reads_gpr_p/2, xa_be_a64_peep_gpr_dead_in_p/3, xa_be_a64_peep_fold_mov_mem/4, xa_be_a64_peep_try_retarget/2, xa_be_a64_peep_kills_fpr_p/2, xa_be_a64_peep_try_fp_retarget/2, xa_be_a64_peep_fold_add_add/2, xa_be_a64_peep_fold_mul_add_ex/3, xa_be_a64_peep_sh_op/2, xa_be_a64_peep_sh_cmp_op/2, xa_be_a64_peep_fold_shift_alu_core/3, xa_be_a64_peep_fold_shift_alu_ex/3, xa_be_a64_peep_al_del_ext_loop/3, xa_be_a64_peep_al_del_ext/3, xa_be_a64_peep_movz_ext/2, xa_be_a64_peep_movn_ext/2, xa_be_a64_peep_cp_reg/2, xa_be_a64_peep_copy_prop_fpd/3, xa_be_a64_peep_join_ext/2, xa_be_a64_peep_reg_ext/2, xa_be_a64_peep_op_ext/1, xa_be_a64_peep_ext_redundant_p/3, xa_be_a64_peep_mem_info/1, xa_be_a64_peep_try_pair_ldst/2, xa_be_a64_peep_pure_reg_mid_p/1, xa_be_a64_peep_mid_reads_p/2, xa_be_a64_peep_pair_ldst_ex_bp/4, xa_be_a64_peep_pair_ldst_ex/3, xa_be_a64_peep_single_gpr_def_p/1, xa_be_a64_peep_trim_acc_lbl/2, xa_be_a64_peep_fold_addr_rx/3, xa_be_a64_peep_fold_mov_cmp_br/4, xa_be_a64_peep_rt_sv_p/1, xa_be_a64_peep_csig_kill/2, xa_be_a64_peep_fpd_set/3, xa_be_a64_peep_fpd_src_p/2, xa_be_a64_peep_fpd_alu1_p/4, xa_be_a64_peep_fpd_lbl_in/2, xa_be_a64_peep_fpd_step/4, xa_be_a64_peep_fpd_store_hit_p/2, xa_be_a64_peep_fpd_esc_data_p/3, xa_be_a64_peep_fpd_escape_p/2, xa_be_a64_peep_fpd_addr_lbls/2, xa_be_a64_peep_fpd_join/3, xa_be_a64_peep_fpd_scan/5, xa_be_a64_peep_fpd_fix/4, xa_be_a64_peep_fpd_env/2, xa_be_a64_peep_fold_cset_bitop/4, xa_be_a64_peep_fold_cmp_1bit/6, xa_be_a64_peep_fold_tail_diamond/5, xa_be_a64_post_share_idx11_blk/4, xa_be_a64_post_b1_solve/4, xa_be_a64_post_rw_blk_tail_ex/6]).

%% Read-only presence check for `r` in copy alist to avoid allocating when absent.
% -spec xa_be_a64_peep_al_has_copy_p(integer(), xa_be_a64_reg_pair_list()) -> boolean().
xa_be_a64_peep_al_has_copy_p(R, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Al)) =:= R) orelse (al_cdr(al_car(Al)) =:= R)) of
            true -> true;
            false -> xa_be_a64_peep_al_has_copy_p(R, al_cdr(Al))
        end
    end.

%% Remove all register-copy entries mentioning `r`, relinking any remaining peers `(p2 . r)` to the first peer `p1`.
% -spec xa_be_a64_peep_al_del_copy_loop(integer(), xa_be_a64_reg_pair_list(), integer(), xa_be_a64_reg_pair_list()) -> xa_be_a64_reg_pair_list().
xa_be_a64_peep_al_del_copy_loop(R, Al, Peer, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            case ((al_car(P) =:= R) orelse (al_cdr(P) =:= R)) of
                true ->
                    Other = case (al_car(P) =:= R) of
                        true -> al_cdr(P);
                        false -> al_car(P)
                    end,
                    case (Other =:= R) of
                        true -> xa_be_a64_peep_al_del_copy_loop(R, al_cdr(Al), Peer, Acc);
                        false -> case (Peer < 0) of
                            true -> xa_be_a64_peep_al_del_copy_loop(R, al_cdr(Al), Other, Acc);
                            false -> case (Other =:= Peer) of
                                true -> xa_be_a64_peep_al_del_copy_loop(R, al_cdr(Al), Peer, Acc);
                                false -> xa_be_a64_peep_al_del_copy_loop(R, al_cdr(Al), Peer, al_cons(al_cons(Other, Peer), Acc))
                            end
                        end
                    end;
                false -> xa_be_a64_peep_al_del_copy_loop(R, al_cdr(Al), Peer, al_cons(P, Acc))
            end
    end.

%% Remove register-copy entries mentioning `r`, returning `al` unchanged without allocation when absent.
% -spec xa_be_a64_peep_al_del_copy(integer(), xa_be_a64_reg_pair_list(), xa_be_a64_reg_pair_list()) -> xa_be_a64_reg_pair_list().
xa_be_a64_peep_al_del_copy(R, Al, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso (not al_truthy(xa_be_a64_peep_al_has_copy_p(R, Al)))) of
        true -> Al;
        false -> xa_be_a64_peep_al_del_copy_loop(R, Al, -1, Acc)
    end.

%% Read-only presence check for `r` in CSE alist (including 2-reg `orr-r` entries) to avoid allocating when absent.
% -spec xa_be_a64_peep_al_has_and_p(integer(), any()) -> boolean().
xa_be_a64_peep_al_has_and_p(R, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            P = al_car(Al),
            ((al_car(P) =:= R) orelse
                (al_car(al_cdr(P)) =:= R) orelse
                ((al_nth(1, al_cdr(P)) =:= 'orr-r') andalso (al_nth(2, al_cdr(P)) =:= R)))
        end) of
            true -> true;
            false -> xa_be_a64_peep_al_has_and_p(R, al_cdr(Al))
        end
    end.

%% Tail-recursive filter removing CSE entries mentioning `r` (including 2-reg `orr-r` entries).
% -spec xa_be_a64_peep_al_del_and_loop(integer(), any(), any()) -> any().
xa_be_a64_peep_al_del_and_loop(R, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            case ((al_car(P) =:= R) orelse
                (al_car(al_cdr(P)) =:= R) orelse
                ((al_nth(1, al_cdr(P)) =:= 'orr-r') andalso (al_nth(2, al_cdr(P)) =:= R))) of
                true -> xa_be_a64_peep_al_del_and_loop(R, al_cdr(Al), Acc);
                false -> xa_be_a64_peep_al_del_and_loop(R, al_cdr(Al), al_cons(P, Acc))
            end
    end.

%% Remove all bitmask-AND/CSE cache entries whose target or source register equals `r` (zero-alloc when absent).
% -spec xa_be_a64_peep_al_del_and(integer(), any(), any()) -> any().
xa_be_a64_peep_al_del_and(R, Al, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso (not al_truthy(xa_be_a64_peep_al_has_and_p(R, Al)))) of
        true -> Al;
        false -> xa_be_a64_peep_al_del_and_loop(R, Al, Acc)
    end.

%% Read-only presence check for register `r` in slot cache alist.
% -spec xa_be_a64_peep_al_has_slot_reg_p(integer(), xa_be_a64_reg_pair_list()) -> boolean().
xa_be_a64_peep_al_has_slot_reg_p(R, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(Al)) =:= R) of
            true -> true;
            false -> xa_be_a64_peep_al_has_slot_reg_p(R, al_cdr(Al))
        end
    end.

%% Tail-recursive filter removing slot-cache entries holding register `r`.
% -spec xa_be_a64_peep_al_del_slot_reg_loop(integer(), xa_be_a64_reg_pair_list(), xa_be_a64_reg_pair_list()) -> xa_be_a64_reg_pair_list().
xa_be_a64_peep_al_del_slot_reg_loop(R, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            case (al_cdr(P) =:= R) of
                true -> xa_be_a64_peep_al_del_slot_reg_loop(R, al_cdr(Al), Acc);
                false -> xa_be_a64_peep_al_del_slot_reg_loop(R, al_cdr(Al), al_cons(P, Acc))
            end
    end.

%% Invalidate cached stack-slot entries holding register `r` (zero-alloc when absent).
% -spec xa_be_a64_peep_al_del_slot_reg(integer(), xa_be_a64_reg_pair_list(), xa_be_a64_reg_pair_list()) -> xa_be_a64_reg_pair_list().
xa_be_a64_peep_al_del_slot_reg(R, Al, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso
        (not al_truthy(xa_be_a64_peep_al_has_slot_reg_p(R, Al)))) of
        true -> Al;
        false -> xa_be_a64_peep_al_del_slot_reg_loop(R, Al, Acc)
    end.

%% Read-only presence check for offset `off` in slot cache alist.
% -spec xa_be_a64_peep_al_has_slot_off_p(integer(), xa_be_a64_alist(integer(), V)) -> boolean().
xa_be_a64_peep_al_has_slot_off_p(Off, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Al)) =:= Off) of
            true -> true;
            false -> xa_be_a64_peep_al_has_slot_off_p(Off, al_cdr(Al))
        end
    end.

%% Tail-recursive filter removing slot-cache entries for frame offset `off`.
% -spec xa_be_a64_peep_al_del_slot_off_loop(integer(), xa_be_a64_alist(integer(), V), xa_be_a64_alist(integer(), V)) -> xa_be_a64_alist(integer(), V).
xa_be_a64_peep_al_del_slot_off_loop(Off, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            case (al_car(P) =:= Off) of
                true -> xa_be_a64_peep_al_del_slot_off_loop(Off, al_cdr(Al), Acc);
                false -> xa_be_a64_peep_al_del_slot_off_loop(Off, al_cdr(Al), al_cons(P, Acc))
            end
    end.

%% Invalidate cached stack-slot entries for frame offset `off` (zero-alloc when absent).
% -spec xa_be_a64_peep_al_del_slot_off(integer(), xa_be_a64_alist(integer(), V), xa_be_a64_alist(integer(), V)) -> xa_be_a64_alist(integer(), V).
xa_be_a64_peep_al_del_slot_off(Off, Al, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso
        (not al_truthy(xa_be_a64_peep_al_has_slot_off_p(Off, Al)))) of
        true -> Al;
        false -> xa_be_a64_peep_al_del_slot_off_loop(Off, Al, Acc)
    end.

%% Invalidate cached stack-slot entries whose `[k, k+w)` byte range overlaps `[off, off+w)`.
% -spec xa_be_a64_peep_al_del_slot_overlap(integer(), integer(), xa_be_a64_alist(integer(), V), xa_be_a64_alist(integer(), V)) -> xa_be_a64_alist(integer(), V).
xa_be_a64_peep_al_del_slot_overlap(Off, W, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            K = al_car(P),
            case ((al_wrap((K + W)) > Off) andalso (K < al_wrap((Off + W)))) of
                true -> xa_be_a64_peep_al_del_slot_overlap(Off, W, al_cdr(Al), Acc);
                false -> xa_be_a64_peep_al_del_slot_overlap(Off, W, al_cdr(Al), al_cons(P, Acc))
            end
    end.

%% Collect the set of all labels referenced by branches, address loads, or jump-table entries in an AArch64 IR list.
xa_be_a64_peep_count_refs(Xs, RefM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> RefM;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= 'u64-lbl'; AlCase_1 =:= addr -> L = al_nth(1, Ins),
                xa_be_a64_peep_count_refs(
                    al_cdr(Xs),
                    case maps:is_key(L, RefM) of
                        true -> RefM;
                        false -> al_put(RefM, L, true)
                    end
                );
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far'; AlCase_2 =:= 'adr-lbl'; AlCase_2 =:= 'adr-lbl-add'; AlCase_2 =:= 'adr-ldr-x' -> L_1 = al_nth(2, Ins),
                xa_be_a64_peep_count_refs(
                    al_cdr(Xs),
                    case maps:is_key(L_1, RefM) of
                        true -> RefM;
                        false -> al_put(RefM, L_1, true)
                    end
                );
                AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= 'tbz-far'; AlCase_3 =:= tbnz; AlCase_3 =:= 'tbnz-far'; AlCase_3 =:= 'adr-str-x' -> L_2 = al_nth(3, Ins),
                xa_be_a64_peep_count_refs(
                    al_cdr(Xs),
                    case maps:is_key(L_2, RefM) of
                        true -> RefM;
                        false -> al_put(RefM, L_2, true)
                    end
                );
                _ -> xa_be_a64_peep_count_refs(al_cdr(Xs), RefM)
            end
    end.

%% Return the first non-label tail `(ins . after)` at or after the front of `xs`, or nil.
xa_be_a64_peep_first_nonlbl_tail(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= lbl) of
            true -> xa_be_a64_peep_first_nonlbl_tail(al_cdr(Xs));
            false -> Xs
        end
    end.

%% Map local labels whose first non-label instruction is `(b M)` to `M` in `jmp-m`, and local labels starting with
%% `cbz`/`cbnz`/`tbz`/`tbnz` to `(op r bit-or-nil tgt fall-lbl)` in `cond-m`, while tracking fallthrough `(b L)` in one pass.
xa_be_a64_peep_build_jmp_map_ex(Xs, JmpM, CondM, HasFt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [JmpM, CondM, HasFt];
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            case ((Op =:= lbl) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins)))) of
                true -> L = al_nth(1, Ins),
                Tl = xa_be_a64_peep_first_nonlbl_tail(R1),
                Nxt = case (Tl =:= nil orelse Tl =:= []) of
                    true -> nil;
                    false -> al_car(Tl)
                end,
                Nop = case (Nxt =:= nil orelse Nxt =:= []) of
                    true -> nil;
                    false -> al_car(Nxt)
                end,
                case ((is_list(R1) andalso R1 =/= []) andalso
                    (al_car(al_car(R1)) =:= lbl) andalso
                    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(R1)))) andalso
                    (not (al_nth(1, al_car(R1)) =:= L))) of
                    true -> xa_be_a64_peep_build_jmp_map_ex(R1, al_put(JmpM, L, al_nth(1, al_car(R1))), CondM, HasFt);
                    false -> case ((Nop =:= b) andalso
                        al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Nxt))) andalso
                        (not (al_nth(1, Nxt) =:= L))) of
                        true -> xa_be_a64_peep_build_jmp_map_ex(R1, al_put(JmpM, L, al_nth(1, Nxt)), CondM, HasFt);
                        false -> case ((Nop =:= cbz) orelse (Nop =:= cbnz)) of
                            true -> Aft = al_cdr(Tl),
                            Fl = case ((is_list(Aft) andalso Aft =/= []) andalso
                                (al_car(al_car(Aft)) =:= lbl) andalso
                                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(Aft))))) of
                                true -> al_nth(1, al_car(Aft));
                                false -> nil
                            end,
                            xa_be_a64_peep_build_jmp_map_ex(
                                R1,
                                JmpM,
                                al_put(CondM, L, [Nop, al_nth(1, Nxt), nil, al_nth(2, Nxt), Fl]),
                                HasFt
                            );
                            false -> case ((Nop =:= tbz) orelse (Nop =:= tbnz)) of
                                true -> Aft_1 = al_cdr(Tl),
                                Fl_1 = case ((is_list(Aft_1) andalso Aft_1 =/= []) andalso
                                    (al_car(al_car(Aft_1)) =:= lbl) andalso
                                    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(Aft_1))))) of
                                    true -> al_nth(1, al_car(Aft_1));
                                    false -> nil
                                end,
                                xa_be_a64_peep_build_jmp_map_ex(
                                    R1,
                                    JmpM,
                                    al_put(CondM, L, [Nop, al_nth(1, Nxt), al_nth(2, Nxt), al_nth(3, Nxt), Fl_1]),
                                    HasFt
                                );
                                false -> xa_be_a64_peep_build_jmp_map_ex(R1, JmpM, CondM, HasFt)
                            end
                        end
                    end
                end;
                false -> case ((not al_truthy(HasFt)) andalso
                    (Op =:= b) andalso
                    al_truthy(xa_be_a64_peep_leading_lbl_p(R1, al_nth(1, Ins)))) of
                    true -> xa_be_a64_peep_build_jmp_map_ex(R1, JmpM, CondM, true);
                    false -> xa_be_a64_peep_build_jmp_map_ex(R1, JmpM, CondM, HasFt)
                end
            end
    end.

%% Follow a local jump-threading chain up to `fuel` hops, stopping on cycles or non-threaded targets.
xa_be_a64_peep_resolve_jmp(Lbl, JmpM, Fuel) ->
    case (Fuel =< 0) of
        true -> Lbl;
        false ->
            Nxt = maps:get(Lbl, JmpM, nil),
            case ((Nxt =:= nil orelse Nxt =:= []) orelse (Nxt =:= Lbl)) of
                true -> Lbl;
                false -> xa_be_a64_peep_resolve_jmp(Nxt, JmpM, al_wrap((Fuel - 1)))
            end
    end.

%% Thread a `cbz`/`cbnz`/`tbz`/`tbnz` target past a known-condition branch at `l` using `cond-m` and `jmp-m`.
% local
xa_be_a64_peep_thread_cond_tgt(Op, R, Bit, L, JmpM, CondM, Fuel) ->
    case ((Fuel =< 0) orelse (CondM =:= nil orelse CondM =:= []) orelse (not maps:is_key(L, CondM))) of
        true -> L;
        false ->
            Ci = maps:get(L, CondM, nil),
            Cop = al_nth(0, Ci),
            Cr = al_nth(1, Ci),
            Cbit = al_nth(2, Ci),
            Ctgt = al_nth(3, Ci),
            Cfl = al_nth(4, Ci),
            case ((not (Cr =:= R)) orelse (not (Cbit =:= Bit))) of
                true -> L;
                false -> case ((Op =:= Cop) andalso al_truthy(xa_be_x64_peep_local_lbl_p(Ctgt)) andalso (not (Ctgt =:= L))) of
                    true -> Nl = case ((not (JmpM =:= nil orelse JmpM =:= [])) andalso maps:is_key(Ctgt, JmpM)) of
                        true -> xa_be_a64_peep_resolve_jmp(Ctgt, JmpM, 8);
                        false -> Ctgt
                    end,
                    case (Nl =:= L) of
                        true -> L;
                        false -> xa_be_a64_peep_thread_cond_tgt(Op, R, Bit, Nl, JmpM, CondM, al_wrap((Fuel - 1)))
                    end;
                    false -> case ((not (Cfl =:= nil orelse Cfl =:= [])) andalso
                        (not (Cfl =:= L)) andalso
                        (((Op =:= cbz) andalso (Cop =:= cbnz)) orelse
                            ((Op =:= cbnz) andalso (Cop =:= cbz)) orelse
                            ((Op =:= tbz) andalso (Cop =:= tbnz)) orelse
                            ((Op =:= tbnz) andalso (Cop =:= tbz)))) of
                        true -> Nl_1 = case ((not (JmpM =:= nil orelse JmpM =:= [])) andalso maps:is_key(Cfl, JmpM)) of
                            true -> xa_be_a64_peep_resolve_jmp(Cfl, JmpM, 8);
                            false -> Cfl
                        end,
                        case (Nl_1 =:= L) of
                            true -> L;
                            false -> xa_be_a64_peep_thread_cond_tgt(Op, R, Bit, Nl_1, JmpM, CondM, al_wrap((Fuel - 1)))
                        end;
                        false -> L
                    end
                end
            end
    end.

%% Rewrite local branch targets through `jmp-m` and `cond-m` and drop fallthrough `(b L)` right before `(lbl L)`.
xa_be_a64_peep_rewrite_jmps_ex(Xs, JmpM, CondM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            case Op of
                b -> L = al_nth(1, Ins),
                Nl = case ((not (JmpM =:= nil orelse JmpM =:= [])) andalso maps:is_key(L, JmpM)) of
                    true -> xa_be_a64_peep_resolve_jmp(L, JmpM, 8);
                    false -> L
                end,
                case al_truthy(xa_be_a64_peep_leading_lbl_p(R1, Nl)) of
                    true -> xa_be_a64_peep_rewrite_jmps_ex(R1, JmpM, CondM, Acc);
                    false ->
                        xa_be_a64_peep_rewrite_jmps_ex(
                            R1,
                            JmpM,
                            CondM,
                            al_cons(case (Nl =:= L) of
                                true -> Ins;
                                false -> [b, Nl]
                            end, Acc)
                        )
                end;
                bcond -> L_1 = al_nth(2, Ins),
                Nl_1 = case ((not (JmpM =:= nil orelse JmpM =:= [])) andalso maps:is_key(L_1, JmpM)) of
                    true -> xa_be_a64_peep_resolve_jmp(L_1, JmpM, 8);
                    false -> L_1
                end,
                Nins = case (Nl_1 =:= L_1) of
                    true -> Ins;
                    false -> [bcond, al_nth(1, Ins), Nl_1]
                end,
                xa_be_a64_peep_rewrite_jmps_ex(R1, JmpM, CondM, al_cons(Nins, Acc));
                AlCase_1 when AlCase_1 =:= cbz; AlCase_1 =:= cbnz -> R = al_nth(1, Ins),
                L_2 = al_nth(2, Ins),
                L1 = case ((not (JmpM =:= nil orelse JmpM =:= [])) andalso maps:is_key(L_2, JmpM)) of
                    true -> xa_be_a64_peep_resolve_jmp(L_2, JmpM, 8);
                    false -> L_2
                end,
                Nl_2 = xa_be_a64_peep_thread_cond_tgt(Op, R, nil, L1, JmpM, CondM, 4),
                Nins_1 = case (Nl_2 =:= L_2) of
                    true -> Ins;
                    false -> [Op, R, Nl_2]
                end,
                xa_be_a64_peep_rewrite_jmps_ex(R1, JmpM, CondM, al_cons(Nins_1, Acc));
                AlCase_2 when AlCase_2 =:= tbz; AlCase_2 =:= tbnz -> R_1 = al_nth(1, Ins),
                Bit = al_nth(2, Ins),
                L_3 = al_nth(3, Ins),
                L1_1 = case ((not (JmpM =:= nil orelse JmpM =:= [])) andalso maps:is_key(L_3, JmpM)) of
                    true -> xa_be_a64_peep_resolve_jmp(L_3, JmpM, 8);
                    false -> L_3
                end,
                Nl_3 = xa_be_a64_peep_thread_cond_tgt(Op, R_1, Bit, L1_1, JmpM, CondM, 4),
                Nins_2 = case (Nl_3 =:= L_3) of
                    true -> Ins;
                    false -> [Op, R_1, Bit, Nl_3]
                end,
                xa_be_a64_peep_rewrite_jmps_ex(R1, JmpM, CondM, al_cons(Nins_2, Acc));
                _ -> xa_be_a64_peep_rewrite_jmps_ex(R1, JmpM, CondM, al_cons(Ins, Acc))
            end
    end.

%% Thread local `L: b M` chains, known-condition `cbz`/`cbnz`/`tbz`/`tbnz` targets, and prune fallthrough `(b L)`.
xa_be_a64_peep_thread_jmps(IrList) ->
    R = xa_be_a64_peep_build_jmp_map_ex(IrList, #{}, #{}, nil),
    Jm = al_nth(0, R),
    Cm = al_nth(1, R),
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

%% Remove unreferenced local `(lbl L)` definitions so adjacent instructions across fallthrough boundaries fuse.
xa_be_a64_peep_strip_unref_lbls_loop(Xs, RefM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= lbl) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))) andalso
                (not maps:is_key(al_nth(1, Ins), RefM))) of
                true -> xa_be_a64_peep_strip_unref_lbls_loop(al_cdr(Xs), RefM, Acc);
                false -> xa_be_a64_peep_strip_unref_lbls_loop(al_cdr(Xs), RefM, al_cons(Ins, Acc))
            end
    end.

%% Check whether `xs` contains any unreferenced local `(lbl L)` entry.
xa_be_a64_peep_has_unref_lbl_p(Xs, RefM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= lbl) andalso
            al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(Xs)))) andalso
            (not maps:is_key(al_nth(1, al_car(Xs)), RefM))) of
            true -> true;
            false -> xa_be_a64_peep_has_unref_lbl_p(al_cdr(Xs), RefM)
        end
    end.

%% Strip unreferenced local labels from `xs` only when at least one exists (zero-alloc fast path).
xa_be_a64_peep_strip_unref_lbls(Xs, RefM) ->
    case al_truthy(xa_be_a64_peep_has_unref_lbl_p(Xs, RefM)) of
        true -> xa_be_a64_peep_strip_unref_lbls_loop(Xs, RefM, nil);
        false -> Xs
    end.

%% Skip consecutive unreferenced local `(lbl ...)` entries at the front of `xs`.
xa_be_a64_peep_skip_unref_lbls(Xs, RefM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Xs;
        false -> case ((al_car(al_car(Xs)) =:= lbl) andalso
            al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(Xs)))) andalso
            (not maps:is_key(al_nth(1, al_car(Xs)), RefM))) of
            true -> xa_be_a64_peep_skip_unref_lbls(al_cdr(Xs), RefM);
            false -> Xs
        end
    end.

%% Identify instructions that unconditionally overwrite NZCV flags or transfer across a flag-clobbering ABI boundary.
xa_be_a64_peep_flag_sink_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmp-i12'; AlCase_1 =:= 'cmn-i12'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-sp'; AlCase_1 =:= 'cmp-r-asr63'; AlCase_1 =:= 'cmp-r-lsl'; AlCase_1 =:= 'cmp-r-lsr'; AlCase_1 =:= 'cmp-r-asr'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'tst-bm0'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'tst-r-lsl'; AlCase_1 =:= 'tst-r-lsr'; AlCase_1 =:= 'tst-r-asr'; AlCase_1 =:= 'adds-i'; AlCase_1 =:= 'subs-i'; AlCase_1 =:= 'adds-i12'; AlCase_1 =:= 'subs-i12'; AlCase_1 =:= 'adds-r'; AlCase_1 =:= 'subs-r'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcmp-s'; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= ret; AlCase_1 =:= svc; AlCase_1 =:= brk -> true;
        _ -> nil
    end.

%% Identify instructions that read NZCV condition flags (including `mrs-sysreg` which can read `NZCV`).
xa_be_a64_peep_flag_reader_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cset; AlCase_1 =:= csel; AlCase_1 =:= csinc; AlCase_1 =:= csinv; AlCase_1 =:= csneg; AlCase_1 =:= 'ccmp-i'; AlCase_1 =:= 'fcsel-d'; AlCase_1 =:= 'mrs-sysreg'; AlCase_1 =:= hvc; AlCase_1 =:= smc -> true;
        _ -> nil
    end.

%% Look up to `fuel` flag-transparent instructions ahead (and across known-dead `b` targets) to prove NZCV flags dead.
xa_be_a64_peep_flags_dead_next_p(Rest, FlagM, Fuel) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> true;
        false -> case (Fuel =< 0) of
            true -> nil;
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
                            true -> case ((not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins)))) orelse
                                ((not (FlagM =:= nil orelse FlagM =:= [])) andalso maps:is_key(al_nth(2, Ins), FlagM))) of
                                true -> xa_be_a64_peep_flags_dead_next_p(al_cdr(Rest), FlagM, al_wrap((Fuel - 1)));
                                false -> nil
                            end;
                            false -> case ((Op =:= tbz) orelse (Op =:= tbnz) orelse (Op =:= 'tbz-far') orelse (Op =:= 'tbnz-far')) of
                                true -> case ((not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(3, Ins)))) orelse
                                    ((not (FlagM =:= nil orelse FlagM =:= [])) andalso maps:is_key(al_nth(3, Ins), FlagM))) of
                                    true -> xa_be_a64_peep_flags_dead_next_p(al_cdr(Rest), FlagM, al_wrap((Fuel - 1)));
                                    false -> nil
                                end;
                                false -> case ((Op =:= 'b-far') orelse (Op =:= br)) of
                                    true -> nil;
                                    false -> xa_be_a64_peep_flags_dead_next_p(al_cdr(Rest), FlagM, al_wrap((Fuel - 1)))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Single-block lookahead (up to `fuel` steps) proving NZCV flags dead BEFORE falling out of the current block.
%% Unlike `flags-dead-next-p`, reaching `(null rest)` returns `nil` because a basic block may fall through to a flag reader.
xa_be_a64_peep_flags_dead_blk_p(Rest, FlagM, Fuel) ->
    case ((Rest =:= nil orelse Rest =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false -> Ins = al_car(Rest),
        Op = al_car(Ins),
        case al_truthy(xa_be_a64_peep_flag_sink_p(Op)) of
            true -> true;
            false -> case al_truthy(xa_be_a64_peep_flag_reader_p(Op)) of
                true -> nil;
                false -> case (Op =:= b) of
                    true -> ((not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins)))) orelse
                        ((not (FlagM =:= nil orelse FlagM =:= [])) andalso maps:is_key(al_nth(1, Ins), FlagM)));
                    false -> case ((Op =:= lbl) orelse
                        (Op =:= cbz) orelse
                        (Op =:= cbnz) orelse
                        (Op =:= tbz) orelse
                        (Op =:= tbnz) orelse
                        (Op =:= 'cbz-far') orelse
                        (Op =:= 'cbnz-far') orelse
                        (Op =:= 'tbz-far') orelse
                        (Op =:= 'tbnz-far') orelse
                        (Op =:= 'b-far') orelse
                        (Op =:= br)) of
                        true -> nil;
                        false -> xa_be_a64_peep_flags_dead_blk_p(al_cdr(Rest), FlagM, al_wrap((Fuel - 1)))
                    end
                end
            end
        end
    end.

%% Scan up to `fuel` straight-line flag-transparent ops at a label entry; return `'dead`, `'live`, or `(cons 'jmp tgt)`.
% local
xa_be_a64_peep_flags_dead_or_jmp(Rest, Fuel) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> dead;
        false -> case (Fuel =< 0) of
            true -> live;
            false -> Ins = al_car(Rest),
            Op = al_car(Ins),
            case al_truthy(xa_be_a64_peep_flag_sink_p(Op)) of
                true -> dead;
                false -> case al_truthy(xa_be_a64_peep_flag_reader_p(Op)) of
                    true -> live;
                    false -> case (Op =:= b) of
                        true -> Tgt = al_nth(1, Ins),
                        case al_truthy(xa_be_x64_peep_local_lbl_p(Tgt)) of
                            true -> al_cons(jmp, Tgt);
                            false -> dead
                        end;
                        false -> case ((Op =:= cbz) orelse
                            (Op =:= cbnz) orelse
                            (Op =:= 'cbz-far') orelse
                            (Op =:= 'cbnz-far') orelse
                            (Op =:= tbz) orelse
                            (Op =:= tbnz) orelse
                            (Op =:= 'tbz-far') orelse
                            (Op =:= 'tbnz-far') orelse
                            (Op =:= 'b-far') orelse
                            (Op =:= br)) of
                            true -> live;
                            false -> xa_be_a64_peep_flags_dead_or_jmp(al_cdr(Rest), al_wrap((Fuel - 1)))
                        end
                    end
                end
            end
        end
    end.

%% Propagate `flag-m` across local unconditional jump stubs `(l . tgt)` until convergence (bounded at 3 passes).
% local
xa_be_a64_peep_flag_jmp_pass(Fjmps, FlagM, Rem, Changed) ->
    case (Fjmps =:= nil orelse Fjmps =:= []) of
        true -> [Changed | al_cons(FlagM, Rem)];
        false ->
            Pr = al_car(Fjmps),
            L = al_car(Pr),
            Tgt = al_cdr(Pr),
            case maps:is_key(Tgt, FlagM) of
                true -> xa_be_a64_peep_flag_jmp_pass(al_cdr(Fjmps), al_put(FlagM, L, true), Rem, true);
                false -> xa_be_a64_peep_flag_jmp_pass(al_cdr(Fjmps), FlagM, al_cons(Pr, Rem), Changed)
            end
    end.

%% Resolve collected `(lbl . tgt)` flag-forwarding stubs against `flag-m` with up to `iters` fixed-point sweeps.
% local
xa_be_a64_peep_flag_jmp_resolve(Fjmps, FlagM, Iters) ->
    case ((Fjmps =:= nil orelse Fjmps =:= []) orelse (Iters =< 0)) of
        true -> FlagM;
        false ->
            R = xa_be_a64_peep_flag_jmp_pass(Fjmps, FlagM, nil, nil),
            case al_truthy(al_car(R)) of
                true -> xa_be_a64_peep_flag_jmp_resolve(al_cdr(al_cdr(R)), al_car(al_cdr(R)), al_wrap((Iters - 1)));
                false -> al_car(al_cdr(R))
            end
    end.

%% Prove NZCV flags are dead on both the fallthrough path and the branch target `tgt`.
xa_be_a64_peep_flags_dead_both_p(Rest, Tgt, FlagM) ->
    case al_truthy(xa_be_a64_peep_flags_dead_next_p(Rest, FlagM, 16)) of
        true ->
            ((not al_truthy(xa_be_x64_peep_local_lbl_p(Tgt))) orelse maps:is_key(Tgt, FlagM));
        false -> nil
    end.

%% Return true when a straight-line label body reaches single-GPR `ret` (`str-x 31 28 224` + epilogue + `ret`)
%% without reading any caller-saved GPR `x1..x17`.
xa_be_a64_peep_ret1_body_p(Xs, SeenClr, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false -> Ins = al_car(Xs),
        Op = al_car(Ins),
        case Op of
            ret -> SeenClr;
            lbl -> xa_be_a64_peep_ret1_body_p(al_cdr(Xs), SeenClr, al_wrap((Fuel - 1)));
            'str-x' -> case ((al_nth(1, Ins) =:= 31) andalso (al_nth(2, Ins) =:= 28) andalso (al_nth(3, Ins) =:= 224)) of
                true -> xa_be_a64_peep_ret1_body_p(al_cdr(Xs), true, al_wrap((Fuel - 1)));
                false -> nil
            end;
            AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'adr-ldr-x' -> case (al_nth(1, Ins) =:= 0) of
                true -> xa_be_a64_peep_ret1_body_p(al_cdr(Xs), SeenClr, al_wrap((Fuel - 1)));
                false -> nil
            end;
            AlCase_2 when AlCase_2 =:= 'add-i'; AlCase_2 =:= 'sub-i'; AlCase_2 =:= 'ldr-x'; AlCase_2 =:= 'ldur-x' -> case (((al_nth(1, Ins) =:= 0) andalso (al_nth(2, Ins) =:= 0)) orelse
                ((al_nth(2, Ins) =:= 29) andalso (al_nth(1, Ins) >= 19) andalso (al_nth(1, Ins) =< 28))) of
                true -> xa_be_a64_peep_ret1_body_p(al_cdr(Xs), SeenClr, al_wrap((Fuel - 1)));
                false -> nil
            end;
            'ldp-off' -> case ((al_nth(3, Ins) =:= 29) andalso
                (al_nth(1, Ins) >= 19) andalso
                (al_nth(1, Ins) =< 28) andalso
                (al_nth(2, Ins) >= 19) andalso
                (al_nth(2, Ins) =< 28)) of
                true -> xa_be_a64_peep_ret1_body_p(al_cdr(Xs), SeenClr, al_wrap((Fuel - 1)));
                false -> nil
            end;
            AlCase_3 when AlCase_3 =:= 'ldur-d'; AlCase_3 =:= 'ldp-d-off' -> case (al_nth(case (Op =:= 'ldp-d-off') of
                true -> 3;
                false -> 2
            end, Ins) =:= 29) of
                true -> xa_be_a64_peep_ret1_body_p(al_cdr(Xs), SeenClr, al_wrap((Fuel - 1)));
                false -> nil
            end;
            'mov-rr' -> case (((al_nth(1, Ins) =:= 31) andalso (al_nth(2, Ins) =:= 29)) orelse
                ((al_nth(1, Ins) =:= 0) andalso (al_nth(2, Ins) >= 19) andalso (al_nth(2, Ins) =< 28))) of
                true -> xa_be_a64_peep_ret1_body_p(al_cdr(Xs), SeenClr, al_wrap((Fuel - 1)));
                false -> nil
            end;
            'ldp-post' -> case ((al_nth(1, Ins) =:= 29) andalso (al_nth(2, Ins) =:= 30) andalso (al_nth(3, Ins) =:= 31)) of
                true -> xa_be_a64_peep_ret1_body_p(al_cdr(Xs), SeenClr, al_wrap((Fuel - 1)));
                false -> nil
            end;
            _ -> nil
        end
    end.

%% Increment a label reference count in `ref-m`, saturating at 2 since consumers only distinguish 0, 1, or >=2.
xa_be_a64_peep_bump_ref(RefM, L) ->
    C = maps:get(L, RefM, nil),
    case (C =:= nil orelse C =:= []) of
        true -> al_put(RefM, L, 1);
        false -> case (C =:= 1) of
            true -> al_put(RefM, L, 2);
            false -> RefM
        end
    end.

%% Internal loop collecting label refs, flag-dead labels (+ forwarding jump stubs), single-return labels, and back-edge labels.
% local
xa_be_a64_peep_label_info_loop(Xs, RefM, FlagM, Fjmps, Ret1M, Seen, BackM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [RefM, xa_be_a64_peep_flag_jmp_resolve(Fjmps, FlagM, 3), Ret1M, BackM];
        false ->
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            Op = al_car(Ins),
            case Op of
                lbl -> L = al_car(al_cdr(Ins)),
                Fd = xa_be_a64_peep_flags_dead_or_jmp(Rest, 16),
                Fm1 = case (Fd =:= dead) of
                    true -> al_put(FlagM, L, true);
                    false -> FlagM
                end,
                Fj1 = case (is_list(Fd) andalso Fd =/= []) of
                    true -> al_cons(al_cons(L, al_cdr(Fd)), Fjmps);
                    false -> Fjmps
                end,
                R1m = case al_truthy(xa_be_a64_peep_ret1_body_p(Rest, nil, 14)) of
                    true -> al_put(Ret1M, L, true);
                    false -> Ret1M
                end,
                xa_be_a64_peep_label_info_loop(Rest, RefM, Fm1, Fj1, R1m, al_put(Seen, L, true), BackM);
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> L_1 = al_car(al_cdr(Ins)),
                xa_be_a64_peep_label_info_loop(
                    Rest,
                    xa_be_a64_peep_bump_ref(RefM, L_1),
                    FlagM,
                    Fjmps,
                    Ret1M,
                    Seen,
                    case (maps:is_key(L_1, Seen) andalso (not maps:is_key(L_1, BackM))) of
                        true -> al_put(BackM, L_1, true);
                        false -> BackM
                    end
                );
                AlCase_2 when AlCase_2 =:= 'u64-lbl'; AlCase_2 =:= addr -> L_2 = al_car(al_cdr(Ins)),
                xa_be_a64_peep_label_info_loop(
                    Rest,
                    xa_be_a64_peep_bump_ref(RefM, L_2),
                    FlagM,
                    Fjmps,
                    Ret1M,
                    Seen,
                    case maps:is_key(L_2, BackM) of
                        true -> BackM;
                        false -> al_put(BackM, L_2, true)
                    end
                );
                bl -> L_3 = al_car(al_cdr(Ins)),
                case al_truthy(xa_be_x64_peep_local_lbl_p(L_3)) of
                    true ->
                        xa_be_a64_peep_label_info_loop(
                            Rest,
                            xa_be_a64_peep_bump_ref(RefM, L_3),
                            FlagM,
                            Fjmps,
                            Ret1M,
                            Seen,
                            case maps:is_key(L_3, BackM) of
                                true -> BackM;
                                false -> al_put(BackM, L_3, true)
                            end
                        );
                    false -> xa_be_a64_peep_label_info_loop(Rest, RefM, FlagM, Fjmps, Ret1M, Seen, BackM)
                end;
                AlCase_3 when AlCase_3 =:= bcond; AlCase_3 =:= 'bcond-far'; AlCase_3 =:= cbz; AlCase_3 =:= 'cbz-far'; AlCase_3 =:= cbnz; AlCase_3 =:= 'cbnz-far' -> L_4 = al_nth(2, Ins),
                xa_be_a64_peep_label_info_loop(
                    Rest,
                    xa_be_a64_peep_bump_ref(RefM, L_4),
                    FlagM,
                    Fjmps,
                    Ret1M,
                    Seen,
                    case (maps:is_key(L_4, Seen) andalso (not maps:is_key(L_4, BackM))) of
                        true -> al_put(BackM, L_4, true);
                        false -> BackM
                    end
                );
                AlCase_4 when AlCase_4 =:= 'adr-lbl'; AlCase_4 =:= 'adr-lbl-add'; AlCase_4 =:= 'adr-ldr-x' -> L_5 = al_nth(2, Ins),
                xa_be_a64_peep_label_info_loop(
                    Rest,
                    xa_be_a64_peep_bump_ref(RefM, L_5),
                    FlagM,
                    Fjmps,
                    Ret1M,
                    Seen,
                    case maps:is_key(L_5, BackM) of
                        true -> BackM;
                        false -> al_put(BackM, L_5, true)
                    end
                );
                AlCase_5 when AlCase_5 =:= tbz; AlCase_5 =:= 'tbz-far'; AlCase_5 =:= tbnz; AlCase_5 =:= 'tbnz-far' -> L_6 = al_nth(3, Ins),
                xa_be_a64_peep_label_info_loop(
                    Rest,
                    xa_be_a64_peep_bump_ref(RefM, L_6),
                    FlagM,
                    Fjmps,
                    Ret1M,
                    Seen,
                    case (maps:is_key(L_6, Seen) andalso (not maps:is_key(L_6, BackM))) of
                        true -> al_put(BackM, L_6, true);
                        false -> BackM
                    end
                );
                'adr-str-x' -> L_7 = al_nth(3, Ins),
                xa_be_a64_peep_label_info_loop(
                    Rest,
                    xa_be_a64_peep_bump_ref(RefM, L_7),
                    FlagM,
                    Fjmps,
                    Ret1M,
                    Seen,
                    case maps:is_key(L_7, BackM) of
                        true -> BackM;
                        false -> al_put(BackM, L_7, true)
                    end
                );
                _ -> xa_be_a64_peep_label_info_loop(Rest, RefM, FlagM, Fjmps, Ret1M, Seen, BackM)
            end
    end.

%% Collect label reference counts (`ref-m`, saturated at 2), labels discarding NZCV flags (`flag-m`),
%% single-return labels (`ret1-m`), and back-edge/address-taken labels (`back-m`) in one linear pass.
xa_be_a64_peep_label_info_ex(Xs, RefM, FlagM, Ret1M, Seen, BackM) ->
    xa_be_a64_peep_label_info_loop(Xs, RefM, FlagM, nil, Ret1M, Seen, BackM).

%% Map an unscaled/scaled GPR or FP/SIMD load opcode to its register-offset opcode and log2 scale `(op . lsl-shift)`.
xa_be_a64_peep_load_rx_info(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-x' -> al_cons('ldr-rx', 3);
        AlCase_2 when AlCase_2 =:= 'ldur-w'; AlCase_2 =:= 'ldr-w' -> al_cons('ldr-rw', 2);
        AlCase_3 when AlCase_3 =:= 'ldursw-x'; AlCase_3 =:= 'ldrsw-x' -> al_cons('ldrsw-rx', 2);
        AlCase_4 when AlCase_4 =:= 'ldur-h'; AlCase_4 =:= 'ldr-h' -> al_cons('ldr-rh', 1);
        AlCase_5 when AlCase_5 =:= 'ldursh-x'; AlCase_5 =:= 'ldrsh-x' -> al_cons('ldrsh-rx', 1);
        AlCase_6 when AlCase_6 =:= 'ldur-b'; AlCase_6 =:= 'ldr-b' -> al_cons('ldr-rb', 0);
        AlCase_7 when AlCase_7 =:= 'ldursb-x'; AlCase_7 =:= 'ldrsb-x' -> al_cons('ldrsb-rx', 0);
        AlCase_8 when AlCase_8 =:= 'ldur-d'; AlCase_8 =:= 'ldr-d' -> al_cons('ldr-rd', 3);
        AlCase_9 when AlCase_9 =:= 'ldur-s'; AlCase_9 =:= 'ldr-s' -> al_cons('ldr-rs', 2);
        AlCase_10 when AlCase_10 =:= 'ldur-q'; AlCase_10 =:= 'ldr-q' -> al_cons('ldr-rq', 4);
        _ -> nil
    end.

%% Map an unscaled/scaled GPR or FP/SIMD store opcode to its register-offset opcode and log2 scale `(op . lsl-shift)`.
xa_be_a64_peep_store_rx_info(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x' -> al_cons('str-rx', 3);
        AlCase_2 when AlCase_2 =:= 'stur-w'; AlCase_2 =:= 'str-w' -> al_cons('str-rw', 2);
        AlCase_3 when AlCase_3 =:= 'stur-h'; AlCase_3 =:= 'str-h' -> al_cons('str-rh', 1);
        AlCase_4 when AlCase_4 =:= 'stur-b'; AlCase_4 =:= 'str-b' -> al_cons('str-rb', 0);
        AlCase_5 when AlCase_5 =:= 'stur-d'; AlCase_5 =:= 'str-d' -> al_cons('str-rd', 3);
        AlCase_6 when AlCase_6 =:= 'stur-s'; AlCase_6 =:= 'str-s' -> al_cons('str-rs', 2);
        AlCase_7 when AlCase_7 =:= 'stur-q'; AlCase_7 =:= 'str-q' -> al_cons('str-rq', 4);
        _ -> nil
    end.

%% Return true when a register-offset load/store targets an FP/SIMD register (destination/value is not a GPR).
xa_be_a64_peep_fp_rx_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'ldr-rs'; AlCase_1 =:= 'ldr-rq'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'str-rq' -> true;
        _ -> nil
    end.

%% Map an AArch64 integer load opcode to its width/signedness kind symbol (`x`/`w`/`sw`/`h`/`sh`/`b`/`sb`), or nil.
xa_be_a64_peep_load_wk(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x' -> x;
        AlCase_2 when AlCase_2 =:= 'ldr-w'; AlCase_2 =:= 'ldur-w' -> w;
        AlCase_3 when AlCase_3 =:= 'ldrsw-x'; AlCase_3 =:= 'ldursw-x' -> sw;
        AlCase_4 when AlCase_4 =:= 'ldr-h'; AlCase_4 =:= 'ldur-h' -> h;
        AlCase_5 when AlCase_5 =:= 'ldrsh-x'; AlCase_5 =:= 'ldursh-x' -> sh;
        AlCase_6 when AlCase_6 =:= 'ldr-b'; AlCase_6 =:= 'ldur-b' -> b;
        AlCase_7 when AlCase_7 =:= 'ldrsb-x'; AlCase_7 =:= 'ldursb-x' -> sb;
        _ -> nil
    end.

%% Fold `add-i`/`sub-i rd, base, imm` into an immediately following load from `[rd + off]` into `rd`, or nil.
xa_be_a64_peep_fold_add_load(Ins, Ins1) ->
    Op = al_car(Ins),
    Rd = al_nth(1, Ins),
    Base = al_nth(2, Ins),
    Imm = al_nth(3, Ins),
    Wk = xa_be_a64_peep_load_wk(al_car(Ins1)),
    case ((Wk =:= nil orelse Wk =:= []) orelse
        (not (Rd < 31)) orelse
        (not (Base < 31)) orelse
        (not (al_nth(1, Ins1) =:= Rd)) orelse
        (not (al_nth(2, Ins1) =:= Rd))) of
        true -> nil;
        false ->
            Delta = case (Op =:= 'sub-i') of
                true -> (0 - Imm);
                false -> Imm
            end,
            Sum = (Delta + al_nth(3, Ins1)),
            Sc = xa_be_a64_wk_scale(Wk),
            case ((Sum >= 0) andalso (Sum =< al_wrap((4095 * Sc))) andalso (al_mod(Sum, Sc) =:= 0)) of
                true -> [xa_be_a64_ld_scaled_op(Wk), Rd, Base, Sum];
                false -> case ((Sum >= -256) andalso (Sum =< 255)) of
                    true -> [xa_be_a64_ld_unscaled_op(Wk), Rd, Base, Sum];
                    false -> nil
                end
            end
    end.

%% Invert a conditional branch (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`) to jump to `tgt`, or nil for unconditional `al`/`nv`.
xa_be_a64_peep_invert_br(Ins, Tgt) ->
    Op = al_car(Ins),
    case Op of
        bcond -> Cc = al_nth(1, Ins),
        case (xa_be_a64_cc_code(Cc) >= 14) of
            true -> nil;
            false -> [bcond, xa_be_a64_invert_cc(Cc), Tgt]
        end;
        cbz -> [cbnz, al_nth(1, Ins), Tgt];
        cbnz -> [cbz, al_nth(1, Ins), Tgt];
        tbz -> [tbnz, al_nth(1, Ins), al_nth(2, Ins), Tgt];
        tbnz -> [tbz, al_nth(1, Ins), al_nth(2, Ins), Tgt];
        _ -> nil
    end.

%% Extract the target label of a conditional branch instruction, or nil.
xa_be_a64_peep_br_tgt(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= bcond; AlCase_1 =:= cbz; AlCase_1 =:= cbnz -> al_nth(2, Ins);
        AlCase_2 when AlCase_2 =:= tbz; AlCase_2 =:= tbnz -> al_nth(3, Ins);
        _ -> nil
    end.

%% Test whether `target-lbl` appears among consecutive leading `(lbl ...)` forms at the front of `xs`.
xa_be_a64_peep_leading_lbl_p(Xs, TargetLbl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (not (al_car(al_car(Xs)) =:= lbl)) of
            true -> nil;
            false -> case (al_nth(1, al_car(Xs)) =:= TargetLbl) of
                true -> true;
                false -> xa_be_a64_peep_leading_lbl_p(al_cdr(Xs), TargetLbl)
            end
        end
    end.

%% Test whether `ins` unconditionally overwrites all 64 bits of GPR `d` without reading `d`.
xa_be_a64_peep_kills_gpr_p(Ins, D) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'adr-ldr-w'; AlCase_1 =:= 'adr-ldr-h'; AlCase_1 =:= 'adr-ldr-b'; AlCase_1 =:= 'adrp-lbl'; AlCase_1 =:= 'adrp-add-lbl'; AlCase_1 =:= 'adrp-ldr-lbl'; AlCase_1 =:= cset; AlCase_1 =:= 'mrs-cntvct'; AlCase_1 =:= 'mrs-tpidr'; AlCase_1 =:= 'mrs-ctr-el0'; AlCase_1 =:= 'mrs-sysreg'; AlCase_1 =:= 'fmov-xd'; AlCase_1 =:= 'fmov-xs'; AlCase_1 =:= 'fcvtzs-xd'; AlCase_1 =:= 'v-umov-b'; AlCase_1 =:= 'v-umov-h'; AlCase_1 =:= 'v-umov-s'; AlCase_1 =:= 'v-umov-d'; AlCase_1 =:= 'v-smov-b'; AlCase_1 =:= 'v-smov-h'; AlCase_1 =:= 'v-smov-s' -> (al_nth(1, Ins) =:= D);
        'mov-fp-sp' -> (D =:= 29);
        AlCase_2 when AlCase_2 =:= 'mov-rr'; AlCase_2 =:= 'mvn-r'; AlCase_2 =:= 'neg-r'; AlCase_2 =:= clz; AlCase_2 =:= rbit; AlCase_2 =:= rev; AlCase_2 =:= rev32; AlCase_2 =:= 'ror-i32'; AlCase_2 =:= 'ror-i64'; AlCase_2 =:= 'add-i'; AlCase_2 =:= 'sub-i'; AlCase_2 =:= 'add-i12'; AlCase_2 =:= 'sub-i12'; AlCase_2 =:= 'adds-i'; AlCase_2 =:= 'subs-i'; AlCase_2 =:= 'adds-i12'; AlCase_2 =:= 'subs-i12'; AlCase_2 =:= 'and-bm'; AlCase_2 =:= 'and-bm0'; AlCase_2 =:= 'orr-bm'; AlCase_2 =:= 'orr-bm0'; AlCase_2 =:= 'eor-bm'; AlCase_2 =:= 'eor-bm0'; AlCase_2 =:= ubfm; AlCase_2 =:= sbfm; AlCase_2 =:= 'ldur-x'; AlCase_2 =:= 'ldr-x'; AlCase_2 =:= 'ldur-w'; AlCase_2 =:= 'ldr-w'; AlCase_2 =:= 'ldursw-x'; AlCase_2 =:= 'ldrsw-x'; AlCase_2 =:= 'ldur-h'; AlCase_2 =:= 'ldr-h'; AlCase_2 =:= 'ldursh-x'; AlCase_2 =:= 'ldrsh-x'; AlCase_2 =:= 'ldur-b'; AlCase_2 =:= 'ldr-b'; AlCase_2 =:= 'ldursb-x'; AlCase_2 =:= 'ldrsb-x' -> ((al_nth(1, Ins) =:= D) andalso (not (al_nth(2, Ins) =:= D)));
        AlCase_3 when AlCase_3 =:= 'add-r'; AlCase_3 =:= 'sub-r'; AlCase_3 =:= 'adds-r'; AlCase_3 =:= 'subs-r'; AlCase_3 =:= 'add-r-lsl'; AlCase_3 =:= 'add-r-lsr'; AlCase_3 =:= 'add-r-asr'; AlCase_3 =:= 'sub-r-lsl'; AlCase_3 =:= 'sub-r-lsr'; AlCase_3 =:= 'sub-r-asr'; AlCase_3 =:= 'and-r'; AlCase_3 =:= 'bic-r'; AlCase_3 =:= 'orr-r'; AlCase_3 =:= 'eor-r'; AlCase_3 =:= 'orn-r'; AlCase_3 =:= 'and-r-lsl'; AlCase_3 =:= 'and-r-lsr'; AlCase_3 =:= 'and-r-asr'; AlCase_3 =:= 'orr-r-lsl'; AlCase_3 =:= 'orr-r-lsr'; AlCase_3 =:= 'orr-r-asr'; AlCase_3 =:= 'eor-r-lsl'; AlCase_3 =:= 'eor-r-lsr'; AlCase_3 =:= 'eor-r-asr'; AlCase_3 =:= mul; AlCase_3 =:= smulh; AlCase_3 =:= umulh; AlCase_3 =:= sdiv; AlCase_3 =:= udiv; AlCase_3 =:= udiv32; AlCase_3 =:= lslv; AlCase_3 =:= lsrv; AlCase_3 =:= asrv; AlCase_3 =:= rorv; AlCase_3 =:= rorv32; AlCase_3 =:= csel; AlCase_3 =:= csinc; AlCase_3 =:= csinv; AlCase_3 =:= csneg; AlCase_3 =:= 'ldr-rx'; AlCase_3 =:= 'ldr-rw'; AlCase_3 =:= 'ldrsw-rx'; AlCase_3 =:= 'ldr-rh'; AlCase_3 =:= 'ldrsh-rx'; AlCase_3 =:= 'ldr-rb'; AlCase_3 =:= 'ldrsb-rx' -> ((al_nth(1, Ins) =:= D) andalso
            (not (al_nth(2, Ins) =:= D)) andalso
            (not (al_nth(3, Ins) =:= D)));
        AlCase_4 when AlCase_4 =:= madd; AlCase_4 =:= msub -> ((al_nth(1, Ins) =:= D) andalso
            (not (al_nth(2, Ins) =:= D)) andalso
            (not (al_nth(3, Ins) =:= D)) andalso
            (not (al_nth(4, Ins) =:= D)));
        AlCase_5 when AlCase_5 =:= 'ldp-off'; AlCase_5 =:= 'ldp-post' -> (((al_nth(1, Ins) =:= D) orelse (al_nth(2, Ins) =:= D)) andalso (not (al_nth(3, Ins) =:= D)));
        AlCase_6 when AlCase_6 =:= 'adr-str-x'; AlCase_6 =:= 'adr-str-w'; AlCase_6 =:= 'adr-str-h'; AlCase_6 =:= 'adr-str-b'; AlCase_6 =:= 'adrp-str-lbl' -> ((al_nth(2, Ins) =:= D) andalso (not (al_nth(1, Ins) =:= D)));
        _ -> nil
    end.

%% Fold `(mov-rr d s)` directly into a following instruction that unconditionally overwrites all 64 bits of `d`.
xa_be_a64_peep_fold_mov_op(D, S, Ins1) ->
    Op1 = al_car(Ins1),
    case Op1 of
        AlCase_1 when AlCase_1 =:= 'mvn-r'; AlCase_1 =:= 'neg-r'; AlCase_1 =:= clz; AlCase_1 =:= rbit; AlCase_1 =:= rev; AlCase_1 =:= rev32 -> case ((al_nth(1, Ins1) =:= D) andalso (al_nth(2, Ins1) =:= D)) of
            true -> [Op1, D, S];
            false -> nil
        end;
        AlCase_2 when AlCase_2 =:= 'add-i'; AlCase_2 =:= 'sub-i'; AlCase_2 =:= 'add-i12'; AlCase_2 =:= 'sub-i12'; AlCase_2 =:= 'adds-i'; AlCase_2 =:= 'subs-i'; AlCase_2 =:= 'adds-i12'; AlCase_2 =:= 'subs-i12'; AlCase_2 =:= 'ror-i32'; AlCase_2 =:= 'ror-i64'; AlCase_2 =:= 'ldur-x'; AlCase_2 =:= 'ldr-x'; AlCase_2 =:= 'ldur-w'; AlCase_2 =:= 'ldr-w'; AlCase_2 =:= 'ldursw-x'; AlCase_2 =:= 'ldrsw-x'; AlCase_2 =:= 'ldur-h'; AlCase_2 =:= 'ldr-h'; AlCase_2 =:= 'ldursh-x'; AlCase_2 =:= 'ldrsh-x'; AlCase_2 =:= 'ldur-b'; AlCase_2 =:= 'ldr-b'; AlCase_2 =:= 'ldursb-x'; AlCase_2 =:= 'ldrsb-x' -> case ((al_nth(1, Ins1) =:= D) andalso (al_nth(2, Ins1) =:= D)) of
            true -> [Op1, D, S, al_nth(3, Ins1)];
            false -> nil
        end;
        AlCase_3 when AlCase_3 =:= 'and-bm'; AlCase_3 =:= 'and-bm0'; AlCase_3 =:= 'orr-bm'; AlCase_3 =:= 'orr-bm0'; AlCase_3 =:= 'eor-bm'; AlCase_3 =:= 'eor-bm0'; AlCase_3 =:= ubfm; AlCase_3 =:= sbfm -> case ((al_nth(1, Ins1) =:= D) andalso (al_nth(2, Ins1) =:= D)) of
            true -> [Op1, D, S, al_nth(3, Ins1), al_nth(4, Ins1)];
            false -> nil
        end;
        AlCase_4 when AlCase_4 =:= 'add-r'; AlCase_4 =:= 'sub-r'; AlCase_4 =:= 'adds-r'; AlCase_4 =:= 'subs-r'; AlCase_4 =:= 'and-r'; AlCase_4 =:= 'bic-r'; AlCase_4 =:= 'orr-r'; AlCase_4 =:= 'eor-r'; AlCase_4 =:= 'orn-r'; AlCase_4 =:= mul; AlCase_4 =:= smulh; AlCase_4 =:= umulh; AlCase_4 =:= sdiv; AlCase_4 =:= udiv; AlCase_4 =:= udiv32; AlCase_4 =:= lslv; AlCase_4 =:= lsrv; AlCase_4 =:= asrv; AlCase_4 =:= rorv; AlCase_4 =:= rorv32 -> case ((al_nth(1, Ins1) =:= D) andalso ((al_nth(2, Ins1) =:= D) orelse (al_nth(3, Ins1) =:= D))) of
            true ->
                xa_be_leaf_keep_div_tag(
                    Ins1,
                    [
                        Op1,
                        D,
                        case (al_nth(2, Ins1) =:= D) of
                            true -> S;
                            false -> al_nth(2, Ins1)
                        end,
                        case (al_nth(3, Ins1) =:= D) of
                            true -> S;
                            false -> al_nth(3, Ins1)
                        end
                    ]
                );
            false -> nil
        end;
        AlCase_5 when AlCase_5 =:= 'add-r-lsl'; AlCase_5 =:= 'add-r-lsr'; AlCase_5 =:= 'add-r-asr'; AlCase_5 =:= 'sub-r-lsl'; AlCase_5 =:= 'sub-r-lsr'; AlCase_5 =:= 'sub-r-asr'; AlCase_5 =:= 'and-r-lsl'; AlCase_5 =:= 'and-r-lsr'; AlCase_5 =:= 'and-r-asr'; AlCase_5 =:= 'orr-r-lsl'; AlCase_5 =:= 'orr-r-lsr'; AlCase_5 =:= 'orr-r-asr'; AlCase_5 =:= 'eor-r-lsl'; AlCase_5 =:= 'eor-r-lsr'; AlCase_5 =:= 'eor-r-asr'; AlCase_5 =:= csel; AlCase_5 =:= csinc; AlCase_5 =:= csinv; AlCase_5 =:= csneg; AlCase_5 =:= 'ldr-rx'; AlCase_5 =:= 'ldr-rw'; AlCase_5 =:= 'ldrsw-rx'; AlCase_5 =:= 'ldr-rh'; AlCase_5 =:= 'ldrsh-rx'; AlCase_5 =:= 'ldr-rb'; AlCase_5 =:= 'ldrsb-rx' -> case ((al_nth(1, Ins1) =:= D) andalso ((al_nth(2, Ins1) =:= D) orelse (al_nth(3, Ins1) =:= D))) of
            true ->
                [
                    Op1,
                    D,
                    case (al_nth(2, Ins1) =:= D) of
                        true -> S;
                        false -> al_nth(2, Ins1)
                    end,
                    case (al_nth(3, Ins1) =:= D) of
                        true -> S;
                        false -> al_nth(3, Ins1)
                    end,
                    al_nth(4, Ins1)
                ];
            false -> nil
        end;
        AlCase_6 when AlCase_6 =:= madd; AlCase_6 =:= msub -> case ((al_nth(1, Ins1) =:= D) andalso
            ((al_nth(2, Ins1) =:= D) orelse (al_nth(3, Ins1) =:= D) orelse (al_nth(4, Ins1) =:= D))) of
            true ->
                [
                    Op1,
                    D,
                    case (al_nth(2, Ins1) =:= D) of
                        true -> S;
                        false -> al_nth(2, Ins1)
                    end,
                    case (al_nth(3, Ins1) =:= D) of
                        true -> S;
                        false -> al_nth(3, Ins1)
                    end,
                    case (al_nth(4, Ins1) =:= D) of
                        true -> S;
                        false -> al_nth(4, Ins1)
                    end
                ];
            false -> nil
        end;
        _ -> nil
    end.

%% Return true when straight-line instruction `ins` definitely does not read GPR `d`.
xa_be_a64_peep_not_reads_gpr_p(Ins, D) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'adr-ldr-w'; AlCase_1 =:= 'adr-ldr-h'; AlCase_1 =:= 'adr-ldr-b'; AlCase_1 =:= 'adrp-lbl'; AlCase_1 =:= 'adrp-add-lbl'; AlCase_1 =:= 'adrp-ldr-lbl'; AlCase_1 =:= cset; AlCase_1 =:= nop; AlCase_1 =:= yield; AlCase_1 =:= clrex; AlCase_1 =:= 'dmb-ish'; AlCase_1 =:= 'dmb-osh'; AlCase_1 =:= 'dmb-ishld'; AlCase_1 =:= 'dmb-oshld'; AlCase_1 =:= 'dsb-ish'; AlCase_1 =:= 'dsb-ishst'; AlCase_1 =:= 'dsb-sy'; AlCase_1 =:= isb; AlCase_1 =:= 'mrs-cntvct'; AlCase_1 =:= 'mrs-tpidr'; AlCase_1 =:= 'mrs-ctr-el0'; AlCase_1 =:= 'mrs-sysreg'; AlCase_1 =:= 'fmov-xd'; AlCase_1 =:= 'fmov-xs'; AlCase_1 =:= 'fcvtzs-xd'; AlCase_1 =:= 'v-umov-b'; AlCase_1 =:= 'v-umov-h'; AlCase_1 =:= 'v-umov-s'; AlCase_1 =:= 'v-umov-d'; AlCase_1 =:= 'v-smov-b'; AlCase_1 =:= 'v-smov-h'; AlCase_1 =:= 'v-smov-s'; AlCase_1 =:= 'fadd-d'; AlCase_1 =:= 'fsub-d'; AlCase_1 =:= 'fmul-d'; AlCase_1 =:= 'fdiv-d'; AlCase_1 =:= 'fsqrt-d'; AlCase_1 =:= 'frintm-d'; AlCase_1 =:= 'frintp-d'; AlCase_1 =:= 'frintz-d'; AlCase_1 =:= 'fmadd-d'; AlCase_1 =:= 'fmsub-d'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcsel-d'; AlCase_1 =:= 'fmov-dd'; AlCase_1 =:= 'fmov-di'; AlCase_1 =:= 'fadd-s'; AlCase_1 =:= 'fsub-s'; AlCase_1 =:= 'fmul-s'; AlCase_1 =:= 'fdiv-s'; AlCase_1 =:= 'fsqrt-s'; AlCase_1 =:= 'fmadd-s'; AlCase_1 =:= 'fmsub-s'; AlCase_1 =:= 'fcmp-s'; AlCase_1 =:= 'fmov-ss'; AlCase_1 =:= 'fcvt-ds'; AlCase_1 =:= 'fcvt-sd'; AlCase_1 =:= 'fcvt-sh'; AlCase_1 =:= 'fcvt-hs'; AlCase_1 =:= 'v-mov'; AlCase_1 =:= 'v-movi0'; AlCase_1 =:= 'v-add'; AlCase_1 =:= 'v-sub'; AlCase_1 =:= 'v-mul'; AlCase_1 =:= 'v-mla'; AlCase_1 =:= 'v-smin'; AlCase_1 =:= 'v-smax'; AlCase_1 =:= 'v-cmeq'; AlCase_1 =:= 'v-cmgt'; AlCase_1 =:= 'v-fadd'; AlCase_1 =:= 'v-fsub'; AlCase_1 =:= 'v-fmul'; AlCase_1 =:= 'v-fdiv'; AlCase_1 =:= 'v-fsqrt'; AlCase_1 =:= 'v-fmla'; AlCase_1 =:= 'v-fmls'; AlCase_1 =:= 'v-fcmeq'; AlCase_1 =:= 'v-fcmgt'; AlCase_1 =:= 'v-orr'; AlCase_1 =:= 'v-and'; AlCase_1 =:= 'v-eor'; AlCase_1 =:= 'v-bsl'; AlCase_1 =:= 'v-ushr'; AlCase_1 =:= 'v-usra'; AlCase_1 =:= 'v-addv'; AlCase_1 =:= 'v-sminv'; AlCase_1 =:= 'v-smaxv'; AlCase_1 =:= 'v-dup-elt'; AlCase_1 =:= 'v-fcvtl'; AlCase_1 =:= 'v-fcvtl2'; AlCase_1 =:= 'v-fcvtl-h'; AlCase_1 =:= 'v-fcvtl2-h'; AlCase_1 =:= 'v-fcvtn-h'; AlCase_1 =:= 'v-fcvtn2-h'; AlCase_1 =:= 'v-sxtl'; AlCase_1 =:= 'v-addp-d'; AlCase_1 =:= 'v-faddp-d'; AlCase_1 =:= 'v-dup-s'; AlCase_1 =:= 'v-dup-d'; AlCase_1 =:= 'cnt-8b'; AlCase_1 =:= 'addv-8b'; AlCase_1 =:= 'v-rev32'; AlCase_1 =:= 'v-smull-h8'; AlCase_1 =:= 'v-smull2-h8'; AlCase_1 =:= 'v-smull-s4'; AlCase_1 =:= 'v-smull2-s4'; AlCase_1 =:= 'v-addp-s4'; AlCase_1 =:= 'v-saddlp-s4'; AlCase_1 =:= 'v-sdot-s4' -> true;
        AlCase_2 when AlCase_2 =:= 'mov-fp-sp'; AlCase_2 =:= 'sub-sp'; AlCase_2 =:= 'add-sp' -> (not (D =:= 31));
        'mov-sp-fp' -> (not (D =:= 29));
        'sub-sp-r' -> ((not (D =:= 31)) andalso (not (al_nth(1, Ins) =:= D)));
        movk -> (not (al_nth(1, Ins) =:= D));
        AlCase_3 when AlCase_3 =:= 'mov-rr'; AlCase_3 =:= 'mvn-r'; AlCase_3 =:= 'neg-r'; AlCase_3 =:= clz; AlCase_3 =:= rbit; AlCase_3 =:= rev; AlCase_3 =:= rev32; AlCase_3 =:= 'ror-i32'; AlCase_3 =:= 'ror-i64'; AlCase_3 =:= 'add-i'; AlCase_3 =:= 'sub-i'; AlCase_3 =:= 'add-i12'; AlCase_3 =:= 'sub-i12'; AlCase_3 =:= 'adds-i'; AlCase_3 =:= 'subs-i'; AlCase_3 =:= 'adds-i12'; AlCase_3 =:= 'subs-i12'; AlCase_3 =:= 'and-bm'; AlCase_3 =:= 'and-bm0'; AlCase_3 =:= 'orr-bm'; AlCase_3 =:= 'orr-bm0'; AlCase_3 =:= 'eor-bm'; AlCase_3 =:= 'eor-bm0'; AlCase_3 =:= ubfm; AlCase_3 =:= sbfm; AlCase_3 =:= 'fmov-dx'; AlCase_3 =:= 'fmov-sx'; AlCase_3 =:= 'scvtf-dx'; AlCase_3 =:= 'ldur-x'; AlCase_3 =:= 'ldr-x'; AlCase_3 =:= 'ldur-w'; AlCase_3 =:= 'ldr-w'; AlCase_3 =:= 'ldursw-x'; AlCase_3 =:= 'ldrsw-x'; AlCase_3 =:= 'ldur-h'; AlCase_3 =:= 'ldr-h'; AlCase_3 =:= 'ldursh-x'; AlCase_3 =:= 'ldrsh-x'; AlCase_3 =:= 'ldur-b'; AlCase_3 =:= 'ldr-b'; AlCase_3 =:= 'ldursb-x'; AlCase_3 =:= 'ldrsb-x'; AlCase_3 =:= 'ldar-x'; AlCase_3 =:= 'ldar-w'; AlCase_3 =:= 'ldar-h'; AlCase_3 =:= 'ldar-b'; AlCase_3 =:= 'ldaxr-x'; AlCase_3 =:= 'ldaxr-w'; AlCase_3 =:= 'ldaxr-h'; AlCase_3 =:= 'ldaxr-b' -> (not (al_nth(2, Ins) =:= D));
        'v-dup-gpr' -> (not (al_nth(3, Ins) =:= D));
        AlCase_4 when AlCase_4 =:= 'add-r'; AlCase_4 =:= 'sub-r'; AlCase_4 =:= 'adds-r'; AlCase_4 =:= 'subs-r'; AlCase_4 =:= 'and-r'; AlCase_4 =:= 'bic-r'; AlCase_4 =:= 'orr-r'; AlCase_4 =:= 'eor-r'; AlCase_4 =:= 'orn-r'; AlCase_4 =:= mul; AlCase_4 =:= smulh; AlCase_4 =:= umulh; AlCase_4 =:= sdiv; AlCase_4 =:= udiv; AlCase_4 =:= udiv32; AlCase_4 =:= lslv; AlCase_4 =:= lsrv; AlCase_4 =:= asrv; AlCase_4 =:= rorv; AlCase_4 =:= rorv32; AlCase_4 =:= 'add-r-lsl'; AlCase_4 =:= 'add-r-lsr'; AlCase_4 =:= 'add-r-asr'; AlCase_4 =:= 'sub-r-lsl'; AlCase_4 =:= 'sub-r-lsr'; AlCase_4 =:= 'sub-r-asr'; AlCase_4 =:= 'and-r-lsl'; AlCase_4 =:= 'and-r-lsr'; AlCase_4 =:= 'and-r-asr'; AlCase_4 =:= 'orr-r-lsl'; AlCase_4 =:= 'orr-r-lsr'; AlCase_4 =:= 'orr-r-asr'; AlCase_4 =:= 'eor-r-lsl'; AlCase_4 =:= 'eor-r-lsr'; AlCase_4 =:= 'eor-r-asr'; AlCase_4 =:= csel; AlCase_4 =:= csinc; AlCase_4 =:= csinv; AlCase_4 =:= csneg; AlCase_4 =:= 'ldr-rx'; AlCase_4 =:= 'ldr-rw'; AlCase_4 =:= 'ldrsw-rx'; AlCase_4 =:= 'ldr-rh'; AlCase_4 =:= 'ldrsh-rx'; AlCase_4 =:= 'ldr-rb'; AlCase_4 =:= 'ldrsb-rx'; AlCase_4 =:= 'ldr-rd'; AlCase_4 =:= 'ldr-rs'; AlCase_4 =:= 'ldr-rq'; AlCase_4 =:= 'str-rd'; AlCase_4 =:= 'str-rs'; AlCase_4 =:= 'str-rq'; AlCase_4 =:= 'stlxr-x'; AlCase_4 =:= 'stlxr-w'; AlCase_4 =:= 'stlxr-h'; AlCase_4 =:= 'stlxr-b' -> ((not (al_nth(2, Ins) =:= D)) andalso (not (al_nth(3, Ins) =:= D)));
        AlCase_5 when AlCase_5 =:= madd; AlCase_5 =:= msub -> ((not (al_nth(2, Ins) =:= D)) andalso
            (not (al_nth(3, Ins) =:= D)) andalso
            (not (al_nth(4, Ins) =:= D)));
        AlCase_6 when AlCase_6 =:= 'cmp-i'; AlCase_6 =:= 'cmn-i'; AlCase_6 =:= 'cmp-i12'; AlCase_6 =:= 'cmn-i12'; AlCase_6 =:= 'ccmp-i'; AlCase_6 =:= 'tst-bm'; AlCase_6 =:= 'tst-bm0'; AlCase_6 =:= 'adr-str-x'; AlCase_6 =:= 'adr-str-w'; AlCase_6 =:= 'adr-str-h'; AlCase_6 =:= 'adr-str-b'; AlCase_6 =:= 'adrp-str-lbl' -> (not (al_nth(1, Ins) =:= D));
        AlCase_7 when AlCase_7 =:= 'cmp-r'; AlCase_7 =:= 'cmp-sp'; AlCase_7 =:= 'cmp-r-asr63'; AlCase_7 =:= 'cmp-r-lsl'; AlCase_7 =:= 'cmp-r-lsr'; AlCase_7 =:= 'cmp-r-asr'; AlCase_7 =:= 'tst-r'; AlCase_7 =:= 'tst-r-lsl'; AlCase_7 =:= 'tst-r-lsr'; AlCase_7 =:= 'tst-r-asr' -> ((not (al_nth(1, Ins) =:= D)) andalso (not (al_nth(2, Ins) =:= D)));
        AlCase_8 when AlCase_8 =:= 'stur-x'; AlCase_8 =:= 'str-x'; AlCase_8 =:= 'stur-w'; AlCase_8 =:= 'str-w'; AlCase_8 =:= 'stur-h'; AlCase_8 =:= 'str-h'; AlCase_8 =:= 'stur-b'; AlCase_8 =:= 'str-b'; AlCase_8 =:= 'stlr-x'; AlCase_8 =:= 'stlr-w'; AlCase_8 =:= 'stlr-h'; AlCase_8 =:= 'stlr-b' -> ((not (al_nth(1, Ins) =:= D)) andalso (not (al_nth(2, Ins) =:= D)));
        AlCase_9 when AlCase_9 =:= 'str-rx'; AlCase_9 =:= 'str-rw'; AlCase_9 =:= 'str-rh'; AlCase_9 =:= 'str-rb' -> ((not (al_nth(1, Ins) =:= D)) andalso
            (not (al_nth(2, Ins) =:= D)) andalso
            (not (al_nth(3, Ins) =:= D)));
        AlCase_10 when AlCase_10 =:= 'ldur-d'; AlCase_10 =:= 'ldr-d'; AlCase_10 =:= 'ldur-s'; AlCase_10 =:= 'ldr-s'; AlCase_10 =:= 'ldur-q'; AlCase_10 =:= 'ldr-q'; AlCase_10 =:= 'stur-d'; AlCase_10 =:= 'str-d'; AlCase_10 =:= 'stur-s'; AlCase_10 =:= 'str-s'; AlCase_10 =:= 'stur-q'; AlCase_10 =:= 'str-q' -> (not (al_nth(2, Ins) =:= D));
        AlCase_11 when AlCase_11 =:= 'stp-off'; AlCase_11 =:= 'stp-pre' -> ((not (al_nth(1, Ins) =:= D)) andalso
            (not (al_nth(2, Ins) =:= D)) andalso
            (not (al_nth(3, Ins) =:= D)));
        AlCase_12 when AlCase_12 =:= 'ldp-off'; AlCase_12 =:= 'ldp-post'; AlCase_12 =:= 'stp-d-off'; AlCase_12 =:= 'ldp-d-off'; AlCase_12 =:= 'stp-q-off'; AlCase_12 =:= 'ldp-q-off' -> (not (al_nth(3, Ins) =:= D));
        _ -> nil
    end.

%% Prove GPR `d` is dead before being read within `fuel` steps (overwritten, or caller-saved temp x12..x17 reaching bl/ret/tail-b).
xa_be_a64_peep_gpr_dead_in_p(Xs, D, Fuel) ->
    TmpP = ((D >= 12) andalso (D =< 17)),
    case (Xs =:= nil orelse Xs =:= []) of
        true -> ((D =:= 16) orelse (D =:= 17));
        false -> case (Fuel =< 0) of
            true -> nil;
            false -> Ins = al_car(Xs),
            Op = al_car(Ins),
            case al_truthy(xa_be_a64_peep_kills_gpr_p(Ins, D)) of
                true -> true;
                false -> case (al_truthy(TmpP) andalso
                    ((Op =:= bl) orelse
                        (Op =:= ret) orelse
                        ((Op =:= b) andalso (not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))))))) of
                    true -> true;
                    false -> case al_truthy(xa_be_a64_peep_not_reads_gpr_p(Ins, D)) of
                        true -> xa_be_a64_peep_gpr_dead_in_p(al_cdr(Xs), D, al_wrap((Fuel - 1)));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Fold `(mov-rr d s)` on scratch `x16`/`x17` into a following load/store mentioning `d` when `d` is proven dead.
xa_be_a64_peep_fold_mov_mem(D, S, Ins1, Rest) ->
    case (not ((D =:= 16) orelse (D =:= 17))) of
        true -> nil;
        false ->
            Op1 = al_car(Ins1),
            case Op1 of
                AlCase_1 when AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldur-s'; AlCase_1 =:= 'ldr-s'; AlCase_1 =:= 'ldur-q'; AlCase_1 =:= 'ldr-q'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'str-q' -> case ((al_nth(2, Ins1) =:= D) andalso al_truthy(xa_be_a64_peep_gpr_dead_in_p(Rest, D, 4))) of
                    true -> [Op1, al_nth(1, Ins1), S, al_nth(3, Ins1)];
                    false -> nil
                end;
                AlCase_2 when AlCase_2 =:= 'stur-x'; AlCase_2 =:= 'str-x'; AlCase_2 =:= 'stur-w'; AlCase_2 =:= 'str-w'; AlCase_2 =:= 'stur-h'; AlCase_2 =:= 'str-h'; AlCase_2 =:= 'stur-b'; AlCase_2 =:= 'str-b' -> case (((al_nth(1, Ins1) =:= D) orelse (al_nth(2, Ins1) =:= D)) andalso
                    al_truthy(xa_be_a64_peep_gpr_dead_in_p(Rest, D, 4))) of
                    true ->
                        [
                            Op1,
                            case (al_nth(1, Ins1) =:= D) of
                                true -> S;
                                false -> al_nth(1, Ins1)
                            end,
                            case (al_nth(2, Ins1) =:= D) of
                                true -> S;
                                false -> al_nth(2, Ins1)
                            end,
                            al_nth(3, Ins1)
                        ];
                    false -> nil
                end;
                _ -> nil
            end
    end.

%% Retarget a 3-address GPR-defining instruction directly to `rd2` when followed by `mov-rr rd2 rd; <kills rd>`.
xa_be_a64_peep_try_retarget(Ins, R1) ->
    case (not ((is_list(R1) andalso R1 =/= []) andalso
        (al_car(al_car(R1)) =:= 'mov-rr') andalso
        al_pairp(al_cdr(R1)))) of
        true -> nil;
        false ->
            Rd = al_nth(1, Ins),
            Mv = al_car(R1),
            Rd2 = al_nth(1, Mv),
            Ms = al_nth(2, Mv),
            case ((Rd < 31) andalso
                (not (Rd =:= 29)) andalso
                (Ms =:= Rd) andalso
                (Rd2 < 31) andalso
                (not (Rd2 =:= 29)) andalso
                (not (Rd2 =:= Rd)) andalso
                (not (al_truthy(xa_be_a64_in_list_p(al_car(Ins), ['ldr-x', 'ldr-w', 'ldrsw-x', 'ldr-b'])) andalso
                    (al_nth(2, Ins) =:= 29) andalso
                    is_number(al_nth(3, Ins)) andalso
                    (al_nth(3, Ins) >= 16))) andalso
                al_truthy(xa_be_a64_peep_kills_gpr_p(al_car(al_cdr(R1)), Rd))) of
                true -> [al_car(Ins) | al_cons(Rd2, al_cdr(al_cdr(Ins)))];
                false -> nil
            end
    end.

%% True when `ins` unconditionally overwrites scalar FP register `d` without reading it.
xa_be_a64_peep_kills_fpr_p(Ins, D) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'fmov-di'; AlCase_1 =:= 'fmov-dx'; AlCase_1 =:= 'fmov-sx'; AlCase_1 =:= 'scvtf-dx'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldr-s'; AlCase_1 =:= 'ldur-s' -> (al_nth(1, Ins) =:= D);
        AlCase_2 when AlCase_2 =:= 'fmov-dd'; AlCase_2 =:= 'fmov-ss'; AlCase_2 =:= 'fsqrt-d'; AlCase_2 =:= 'frintm-d'; AlCase_2 =:= 'frintp-d'; AlCase_2 =:= 'frintz-d'; AlCase_2 =:= 'fsqrt-s'; AlCase_2 =:= 'fcvt-ds'; AlCase_2 =:= 'fcvt-sd' -> ((al_nth(1, Ins) =:= D) andalso (not (al_nth(2, Ins) =:= D)));
        AlCase_3 when AlCase_3 =:= 'fadd-d'; AlCase_3 =:= 'fsub-d'; AlCase_3 =:= 'fmul-d'; AlCase_3 =:= 'fdiv-d'; AlCase_3 =:= 'fadd-s'; AlCase_3 =:= 'fsub-s'; AlCase_3 =:= 'fmul-s'; AlCase_3 =:= 'fdiv-s' -> ((al_nth(1, Ins) =:= D) andalso
            (not (al_nth(2, Ins) =:= D)) andalso
            (not (al_nth(3, Ins) =:= D)));
        AlCase_4 when AlCase_4 =:= 'fmadd-d'; AlCase_4 =:= 'fmsub-d'; AlCase_4 =:= 'fmadd-s'; AlCase_4 =:= 'fmsub-s' -> ((al_nth(1, Ins) =:= D) andalso
            (not (al_nth(2, Ins) =:= D)) andalso
            (not (al_nth(3, Ins) =:= D)) andalso
            (not (al_nth(4, Ins) =:= D)));
        _ -> nil
    end.

%% Retarget pure FP producer `(fop rd ...)` directly into `rd2` when followed by `(fmov-dd/ss rd2 rd)` and `rd` is immediately killed.
xa_be_a64_peep_try_fp_retarget(Ins, R1) ->
    case (not ((is_list(R1) andalso R1 =/= []) andalso al_pairp(al_cdr(R1)))) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            Mv = al_car(R1),
            Mop = al_car(Mv),
            IsD = case Op of
                AlCase_1 when AlCase_1 =:= 'fadd-d'; AlCase_1 =:= 'fsub-d'; AlCase_1 =:= 'fmul-d'; AlCase_1 =:= 'fdiv-d'; AlCase_1 =:= 'fsqrt-d'; AlCase_1 =:= 'frintm-d'; AlCase_1 =:= 'frintp-d'; AlCase_1 =:= 'frintz-d'; AlCase_1 =:= 'fmadd-d'; AlCase_1 =:= 'fmsub-d'; AlCase_1 =:= 'fcvt-ds' -> true;
                _ -> nil
            end,
            IsS = case Op of
                AlCase_2 when AlCase_2 =:= 'fadd-s'; AlCase_2 =:= 'fsub-s'; AlCase_2 =:= 'fmul-s'; AlCase_2 =:= 'fdiv-s'; AlCase_2 =:= 'fsqrt-s'; AlCase_2 =:= 'fmadd-s'; AlCase_2 =:= 'fmsub-s'; AlCase_2 =:= 'fcvt-sd' -> true;
                _ -> nil
            end,
            OkMv = case case al_truthy(IsD) of true -> (Mop =:= 'fmov-dd'); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(IsS) of true -> (Mop =:= 'fmov-ss'); false -> nil end
            end,
            case (not al_truthy(OkMv)) of
                true -> nil;
                false ->
                    Rd = al_nth(1, Ins),
                    Rd2 = al_nth(1, Mv),
                    Ms = al_nth(2, Mv),
                    case ((Ms =:= Rd) andalso
                        (not (Rd2 =:= Rd)) andalso
                        al_truthy(xa_be_a64_peep_kills_fpr_p(al_car(al_cdr(R1)), Rd))) of
                        true -> [Op | al_cons(Rd2, al_cdr(al_cdr(Ins)))];
                        false -> nil
                    end
            end
    end.

%% Fold two consecutive `add-i`/`sub-i` instructions writing GPR `d < 29` when their combined delta fits in `[-4095, 4095]`.
xa_be_a64_peep_fold_add_add(Ins, Ins1) ->
    Op2 = al_car(Ins1),
    case (not ((Op2 =:= 'add-i') orelse (Op2 =:= 'sub-i'))) of
        true -> nil;
        false ->
            D = al_nth(1, Ins),
            Base = al_nth(2, Ins),
            case ((not (D < 29)) orelse
                (not (Base < 29)) orelse
                (not (al_nth(1, Ins1) =:= D)) orelse
                (not (al_nth(2, Ins1) =:= D))) of
                true -> nil;
                false ->
                    D1 = case (al_car(Ins) =:= 'sub-i') of
                        true -> al_wrap((0 - al_nth(3, Ins)));
                        false -> al_nth(3, Ins)
                    end,
                    D2 = case (Op2 =:= 'sub-i') of
                        true -> al_wrap((0 - al_nth(3, Ins1)));
                        false -> al_nth(3, Ins1)
                    end,
                    Tot = al_wrap((D1 + D2)),
                    case (Tot =:= 0) of
                        true -> case (D =:= Base) of
                            true -> nop;
                            false -> ['mov-rr', D, Base]
                        end;
                        false -> case ((Tot > 0) andalso (Tot =< 4095)) of
                            true -> ['add-i', D, Base, Tot];
                            false -> case ((Tot < 0) andalso (Tot >= -4095)) of
                                true -> ['sub-i', D, Base, al_wrap((0 - Tot))];
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% Fold `(mul d rn rm)` + `(add-r/sub-r xd ...)` into single-instruction `madd`/`msub` when `d` is overwritten or dead in `rest`.
xa_be_a64_peep_fold_mul_add_ex(Ins, Ins1, Rest) ->
    D = al_nth(1, Ins),
    Op1 = al_car(Ins1),
    case ((not (D < 31)) orelse (D =:= 29) orelse (not ((Op1 =:= 'add-r') orelse (Op1 =:= 'sub-r')))) of
        true -> nil;
        false ->
            Xd = al_nth(1, Ins1),
            A = al_nth(2, Ins1),
            B = al_nth(3, Ins1),
            case ((not (Xd < 31)) orelse
                (Xd =:= 29) orelse
                (not ((Xd =:= D) orelse al_truthy(xa_be_a64_peep_gpr_dead_in_p(Rest, D, 16))))) of
                true -> nil;
                false -> case (Op1 =:= 'add-r') of
                    true -> case ((A =:= D) andalso (not (B =:= D)) andalso (B < 31)) of
                        true -> [madd, Xd, al_nth(2, Ins), al_nth(3, Ins), B];
                        false -> case ((B =:= D) andalso (not (A =:= D)) andalso (A < 31)) of
                            true -> [madd, Xd, al_nth(2, Ins), al_nth(3, Ins), A];
                            false -> nil
                        end
                    end;
                    false -> case ((B =:= D) andalso (not (A =:= D)) andalso (A < 31)) of
                        true -> [msub, Xd, al_nth(2, Ins), al_nth(3, Ins), A];
                        false -> nil
                    end
                end
            end
    end.

%% Map unshifted 3-reg ALU/logical op + shift kind (`lsl`/`lsr`/`asr`) to shifted-register mnemonic.
xa_be_a64_peep_sh_op(Op1, Sk) ->
    case Op1 of
        'add-r' -> case Sk of
            lsl -> 'add-r-lsl';
            lsr -> 'add-r-lsr';
            _ -> 'add-r-asr'
        end;
        'sub-r' -> case Sk of
            lsl -> 'sub-r-lsl';
            lsr -> 'sub-r-lsr';
            _ -> 'sub-r-asr'
        end;
        'and-r' -> case Sk of
            lsl -> 'and-r-lsl';
            lsr -> 'and-r-lsr';
            _ -> 'and-r-asr'
        end;
        'orr-r' -> case Sk of
            lsl -> 'orr-r-lsl';
            lsr -> 'orr-r-lsr';
            _ -> 'orr-r-asr'
        end;
        'eor-r' -> case Sk of
            lsl -> 'eor-r-lsl';
            lsr -> 'eor-r-lsr';
            _ -> 'eor-r-asr'
        end;
        _ -> nil
    end.

%% Map unshifted 2-reg compare/test op + shift kind (`lsl`/`lsr`/`asr`) to shifted-register mnemonic.
xa_be_a64_peep_sh_cmp_op(Op1, Sk) ->
    case Op1 of
        'cmp-r' -> case Sk of
            lsl -> 'cmp-r-lsl';
            lsr -> 'cmp-r-lsr';
            _ -> 'cmp-r-asr'
        end;
        'tst-r' -> case Sk of
            lsl -> 'tst-r-lsl';
            lsr -> 'tst-r-lsr';
            _ -> 'tst-r-asr'
        end;
        _ -> nil
    end.

%% Core shift + ALU/compare fusion when `d-dead-p` proves the shifted temp `d` is dead after `ins1` (or overwritten).
xa_be_a64_peep_fold_shift_alu_core(Ins, Ins1, DDeadP) ->
    Op0 = al_car(Ins),
    D = al_nth(1, Ins),
    Rn = al_nth(2, Ins),
    Immr = al_nth(3, Ins),
    Imms = al_nth(4, Ins),
    Op1 = al_car(Ins1),
    ShInfo = case ((Op0 =:= ubfm) andalso (Imms =:= 63)) of
        true -> al_cons(lsr, Immr);
        false -> case ((Op0 =:= sbfm) andalso (Imms =:= 63)) of
            true -> al_cons(asr, Immr);
            false -> case ((Op0 =:= ubfm) andalso (Immr >= 1) andalso (Imms =:= al_wrap((Immr - 1)))) of
                true -> al_cons(lsl, al_wrap((64 - Immr)));
                false -> nil
            end
        end
    end,
    case ((ShInfo =:= nil orelse ShInfo =:= []) orelse
        (not (D < 31)) orelse
        (D =:= 29) orelse
        (not (Rn < 31))) of
        true -> nil;
        false ->
            Mop = xa_be_a64_peep_sh_op(Op1, al_car(ShInfo)),
            case (not (Mop =:= nil orelse Mop =:= [])) of
                true ->
                    Xd = al_nth(1, Ins1),
                    A = al_nth(2, Ins1),
                    B = al_nth(3, Ins1),
                    case ((Xd < 31) andalso (not (Xd =:= 29)) andalso ((Xd =:= D) orelse al_truthy(DDeadP))) of
                        true ->
                            case ((Op1 =:= 'sub-r') andalso
                                (al_car(ShInfo) =:= lsl) andalso
                                (al_cdr(ShInfo) =:= 2) andalso
                                (A =:= D) andalso
                                (B =:= Rn) andalso
                                (not (D =:= Rn))) of
                                true -> ['add-r-lsl', Xd, Rn, Rn, 1];
                                false -> case ((B =:= D) andalso (not (A =:= D)) andalso (A < 31)) of
                                    true -> [Mop, Xd, A, Rn, al_cdr(ShInfo)];
                                    false -> case ((not (Op1 =:= 'sub-r')) andalso (A =:= D) andalso (not (B =:= D)) andalso (B < 31)) of
                                        true -> [Mop, Xd, B, Rn, al_cdr(ShInfo)];
                                        false -> nil
                                    end
                                end
                            end;
                        false -> nil
                    end;
                false ->
                    Cop = xa_be_a64_peep_sh_cmp_op(Op1, al_car(ShInfo)),
                    case ((not (Cop =:= nil orelse Cop =:= [])) andalso al_truthy(DDeadP)) of
                        true ->
                            A_1 = al_nth(1, Ins1),
                            B_1 = al_nth(2, Ins1),
                            case ((B_1 =:= D) andalso (not (A_1 =:= D)) andalso (A_1 < 31)) of
                                true -> [Cop, A_1, Rn, al_cdr(ShInfo)];
                                false -> case ((Op1 =:= 'tst-r') andalso (A_1 =:= D) andalso (not (B_1 =:= D)) andalso (B_1 < 31)) of
                                    true -> [Cop, B_1, Rn, al_cdr(ShInfo)];
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end
            end
    end.

%% Fold constant shift (`ubfm`/`sbfm`) + 3-reg ALU/logical or `cmp-r`/`tst-r` into one shifted-register instruction
%% when the shifted temp `d` is overwritten by `ins1` or proven dead in `rest`, respecting SP/XZR operand rules.
xa_be_a64_peep_fold_shift_alu_ex(Ins, Ins1, Rest) ->
    D = al_nth(1, Ins),
    Op1 = al_car(Ins1),
    Ov = ((not (Op1 =:= 'cmp-r')) andalso (not (Op1 =:= 'tst-r')) andalso (al_nth(1, Ins1) =:= D)),
    DeadP = case Ov of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (D < 31) of true -> xa_be_a64_peep_gpr_dead_in_p(Rest, D, 16); false -> nil end
    end,
    case al_truthy(DeadP) of
        true -> xa_be_a64_peep_fold_shift_alu_core(Ins, Ins1, DeadP);
        false -> nil
    end.

%% Tail-recursive filter removing extension-knowledge entries for register `r`.
xa_be_a64_peep_al_del_ext_loop(R, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            case (al_car(P) =:= R) of
                true -> xa_be_a64_peep_al_del_ext_loop(R, al_cdr(Al), Acc);
                false -> xa_be_a64_peep_al_del_ext_loop(R, al_cdr(Al), al_cons(P, Acc))
            end
    end.

%% Remove any extension-knowledge entry for register `r` from `ext-m` (zero-alloc when absent).
xa_be_a64_peep_al_del_ext(R, Al, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso
        (not al_truthy(xa_be_x64_peep_al_has_slot_off_p(R, Al)))) of
        true -> Al;
        false -> xa_be_a64_peep_al_del_ext_loop(R, Al, Acc)
    end.

%% Return known sign/zero-extension tag for `(movz _ imm hw)` when `hw = 0`, or nil.
xa_be_a64_peep_movz_ext(Imm, Hw) ->
    case (not (Hw =:= 0)) of
        true -> nil;
        false -> case (Imm =< 1) of
            true -> al_cons(zext, 0);
            false -> case (Imm =< 127) of
                true -> al_cons(zext, 6);
                false -> case (Imm =< 255) of
                    true -> al_cons(zext, 7);
                    false -> case (Imm =< 32767) of
                        true -> al_cons(zext, 14);
                        false -> al_cons(zext, 15)
                    end
                end
            end
        end
    end.

%% Return known sign-extension tag for `(movn _ imm hw)` when `hw = 0`, or nil.
xa_be_a64_peep_movn_ext(Imm, Hw) ->
    case (not (Hw =:= 0)) of
        true -> nil;
        false -> case (Imm =< 127) of
            true -> al_cons(sext, 7);
            false -> case (Imm =< 32767) of
                true -> al_cons(sext, 15);
                false -> al_cons(sext, 31)
            end
        end
    end.

%% Resolve a read GPR operand through `copy-m`, substituting an active canonical source `0..28` without extending scratch
%% lifetimes or rewriting the closure-environment register `x9` away from its inline `call.clo` tag/arity guard.
xa_be_a64_peep_cp_reg(R, CopyM) ->
    case ((CopyM =:= nil orelse CopyM =:= []) orelse (not (R < 31)) orelse (R =:= 29) orelse (R =:= 9)) of
        true -> R;
        false ->
            S = xa_air_ra_alist_get_int(R, CopyM),
            case ((not (S =:= nil orelse S =:= [])) andalso
                (S >= 0) andalso
                (S =< 28) andalso
                ((R =:= 16) orelse (R =:= 17) orelse ((not (S =:= 16)) andalso (not (S =:= 17))))) of
                true -> S;
                false -> R
            end
    end.

%% Forward-propagate active register copies from `copy-m` into read-only GPR operands of `ins`, preserving stored value
%% registers of frame stores (through `x29`, `x17` far-frame addresses, or any `fpd` x29-derived base) so cold-safepoint
%% save/reload plans keep exact register identity.
xa_be_a64_peep_copy_prop_fpd(Ins, CopyM, Fpd) ->
    case (CopyM =:= nil orelse CopyM =:= []) of
        true -> Ins;
        false ->
            Op = al_car(Ins),
            case Op of
                'mov-rr' -> S = al_nth(2, Ins),
                Ns = xa_be_a64_peep_cp_reg(S, CopyM),
                case (Ns =:= S) of
                    true -> Ins;
                    false -> ['mov-rr', al_nth(1, Ins), Ns]
                end;
                AlCase_1 when AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmp-i12'; AlCase_1 =:= 'cmn-i12'; AlCase_1 =:= cbz; AlCase_1 =:= cbnz -> A = al_nth(1, Ins),
                Na = xa_be_a64_peep_cp_reg(A, CopyM),
                case (Na =:= A) of
                    true -> Ins;
                    false -> [Op, Na, al_nth(2, Ins)]
                end;
                'ccmp-i' -> A_1 = al_nth(1, Ins),
                Na_1 = xa_be_a64_peep_cp_reg(A_1, CopyM),
                case (Na_1 =:= A_1) of
                    true -> Ins;
                    false -> ['ccmp-i', Na_1, al_nth(2, Ins), al_nth(3, Ins), al_nth(4, Ins)]
                end;
                AlCase_2 when AlCase_2 =:= 'tst-bm'; AlCase_2 =:= 'tst-bm0'; AlCase_2 =:= tbz; AlCase_2 =:= tbnz -> A_2 = al_nth(1, Ins),
                Na_2 = xa_be_a64_peep_cp_reg(A_2, CopyM),
                case (Na_2 =:= A_2) of
                    true -> Ins;
                    false -> [Op, Na_2, al_nth(2, Ins), al_nth(3, Ins)]
                end;
                AlCase_3 when AlCase_3 =:= 'cmp-r'; AlCase_3 =:= 'cmp-r-asr63'; AlCase_3 =:= 'tst-r' -> A_3 = al_nth(1, Ins),
                B = al_nth(2, Ins),
                Na_3 = xa_be_a64_peep_cp_reg(A_3, CopyM),
                Nb = xa_be_a64_peep_cp_reg(B, CopyM),
                case ((Na_3 =:= A_3) andalso (Nb =:= B)) of
                    true -> Ins;
                    false -> [Op, Na_3, Nb]
                end;
                AlCase_4 when AlCase_4 =:= 'cmp-r-lsl'; AlCase_4 =:= 'cmp-r-lsr'; AlCase_4 =:= 'cmp-r-asr'; AlCase_4 =:= 'tst-r-lsl'; AlCase_4 =:= 'tst-r-lsr'; AlCase_4 =:= 'tst-r-asr' -> A_4 = al_nth(1, Ins),
                B_1 = al_nth(2, Ins),
                Na_4 = xa_be_a64_peep_cp_reg(A_4, CopyM),
                Nb_1 = xa_be_a64_peep_cp_reg(B_1, CopyM),
                case ((Na_4 =:= A_4) andalso (Nb_1 =:= B_1)) of
                    true -> Ins;
                    false -> [Op, Na_4, Nb_1, al_nth(3, Ins)]
                end;
                'cmp-sp' -> B_2 = al_nth(2, Ins),
                Nb_2 = xa_be_a64_peep_cp_reg(B_2, CopyM),
                case (Nb_2 =:= B_2) of
                    true -> Ins;
                    false -> ['cmp-sp', al_nth(1, Ins), Nb_2]
                end;
                AlCase_5 when AlCase_5 =:= 'mvn-r'; AlCase_5 =:= 'neg-r'; AlCase_5 =:= clz; AlCase_5 =:= rbit; AlCase_5 =:= rev; AlCase_5 =:= rev32; AlCase_5 =:= 'fmov-dx'; AlCase_5 =:= 'fmov-sx'; AlCase_5 =:= 'scvtf-dx' -> A_5 = al_nth(2, Ins),
                Na_5 = xa_be_a64_peep_cp_reg(A_5, CopyM),
                case (Na_5 =:= A_5) of
                    true -> Ins;
                    false -> [Op, al_nth(1, Ins), Na_5]
                end;
                AlCase_6 when AlCase_6 =:= 'add-i'; AlCase_6 =:= 'sub-i'; AlCase_6 =:= 'add-i12'; AlCase_6 =:= 'sub-i12'; AlCase_6 =:= 'adds-i'; AlCase_6 =:= 'subs-i'; AlCase_6 =:= 'adds-i12'; AlCase_6 =:= 'subs-i12'; AlCase_6 =:= 'ror-i32'; AlCase_6 =:= 'ror-i64'; AlCase_6 =:= 'ldur-x'; AlCase_6 =:= 'ldr-x'; AlCase_6 =:= 'ldur-w'; AlCase_6 =:= 'ldr-w'; AlCase_6 =:= 'ldursw-x'; AlCase_6 =:= 'ldrsw-x'; AlCase_6 =:= 'ldur-h'; AlCase_6 =:= 'ldr-h'; AlCase_6 =:= 'ldursh-x'; AlCase_6 =:= 'ldrsh-x'; AlCase_6 =:= 'ldur-b'; AlCase_6 =:= 'ldr-b'; AlCase_6 =:= 'ldursb-x'; AlCase_6 =:= 'ldrsb-x'; AlCase_6 =:= 'ldur-d'; AlCase_6 =:= 'ldr-d'; AlCase_6 =:= 'ldur-s'; AlCase_6 =:= 'ldr-s'; AlCase_6 =:= 'ldur-q'; AlCase_6 =:= 'ldr-q'; AlCase_6 =:= 'stur-d'; AlCase_6 =:= 'str-d'; AlCase_6 =:= 'stur-s'; AlCase_6 =:= 'str-s'; AlCase_6 =:= 'stur-q'; AlCase_6 =:= 'str-q' -> A_6 = al_nth(2, Ins),
                Na_6 = xa_be_a64_peep_cp_reg(A_6, CopyM),
                case (Na_6 =:= A_6) of
                    true -> Ins;
                    false -> [Op, al_nth(1, Ins), Na_6, al_nth(3, Ins)]
                end;
                AlCase_7 when AlCase_7 =:= 'and-bm'; AlCase_7 =:= 'and-bm0'; AlCase_7 =:= 'orr-bm'; AlCase_7 =:= 'orr-bm0'; AlCase_7 =:= 'eor-bm'; AlCase_7 =:= 'eor-bm0'; AlCase_7 =:= ubfm; AlCase_7 =:= sbfm -> A_7 = al_nth(2, Ins),
                Na_7 = xa_be_a64_peep_cp_reg(A_7, CopyM),
                case (Na_7 =:= A_7) of
                    true -> Ins;
                    false -> [Op, al_nth(1, Ins), Na_7, al_nth(3, Ins), al_nth(4, Ins)]
                end;
                AlCase_8 when AlCase_8 =:= 'add-r'; AlCase_8 =:= 'sub-r'; AlCase_8 =:= 'adds-r'; AlCase_8 =:= 'subs-r'; AlCase_8 =:= 'and-r'; AlCase_8 =:= 'bic-r'; AlCase_8 =:= 'orr-r'; AlCase_8 =:= 'eor-r'; AlCase_8 =:= 'orn-r'; AlCase_8 =:= mul; AlCase_8 =:= smulh; AlCase_8 =:= umulh; AlCase_8 =:= sdiv; AlCase_8 =:= udiv; AlCase_8 =:= udiv32; AlCase_8 =:= lslv; AlCase_8 =:= lsrv; AlCase_8 =:= asrv; AlCase_8 =:= rorv; AlCase_8 =:= rorv32 -> A_8 = al_nth(2, Ins),
                B_3 = al_nth(3, Ins),
                Na_8 = xa_be_a64_peep_cp_reg(A_8, CopyM),
                Nb_3 = xa_be_a64_peep_cp_reg(B_3, CopyM),
                case ((Na_8 =:= A_8) andalso (Nb_3 =:= B_3)) of
                    true -> Ins;
                    false -> xa_be_leaf_keep_div_tag(Ins, [Op, al_nth(1, Ins), Na_8, Nb_3])
                end;
                AlCase_9 when AlCase_9 =:= 'add-r-lsl'; AlCase_9 =:= 'add-r-lsr'; AlCase_9 =:= 'add-r-asr'; AlCase_9 =:= 'sub-r-lsl'; AlCase_9 =:= 'sub-r-lsr'; AlCase_9 =:= 'sub-r-asr'; AlCase_9 =:= 'and-r-lsl'; AlCase_9 =:= 'and-r-lsr'; AlCase_9 =:= 'and-r-asr'; AlCase_9 =:= 'orr-r-lsl'; AlCase_9 =:= 'orr-r-lsr'; AlCase_9 =:= 'orr-r-asr'; AlCase_9 =:= 'eor-r-lsl'; AlCase_9 =:= 'eor-r-lsr'; AlCase_9 =:= 'eor-r-asr'; AlCase_9 =:= csel; AlCase_9 =:= csinc; AlCase_9 =:= csinv; AlCase_9 =:= csneg; AlCase_9 =:= 'ldr-rx'; AlCase_9 =:= 'ldr-rw'; AlCase_9 =:= 'ldrsw-rx'; AlCase_9 =:= 'ldr-rh'; AlCase_9 =:= 'ldrsh-rx'; AlCase_9 =:= 'ldr-rb'; AlCase_9 =:= 'ldrsb-rx'; AlCase_9 =:= 'ldr-rd'; AlCase_9 =:= 'ldr-rs'; AlCase_9 =:= 'ldr-rq'; AlCase_9 =:= 'str-rd'; AlCase_9 =:= 'str-rs'; AlCase_9 =:= 'str-rq' -> A_9 = al_nth(2, Ins),
                B_4 = al_nth(3, Ins),
                Na_9 = xa_be_a64_peep_cp_reg(A_9, CopyM),
                Nb_4 = xa_be_a64_peep_cp_reg(B_4, CopyM),
                case ((Na_9 =:= A_9) andalso (Nb_4 =:= B_4)) of
                    true -> Ins;
                    false -> [Op, al_nth(1, Ins), Na_9, Nb_4, al_nth(4, Ins)]
                end;
                AlCase_10 when AlCase_10 =:= madd; AlCase_10 =:= msub -> A_10 = al_nth(2, Ins),
                B_5 = al_nth(3, Ins),
                C = al_nth(4, Ins),
                Na_10 = xa_be_a64_peep_cp_reg(A_10, CopyM),
                Nb_5 = xa_be_a64_peep_cp_reg(B_5, CopyM),
                Nc = xa_be_a64_peep_cp_reg(C, CopyM),
                case ((Na_10 =:= A_10) andalso (Nb_5 =:= B_5) andalso (Nc =:= C)) of
                    true -> Ins;
                    false -> [Op, al_nth(1, Ins), Na_10, Nb_5, Nc]
                end;
                AlCase_11 when AlCase_11 =:= 'stur-x'; AlCase_11 =:= 'str-x'; AlCase_11 =:= 'stur-w'; AlCase_11 =:= 'str-w'; AlCase_11 =:= 'stur-h'; AlCase_11 =:= 'str-h'; AlCase_11 =:= 'stur-b'; AlCase_11 =:= 'str-b' -> A_11 = al_nth(1, Ins),
                B_6 = al_nth(2, Ins),
                FpBase = case xa_be_a64_peep_fpd_src_p(B_6, Fpd) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (B_6 =:= 17)
                end,
                Na_11 = case (al_truthy(FpBase) andalso (not (A_11 =:= 17))) of
                    true -> A_11;
                    false -> xa_be_a64_peep_cp_reg(A_11, CopyM)
                end,
                Nb_6 = xa_be_a64_peep_cp_reg(B_6, CopyM),
                case ((Na_11 =:= A_11) andalso (Nb_6 =:= B_6)) of
                    true -> Ins;
                    false -> [Op, Na_11, Nb_6, al_nth(3, Ins)]
                end;
                AlCase_12 when AlCase_12 =:= 'str-rx'; AlCase_12 =:= 'str-rw'; AlCase_12 =:= 'str-rh'; AlCase_12 =:= 'str-rb' -> A_12 = al_nth(1, Ins),
                B_7 = al_nth(2, Ins),
                C_1 = al_nth(3, Ins),
                Na_12 = xa_be_a64_peep_cp_reg(A_12, CopyM),
                Nb_7 = xa_be_a64_peep_cp_reg(B_7, CopyM),
                Nc_1 = xa_be_a64_peep_cp_reg(C_1, CopyM),
                case ((Na_12 =:= A_12) andalso (Nb_7 =:= B_7) andalso (Nc_1 =:= C_1)) of
                    true -> Ins;
                    false -> [Op, Na_12, Nb_7, Nc_1, al_nth(4, Ins)]
                end;
                'adr-str-x' -> A_13 = al_nth(1, Ins),
                Rd = al_nth(2, Ins),
                Na_13 = xa_be_a64_peep_cp_reg(A_13, CopyM),
                case ((Na_13 =:= A_13) orelse (Na_13 =:= Rd)) of
                    true -> Ins;
                    false -> ['adr-str-x', Na_13, Rd, al_nth(3, Ins)]
                end;
                'stp-off' -> A_14 = al_nth(1, Ins),
                B_8 = al_nth(2, Ins),
                C_2 = al_nth(3, Ins),
                FpBase_1 = case xa_be_a64_peep_fpd_src_p(C_2, Fpd) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        (C_2 =:= 17)
                end,
                Na_14 = case (al_truthy(FpBase_1) andalso (not (A_14 =:= 17))) of
                    true -> A_14;
                    false -> xa_be_a64_peep_cp_reg(A_14, CopyM)
                end,
                Nb_8 = case (al_truthy(FpBase_1) andalso (not (B_8 =:= 17))) of
                    true -> B_8;
                    false -> xa_be_a64_peep_cp_reg(B_8, CopyM)
                end,
                Nc_2 = xa_be_a64_peep_cp_reg(C_2, CopyM),
                case ((Na_14 =:= A_14) andalso (Nb_8 =:= B_8) andalso (Nc_2 =:= C_2)) of
                    true -> Ins;
                    false -> ['stp-off', Na_14, Nb_8, Nc_2, al_nth(4, Ins)]
                end;
                AlCase_13 when AlCase_13 =:= 'ldp-off'; AlCase_13 =:= 'stp-d-off'; AlCase_13 =:= 'ldp-d-off'; AlCase_13 =:= 'stp-q-off'; AlCase_13 =:= 'ldp-q-off' -> C_3 = al_nth(3, Ins),
                Nc_3 = xa_be_a64_peep_cp_reg(C_3, CopyM),
                case (Nc_3 =:= C_3) of
                    true -> Ins;
                    false -> [Op, al_nth(1, Ins), al_nth(2, Ins), Nc_3, al_nth(4, Ins)]
                end;
                _ -> Ins
            end
    end.

%% Join two `ext-m` extension tags `(sext|zext . top-bit)` for both arms of `csel`, or nil if unknown.
xa_be_a64_peep_join_ext(Ea, Eb) ->
    case ((Ea =:= nil orelse Ea =:= []) orelse (Eb =:= nil orelse Eb =:= [])) of
        true -> nil;
        false ->
            Ka = al_car(Ea),
            Ba = al_cdr(Ea),
            Kb = al_car(Eb),
            Bb = al_cdr(Eb),
            case ((Ka =:= zext) andalso (Kb =:= zext)) of
                true -> al_cons(zext, case (Ba >= Bb) of
    true -> Ba;
    false -> Bb
end);
                false -> case ((Ka =:= sext) andalso (Kb =:= sext)) of
                    true -> al_cons(sext, case (Ba >= Bb) of
    true -> Ba;
    false -> Bb
end);
                    false -> Bz = case (Ka =:= zext) of
                        true -> Ba;
                        false -> Bb
                    end,
                    Bs = case (Ka =:= sext) of
                        true -> Ba;
                        false -> Bb
                    end,
                    B1 = al_wrap((Bz + 1)),
                    case (B1 =< 63) of
                        true ->
                            al_cons(sext, case (B1 >= Bs) of
    true -> B1;
    false -> Bs
end);
                        false -> nil
                    end
                end
            end
    end.

%% Look up extension tag for GPR `r` (treating `xzr=31` as `(zext . 0)`).
xa_be_a64_peep_reg_ext(R, ExtM) ->
    case (R =:= 31) of
        true -> [zext | 0];
        false -> case (ExtM =:= nil orelse ExtM =:= []) of
            true -> nil;
            false -> xa_air_ra_alist_get_int(R, ExtM)
        end
    end.

%% Return the known sign/zero-extension tag `(sext|zext . top-bit)` produced by a single-GPR-def opcode, or nil.
xa_be_a64_peep_op_ext(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'v-smov-b'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldrsb-rx' -> al_cons(sext, 7);
        AlCase_2 when AlCase_2 =:= 'v-smov-h'; AlCase_2 =:= 'ldrsh-x'; AlCase_2 =:= 'ldursh-x'; AlCase_2 =:= 'ldrsh-rx' -> al_cons(sext, 15);
        AlCase_3 when AlCase_3 =:= 'v-smov-s'; AlCase_3 =:= 'ldrsw-x'; AlCase_3 =:= 'ldursw-x'; AlCase_3 =:= 'ldrsw-rx' -> al_cons(sext, 31);
        AlCase_4 when AlCase_4 =:= 'v-umov-b'; AlCase_4 =:= 'ldr-b'; AlCase_4 =:= 'ldur-b'; AlCase_4 =:= 'ldr-rb' -> al_cons(zext, 7);
        AlCase_5 when AlCase_5 =:= 'v-umov-h'; AlCase_5 =:= 'ldr-h'; AlCase_5 =:= 'ldur-h'; AlCase_5 =:= 'ldr-rh' -> al_cons(zext, 15);
        AlCase_6 when AlCase_6 =:= 'v-umov-s'; AlCase_6 =:= 'ldr-w'; AlCase_6 =:= 'ldur-w'; AlCase_6 =:= 'ldr-rw'; AlCase_6 =:= udiv32 -> al_cons(zext, 31);
        clz -> al_cons(zext, 6);
        cset -> al_cons(zext, 0);
        _ -> nil
    end.

%% Return true when `ext-entry` proves `(sbfm/ubfm _ rn 0 imms)` is a no-op (`sxt-p` selects sign- vs zero-extension).
xa_be_a64_peep_ext_redundant_p(ExtEntry, SxtP, Imms) ->
    case (ExtEntry =:= nil orelse ExtEntry =:= []) of
        true -> nil;
        false ->
            Ek = al_car(ExtEntry),
            Eb = al_cdr(ExtEntry),
            case al_truthy(SxtP) of
                true -> (((Ek =:= sext) andalso (Eb =< Imms)) orelse ((Ek =:= zext) andalso (Eb < Imms)));
                false -> ((Ek =:= zext) andalso (Eb =< Imms))
            end
    end.

%% Extract `(kind is-ld rt rn off sz)` for a single 64-bit GPR, 64-bit FP, or 128-bit SIMD load/store, else nil.
xa_be_a64_peep_mem_info(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x' -> [x, true, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), 8];
        AlCase_2 when AlCase_2 =:= 'str-x'; AlCase_2 =:= 'stur-x' -> [x, nil, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), 8];
        AlCase_3 when AlCase_3 =:= 'ldr-d'; AlCase_3 =:= 'ldur-d' -> [d, true, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), 8];
        AlCase_4 when AlCase_4 =:= 'str-d'; AlCase_4 =:= 'stur-d' -> [d, nil, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), 8];
        AlCase_5 when AlCase_5 =:= 'ldr-q'; AlCase_5 =:= 'ldur-q' -> [q, true, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), 16];
        AlCase_6 when AlCase_6 =:= 'str-q'; AlCase_6 =:= 'stur-q' -> [q, nil, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), 16];
        _ -> nil
    end.

%% Attempt to merge two adjacent loads or two adjacent stores into one `ldp-*`/`stp-*` pair instruction, or nil.
xa_be_a64_peep_try_pair_ldst(Ins0, Ins1) ->
    M0 = xa_be_a64_peep_mem_info(Ins0),
    case (M0 =:= nil orelse M0 =:= []) of
        true -> nil;
        false ->
            M1 = xa_be_a64_peep_mem_info(Ins1),
            case (M1 =:= nil orelse M1 =:= []) of
                true -> nil;
                false ->
                    K0 = al_nth(0, M0),
                    Ld0 = al_nth(1, M0),
                    Rt0 = al_nth(2, M0),
                    Rn0 = al_nth(3, M0),
                    O0 = al_nth(4, M0),
                    Sz = al_nth(5, M0),
                    K1 = al_nth(0, M1),
                    Ld1 = al_nth(1, M1),
                    Rt1 = al_nth(2, M1),
                    Rn1 = al_nth(3, M1),
                    O1 = al_nth(4, M1),
                    case (not ((K0 =:= K1) andalso (Ld0 =:= Ld1) andalso (Rn0 =:= Rn1))) of
                        true -> nil;
                        false ->
                            Fwd = (O1 =:= al_wrap((O0 + Sz))),
                            Rev = ((not al_truthy(Fwd)) andalso (O0 =:= al_wrap((O1 + Sz)))),
                            case (not (al_truthy(Fwd) orelse al_truthy(Rev))) of
                                true -> nil;
                                false ->
                                    Lo = case al_truthy(Fwd) of
                                        true -> O0;
                                        false -> O1
                                    end,
                                    Rlo = case al_truthy(Fwd) of
                                        true -> Rt0;
                                        false -> Rt1
                                    end,
                                    Rhi = case al_truthy(Fwd) of
                                        true -> Rt1;
                                        false -> Rt0
                                    end,
                                    OkAlign = (al_mod(Lo, Sz) =:= 0),
                                    Q = case al_truthy(OkAlign) of
                                        true -> al_div(Lo, Sz);
                                        false -> 999
                                    end,
                                    OkRange = case al_truthy(OkAlign) of
                                        true ->
                                            case (Q >= -64) of
                                                true ->
                                                    case (Q =< 63) of
                                                        true ->
                                                            case Ld0 of
                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                _ ->
                                                                    ((not (Rn0 =:= 28)) orelse (Lo >= 232))
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end,
                                    OkRegs = case al_truthy(Ld0) of
                                        true ->
                                            ((not (Rt0 =:= Rt1)) andalso
                                                ((not (K0 =:= x)) orelse ((Rt0 < 31) andalso (Rt1 < 31) andalso (not (Rt0 =:= Rn0)))));
                                        false -> true
                                    end,
                                    case (al_truthy(OkRange) andalso al_truthy(OkRegs)) of
                                        true ->
                                            Pop = case K0 of
                                                x -> case al_truthy(Ld0) of
                                                    true -> 'ldp-off';
                                                    false -> 'stp-off'
                                                end;
                                                d -> case al_truthy(Ld0) of
                                                    true -> 'ldp-d-off';
                                                    false -> 'stp-d-off'
                                                end;
                                                _ -> case al_truthy(Ld0) of
                                                    true -> 'ldp-q-off';
                                                    false -> 'stp-q-off'
                                                end
                                            end,
                                            [Pop, Rlo, Rhi, Rn0, Q];
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Check whether `mid` is a pure GPR-only non-branch non-flag non-memory instruction safe to slide across a load/store.
xa_be_a64_peep_pure_reg_mid_p(Mid) ->
    Op = al_car(Mid),
    case Op of
        AlCase_1 when AlCase_1 =:= 'mov-rr'; AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= movk; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'add-r-lsl'; AlCase_1 =:= 'add-r-lsr'; AlCase_1 =:= 'add-r-asr'; AlCase_1 =:= 'sub-r-lsl'; AlCase_1 =:= 'sub-r-lsr'; AlCase_1 =:= 'sub-r-asr'; AlCase_1 =:= 'and-r'; AlCase_1 =:= 'bic-r'; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'orn-r'; AlCase_1 =:= 'and-r-lsl'; AlCase_1 =:= 'and-r-lsr'; AlCase_1 =:= 'and-r-asr'; AlCase_1 =:= 'orr-r-lsl'; AlCase_1 =:= 'orr-r-lsr'; AlCase_1 =:= 'orr-r-asr'; AlCase_1 =:= 'eor-r-lsl'; AlCase_1 =:= 'eor-r-lsr'; AlCase_1 =:= 'eor-r-asr'; AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'and-bm0'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'orr-bm0'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= 'eor-bm0'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= mul; AlCase_1 =:= madd; AlCase_1 =:= msub; AlCase_1 =:= 'neg-r'; AlCase_1 =:= 'mvn-r'; AlCase_1 =:= clz; AlCase_1 =:= rbit; AlCase_1 =:= rev; AlCase_1 =:= rev32; AlCase_1 =:= 'ror-i32'; AlCase_1 =:= 'ror-i64'; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add' -> ((al_nth(1, Mid) < 31) andalso (not (al_nth(1, Mid) =:= 29)));
        _ -> nil
    end.

%% Check whether pure register op `mid` reads GPR `r`.
xa_be_a64_peep_mid_reads_p(Mid, R) ->
    Op = al_car(Mid),
    case Op of
        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add' -> nil;
        movk -> (al_nth(1, Mid) =:= R);
        AlCase_2 when AlCase_2 =:= 'mov-rr'; AlCase_2 =:= 'add-i'; AlCase_2 =:= 'sub-i'; AlCase_2 =:= 'add-i12'; AlCase_2 =:= 'sub-i12'; AlCase_2 =:= 'and-bm'; AlCase_2 =:= 'and-bm0'; AlCase_2 =:= 'orr-bm'; AlCase_2 =:= 'orr-bm0'; AlCase_2 =:= 'eor-bm'; AlCase_2 =:= 'eor-bm0'; AlCase_2 =:= ubfm; AlCase_2 =:= sbfm; AlCase_2 =:= 'neg-r'; AlCase_2 =:= 'mvn-r'; AlCase_2 =:= clz; AlCase_2 =:= rbit; AlCase_2 =:= rev; AlCase_2 =:= rev32; AlCase_2 =:= 'ror-i32'; AlCase_2 =:= 'ror-i64' -> (al_nth(2, Mid) =:= R);
        AlCase_3 when AlCase_3 =:= madd; AlCase_3 =:= msub -> ((al_nth(2, Mid) =:= R) orelse (al_nth(3, Mid) =:= R) orelse (al_nth(4, Mid) =:= R));
        _ -> ((al_nth(2, Mid) =:= R) orelse (al_nth(3, Mid) =:= R))
    end.

%% A pure register instruction can cross a load/store only if it preserves the base and transferred value.
% local
xa_be_a64_peep_mem_cross_p(Mem, Mid) ->
    D = al_car(al_cdr(Mid)),
    R = al_nth(2, Mem),
    ((not (D =:= al_nth(3, Mem))) andalso
        ((not (al_car(Mem) =:= x)) orelse
            ((not (D =:= R)) andalso
                ((not al_truthy(al_nth(1, Mem))) orelse (not al_truthy(xa_be_a64_peep_mid_reads_p(Mid, R))))))).

%% Describe an `x29`-based private frame load/store as `(is-ld off width r1 r2 rcls)`, or nil for other ops.
% local
xa_be_a64_peep_fp_mid_info(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x' -> case (al_nth(2, Ins) =:= 29) of
            true -> [true, al_nth(3, Ins), 8, al_nth(1, Ins), -1, x];
            false -> nil
        end;
        AlCase_2 when AlCase_2 =:= 'str-x'; AlCase_2 =:= 'stur-x' -> case (al_nth(2, Ins) =:= 29) of
            true -> [nil, al_nth(3, Ins), 8, al_nth(1, Ins), -1, x];
            false -> nil
        end;
        AlCase_3 when AlCase_3 =:= 'ldr-w'; AlCase_3 =:= 'ldur-w'; AlCase_3 =:= 'ldrsw-x'; AlCase_3 =:= 'ldursw-x' -> case (al_nth(2, Ins) =:= 29) of
            true -> [true, al_nth(3, Ins), 4, al_nth(1, Ins), -1, x];
            false -> nil
        end;
        AlCase_4 when AlCase_4 =:= 'str-w'; AlCase_4 =:= 'stur-w' -> case (al_nth(2, Ins) =:= 29) of
            true -> [nil, al_nth(3, Ins), 4, al_nth(1, Ins), -1, x];
            false -> nil
        end;
        AlCase_5 when AlCase_5 =:= 'ldr-h'; AlCase_5 =:= 'ldur-h'; AlCase_5 =:= 'ldrsh-x'; AlCase_5 =:= 'ldursh-x' -> case (al_nth(2, Ins) =:= 29) of
            true -> [true, al_nth(3, Ins), 2, al_nth(1, Ins), -1, x];
            false -> nil
        end;
        AlCase_6 when AlCase_6 =:= 'str-h'; AlCase_6 =:= 'stur-h' -> case (al_nth(2, Ins) =:= 29) of
            true -> [nil, al_nth(3, Ins), 2, al_nth(1, Ins), -1, x];
            false -> nil
        end;
        AlCase_7 when AlCase_7 =:= 'ldr-b'; AlCase_7 =:= 'ldur-b'; AlCase_7 =:= 'ldrsb-x'; AlCase_7 =:= 'ldursb-x' -> case (al_nth(2, Ins) =:= 29) of
            true -> [true, al_nth(3, Ins), 1, al_nth(1, Ins), -1, x];
            false -> nil
        end;
        AlCase_8 when AlCase_8 =:= 'str-b'; AlCase_8 =:= 'stur-b' -> case (al_nth(2, Ins) =:= 29) of
            true -> [nil, al_nth(3, Ins), 1, al_nth(1, Ins), -1, x];
            false -> nil
        end;
        AlCase_9 when AlCase_9 =:= 'ldr-d'; AlCase_9 =:= 'ldur-d' -> case (al_nth(2, Ins) =:= 29) of
            true -> [true, al_nth(3, Ins), 8, al_nth(1, Ins), -1, f];
            false -> nil
        end;
        AlCase_10 when AlCase_10 =:= 'str-d'; AlCase_10 =:= 'stur-d' -> case (al_nth(2, Ins) =:= 29) of
            true -> [nil, al_nth(3, Ins), 8, al_nth(1, Ins), -1, f];
            false -> nil
        end;
        AlCase_11 when AlCase_11 =:= 'ldr-s'; AlCase_11 =:= 'ldur-s' -> case (al_nth(2, Ins) =:= 29) of
            true -> [true, al_nth(3, Ins), 4, al_nth(1, Ins), -1, f];
            false -> nil
        end;
        AlCase_12 when AlCase_12 =:= 'str-s'; AlCase_12 =:= 'stur-s' -> case (al_nth(2, Ins) =:= 29) of
            true -> [nil, al_nth(3, Ins), 4, al_nth(1, Ins), -1, f];
            false -> nil
        end;
        AlCase_13 when AlCase_13 =:= 'ldr-q'; AlCase_13 =:= 'ldur-q' -> case (al_nth(2, Ins) =:= 29) of
            true -> [true, al_nth(3, Ins), 16, al_nth(1, Ins), -1, f];
            false -> nil
        end;
        AlCase_14 when AlCase_14 =:= 'str-q'; AlCase_14 =:= 'stur-q' -> case (al_nth(2, Ins) =:= 29) of
            true -> [nil, al_nth(3, Ins), 16, al_nth(1, Ins), -1, f];
            false -> nil
        end;
        'ldp-off' -> case (al_nth(3, Ins) =:= 29) of
            true -> [true, al_wrap((al_nth(4, Ins) * 8)), 16, al_nth(1, Ins), al_nth(2, Ins), x];
            false -> nil
        end;
        'stp-off' -> case (al_nth(3, Ins) =:= 29) of
            true -> [nil, al_wrap((al_nth(4, Ins) * 8)), 16, al_nth(1, Ins), al_nth(2, Ins), x];
            false -> nil
        end;
        'ldp-d-off' -> case (al_nth(3, Ins) =:= 29) of
            true -> [true, al_wrap((al_nth(4, Ins) * 8)), 16, al_nth(1, Ins), al_nth(2, Ins), f];
            false -> nil
        end;
        'stp-d-off' -> case (al_nth(3, Ins) =:= 29) of
            true -> [nil, al_wrap((al_nth(4, Ins) * 8)), 16, al_nth(1, Ins), al_nth(2, Ins), f];
            false -> nil
        end;
        'ldp-q-off' -> case (al_nth(3, Ins) =:= 29) of
            true -> [true, al_wrap((al_nth(4, Ins) * 16)), 32, al_nth(1, Ins), al_nth(2, Ins), f];
            false -> nil
        end;
        'stp-q-off' -> case (al_nth(3, Ins) =:= 29) of
            true -> [nil, al_wrap((al_nth(4, Ins) * 16)), 32, al_nth(1, Ins), al_nth(2, Ins), f];
            false -> nil
        end;
        _ -> nil
    end.

%% True when `mid` is safe to slide across a load/store in `mem` (either a pure reg op or a strictly disjoint `[x29]` access).
% local
xa_be_a64_peep_mid_can_cross_p(Mem, Mid) ->
    case al_truthy(xa_be_a64_peep_pure_reg_mid_p(Mid)) of
        true -> xa_be_a64_peep_mem_cross_p(Mem, Mid);
        false -> case (al_nth(3, Mem) =:= 29) of
            true -> Fi = xa_be_a64_peep_fp_mid_info(Mid),
            case (Fi =:= nil orelse Fi =:= []) of
                true -> nil;
                false ->
                    O0 = al_nth(4, Mem),
                    Sz0 = al_nth(5, Mem),
                    Mld = al_nth(0, Fi),
                    Mo = al_nth(1, Fi),
                    Mw = al_nth(2, Fi),
                    Mr1 = al_nth(3, Fi),
                    Mr2 = al_nth(4, Fi),
                    Mk = al_nth(5, Fi),
                    K0 = case (al_nth(0, Mem) =:= x) of
                        true -> x;
                        false -> f
                    end,
                    Ld0 = al_nth(1, Mem),
                    Rt0 = al_nth(2, Mem),
                    case ((al_wrap((O0 + Sz0)) =< Mo) orelse (al_wrap((Mo + Mw)) =< O0)) of
                        true ->
                            case ((not al_truthy(Ld0)) orelse (not (K0 =:= x)) orelse (not (Rt0 =:= 29))) of
                                true ->
                                    case ((not al_truthy(Mld)) orelse
                                        (not (Mk =:= x)) orelse
                                        ((not (Mr1 =:= 29)) andalso (not (Mr2 =:= 29)))) of
                                        true ->
                                            case (not (K0 =:= Mk)) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    case al_truthy(Ld0) of
                                                        true -> ((not (Rt0 =:= Mr1)) andalso (not (Rt0 =:= Mr2)));
                                                        false -> ((not al_truthy(Mld)) orelse ((not (Rt0 =:= Mr1)) andalso (not (Rt0 =:= Mr2))))
                                                    end
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end;
            false -> nil
        end
    end.

%% True when `mid` can potentially be crossed by `m0` (pure GPR op or disjoint `[x29]` access when `m0` is `[x29]`).
% local
xa_be_a64_peep_mid_cand_p(M0, Mid) ->
    case xa_be_a64_peep_pure_reg_mid_p(Mid) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((al_nth(3, M0) =:= 29) andalso (not al_null(xa_be_a64_peep_fp_mid_info(Mid))))
    end.

%% Pair across one middle instruction, sinking the first op if possible. Return (suffix . replacement).
% local
xa_be_a64_peep_pair_over_one(I0, M0, R1) ->
    Mid = al_car(R1),
    I2 = al_car(al_cdr(R1)),
    P = xa_be_a64_peep_try_pair_ldst(I0, I2),
    case (P =:= nil orelse P =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_a64_peep_mid_can_cross_p(M0, Mid)) of
            true -> [al_cdr(al_cdr(R1)) | [Mid, P]];
            false -> case al_truthy(xa_be_a64_peep_mid_can_cross_p(xa_be_a64_peep_mem_info(I2), Mid)) of
                true -> [al_cdr(al_cdr(R1)) | [P, Mid]];
                false -> nil
            end
        end
    end.

%% Pair across two middle instructions without swapping the two middle instructions.
% local
xa_be_a64_peep_pair_over_two(I0, M0, Mid0, R2) ->
    Mid1 = al_car(R2),
    I3 = al_car(al_cdr(R2)),
    P = xa_be_a64_peep_try_pair_ldst(I0, I3),
    case (P =:= nil orelse P =:= []) of
        true -> nil;
        false ->
            Sink0 = xa_be_a64_peep_mid_can_cross_p(M0, Mid0),
            M3 = xa_be_a64_peep_mem_info(I3),
            case (al_truthy(Sink0) andalso al_truthy(xa_be_a64_peep_mid_can_cross_p(M0, Mid1))) of
                true -> [al_cdr(al_cdr(R2)) | [Mid0, Mid1, P]];
                false -> case (al_truthy(Sink0) andalso al_truthy(xa_be_a64_peep_mid_can_cross_p(M3, Mid1))) of
                    true -> [al_cdr(al_cdr(R2)) | [Mid0, P, Mid1]];
                    false -> case (al_truthy(xa_be_a64_peep_mid_can_cross_p(M3, Mid0)) andalso
                        al_truthy(xa_be_a64_peep_mid_can_cross_p(M3, Mid1))) of
                        true -> [al_cdr(al_cdr(R2)) | [P, Mid0, Mid1]];
                        false -> nil
                    end
                end
            end
    end.

%% Pair across three middle instructions without reordering the middle instructions.
% local
xa_be_a64_peep_pair_over_three(I0, M0, Mid0, Mid1, R3) ->
    Mid2 = al_car(R3),
    I4 = al_car(al_cdr(R3)),
    P = xa_be_a64_peep_try_pair_ldst(I0, I4),
    case (P =:= nil orelse P =:= []) of
        true -> nil;
        false ->
            S0 = xa_be_a64_peep_mid_can_cross_p(M0, Mid0),
            S1 = case al_truthy(S0) of true -> xa_be_a64_peep_mid_can_cross_p(M0, Mid1); false -> nil end,
            S2 = case al_truthy(S1) of true -> xa_be_a64_peep_mid_can_cross_p(M0, Mid2); false -> nil end,
            M4 = xa_be_a64_peep_mem_info(I4),
            H2 = xa_be_a64_peep_mid_can_cross_p(M4, Mid2),
            H1 = case al_truthy(H2) of true -> xa_be_a64_peep_mid_can_cross_p(M4, Mid1); false -> nil end,
            H0 = case al_truthy(H1) of true -> xa_be_a64_peep_mid_can_cross_p(M4, Mid0); false -> nil end,
            case al_truthy(S2) of
                true -> [al_cdr(al_cdr(R3)) | [Mid0, Mid1, Mid2, P]];
                false -> case (al_truthy(S1) andalso al_truthy(H2)) of
                    true -> [al_cdr(al_cdr(R3)) | [Mid0, Mid1, P, Mid2]];
                    false -> case (al_truthy(S0) andalso al_truthy(H1)) of
                        true -> [al_cdr(al_cdr(R3)) | [Mid0, P, Mid1, Mid2]];
                        false -> case al_truthy(H0) of
                            true -> [al_cdr(al_cdr(R3)) | [P, Mid0, Mid1, Mid2]];
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Detect a 4-instruction `x16`/`x17` 16-byte copy between disjoint `x28`/`x29` bases (`ldr/ldur t; str/stur t` x2)
%% and fuse it into `ldp-off` + `stp-off` (adjacent sources) or `ld; ld; stp-off` (non-adjacent `x29` sources) when
%% both `x16` and `x17` are proven dead in the suffix and `[x28 + < 232]` control slots are never paired.
% local
xa_be_a64_peep_pair_copy16(Xs, X16Ok, X17Ok) ->
    case (not ((is_list(Xs) andalso Xs =/= []) andalso
        al_pairp(al_cdr(Xs)) andalso
        al_pairp(al_cdr(al_cdr(Xs))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Xs)))))) of
        true -> nil;
        false ->
            I0 = al_nth(0, Xs),
            I1 = al_nth(1, Xs),
            I2 = al_nth(2, Xs),
            I3 = al_nth(3, Xs),
            M0 = xa_be_a64_peep_mem_info(I0),
            M1 = xa_be_a64_peep_mem_info(I1),
            M2 = xa_be_a64_peep_mem_info(I2),
            M3 = xa_be_a64_peep_mem_info(I3),
            Treg = case (not (M0 =:= nil orelse M0 =:= [])) of
                true -> al_nth(2, M0);
                false -> -1
            end,
            Otreg = case (Treg =:= 16) of
                true -> 17;
                false -> 16
            end,
            OtOk = case (Otreg =:= 17) of
                true -> X17Ok;
                false -> X16Ok
            end,
            case (al_truthy(OtOk) andalso
                ((Treg =:= 16) orelse (Treg =:= 17)) andalso
                (not (M0 =:= nil orelse M0 =:= [])) andalso
                (not (M1 =:= nil orelse M1 =:= [])) andalso
                (not (M2 =:= nil orelse M2 =:= [])) andalso
                (not (M3 =:= nil orelse M3 =:= [])) andalso
                (al_nth(0, M0) =:= x) andalso
                al_truthy(al_nth(1, M0)) andalso
                (al_nth(2, M0) =:= Treg) andalso
                (al_nth(0, M1) =:= x) andalso
                (not al_truthy(al_nth(1, M1))) andalso
                (al_nth(2, M1) =:= Treg) andalso
                (al_nth(0, M2) =:= x) andalso
                al_truthy(al_nth(1, M2)) andalso
                (al_nth(2, M2) =:= Treg) andalso
                (al_nth(0, M3) =:= x) andalso
                (not al_truthy(al_nth(1, M3))) andalso
                (al_nth(2, M3) =:= Treg) andalso
                (al_nth(3, M0) =:= al_nth(3, M2)) andalso
                (al_nth(3, M1) =:= al_nth(3, M3)) andalso
                (((al_nth(3, M0) =:= 28) andalso (al_nth(3, M1) =:= 29)) orelse
                    ((al_nth(3, M0) =:= 29) andalso (al_nth(3, M1) =:= 28)) orelse
                    ((al_nth(3, M0) =:= 29) andalso
                        (al_nth(3, M1) =:= 29) andalso
                        al_truthy(begin
                            S0 = al_nth(4, M0),
                            S1 = al_nth(4, M2),
                            D0 = al_nth(4, M1),
                            D1 = al_nth(4, M3),
                            (((al_wrap((S0 + 8)) =< D0) orelse (al_wrap((D0 + 8)) =< S0)) andalso
                                ((al_wrap((S0 + 8)) =< D1) orelse (al_wrap((D1 + 8)) =< S0)) andalso
                                ((al_wrap((S1 + 8)) =< D0) orelse (al_wrap((D0 + 8)) =< S1)) andalso
                                ((al_wrap((S1 + 8)) =< D1) orelse (al_wrap((D1 + 8)) =< S1)))
                        end)))) of
                true ->
                    S0_1 = al_nth(4, M0),
                    S1_1 = al_nth(4, M2),
                    D0_1 = al_nth(4, M1),
                    D1_1 = al_nth(4, M3),
                    Sfwd = (S1_1 =:= al_wrap((S0_1 + 8))),
                    Srev = ((not al_truthy(Sfwd)) andalso (S0_1 =:= al_wrap((S1_1 + 8)))),
                    Dfwd = (D1_1 =:= al_wrap((D0_1 + 8))),
                    Drev = ((not al_truthy(Dfwd)) andalso (D0_1 =:= al_wrap((D1_1 + 8)))),
                    Tail = al_cdr(al_cdr(al_cdr(al_cdr(Xs)))),
                    case ((al_truthy(Dfwd) orelse al_truthy(Drev)) andalso
                        al_truthy(xa_be_a64_peep_gpr_dead_in_p(Tail, 16, 8)) andalso
                        al_truthy(xa_be_a64_peep_gpr_dead_in_p(Tail, 17, 8))) of
                        true ->
                            Dlo = case al_truthy(Dfwd) of
                                true -> D0_1;
                                false -> D1_1
                            end,
                            Dq = case (al_mod(Dlo, 8) =:= 0) of
                                true -> al_div(Dlo, 8);
                                false -> 999
                            end,
                            DqOk = ((Dq >= -64) andalso
                                (Dq =< 63) andalso
                                ((not (al_nth(3, M1) =:= 28)) orelse (Dlo >= 232)) andalso
                                (not ((al_nth(3, M1) =:= 29) andalso (Dlo >= -16) andalso (Dlo =< 8)))),
                            case (not al_truthy(DqOk)) of
                                true -> nil;
                                false -> case (al_truthy(Sfwd) orelse al_truthy(Srev)) of
                                    true -> Slo = case al_truthy(Sfwd) of
                                        true -> S0_1;
                                        false -> S1_1
                                    end,
                                    Sq = case (al_mod(Slo, 8) =:= 0) of
                                        true -> al_div(Slo, 8);
                                        false -> 999
                                    end,
                                    case ((Sq >= -64) andalso (Sq =< 63)) of
                                        true ->
                                            Lr0 = case al_truthy(Sfwd) of
                                                true -> 16;
                                                false -> 17
                                            end,
                                            Lr1 = case al_truthy(Sfwd) of
                                                true -> 17;
                                                false -> 16
                                            end,
                                            Sr0 = case al_truthy(Dfwd) of
                                                true -> 16;
                                                false -> 17
                                            end,
                                            Sr1 = case al_truthy(Dfwd) of
                                                true -> 17;
                                                false -> 16
                                            end,
                                            [Tail | [['ldp-off', Lr0, Lr1, al_nth(3, M0), Sq], ['stp-off', Sr0, Sr1, al_nth(3, M1), Dq]]];
                                        false -> nil
                                    end;
                                    false -> case ((al_nth(3, M0) =:= 29) andalso (al_nth(3, M1) =:= 29)) of
                                        true -> Sr0_1 = case al_truthy(Dfwd) of
                                            true -> Treg;
                                            false -> Otreg
                                        end,
                                        Sr1_1 = case al_truthy(Dfwd) of
                                            true -> Otreg;
                                            false -> Treg
                                        end,
                                        Ld1 = [al_car(I2), Otreg, 29, S1_1],
                                        [Tail | [I0, Ld1, ['stp-off', Sr0_1, Sr1_1, 29, Dq]]];
                                        false -> nil
                                    end
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Pair `(movz/movn 16 c0 hw0); (str/stur 16 b o0); (movz/movn 16 c1 hw1); (str/stur 16 b o1)` into 2 or 3 insns
%% using `stp-off`, preserving `x16 = c1` and refusing `[x28 + < 232]` TC control slots and `[x29 - 8]` GC headers.
% local
xa_be_a64_peep_pair_st2imm(Xs, X17Ok) ->
    case (not ((is_list(Xs) andalso Xs =/= []) andalso
        al_pairp(al_cdr(Xs)) andalso
        al_pairp(al_cdr(al_cdr(Xs))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Xs)))))) of
        true -> nil;
        false ->
            I0 = al_nth(0, Xs),
            I1 = al_nth(1, Xs),
            I2 = al_nth(2, Xs),
            I3 = al_nth(3, Xs),
            Op0 = al_car(I0),
            Op2 = al_car(I2),
            case (((Op0 =:= movz) orelse (Op0 =:= movn)) andalso
                (al_nth(1, I0) =:= 16) andalso
                ((Op2 =:= movz) orelse (Op2 =:= movn)) andalso
                (al_nth(1, I2) =:= 16) andalso
                ((al_car(I1) =:= 'str-x') orelse (al_car(I1) =:= 'stur-x')) andalso
                (al_nth(1, I1) =:= 16) andalso
                ((al_car(I3) =:= 'str-x') orelse (al_car(I3) =:= 'stur-x')) andalso
                (al_nth(1, I3) =:= 16)) of
                true ->
                    B = al_nth(2, I1),
                    O0 = al_nth(3, I1),
                    O1 = al_nth(3, I3),
                    Fwd = (O1 =:= al_wrap((O0 + 8))),
                    Rev = ((not al_truthy(Fwd)) andalso (O0 =:= al_wrap((O1 + 8)))),
                    Lo = case al_truthy(Fwd) of
                        true -> O0;
                        false -> O1
                    end,
                    Q = case ((al_truthy(Fwd) orelse al_truthy(Rev)) andalso (al_mod(Lo, 8) =:= 0)) of
                        true -> al_div(Lo, 8);
                        false -> 999
                    end,
                    Tail = al_cdr(al_cdr(al_cdr(al_cdr(Xs)))),
                    case ((B =:= al_nth(2, I3)) andalso
                        (B < 31) andalso
                        (not (B =:= 16)) andalso
                        (not (B =:= 17)) andalso
                        (al_truthy(Fwd) orelse al_truthy(Rev)) andalso
                        (Q >= -64) andalso
                        (Q =< 63) andalso
                        ((not (B =:= 28)) orelse (Lo >= 232)) andalso
                        (not ((B =:= 29) andalso (Lo >= -16) andalso (Lo =< 8)))) of
                        true ->
                            case (I0 =:= I2) of
                                true -> [Tail | [I0, ['stp-off', 16, 16, B, Q]]];
                                false -> case (al_truthy(X17Ok) andalso al_truthy(xa_be_a64_peep_gpr_dead_in_p(Tail, 17, 8))) of
                                    true -> Rlo = case al_truthy(Fwd) of
                                        true -> 17;
                                        false -> 16
                                    end,
                                    Rhi = case al_truthy(Fwd) of
                                        true -> 16;
                                        false -> 17
                                    end,
                                    [Tail | [[Op0, 17, al_nth(2, I0), al_nth(3, I0)], I2, ['stp-off', Rlo, Rhi, B, Q]]];
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Prefer the nearest pair; never cross a label, branch, flag op, or potentially aliasing memory access.
%% When `fp-only` is true (functions with volatile ops), pair only `x29` frame accesses so MMIO ops never merge.
% local
xa_be_a64_peep_pair_at(Xs, FpOnly, X16Ok, X17Ok) ->
    I0 = al_car(Xs),
    St2 = case al_truthy(FpOnly) of
        true -> nil;
        false -> xa_be_a64_peep_pair_st2imm(Xs, X17Ok)
    end,
    case (not (St2 =:= nil orelse St2 =:= [])) of
        true -> St2;
        false ->
            M0 = xa_be_a64_peep_mem_info(I0),
            R1 = al_cdr(Xs),
            case ((M0 =:= nil orelse M0 =:= []) orelse
                (R1 =:= nil orelse R1 =:= []) orelse
                (al_truthy(FpOnly) andalso (not (al_nth(3, M0) =:= 29)))) of
                true -> nil;
                false ->
                    I1 = al_car(R1),
                    R2 = al_cdr(R1),
                    P = xa_be_a64_peep_try_pair_ldst(I0, I1),
                    case al_truthy(P) of
                        true -> [R2 | [P]];
                        false -> case ((not al_truthy(FpOnly)) andalso al_truthy(xa_be_a64_peep_pair_copy16(Xs, X16Ok, X17Ok))) of
                            true -> xa_be_a64_peep_pair_copy16(Xs, X16Ok, X17Ok);
                            false -> case ((not al_truthy(FpOnly)) andalso al_truthy(xa_be_a64_pair_gap1_store(Xs, X17Ok))) of
                                true -> xa_be_a64_pair_gap1_store(Xs, X17Ok);
                                false -> case ((is_list(R2) andalso R2 =/= []) andalso al_truthy(xa_be_a64_peep_mid_cand_p(M0, I1))) of
                                    true -> case xa_be_a64_peep_pair_over_one(I0, M0, R1) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case al_pairp(al_cdr(R2)) of
                                                true ->
                                                    case al_truthy(xa_be_a64_peep_mid_cand_p(M0, al_car(R2))) of
                                                        true ->
                                                            case xa_be_a64_peep_pair_over_two(I0, M0, I1, R2) of
                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                _ ->
                                                                    case al_pairp(al_cdr(al_cdr(R2))) of
                                                                        true ->
                                                                            case al_truthy(xa_be_a64_peep_mid_cand_p(M0, al_car(al_cdr(R2)))) of
                                                                                true ->
                                                                                    xa_be_a64_peep_pair_over_three(I0, M0, I1, al_car(R2), al_cdr(R2));
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end
                                    end;
                                    false -> nil
                                end
                            end
                        end
                    end
            end
    end.

%% Scan for the first pair so pair-free functions can retain their original list.
% local
xa_be_a64_peep_has_pair_p(Xs, FpOnly, X16Ok, X17Ok) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            case al_pairp(al_cdr(Xs)) of
                true ->
                    case xa_be_a64_peep_pair_at(Xs, FpOnly, X16Ok, X17Ok) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_be_a64_peep_has_pair_p(al_cdr(Xs), FpOnly, X16Ok, X17Ok)
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `xs` holds any register-offset 128-bit NEON load or store (`ldr-rq` / `str-rq`).
% local
xa_be_a64_peep_has_rq_p(Xs) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            case (al_car(al_car(Xs)) =:= 'ldr-rq') of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (al_car(al_car(Xs)) =:= 'str-rq') of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_be_a64_peep_has_rq_p(al_cdr(Xs))
                    end
            end;
        false -> nil
    end.

%% Remove all entries of `add16-m` whose key or value equals overwritten GPR `r`.
% local
xa_be_a64_peep_a16_kill(Ks, R, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> case ((al_car(Ks) =:= R) orelse (maps:get(al_car(Ks), M, nil) =:= R)) of
            true -> xa_be_a64_peep_a16_kill(al_cdr(Ks), R, maps:remove(al_car(Ks), M));
            false -> xa_be_a64_peep_a16_kill(al_cdr(Ks), R, M)
        end
    end.

%% Advance the per-block `rd -> rn` (`rd == rn + 16`) map across one instruction `ins`.
% local
xa_be_a64_peep_a16_step(Ins, M) ->
    Op = al_car(Ins),
    case ((Op =:= 'add-i') andalso (al_nth(3, Ins) =:= 16)) of
        true -> Rd = al_nth(1, Ins),
        Rn = al_nth(2, Ins),
        M1 = xa_be_a64_peep_a16_kill(maps:keys(M), Rd, M),
        case ((Rd < 28) andalso
            (Rn < 28) andalso
            (not (Rd =:= Rn)) andalso
            (not (Rd =:= 16)) andalso
            (not (Rn =:= 16)) andalso
            (not (Rd =:= 17)) andalso
            (not (Rn =:= 17))) of
            true -> al_put(M1, Rd, Rn);
            false -> M1
        end;
        false -> case al_truthy(xa_be_a64_peep_single_gpr_def_p(Op)) of
            true -> xa_be_a64_peep_a16_kill(maps:keys(M), al_nth(1, Ins), M);
            false -> case (Op =:= 'ldp-off') of
                true -> M1_1 = xa_be_a64_peep_a16_kill(maps:keys(M), al_nth(1, Ins), M),
                xa_be_a64_peep_a16_kill(maps:keys(M1_1), al_nth(2, Ins), M1_1);
                false -> case (Op =:= 'ldp-post') of
                    true -> M1_2 = xa_be_a64_peep_a16_kill(maps:keys(M), al_nth(1, Ins), M),
                    M2 = xa_be_a64_peep_a16_kill(maps:keys(M1_2), al_nth(2, Ins), M1_2),
                    xa_be_a64_peep_a16_kill(maps:keys(M2), al_nth(3, Ins), M2);
                    false -> case (Op =:= 'stp-pre') of
                        true -> xa_be_a64_peep_a16_kill(maps:keys(M), al_nth(3, Ins), M);
                        false -> case al_truthy(case Op of
                            AlCase_1 when AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldr-s'; AlCase_1 =:= 'ldur-s'; AlCase_1 =:= 'ldr-q'; AlCase_1 =:= 'ldur-q'; AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'ldr-rs'; AlCase_1 =:= 'ldr-rq'; AlCase_1 =:= 'ldp-d-off'; AlCase_1 =:= 'ldp-q-off'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'str-rq'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'stp-d-off'; AlCase_1 =:= 'stp-q-off'; AlCase_1 =:= 'v-add'; AlCase_1 =:= 'v-sub'; AlCase_1 =:= 'v-mul'; AlCase_1 =:= 'v-mla'; AlCase_1 =:= 'v-smin'; AlCase_1 =:= 'v-smax'; AlCase_1 =:= 'v-cmeq'; AlCase_1 =:= 'v-cmgt'; AlCase_1 =:= 'v-fadd'; AlCase_1 =:= 'v-fsub'; AlCase_1 =:= 'v-fmul'; AlCase_1 =:= 'v-fdiv'; AlCase_1 =:= 'v-fsqrt'; AlCase_1 =:= 'v-fmla'; AlCase_1 =:= 'v-fmls'; AlCase_1 =:= 'v-fcmeq'; AlCase_1 =:= 'v-fcmgt'; AlCase_1 =:= 'v-orr'; AlCase_1 =:= 'v-and'; AlCase_1 =:= 'v-eor'; AlCase_1 =:= 'v-bsl'; AlCase_1 =:= 'v-mov'; AlCase_1 =:= 'v-movi0'; AlCase_1 =:= 'v-dup-elt'; AlCase_1 =:= 'v-dup-gpr'; AlCase_1 =:= 'v-dup-s'; AlCase_1 =:= 'v-dup-d'; AlCase_1 =:= 'v-fcvtl'; AlCase_1 =:= 'v-fcvtl2'; AlCase_1 =:= 'v-sxtl'; AlCase_1 =:= 'v-ushr'; AlCase_1 =:= 'v-usra'; AlCase_1 =:= 'v-addv'; AlCase_1 =:= 'v-sminv'; AlCase_1 =:= 'v-smaxv'; AlCase_1 =:= 'v-addp-d'; AlCase_1 =:= 'v-faddp-d'; AlCase_1 =:= 'fadd-d'; AlCase_1 =:= 'fsub-d'; AlCase_1 =:= 'fmul-d'; AlCase_1 =:= 'fdiv-d'; AlCase_1 =:= 'fsqrt-d'; AlCase_1 =:= 'frintm-d'; AlCase_1 =:= 'frintp-d'; AlCase_1 =:= 'frintz-d'; AlCase_1 =:= 'fadd-s'; AlCase_1 =:= 'fsub-s'; AlCase_1 =:= 'fmul-s'; AlCase_1 =:= 'fdiv-s'; AlCase_1 =:= 'fsqrt-s'; AlCase_1 =:= 'fmov-dd'; AlCase_1 =:= 'fmov-ss'; AlCase_1 =:= 'fcvt-ds'; AlCase_1 =:= 'fcvt-sd'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmp-i12'; AlCase_1 =:= 'cmn-i12'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcmp-s' -> true;
                            _ -> nil
                        end) of
                            true -> M;
                            false -> #{}
                        end
                    end
                end
            end
        end
    end.

%% Pair adjacent `ldr-rq`/`str-rq` at `[rn, rm0]` and `[rn, rm0 + 16]` into `add-r x16, rn, rm0` + `ldp-q-off`/`stp-q-off`.
% local
xa_be_a64_peep_try_pair_rq(I0, I1, A16) ->
    Op0 = al_car(I0),
    Op1 = al_car(I1),
    case (not ((Op0 =:= Op1) andalso
        ((Op0 =:= 'ldr-rq') orelse (Op0 =:= 'str-rq')) andalso
        (al_nth(4, I0) =:= 0) andalso
        (al_nth(4, I1) =:= 0))) of
        true -> nil;
        false ->
            LdP = (Op0 =:= 'ldr-rq'),
            Rt0 = al_nth(1, I0),
            Rn0 = al_nth(2, I0),
            Rm0 = al_nth(3, I0),
            Rt1 = al_nth(1, I1),
            Rn1 = al_nth(2, I1),
            Rm1 = al_nth(3, I1),
            Fwd = (maps:is_key(Rm1, A16) andalso (maps:get(Rm1, A16, nil) =:= Rm0)),
            Rev = ((not al_truthy(Fwd)) andalso maps:is_key(Rm0, A16) andalso (maps:get(Rm0, A16, nil) =:= Rm1)),
            Boff = case al_truthy(Fwd) of
                true -> Rm0;
                false -> Rm1
            end,
            Rlo = case al_truthy(Fwd) of
                true -> Rt0;
                false -> Rt1
            end,
            Rhi = case al_truthy(Fwd) of
                true -> Rt1;
                false -> Rt0
            end,
            case ((al_truthy(Fwd) orelse al_truthy(Rev)) andalso
                (Rn0 =:= Rn1) andalso
                (Rn0 < 28) andalso
                (not (Rn0 =:= 16)) andalso
                (not (Rn0 =:= 17)) andalso
                (Boff < 28) andalso
                (not (Boff =:= 16)) andalso
                (not (Boff =:= 17)) andalso
                ((not al_truthy(LdP)) orelse (not (Rt0 =:= Rt1)))) of
                true ->
                    [
                        ['add-r', 16, Rn0, Boff],
                        [
                            case al_truthy(LdP) of
                                true -> 'ldp-q-off';
                                false -> 'stp-q-off'
                            end,
                            Rlo,
                            Rhi,
                            16,
                            0
                        ]
                    ];
                false -> nil
            end
    end.

%% Linear peephole loop pairing contiguous `ldr-rq`/`str-rq` pairs via `a16` (`rd -> rn` for `rd = rn + 16`),
%% only when scratch `x16` is proven dead in the suffix (never clobbering live `x16`).
% local
xa_be_a64_peep_pair_rq_loop(Xs, A16, X16Ok, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            I0 = al_car(Xs),
            R1 = al_cdr(Xs),
            Tail = case (is_list(R1) andalso R1 =/= []) of
                true -> al_cdr(R1);
                false -> nil
            end,
            Pr = case ((is_list(R1) andalso R1 =/= []) andalso
                (al_truthy(xa_be_a64_peep_gpr_dead_in_p(Tail, 16, 16)) orelse
                    al_truthy(xa_be_a64_peep_x16_dead_tail_p(Tail, X16Ok, 16)))) of
                true -> xa_be_a64_peep_try_pair_rq(I0, al_car(R1), A16);
                false -> nil
            end,
            case (not (Pr =:= nil orelse Pr =:= [])) of
                true -> xa_be_a64_peep_pair_rq_loop(Tail, A16, X16Ok, xa_rev_prepend(Pr, Acc));
                false -> xa_be_a64_peep_pair_rq_loop(R1, xa_be_a64_peep_a16_step(I0, A16), X16Ok, al_cons(I0, Acc))
            end
    end.

%% True when `ins` is safe to cross while scanning straight-line prologue stores for a dead-init `[x29, off]` overwrite.
% local
xa_be_a64_peep_fpinit_cross_p(Ins, Off) ->
    Op = al_car(Ins),
    case ((Op =:= lbl) orelse
        (Op =:= b) orelse
        (Op =:= 'b-far') orelse
        (Op =:= bcond) orelse
        (Op =:= 'bcond-far') orelse
        (Op =:= cbz) orelse
        (Op =:= cbnz) orelse
        (Op =:= 'cbz-far') orelse
        (Op =:= 'cbnz-far') orelse
        (Op =:= tbz) orelse
        (Op =:= tbnz) orelse
        (Op =:= 'tbz-far') orelse
        (Op =:= 'tbnz-far') orelse
        (Op =:= bl) orelse
        (Op =:= blr) orelse
        (Op =:= br) orelse
        (Op =:= ret) orelse
        (Op =:= brk) orelse
        (Op =:= svc)) of
        true -> nil;
        false -> case (Op =:= 'stp-off') of
            true -> case (al_nth(3, Ins) =:= 29) of
                true ->
                    begin
                        O = al_wrap((al_nth(4, Ins) * 8)),
                        ((al_wrap((O + 16)) =< Off) orelse (al_wrap((Off + 8)) =< O))
                    end;
                false -> nil
            end;
            false -> case ((Op =:= 'stur-x') orelse (Op =:= 'str-x')) of
                true -> case (al_nth(2, Ins) =:= 29) of
                    true ->
                        begin
                            O_1 = al_nth(3, Ins),
                            ((al_wrap((O_1 + 8)) =< Off) orelse (al_wrap((Off + 8)) =< O_1))
                        end;
                    false -> nil
                end;
                false -> case ((Op =:= 'ldur-x') orelse (Op =:= 'ldr-x')) of
                    true -> case (al_nth(2, Ins) =:= 29) of
                        true ->
                            case (not (al_nth(1, Ins) =:= 29)) of
                                true ->
                                    begin
                                        O_2 = al_nth(3, Ins),
                                        ((al_wrap((O_2 + 8)) =< Off) orelse (al_wrap((Off + 8)) =< O_2))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (Op =:= 'ldp-off') of
                        true -> case (al_nth(3, Ins) =:= 29) of
                            true ->
                                case (not (al_nth(1, Ins) =:= 29)) of
                                    true ->
                                        case (not (al_nth(2, Ins) =:= 29)) of
                                            true ->
                                                begin
                                                    O_3 = al_wrap((al_nth(4, Ins) * 8)),
                                                    ((al_wrap((O_3 + 16)) =< Off) orelse (al_wrap((Off + 8)) =< O_3))
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case al_truthy(xa_be_a64_peep_pure_reg_mid_p(Ins)) of
                            true -> (not (al_nth(1, Ins) =:= 29));
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Scan up to `fuel` straight-line instructions after a prologue `stp-off` for an overwriting `stur-x`/`str-x` at `[x29, off]`
%% whose stored reg `rv` was not written along the way; returns `(rv . rest-without-store)` or nil.
% local
xa_be_a64_peep_fpinit_find(Xs, Off, Fuel, WrittenM, PrefRev) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 'stur-x') orelse (Op =:= 'str-x')) andalso
                (al_nth(2, Ins) =:= 29) andalso
                (al_nth(3, Ins) =:= Off) andalso
                al_truthy(begin
                    Rv = al_nth(1, Ins),
                    ((Rv >= 0) andalso (Rv =< 31) andalso (not (Rv =:= 29)) andalso (not maps:is_key(Rv, WrittenM)))
                end)) of
                true -> al_cons(al_nth(1, Ins), xa_rev_prepend(PrefRev, al_cdr(Xs)));
                false -> case al_truthy(xa_be_a64_peep_fpinit_cross_p(Ins, Off)) of
                    true -> Wm1 = case (Op =:= 'ldp-off') of
                        true -> al_put(al_put(WrittenM, al_nth(1, Ins), true), al_nth(2, Ins), true);
                        false -> case ((Op =:= 'ldur-x') orelse
                            (Op =:= 'ldr-x') orelse
                            al_truthy(xa_be_a64_peep_single_gpr_def_p(Op))) of
                            true -> al_put(WrittenM, al_nth(1, Ins), true);
                            false -> WrittenM
                        end
                    end,
                    xa_be_a64_peep_fpinit_find(al_cdr(Xs), Off, al_wrap((Fuel - 1)), Wm1, al_cons(Ins, PrefRev));
                    false -> nil
                end
            end
    end.

%% Fold straight-line dead nil-init `stp-off` halves (`x16` at `[x29, off]`, `off < -8`) directly with a subsequent
%% `stur-x`/`str-x rv, [x29, off]`, eliminating redundant prologue argument-spill stores before the first branch/call.
% local
xa_be_a64_peep_fold_dead_fp_init(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (((not (Acc =:= nil orelse Acc =:= [])) andalso (Op =:= lbl)) orelse
                (Op =:= b) orelse
                (Op =:= 'b-far') orelse
                (Op =:= bcond) orelse
                (Op =:= 'bcond-far') orelse
                (Op =:= cbz) orelse
                (Op =:= cbnz) orelse
                (Op =:= 'cbz-far') orelse
                (Op =:= 'cbnz-far') orelse
                (Op =:= tbz) orelse
                (Op =:= tbnz) orelse
                (Op =:= 'tbz-far') orelse
                (Op =:= 'tbnz-far') orelse
                (Op =:= bl) orelse
                (Op =:= blr) orelse
                (Op =:= br) orelse
                (Op =:= ret) orelse
                (Op =:= brk) orelse
                (Op =:= svc)) of
                true -> xa_rev_prepend(Acc, Xs);
                false -> case ((Op =:= 'stp-off') andalso
                    (al_nth(3, Ins) =:= 29) andalso
                    ((al_nth(1, Ins) =:= 16) orelse (al_nth(2, Ins) =:= 16))) of
                    true -> Rt1 = al_nth(1, Ins),
                    Rt2 = al_nth(2, Ins),
                    Q = al_nth(4, Ins),
                    O1 = al_wrap((Q * 8)),
                    O2 = al_wrap((O1 + 8)),
                    H1 = case ((Rt1 =:= 16) andalso (O1 < -8)) of
                        true -> xa_be_a64_peep_fpinit_find(R1, O1, 16, #{}, nil);
                        false -> nil
                    end,
                    Rt1n = case (H1 =:= nil orelse H1 =:= []) of
                        true -> Rt1;
                        false -> al_car(H1)
                    end,
                    R1a = case (H1 =:= nil orelse H1 =:= []) of
                        true -> R1;
                        false -> al_cdr(H1)
                    end,
                    H2 = case ((Rt2 =:= 16) andalso (O2 < -8)) of
                        true -> xa_be_a64_peep_fpinit_find(R1a, O2, 16, #{}, nil);
                        false -> nil
                    end,
                    Rt2n = case (H2 =:= nil orelse H2 =:= []) of
                        true -> Rt2;
                        false -> al_car(H2)
                    end,
                    R1b = case (H2 =:= nil orelse H2 =:= []) of
                        true -> R1a;
                        false -> al_cdr(H2)
                    end,
                    case ((H1 =:= nil orelse H1 =:= []) andalso (H2 =:= nil orelse H2 =:= [])) of
                        true -> xa_be_a64_peep_fold_dead_fp_init(R1, al_cons(Ins, Acc));
                        false -> xa_be_a64_peep_fold_dead_fp_init(R1b, al_cons(['stp-off', Rt1n, Rt2n, 29, Q], Acc))
                    end;
                    false -> xa_be_a64_peep_fold_dead_fp_init(R1, al_cons(Ins, Acc))
                end
            end
    end.

%% True when `ins` is a pure framed-epilogue restore/teardown instruction (callee-saved GPR/FP restores,
%% `mov sp, x29`, `ldp x29, x30, [sp], #16`, or `add sp, sp, #imm`) eligible for suffix-aware tail-merging.
% local
xa_be_a64_peep_epi_op_p(Ins) ->
    Op = al_car(Ins),
    ((Ins =:= ['mov-rr', 31, 29]) orelse
        (Ins =:= ['ldp-post', 29, 30, 31, 2]) orelse
        ((Op =:= 'ldp-off') andalso
            (al_nth(3, Ins) =:= 29) andalso
            (al_nth(1, Ins) >= 19) andalso
            (al_nth(1, Ins) =< 28) andalso
            (al_nth(2, Ins) >= 19) andalso
            (al_nth(2, Ins) =< 28)) orelse
        (((Op =:= 'ldur-x') orelse (Op =:= 'ldr-x')) andalso
            (al_nth(2, Ins) =:= 29) andalso
            (al_nth(1, Ins) >= 19) andalso
            (al_nth(1, Ins) =< 28)) orelse
        ((Op =:= 'ldp-d-off') andalso
            (al_nth(3, Ins) =:= 29) andalso
            (al_nth(1, Ins) >= 8) andalso
            (al_nth(1, Ins) =< 15) andalso
            (al_nth(2, Ins) >= 8) andalso
            (al_nth(2, Ins) =< 15)) orelse
        (((Op =:= 'ldur-d') orelse (Op =:= 'ldr-d')) andalso
            (al_nth(2, Ins) =:= 29) andalso
            (al_nth(1, Ins) >= 8) andalso
            (al_nth(1, Ins) =< 15)) orelse
        ((Op =:= 'add-i') andalso (al_nth(1, Ins) =:= 31) andalso (al_nth(2, Ins) =:= 31))).

%% Extract pure framed-epilogue core immediately before `term` from reversed prefix `rev-pref`.
% local
xa_be_a64_peep_epi_take(RevPref, Acc, N) ->
    case ((RevPref =:= nil orelse RevPref =:= []) orelse
        (N >= 12) orelse
        (not al_truthy(xa_be_a64_peep_epi_op_p(al_car(RevPref))))) of
        true -> [N, Acc, RevPref];
        false -> xa_be_a64_peep_epi_take(al_cdr(RevPref), al_cons(al_car(RevPref), Acc), al_wrap((N + 1)))
    end.

%% True when `ins` is a tail-mergeable return or external tail-call terminator.
% local
xa_be_a64_peep_epi_term_p(Ins) ->
    Op = al_car(Ins),
    ((Op =:= ret) orelse
        ((Op =:= b) andalso
            is_list(al_nth(1, Ins)) andalso
            (not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins)))))).

%% True when `lbl` names an immutable non-quote `.data` constant safe for `(adr-ldr-x 0 lbl) (ret)` tail merging (excludes `xq_`).
% local
xa_be_a64_peep_epi_const_lbl_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case (Lbl =:= "rt_val_t") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Lbl =:= "rt_val_empty_str") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (al_len(Lbl) >= 5) of
                                true ->
                                    begin
                                        P5 = al_sub(Lbl, 0, 5),
                                        ((P5 =:= "xsym_") orelse (P5 =:= "xstr_") orelse (P5 =:= "xbig_"))
                                    end;
                                false -> nil
                            end
                    end
            end;
        false -> nil
    end.

%% True when instruction list `xs` publishes a multi-value return count to `[x28 + 216]`.
% local
xa_be_a64_peep_has_mv_store_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_car(Xs),
            ((is_list(Ins) andalso Ins =/= []) andalso
                ((al_car(Ins) =:= 'str-x') orelse (al_car(Ins) =:= 'stur-x')) andalso
                (al_nth(2, Ins) =:= 28) andalso
                (al_nth(3, Ins) =:= 216))
        end) of
            true -> true;
            false -> xa_be_a64_peep_has_mv_store_p(al_cdr(Xs))
        end
    end.

%% Collect a multi-value return publish prefix from reversed `rem` starting at `(str-x r 28 224)` (`r != 31`).
%% Returns `(cons count fwd-seq)` covering optional preceding `(movz 16 k 0) (str-x 16 28 216) (ldr-x 16 29 0)`.
% local
xa_be_a64_peep_epi_mv_pref(Rem) ->
    S0 = al_car(Rem),
    R = al_nth(1, S0),
    R1 = al_cdr(Rem),
    HasLdr = ((R =:= 16) andalso
        (is_list(R1) andalso R1 =/= []) andalso
        ((al_car(R1) =:= ['ldr-x', 16, 29, 0]) orelse (al_car(R1) =:= ['ldur-x', 16, 29, 0]))),
    R2 = case al_truthy(HasLdr) of
        true -> al_cdr(R1);
        false -> R1
    end,
    HasCnt = ((is_list(R2) andalso R2 =/= []) andalso
        ((al_car(R2) =:= ['str-x', 16, 28, 216]) orelse (al_car(R2) =:= ['stur-x', 16, 28, 216]))),
    R3 = case al_truthy(HasCnt) of
        true -> al_cdr(R2);
        false -> R2
    end,
    HasMov = case al_truthy(HasCnt) of
        true ->
            ((is_list(R3) andalso R3 =/= []) andalso
                (al_car(al_car(R3)) =:= movz) andalso
                (al_nth(1, al_car(R3)) =:= 16) andalso
                (al_nth(3, al_car(R3)) =:= 0));
        false -> nil
    end,
    P0 = [S0],
    P1 = case al_truthy(HasLdr) of
        true -> al_cons(al_car(R1), P0);
        false -> P0
    end,
    P2 = case al_truthy(HasCnt) of
        true -> al_cons(al_car(R2), P1);
        false -> P1
    end,
    P3 = case al_truthy(HasMov) of
        true -> al_cons(al_car(R3), P2);
        false -> P2
    end,
    N = al_wrap((1 + al_wrap((case al_truthy(HasLdr) of
    true -> 1;
    false -> 0
end + al_wrap((case al_truthy(HasCnt) of
    true -> 1;
    false -> 0
end + case al_truthy(HasMov) of
    true -> 1;
    false -> 0
end)))))),
    al_cons(N, P3).

%% Match a mergeable epilogue prefix immediately before `term` from reversed prefix `rev-pref`:
%% returns `(list n has-clr key)` where `key` is `(cons term core-seq)`. Multi-value publish epilogues include
%% their publish prefix in `core-seq` (whose first op is never in `epi-op-p`), keeping MV keys disjoint from SV keys.
% local
xa_be_a64_peep_epi_match(Term, RevPref, HasMv) ->
    case ((is_list(RevPref) andalso RevPref =/= []) andalso
        (al_car(RevPref) =:= ['ldp-post', 29, 30, 31, 2])) of
        true -> Tk = xa_be_a64_peep_epi_take(RevPref, nil, 0),
        N = al_nth(0, Tk),
        Core = al_nth(1, Tk),
        Rem = al_nth(2, Tk),
        HasClr = ((is_list(Rem) andalso Rem =/= []) andalso (al_car(Rem) =:= ['str-x', 31, 28, 224])),
        IsMvPub = case al_truthy(HasMv) of
            true ->
                ((is_list(Rem) andalso Rem =/= []) andalso
                    (al_car(al_car(Rem)) =:= 'str-x') andalso
                    (al_nth(2, al_car(Rem)) =:= 28) andalso
                    (al_nth(3, al_car(Rem)) =:= 224) andalso
                    (not (al_nth(1, al_car(Rem)) =:= 31)));
            false -> nil
        end,
        case (N < 2) of
            true -> nil;
            false -> case al_truthy(IsMvPub) of
                true -> Mv = xa_be_a64_peep_epi_mv_pref(Rem),
                [al_wrap((N + al_car(Mv))), nil, al_cons(Term, xa_append_fast(al_cdr(Mv), Core))];
                false -> [N, HasClr, al_cons(Term, Core)]
            end
        end;
        false -> case ((al_car(Term) =:= ret) andalso
            (is_list(RevPref) andalso RevPref =/= []) andalso
            (al_car(RevPref) =:= ['str-x', 31, 28, 224]) andalso
            al_pairp(al_cdr(RevPref)) andalso
            (al_car(al_car(al_cdr(RevPref))) =:= 'adr-ldr-x') andalso
            (al_nth(1, al_car(al_cdr(RevPref))) =:= 0) andalso
            al_truthy(xa_be_a64_peep_epi_const_lbl_p(al_nth(2, al_car(al_cdr(RevPref)))))) of
            true -> [2, nil, [Term, al_car(al_cdr(RevPref)), ['str-x', 31, 28, 224]]];
            false -> case ((al_car(Term) =:= ret) andalso
                (is_list(RevPref) andalso RevPref =/= []) andalso
                (al_car(al_car(RevPref)) =:= 'adr-ldr-x') andalso
                (al_nth(1, al_car(RevPref)) =:= 0) andalso
                al_truthy(xa_be_a64_peep_epi_const_lbl_p(al_nth(2, al_car(RevPref))))) of
                true -> [1, nil, [Term, al_car(RevPref)]];
                false -> nil
            end
        end
    end.

%% Scan `xs` to collect existing label names, per-core `(tot . clr)` occurrence counts, and deterministic key order.
% local
xa_be_a64_peep_epi_scan(Xs, RevPref, LblsM, CntM, Order, HasMv) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [LblsM, CntM, lists:reverse(Order)];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= lbl) of
                true -> xa_be_a64_peep_epi_scan(al_cdr(Xs), nil, al_put(LblsM, al_nth(1, Ins), true), CntM, Order, HasMv);
                false -> case al_truthy(xa_be_a64_peep_epi_term_p(Ins)) of
                    true -> Mt = xa_be_a64_peep_epi_match(Ins, RevPref, HasMv),
                    case (Mt =:= nil orelse Mt =:= []) of
                        true -> xa_be_a64_peep_epi_scan(al_cdr(Xs), nil, LblsM, CntM, Order, HasMv);
                        false ->
                            HasClr = al_nth(1, Mt),
                            Key = al_nth(2, Mt),
                            Prev = maps:get(Key, CntM, nil),
                            Tot = al_wrap((case (Prev =:= nil orelse Prev =:= []) of
    true -> 0;
    false -> al_car(Prev)
end + 1)),
                            Clr = al_wrap((case (Prev =:= nil orelse Prev =:= []) of
    true -> 0;
    false -> al_cdr(Prev)
end + case al_truthy(HasClr) of
    true -> 1;
    false -> 0
end)),
                            Ord1 = case (Prev =:= nil orelse Prev =:= []) of
                                true -> al_cons(Key, Order);
                                false -> Order
                            end,
                            xa_be_a64_peep_epi_scan(al_cdr(Xs), nil, LblsM, al_put(CntM, Key, al_cons(Tot, Clr)), Ord1, HasMv)
                    end;
                    false -> xa_be_a64_peep_epi_scan(al_cdr(Xs), al_cons(Ins, RevPref), LblsM, CntM, Order, HasMv)
                end
            end
    end.

%% Pick a collision-free module-unique local `.Ltm_<fn>_<n>` label name absent from `lbls-m`.
% local
xa_be_a64_peep_epi_fresh_lbl(Pfx, LblsM, Idx) ->
    Cand = (Pfx ++ al_str(Idx)),
    case maps:is_key(Cand, LblsM) of
        true -> xa_be_a64_peep_epi_fresh_lbl(Pfx, LblsM, al_wrap((Idx + 1)));
        false -> al_cons(Cand, al_wrap((Idx + 1)))
    end.

%% Pre-assign tail-merge plans (`clr-only`, `core-only`, `one-clr`, or `dual`) for every core epilogue with `tot >= 2`.
% local
xa_be_a64_peep_epi_plan(Order, CntM, Pfx, LblsM, Idx, PlanM) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> PlanM;
        false ->
            Key = al_car(Order),
            Cc = maps:get(Key, CntM, nil),
            Tot = al_car(Cc),
            Clr = al_cdr(Cc),
            case (Tot < 2) of
                true -> xa_be_a64_peep_epi_plan(al_cdr(Order), CntM, Pfx, LblsM, Idx, PlanM);
                false ->
                    F0 = xa_be_a64_peep_epi_fresh_lbl(Pfx, LblsM, Idx),
                    L0 = al_car(F0),
                    Lm1 = al_put(LblsM, L0, true),
                    Idx1 = al_cdr(F0),
                    case (Clr =:= Tot) of
                        true -> xa_be_a64_peep_epi_plan(al_cdr(Order), CntM, Pfx, Lm1, Idx1, al_put(PlanM, Key, ['clr-only', L0]));
                        false -> case (Clr =:= 0) of
                            true -> xa_be_a64_peep_epi_plan(al_cdr(Order), CntM, Pfx, Lm1, Idx1, al_put(PlanM, Key, ['core-only', L0]));
                            false -> case (Clr =:= 1) of
                                true -> xa_be_a64_peep_epi_plan(al_cdr(Order), CntM, Pfx, Lm1, Idx1, al_put(PlanM, Key, ['one-clr', L0]));
                                false -> F1 = xa_be_a64_peep_epi_fresh_lbl(Pfx, Lm1, Idx1),
                                L1 = al_car(F1),
                                xa_be_a64_peep_epi_plan(
                                    al_cdr(Order),
                                    CntM,
                                    Pfx,
                                    al_put(Lm1, L1, true),
                                    al_cdr(F1),
                                    al_put(PlanM, Key, [dual, L0, L1])
                                )
                            end
                        end
                    end
            end
    end.

%% Rewrite duplicate framed/MV return & tail-call epilogues and `rt_val_t` return tails using pre-assigned `plan-m`.
% local
xa_be_a64_peep_epi_rw(Xs, PlanM, EmittedM, Acc, Chg, HasMv) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Chg, lists:reverse(Acc));
        false ->
            Ins = al_car(Xs),
            case al_truthy(xa_be_a64_peep_epi_term_p(Ins)) of
                true ->
                    Mt = xa_be_a64_peep_epi_match(Ins, Acc, HasMv),
                    Plan = case (Mt =:= nil orelse Mt =:= []) of
                        true -> nil;
                        false -> maps:get(al_nth(2, Mt), PlanM, nil)
                    end,
                    case (Plan =:= nil orelse Plan =:= []) of
                        true -> xa_be_a64_peep_epi_rw(al_cdr(Xs), PlanM, EmittedM, al_cons(Ins, Acc), Chg, HasMv);
                        false ->
                            N = al_nth(0, Mt),
                            HasClr = al_nth(1, Mt),
                            Key = al_nth(2, Mt),
                            Seq = al_cdr(Key),
                            BaseCore = xa_obj_bss_drop(Acc, N),
                            BaseClr = case al_truthy(HasClr) of
                                true -> al_cdr(BaseCore);
                                false -> BaseCore
                            end,
                            Pk = al_nth(0, Plan),
                            L0 = al_nth(1, Plan),
                            Done = maps:is_key(Key, EmittedM),
                            case (Pk =:= 'clr-only') of
                                true -> case al_truthy(Done) of
                                    true -> xa_be_a64_peep_epi_rw(al_cdr(Xs), PlanM, EmittedM, al_cons([b, L0], BaseClr), true, HasMv);
                                    false ->
                                        Acc1 = al_cons(Ins, xa_rev_prepend(Seq, [['str-x', 31, 28, 224] | al_cons([lbl, L0], BaseClr)])),
                                        xa_be_a64_peep_epi_rw(al_cdr(Xs), PlanM, al_put(EmittedM, Key, true), Acc1, true, HasMv)
                                end;
                                false -> case (Pk =:= 'core-only') of
                                    true -> case al_truthy(Done) of
                                        true -> xa_be_a64_peep_epi_rw(al_cdr(Xs), PlanM, EmittedM, al_cons([b, L0], BaseCore), true, HasMv);
                                        false ->
                                            Acc1_1 = al_cons(Ins, xa_rev_prepend(Seq, al_cons([lbl, L0], BaseCore))),
                                            xa_be_a64_peep_epi_rw(al_cdr(Xs), PlanM, al_put(EmittedM, Key, true), Acc1_1, true, HasMv)
                                    end;
                                    false -> case (Pk =:= 'one-clr') of
                                        true -> case al_truthy(HasClr) of
                                            true ->
                                                Acc1_2 = al_cons(Ins, xa_rev_prepend(Seq, al_cons([lbl, L0], BaseCore))),
                                                xa_be_a64_peep_epi_rw(al_cdr(Xs), PlanM, EmittedM, Acc1_2, true, HasMv);
                                            false -> xa_be_a64_peep_epi_rw(al_cdr(Xs), PlanM, EmittedM, al_cons([b, L0], BaseCore), true, HasMv)
                                        end;
                                        false -> L1 = al_nth(2, Plan),
                                        case (not al_truthy(HasClr)) of
                                            true -> xa_be_a64_peep_epi_rw(al_cdr(Xs), PlanM, EmittedM, al_cons([b, L1], BaseCore), true, HasMv);
                                            false -> case al_truthy(Done) of
                                                true -> xa_be_a64_peep_epi_rw(al_cdr(Xs), PlanM, EmittedM, al_cons([b, L0], BaseClr), true, HasMv);
                                                false -> Acc1_3 = al_cons(Ins, xa_rev_prepend(Seq, [[lbl, L1] | [['str-x', 31, 28, 224] | al_cons([lbl, L0], BaseClr)]])),
                                                xa_be_a64_peep_epi_rw(al_cdr(Xs), PlanM, al_put(EmittedM, Key, true), Acc1_3, true, HasMv)
                                            end
                                        end
                                    end
                                end
                            end
                    end;
                false -> xa_be_a64_peep_epi_rw(al_cdr(Xs), PlanM, EmittedM, al_cons(Ins, Acc), Chg, HasMv)
            end
    end.

%% Take a straight-line 2..12-insn block ending in `(ret)` (no labels, calls, branches, or directives), or nil.
% local
xa_be_a64_peep_retblk_take(Xs, Acc, N) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (N >= 12)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= ret) of
                true -> case (N >= 1) of
                    true -> al_cons(lists:reverse(al_cons(Ins, Acc)), al_cdr(Xs));
                    false -> nil
                end;
                false -> case al_truthy(case Op of
                    AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= br; AlCase_1 =:= brk; AlCase_1 =:= svc; AlCase_1 =:= nop; AlCase_1 =:= 'dmb-ish'; AlCase_1 =:= 'dmb-ishld'; AlCase_1 =:= 'dmb-osh'; AlCase_1 =:= 'dmb-oshld'; AlCase_1 =:= 'dsb-ish'; AlCase_1 =:= 'dsb-ishst'; AlCase_1 =:= 'dsb-sy'; AlCase_1 =:= isb; AlCase_1 =:= wfi; AlCase_1 =:= yield; AlCase_1 =:= clrex; AlCase_1 =:= align8; AlCase_1 =:= align16; AlCase_1 =:= align32; AlCase_1 =:= bytes; AlCase_1 =:= zeros; AlCase_1 =:= u32; AlCase_1 =:= u64; AlCase_1 =:= 'u64-lbl'; AlCase_1 =:= addr; AlCase_1 =:= 'air-mark' -> true;
                    _ -> nil
                end) of
                    true -> nil;
                    false -> xa_be_a64_peep_retblk_take(al_cdr(Xs), al_cons(Ins, Acc), al_wrap((N + 1)))
                end
            end
    end.

%% Scan `xs` for identical unreachable-by-fallthrough local-labeled `ret` blocks, building `dup-m` (`L_dup -> L_first`).
% local
xa_be_a64_peep_retblk_scan(Xs, DeadFt, NonbrM, SeenM, DupM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> DupM;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (al_truthy(DeadFt) andalso
                (Op =:= lbl) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))) andalso
                (not maps:is_key(al_nth(1, Ins), NonbrM))) of
                true ->
                    Tk = xa_be_a64_peep_retblk_take(R1, nil, 0),
                    case (Tk =:= nil orelse Tk =:= []) of
                        true -> xa_be_a64_peep_retblk_scan(R1, nil, NonbrM, SeenM, DupM);
                        false ->
                            L = al_nth(1, Ins),
                            Body = al_car(Tk),
                            First = maps:get(Body, SeenM, nil),
                            case (First =:= nil orelse First =:= []) of
                                true -> xa_be_a64_peep_retblk_scan(al_cdr(Tk), true, NonbrM, al_put(SeenM, Body, L), DupM);
                                false -> xa_be_a64_peep_retblk_scan(al_cdr(Tk), true, NonbrM, SeenM, al_put(DupM, L, First))
                            end
                    end;
                false ->
                    Dft1 = ((Op =:= b) orelse (Op =:= 'b-far') orelse (Op =:= ret) orelse (Op =:= brk) orelse (Op =:= br)),
                    xa_be_a64_peep_retblk_scan(R1, Dft1, NonbrM, SeenM, DupM)
            end
    end.

%% Rewrite branch targets through `dup-m` and drop deduplicated unreachable `(lbl L_dup) ... (ret)` blocks.
% local
xa_be_a64_peep_retblk_rw(Xs, DupM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= lbl) andalso maps:is_key(al_nth(1, Ins), DupM)) of
                true -> Tk = xa_be_a64_peep_retblk_take(R1, nil, 0),
                case (Tk =:= nil orelse Tk =:= []) of
                    true -> xa_be_a64_peep_retblk_rw(R1, DupM, al_cons(Ins, Acc));
                    false -> xa_be_a64_peep_retblk_rw(al_cdr(Tk), DupM, Acc)
                end;
                false -> case ((Op =:= b) orelse (Op =:= 'b-far')) of
                    true -> Hit = maps:get(al_nth(1, Ins), DupM, nil),
                    xa_be_a64_peep_retblk_rw(
                        R1,
                        DupM,
                        al_cons(case (Hit =:= nil orelse Hit =:= []) of
                            true -> Ins;
                            false -> [Op, Hit]
                        end, Acc)
                    );
                    false -> case ((Op =:= bcond) orelse
                        (Op =:= 'bcond-far') orelse
                        (Op =:= cbz) orelse
                        (Op =:= 'cbz-far') orelse
                        (Op =:= cbnz) orelse
                        (Op =:= 'cbnz-far')) of
                        true -> Hit_1 = maps:get(al_nth(2, Ins), DupM, nil),
                        xa_be_a64_peep_retblk_rw(
                            R1,
                            DupM,
                            al_cons(case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                                true -> Ins;
                                false -> [Op, al_nth(1, Ins), Hit_1]
                            end, Acc)
                        );
                        false -> case ((Op =:= tbz) orelse (Op =:= 'tbz-far') orelse (Op =:= tbnz) orelse (Op =:= 'tbnz-far')) of
                            true -> Hit_2 = maps:get(al_nth(3, Ins), DupM, nil),
                            xa_be_a64_peep_retblk_rw(
                                R1,
                                DupM,
                                al_cons(case (Hit_2 =:= nil orelse Hit_2 =:= []) of
                                    true -> Ins;
                                    false -> [Op, al_nth(1, Ins), al_nth(2, Ins), Hit_2]
                                end, Acc)
                            );
                            false -> xa_be_a64_peep_retblk_rw(R1, DupM, al_cons(Ins, Acc))
                        end
                    end
                end
            end
    end.

%% Deduplicate identical unreachable-by-fallthrough local-labeled `ret` blocks (preserving `bp-lbls`; zero extra dynamic insns).
% local
xa_be_a64_peep_dedup_ret_blks(Xs, BpLbls) ->
    case ((xa_be_a64_ir_count_op_loop(Xs, ret, 0) < 2) orelse al_truthy(xa_be_a64_peep_has_op_p(Xs, br))) of
        true -> Xs;
        false ->
            Nonbr0 = case (BpLbls =:= nil orelse BpLbls =:= []) of
                true -> #{};
                false -> BpLbls
            end,
            NonbrM = xa_be_a64_peep_trap_nonbr_refs(Xs, Nonbr0),
            DupM = xa_be_a64_peep_retblk_scan(Xs, nil, NonbrM, #{}, #{}),
            case (al_len(DupM) =:= 0) of
                true -> Xs;
                false -> xa_be_a64_peep_retblk_rw(Xs, DupM, nil)
            end
    end.

%% Tail-merge identical framed/MV return & tail-call epilogues, `rt_val_t` return tails,
%% and identical unreachable-by-fallthrough `ret` blocks inside functions (preserving `bp-lbls`).
% local
xa_be_a64_peep_merge_epilogues_bp(Xs, BpLbls) ->
    case ((not ((is_list(Xs) andalso Xs =/= []) andalso
            (al_car(al_car(Xs)) =:= lbl) andalso
            is_list(al_car(al_cdr(al_car(Xs)))))) orelse
        al_truthy(xa_be_a64_str_pfx_p(al_car(al_cdr(al_car(Xs))), "__xat_"))) of
        true -> Xs;
        false ->
            HasMv = xa_be_a64_peep_has_mv_store_p(Xs),
            Sc = xa_be_a64_peep_epi_scan(Xs, nil, #{}, #{}, nil, HasMv),
            LblsM = al_nth(0, Sc),
            CntM = al_nth(1, Sc),
            Order = al_nth(2, Sc),
            Xs1 = case (al_len(CntM) =:= 0) of
                true -> Xs;
                false ->
                    Pfx = (".Ltm_" ++ (al_car(al_cdr(al_car(Xs))) ++ "_")),
                    PlanM = xa_be_a64_peep_epi_plan(Order, CntM, Pfx, LblsM, 0, #{}),
                    case (al_len(PlanM) =:= 0) of
                        true -> Xs;
                        false ->
                            Rw = xa_be_a64_peep_epi_rw(Xs, PlanM, #{}, nil, nil, HasMv),
                            case al_truthy(al_car(Rw)) of
                                true -> xa_be_a64_peep_strip_dead_blks(xa_be_a64_peep_thread_jmps_bp(al_cdr(Rw), BpLbls));
                                false -> Xs
                            end
                    end
            end,
            xa_be_a64_peep_dedup_ret_blks(Xs1, BpLbls)
    end.

%% Linear post-peephole X/D/Q pairing across up to three pure-reg or disjoint `[x29]` ops (restricted to `x29` when `fp-only` is true).
%% Runs a second pass when pass 1 makes progress, folds dead prologue nil-init stores, and merges duplicate epilogues preserving `bp-lbls`.
xa_be_a64_peep_pair_ldst_ex_bp(Xs, Acc, FpOnly, BpLbls) ->
    Ue = case al_truthy(FpOnly) of
        true -> 3;
        false -> xa_be_a64_peep_regs1617_ue_loop(Xs, nil, nil, 0)
    end,
    X16Ok = ((Ue band 1) =:= 0),
    X17Ok = ((Ue band 2) =:= 0),
    Xs1 = case ((Acc =:= nil orelse Acc =:= []) andalso
        (not al_truthy(xa_be_a64_peep_has_pair_p(Xs, FpOnly, X16Ok, X17Ok)))) of
        true -> Xs;
        false -> xa_be_a64_peep_pair_ldst_loop(Xs, Acc, FpOnly, X16Ok, X17Ok)
    end,
    Xs2 = case ((not (Xs1 =:= Xs)) andalso al_truthy(xa_be_a64_peep_has_pair_p(Xs1, FpOnly, X16Ok, X17Ok))) of
        true -> xa_be_a64_peep_pair_ldst_loop(Xs1, nil, FpOnly, X16Ok, X17Ok);
        false -> Xs1
    end,
    Xs3 = case ((not al_truthy(FpOnly)) andalso al_truthy(xa_be_a64_peep_has_rq_p(Xs2))) of
        true -> xa_be_a64_peep_pair_rq_loop(Xs2, #{}, (not al_truthy(xa_be_a64_peep_x16_ue_p(Xs2, nil))), nil);
        false -> Xs2
    end,
    Xs4 = case ((not al_truthy(FpOnly)) andalso (Acc =:= nil orelse Acc =:= [])) of
        true -> xa_be_a64_peep_fold_dead_fp_init(Xs3, nil);
        false -> Xs3
    end,
    case ((not al_truthy(FpOnly)) andalso (Acc =:= nil orelse Acc =:= [])) of
        true -> xa_be_a64_peep_merge_epilogues_bp(Xs4, BpLbls);
        false -> Xs4
    end.

xa_be_a64_peep_pair_ldst_ex(Xs, Acc, FpOnly) ->
    xa_be_a64_peep_pair_ldst_ex_bp(Xs, Acc, FpOnly, nil).

%% Emit each replacement in order and advance past its consumed instructions.
% local
xa_be_a64_peep_pair_ldst_loop(Xs, Acc, FpOnly, X16Ok, X17Ok) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Paired = xa_be_a64_peep_pair_at(Xs, FpOnly, X16Ok, X17Ok),
            case (Paired =:= nil orelse Paired =:= []) of
                true -> xa_be_a64_peep_pair_ldst_loop(al_cdr(Xs), al_cons(al_car(Xs), Acc), FpOnly, X16Ok, X17Ok);
                false ->
                    xa_be_a64_peep_pair_ldst_loop(
                        al_car(Paired),
                        xa_rev_prepend(al_cdr(Paired), Acc),
                        FpOnly,
                        X16Ok,
                        X17Ok
                    )
            end
    end.

%% Return true when opcode `op` defines a single GPR in operand slot 1.
xa_be_a64_peep_single_gpr_def_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'mov-rr'; AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= movk; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'adds-i'; AlCase_1 =:= 'subs-i'; AlCase_1 =:= 'adds-i12'; AlCase_1 =:= 'subs-i12'; AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'adds-r'; AlCase_1 =:= 'subs-r'; AlCase_1 =:= 'add-r-lsl'; AlCase_1 =:= 'add-r-lsr'; AlCase_1 =:= 'add-r-asr'; AlCase_1 =:= 'sub-r-lsl'; AlCase_1 =:= 'sub-r-lsr'; AlCase_1 =:= 'sub-r-asr'; AlCase_1 =:= 'and-r'; AlCase_1 =:= 'bic-r'; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'orn-r'; AlCase_1 =:= 'and-r-lsl'; AlCase_1 =:= 'and-r-lsr'; AlCase_1 =:= 'and-r-asr'; AlCase_1 =:= 'orr-r-lsl'; AlCase_1 =:= 'orr-r-lsr'; AlCase_1 =:= 'orr-r-asr'; AlCase_1 =:= 'eor-r-lsl'; AlCase_1 =:= 'eor-r-lsr'; AlCase_1 =:= 'eor-r-asr'; AlCase_1 =:= mul; AlCase_1 =:= smulh; AlCase_1 =:= umulh; AlCase_1 =:= sdiv; AlCase_1 =:= udiv; AlCase_1 =:= udiv32; AlCase_1 =:= madd; AlCase_1 =:= msub; AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'and-bm0'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'orr-bm0'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= 'eor-bm0'; AlCase_1 =:= lslv; AlCase_1 =:= lsrv; AlCase_1 =:= asrv; AlCase_1 =:= rorv; AlCase_1 =:= rorv32; AlCase_1 =:= 'ror-i32'; AlCase_1 =:= 'ror-i64'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= rbit; AlCase_1 =:= clz; AlCase_1 =:= rev; AlCase_1 =:= rev32; AlCase_1 =:= 'neg-r'; AlCase_1 =:= 'mvn-r'; AlCase_1 =:= cset; AlCase_1 =:= csel; AlCase_1 =:= csinc; AlCase_1 =:= csinv; AlCase_1 =:= csneg; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'fmov-xd'; AlCase_1 =:= 'fmov-xs'; AlCase_1 =:= 'fcvtzs-xd'; AlCase_1 =:= 'v-umov-b'; AlCase_1 =:= 'v-umov-h'; AlCase_1 =:= 'v-umov-s'; AlCase_1 =:= 'v-umov-d'; AlCase_1 =:= 'v-smov-b'; AlCase_1 =:= 'v-smov-h'; AlCase_1 =:= 'v-smov-s'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldrsb-rx' -> true;
        _ -> nil
    end.

%% Clean up fallthrough b/cond-br or cond-br-over-b at the tail of acc immediately before label lbl.
xa_be_a64_peep_trim_acc_lbl(Acc, Lbl) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Acc;
        false ->
            P0 = al_car(Acc),
            Op0 = al_car(P0),
            case ((Op0 =:= b) andalso (al_nth(1, P0) =:= Lbl)) of
                true -> xa_be_a64_peep_trim_acc_lbl(al_cdr(Acc), Lbl);
                false -> case (((Op0 =:= bcond) orelse
                        (Op0 =:= cbz) orelse
                        (Op0 =:= cbnz) orelse
                        (Op0 =:= tbz) orelse
                        (Op0 =:= tbnz)) andalso
                    (xa_be_a64_peep_br_tgt(P0) =:= Lbl)) of
                    true -> xa_be_a64_peep_trim_acc_lbl(al_cdr(Acc), Lbl);
                    false -> case ((Op0 =:= b) andalso
                        al_pairp(al_cdr(Acc)) andalso
                        al_truthy(begin
                            P1 = al_car(al_cdr(Acc)),
                            Op1 = al_car(P1),
                            (((Op1 =:= bcond) orelse
                                    (Op1 =:= cbz) orelse
                                    (Op1 =:= cbnz) orelse
                                    (Op1 =:= tbz) orelse
                                    (Op1 =:= tbnz)) andalso
                                (xa_be_a64_peep_br_tgt(P1) =:= Lbl))
                        end)) of
                        true -> Inv = xa_be_a64_peep_invert_br(al_car(al_cdr(Acc)), al_nth(1, P0)),
                        case (not (Inv =:= nil orelse Inv =:= [])) of
                            true -> al_cons(Inv, al_cdr(al_cdr(Acc)));
                            false -> Acc
                        end;
                        false -> Acc
                    end
                end
            end
    end.

%% Fold `(add-r rd rn rm)` or `(add-r-lsl rd rn rm sh)` into a following `[rd, #0]` load (overwriting `rd`, or with `rd` dead for FP/SIMD)
%% or store (when `rd` is proven dead afterwards) using register-offset `ldr-r*` / `str-r*`.
xa_be_a64_peep_fold_addr_rx(Ins, Ins1, Rest) ->
    Op = al_car(Ins),
    Rd = al_nth(1, Ins),
    Rn = al_nth(2, Ins),
    Rm = al_nth(3, Ins),
    Sh = case (Op =:= 'add-r-lsl') of
        true -> al_nth(4, Ins);
        false -> 0
    end,
    case (not ((Rd < 31) andalso
        (Rn < 31) andalso
        (Rm < 31) andalso
        (not (Rd =:= 29)) andalso
        (al_nth(2, Ins1) =:= Rd) andalso
        (al_nth(3, Ins1) =:= 0))) of
        true -> nil;
        false ->
            Li = xa_be_a64_peep_load_rx_info(al_car(Ins1)),
            case ((not (Li =:= nil orelse Li =:= [])) andalso
                al_truthy(case al_truthy(xa_be_a64_peep_fp_rx_op_p(al_car(Li))) of
                    true -> xa_be_a64_peep_gpr_dead_in_p(Rest, Rd, 4);
                    false ->
                        case (al_nth(1, Ins1) =:= Rd) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_be_a64_peep_gpr_dead_in_p(Rest, Rd, 4)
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
                    Si = xa_be_a64_peep_store_rx_info(al_car(Ins1)),
                    case ((not (Si =:= nil orelse Si =:= [])) andalso
                        (al_truthy(xa_be_a64_peep_fp_rx_op_p(al_car(Si))) orelse (not (al_nth(1, Ins1) =:= Rd))) andalso
                        al_truthy(xa_be_a64_peep_gpr_dead_in_p(Rest, Rd, 4))) of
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
    end.

%% Fold `(mov-rr d s) (cmp-i/tst-bm d ...) (bcond cc tgt) <op overwriting d>` when `1 <= d <= 17` and `tgt` is in `ret1-m`.
xa_be_a64_peep_fold_mov_cmp_br(D, S, R1, Ret1M) ->
    case (not ((D >= 1) andalso
        (D =< 17) andalso
        (is_list(R1) andalso R1 =/= []) andalso
        al_pairp(al_cdr(R1)) andalso
        al_pairp(al_cdr(al_cdr(R1))))) of
        true -> nil;
        false ->
            Ins1 = al_car(R1),
            Op1 = al_car(Ins1),
            Ins2 = al_car(al_cdr(R1)),
            Ins3 = al_car(al_cdr(al_cdr(R1))),
            case (((Op1 =:= 'cmp-i') orelse (Op1 =:= 'tst-bm') orelse (Op1 =:= 'tst-bm0')) andalso
                (al_nth(1, Ins1) =:= D) andalso
                (al_car(Ins2) =:= bcond) andalso
                maps:is_key(al_nth(2, Ins2), Ret1M)) of
                true ->
                    F3 = xa_be_a64_peep_fold_mov_op(D, S, Ins3),
                    case (F3 =:= nil orelse F3 =:= []) of
                        true -> nil;
                        false ->
                            I1p = case (Op1 =:= 'cmp-i') of
                                true -> ['cmp-i', S, al_nth(2, Ins1)];
                                false -> [Op1, S, al_nth(2, Ins1), al_nth(3, Ins1)]
                            end,
                            [I1p | [Ins2 | al_cons(F3, al_cdr(al_cdr(al_cdr(R1))))]]
                    end;
                false -> nil
            end
    end.

%% Return true for single-value AIR runtime helpers guaranteed to return with `[x28 + 224] == 0`.
xa_be_a64_peep_rt_sv_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case (al_len(Lbl) >= 6) of
                true ->
                    case (al_at(Lbl, 0) =:= 114) of
                        true ->
                            case (al_at(Lbl, 1) =:= 116) of
                                true ->
                                    case (al_at(Lbl, 2) =:= 95) of
                                        true ->
                                            case al_at(Lbl, 3) of
                                                97 -> ((Lbl =:= "rt_add2") orelse
                                                    (Lbl =:= "rt_add2_fold") orelse
                                                    (Lbl =:= "rt_alloc") orelse
                                                    (Lbl =:= "rt_alloc_slow"));
                                                98 -> ((Lbl =:= "rt_b_vec_ref") orelse
                                                    (Lbl =:= "rt_b_at") orelse
                                                    (Lbl =:= "rt_b_cons") orelse
                                                    (Lbl =:= "rt_b_equal") orelse
                                                    (Lbl =:= "rt_b_bytes_skip_ws") orelse
                                                    (Lbl =:= "rt_b_bytes_find_html_special") orelse
                                                    (Lbl =:= "rt_b_bytes_scan_atom") orelse
                                                    (Lbl =:= "rt_b_bytes_find_byte") orelse
                                                    (Lbl =:= "rt_b_map_get") orelse
                                                    (Lbl =:= "rt_b_map_put") orelse
                                                    (Lbl =:= "rt_b_map_get_raw") orelse
                                                    (Lbl =:= "rt_b_map_get_sym_raw") orelse
                                                    (Lbl =:= "rt_b_map_get_id_sub") orelse
                                                    (Lbl =:= "rt_b_map_get_str_sub") orelse
                                                    (Lbl =:= "rt_b_map_has") orelse
                                                    (Lbl =:= "rt_b_map_del") orelse
                                                    (Lbl =:= "rt_b_map_keys") orelse
                                                    (Lbl =:= "rt_b_make_map") orelse
                                                    (Lbl =:= "rt_b_reverse") orelse
                                                    (Lbl =:= "rt_b_substring") orelse
                                                    (Lbl =:= "rt_b_lt") orelse
                                                    (Lbl =:= "rt_b_gt") orelse
                                                    (Lbl =:= "rt_b_le") orelse
                                                    (Lbl =:= "rt_b_ge") orelse
                                                    (Lbl =:= "rt_b_num_eq") orelse
                                                    (Lbl =:= "rt_b_char_code_at") orelse
                                                    (Lbl =:= "rt_b_char_code") orelse
                                                    (Lbl =:= "rt_b_int") orelse
                                                    (Lbl =:= "rt_b_string_ref") orelse
                                                    (Lbl =:= "rt_b_car") orelse
                                                    (Lbl =:= "rt_b_cdr") orelse
                                                    (Lbl =:= "rt_b_bytes_concat") orelse
                                                    (Lbl =:= "rt_b_string_append") orelse
                                                    (Lbl =:= "rt_b_string_downcase") orelse
                                                    (Lbl =:= "rt_b_format_sexp") orelse
                                                    (Lbl =:= "rt_b_str") orelse
                                                    (Lbl =:= "rt_b_sym") orelse
                                                    (Lbl =:= "rt_b_len") orelse
                                                    (Lbl =:= "rt_b_length") orelse
                                                    (Lbl =:= "rt_b_nth") orelse
                                                    (Lbl =:= "rt_b_elt") orelse
                                                    (Lbl =:= "rt_b_member") orelse
                                                    (Lbl =:= "rt_b_append") orelse
                                                    (Lbl =:= "rt_b_assoc") orelse
                                                    (Lbl =:= "rt_b_put"));
                                                99 -> (Lbl =:= "rt_cmp");
                                                100 -> (Lbl =:= "rt_div2");
                                                101 -> (Lbl =:= "rt_equal_bool");
                                                102 -> ((Lbl =:= "rt_fbip_reverse") orelse (Lbl =:= "rt_fbip_map_put"));
                                                109 -> ((Lbl =:= "rt_mul2") orelse (Lbl =:= "rt_mod2") orelse (Lbl =:= "rt_mul2_fold"));
                                                110 -> (Lbl =:= "rt_neg");
                                                115 -> ((Lbl =:= "rt_sub2") orelse
                                                    (Lbl =:= "rt_str_append2") orelse
                                                    (Lbl =:= "rt_sub2_fold") orelse
                                                    (Lbl =:= "rt_str_range_to_sym") orelse
                                                    (Lbl =:= "rt_str_range_to_str"));
                                                _ -> nil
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

%% Clear cached `cmp-sig` when GPR `d` is overwritten (returning `cmp-sig` unchanged when unaffected).
xa_be_a64_peep_csig_kill(D, CmpSig) ->
    case ((CmpSig =:= nil orelse CmpSig =:= []) orelse
        ((not (D =:= al_nth(1, CmpSig))) andalso (not (D =:= al_nth(2, CmpSig))))) of
        true -> CmpSig;
        false -> nil
    end.

%% Sets (when `derived-p`) or clears GPR `d` in the mask `fpd` (x29, x30, SP and XZR are never tracked).
xa_be_a64_peep_fpd_set(D, DerivedP, Fpd) ->
    Bit = xa_be_a64_peep_gbit(D),
    case al_truthy(DerivedP) of
        true -> (Fpd bor Bit);
        false -> (Fpd bxor (Fpd band Bit))
    end.

%% True when GPR operand `r` is x29 itself or may hold an x29-derived frame address per `fpd`.
xa_be_a64_peep_fpd_src_p(R, Fpd) ->
    ((R =:= 29) orelse (not ((Fpd band xa_be_a64_peep_gbit(R)) =:= 0))).

%% True when the single-source ALU result of `ins` may be a frame address: its source is derived, or it is x29 and
%% the result is not provably `x29 + k` with `k < ssm` (an `l.alloca` buffer, outside the forwarded slot range).
xa_be_a64_peep_fpd_alu1_p(Ins, Op, Fpd, Ssm) ->
    S = al_nth(2, Ins),
    case (not (S =:= 29)) of
        true -> (not ((Fpd band xa_be_a64_peep_gbit(S)) =:= 0));
        false -> case (Op =:= 'mov-rr') of
            true -> (0 >= Ssm);
            false -> case ((Op =:= 'add-i') orelse (Op =:= 'adds-i')) of
                true -> (al_nth(3, Ins) >= Ssm);
                false -> case ((Op =:= 'sub-i') orelse (Op =:= 'subs-i')) of
                    true -> (al_wrap((0 - al_nth(3, Ins))) >= Ssm);
                    false -> case ((Op =:= 'add-i12') orelse (Op =:= 'adds-i12')) of
                        true -> (al_wrap((al_nth(3, Ins) * 4096)) >= Ssm);
                        false -> case ((Op =:= 'sub-i12') orelse (Op =:= 'subs-i12')) of
                            true -> (al_wrap((0 - al_wrap((al_nth(3, Ins) * 4096)))) >= Ssm);
                            false -> true
                        end
                    end
                end
            end
        end
    end.

%% Mask entering label `l` per tracker env `(vec in-m gbr gcall addr-m entry esc)`: direct-branch sources, `br` sources
%% at non-entry non-local or address-taken labels, and call sources (catch-handler entries) at address-taken labels.
xa_be_a64_peep_fpd_lbl_in(Env, L) ->
    In0 = maps:get(L, al_at(Env, 0), nil),
    In = case (In0 =:= nil orelse In0 =:= []) of
        true -> 0;
        false -> In0
    end,
    AddrP = maps:is_key(L, al_at(Env, 3)),
    In1 = case (al_truthy(AddrP) orelse
        ((not al_truthy(xa_be_x64_peep_local_lbl_p(L))) andalso (not (L =:= al_at(Env, 4))))) of
        true -> (In bor al_at(Env, 1));
        false -> In
    end,
    case al_truthy(AddrP) of
        true -> (In1 bor al_at(Env, 2));
        false -> In1
    end.

%% Advances `fpd` over one IR instruction: results computed from x29 or a derived register become derived, loads clear
%% theirs (unless `env` escaped), labels merge their entry mask, transfers end fallthrough, calls clobber x0..x17.
xa_be_a64_peep_fpd_step(Ins, Fpd, Env, Ssm) ->
    Op = al_car(Ins),
    Esc = al_at(Env, 5),
    case Op of
        lbl -> case al_truthy(Esc) of
            true -> 536870911;
            false -> (Fpd bor xa_be_a64_peep_fpd_lbl_in(Env, al_nth(1, Ins)))
        end;
        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= brk -> 0;
        AlCase_2 when AlCase_2 =:= 'mov-rr'; AlCase_2 =:= 'mvn-r'; AlCase_2 =:= 'neg-r'; AlCase_2 =:= clz; AlCase_2 =:= rbit; AlCase_2 =:= rev; AlCase_2 =:= rev32; AlCase_2 =:= 'ror-i32'; AlCase_2 =:= 'ror-i64'; AlCase_2 =:= 'add-i'; AlCase_2 =:= 'sub-i'; AlCase_2 =:= 'add-i12'; AlCase_2 =:= 'sub-i12'; AlCase_2 =:= 'adds-i'; AlCase_2 =:= 'subs-i'; AlCase_2 =:= 'adds-i12'; AlCase_2 =:= 'subs-i12'; AlCase_2 =:= 'and-bm'; AlCase_2 =:= 'and-bm0'; AlCase_2 =:= 'orr-bm'; AlCase_2 =:= 'orr-bm0'; AlCase_2 =:= 'eor-bm'; AlCase_2 =:= 'eor-bm0'; AlCase_2 =:= ubfm; AlCase_2 =:= sbfm -> xa_be_a64_peep_fpd_set(al_nth(1, Ins), xa_be_a64_peep_fpd_alu1_p(Ins, Op, Fpd, Ssm), Fpd);
        movk -> xa_be_a64_peep_fpd_set(al_nth(1, Ins), xa_be_a64_peep_fpd_src_p(al_nth(1, Ins), Fpd), Fpd);
        AlCase_3 when AlCase_3 =:= 'add-r'; AlCase_3 =:= 'sub-r'; AlCase_3 =:= 'adds-r'; AlCase_3 =:= 'subs-r'; AlCase_3 =:= 'add-ext'; AlCase_3 =:= 'sub-ext'; AlCase_3 =:= 'add-r-lsl'; AlCase_3 =:= 'add-r-lsr'; AlCase_3 =:= 'add-r-asr'; AlCase_3 =:= 'sub-r-lsl'; AlCase_3 =:= 'sub-r-lsr'; AlCase_3 =:= 'sub-r-asr'; AlCase_3 =:= 'and-r'; AlCase_3 =:= 'bic-r'; AlCase_3 =:= 'orr-r'; AlCase_3 =:= 'eor-r'; AlCase_3 =:= 'orn-r'; AlCase_3 =:= 'and-r-lsl'; AlCase_3 =:= 'and-r-lsr'; AlCase_3 =:= 'and-r-asr'; AlCase_3 =:= 'orr-r-lsl'; AlCase_3 =:= 'orr-r-lsr'; AlCase_3 =:= 'orr-r-asr'; AlCase_3 =:= 'eor-r-lsl'; AlCase_3 =:= 'eor-r-lsr'; AlCase_3 =:= 'eor-r-asr'; AlCase_3 =:= mul; AlCase_3 =:= smulh; AlCase_3 =:= umulh; AlCase_3 =:= sdiv; AlCase_3 =:= udiv; AlCase_3 =:= udiv32; AlCase_3 =:= lslv; AlCase_3 =:= lsrv; AlCase_3 =:= asrv; AlCase_3 =:= rorv; AlCase_3 =:= rorv32; AlCase_3 =:= csel; AlCase_3 =:= csinc; AlCase_3 =:= csinv; AlCase_3 =:= csneg -> xa_be_a64_peep_fpd_set(
            al_nth(1, Ins),
            case xa_be_a64_peep_fpd_src_p(al_nth(2, Ins), Fpd) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_a64_peep_fpd_src_p(al_nth(3, Ins), Fpd)
            end,
            Fpd
        );
        AlCase_4 when AlCase_4 =:= madd; AlCase_4 =:= msub -> xa_be_a64_peep_fpd_set(
            al_nth(1, Ins),
            case xa_be_a64_peep_fpd_src_p(al_nth(2, Ins), Fpd) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_be_a64_peep_fpd_src_p(al_nth(3, Ins), Fpd) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_be_a64_peep_fpd_src_p(al_nth(4, Ins), Fpd)
                    end
            end,
            Fpd
        );
        AlCase_5 when AlCase_5 =:= movz; AlCase_5 =:= movn; AlCase_5 =:= 'adr-lbl'; AlCase_5 =:= 'adr-lbl-add'; AlCase_5 =:= cset; AlCase_5 =:= 'mrs-cntvct'; AlCase_5 =:= 'mrs-tpidr'; AlCase_5 =:= 'mrs-ctr-el0'; AlCase_5 =:= 'mrs-sysreg'; AlCase_5 =:= 'stlxr-x'; AlCase_5 =:= 'stlxr-w'; AlCase_5 =:= 'stlxr-h'; AlCase_5 =:= 'stlxr-b' -> xa_be_a64_peep_fpd_set(al_nth(1, Ins), nil, Fpd);
        'adr-str-x' -> xa_be_a64_peep_fpd_set(al_nth(2, Ins), nil, Fpd);
        AlCase_6 when AlCase_6 =:= 'ldr-x'; AlCase_6 =:= 'ldur-x'; AlCase_6 =:= 'ldr-w'; AlCase_6 =:= 'ldur-w'; AlCase_6 =:= 'ldrsw-x'; AlCase_6 =:= 'ldursw-x'; AlCase_6 =:= 'ldr-h'; AlCase_6 =:= 'ldur-h'; AlCase_6 =:= 'ldrsh-x'; AlCase_6 =:= 'ldursh-x'; AlCase_6 =:= 'ldr-b'; AlCase_6 =:= 'ldur-b'; AlCase_6 =:= 'ldrsb-x'; AlCase_6 =:= 'ldursb-x'; AlCase_6 =:= 'ldar-x'; AlCase_6 =:= 'ldar-w'; AlCase_6 =:= 'ldar-h'; AlCase_6 =:= 'ldar-b'; AlCase_6 =:= 'ldaxr-x'; AlCase_6 =:= 'ldaxr-w'; AlCase_6 =:= 'ldaxr-h'; AlCase_6 =:= 'ldaxr-b'; AlCase_6 =:= 'casal-x'; AlCase_6 =:= 'casal-w'; AlCase_6 =:= 'casal-h'; AlCase_6 =:= 'casal-b'; AlCase_6 =:= 'ldr-rx'; AlCase_6 =:= 'ldr-rw'; AlCase_6 =:= 'ldrsw-rx'; AlCase_6 =:= 'ldr-rh'; AlCase_6 =:= 'ldrsh-rx'; AlCase_6 =:= 'ldr-rb'; AlCase_6 =:= 'ldrsb-rx'; AlCase_6 =:= 'adr-ldr-x'; AlCase_6 =:= 'fmov-xd'; AlCase_6 =:= 'fmov-xs'; AlCase_6 =:= 'fcvtzs-xd'; AlCase_6 =:= 'v-umov-b'; AlCase_6 =:= 'v-umov-h'; AlCase_6 =:= 'v-umov-s'; AlCase_6 =:= 'v-umov-d'; AlCase_6 =:= 'v-smov-b'; AlCase_6 =:= 'v-smov-h'; AlCase_6 =:= 'v-smov-s' -> xa_be_a64_peep_fpd_set(al_nth(1, Ins), Esc, Fpd);
        AlCase_7 when AlCase_7 =:= 'ldaddal-x'; AlCase_7 =:= 'ldaddal-w'; AlCase_7 =:= 'ldaddal-h'; AlCase_7 =:= 'ldaddal-b'; AlCase_7 =:= 'swpal-x'; AlCase_7 =:= 'swpal-w'; AlCase_7 =:= 'swpal-h'; AlCase_7 =:= 'swpal-b'; AlCase_7 =:= 'ldsetal-x'; AlCase_7 =:= 'ldsetal-w'; AlCase_7 =:= 'ldclral-x'; AlCase_7 =:= 'ldclral-w' -> xa_be_a64_peep_fpd_set(al_nth(2, Ins), Esc, Fpd);
        AlCase_8 when AlCase_8 =:= 'ldp-off'; AlCase_8 =:= 'ldp-post' -> xa_be_a64_peep_fpd_set(al_nth(2, Ins), Esc, xa_be_a64_peep_fpd_set(al_nth(1, Ins), Esc, Fpd));
        AlCase_9 when AlCase_9 =:= bl; AlCase_9 =:= blr; AlCase_9 =:= hvc; AlCase_9 =:= smc -> case al_truthy(Esc) of
            true -> (Fpd bor 262143);
            false -> (Fpd bxor (Fpd band 262143))
        end;
        svc -> xa_be_a64_peep_fpd_set(0, Esc, Fpd);
        AlCase_10 when AlCase_10 =:= 'str-x'; AlCase_10 =:= 'stur-x'; AlCase_10 =:= 'str-w'; AlCase_10 =:= 'stur-w'; AlCase_10 =:= 'str-h'; AlCase_10 =:= 'stur-h'; AlCase_10 =:= 'str-b'; AlCase_10 =:= 'stur-b'; AlCase_10 =:= 'str-d'; AlCase_10 =:= 'stur-d'; AlCase_10 =:= 'str-s'; AlCase_10 =:= 'stur-s'; AlCase_10 =:= 'str-q'; AlCase_10 =:= 'stur-q'; AlCase_10 =:= 'stlr-x'; AlCase_10 =:= 'stlr-w'; AlCase_10 =:= 'stlr-h'; AlCase_10 =:= 'stlr-b'; AlCase_10 =:= 'str-rx'; AlCase_10 =:= 'str-rw'; AlCase_10 =:= 'str-rh'; AlCase_10 =:= 'str-rb'; AlCase_10 =:= 'str-rd'; AlCase_10 =:= 'str-rs'; AlCase_10 =:= 'str-rq'; AlCase_10 =:= 'stp-off'; AlCase_10 =:= 'stp-pre'; AlCase_10 =:= 'stp-d-off'; AlCase_10 =:= 'stp-q-off'; AlCase_10 =:= bcond; AlCase_10 =:= 'bcond-far'; AlCase_10 =:= cbz; AlCase_10 =:= 'cbz-far'; AlCase_10 =:= cbnz; AlCase_10 =:= 'cbnz-far'; AlCase_10 =:= tbz; AlCase_10 =:= 'tbz-far'; AlCase_10 =:= tbnz; AlCase_10 =:= 'tbnz-far'; AlCase_10 =:= nop; AlCase_10 =:= 'dmb-oshld'; AlCase_10 =:= 'dmb-osh'; AlCase_10 =:= 'dmb-ishld'; AlCase_10 =:= 'dmb-ish'; AlCase_10 =:= 'dsb-ish'; AlCase_10 =:= 'dsb-ishst'; AlCase_10 =:= 'dsb-sy'; AlCase_10 =:= isb; AlCase_10 =:= wfi; AlCase_10 =:= yield; AlCase_10 =:= clrex; AlCase_10 =:= 'dc-cvau'; AlCase_10 =:= 'dc-cvac'; AlCase_10 =:= 'dc-civac'; AlCase_10 =:= 'dc-ivac'; AlCase_10 =:= 'ic-ivau'; AlCase_10 =:= 'msr-tpidr'; AlCase_10 =:= 'msr-sysreg'; AlCase_10 =:= 'cmp-r'; AlCase_10 =:= 'cmp-r-lsl'; AlCase_10 =:= 'cmp-r-lsr'; AlCase_10 =:= 'cmp-r-asr'; AlCase_10 =:= 'cmp-r-asr63'; AlCase_10 =:= 'cmp-i'; AlCase_10 =:= 'cmp-i12'; AlCase_10 =:= 'cmn-i'; AlCase_10 =:= 'cmn-i12'; AlCase_10 =:= 'ccmp-i'; AlCase_10 =:= 'cmp-sp'; AlCase_10 =:= 'tst-r'; AlCase_10 =:= 'tst-r-lsl'; AlCase_10 =:= 'tst-r-lsr'; AlCase_10 =:= 'tst-r-asr'; AlCase_10 =:= 'tst-bm'; AlCase_10 =:= 'tst-bm0'; AlCase_10 =:= 'fadd-d'; AlCase_10 =:= 'fsub-d'; AlCase_10 =:= 'fmul-d'; AlCase_10 =:= 'fdiv-d'; AlCase_10 =:= 'fsqrt-d'; AlCase_10 =:= 'frintm-d'; AlCase_10 =:= 'frintp-d'; AlCase_10 =:= 'frintz-d'; AlCase_10 =:= 'fmadd-d'; AlCase_10 =:= 'fmsub-d'; AlCase_10 =:= 'fcmp-d'; AlCase_10 =:= 'fcsel-d'; AlCase_10 =:= 'fmov-dd'; AlCase_10 =:= 'fmov-dx'; AlCase_10 =:= 'scvtf-dx'; AlCase_10 =:= 'fadd-s'; AlCase_10 =:= 'fsub-s'; AlCase_10 =:= 'fmul-s'; AlCase_10 =:= 'fdiv-s'; AlCase_10 =:= 'fsqrt-s'; AlCase_10 =:= 'fmadd-s'; AlCase_10 =:= 'fmsub-s'; AlCase_10 =:= 'fcmp-s'; AlCase_10 =:= 'fmov-ss'; AlCase_10 =:= 'fmov-sx'; AlCase_10 =:= 'fcvt-ds'; AlCase_10 =:= 'fcvt-sd'; AlCase_10 =:= 'fcvt-sh'; AlCase_10 =:= 'fcvt-hs'; AlCase_10 =:= 'v-fcvtl-h'; AlCase_10 =:= 'v-fcvtl2-h'; AlCase_10 =:= 'v-fcvtn-h'; AlCase_10 =:= 'v-fcvtn2-h'; AlCase_10 =:= 'ldr-d'; AlCase_10 =:= 'ldur-d'; AlCase_10 =:= 'ldr-s'; AlCase_10 =:= 'ldur-s'; AlCase_10 =:= 'ldr-q'; AlCase_10 =:= 'ldur-q'; AlCase_10 =:= 'ldr-rd'; AlCase_10 =:= 'ldr-rs'; AlCase_10 =:= 'ldr-rq'; AlCase_10 =:= 'ldp-d-off'; AlCase_10 =:= 'ldp-q-off'; AlCase_10 =:= 'cnt-8b'; AlCase_10 =:= 'addv-8b'; AlCase_10 =:= 'v-add'; AlCase_10 =:= 'v-sub'; AlCase_10 =:= 'v-mul'; AlCase_10 =:= 'v-mla'; AlCase_10 =:= 'v-smin'; AlCase_10 =:= 'v-smax'; AlCase_10 =:= 'v-cmeq'; AlCase_10 =:= 'v-cmgt'; AlCase_10 =:= 'v-fadd'; AlCase_10 =:= 'v-fsub'; AlCase_10 =:= 'v-fmul'; AlCase_10 =:= 'v-fdiv'; AlCase_10 =:= 'v-fsqrt'; AlCase_10 =:= 'v-fmla'; AlCase_10 =:= 'v-fmls'; AlCase_10 =:= 'v-fcmeq'; AlCase_10 =:= 'v-fcmgt'; AlCase_10 =:= 'v-orr'; AlCase_10 =:= 'v-and'; AlCase_10 =:= 'v-eor'; AlCase_10 =:= 'v-bsl'; AlCase_10 =:= 'v-mov'; AlCase_10 =:= 'v-fcvtl'; AlCase_10 =:= 'v-fcvtl2'; AlCase_10 =:= 'v-sxtl'; AlCase_10 =:= 'v-rev32'; AlCase_10 =:= 'v-sha1c'; AlCase_10 =:= 'v-sha1p'; AlCase_10 =:= 'v-sha1m'; AlCase_10 =:= 'v-sha1su0'; AlCase_10 =:= 'v-sha1h'; AlCase_10 =:= 'v-sha1su1'; AlCase_10 =:= 'v-sha256h'; AlCase_10 =:= 'v-sha256h2'; AlCase_10 =:= 'v-sha256su0'; AlCase_10 =:= 'v-sha256su1'; AlCase_10 =:= 'v-smull-h8'; AlCase_10 =:= 'v-smull2-h8'; AlCase_10 =:= 'v-smull-s4'; AlCase_10 =:= 'v-smull2-s4'; AlCase_10 =:= 'v-addp-s4'; AlCase_10 =:= 'v-saddlp-s4'; AlCase_10 =:= 'v-sdot-s4'; AlCase_10 =:= 'v-ushr'; AlCase_10 =:= 'v-usra'; AlCase_10 =:= 'v-addv'; AlCase_10 =:= 'v-sminv'; AlCase_10 =:= 'v-smaxv'; AlCase_10 =:= 'v-addp-d'; AlCase_10 =:= 'v-faddp-d'; AlCase_10 =:= 'v-dup-gpr'; AlCase_10 =:= 'v-dup-elt'; AlCase_10 =:= 'v-dup-s'; AlCase_10 =:= 'v-dup-d'; AlCase_10 =:= 'v-movi0'; AlCase_10 =:= 'fmov-di'; AlCase_10 =:= align8; AlCase_10 =:= align16; AlCase_10 =:= align32; AlCase_10 =:= zeros; AlCase_10 =:= bytes; AlCase_10 =:= u64; AlCase_10 =:= 'u64-lbl'; AlCase_10 =:= addr -> Fpd;
        _ -> 536870911
    end.

%% True when store `ins` addresses memory through a base or index register that may hold an x29-derived address.
xa_be_a64_peep_fpd_store_hit_p(Ins, Fpd) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'stlr-x'; AlCase_1 =:= 'stlr-w'; AlCase_1 =:= 'stlr-h'; AlCase_1 =:= 'stlr-b' -> (not ((Fpd band xa_be_a64_peep_gbit(al_nth(2, Ins))) =:= 0));
        AlCase_2 when AlCase_2 =:= 'str-rx'; AlCase_2 =:= 'str-rw'; AlCase_2 =:= 'str-rh'; AlCase_2 =:= 'str-rb'; AlCase_2 =:= 'str-rd'; AlCase_2 =:= 'str-rs'; AlCase_2 =:= 'str-rq' -> (not ((Fpd band (xa_be_a64_peep_gbit(al_nth(2, Ins)) bor xa_be_a64_peep_gbit(al_nth(3, Ins)))) =:= 0));
        AlCase_3 when AlCase_3 =:= 'stp-off'; AlCase_3 =:= 'stp-pre'; AlCase_3 =:= 'stp-d-off'; AlCase_3 =:= 'stp-q-off'; AlCase_3 =:= 'stlxr-x'; AlCase_3 =:= 'stlxr-w'; AlCase_3 =:= 'stlxr-h'; AlCase_3 =:= 'stlxr-b'; AlCase_3 =:= 'casal-x'; AlCase_3 =:= 'casal-w'; AlCase_3 =:= 'casal-h'; AlCase_3 =:= 'casal-b'; AlCase_3 =:= 'ldaddal-x'; AlCase_3 =:= 'ldaddal-w'; AlCase_3 =:= 'ldaddal-h'; AlCase_3 =:= 'ldaddal-b'; AlCase_3 =:= 'swpal-x'; AlCase_3 =:= 'swpal-w'; AlCase_3 =:= 'swpal-h'; AlCase_3 =:= 'swpal-b'; AlCase_3 =:= 'ldsetal-x'; AlCase_3 =:= 'ldsetal-w'; AlCase_3 =:= 'ldclral-x'; AlCase_3 =:= 'ldclral-w' -> (not ((Fpd band xa_be_a64_peep_gbit(al_nth(3, Ins))) =:= 0));
        _ -> nil
    end.

%% True when storing data register `r` through base `b` may let a frame address escape: a derived register anywhere, or
%% x29 itself into this frame (via x29, SP or a derived base). The runtime alone reloads x29 kept in TC/catch records.
xa_be_a64_peep_fpd_esc_data_p(R, B, Fpd) ->
    case (not ((Fpd band xa_be_a64_peep_gbit(R)) =:= 0)) of
        true -> true;
        false -> case (not (R =:= 29)) of
            true -> nil;
            false -> ((B =:= 29) orelse (B =:= 31) orelse (not ((Fpd band xa_be_a64_peep_gbit(B)) =:= 0)))
        end
    end.

%% True when `ins` lets a frame address escape to memory, FP/SIMD or TPIDR where a later load could return it; the
%% `stp x29, x30, [sp]` frame-record save is exempt (it holds the caller's frame pointer).
xa_be_a64_peep_fpd_escape_p(Ins, Fpd) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'stlr-x'; AlCase_1 =:= 'stlr-w'; AlCase_1 =:= 'stlr-h'; AlCase_1 =:= 'stlr-b'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb' -> xa_be_a64_peep_fpd_esc_data_p(al_nth(1, Ins), al_nth(2, Ins), Fpd);
        AlCase_2 when AlCase_2 =:= 'stlxr-x'; AlCase_2 =:= 'stlxr-w'; AlCase_2 =:= 'stlxr-h'; AlCase_2 =:= 'stlxr-b'; AlCase_2 =:= 'casal-x'; AlCase_2 =:= 'casal-w'; AlCase_2 =:= 'casal-h'; AlCase_2 =:= 'casal-b' -> xa_be_a64_peep_fpd_esc_data_p(al_nth(2, Ins), al_nth(3, Ins), Fpd);
        AlCase_3 when AlCase_3 =:= 'ldaddal-x'; AlCase_3 =:= 'ldaddal-w'; AlCase_3 =:= 'ldaddal-h'; AlCase_3 =:= 'ldaddal-b'; AlCase_3 =:= 'swpal-x'; AlCase_3 =:= 'swpal-w'; AlCase_3 =:= 'swpal-h'; AlCase_3 =:= 'swpal-b'; AlCase_3 =:= 'ldsetal-x'; AlCase_3 =:= 'ldsetal-w'; AlCase_3 =:= 'ldclral-x'; AlCase_3 =:= 'ldclral-w' -> xa_be_a64_peep_fpd_esc_data_p(al_nth(1, Ins), al_nth(3, Ins), Fpd);
        AlCase_4 when AlCase_4 =:= 'stp-off'; AlCase_4 =:= 'stp-pre' -> case (not ((al_nth(1, Ins) =:= 29) andalso (al_nth(2, Ins) =:= 30) andalso (al_nth(3, Ins) =:= 31))) of
            true ->
                case xa_be_a64_peep_fpd_esc_data_p(al_nth(1, Ins), al_nth(3, Ins), Fpd) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_be_a64_peep_fpd_esc_data_p(al_nth(2, Ins), al_nth(3, Ins), Fpd)
                end;
            false -> nil
        end;
        AlCase_5 when AlCase_5 =:= 'adr-str-x'; AlCase_5 =:= 'msr-tpidr'; AlCase_5 =:= 'msr-sysreg' -> xa_be_a64_peep_fpd_src_p(al_nth(1, Ins), Fpd);
        AlCase_6 when AlCase_6 =:= 'fmov-dx'; AlCase_6 =:= 'fmov-sx'; AlCase_6 =:= 'scvtf-dx' -> xa_be_a64_peep_fpd_src_p(al_nth(2, Ins), Fpd);
        'v-dup-gpr' -> xa_be_a64_peep_fpd_src_p(al_nth(3, Ins), Fpd);
        _ -> nil
    end.

%% Collects the labels whose address is taken (`adr-lbl`, `adr-lbl-add`, `u64-lbl`, `addr`): indirect-entry points.
xa_be_a64_peep_fpd_addr_lbls(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Xs),
            xa_be_a64_peep_fpd_addr_lbls(
                al_cdr(Xs),
                case al_car(Ins) of
                    AlCase_1 when AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add' -> al_put(Acc, al_nth(2, Ins), true);
                    AlCase_2 when AlCase_2 =:= 'u64-lbl'; AlCase_2 =:= addr -> al_put(Acc, al_nth(1, Ins), true);
                    _ -> Acc
                end
            )
    end.

%% Joins `fpd` into the entry mask of label `l` in `r` = `(vec in-m gbr gcall changed)`, flagging growth.
xa_be_a64_peep_fpd_join(R, L, Fpd) ->
    InM = al_at(R, 0),
    Old0 = maps:get(L, InM, nil),
    Old = case (Old0 =:= nil orelse Old0 =:= []) of
        true -> 0;
        false -> Old0
    end,
    New = (Old bor Fpd),
    case (New =:= Old) of
        true -> R;
        false -> al_vec([al_put(InM, L, New), al_at(R, 1), al_at(R, 2), true])
    end.

%% One linear pass of the tracker over `xs` under `env`: joins the mask at every branch into its target label (`br`
%% and calls into the indirect-entry masks); returns `(vec in-m gbr gcall changed)`, or nil when an address escapes.
xa_be_a64_peep_fpd_scan(Xs, Fpd, Env, Ssm, R) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> R;
        false ->
            Ins = al_car(Xs),
            case al_truthy(xa_be_a64_peep_fpd_escape_p(Ins, Fpd)) of
                true -> nil;
                false ->
                    xa_be_a64_peep_fpd_scan(
                        al_cdr(Xs),
                        xa_be_a64_peep_fpd_step(Ins, Fpd, Env, Ssm),
                        Env,
                        Ssm,
                        case (Fpd =:= 0) of
                            true -> R;
                            false ->
                                case al_car(Ins) of
                                    AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> xa_be_a64_peep_fpd_join(R, al_nth(1, Ins), Fpd);
                                    AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far' -> xa_be_a64_peep_fpd_join(R, al_nth(2, Ins), Fpd);
                                    AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= 'tbz-far'; AlCase_3 =:= tbnz; AlCase_3 =:= 'tbnz-far' -> xa_be_a64_peep_fpd_join(R, al_nth(3, Ins), Fpd);
                                    br -> case ((al_at(R, 1) bor Fpd) =:= al_at(R, 1)) of
                                        true -> R;
                                        false -> al_vec([al_at(R, 0), (al_at(R, 1) bor Fpd), al_at(R, 2), true])
                                    end;
                                    AlCase_4 when AlCase_4 =:= bl; AlCase_4 =:= blr -> case ((al_at(R, 2) bor Fpd) =:= al_at(R, 2)) of
                                        true -> R;
                                        false -> al_vec([al_at(R, 0), al_at(R, 1), (al_at(R, 2) bor Fpd), true])
                                    end;
                                    _ -> R
                                end
                        end
                    )
            end
    end.

%% Iterates the pre-scan until every label's entry mask is stable (masks only grow over 29 bits), returning the env
%% for `xa-be-a64-peep-run-loop`; an escape or the bound yields the escape env, where every register counts as derived.
xa_be_a64_peep_fpd_fix(Xs, Env, Ssm, Iters) ->
    R = xa_be_a64_peep_fpd_scan(Xs, 0, Env, Ssm, al_vec([al_at(Env, 0), al_at(Env, 1), al_at(Env, 2), nil])),
    case ((R =:= nil orelse R =:= []) orelse (al_truthy(al_at(R, 3)) andalso (Iters =< 0))) of
        true -> al_vec([#{}, 536870911, 536870911, al_at(Env, 3), al_at(Env, 4), true]);
        false -> case (not al_truthy(al_at(R, 3))) of
            true -> Env;
            false -> xa_be_a64_peep_fpd_fix(
                Xs,
                al_vec([al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(Env, 3), al_at(Env, 4), nil]),
                Ssm,
                al_wrap((Iters - 1))
            )
        end
    end.

%% Zero-alloc prescan checking whether any instruction in `xs` can derive or escape an `x29` frame address from `fpd == 0`.
% local
xa_be_a64_peep_fpd_may_derive_p(Xs, Ssm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= brk; AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= movk; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= cset; AlCase_1 =:= 'mrs-cntvct'; AlCase_1 =:= 'mrs-tpidr'; AlCase_1 =:= 'mrs-ctr-el0'; AlCase_1 =:= 'mrs-sysreg'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldar-x'; AlCase_1 =:= 'ldar-w'; AlCase_1 =:= 'ldar-h'; AlCase_1 =:= 'ldar-b'; AlCase_1 =:= 'ldaxr-x'; AlCase_1 =:= 'ldaxr-w'; AlCase_1 =:= 'ldaxr-h'; AlCase_1 =:= 'ldaxr-b'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldrsb-rx'; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'fmov-xd'; AlCase_1 =:= 'fmov-xs'; AlCase_1 =:= 'fcvtzs-xd'; AlCase_1 =:= 'v-umov-b'; AlCase_1 =:= 'v-umov-h'; AlCase_1 =:= 'v-umov-s'; AlCase_1 =:= 'v-umov-d'; AlCase_1 =:= 'v-smov-b'; AlCase_1 =:= 'v-smov-h'; AlCase_1 =:= 'v-smov-s'; AlCase_1 =:= 'ldp-off'; AlCase_1 =:= 'ldp-post'; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= svc; AlCase_1 =:= hvc; AlCase_1 =:= smc; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'str-rq'; AlCase_1 =:= 'stp-d-off'; AlCase_1 =:= 'stp-q-off'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= nop; AlCase_1 =:= 'dmb-oshld'; AlCase_1 =:= 'dmb-osh'; AlCase_1 =:= 'dmb-ishld'; AlCase_1 =:= 'dmb-ish'; AlCase_1 =:= 'dsb-ish'; AlCase_1 =:= 'dsb-ishst'; AlCase_1 =:= 'dsb-sy'; AlCase_1 =:= isb; AlCase_1 =:= wfi; AlCase_1 =:= yield; AlCase_1 =:= clrex; AlCase_1 =:= 'dc-cvau'; AlCase_1 =:= 'dc-cvac'; AlCase_1 =:= 'dc-civac'; AlCase_1 =:= 'dc-ivac'; AlCase_1 =:= 'ic-ivau'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-r-lsl'; AlCase_1 =:= 'cmp-r-lsr'; AlCase_1 =:= 'cmp-r-asr'; AlCase_1 =:= 'cmp-r-asr63'; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmp-i12'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmn-i12'; AlCase_1 =:= 'ccmp-i'; AlCase_1 =:= 'cmp-sp'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'tst-r-lsl'; AlCase_1 =:= 'tst-r-lsr'; AlCase_1 =:= 'tst-r-asr'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'tst-bm0'; AlCase_1 =:= 'fadd-d'; AlCase_1 =:= 'fsub-d'; AlCase_1 =:= 'fmul-d'; AlCase_1 =:= 'fdiv-d'; AlCase_1 =:= 'fsqrt-d'; AlCase_1 =:= 'frintm-d'; AlCase_1 =:= 'frintp-d'; AlCase_1 =:= 'frintz-d'; AlCase_1 =:= 'fmadd-d'; AlCase_1 =:= 'fmsub-d'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcsel-d'; AlCase_1 =:= 'fmov-dd'; AlCase_1 =:= 'fadd-s'; AlCase_1 =:= 'fsub-s'; AlCase_1 =:= 'fmul-s'; AlCase_1 =:= 'fdiv-s'; AlCase_1 =:= 'fsqrt-s'; AlCase_1 =:= 'fmadd-s'; AlCase_1 =:= 'fmsub-s'; AlCase_1 =:= 'fcmp-s'; AlCase_1 =:= 'fmov-ss'; AlCase_1 =:= 'fcvt-ds'; AlCase_1 =:= 'fcvt-sd'; AlCase_1 =:= 'fcvt-sh'; AlCase_1 =:= 'fcvt-hs'; AlCase_1 =:= 'v-fcvtl-h'; AlCase_1 =:= 'v-fcvtl2-h'; AlCase_1 =:= 'v-fcvtn-h'; AlCase_1 =:= 'v-fcvtn2-h'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldr-s'; AlCase_1 =:= 'ldur-s'; AlCase_1 =:= 'ldr-q'; AlCase_1 =:= 'ldur-q'; AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'ldr-rs'; AlCase_1 =:= 'ldr-rq'; AlCase_1 =:= 'ldp-d-off'; AlCase_1 =:= 'ldp-q-off'; AlCase_1 =:= 'cnt-8b'; AlCase_1 =:= 'addv-8b'; AlCase_1 =:= 'v-add'; AlCase_1 =:= 'v-sub'; AlCase_1 =:= 'v-mul'; AlCase_1 =:= 'v-mla'; AlCase_1 =:= 'v-smin'; AlCase_1 =:= 'v-smax'; AlCase_1 =:= 'v-cmeq'; AlCase_1 =:= 'v-cmgt'; AlCase_1 =:= 'v-fadd'; AlCase_1 =:= 'v-fsub'; AlCase_1 =:= 'v-fmul'; AlCase_1 =:= 'v-fdiv'; AlCase_1 =:= 'v-fsqrt'; AlCase_1 =:= 'v-fmla'; AlCase_1 =:= 'v-fmls'; AlCase_1 =:= 'v-fcmeq'; AlCase_1 =:= 'v-fcmgt'; AlCase_1 =:= 'v-orr'; AlCase_1 =:= 'v-and'; AlCase_1 =:= 'v-eor'; AlCase_1 =:= 'v-bsl'; AlCase_1 =:= 'v-mov'; AlCase_1 =:= 'v-fcvtl'; AlCase_1 =:= 'v-fcvtl2'; AlCase_1 =:= 'v-sxtl'; AlCase_1 =:= 'v-rev32'; AlCase_1 =:= 'v-sha1c'; AlCase_1 =:= 'v-sha1p'; AlCase_1 =:= 'v-sha1m'; AlCase_1 =:= 'v-sha1su0'; AlCase_1 =:= 'v-sha1h'; AlCase_1 =:= 'v-sha1su1'; AlCase_1 =:= 'v-sha256h'; AlCase_1 =:= 'v-sha256h2'; AlCase_1 =:= 'v-sha256su0'; AlCase_1 =:= 'v-sha256su1'; AlCase_1 =:= 'v-smull-h8'; AlCase_1 =:= 'v-smull2-h8'; AlCase_1 =:= 'v-smull-s4'; AlCase_1 =:= 'v-smull2-s4'; AlCase_1 =:= 'v-addp-s4'; AlCase_1 =:= 'v-saddlp-s4'; AlCase_1 =:= 'v-sdot-s4'; AlCase_1 =:= 'v-ushr'; AlCase_1 =:= 'v-usra'; AlCase_1 =:= 'v-addv'; AlCase_1 =:= 'v-sminv'; AlCase_1 =:= 'v-smaxv'; AlCase_1 =:= 'v-addp-d'; AlCase_1 =:= 'v-faddp-d'; AlCase_1 =:= 'v-dup-elt'; AlCase_1 =:= 'v-dup-s'; AlCase_1 =:= 'v-dup-d'; AlCase_1 =:= 'v-movi0'; AlCase_1 =:= 'fmov-di'; AlCase_1 =:= align8; AlCase_1 =:= align16; AlCase_1 =:= align32; AlCase_1 =:= zeros; AlCase_1 =:= bytes; AlCase_1 =:= u64; AlCase_1 =:= 'u64-lbl'; AlCase_1 =:= addr -> xa_be_a64_peep_fpd_may_derive_p(al_cdr(Xs), Ssm);
                AlCase_2 when AlCase_2 =:= 'mov-rr'; AlCase_2 =:= 'mvn-r'; AlCase_2 =:= 'neg-r'; AlCase_2 =:= clz; AlCase_2 =:= rbit; AlCase_2 =:= rev; AlCase_2 =:= rev32; AlCase_2 =:= 'ror-i32'; AlCase_2 =:= 'ror-i64'; AlCase_2 =:= 'add-i'; AlCase_2 =:= 'sub-i'; AlCase_2 =:= 'add-i12'; AlCase_2 =:= 'sub-i12'; AlCase_2 =:= 'adds-i'; AlCase_2 =:= 'subs-i'; AlCase_2 =:= 'adds-i12'; AlCase_2 =:= 'subs-i12'; AlCase_2 =:= 'and-bm'; AlCase_2 =:= 'and-bm0'; AlCase_2 =:= 'orr-bm'; AlCase_2 =:= 'orr-bm0'; AlCase_2 =:= 'eor-bm'; AlCase_2 =:= 'eor-bm0'; AlCase_2 =:= ubfm; AlCase_2 =:= sbfm -> case ((al_nth(2, Ins) =:= 29) andalso
                    (al_car(al_cdr(Ins)) < 29) andalso
                    al_truthy(xa_be_a64_peep_fpd_alu1_p(Ins, Op, 0, Ssm))) of
                    true -> true;
                    false -> xa_be_a64_peep_fpd_may_derive_p(al_cdr(Xs), Ssm)
                end;
                AlCase_3 when AlCase_3 =:= 'add-r'; AlCase_3 =:= 'sub-r'; AlCase_3 =:= 'adds-r'; AlCase_3 =:= 'subs-r'; AlCase_3 =:= 'add-ext'; AlCase_3 =:= 'sub-ext'; AlCase_3 =:= 'add-r-lsl'; AlCase_3 =:= 'add-r-lsr'; AlCase_3 =:= 'add-r-asr'; AlCase_3 =:= 'sub-r-lsl'; AlCase_3 =:= 'sub-r-lsr'; AlCase_3 =:= 'sub-r-asr'; AlCase_3 =:= 'and-r'; AlCase_3 =:= 'bic-r'; AlCase_3 =:= 'orr-r'; AlCase_3 =:= 'eor-r'; AlCase_3 =:= 'orn-r'; AlCase_3 =:= 'and-r-lsl'; AlCase_3 =:= 'and-r-lsr'; AlCase_3 =:= 'and-r-asr'; AlCase_3 =:= 'orr-r-lsl'; AlCase_3 =:= 'orr-r-lsr'; AlCase_3 =:= 'orr-r-asr'; AlCase_3 =:= 'eor-r-lsl'; AlCase_3 =:= 'eor-r-lsr'; AlCase_3 =:= 'eor-r-asr'; AlCase_3 =:= mul; AlCase_3 =:= smulh; AlCase_3 =:= umulh; AlCase_3 =:= sdiv; AlCase_3 =:= udiv; AlCase_3 =:= udiv32; AlCase_3 =:= lslv; AlCase_3 =:= lsrv; AlCase_3 =:= asrv; AlCase_3 =:= rorv; AlCase_3 =:= rorv32; AlCase_3 =:= csel; AlCase_3 =:= csinc; AlCase_3 =:= csinv; AlCase_3 =:= csneg -> case ((al_car(al_cdr(Ins)) < 29) andalso ((al_nth(2, Ins) =:= 29) orelse (al_nth(3, Ins) =:= 29))) of
                    true -> true;
                    false -> xa_be_a64_peep_fpd_may_derive_p(al_cdr(Xs), Ssm)
                end;
                AlCase_4 when AlCase_4 =:= madd; AlCase_4 =:= msub -> case ((al_car(al_cdr(Ins)) < 29) andalso
                    ((al_nth(2, Ins) =:= 29) orelse (al_nth(3, Ins) =:= 29) orelse (al_nth(4, Ins) =:= 29))) of
                    true -> true;
                    false -> xa_be_a64_peep_fpd_may_derive_p(al_cdr(Xs), Ssm)
                end;
                AlCase_5 when AlCase_5 =:= 'str-x'; AlCase_5 =:= 'stur-x'; AlCase_5 =:= 'str-w'; AlCase_5 =:= 'stur-w'; AlCase_5 =:= 'str-h'; AlCase_5 =:= 'stur-h'; AlCase_5 =:= 'str-b'; AlCase_5 =:= 'stur-b'; AlCase_5 =:= 'stlr-x'; AlCase_5 =:= 'stlr-w'; AlCase_5 =:= 'stlr-h'; AlCase_5 =:= 'stlr-b'; AlCase_5 =:= 'str-rx'; AlCase_5 =:= 'str-rw'; AlCase_5 =:= 'str-rh'; AlCase_5 =:= 'str-rb' -> case ((al_car(al_cdr(Ins)) =:= 29) andalso ((al_nth(2, Ins) =:= 29) orelse (al_nth(2, Ins) =:= 31))) of
                    true -> true;
                    false -> xa_be_a64_peep_fpd_may_derive_p(al_cdr(Xs), Ssm)
                end;
                AlCase_6 when AlCase_6 =:= 'stlxr-x'; AlCase_6 =:= 'stlxr-w'; AlCase_6 =:= 'stlxr-h'; AlCase_6 =:= 'stlxr-b'; AlCase_6 =:= 'casal-x'; AlCase_6 =:= 'casal-w'; AlCase_6 =:= 'casal-h'; AlCase_6 =:= 'casal-b' -> case ((al_nth(2, Ins) =:= 29) andalso ((al_nth(3, Ins) =:= 29) orelse (al_nth(3, Ins) =:= 31))) of
                    true -> true;
                    false -> xa_be_a64_peep_fpd_may_derive_p(al_cdr(Xs), Ssm)
                end;
                AlCase_7 when AlCase_7 =:= 'ldaddal-x'; AlCase_7 =:= 'ldaddal-w'; AlCase_7 =:= 'ldaddal-h'; AlCase_7 =:= 'ldaddal-b'; AlCase_7 =:= 'swpal-x'; AlCase_7 =:= 'swpal-w'; AlCase_7 =:= 'swpal-h'; AlCase_7 =:= 'swpal-b'; AlCase_7 =:= 'ldsetal-x'; AlCase_7 =:= 'ldsetal-w'; AlCase_7 =:= 'ldclral-x'; AlCase_7 =:= 'ldclral-w' -> case ((al_nth(1, Ins) =:= 29) andalso ((al_nth(3, Ins) =:= 29) orelse (al_nth(3, Ins) =:= 31))) of
                    true -> true;
                    false -> xa_be_a64_peep_fpd_may_derive_p(al_cdr(Xs), Ssm)
                end;
                AlCase_8 when AlCase_8 =:= 'stp-off'; AlCase_8 =:= 'stp-pre' -> case ((not ((al_car(al_cdr(Ins)) =:= 29) andalso (al_nth(2, Ins) =:= 30) andalso (al_nth(3, Ins) =:= 31))) andalso
                    ((al_car(al_cdr(Ins)) =:= 29) orelse (al_nth(2, Ins) =:= 29)) andalso
                    ((al_nth(3, Ins) =:= 29) orelse (al_nth(3, Ins) =:= 31))) of
                    true -> true;
                    false -> xa_be_a64_peep_fpd_may_derive_p(al_cdr(Xs), Ssm)
                end;
                AlCase_9 when AlCase_9 =:= 'adr-str-x'; AlCase_9 =:= 'msr-tpidr'; AlCase_9 =:= 'msr-sysreg' -> case (al_car(al_cdr(Ins)) =:= 29) of
                    true -> true;
                    false -> xa_be_a64_peep_fpd_may_derive_p(al_cdr(Xs), Ssm)
                end;
                AlCase_10 when AlCase_10 =:= 'fmov-dx'; AlCase_10 =:= 'fmov-sx'; AlCase_10 =:= 'scvtf-dx' -> case (al_nth(2, Ins) =:= 29) of
                    true -> true;
                    false -> xa_be_a64_peep_fpd_may_derive_p(al_cdr(Xs), Ssm)
                end;
                'v-dup-gpr' -> case (al_nth(3, Ins) =:= 29) of
                    true -> true;
                    false -> xa_be_a64_peep_fpd_may_derive_p(al_cdr(Xs), Ssm)
                end;
                _ -> true
            end
    end.

%% Builds the frame-address tracker env for `xs` (nil when slot forwarding is off or no instruction can derive from `x29`).
xa_be_a64_peep_fpd_env(Xs, Ssm) ->
    case ((Ssm >= 0) orelse (not al_truthy(xa_be_a64_peep_fpd_may_derive_p(Xs, Ssm)))) of
        true -> nil;
        false ->
            xa_be_a64_peep_fpd_fix(
                Xs,
                al_vec([
                    #{},
                    0,
                    0,
                    xa_be_a64_peep_fpd_addr_lbls(Xs, #{}),
                    case ((is_list(Xs) andalso Xs =/= []) andalso (al_car(al_car(Xs)) =:= lbl)) of
                        true -> al_nth(1, al_car(Xs));
                        false -> nil
                    end,
                    nil
                ]),
                Ssm,
                64
            )
    end.

%% Fold `(cset d cc); (and-r/orr-r xd a b)` into 1-insn `(csel xd other 31 cc)` / `(csinc xd other 31 (inv cc))`
%% when `other` is proven boolean (`(zext . 0)` in `ext-m`) and `d` is overwritten or dead in `tail`.
xa_be_a64_peep_fold_cset_bitop(Ins, Ins1, Tail, ExtM) ->
    Op1 = al_car(Ins1),
    case (not ((al_car(Ins) =:= cset) andalso
        ((Op1 =:= 'and-r') orelse (Op1 =:= 'orr-r')) andalso
        (xa_be_a64_cc_code(al_nth(2, Ins)) < 14))) of
        true -> nil;
        false ->
            D = al_nth(1, Ins),
            Cc = al_nth(2, Ins),
            Xd = al_nth(1, Ins1),
            A = al_nth(2, Ins1),
            B = al_nth(3, Ins1),
            Other = case ((A =:= D) andalso (not (B =:= D))) of
                true -> B;
                false -> case ((B =:= D) andalso (not (A =:= D))) of
                    true -> A;
                    false -> -1
                end
            end,
            case ((D >= 0) andalso
                (D =< 28) andalso
                (Xd >= 0) andalso
                (Xd =< 28) andalso
                (Other >= 0) andalso
                (Other =< 28) andalso
                (xa_be_a64_peep_reg_ext(Other, ExtM) =:= [zext | 0]) andalso
                ((Xd =:= D) orelse al_truthy(xa_be_a64_peep_gpr_dead_in_p(Tail, D, 16)))) of
                true ->
                    case (Op1 =:= 'and-r') of
                        true -> [csel, Xd, Other, 31, Cc];
                        false -> [csinc, Xd, Other, 31, xa_be_a64_invert_cc(Cc)]
                    end;
                false -> nil
            end
    end.

%% Fold two equality compares against constants differing in exactly one bit `(A ^ B == 1 << k)`:
%% 1) `cmp r, A; b.eq L; cmp r, B; b.eq L`       -> `orr x16, r, #(1<<k); cmp x16, #(A|B); b.eq L`
%% 2) `cmp r, A; b.eq L_in; cmp r, B; b.ne L_out; L_in:` -> `orr x16, r, #(1<<k); cmp x16, #(A|B); b.ne L_out`
xa_be_a64_peep_fold_cmp_1bit(R, A, R1, FlagM, X16OkP, CopyM) ->
    case ((not al_truthy(X16OkP)) orelse
        (FlagM =:= nil orelse FlagM =:= []) orelse
        (R < 0) orelse
        (R > 28) orelse
        (R =:= 16) orelse
        (A < 0) orelse
        (A > 4095) orelse
        (not ((is_list(R1) andalso R1 =/= []) andalso
            al_pairp(al_cdr(R1)) andalso
            al_pairp(al_cdr(al_cdr(R1)))))) of
        true -> nil;
        false ->
            B1 = al_nth(0, R1),
            C2 = al_nth(1, R1),
            B2 = al_nth(2, R1),
            Tail = al_cdr(al_cdr(al_cdr(R1))),
            case (not ((al_car(B1) =:= bcond) andalso
                ((al_nth(1, B1) =:= "eq") orelse (al_nth(1, B1) =:= "e")) andalso
                (al_car(C2) =:= 'cmp-i') andalso
                (xa_be_a64_peep_cp_reg(al_nth(1, C2), CopyM) =:= R) andalso
                (al_nth(2, C2) >= 0) andalso
                (al_nth(2, C2) =< 4095) andalso
                (al_car(B2) =:= bcond))) of
                true -> nil;
                false ->
                    B = al_nth(2, C2),
                    Diff = (A bxor B),
                    K = case (Diff =:= 1) of
                        true -> 0;
                        false -> xa_be_a64_imm_pow2_k(Diff)
                    end,
                    Hi = (A bor B),
                    L1 = al_nth(2, B1),
                    Cc2 = al_nth(1, B2),
                    L2 = al_nth(2, B2),
                    case ((K < 0) orelse (K > 11) orelse (Hi > 4095)) of
                        true -> nil;
                        false ->
                            OrrIns = ['orr-bm', 16, R, (al_wrap((64 - K)) band 63), 0],
                            CmpIns = ['cmp-i', 16, Hi],
                            case (((Cc2 =:= "eq") orelse (Cc2 =:= "e")) andalso
                                (L1 =:= L2) andalso
                                al_truthy(xa_be_a64_peep_flags_dead_both_p(Tail, L1, FlagM)) andalso
                                al_truthy(xa_be_a64_peep_x16_dead_tail_p(Tail, X16OkP, 12))) of
                                true -> [OrrIns | [CmpIns | al_cons([bcond, "eq", L1], Tail)]];
                                false -> case ((Cc2 =:= "ne") andalso
                                    al_truthy(xa_be_a64_peep_leading_lbl_p(Tail, L1)) andalso
                                    al_truthy(xa_be_a64_peep_flags_dead_both_p(Tail, L2, FlagM)) andalso
                                    al_truthy(xa_be_a64_peep_x16_dead_tail_p(Tail, X16OkP, 12))) of
                                    true -> [OrrIns | [CmpIns | al_cons([bcond, "ne", L2], Tail)]];
                                    false -> nil
                                end
                            end
                    end
            end
    end.

%% True when `ins` is a straight-line non-flag-touching op safe to factor out of an identical-tail branch diamond.
% local
xa_be_a64_peep_td_s_ok_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'mov-rr'; AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= movk; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'add-r-lsl'; AlCase_1 =:= 'add-r-lsr'; AlCase_1 =:= 'add-r-asr'; AlCase_1 =:= 'sub-r-lsl'; AlCase_1 =:= 'sub-r-lsr'; AlCase_1 =:= 'sub-r-asr'; AlCase_1 =:= 'and-r'; AlCase_1 =:= 'bic-r'; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'orn-r'; AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'and-bm0'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'orr-bm0'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= 'eor-bm0'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= 'neg-r'; AlCase_1 =:= 'mvn-r'; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'fmov-dd'; AlCase_1 =:= 'fmov-di'; AlCase_1 =:= 'v-movi0'; AlCase_1 =:= 'v-mov' -> true;
        _ -> nil
    end.

%% True when `ins` is safe inside the hoisted test block `T` of a tail-diamond (no labels, calls, far branches, or frame/TC stores).
% local
xa_be_a64_peep_td_t_ok_p(Ins, Tgt) ->
    Op = al_car(Ins),
    case al_truthy(case Op of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= brk; AlCase_1 =:= svc; AlCase_1 =:= hvc; AlCase_1 =:= smc; AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'ldp-post'; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= 'tbnz-far' -> true;
        _ -> nil
    end) of
        true -> nil;
        false -> case ((Op =:= bcond) orelse
            (Op =:= cbz) orelse
            (Op =:= cbnz) orelse
            (Op =:= tbz) orelse
            (Op =:= tbnz)) of
            true -> (not (xa_be_a64_peep_br_tgt(Ins) =:= Tgt));
            false -> case al_truthy(case Op of
                AlCase_2 when AlCase_2 =:= 'str-x'; AlCase_2 =:= 'stur-x'; AlCase_2 =:= 'str-w'; AlCase_2 =:= 'stur-w'; AlCase_2 =:= 'str-h'; AlCase_2 =:= 'stur-h'; AlCase_2 =:= 'str-b'; AlCase_2 =:= 'stur-b'; AlCase_2 =:= 'str-d'; AlCase_2 =:= 'stur-d'; AlCase_2 =:= 'str-s'; AlCase_2 =:= 'stur-s'; AlCase_2 =:= 'str-q'; AlCase_2 =:= 'stur-q' -> ((al_nth(2, Ins) =:= 29) orelse (al_nth(2, Ins) =:= 28) orelse (al_nth(2, Ins) =:= 31));
                AlCase_3 when AlCase_3 =:= 'stp-off'; AlCase_3 =:= 'stp-d-off'; AlCase_3 =:= 'stp-q-off' -> ((al_nth(3, Ins) =:= 29) orelse (al_nth(3, Ins) =:= 28) orelse (al_nth(3, Ins) =:= 31));
                _ -> nil
            end) of
                true -> nil;
                false -> true
            end
        end
    end.

%% Extract `(list seq-s ljoin after-mid)` from `r1` matching `S(0..4); (b ljoin); (lbl tgt)`.
% local
xa_be_a64_peep_td_take_s(Xs, Tgt, Rem, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= b) andalso
            al_pairp(al_cdr(Xs)) andalso
            (al_car(al_car(al_cdr(Xs))) =:= lbl) andalso
            (al_nth(1, al_car(al_cdr(Xs))) =:= Tgt) andalso
            (not (al_nth(1, al_car(Xs)) =:= Tgt))) of
            true -> [lists:reverse(Acc), al_nth(1, al_car(Xs)), al_cdr(al_cdr(Xs))];
            false -> case ((Rem =< 0) orelse (not al_truthy(xa_be_a64_peep_td_s_ok_p(al_car(Xs))))) of
                true -> nil;
                false -> xa_be_a64_peep_td_take_s(al_cdr(Xs), Tgt, al_wrap((Rem - 1)), al_cons(al_car(Xs), Acc))
            end
        end
    end.

%% Match exact prefix `seq` at the front of `xs`, returning the suffix after `seq`, or `'no`.
% local
xa_be_a64_peep_td_match_seq(Xs, Seq) ->
    case (Seq =:= nil orelse Seq =:= []) of
        true -> Xs;
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (not (al_car(Xs) =:= al_car(Seq)))) of
            true -> no;
            false -> xa_be_a64_peep_td_match_seq(al_cdr(Xs), al_cdr(Seq))
        end
    end.

%% Scan `1..6` test insns `T` at `after-mid` for a duplicate `seq-s` followed by `(b ljoin)` or `(lbl ljoin)`.
% local
xa_be_a64_peep_td_scan_t(Xs, Br, Tgt, SeqS, Ljoin, Rem, TAcc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse
        (Rem =< 0) orelse
        (not al_truthy(xa_be_a64_peep_td_t_ok_p(al_car(Xs), Tgt)))) of
        true -> nil;
        false ->
            T1 = al_cons(al_car(Xs), TAcc),
            Nxt = al_cdr(Xs),
            Aft = xa_be_a64_peep_td_match_seq(Nxt, SeqS),
            case ((not (Aft =:= no)) andalso
                (((is_list(Aft) andalso Aft =/= []) andalso
                        (al_car(al_car(Aft)) =:= b) andalso
                        (al_nth(1, al_car(Aft)) =:= Ljoin)) orelse
                    al_truthy(xa_be_a64_peep_leading_lbl_p(Aft, Ljoin)))) of
                true ->
                    case (not (SeqS =:= nil orelse SeqS =:= [])) of
                        true -> al_cons(xa_be_a64_peep_invert_br(Br, Tgt), xa_append_fast(lists:reverse(T1), al_cons([lbl, Tgt], Nxt)));
                        false -> case al_truthy(xa_be_x64_peep_local_lbl_p(Ljoin)) of
                            true -> al_cons(xa_be_a64_peep_invert_br(Br, Ljoin), xa_append_fast(lists:reverse(T1), Aft));
                            false -> nil
                        end
                    end;
                false -> xa_be_a64_peep_td_scan_t(Nxt, Br, Tgt, SeqS, Ljoin, al_wrap((Rem - 1)), T1)
            end
    end.

%% True when `xs` (`seq-s` of a tail-diamond) has no upward-exposed read of AArch64 IP0/IP1 scratch `x16`/`x17`
%% (mask `196608`), treating `movk` as read+write so factoring `seq-s` below `(lbl tgt)` never leaves `x16`/`x17` live across a label.
% local
xa_be_a64_peep_td_s_no_x1617_ue_p(Xs, Defd) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Ud = xa_be_a64_peep_live_ud(Ins, 477630463, 477626369, nil),
            U = (Ud band 536870911),
            D = case (Op =:= movk) of
                true -> xa_be_a64_peep_gbit(al_nth(1, Ins));
                false -> (Ud bsr 29)
            end,
            case ((Ud =:= 536870911) orelse (not (((U band (Defd bxor 536870911)) band 196608) =:= 0))) of
                true -> nil;
                false -> xa_be_a64_peep_td_s_no_x1617_ue_p(al_cdr(Xs), (Defd bor D))
            end
    end.

%% Hoist an identical-tail branch diamond (`br L_mid; S; b L_j; L_mid: T; S; (b|lbl) L_j`) into
%% `(inv br) L_mid; T; L_mid: S; (b|lbl) L_j`, eliminating duplicate edge copies and an unconditional branch.
xa_be_a64_peep_fold_tail_diamond(Br, R1, Tgt, RefM, BackM) ->
    case ((RefM =:= nil orelse RefM =:= []) orelse
        (not al_truthy(xa_be_x64_peep_local_lbl_p(Tgt))) orelse
        (not (maps:get(Tgt, RefM, nil) =:= 1)) orelse
        maps:is_key(Tgt, BackM) orelse
        al_null(xa_be_a64_peep_invert_br(Br, Tgt))) of
        true -> nil;
        false ->
            Sp = xa_be_a64_peep_td_take_s(R1, Tgt, 4, nil),
            case ((Sp =:= nil orelse Sp =:= []) orelse
                (not al_truthy(xa_be_a64_peep_td_s_no_x1617_ue_p(al_nth(0, Sp), 0)))) of
                true -> nil;
                false -> xa_be_a64_peep_td_scan_t(al_nth(2, Sp), Br, Tgt, al_nth(0, Sp), al_nth(1, Sp), 6, nil)
            end
    end.

%% True when `op` is a vector/word reg-indexed load/store safe for `(idx, 11)` payload-offset sharing (excludes byte `xstr` loads).
% local
xa_be_a64_post_idx11_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'ldr-rs'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rq'; AlCase_1 =:= 'str-rq' -> true;
        _ -> nil
    end.

%% True when `(add-i 16 base 11); (op rt 16 idx 0)` is an unscaled vector-payload indexed access with non-`x16` base/idx/dest.
% local
xa_be_a64_post_idx11_pair_p(I0, I1) ->
    case (al_car(I0) =:= 'add-i') of
        true ->
            case (al_nth(1, I0) =:= 16) of
                true ->
                    case (al_nth(3, I0) =:= 11) of
                        true ->
                            case al_truthy(begin
                                B = al_nth(2, I0),
                                ((B >= 0) andalso (B =< 28) andalso (not (B =:= 16)))
                            end) of
                                true ->
                                    case al_truthy(xa_be_a64_post_idx11_op_p(al_car(I1))) of
                                        true ->
                                            case (al_nth(2, I1) =:= 16) of
                                                true ->
                                                    case (al_nth(4, I1) =:= 0) of
                                                        true ->
                                                            case al_truthy(begin
                                                                Idx = al_nth(3, I1),
                                                                ((Idx >= 0) andalso (Idx =< 28) andalso (not (Idx =:= 16)))
                                                            end) of
                                                                true ->
                                                                    ((not al_truthy(case al_car(I1) of
                                                                            AlCase_1 when AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw' -> true;
                                                                            _ -> nil
                                                                        end)) orelse
                                                                        (not (al_nth(1, I1) =:= 16)));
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

%% Collect a straight-line run of instructions sharing `(add-i 16 idx 11)` across `>= 2` `(add-i 16 base 11); (op rt 16 idx 0)` pairs.
%% Returns `(list cnt rev-out tail)` where `rev-out` holds rewritten instructions (after the leading `(add-i 16 idx 11)`).
% local
xa_be_a64_post_idx11_run(Xs, Idx, Cnt, RevOut) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Cnt, RevOut, nil];
        false -> case (al_pairp(al_cdr(Xs)) andalso
            al_truthy(xa_be_a64_post_idx11_pair_p(al_car(Xs), al_car(al_cdr(Xs)))) andalso
            (al_nth(3, al_car(al_cdr(Xs))) =:= Idx)) of
            true -> I0 = al_car(Xs),
            I1 = al_car(al_cdr(Xs)),
            Ni1 = [al_car(I1), al_nth(1, I1), al_nth(2, I0), 16, 0],
            Tail = al_cdr(al_cdr(Xs)),
            KillsIdx = case al_truthy(case al_car(I1) of
                AlCase_1 when AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx' -> true;
                _ -> nil
            end) of
                true ->
                    (al_nth(1, I1) =:= Idx);
                false -> nil
            end,
            case al_truthy(KillsIdx) of
                true -> [al_wrap((Cnt + 1)), al_cons(Ni1, RevOut), Tail];
                false -> xa_be_a64_post_idx11_run(Tail, Idx, al_wrap((Cnt + 1)), al_cons(Ni1, RevOut))
            end;
            false -> Ins = al_car(Xs),
            Op = al_car(Ins),
            Ud = xa_be_a64_peep_live_ud(Ins, 477630463, 477626369, nil),
            U = (Ud band 536870911),
            D = case (Op =:= movk) of
                true -> xa_be_a64_peep_gbit(al_nth(1, Ins));
                false -> (Ud bsr 29)
            end,
            case ((Op =:= lbl) orelse
                (Op =:= b) orelse
                (Op =:= 'b-far') orelse
                (Op =:= bcond) orelse
                (Op =:= 'bcond-far') orelse
                (Op =:= cbz) orelse
                (Op =:= cbnz) orelse
                (Op =:= tbz) orelse
                (Op =:= tbnz) orelse
                (Op =:= bl) orelse
                (Op =:= blr) orelse
                (Op =:= br) orelse
                (Op =:= ret) orelse
                (Op =:= brk) orelse
                (Op =:= svc) orelse
                (not (((U bor D) band 65536) =:= 0)) orelse
                (not ((D band xa_be_a64_peep_gbit(Idx)) =:= 0))) of
                true -> [Cnt, RevOut, Xs];
                false -> xa_be_a64_post_idx11_run(al_cdr(Xs), Idx, Cnt, al_cons(Ins, RevOut))
            end
        end
    end.

%% Share `(add-i 16 idx 11)` across multi-array indexed vector loads/stores within one basic block `fwd` (live-out `lout`).
xa_be_a64_post_share_idx11_blk(Fwd, Lout, Acc, Chg) ->
    case (Fwd =:= nil orelse Fwd =:= []) of
        true -> al_cons(Chg, lists:reverse(Acc));
        false -> case (al_pairp(al_cdr(Fwd)) andalso
            al_truthy(xa_be_a64_post_idx11_pair_p(al_car(Fwd), al_car(al_cdr(Fwd))))) of
            true -> Idx = al_nth(3, al_car(al_cdr(Fwd))),
            Run = xa_be_a64_post_idx11_run(Fwd, Idx, 0, nil),
            Cnt = al_nth(0, Run),
            RevOut = al_nth(1, Run),
            Tail = al_nth(2, Run),
            case ((Cnt >= 2) andalso al_truthy(xa_be_a64_post_x16_dead_blk_p(Tail, Lout))) of
                true ->
                    xa_be_a64_post_share_idx11_blk(
                        Tail,
                        Lout,
                        xa_append_fast(RevOut, al_cons(['add-i', 16, Idx, 11], Acc)),
                        true
                    );
                false -> xa_be_a64_post_share_idx11_blk(al_cdr(Fwd), Lout, al_cons(al_car(Fwd), Acc), Chg)
            end;
            false -> xa_be_a64_post_share_idx11_blk(al_cdr(Fwd), Lout, al_cons(al_car(Fwd), Acc), Chg)
        end
    end.

%% True when `mid` is flag-neutral, straight-line, and neither reads nor writes GPR bit `rbit` (and never writes `extra-wbit`).
% local
xa_be_a64_post_cset_mid_ok_p(Mid, Rbit, ExtraWbit) ->
    Op = al_car(Mid),
    case (al_truthy(xa_be_a64_peep_flag_sink_p(Op)) orelse
        al_truthy(xa_be_a64_peep_flag_reader_p(Op)) orelse
        al_truthy(case Op of
            AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= cbz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= brk; AlCase_1 =:= svc; AlCase_1 =:= hvc; AlCase_1 =:= smc; AlCase_1 =:= adcs; AlCase_1 =:= adc; AlCase_1 =:= 'msr-sysreg' -> true;
            _ -> nil
        end)) of
        true -> nil;
        false ->
            Ud = xa_be_a64_peep_live_ud(Mid, 477630463, 477626369, nil),
            U = (Ud band 536870911),
            D = (Ud bsr 29),
            ((((U bor D) band Rbit) =:= 0) andalso ((ExtraWbit =:= 0) orelse ((D band ExtraWbit) =:= 0)))
    end.

%% Scan backward up to `fuel` neutral instructions in `rev-tail` for `(cset r cc)` or 1-bit `(and-bm r rn immr 0)`.
%% Returns `(cons new-br-op remaining-rev-without-def)` or nil.
% local
xa_be_a64_post_find_cset_def(RevTail, Bop, R, Rbit, Tgt, Fuel, MidsFwd) ->
    case ((RevTail =:= nil orelse RevTail =:= []) orelse (Fuel < 0)) of
        true -> nil;
        false ->
            Ins = al_car(RevTail),
            Op = al_car(Ins),
            case ((Op =:= cset) andalso (al_nth(1, Ins) =:= R) andalso (xa_be_a64_cc_code(al_nth(2, Ins)) < 14)) of
                true -> Cc = case (Bop =:= cbz) of
                    true -> xa_be_a64_invert_cc(al_nth(2, Ins));
                    false -> al_nth(2, Ins)
                end,
                al_cons([bcond, Cc, Tgt], xa_rev_prepend(MidsFwd, al_cdr(RevTail)));
                false -> case ((Op =:= 'and-bm') andalso
                    (al_nth(1, Ins) =:= R) andalso
                    (al_nth(4, Ins) =:= 0) andalso
                    (al_nth(2, Ins) < 31) andalso
                    ((MidsFwd =:= nil orelse MidsFwd =:= []) orelse
                        ((al_nth(2, Ins) >= 0) andalso
                            (al_nth(2, Ins) =< 28) andalso
                            al_truthy(xa_be_a64_post_mids_no_write_p(MidsFwd, xa_be_a64_peep_gbit(al_nth(2, Ins))))))) of
                    true -> Bit = (al_wrap((64 - al_nth(3, Ins))) band 63),
                    al_cons([
    case (Bop =:= cbz) of
        true -> tbz;
        false -> tbnz
    end,
    al_nth(2, Ins),
    Bit,
    Tgt
], xa_rev_prepend(MidsFwd, al_cdr(RevTail)));
                    false -> case ((Fuel > 0) andalso al_truthy(xa_be_a64_post_cset_mid_ok_p(Ins, Rbit, 0))) of
                        true -> xa_be_a64_post_find_cset_def(
                            al_cdr(RevTail),
                            Bop,
                            R,
                            Rbit,
                            Tgt,
                            al_wrap((Fuel - 1)),
                            al_cons(Ins, MidsFwd)
                        );
                        false -> nil
                    end
                end
            end
    end.

%% True when no instruction in `mids` writes any GPR in bitmask `wbit`.
% local
xa_be_a64_post_mids_no_write_p(Mids, Wbit) ->
    case ((Mids =:= nil orelse Mids =:= []) orelse (Wbit =:= 0)) of
        true -> true;
        false -> case al_truthy(begin
            M = al_car(Mids),
            Ud = xa_be_a64_peep_live_ud(M, 477630463, 477626369, nil),
            D = case (al_car(M) =:= movk) of
                true -> xa_be_a64_peep_gbit(al_nth(1, M));
                false -> case (Ud =:= 536870911) of
                    true -> 536870911;
                    false -> (Ud bsr 29)
                end
            end,
            (not ((D band Wbit) =:= 0))
        end) of
            true -> nil;
            false -> xa_be_a64_post_mids_no_write_p(al_cdr(Mids), Wbit)
        end
    end.

%% True when NZCV flags are proven dead entering the fallthrough block `next-fwd` (`nil` = end of function).
% local
xa_be_a64_post_flags_dead_ft_p(NextFwd, FlagM) ->
    case (NextFwd =:= nil orelse NextFwd =:= []) of
        true -> true;
        false -> case (al_car(al_car(NextFwd)) =:= lbl) of
            true -> L = al_nth(1, al_car(NextFwd)),
            case ((not (FlagM =:= nil orelse FlagM =:= [])) andalso maps:is_key(L, FlagM)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_a64_peep_flags_dead_blk_p(xa_be_a64_peep_first_nonlbl_tail(NextFwd), FlagM, 16)
            end;
            false -> xa_be_a64_peep_flags_dead_blk_p(NextFwd, FlagM, 16)
        end
    end.

%% Advance 29-bit `b1` (`{0, 1}` boolean) GPR bitmask across one AArch64 IR instruction `ins`.
% local
xa_be_a64_post_b1_step(Ins, B1m) ->
    Op = al_car(Ins),
    Ud = xa_be_a64_peep_live_ud(Ins, 477630463, 477626369, nil),
    D = case (Op =:= movk) of
        true -> xa_be_a64_peep_gbit(al_nth(1, Ins));
        false -> case ((Op =:= bl) orelse (Op =:= blr)) of
            true -> ((Ud bsr 29) bor 262144);
            false -> case (Ud =:= 536870911) of
                true -> 536870911;
                false -> (Ud bsr 29)
            end
        end
    end,
    B1a = (B1m band (536870911 bxor D)),
    case ((Op =:= cset) andalso (al_nth(1, Ins) < 29)) of
        true -> (B1a bor xa_be_a64_peep_gbit(al_nth(1, Ins)));
        false -> case ((Op =:= movz) andalso
            (al_nth(1, Ins) < 29) andalso
            (al_nth(3, Ins) =:= 0) andalso
            (al_nth(2, Ins) >= 0) andalso
            (al_nth(2, Ins) =< 1)) of
            true -> (B1a bor xa_be_a64_peep_gbit(al_nth(1, Ins)));
            false -> case ((Op =:= 'and-bm') andalso
                (al_nth(1, Ins) < 29) andalso
                (al_nth(3, Ins) =:= 0) andalso
                (al_nth(4, Ins) =:= 0)) of
                true -> (B1a bor xa_be_a64_peep_gbit(al_nth(1, Ins)));
                false -> case ((Op =:= 'eor-bm') andalso
                    (al_nth(1, Ins) < 29) andalso
                    (al_nth(3, Ins) =:= 0) andalso
                    (al_nth(4, Ins) =:= 0) andalso
                    (al_nth(2, Ins) < 29) andalso
                    (not ((B1m band xa_be_a64_peep_gbit(al_nth(2, Ins))) =:= 0))) of
                    true -> (B1a bor xa_be_a64_peep_gbit(al_nth(1, Ins)));
                    false -> case ((Op =:= 'mov-rr') andalso
                        (al_nth(1, Ins) < 29) andalso
                        (al_nth(2, Ins) < 29) andalso
                        (not ((B1m band xa_be_a64_peep_gbit(al_nth(2, Ins))) =:= 0))) of
                        true -> (B1a bor xa_be_a64_peep_gbit(al_nth(1, Ins)));
                        false -> case ((Op =:= 'and-r') andalso
                            (al_nth(1, Ins) < 29) andalso
                            (((al_nth(2, Ins) < 29) andalso (not ((B1m band xa_be_a64_peep_gbit(al_nth(2, Ins))) =:= 0))) orelse
                                ((al_nth(3, Ins) < 29) andalso (not ((B1m band xa_be_a64_peep_gbit(al_nth(3, Ins))) =:= 0))))) of
                            true -> (B1a bor xa_be_a64_peep_gbit(al_nth(1, Ins)));
                            false -> case (((Op =:= 'orr-r') orelse (Op =:= 'eor-r')) andalso
                                (al_nth(1, Ins) < 29) andalso
                                (al_nth(2, Ins) < 29) andalso
                                (al_nth(3, Ins) < 29) andalso
                                (not ((B1m band xa_be_a64_peep_gbit(al_nth(2, Ins))) =:= 0)) andalso
                                (not ((B1m band xa_be_a64_peep_gbit(al_nth(3, Ins))) =:= 0))) of
                                true -> (B1a bor xa_be_a64_peep_gbit(al_nth(1, Ins)));
                                false -> case ((Op =:= csel) andalso
                                    (al_nth(1, Ins) < 29) andalso
                                    ((al_nth(2, Ins) =:= 31) orelse
                                        ((al_nth(2, Ins) < 29) andalso (not ((B1m band xa_be_a64_peep_gbit(al_nth(2, Ins))) =:= 0)))) andalso
                                    ((al_nth(3, Ins) =:= 31) orelse
                                        ((al_nth(3, Ins) < 29) andalso (not ((B1m band xa_be_a64_peep_gbit(al_nth(3, Ins))) =:= 0))))) of
                                    true -> (B1a bor xa_be_a64_peep_gbit(al_nth(1, Ins)));
                                    false -> case ((Op =:= csinc) andalso
                                        (al_nth(1, Ins) < 29) andalso
                                        (al_nth(3, Ins) =:= 31) andalso
                                        ((al_nth(2, Ins) =:= 31) orelse
                                            ((al_nth(2, Ins) < 29) andalso (not ((B1m band xa_be_a64_peep_gbit(al_nth(2, Ins))) =:= 0))))) of
                                        true -> (B1a bor xa_be_a64_peep_gbit(al_nth(1, Ins)));
                                        false -> B1a
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Track `b1` (`{0, 1}`) GPR bitmask forward over `n` instructions of `fwd`.
% local
xa_be_a64_post_b1_mask(Fwd, N, B1m) ->
    case ((Fwd =:= nil orelse Fwd =:= []) orelse (N =< 0)) of
        true -> B1m;
        false -> xa_be_a64_post_b1_mask(al_cdr(Fwd), al_wrap((N - 1)), xa_be_a64_post_b1_step(al_car(Fwd), B1m))
    end.

%% Meet outgoing `b1` mask `out` into successor block `sid` of map `bm` (first visit sets `out`, else bitwise AND).
% local
xa_be_a64_post_b1_meet(Bm, Sid, Out, Chg) ->
    case ((Sid =:= nil orelse Sid =:= []) orelse (Sid < 0)) of
        true -> al_cons(Chg, Bm);
        false ->
            Prev = maps:get(Sid, Bm, nil),
            case (Prev =:= nil orelse Prev =:= []) of
                true -> al_cons(true, al_put(Bm, Sid, Out));
                false -> case ((Prev band Out) =:= Prev) of
                    true -> al_cons(Chg, Bm);
                    false -> al_cons(true, al_put(Bm, Sid, (Prev band Out)))
                end
            end
    end.

%% Meet `out` into all local branch targets `tgts` via `lbl-m`.
% local
xa_be_a64_post_b1_meet_tgts(Tgts, LblM, Out, Bm, Chg) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> al_cons(Chg, Bm);
        false ->
            Sid = maps:get(al_car(Tgts), LblM, nil),
            R = xa_be_a64_post_b1_meet(Bm, Sid, Out, Chg),
            xa_be_a64_post_b1_meet_tgts(al_cdr(Tgts), LblM, Out, al_cdr(R), al_car(R))
    end.

%% One forward sweep of cross-block `b1` dataflow across `bvec[i..n)`.
% local
xa_be_a64_post_b1_sweep(Bvec, I, N, LblM, Bm, Chg) ->
    case (I >= N) of
        true -> al_cons(Chg, Bm);
        false ->
            Cur = maps:get(I, Bm, nil),
            case (Cur =:= nil orelse Cur =:= []) of
                true -> xa_be_a64_post_b1_sweep(Bvec, al_wrap((I + 1)), N, LblM, Bm, Chg);
                false ->
                    Blk = al_at(Bvec, I),
                    Fwd = lists:reverse(al_nth(1, Blk)),
                    Out = xa_be_a64_post_b1_mask(Fwd, xa_list_len(Fwd), Cur),
                    R1 = case (al_truthy(al_nth(6, Blk)) andalso (al_wrap((I + 1)) < N)) of
                        true -> xa_be_a64_post_b1_meet(Bm, al_wrap((I + 1)), Out, Chg);
                        false -> al_cons(Chg, Bm)
                    end,
                    R2 = xa_be_a64_post_b1_meet_tgts(al_nth(4, Blk), LblM, Out, al_cdr(R1), al_car(R1)),
                    xa_be_a64_post_b1_sweep(Bvec, al_wrap((I + 1)), N, LblM, al_cdr(R2), al_car(R2))
            end
    end.

%% Bounded forward fixpoint solving per-block entry `b1` (`{0, 1}`) GPR bitmasks (`bm[0] = 0`);
%% fails closed to `nil` (empty masks) if the iteration bound expires before convergence.
xa_be_a64_post_b1_solve(Bvec, LblM, Bm, Rem) ->
    case (Rem =< 0) of
        true -> nil;
        false ->
            R = xa_be_a64_post_b1_sweep(Bvec, 0, al_len(Bvec), LblM, Bm, nil),
            case al_truthy(al_car(R)) of
                true -> xa_be_a64_post_b1_solve(Bvec, LblM, al_cdr(R), al_wrap((Rem - 1)));
                false -> al_cdr(R)
            end
    end.

%% Compute forward list of per-instruction `live-after` GPR bitmasks from reversed block instructions `rev-ins` and `lout`.
% local
xa_be_a64_post_live_after(RevIns, Live, CallUseM, Acc) ->
    case (RevIns =:= nil orelse RevIns =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(RevIns),
            Ud = xa_be_a64_peep_live_ud(Ins, 477630463, 477626369, CallUseM),
            U = (Ud band 536870911),
            D = (Ud bsr 29),
            Lprev = (U bor (Live band (536870911 bxor D))),
            xa_be_a64_post_live_after(al_cdr(RevIns), Lprev, CallUseM, al_cons(Live, Acc))
    end.

%% Try exact-liveness `(sbfm d s 63 63); (eor-r xd x d); (sub-r xd xd d)` -> `(eor-r-asr xd x s 63); (sub-r-asr xd xd s 63)`.
% local
xa_be_a64_post_try_asr63_neg(I0, I1, I2, La2) ->
    case (not ((al_car(I0) =:= sbfm) andalso
        (al_nth(3, I0) =:= 63) andalso
        (al_nth(4, I0) =:= 63) andalso
        (al_car(I1) =:= 'eor-r') andalso
        (al_car(I2) =:= 'sub-r'))) of
        true -> nil;
        false ->
            D = al_nth(1, I0),
            S = al_nth(2, I0),
            Xd = al_nth(1, I1),
            A = al_nth(2, I1),
            B = al_nth(3, I1),
            X = case ((A =:= D) andalso (not (B =:= D))) of
                true -> B;
                false -> case ((B =:= D) andalso (not (A =:= D))) of
                    true -> A;
                    false -> -1
                end
            end,
            case ((D >= 0) andalso
                (D =< 28) andalso
                (S >= 0) andalso
                (S =< 28) andalso
                (Xd >= 0) andalso
                (Xd =< 28) andalso
                (X >= 0) andalso
                (X =< 28) andalso
                (not (Xd =:= D)) andalso
                (not (Xd =:= S)) andalso
                (al_nth(1, I2) =:= Xd) andalso
                (al_nth(2, I2) =:= Xd) andalso
                (al_nth(3, I2) =:= D) andalso
                ((La2 band xa_be_a64_peep_gbit(D)) =:= 0)) of
                true -> [['eor-r-asr', Xd, X, S, 63], ['sub-r-asr', Xd, Xd, S, 63]];
                false -> nil
            end
    end.

%% Intra-block exact-liveness fold of:
%% 1) `(cset d cc); (and-r/orr-r xd other d)` -> `(csel/csinc xd other 31 cc/inv)`;
%% 2) `(sbfm d s 63 63); (eor-r xd x d); (sub-r xd xd d)` -> `(eor-r-asr xd x s 63); (sub-r-asr xd xd s 63)`;
%% 3) `(ubfm/sbfm d s ...); (alu/cmp/tst ...)` -> shifted-reg op when `d` is dead in `live-after`.
% local
xa_be_a64_post_cset_bitop_loop(Fwd, Lafts, B1m, Acc, Chg) ->
    case (Fwd =:= nil orelse Fwd =:= []) of
        true -> al_cons(Chg, lists:reverse(Acc));
        false -> case (al_pairp(al_cdr(Fwd)) andalso
            (al_car(al_car(Fwd)) =:= cset) andalso
            al_truthy(begin
                Op1 = al_car(al_car(al_cdr(Fwd))),
                ((Op1 =:= 'and-r') orelse (Op1 =:= 'orr-r'))
            end)) of
            true -> I0 = al_car(Fwd),
            I1 = al_car(al_cdr(Fwd)),
            D = al_nth(1, I0),
            Cc = al_nth(2, I0),
            Op1_1 = al_car(I1),
            Xd = al_nth(1, I1),
            A = al_nth(2, I1),
            B = al_nth(3, I1),
            Other = case ((A =:= D) andalso (not (B =:= D))) of
                true -> B;
                false -> case ((B =:= D) andalso (not (A =:= D))) of
                    true -> A;
                    false -> -1
                end
            end,
            La1 = al_car(al_cdr(Lafts)),
            case ((D >= 0) andalso
                (D =< 28) andalso
                (Xd >= 0) andalso
                (Xd =< 28) andalso
                (Other >= 0) andalso
                (Other =< 28) andalso
                (xa_be_a64_cc_code(Cc) < 14) andalso
                (not ((B1m band xa_be_a64_peep_gbit(Other)) =:= 0)) andalso
                ((Xd =:= D) orelse ((La1 band xa_be_a64_peep_gbit(D)) =:= 0))) of
                true ->
                    Ni = case (Op1_1 =:= 'and-r') of
                        true -> [csel, Xd, Other, 31, Cc];
                        false -> [csinc, Xd, Other, 31, xa_be_a64_invert_cc(Cc)]
                    end,
                    B1n = xa_be_a64_post_b1_step(Ni, B1m),
                    xa_be_a64_post_cset_bitop_loop(
                        al_cdr(al_cdr(Fwd)),
                        al_cdr(al_cdr(Lafts)),
                        B1n,
                        al_cons(Ni, Acc),
                        true
                    );
                false ->
                    xa_be_a64_post_cset_bitop_loop(
                        al_cdr(Fwd),
                        al_cdr(Lafts),
                        xa_be_a64_post_b1_step(I0, B1m),
                        al_cons(I0, Acc),
                        Chg
                    )
            end;
            false -> case (al_pairp(al_cdr(Fwd)) andalso
                al_pairp(al_cdr(al_cdr(Fwd))) andalso
                (al_car(al_car(Fwd)) =:= sbfm) andalso
                al_truthy(begin
                    An = xa_be_a64_post_try_asr63_neg(
                        al_car(Fwd),
                        al_car(al_cdr(Fwd)),
                        al_car(al_cdr(al_cdr(Fwd))),
                        al_car(al_cdr(al_cdr(Lafts)))
                    ),
                    (not (An =:= nil orelse An =:= []))
                end)) of
                true -> An_1 = xa_be_a64_post_try_asr63_neg(
                    al_car(Fwd),
                    al_car(al_cdr(Fwd)),
                    al_car(al_cdr(al_cdr(Fwd))),
                    al_car(al_cdr(al_cdr(Lafts)))
                ),
                B1a = xa_be_a64_post_b1_step(al_nth(0, An_1), B1m),
                B1b = xa_be_a64_post_b1_step(al_nth(1, An_1), B1a),
                xa_be_a64_post_cset_bitop_loop(
                    al_cdr(al_cdr(al_cdr(Fwd))),
                    al_cdr(al_cdr(al_cdr(Lafts))),
                    B1b,
                    [al_nth(1, An_1) | al_cons(al_nth(0, An_1), Acc)],
                    true
                );
                false -> case (al_pairp(al_cdr(Fwd)) andalso
                    ((al_car(al_car(Fwd)) =:= ubfm) orelse (al_car(al_car(Fwd)) =:= sbfm)) andalso
                    (al_nth(1, al_car(Fwd)) >= 0) andalso
                    (al_nth(1, al_car(Fwd)) =< 28) andalso
                    al_truthy(begin
                        D_1 = al_nth(1, al_car(Fwd)),
                        La1_1 = al_car(al_cdr(Lafts)),
                        DeadP = ((La1_1 band xa_be_a64_peep_gbit(D_1)) =:= 0),
                        (not al_null(xa_be_a64_peep_fold_shift_alu_core(al_car(Fwd), al_car(al_cdr(Fwd)), DeadP)))
                    end)) of
                    true -> D_2 = al_nth(1, al_car(Fwd)),
                    DeadP_1 = ((al_car(al_cdr(Lafts)) band xa_be_a64_peep_gbit(D_2)) =:= 0),
                    Ni_1 = xa_be_a64_peep_fold_shift_alu_core(al_car(Fwd), al_car(al_cdr(Fwd)), DeadP_1),
                    xa_be_a64_post_cset_bitop_loop(
                        al_cdr(al_cdr(Fwd)),
                        al_cdr(al_cdr(Lafts)),
                        xa_be_a64_post_b1_step(Ni_1, B1m),
                        al_cons(Ni_1, Acc),
                        true
                    );
                    false -> xa_be_a64_post_cset_bitop_loop(
                        al_cdr(Fwd),
                        al_cdr(Lafts),
                        xa_be_a64_post_b1_step(al_car(Fwd), B1m),
                        al_cons(al_car(Fwd), Acc),
                        Chg
                    )
                end
            end
        end
    end.

%% Rewrite one basic block's `cset` idioms using exact CFG liveness `lout` and cross-block `b1-in`:
%% 1) intra-block `(cset d cc); (and-r/orr-r xd other d)` -> `(csel/csinc xd other 31 cc/inv)`;
%% 2) tail `(cset r cc)` / 1-bit `(and-bm r ...)` + 0..4 neutral insns + `(cbz/cbnz r tgt)` -> `bcond`/`tbz`/`tbnz`;
%% 3) tail `(cset d cc); (tst-r other d); (bcond eq/ne tgt)` -> `(ccmp-i other 0 4 cc); (bcond eq/ne tgt)`.
xa_be_a64_post_rw_blk_tail_ex(RevIns, Lout, B1In, NextFwd, FlagM, CallUseM) ->
    case (not ((is_list(RevIns) andalso RevIns =/= []) andalso al_pairp(al_cdr(RevIns)))) of
        true -> al_cons(nil, RevIns);
        false ->
            Fwd0 = lists:reverse(RevIns),
            Lafts = xa_be_a64_post_live_after(RevIns, Lout, CallUseM, nil),
            Cr = xa_be_a64_post_cset_bitop_loop(Fwd0, Lafts, B1In, nil, nil),
            Chg0 = al_car(Cr),
            Rev1 = case al_truthy(Chg0) of
                true -> lists:reverse(al_cdr(Cr));
                false -> RevIns
            end,
            Br = al_car(Rev1),
            Bop = al_car(Br),
            case (not al_pairp(al_cdr(Rev1))) of
                true -> al_cons(Chg0, Rev1);
                false -> case ((Bop =:= cbz) orelse (Bop =:= cbnz)) of
                    true -> R = al_nth(1, Br),
                    Tgt = al_nth(2, Br),
                    Rbit = xa_be_a64_peep_gbit(R),
                    case ((R >= 0) andalso (R =< 28) andalso ((Lout band Rbit) =:= 0)) of
                        true ->
                            Hit = xa_be_a64_post_find_cset_def(al_cdr(Rev1), Bop, R, Rbit, Tgt, 4, nil),
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> al_cons(Chg0, Rev1);
                                false -> [true | al_cons(al_car(Hit), al_cdr(Hit))]
                            end;
                        false -> al_cons(Chg0, Rev1)
                    end;
                    false -> case ((Bop =:= bcond) andalso
                        ((al_nth(1, Br) =:= "eq") orelse (al_nth(1, Br) =:= "e") orelse (al_nth(1, Br) =:= "ne")) andalso
                        (not (FlagM =:= nil orelse FlagM =:= [])) andalso
                        al_pairp(al_cdr(al_cdr(Rev1))) andalso
                        (al_car(al_car(al_cdr(Rev1))) =:= 'tst-r') andalso
                        (al_car(al_car(al_cdr(al_cdr(Rev1)))) =:= cset)) of
                        true -> Tst = al_car(al_cdr(Rev1)),
                        Cs = al_car(al_cdr(al_cdr(Rev1))),
                        D = al_nth(1, Cs),
                        Cc = al_nth(2, Cs),
                        A = al_nth(1, Tst),
                        B = al_nth(2, Tst),
                        Other = case ((A =:= D) andalso (not (B =:= D))) of
                            true -> B;
                            false -> case ((B =:= D) andalso (not (A =:= D))) of
                                true -> A;
                                false -> -1
                            end
                        end,
                        Tgt_1 = al_nth(2, Br),
                        case ((D >= 0) andalso
                            (D =< 28) andalso
                            (Other >= 0) andalso
                            (Other =< 28) andalso
                            (xa_be_a64_cc_code(Cc) < 14) andalso
                            ((Lout band xa_be_a64_peep_gbit(D)) =:= 0) andalso
                            ((not al_truthy(xa_be_x64_peep_local_lbl_p(Tgt_1))) orelse maps:is_key(Tgt_1, FlagM)) andalso
                            al_truthy(xa_be_a64_post_flags_dead_ft_p(NextFwd, FlagM)) andalso
                            al_truthy(begin
                                Fwd1 = case al_truthy(Chg0) of
                                    true -> al_cdr(Cr);
                                    false -> Fwd0
                                end,
                                B1m = xa_be_a64_post_b1_mask(Fwd1, al_wrap((xa_list_len(Fwd1) - 3)), B1In),
                                (not ((B1m band xa_be_a64_peep_gbit(Other)) =:= 0))
                            end)) of
                            true -> [true | [Br | al_cons(['ccmp-i', Other, 0, 4, Cc], al_cdr(al_cdr(al_cdr(Rev1))))]];
                            false -> al_cons(Chg0, Rev1)
                        end;
                        false -> al_cons(Chg0, Rev1)
                    end
                end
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

