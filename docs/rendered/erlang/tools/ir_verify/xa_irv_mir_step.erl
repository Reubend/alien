% [Alien pure view (erlang) | 111 fns, 0 structs | 3 effectful]
-module(alien_mod).
-export([xav_amir_mk_stf/20, xav_amir_st_fin/7, xav_amir_xidx_taint_p/5, xav_amir_step_inst/14, xav_vk_fx_mask_loop/3, xav_fx_vk_mask/2, xav_fx_vk_mask_loop/3, xav_vk_clobber_mask_loop/3, xav_amir_mv_cmov_ok_p/4, xav_amir_fallthrough_mv_marker_p/5, xav_amir_fallthrough_catch_ptr_p/3, xav_amir_catch_arena_unwind_p/3, xav_amir_catch_ret_tail_p/3, xav_rslots_drop_fx_loop/2, xav_rslots_drop_fx/1, xav_amir_lrip_ent/2, xav_amir_lrip_kill/3, xav_amir_lrip_step/3, xav_amir_lrip_prev/3, xav_amir_exec_blk/20, xav_amir_prop_edges/5, xav_amir_jtbl_find_mov/5, xav_amir_resolve_jtbl_tgts/7, xav_amir_build_jtbl_map/5, xav_amir_check_unclaimed_jtbl_lbls/3, xav_amir_check_unreached_jtbls/3, xav_amir_block_succs/9, xav_amir_make_edges_fx/11, xav_amir_cempty_blk/6, xav_amir_cbound_blk/6, xav_fpm_put_facts/2, xav_amir_mark_facts/4, xav_amir_wl_loop/19, xav_amir_has_guard_p/2, xav_amir_verify_fn/4, xav_amir_dup_jtbl_names/3, xav_amir_dup_jtbl_fns/2, xav_amir_collect_entries/2, xav_amir_verify_fns_loop/6, xav_amir_jtbl_strs_ok_p/1, xav_amir_jtbls_shape_err/2, xav_amir_dump_pre/1, xav_verify_air_form_rt/2, xav_verify_air_forms_rt/3, xav_verify_air_file_rt/2, xav_verify_lisp_air_o2_rt/5, xav_verify_lisp_air_rt/6, xav_amir_compute_fxret/2]).

%% Inline fast-path macro for `xav-amir-step-fpm-fast`: uses precomputed `bare` (`xav-fpm-bare-p fpm`) to avoid
%% redundant `fpm` probes and 10-arg calls on ~85% of instructions.
% @macro
xav_amir_step_fpm_inline(Ins, PrevIns, Op, Rsp, Framed, Fpm, Bare, L2b, Rmask, Wmask, CodeLbls, NhrCs3) ->
    ['if', ['and', Bare, ['fx=', NhrCs3, 0], ['not', ['or', ['fx=', Op, 15], ['fx=', Op, 16], ['fx=', Op, 53], ['fx=', Op, 70], ['fx=', Op, 76], ['fx=', Op, 148], ['and', ['fx=', Op, 1], ['let', [['_s', ['xav-i2', Ins]]], ['or', ['fx=', '_s', 4], ['fx=', '_s', 5]]]], ['and', ['fx=', Op, 14], ['let', [['_b', ['xav-i2', Ins]]], ['or', ['fx=', '_b', 4], ['fx=', '_b', 5]]]], ['and', ['not', ['fx=', Wmask, 0]], ['not', ['fx=', [fxand, Rmask, 48], 0]]]]]], Fpm, ['xav-amir-step-fpm-fast', Ins, PrevIns, Rsp, Framed, Fpm, L2b, Rmask, Wmask, CodeLbls, NhrCs3]].

%% Final post-state of `ins` stepped from `st` with the stage fields given, built in ONE allocation with three folds:
%% every GPR holding a local code label or exact label address (fpm keys 36, 37) turns raw (kind 2, no non-fixnum,
%% header, fixnum, untag or `cd.ptr60` proof: a code address is never an Alien value), the unsigned bound step when `sw` bit 32
%% asks for it (xav-ubnd-step-inst), and the closure CFI words when bit 33 does (xav-amir-cfi-words, computed from the
%% demoted kinds; otherwise the CFI slots of `st` carry over); `sw` packs the GPR read (bits 0..15) and write (bits
%% 16..31) masks of `ins`; when its bit 34 is clear, `st` itself if every slot is unchanged.
% -spec xav_amir_mk_stf(list(), any(), xai_amir_st(), integer(), xai_str_int_map(), xai_str_set(), integer(), integer(), integer(), integer(), integer(), integer(), xai_rslots_map(), any(), integer(), integer(), xai_fp_map(), xai_int_int_map(), integer(), integer()) -> xai_amir_st().
xav_amir_mk_stf(Ins, PrevIns, St, Sw, L2b, CodeLbls, Rsp, Nslots, Flags, Amask, R12b, Vk, Rslots, Soffs, Aux, Nfx, Fpm, Ubnds, Um, Cd) ->
    OpF = al_car(Ins),
    Cd_1 = case (OpF =:= 263) of
        true -> (Cd bor 144115188075855872);
        false -> case (((OpF >= 10) andalso (OpF =< 13)) orelse
            ((OpF >= 22) andalso (OpF =< 33)) orelse
            (OpF =:= 9) orelse
            (OpF =:= 59) orelse
            (OpF =:= 61) orelse
            (OpF =:= 69) orelse
            (OpF =:= 91) orelse
            (OpF =:= 163) orelse
            (OpF =:= 266)) of
            true -> (Cd band (144115188075855872 bxor -1));
            false -> Cd
        end
    end,
    M = case al_truthy(xav_fpm_bare_p(Fpm)) of
        true -> 0;
        false -> (al_map_get_or(Fpm, 36, 0) bor al_map_get_or(Fpm, 37, 0))
    end,
    case ((M =:= 0) andalso ((Sw band 12884901888) =:= 0)) of
        true ->
            case (((Sw band 17179869184) =:= 0) andalso
                (Aux =:= al_at(St, 8)) andalso
                (Vk =:= al_at(St, 5)) andalso
                (Rsp =:= al_at(St, 0)) andalso
                (Flags =:= al_at(St, 2)) andalso
                (Fpm =:= al_at(St, 10)) andalso
                (Rslots =:= al_at(St, 6)) andalso
                (Cd_1 =:= al_at(St, 13)) andalso
                (Amask =:= al_at(St, 3)) andalso
                (R12b =:= al_at(St, 4)) andalso
                (Nfx =:= al_at(St, 9)) andalso
                (Nslots =:= al_at(St, 1)) andalso
                (Soffs =:= al_at(St, 7)) andalso
                (Ubnds =:= al_at(St, 11)) andalso
                (Um =:= al_at(St, 12))) of
                true -> St;
                false ->
                    al_vec([
                        Rsp,
                        Nslots,
                        Flags,
                        Amask,
                        R12b,
                        Vk,
                        Rslots,
                        Soffs,
                        Aux,
                        Nfx,
                        Fpm,
                        Ubnds,
                        Um,
                        Cd_1,
                        al_at(St, 14),
                        al_at(St, 15),
                        al_at(St, 16),
                        al_at(St, 17)
                    ])
            end;
        false ->
            Keep = ((M bxor 65535) band 65535),
            Vk1 = case (M =:= 0) of
                true -> Vk;
                false -> xav_vk_clobber_mask_loop(Vk, M, 0)
            end,
            Aux1 = case (M =:= 0) of
                true -> Aux;
                false -> xav_amir_pack_aux((Aux band Keep), ((Aux bsr 16) band Keep), ((Aux bsr 32) band Keep))
            end,
            Nfx1 = case (M =:= 0) of
                true -> Nfx;
                false -> xav_nfx_clr_mask(Nfx, M)
            end,
            Cd1 = case (M =:= 0) of
                true -> Cd_1;
                false -> xav_cd_clr_ptr60(Cd_1, M)
            end,
            {values, Ub1, Um1} = case ((Sw band 4294967296) =:= 0) of
                true -> {values, Ubnds, Um};
                false -> xav_ubnd_step_inst(Ins, Ubnds, Um)
            end,
            {values, A, B, Cm, Ce} = case ((Sw band 8589934592) =:= 0) of
                true -> {values, al_at(St, 14), al_at(St, 15), al_at(St, 16), al_at(St, 17)};
                false -> xav_amir_cfi_words(Ins, PrevIns, St, Sw, ((Aux1 bsr 16) band 65535), Vk1, L2b, CodeLbls)
            end,
            case (((Sw band 17179869184) =:= 0) andalso
                (Aux1 =:= al_at(St, 8)) andalso
                (Vk1 =:= al_at(St, 5)) andalso
                (A =:= al_at(St, 14)) andalso
                (B =:= al_at(St, 15)) andalso
                (Rsp =:= al_at(St, 0)) andalso
                (Flags =:= al_at(St, 2)) andalso
                (Fpm =:= al_at(St, 10)) andalso
                (Rslots =:= al_at(St, 6)) andalso
                (Cm =:= al_at(St, 16)) andalso
                (Cd1 =:= al_at(St, 13)) andalso
                (Amask =:= al_at(St, 3)) andalso
                (R12b =:= al_at(St, 4)) andalso
                (Nfx1 =:= al_at(St, 9)) andalso
                (Nslots =:= al_at(St, 1)) andalso
                (Soffs =:= al_at(St, 7)) andalso
                (Ub1 =:= al_at(St, 11)) andalso
                (Um1 =:= al_at(St, 12)) andalso
                (Ce =:= al_at(St, 17))) of
                true -> St;
                false ->
                    al_vec([
                        Rsp,
                        Nslots,
                        Flags,
                        Amask,
                        R12b,
                        Vk1,
                        Rslots,
                        Soffs,
                        Aux1,
                        Nfx1,
                        Fpm,
                        Ub1,
                        Um1,
                        Cd1,
                        A,
                        B,
                        Cm,
                        Ce
                    ])
            end
    end.

%% xav-amir-mk-stf over the stage fields of a state `nst` (a stage that kept `st` or built `nst` with xav-amir-mk-st),
%% reusing `st` when nothing changed.
% -spec xav_amir_st_fin(list(), any(), xai_amir_st(), integer(), xai_str_int_map(), xai_str_set(), xai_amir_st()) -> xai_amir_st().
xav_amir_st_fin(Ins, PrevIns, St, Sw, L2b, CodeLbls, Nst) ->
    xav_amir_mk_stf(
        Ins,
        PrevIns,
        St,
        (Sw band -17179869185),
        L2b,
        CodeLbls,
        al_at(Nst, 0),
        al_at(Nst, 1),
        al_at(Nst, 2),
        al_at(Nst, 3),
        al_at(Nst, 4),
        al_at(Nst, 5),
        al_at(Nst, 6),
        al_at(Nst, 7),
        al_at(Nst, 8),
        al_at(Nst, 9),
        al_at(Nst, 10),
        al_at(Nst, 11),
        al_at(Nst, 12),
        al_at(Nst, 13)
    ).

%% Compute updated `fpm` across one instruction, bypassing all 5 provenance/label helpers in O(1) when `fpm` is empty
%% but for key 40 and `ins` cannot introduce a frame, TC, code-label, or no-heap-regs entry.
% local
% -spec xav_amir_step_fpm_fast(list(), any(), integer(), boolean(), xai_fp_map(), xai_str_int_map(), integer(), integer(), xai_str_set(), integer()) -> xai_fp_map().
xav_amir_step_fpm_fast(Ins, PrevIns, Rsp, Framed, Fpm, L2b, Rmask, Wmask, CodeLbls, NhrCs3) ->
    Op = al_car(Ins),
    case (al_truthy(xav_fpm_bare_p(Fpm)) andalso
        (NhrCs3 =:= 0) andalso
        (not ((Op =:= 15) orelse
            (Op =:= 16) orelse
            (Op =:= 53) orelse
            (Op =:= 70) orelse
            (Op =:= 76) orelse
            (Op =:= 148) orelse
            ((Op =:= 1) andalso
                al_truthy(begin
                    S = xav_i2(Ins),
                    ((S =:= 4) orelse (S =:= 5))
                end)) orelse
            ((Op =:= 14) andalso
                al_truthy(begin
                    B = xav_i2(Ins),
                    ((B =:= 4) orelse (B =:= 5))
                end)) orelse
            ((not (Wmask =:= 0)) andalso (not ((Rmask band 48) =:= 0)))))) of
        true -> Fpm;
        false ->
            Fpm0 = xav_amir_llbl_step(
                Ins,
                PrevIns,
                Fpm,
                xav_amir_cstack_step(
                    Ins,
                    Fpm,
                    xav_amir_cslot_fill_step(
                        Ins,
                        PrevIns,
                        Rsp,
                        Fpm,
                        xav_step_fpm(Ins, Rsp, Framed, xav_amir_pair_fpm(Ins, PrevIns, Fpm), Rmask, Wmask)
                    )
                ),
                L2b,
                Rmask,
                Wmask,
                CodeLbls
            ),
            case (not (NhrCs3 =:= 0)) of
                true -> al_put(Fpm0, 39, NhrCs3);
                false -> case ((al_len(Fpm0) > 0) andalso maps:is_key(39, Fpm0)) of
                    true -> maps:remove(39, Fpm0);
                    false -> Fpm0
                end
            end
    end.

%% True when a register of an XMM SIB load (196 / 197 / 210; base `b`, index `i`) carries a frame, thread-context or local
%% code label mark: the load, at an offset no pass can bound, could move a protected word into an XMM register, which
%% no mark follows (op 95's XMM escape checks, for an unknown offset).
% -spec xav_amir_xidx_taint_p(xai_fp_map(), integer(), boolean(), integer(), integer()) -> boolean().
xav_amir_xidx_taint_p(Fpm, Rsp, Framed, B, I) ->
    case (not al_null(xav_fp_base_ea(B, Rsp, Framed, Fpm))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_null(xav_fp_base_ea(I, Rsp, Framed, Fpm))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not al_null(xav_fpm_tc_prov(Fpm, B))) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (not al_null(xav_fpm_tc_prov(Fpm, I))) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xav_amir_llbl_reg_p(Fpm, B) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            xav_amir_llbl_reg_p(Fpm, I)
                                    end
                            end
                    end
            end
    end.

%% Return incoming Tier-2 stack-argument byte count for `fn-name` from `rt-tbls` slot 15 (0 when absent).
% local
% -spec xav_amir_fn_t2_in_b(any(), string()) -> integer().
xav_amir_fn_t2_in_b(RtTbls, FnName) ->
    case ((is_tuple(RtTbls) andalso element(1, RtTbls) =:= al_vec) andalso (al_len(RtTbls) >= 22)) of
        true -> al_at(RtTbls, 20);
        false ->
            M = xav_rt_tbl(RtTbls, 15, nil),
            case ((not (M =:= nil orelse M =:= [])) andalso maps:is_key(FnName, M)) of
                true -> maps:get(FnName, M, nil);
                false -> 0
            end
    end.

%% True when load `ins` (GPR, XMM or SIB; `mkind`, `base`, `disp`, `width` from xav-amir-mem-info) may read a saved
%% frame link, a stack address that no frame map follows: the own saved rbp `[entry-8, entry)` while rbp is saved, any
%% word of the caller's frame above the return address outside the verified `[8, 8 + t2-in-b)` Tier-2 incoming
%% stack-argument window (it holds the caller's saved rbp, and a runtime caller's frame may hold any stack address), or
%% either through a frame address of unknown offset or a SIB frame base or index.
% local
% -spec xav_amir_link_load_p(list(), integer(), integer(), integer(), integer(), integer(), boolean(), boolean(), xai_fp_map(), integer()) -> boolean().
xav_amir_link_load_p(Ins, Mkind, Base, Disp, Width, Rsp, Framed, RbpSaved, Fpm, T2InB) ->
    case (Mkind =:= 6) of
        true -> ((not al_null(xav_fp_base_ea(Base, Rsp, Framed, Fpm))) orelse
            (not al_null(xav_fp_base_ea(xav_i3(Ins), Rsp, Framed, Fpm))));
        false -> case (not ((Mkind =:= 1) orelse (Mkind =:= 2))) of
            true -> nil;
            false -> Be = xav_fp_base_ea(Base, Rsp, Framed, Fpm),
            case (Be =:= nil orelse Be =:= []) of
                true -> nil;
                false -> case (not is_number(Be)) of
                    true -> true;
                    false -> Lo = al_wrap((Be + Disp)),
                    Hi = al_wrap((Lo + Width)),
                    case ((Hi > 8) andalso ((Lo < 8) orelse (Hi > al_wrap((8 + T2InB))))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(RbpSaved) of true -> ((Lo < 0) andalso (Hi > -8)); false -> nil end
                    end
                end
            end
        end
    end.

%% Frame map after `ins` (`f`, from xav-amir-step-fpm-inline) with the frame-link taint: a GPR load or GPR SIB load that
%% may read a saved frame link (xav-amir-link-load-p) makes its destination a frame address of unknown offset, so the
%% loaded word can be neither written through, stored, pushed, passed, returned nor moved into an XMM register.
% local
% -spec xav_amir_link_taint_fpm(xai_fp_map(), list(), integer(), integer(), integer(), integer(), integer(), integer(), boolean(), boolean(), xai_fp_map(), integer()) -> xai_fp_map().
xav_amir_link_taint_fpm(F, Ins, Op, Mkind, Base, Disp, Width, Rsp, Framed, RbpSaved, Fpm, T2InB) ->
    case (((Mkind =:= 1) orelse
            ((Mkind =:= 6) andalso (not ((Op =:= 196) orelse (Op =:= 197) orelse (Op =:= 210))))) andalso
        (not (xav_i1(Ins) =:= 4)) andalso
        (not (xav_i1(Ins) =:= 5)) andalso
        al_truthy(xav_amir_link_load_p(Ins, Mkind, Base, Disp, Width, Rsp, Framed, RbpSaved, Fpm, T2InB))) of
        true -> al_put(F, xav_i1(Ins), raw);
        false -> F
    end.

%% Step one AIR MIR instruction, enforcing CFG, stack balance and R1-R4 invariants: (values ok post-state err), the
%% post-state complete (local code label demotion, and the unsigned bounds and closure CFI words when `need` bits 0
%% and 1 ask for them, all folded into one allocation by xav-amir-mk-stf).
% -spec xav_amir_step_inst(list(), any(), integer(), integer(), integer(), xai_amir_st(), string(), integer(), any(), boolean(), xai_str_int_map(), any(), xai_str_set(), integer()) -> any().
xav_amir_step_inst(Ins, PrevIns, PrevVk, PrevAux, PrevNfx, St, FnName, Idx, MetaNgc, IsJtblLast, L2b, RtTbls, CodeLbls, Need) ->
    case ((not ((al_at(St, 13) band 144115188075855872) =:= 0)) andalso
        al_truthy(begin
            Op0 = al_car(Ins),
            ((Op0 =:= 5) orelse (Op0 =:= 6) orelse (Op0 =:= 76) orelse (Op0 =:= 140))
        end) andalso
        al_truthy(begin
            Cc0 = xav_i1(Ins),
            (not ((Cc0 =:= "b") orelse (Cc0 =:= "ae")))
        end)) of
        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": condition code '" ++ al_str(xav_i1(Ins)) ++ "' reads non-CF flag after bt-rr (op 263)")};
        false ->
            Op = al_car(Ins),
            Rsp = al_at(St, 0),
            Nslots = al_at(St, 1),
            Flags = al_at(St, 2),
            Rslots = al_at(St, 6),
            Soffs = al_at(St, 7),
            Fpm = al_at(St, 10),
            Framed = xav_flag_pm(Flags, 1),
            HasPushi = xav_flag_pm(Flags, 2),
            RbpSaved = xav_flag_pm(Flags, 4),
            {values, Rmask, Wmask, _Xrm, _Xwm} = xav_amir_rw_masks(Ins),
            {values, Mkind, Base, Disp, Width} = xav_amir_mem_info(Ins),
            Sw = (((Rmask band 65535) bor al_wrap(((Wmask band 65535) bsl 16))) bor (al_wrap(((Need band 3) bsl 32)) bor 17179869184)),
            IsWr = ((Mkind =:= 3) orelse (Mkind =:= 4) orelse (Mkind =:= 5)),
            IsFlt = (Mkind =:= 5),
            IsSibWr = (Mkind =:= 7),
            IsBd = ((Mkind >= 1) andalso (Mkind =< 5)),
            Be = case (al_truthy(IsBd) orelse al_truthy(IsSibWr)) of
                true -> xav_fp_base_ea(Base, Rsp, Framed, Fpm);
                false -> nil
            end,
            Fb = is_number(Be),
            Fea = case al_truthy(Fb) of
                true -> al_wrap((Be + Disp));
                false -> 0
            end,
            RbpOff = al_wrap((Fea + 8)),
            RbpEnd = al_wrap((RbpOff + Width)),
            GcLo = al_wrap((-8 * al_wrap((Nslots + 1)))),
            Nhi = case (xav_hi(Flags) > Nslots) of
                true -> xav_hi(Flags);
                false -> Nslots
            end,
            GcHi = al_wrap((-8 * al_wrap((Nhi + 1)))),
            IsUncountedCsSave = case al_truthy(Framed) of
                true ->
                    case al_truthy(HasPushi) of
                        true ->
                            case (Nslots =:= 0) of
                                true ->
                                    case (Op =:= 3) of
                                        true ->
                                            case (Base =:= 5) of
                                                true ->
                                                    case (Disp < 0) of
                                                        true ->
                                                            begin
                                                                Sreg = xav_i3(Ins),
                                                                (((not (xav_amir_cs_saved_bit(Sreg) =:= 0)) andalso
                                                                        (not al_truthy(xav_flag_pm(Flags, xav_amir_cs_saved_bit(Sreg)))) andalso
                                                                        (not al_truthy(xav_flag_pm(Flags, xav_amir_cs_dirty_bit(Sreg))))) orelse
                                                                    (((Sreg =:= 12) orelse (Sreg =:= 13)) andalso
                                                                        (Disp =:= xav_amir_nhr_exp_off(Fpm, Sreg)) andalso
                                                                        (not (Disp =:= 0)) andalso
                                                                        (not al_truthy(xav_amir_nhr_saved_p(Fpm, Sreg))) andalso
                                                                        (not al_truthy(xav_amir_nhr_reg_dirty_p(Fpm, Sreg)))))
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
            case ((Op =:= 46) orelse (Op =:= 47) orelse (Op =:= 48) orelse (Op =:= 49) orelse (Op =:= 50)) of
                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": data pseudo-op " ++ al_str(Op) ++ " reached by control flow")};
                false -> case ((Op =:= 142) andalso (xav_i1(Ins) =:= 5) andalso (xav_i2(Ins) =:= -8)) of
                    true -> {values, Cok, Cst, Cerr} = xav_amir_count_store(Ins, St, FnName, Idx),
                    case al_truthy(Cok) of
                        true -> {values, true, xav_amir_st_fin(Ins, PrevIns, St, Sw, L2b, CodeLbls, Cst), nil};
                        false -> {values, nil, Cst, Cerr}
                    end;
                    false -> case (al_truthy(xav_flag_pm(Flags, 1024)) andalso
                        al_truthy(Framed) andalso
                        ((Mkind =:= 1) orelse (Mkind =:= 2) orelse (Op =:= 72) orelse (Op =:= 73) orelse (Op =:= 74)) andalso
                        al_truthy(Fb) andalso
                        (MetaNgc > 0) andalso
                        al_truthy(xav_amir_uninit_gc_read_p(Rslots, RbpOff, Width, MetaNgc))) of
                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": read of a GC slot never written or left unscanned across a GC call")};
                        false -> case (al_truthy(xav_flag_pm(Flags, 1024)) andalso
                            al_truthy(Framed) andalso
                            (Op =:= 19) andalso
                            (MetaNgc > 0) andalso
                            al_truthy(xav_amir_uninit_gc_read_p(Rslots, al_wrap((Rsp + 8)), 8, MetaNgc))) of
                            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": read of a GC slot never written or left unscanned across a GC call")};
                            false -> case (al_truthy(xav_flag_pm(Flags, 1024)) andalso
                                al_truthy(Framed) andalso
                                (MetaNgc > 0) andalso
                                (not al_null(xav_amir_uncounted_gc_addr_off(Ins, Rsp, Framed, Fpm, MetaNgc, GcLo)))) of
                                true -> Loff = xav_amir_uncounted_gc_addr_off(Ins, Rsp, Framed, Fpm, MetaNgc, GcLo),
                                {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": address of GC slot [rbp" ++ al_str(Loff) ++ "] escapes outside the counted window (nslots=" ++ al_str(Nslots) ++ ")")};
                                false -> case ((Mkind =:= 2) andalso
                                    (al_len(Fpm) > 0) andalso
                                    al_truthy(xav_fpm_tc_stack_load_p(Fpm, Base, Disp, Width))) of
                                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": frame-derived address escapes into an XMM register")};
                                    false -> case ((Mkind =:= 2) andalso
                                        (al_len(Fpm) > 0) andalso
                                        al_truthy(xav_fpm_tc_ptr_load_p(Fpm, Base, Disp, Width))) of
                                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": thread-context address escapes into an XMM register")};
                                        false -> case ((Mkind =:= 2) andalso
                                            (al_len(Fpm) > 0) andalso
                                            (al_truthy(xav_amir_llbl_reg_p(Fpm, Base)) orelse
                                                al_truthy(xav_tc_handler_load_p(xav_fpm_tc_prov(Fpm, Base), Disp, Width)))) of
                                            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": local code label escapes into an XMM register")};
                                            false -> case (((Op =:= 196) orelse (Op =:= 197) orelse (Op =:= 210)) andalso
                                                al_truthy(xav_amir_xidx_taint_p(Fpm, Rsp, Framed, xav_i2(Ins), xav_i3(Ins)))) of
                                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": frame, thread-context or code-label word escapes into an XMM register")};
                                                false -> case (al_truthy(IsSibWr) andalso (not (Be =:= nil orelse Be =:= []))) of
                                                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden SIB store via " ++ xav_reg_name(Base))};
                                                    false -> case (al_truthy(IsSibWr) andalso (not al_null(xav_fp_base_ea(xav_i2(Ins), Rsp, Framed, Fpm)))) of
                                                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden SIB store with frame-derived index")};
                                                        false -> case (al_truthy(IsBd) andalso (not al_truthy(Framed)) andalso al_truthy(Fb) andalso (Fea < Rsp)) of
                                                            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": unframed access [" ++ xav_reg_name(Base) ++ "+" ++ al_str(Disp) ++ "] below rsp")};
                                                            false -> case (al_truthy(IsBd) andalso
                                                                (not al_truthy(Framed)) andalso
                                                                al_truthy(IsWr) andalso
                                                                al_truthy(Fb) andalso
                                                                al_truthy(case al_truthy(RbpSaved) of
                                                                    true -> (al_wrap((Fea + Width)) > -8);
                                                                    false -> (al_wrap((Fea + Width)) > 0)
                                                                end)) of
                                                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": unframed write overlaps saved rbp/caller frame")};
                                                                false -> case (al_truthy(IsBd) andalso (not al_truthy(Framed)) andalso al_truthy(IsWr) andalso (Base =:= 5)) of
                                                                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": unframed write through caller [rbp+" ++ al_str(Disp) ++ "]")};
                                                                    false -> case (al_truthy(IsBd) andalso
                                                                        (not al_truthy(Framed)) andalso
                                                                        al_truthy(IsWr) andalso
                                                                        al_truthy(Fb) andalso
                                                                        (not (Soffs =:= nil orelse Soffs =:= [])) andalso
                                                                        al_truthy(xav_amir_soffs_overlap_p(Soffs, Fea, al_wrap((Fea + Width))))) of
                                                                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3/R4 write overwrites saved callee-saved register slot")};
                                                                        false -> case (al_truthy(IsBd) andalso
                                                                            (not al_truthy(Framed)) andalso
                                                                            ((Mkind =:= 1) orelse (Mkind =:= 2)) andalso
                                                                            al_truthy(Fb) andalso
                                                                            (not (Soffs =:= nil orelse Soffs =:= [])) andalso
                                                                            al_truthy(xav_amir_soffs_r1213_overlap_p(Soffs, Fea, al_wrap((Fea + Width))))) of
                                                                            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: unframed read of saved heap-register slot")};
                                                                            false -> case (((Mkind =:= 1) orelse (Mkind =:= 2) orelse (Mkind =:= 6)) andalso
                                                                                (not (xav_amir_nhr_stack_read_err(
                                                                                    Ins,
                                                                                    Mkind,
                                                                                    Base,
                                                                                    Disp,
                                                                                    Width,
                                                                                    Be,
                                                                                    Rsp,
                                                                                    Framed,
                                                                                    RbpSaved,
                                                                                    Soffs,
                                                                                    Fpm,
                                                                                    RtTbls,
                                                                                    FnName
                                                                                ) =:= ""))) of
                                                                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ xav_amir_nhr_stack_read_err(
    Ins,
    Mkind,
    Base,
    Disp,
    Width,
    Be,
    Rsp,
    Framed,
    RbpSaved,
    Soffs,
    Fpm,
    RtTbls,
    FnName
))};
                                                                                false -> case (al_truthy(IsWr) andalso (Be =:= raw)) of
                                                                                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": store through frame-derived address of unknown offset")};
                                                                                    false -> case (al_truthy(IsBd) andalso al_truthy(Framed) andalso al_truthy(Fb) andalso (Fea < Rsp)) of
                                                                                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": frame access below current rsp")};
                                                                                        false -> case (al_truthy(IsBd) andalso
                                                                                            al_truthy(Framed) andalso
                                                                                            al_truthy(IsWr) andalso
                                                                                            al_truthy(Fb) andalso
                                                                                            (RbpEnd > -8)) of
                                                                                            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3/R4 write overlaps protected frame header/retaddr [rbp-8..+inf)")};
                                                                                            false -> case (al_truthy(IsBd) andalso
                                                                                                al_truthy(Framed) andalso
                                                                                                al_truthy(IsWr) andalso
                                                                                                al_truthy(Fb) andalso
                                                                                                (not al_truthy(IsUncountedCsSave)) andalso
                                                                                                al_truthy(xav_amir_soffs_overlap_p(Soffs, RbpOff, RbpEnd))) of
                                                                                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3/R4 write overwrites saved callee-saved register slot")};
                                                                                                false -> case (al_truthy(IsBd) andalso
                                                                                                    al_truthy(Framed) andalso
                                                                                                    al_truthy(HasPushi) andalso
                                                                                                    al_truthy(IsFlt) andalso
                                                                                                    al_truthy(Fb) andalso
                                                                                                    (Nhi > 0) andalso
                                                                                                    (RbpOff < -8) andalso
                                                                                                    (RbpEnd > GcHi)) of
                                                                                                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R2 violation: unboxed float/SIMD write overlaps GC-root slots")};
                                                                                                    false -> case ((Mkind =:= 2) andalso
                                                                                                        al_truthy(xav_amir_link_load_p(
                                                                                                            Ins,
                                                                                                            Mkind,
                                                                                                            Base,
                                                                                                            Disp,
                                                                                                            Width,
                                                                                                            Rsp,
                                                                                                            Framed,
                                                                                                            RbpSaved,
                                                                                                            Fpm,
                                                                                                            xav_amir_fn_t2_in_b(RtTbls, FnName)
                                                                                                        ))) of
                                                                                                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": saved frame link escapes into an XMM register")};
                                                                                                        false -> xav_amir_step_regs(
                                                                                                            Ins,
                                                                                                            PrevIns,
                                                                                                            PrevVk,
                                                                                                            PrevAux,
                                                                                                            PrevNfx,
                                                                                                            St,
                                                                                                            FnName,
                                                                                                            Idx,
                                                                                                            MetaNgc,
                                                                                                            IsJtblLast,
                                                                                                            L2b,
                                                                                                            RtTbls,
                                                                                                            CodeLbls,
                                                                                                            Rmask,
                                                                                                            Wmask,
                                                                                                            (Mkind bor (al_wrap((Base bsl 4)) bor (al_wrap((Width bsl 10)) bor case al_truthy(IsUncountedCsSave) of
                                                                                                                true -> 65536;
                                                                                                                false -> 0
                                                                                                            end))),
                                                                                                            Disp,
                                                                                                            Be,
                                                                                                            Sw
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
                end
            end
    end.

%% Lazy escape/TC/label/root-word check stage returning `""` on pass or the exact diagnostic suffix.
% local
% -spec xav_amir_step_regs_err(list(), any(), xai_amir_st(), xai_str_int_map(), integer(), integer(), integer(), integer(), any(), boolean()) -> string().
xav_amir_step_regs_err(Ins, PrevIns, St, L2b, Mkind, Base, Disp, Width, Be, RawMvP) ->
    Op = al_car(Ins),
    Rsp = al_at(St, 0),
    Framed = xav_flag_pm(al_at(St, 2), 1),
    Vk = al_at(St, 5),
    Fpm = al_at(St, 10),
    FpmNe = (not al_truthy(xav_fpm_bare_p(Fpm))),
    IsBd = ((Mkind >= 1) andalso (Mkind =< 5)),
    IsWr = ((Mkind =:= 3) orelse (Mkind =:= 4) orelse (Mkind =:= 5)),
    IsSibWr = (Mkind =:= 7),
    EscErr = xav_amir_escape_err(Ins, Rsp, Framed, Fpm),
    case (not (EscErr =:= "")) of
        true -> EscErr;
        false -> case (al_truthy(FpmNe) andalso (not (xav_amir_tc_escape_err(Ins, Fpm) =:= ""))) of
            true -> xav_amir_tc_escape_err(Ins, Fpm);
            false -> case (al_truthy(FpmNe) andalso
                al_truthy(IsBd) andalso
                al_truthy(IsWr) andalso
                (not (xav_amir_tc_write_err(Ins, Base, Disp, Width, Fpm, xav_amir_hlbl_p(Ins, PrevIns, L2b)) =:= ""))) of
                true -> xav_amir_tc_write_err(Ins, Base, Disp, Width, Fpm, xav_amir_hlbl_p(Ins, PrevIns, L2b));
                false -> case (al_truthy(RawMvP) andalso
                    al_truthy(FpmNe) andalso
                    al_truthy(IsBd) andalso
                    al_truthy(IsWr) andalso
                    al_truthy(begin
                        Tcbp = xav_fpm_tc_prov(Fpm, Base),
                        ((is_list(Tcbp) andalso Tcbp =/= []) andalso
                            (al_car(Tcbp) =:= tcb) andalso
                            is_number(al_cdr(Tcbp)) andalso
                            is_number(Disp) andalso
                            (Disp >= -1000000000) andalso
                            (Disp =< 1000000000) andalso
                            (al_wrap((al_cdr(Tcbp) + Disp)) < 264) andalso
                            (al_wrap((al_wrap((al_cdr(Tcbp) + Disp)) + Width)) > 216))
                    end)) of
                    true -> "raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]";
                    false -> case (al_truthy(FpmNe) andalso
                        al_truthy(IsSibWr) andalso
                        ((not al_null(xav_fpm_tc_prov(Fpm, Base))) orelse
                            (not al_null(xav_fpm_tc_prov(Fpm, xav_i2(Ins)))))) of
                        true -> "forbidden SIB store into the thread context";
                        false -> case (not (xav_amir_implicit_mem_err(Ins, Fpm) =:= "")) of
                            true -> xav_amir_implicit_mem_err(Ins, Fpm);
                            false -> case ((al_truthy(FpmNe) andalso al_truthy(IsWr) andalso al_truthy(xav_amir_llbl_reg_p(Fpm, Base))) orelse
                                (al_truthy(FpmNe) andalso
                                    al_truthy(IsSibWr) andalso
                                    (al_truthy(xav_amir_llbl_reg_p(Fpm, Base)) orelse
                                        al_truthy(xav_amir_llbl_reg_p(Fpm, xav_i2(Ins))))) orelse
                                ((Op =:= 17) andalso al_truthy(xav_amir_code_ref_p(xav_i1(Ins), L2b)))) of
                                true -> "store through a local code label or jump-table address";
                                false -> case (al_truthy(FpmNe) andalso
                                    ((al_truthy(IsWr) andalso al_truthy(xav_amir_elbl_reg_p(Fpm, Base))) orelse
                                        (al_truthy(IsSibWr) andalso
                                            (al_truthy(xav_amir_elbl_reg_p(Fpm, Base)) orelse
                                                al_truthy(xav_amir_elbl_reg_p(Fpm, xav_i2(Ins))))))) of
                                    true -> "store through a rip-relative label address";
                                    false -> case (al_truthy(FpmNe) andalso
                                        ((((Mkind =:= 1) orelse (Mkind =:= 2)) andalso al_truthy(xav_amir_elbl_reg_p(Fpm, Base))) orelse
                                            ((Mkind =:= 6) andalso
                                                (al_truthy(xav_amir_elbl_reg_p(Fpm, Base)) orelse
                                                    al_truthy(xav_amir_elbl_reg_p(Fpm, xav_i3(Ins))))))) of
                                        true -> "load through a rip-relative label address";
                                        false -> case (al_truthy(FpmNe) andalso (not (xav_amir_llbl_escape_err(Ins, PrevIns, Fpm, L2b) =:= ""))) of
                                            true -> xav_amir_llbl_escape_err(Ins, PrevIns, Fpm, L2b);
                                            false -> case (al_truthy(FpmNe) andalso
                                                al_truthy(begin
                                                    Tcbp_1 = case (al_truthy(IsBd) andalso al_truthy(IsWr)) of
                                                        true -> xav_fpm_tc_prov(Fpm, Base);
                                                        false -> nil
                                                    end,
                                                    (not (xav_amir_elbl_escape_err(Ins, Be, Tcbp_1, Fpm) =:= ""))
                                                end)) of
                                                true -> xav_amir_elbl_escape_err(
                                                    Ins,
                                                    Be,
                                                    case (al_truthy(IsBd) andalso al_truthy(IsWr)) of
                                                        true -> xav_fpm_tc_prov(Fpm, Base);
                                                        false -> nil
                                                    end,
                                                    Fpm
                                                );
                                                false -> case ((Op =:= 71) orelse (Op =:= 150)) of
                                                    true -> xav_amir_root_word_store_err(Ins, xav_i1(Ins), 8, Vk);
                                                    false -> case (al_truthy(FpmNe) andalso
                                                        al_truthy(IsBd) andalso
                                                        al_truthy(IsWr) andalso
                                                        al_truthy(begin
                                                            Tcbp_2 = xav_fpm_tc_prov(Fpm, Base),
                                                            ((is_list(Tcbp_2) andalso Tcbp_2 =/= []) andalso
                                                                (al_car(Tcbp_2) =:= tcb) andalso
                                                                is_number(al_cdr(Tcbp_2)) andalso
                                                                is_number(Disp) andalso
                                                                (Disp >= -1000000000) andalso
                                                                (Disp =< 1000000000))
                                                        end)) of
                                                        true -> xav_amir_root_word_store_err(Ins, al_wrap((al_cdr(xav_fpm_tc_prov(Fpm, Base)) + Disp)), Width, Vk);
                                                        false -> ""
                                                    end
                                                end
                                            end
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

%% Path-sensitive read guard for `r12`/`r13` inside `mir-nhr` functions: reading `r12` or `r13` is allowed ONLY
%% in its own save instruction (framed `[rbp-k]` store or compact `push`) or after it has been both saved and
%% written (`dirty == 1`), blocking dead-block push/pop and unsaved/pre-init `r12`/`r13` observation.
% local
% -spec xav_amir_nhr_read_ok_p(list(), any(), integer(), integer(), boolean(), boolean(), integer(), integer(), xai_fp_map(), any(), boolean()) -> boolean().
xav_amir_nhr_read_ok_p(Ins, PrevIns, Op, R, Framed, RbpSaved, MetaNgc, Flags, Fpm, Soffs, IsUncountedCsSave) ->
    case case al_truthy(IsUncountedCsSave) of true -> (xav_i3(Ins) =:= R); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case (Op =:= 18) of
                true ->
                    case (xav_i1(Ins) =:= R) of
                        true ->
                            xav_amir_compact_push_cs_p(R, Framed, RbpSaved, MetaNgc, Flags, Fpm, Soffs, true);
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case case (Op =:= 140) of
                        true ->
                            case (xav_i2(Ins) =:= R) of true -> xav_amir_nhr_saved_p(Fpm, R); false -> nil end;
                        false -> nil
                    end of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case case al_truthy(xav_amir_setcc_zext_p(Ins, PrevIns)) of
                                true ->
                                    case (xav_i1(Ins) =:= R) of true -> xav_amir_nhr_saved_p(Fpm, R); false -> nil end;
                                false -> nil
                            end of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case case ((Op =:= 78) orelse (Op =:= 139)) of
                                        true ->
                                            case (xav_i1(Ins) =:= R) of
                                                true ->
                                                    case (not (xav_i2(Ins) =:= R)) of true -> xav_amir_nhr_saved_p(Fpm, R); false -> nil end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case case al_truthy(xav_amir_bsx_cmove_p(Ins, PrevIns)) of
                                                true ->
                                                    case (xav_i2(Ins) =:= R) of true -> xav_amir_nhr_saved_p(Fpm, R); false -> nil end;
                                                false -> nil
                                            end of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case al_truthy(xav_amir_nhr_saved_p(Fpm, R)) of
                                                        true ->
                                                            case al_truthy(xav_amir_nhr_reg_dirty_p(Fpm, R)) of
                                                                true ->
                                                                    (not al_truthy(xav_amir_nhr_reg_partial_p(Fpm, R)));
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

%% Path-sensitive read guard for `r12`/`r13` inside `mir-nhr` functions: reading `r12` or `r13` is allowed ONLY
%% in its own save instruction, a saved `setcc` (`op 140`, writes bits 0..7 from flags) or its immediately following
%% same-block `movzx-rb` (`op 141`), or after it has been both saved and fully 64-bit written on EVERY path since the
%% save or the last reload from its slot (`dirty == 1, partial == 0`; the caller-bits flag unions at joins).
% local
% -spec xav_amir_nhr_read_err(list(), any(), xai_amir_st(), string(), integer(), any(), any(), integer(), boolean()) -> string().
xav_amir_nhr_read_err(Ins, PrevIns, St, FnName, Idx, MetaNgc, RtTbls, Rmask, IsUncountedCsSave) ->
    case (((Rmask band 12288) =:= 0) orelse (not al_truthy(xav_rt_in_nhr_p(RtTbls, FnName)))) of
        true -> "";
        false ->
            Op = al_car(Ins),
            Flags = al_at(St, 2),
            Framed = xav_flag_pm(Flags, 1),
            RbpSaved = xav_flag_pm(Flags, 4),
            Fpm = al_at(St, 10),
            Soffs = al_at(St, 7),
            Bad12 = ((not ((Rmask band 4096) =:= 0)) andalso
                (not al_truthy(xav_amir_nhr_read_ok_p(
                    Ins,
                    PrevIns,
                    Op,
                    12,
                    Framed,
                    RbpSaved,
                    MetaNgc,
                    Flags,
                    Fpm,
                    Soffs,
                    IsUncountedCsSave
                )))),
            Bad13 = ((not ((Rmask band 8192) =:= 0)) andalso
                (not al_truthy(xav_amir_nhr_read_ok_p(
                    Ins,
                    PrevIns,
                    Op,
                    13,
                    Framed,
                    RbpSaved,
                    MetaNgc,
                    Flags,
                    Fpm,
                    Soffs,
                    IsUncountedCsSave
                )))),
            case al_truthy(Bad12) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: read of unsaved/uninitialized heap reg r12 in no-heap-regs function");
                false -> case al_truthy(Bad13) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: read of unsaved/uninitialized heap reg r13 in no-heap-regs function");
                    false -> ""
                end
            end
    end.

%% R4 stack-read guard of a no-heap-regs (mir-nhr) function: its live r12/r13 save slots hold the caller's heap
%% registers and the frame above its return address may hold a borrowing caller's slots, so a load of any width (GPR
%% or XMM) that may read either is refused: at a known frame offset (through rbp, rsp or a frame copy) that touches
%% the caller's frame outside the verified Tier-2 incoming stack-argument window `[8, 8 + t2-in-b)` (the arguments
%% the caller stored, xav-amir-fn-t2-in-b), its saved rbp (the caller's frame address, which no frame map follows) or
%% a live slot, through a frame address of unknown offset, or at a SIB address with a frame base or index. Only the
%% exact restore `(2 12|13 5 <own slot>)` may load a slot (it sets the caller-bits flag, xav-amir-nhr-step-cs). "" or
%% why.
% local
% -spec xav_amir_nhr_stack_read_err(list(), integer(), integer(), integer(), integer(), any(), integer(), boolean(), boolean(), any(), xai_fp_map(), any(), string()) -> string().
xav_amir_nhr_stack_read_err(Ins, Mkind, Base, Disp, Width, Be, Rsp, Framed, RbpSaved, Soffs, Fpm, RtTbls, FnName) ->
    Sib = (Mkind =:= 6),
    case (al_truthy(case al_truthy(Sib) of
            true ->
                (al_null(xav_fp_base_ea(Base, Rsp, Framed, Fpm)) andalso
                    al_null(xav_fp_base_ea(xav_i3(Ins), Rsp, Framed, Fpm)));
            false -> (Be =:= nil orelse Be =:= [])
        end) orelse
        (not al_truthy(xav_rt_in_nhr_p(RtTbls, FnName)))) of
        true -> "";
        false -> case al_truthy(Sib) of
            true -> "R4 violation: SIB load through a frame register in no-heap-regs function";
            false -> case (not is_number(Be)) of
                true -> "R4 violation: load through a frame address of unknown offset in no-heap-regs function";
                false -> Fea = al_wrap((Be + Disp)),
                Lo = case al_truthy(Framed) of
                    true -> al_wrap((Fea + 8));
                    false -> Fea
                end,
                case ((al_wrap((Fea + Width)) > 8) andalso
                    ((Fea < 8) orelse (al_wrap((Fea + Width)) > al_wrap((8 + xav_amir_fn_t2_in_b(RtTbls, FnName)))))) of
                    true -> "R4 violation: no-heap-regs function reads its caller's frame";
                    false -> case (al_truthy(xav_amir_soffs_r1213_overlap_p(Soffs, Lo, al_wrap((Lo + Width)))) andalso
                        (not ((al_car(Ins) =:= 2) andalso
                            (Base =:= 5) andalso
                            al_truthy(begin
                                D = xav_i1(Ins),
                                (((D =:= 12) andalso (Disp =:= al_at(Soffs, 1))) orelse
                                    ((D =:= 13) andalso (Disp =:= al_at(Soffs, 2))))
                            end))) andalso
                        (not al_truthy(xav_amir_nhr_lane_load_p(Ins, Soffs, Lo)))) of
                        true -> "R4 violation: read of saved heap-register slot in no-heap-regs function";
                        false -> case (al_truthy(RbpSaved) andalso (Fea < 0) andalso (al_wrap((Fea + Width)) > -8)) of
                            true -> "R4 violation: no-heap-regs function reads its saved rbp";
                            false -> ""
                        end
                    end
                end
            end
        end
    end.

%% True when GPR qword load `ins` at slot-relative `lo` reaches a live r12/r13 save slot (`soffs`) only past its first
%% byte, the shape of the x64 v.extract-mem lane over-read: xav-amir-stack-read-err then admits it only when the next
%% `shl` discards every slot byte (xav-amir-nhr-slot-lane-err).
% local
% -spec xav_amir_nhr_lane_load_p(list(), any(), integer()) -> boolean().
xav_amir_nhr_lane_load_p(Ins, Soffs, Lo) ->
    ((al_car(Ins) =:= 2) andalso
        (not al_truthy(xav_amir_soffs_r1213_overlap_p(Soffs, Lo, al_wrap((Lo + 1)))))).

%% "" or why GPR qword load `ins` (entry-relative `a`, index `idx` of `imap`) of no-heap-regs function `fn-name` may
%% keep a byte of a live r12/r13 save slot (state `st`, xav-amir-nhr-lane-load-p): the slot bytes must all be shifted
%% out at once by the lane idiom of xav-amir-us-shift-out-p, as the unwritten bytes of the same over-read are.
% local
% -spec xav_amir_nhr_slot_lane_err(list(), xai_amir_st(), integer(), xai_inst_vec(), integer(), any(), string()) -> string().
xav_amir_nhr_slot_lane_err(Ins, St, A, Imap, Idx, RtTbls, FnName) ->
    Soffs = al_at(St, 7),
    K = case al_truthy(xav_flag_pm(al_at(St, 2), 1)) of
        true -> 8;
        false -> 0
    end,
    InNhr = xav_rt_in_nhr_p(RtTbls, FnName),
    case ((Soffs =:= nil orelse Soffs =:= []) orelse
        (not al_truthy(InNhr)) orelse
        (not al_truthy(xav_amir_nhr_lane_load_p(Ins, Soffs, al_wrap((A + K))))) orelse
        (not al_truthy(xav_amir_soffs_r1213_overlap_p(Soffs, al_wrap((A + K)), al_wrap((A + al_wrap((K + 8)))))))) of
        true -> "";
        false ->
            O12 = al_at(Soffs, 1),
            O13 = al_at(Soffs, 2),
            R12 = case (O12 =:= 0) of
                true -> nil;
                false -> al_cons(al_wrap((O12 - K)), al_wrap((al_wrap((O12 - K)) + 8)))
            end,
            R13 = case (O13 =:= 0) of
                true -> nil;
                false -> al_cons(al_wrap((O13 - K)), al_wrap((al_wrap((O13 - K)) + 8)))
            end,
            U = case (R12 =:= nil orelse R12 =:= []) of
                true -> [R13];
                false -> case (R13 =:= nil orelse R13 =:= []) of
                    true -> [R12];
                    false -> case (al_car(R12) < al_car(R13)) of
                        true -> [R12, R13];
                        false -> [R13, R12]
                    end
                end
            end,
            case al_truthy(xav_amir_us_shift_out_p(U, A, xav_i1(Ins), Imap, Idx)) of
                true -> "";
                false -> "R4 violation: read of saved heap-register slot in no-heap-regs function"
            end
    end.

%% R4 stack read guard of every function, run on `ins` (state `st` before it) once all its other checks passed
%% (xav-amir-exec-blk): "" or why it may load a stack byte that holds no value this frame stored there, such as a
%% caller's r12, r13 or rbp left in a popped save slot, a torn-down frame or a dead callee's frame. Refused: a GPR SIB
%% load through a frame register and a load through a frame address of unknown offset (either may reach below rsp), a
%% load reaching the caller's frame above the return address outside the function's verified Tier-2 incoming
%% stack-argument window `[8, 8 + t2-in-b)` (xav-amir-fn-t2-in-b of `rt-tbls`, which the caller's outgoing stores fill),
%% and a GPR or XMM load, `pop` or lock xadd / xchg / cmpxchg of a byte that `sub rsp` allocated and this frame has not
%% written since (fpm key 40). The one exemption is the lane idiom of xav-amir-us-shift-out-p, whose unwritten bytes
%% never reach anything but bits shifted out at once.
% local
% -spec xav_amir_stack_read_err(list(), integer(), xai_amir_st(), xai_inst_vec(), integer(), any(), string()) -> string().
xav_amir_stack_read_err(Ins, Op, St, Imap, Idx, RtTbls, FnName) ->
    {values, Mkind, Base, Disp, Width} = xav_amir_mem_info(Ins),
    Rsp = al_at(St, 0),
    Framed = xav_flag_pm(al_at(St, 2), 1),
    Fpm = al_at(St, 10),
    Be = case ((Mkind =:= 1) orelse (Mkind =:= 2) orelse (Op =:= 72) orelse (Op =:= 73) orelse (Op =:= 74)) of
        true -> xav_fp_base_ea(Base, Rsp, Framed, Fpm);
        false -> nil
    end,
    A = case (Op =:= 19) of
        true -> Rsp;
        false -> case is_number(Be) of
            true -> al_wrap((Be + Disp));
            false -> nil
        end
    end,
    W = case (Op =:= 19) of
        true -> 8;
        false -> Width
    end,
    U = case (A =:= nil orelse A =:= []) of
        true -> nil;
        false -> xav_fpm_us(Fpm)
    end,
    case ((Mkind =:= 6) andalso
        ((not al_null(xav_fp_base_ea(Base, Rsp, Framed, Fpm))) orelse
            (not al_null(xav_fp_base_ea(xav_i3(Ins), Rsp, Framed, Fpm))))) of
        true -> "R4 violation: SIB load through a frame register";
        false -> case (Be =:= raw) of
            true -> "R4 violation: load through a frame address of unknown offset";
            false -> case (A =:= nil orelse A =:= []) of
                true -> "";
                false -> case (not (xav_amir_nhr_slot_lane_err(Ins, St, A, Imap, Idx, RtTbls, FnName) =:= "")) of
                    true -> xav_amir_nhr_slot_lane_err(Ins, St, A, Imap, Idx, RtTbls, FnName);
                    false -> case ((al_wrap((A + W)) > 8) andalso
                        ((A < 8) orelse (al_wrap((A + W)) > al_wrap((8 + xav_amir_fn_t2_in_b(RtTbls, FnName)))))) of
                        true -> "R4 violation: load from the caller's frame above the return address";
                        false -> case (al_wrap((A + W)) > 8) of
                            true -> "";
                            false -> case ((U =:= nil orelse U =:= []) orelse (not al_truthy(xav_us_hit_p(U, A, al_wrap((A + W)))))) of
                                true -> "";
                                false -> case ((Op =:= 2) andalso al_truthy(xav_amir_us_shift_out_p(U, A, xav_i1(Ins), Imap, Idx))) of
                                    true -> "";
                                    false -> "R4 violation: read of stack bytes this frame has not written since allocating them"
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when the qword load into GPR `d` at entry_rsp-relative `a` finds unwritten bytes (set `u`) only in the bits the
%% next instruction, `shl d, s`, shifts out, and xav-amir-flags-dead-p holds after it: the x64 v.extract-mem
%% integer-lane idiom, whose 8-byte load of a high lane runs past the staged 16-byte vector.
% local
% -spec xav_amir_us_shift_out_p(any(), integer(), integer(), xai_inst_vec(), integer()) -> boolean().
xav_amir_us_shift_out_p(U, A, D, Imap, Idx) ->
    case (al_wrap((Idx + 1)) < al_len(Imap)) of
        true ->
            begin
                I1 = al_at(Imap, al_wrap((Idx + 1))),
                case (al_car(I1) =:= 34) of
                    true ->
                        case (xav_i1(I1) =:= D) of
                            true ->
                                case al_truthy(fixnump(xav_i2(I1))) of
                                    true ->
                                        case (xav_i2(I1) =< 63) of
                                            true ->
                                                case (xav_i2(I1) >= al_wrap((64 - al_wrap((8 * xav_us_first_hit(U, A, al_wrap((A + 8)))))))) of
                                                    true ->
                                                        xav_amir_flags_dead_p(Imap, al_wrap((Idx + 2)), 16);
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
            end;
        false -> nil
    end.

%% True when an instruction from index `i` on (at most `n` of them) rewrites every flag (cmp, test, add, sub, and, or or
%% xor) before one reads a flag (jcc, adc, sbb, cmov, setcc) or control may leave the straight-line run (a label, jump,
%% call, ret or syscall), so neither the CF a shift took from an unwritten byte nor the OF and AF a multi-bit shift
%% leaves undefined reaches any observer.
% local
% -spec xav_amir_flags_dead_p(xai_inst_vec(), integer(), integer()) -> boolean().
xav_amir_flags_dead_p(Imap, I, N) ->
    case ((I >= al_len(Imap)) orelse (N =< 0)) of
        true -> nil;
        false ->
            Op = al_car(al_at(Imap, I)),
            case (((Op >= 10) andalso (Op =< 13)) orelse
                ((Op >= 22) andalso (Op =< 28)) orelse
                ((Op >= 31) andalso (Op =< 33))) of
                true -> true;
                false -> case ((Op =:= 0) orelse
                    ((Op >= 5) andalso (Op =< 9)) orelse
                    (Op =:= 21) orelse
                    (Op =:= 29) orelse
                    (Op =:= 30) orelse
                    (Op =:= 53) orelse
                    (Op =:= 59) orelse
                    (Op =:= 60) orelse
                    (Op =:= 76) orelse
                    (Op =:= 140)) of
                    true -> nil;
                    false -> xav_amir_flags_dead_p(Imap, al_wrap((I + 1)), al_wrap((N - 1)))
                end
            end
    end.

%% fpm key 40 of any function after `ins` (xav-fpm-us; `fpm` and `rsp` before it, `fpm1` its other keys): `sub rsp`
%% adds the bytes it allocates, a push or a store at a known frame offset (any width, partial and vector stores
%% included) removes the bytes it writes, and `pop`, `add rsp` and `mov rsp, rbp` drop the bytes they free, so a byte is
%% readable only once this frame has written it since it was last allocated (xav-amir-stack-read-err).
% local
% -spec xav_amir_us_step(list(), integer(), integer(), integer(), integer(), integer(), integer(), boolean(), xai_fp_map(), xai_fp_map()) -> xai_fp_map().
xav_amir_us_step(Ins, Op, Mkind, Base, Disp, Width, Rsp, Framed, Fpm, Fpm1) ->
    U0 = xav_fpm_us(Fpm),
    case ((U0 =:= nil orelse U0 =:= []) andalso (not (Op =:= 12))) of
        true -> Fpm1;
        false ->
            K = case (((Op =:= 11) orelse (Op =:= 12)) andalso
                (xav_i1(Ins) =:= 4) andalso
                al_truthy(fixnump(xav_i2(Ins))) andalso
                (xav_i2(Ins) > 0)) of
                true -> xav_i2(Ins);
                false -> 0
            end,
            U1 = case ((Op =:= 12) andalso (K > 0)) of
                true -> xav_us_add(U0, al_wrap((Rsp - K)), Rsp, nil);
                false -> case (U0 =:= nil orelse U0 =:= []) of
                    true -> nil;
                    false -> case ((Op =:= 18) orelse (Op =:= 20)) of
                        true -> xav_us_cut(U0, al_wrap((Rsp - 8)), Rsp);
                        false -> case (Op =:= 19) of
                            true -> xav_us_drop_below(U0, al_wrap((Rsp + 8)));
                            false -> case ((Op =:= 11) andalso (K > 0)) of
                                true -> xav_us_drop_below(U0, al_wrap((Rsp + K)));
                                false -> case ((Op =:= 1) andalso (xav_i1(Ins) =:= 4) andalso (xav_i2(Ins) =:= 5)) of
                                    true -> xav_us_drop_below(U0, -8);
                                    false -> case ((Mkind =:= 3) orelse (Mkind =:= 4) orelse (Mkind =:= 5)) of
                                        true -> Be = xav_fp_base_ea(Base, Rsp, Framed, Fpm),
                                        case is_number(Be) of
                                            true -> xav_us_cut(U0, al_wrap((Be + Disp)), al_wrap((al_wrap((Be + Disp)) + Width)));
                                            false -> U0
                                        end;
                                        false -> U0
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            case ((U1 =:= U0) andalso (Fpm1 =:= Fpm)) of
                true -> Fpm1;
                false ->
                    Uf = xav_fpm_us(Fpm1),
                    case ((U1 =:= Uf) orelse (U1 =:= Uf)) of
                        true -> Fpm1;
                        false -> xav_fpm_us_put(Fpm1, U1)
                    end
            end
    end.

%% Second check stage of xav-amir-step-inst: escape, TC-write, code-label and rip-label store/load, root-word and
%% r13/r12/rbp write checks, in their original order; `mi-bits`/`disp`/`be` carry stage 1's facts with zero heap alloc.
% local
% -spec xav_amir_step_regs(list(), any(), integer(), integer(), integer(), xai_amir_st(), string(), integer(), any(), boolean(), xai_str_int_map(), any(), xai_str_set(), integer(), integer(), integer(), integer(), any(), integer()) -> any().
xav_amir_step_regs(Ins, PrevIns, PrevVk, PrevAux, PrevNfx, St, FnName, Idx, MetaNgc, IsJtblLast, L2b, RtTbls, CodeLbls, Rmask, Wmask, MiBits, Disp, Be, Sw) ->
    Op = al_car(Ins),
    Rsp = al_at(St, 0),
    Flags = al_at(St, 2),
    Amask = al_at(St, 3),
    R12b = al_at(St, 4),
    Fpm = al_at(St, 10),
    Framed = xav_flag_pm(Flags, 1),
    RbpSaved = xav_flag_pm(Flags, 4),
    Mkind = (MiBits band 15),
    Base = ((MiBits bsr 4) band 15),
    Width = ((MiBits bsr 10) band 63),
    IsUncountedCsSave = (not ((MiBits band 65536) =:= 0)),
    Rerr = case (al_truthy(xav_fpm_bare_p(Fpm)) andalso
        (not ((Mkind =:= 3) orelse
            (Mkind =:= 4) orelse
            (Mkind =:= 5) orelse
            (Mkind =:= 7) orelse
            (Op =:= 17) orelse
            (Op =:= 18) orelse
            (Op =:= 53) orelse
            (Op =:= 54) orelse
            (Op =:= 55) orelse
            (Op =:= 243) orelse
            (Op =:= 244) orelse
            (Op =:= 71) orelse
            (Op =:= 79) orelse
            (Op =:= 92) orelse
            (Op =:= 150) orelse
            (Op =:= 259)))) of
        true -> "";
        false ->
            xav_amir_step_regs_err(
                Ins,
                PrevIns,
                St,
                L2b,
                Mkind,
                Base,
                Disp,
                Width,
                Be,
                xav_rt_in_raw_mv_p(RtTbls, FnName)
            )
    end,
    NhrRerr = case (Rerr =:= "") of
        true -> xav_amir_nhr_read_err(Ins, PrevIns, St, FnName, Idx, MetaNgc, RtTbls, Rmask, IsUncountedCsSave);
        false -> ""
    end,
    case (not (Rerr =:= "")) of
        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ Rerr)};
        false -> case ((not (xav_cd_dead(al_at(St, 13)) =:= 0)) andalso
            (not (xav_amir_clob_dead_err(Ins, Mkind, Base, Rsp, Framed, Fpm, xav_cd_dead(al_at(St, 13))) =:= ""))) of
            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ xav_amir_clob_dead_err(Ins, Mkind, Base, Rsp, Framed, Fpm, xav_cd_dead(al_at(St, 13))))};
            false -> case ((not ((al_at(St, 13) band 1048576) =:= 0)) andalso
                (not (xav_amir_clob_slot_err(Ins, Mkind, Base, Disp, Width, Rsp, Framed, Fpm, al_at(St, 6)) =:= ""))) of
                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ xav_amir_clob_slot_err(Ins, Mkind, Base, Disp, Width, Rsp, Framed, Fpm, al_at(St, 6)))};
                false -> case ((not ((Wmask band 8192) =:= 0)) andalso (not al_truthy(xav_amir_nhr_saved_p(Fpm, 13)))) of
                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden write to nursery limit reg r13")};
                    false -> case ((not ((Wmask band 4096) =:= 0)) andalso
                        (not al_truthy(xav_amir_nhr_saved_p(Fpm, 12))) andalso
                        (al_truthy(xav_rt_in_nhr_p(RtTbls, FnName)) orelse
                            (not al_truthy(xav_amir_hp_r12_ok_p(Ins, Fpm, R12b))))) of
                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": unauthorized write to nursery pointer r12")};
                        false -> case (not (NhrRerr =:= "")) of
                            true -> {values, nil, St, NhrRerr};
                            false -> case ((not ((Wmask band 32) =:= 0)) andalso
                                (not (((Op =:= 1) andalso
                                        (xav_i1(Ins) =:= 5) andalso
                                        (xav_i2(Ins) =:= 4) andalso
                                        (not al_truthy(Framed)) andalso
                                        (Rsp =:= -8) andalso
                                        al_truthy(RbpSaved)) orelse
                                    ((Op =:= 19) andalso (xav_i1(Ins) =:= 5) andalso al_truthy(RbpSaved) andalso (Rsp =:= -8))))) of
                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": unauthorized write to frame pointer rbp")};
                                false -> xav_amir_step_cs(
                                    Ins,
                                    PrevIns,
                                    PrevVk,
                                    PrevAux,
                                    PrevNfx,
                                    St,
                                    FnName,
                                    Idx,
                                    MetaNgc,
                                    IsJtblLast,
                                    L2b,
                                    RtTbls,
                                    CodeLbls,
                                    Rmask,
                                    Wmask,
                                    MiBits,
                                    Disp,
                                    Sw
                                )
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `(18 r)` in an unframed `meta-ngc == 0` function saves an unsaved, clean callee-saved register `r`
%% (`rbx/r12/r13/r14/r15`) into a compact push/pop frame slot at `entry_rsp + nrsp`. Compact `r12`/`r13` pushes
%% are restricted strictly to functions proven in `mir-nhr` (`in-mir-nhr`).
% local
% -spec xav_amir_compact_push_cs_p(integer(), boolean(), boolean(), integer(), integer(), xai_fp_map(), any(), boolean()) -> boolean().
xav_amir_compact_push_cs_p(R, Framed, RbpSaved, MetaNgc, Flags, Fpm, Soffs, InMirNhr) ->
    case (not al_truthy(Framed)) of
        true ->
            case (not al_truthy(RbpSaved)) of
                true ->
                    case (MetaNgc =:= 0) of
                        true ->
                            case (xav_amir_soffs_get(Soffs, R) =:= 0) of
                                true ->
                                    begin
                                        Csb = xav_amir_cs_saved_bit(R),
                                        case (not (Csb =:= 0)) of
                                            true -> ((not al_truthy(xav_flag_pm(Flags, Csb))) andalso
                                                (not al_truthy(xav_flag_pm(Flags, xav_amir_cs_dirty_bit(R)))));
                                            false -> case ((R =:= 12) orelse (R =:= 13)) of
                                                true -> case al_truthy(InMirNhr) of
                                                    true ->
                                                        ((not al_truthy(xav_amir_nhr_saved_p(Fpm, R))) andalso
                                                            (not al_truthy(xav_amir_nhr_reg_dirty_p(Fpm, R))));
                                                    false -> nil
                                                end;
                                                false -> nil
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
    end.

%% True when `(19 r)` restores callee-saved register `r` (`rbx/r12/r13/r14/r15`) from its exact compact push/pop
%% save slot at `entry_rsp + rsp` in an unframed function.
% local
% -spec xav_amir_compact_pop_cs_p(integer(), integer(), boolean(), boolean(), integer(), any()) -> boolean().
xav_amir_compact_pop_cs_p(Op, R, Framed, RbpSaved, Rsp, Soffs) ->
    case (Op =:= 19) of
        true ->
            case (not al_truthy(Framed)) of
                true ->
                    case (not al_truthy(RbpSaved)) of
                        true ->
                            case (not (Soffs =:= nil orelse Soffs =:= [])) of
                                true ->
                                    begin
                                        O = xav_amir_soffs_get(Soffs, R),
                                        ((not (O =:= 0)) andalso (O =:= Rsp))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Advance `fpm[39]` (no-heap-regs saved/dirty bits for `r12`/`r13`) across framed NHR saves/restores and compact
%% unframed `push/pop r12/r13`. A save or a reload from the save slot also sets the register's caller-bits flag (16 for
%% `r12`, 32 for `r13`, xav-amir-nhr-reg-partial-p): the register then holds the caller's heap register until a full
%% write clears the flag, and joins union the flags, so a path that never overwrote it keeps every read rejected.
% local
% -spec xav_amir_nhr_step_cs(integer(), integer(), list(), any(), boolean(), boolean(), boolean(), boolean(), integer(), integer(), any(), boolean(), boolean()) -> integer().
xav_amir_nhr_step_cs(NhrCs0, Op, Ins, PrevIns, NzBsxP, IsUncountedCsSave, IsCpPush, IsCpPop, RmDst, RmOff, Soffs, W12, W13) ->
    Sreg = case al_truthy(IsUncountedCsSave) of
        true -> xav_i3(Ins);
        false -> case al_truthy(IsCpPush) of
            true -> xav_i1(Ins);
            false -> -1
        end
    end,
    C1 = case (Sreg =:= 12) of
        true -> (NhrCs0 bor 17);
        false -> case (Sreg =:= 13) of
            true -> (NhrCs0 bor 34);
            false -> NhrCs0
        end
    end,
    R12Pop = case al_truthy(IsCpPop) of true -> (xav_i1(Ins) =:= 12); false -> nil end,
    R13Pop = case al_truthy(IsCpPop) of true -> (xav_i1(Ins) =:= 13); false -> nil end,
    R12Rm = case (RmDst =:= 12) of
        true ->
            begin
                O = al_at(Soffs, 1),
                ((not (O =:= 0)) andalso (RmOff =:= O))
            end;
        false -> nil
    end,
    R13Rm = case (RmDst =:= 13) of
        true ->
            begin
                O_1 = al_at(Soffs, 2),
                ((not (O_1 =:= 0)) andalso (RmOff =:= O_1))
            end;
        false -> nil
    end,
    PartialW = ((Op =:= 140) orelse
        (((Op =:= 78) orelse (Op =:= 139)) andalso (not al_truthy(NzBsxP))) orelse
        ((Op =:= 76) andalso (not al_truthy(xav_amir_bsx_cmove_p(Ins, PrevIns))))),
    C2 = case al_truthy(R12Pop) of
        true -> (C1 band (21 bxor -1));
        false -> case al_truthy(R12Rm) of
            true -> ((C1 band (20 bxor -1)) bor 16);
            false -> case (al_truthy(W12) andalso (not ((C1 band 1) =:= 0))) of
                true -> case (al_truthy(PartialW) andalso (((C1 band 4) =:= 0) orelse (not ((C1 band 16) =:= 0)))) of
                    true -> (C1 bor 20);
                    false -> ((C1 bor 4) band (16 bxor -1))
                end;
                false -> C1
            end
        end
    end,
    case al_truthy(R13Pop) of
        true -> (C2 band (42 bxor -1));
        false -> case al_truthy(R13Rm) of
            true -> ((C2 band (40 bxor -1)) bor 32);
            false -> case (al_truthy(W13) andalso (not ((C2 band 2) =:= 0))) of
                true -> case (al_truthy(PartialW) andalso (((C2 band 8) =:= 0) orelse (not ((C2 band 32) =:= 0)))) of
                    true -> (C2 bor 40);
                    false -> ((C2 bor 8) band (32 bxor -1))
                end;
                false -> C2
            end
        end
    end.

%% Third stage of xav-amir-step-inst: rejects writes to unsaved callee-saved registers, then computes the dirty bits,
%% saved offsets, alloc/r12 masks, aux word and frame map and dispatches the opcode transfer with zero heap vecs.
% local
% -spec xav_amir_step_cs(list(), any(), integer(), integer(), integer(), xai_amir_st(), string(), integer(), any(), boolean(), xai_str_int_map(), any(), xai_str_set(), integer(), integer(), integer(), integer(), integer()) -> any().
xav_amir_step_cs(Ins, PrevIns, PrevVk, PrevAux, PrevNfx, St, FnName, Idx, MetaNgc, IsJtblLast, L2b, RtTbls, CodeLbls, Rmask, Wmask, MiBits, Disp, Sw) ->
    Op = al_car(Ins),
    Rsp = al_at(St, 0),
    Flags = al_at(St, 2),
    Amask = al_at(St, 3),
    R12b = al_at(St, 4),
    Vk = al_at(St, 5),
    Rslots = al_at(St, 6),
    Soffs = al_at(St, 7),
    Aux = al_at(St, 8),
    Nfx = al_at(St, 9),
    Fpm = al_at(St, 10),
    Framed = xav_flag_pm(Flags, 1),
    RbpSaved = xav_flag_pm(Flags, 4),
    Mkind = (MiBits band 15),
    Base = ((MiBits bsr 4) band 15),
    Width = ((MiBits bsr 10) band 63),
    IsBd = ((Mkind >= 1) andalso (Mkind =< 5)),
    IsWr = ((Mkind =:= 3) orelse (Mkind =:= 4) orelse (Mkind =:= 5)),
    IsUncountedCsSave = (not ((MiBits band 65536) =:= 0)),
    WCs = (Wmask band 49160),
    SavedCsRegs = (case al_truthy(xav_flag_pm(Flags, 8)) of
    true -> 8;
    false -> 0
end bor (case al_truthy(xav_flag_pm(Flags, 16)) of
    true -> 16384;
    false -> 0
end bor case al_truthy(xav_flag_pm(Flags, 32)) of
    true -> 32768;
    false -> 0
end)),
    UnsavedW = (WCs band (SavedCsRegs bxor 65535)),
    case (not (UnsavedW =:= 0)) of
        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3/R4 violation: write to unsaved callee-saved reg " ++ xav_reg_name(xav_first_bit_loop(UnsavedW, 0)))};
        false ->
            IsRm5 = ((Op =:= 2) andalso (not (Soffs =:= nil orelse Soffs =:= [])) andalso (xav_i2(Ins) =:= 5)),
            RmDst = case al_truthy(IsRm5) of
                true -> xav_i1(Ins);
                false -> -1
            end,
            RmOff = case al_truthy(IsRm5) of
                true -> xav_i3(Ins);
                false -> 0
            end,
            Soffs0 = case al_truthy(IsUncountedCsSave) of
                true -> xav_amir_soffs_put(Soffs, xav_i3(Ins), Disp);
                false -> Soffs
            end,
            IsRmRest3 = case (al_at(St, 1) =:= 0) of
                true ->
                    case (RmDst =:= 3) of
                        true ->
                            begin
                                O = al_at(Soffs0, 0),
                                ((not (O =:= 0)) andalso (RmOff =:= O))
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Soffs1 = case al_truthy(IsRmRest3) of
                true -> xav_amir_soffs_del(Soffs0, 3);
                false -> Soffs0
            end,
            InMirNhr = xav_rt_in_nhr_p(RtTbls, FnName),
            FpmBare = xav_fpm_bare_p(Fpm),
            IsCpPush = case (Op =:= 18) of
                true ->
                    xav_amir_compact_push_cs_p(xav_i1(Ins), Framed, RbpSaved, MetaNgc, Flags, Fpm, Soffs1, InMirNhr);
                false -> nil
            end,
            IsCpPop = case (Op =:= 19) of
                true ->
                    xav_amir_compact_pop_cs_p(Op, xav_i1(Ins), Framed, RbpSaved, Rsp, Soffs1);
                false -> nil
            end,
            IsRest3 = case case al_truthy(IsCpPop) of true -> (xav_i1(Ins) =:= 3); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (RmDst =:= 3) of
                        true ->
                            begin
                                O_1 = al_at(Soffs0, 0),
                                ((not (O_1 =:= 0)) andalso (RmOff =:= O_1))
                            end;
                        false -> nil
                    end
            end,
            IsRest14 = case case al_truthy(IsCpPop) of true -> (xav_i1(Ins) =:= 14); false -> nil end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (RmDst =:= 14) of
                        true ->
                            begin
                                O_2 = al_at(Soffs1, 3),
                                ((not (O_2 =:= 0)) andalso (RmOff =:= O_2))
                            end;
                        false -> nil
                    end
            end,
            IsRest15 = case case al_truthy(IsCpPop) of true -> (xav_i1(Ins) =:= 15); false -> nil end of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case (RmDst =:= 15) of
                        true ->
                            begin
                                O_3 = al_at(Soffs1, 4),
                                ((not (O_3 =:= 0)) andalso (RmOff =:= O_3))
                            end;
                        false -> nil
                    end
            end,
            F1 = case al_truthy(IsRest3) of
                true -> xav_flag_clr(Flags, 64);
                false -> case (not ((Wmask band 8) =:= 0)) of
                    true -> xav_flag_set(Flags, 64);
                    false -> Flags
                end
            end,
            F2 = case al_truthy(IsRest14) of
                true -> xav_flag_clr(F1, 128);
                false -> case (not ((Wmask band 16384) =:= 0)) of
                    true -> xav_flag_set(F1, 128);
                    false -> F1
                end
            end,
            F3 = case al_truthy(IsRest15) of
                true -> xav_flag_clr(F2, 256);
                false -> case (not ((Wmask band 32768) =:= 0)) of
                    true -> xav_flag_set(F2, 256);
                    false -> F2
                end
            end,
            TcbMv = case al_truthy(IsBd) of
                true ->
                    case al_truthy(IsWr) of
                        true ->
                            case (not al_truthy(FpmBare)) of
                                true ->
                                    xav_amir_tcb_mv_write_p(Fpm, Base, Disp, Width);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            F3b = case ((not ((Wmask band 512) =:= 0)) orelse
                (Op =:= 53) orelse
                (((Op =:= 71) orelse (Op =:= 150)) andalso
                    al_truthy(begin
                        Off = xav_i1(Ins),
                        ((not is_number(Off)) orelse ((Off > 200) andalso (Off < 216)))
                    end)) orelse
                al_truthy(TcbMv)) of
                true -> xav_flag_clr(F3, 2048);
                false -> F3
            end,
            MvCmovP = case (Op =:= 76) of
                true ->
                    xav_amir_mv_cmov_ok_p(
                        PrevIns,
                        Ins,
                        case al_truthy(xav_flag_pm(F3b, 4096)) of
                            true ->
                                case al_truthy(xav_flag_pm(F3b, 8192)) of true -> xav_flag_pm(F3b, 16384); false -> nil end;
                            false -> nil
                        end,
                        Vk
                    );
                false -> nil
            end,
            F3c = case ((Op =:= 18) orelse
                (Op =:= 19) orelse
                (Op =:= 20) orelse
                (not ((Wmask band 16) =:= 0)) orelse
                (((Op =:= 71) orelse (Op =:= 150)) andalso
                    al_truthy(begin
                        Off_1 = xav_i1(Ins),
                        (is_number(Off_1) andalso (Off_1 > 208) andalso (Off_1 < 232))
                    end)) orelse
                al_truthy(TcbMv)) of
                true -> xav_flag_clr(F3b, 28672);
                false -> case ((Op =:= 70) andalso
                    (xav_i1(Ins) =:= 11) andalso
                    (xav_i2(Ins) =:= 216) andalso
                    al_truthy(xav_flag_pm(F3b, 4096))) of
                    true -> xav_flag_set(F3b, 8192);
                    false -> Fc0 = case (not ((Wmask band 2048) =:= 0)) of
                        true -> xav_flag_clr(F3b, 8192);
                        false -> F3b
                    end,
                    case ((not al_truthy(MvCmovP)) andalso (not ((Wmask band 262) =:= 0))) of
                        true -> xav_flag_clr(Fc0, 16384);
                        false -> Fc0
                    end
                end
            end,
            F4 = case (al_truthy(IsUncountedCsSave) andalso (not (xav_amir_cs_saved_bit(xav_i3(Ins)) =:= 0))) of
                true -> xav_flag_set(F3c, xav_amir_cs_saved_bit(xav_i3(Ins)));
                false -> case al_truthy(IsRmRest3) of
                    true -> xav_flag_clr(F3c, 8);
                    false -> F3c
                end
            end,
            W12 = (not ((Wmask band 4096) =:= 0)),
            W13 = (not ((Wmask band 8192) =:= 0)),
            NhrCs0 = case al_truthy(FpmBare) of
                true -> 0;
                false -> al_map_get_or(Fpm, 39, 0)
            end,
            NhrCs3 = xav_amir_nhr_step_cs(
                NhrCs0,
                Op,
                Ins,
                PrevIns,
                xav_amir_bsx_nz_p(Ins, Fpm),
                IsUncountedCsSave,
                IsCpPush,
                IsCpPop,
                RmDst,
                RmOff,
                Soffs1,
                W12,
                W13
            ),
            R12BorrowedP = case InMirNhr of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    (not ((NhrCs3 band 5) =:= 0))
            end,
            Notw = ((Wmask bxor 65535) band 65535),
            Am1 = begin
                A0 = case al_truthy(R12BorrowedP) of
                    true -> (Amask band (Notw band (4096 bxor 65535)));
                    false -> ((Amask band Notw) bor 4096)
                end,
                case ((Op =:= 1) andalso (not ((Amask band xav_bitm(xav_i2(Ins))) =:= 0))) of
                    true -> (A0 bor xav_bitm(xav_i1(Ins)));
                    false -> case ((Op =:= 14) andalso
                        (not ((Amask band xav_bitm(xav_i2(Ins))) =:= 0)) andalso
                        (xav_i3(Ins) >= 0) andalso
                        ((xav_i3(Ins) band 7) =:= 0)) of
                        true -> (A0 bor xav_bitm(xav_i1(Ins)));
                        false -> A0
                    end
                end
            end,
            B1 = case (al_truthy(W12) orelse al_truthy(R12BorrowedP)) of
                true -> 0;
                false ->
                    B0 = (R12b band Notw),
                    case ((Op =:= 14) andalso
                        (not ((Amask band xav_bitm(xav_i2(Ins))) =:= 0)) andalso
                        (xav_i3(Ins) > 0) andalso
                        ((xav_i3(Ins) band 7) =:= 0)) of
                        true -> (B0 bor xav_bitm(xav_i1(Ins)));
                        false -> case ((Op =:= 11) andalso
                            (xav_i2(Ins) > 0) andalso
                            ((xav_i2(Ins) band 7) =:= 0) andalso
                            ((not ((Amask band xav_bitm(xav_i1(Ins))) =:= 0)) orelse
                                (not ((R12b band xav_bitm(xav_i1(Ins))) =:= 0)))) of
                            true -> (B0 bor xav_bitm(xav_i1(Ins)));
                            false -> B0
                        end
                    end
            end,
            Aux0 = case (Wmask =:= 0) of
                true -> Aux;
                false -> xav_amir_step_aux(Ins, PrevIns, PrevAux, St, Wmask)
            end,
            Aux1 = case ((Op =:= 2) andalso al_truthy(Framed) andalso (not (Rslots =:= 0))) of
                true -> xav_amir_fx_slot_load(Aux0, Ins, Rsp, Framed, Rslots, Fpm);
                false -> Aux0
            end,
            Fpm1 = xav_amir_link_taint_fpm(
                xav_amir_step_fpm_inline(
                    Ins,
                    PrevIns,
                    Op,
                    Rsp,
                    Framed,
                    Fpm,
                    FpmBare,
                    L2b,
                    Rmask,
                    Wmask,
                    CodeLbls,
                    NhrCs3
                ),
                Ins,
                Op,
                Mkind,
                Base,
                Disp,
                Width,
                Rsp,
                Framed,
                RbpSaved,
                Fpm,
                xav_amir_fn_t2_in_b(RtTbls, FnName)
            ),
            Fpm1u = xav_amir_us_step(Ins, Op, Mkind, Base, Disp, Width, Rsp, Framed, Fpm, Fpm1),
            Fpm1h = xav_amir_nz_step(
                Ins,
                PrevIns,
                Op,
                Wmask,
                Fpm,
                xav_amir_hp_step(Ins, Op, Wmask, R12BorrowedP, Fpm, Fpm1u)
            ),
            NhrSeed = case (NhrCs0 =:= NhrCs3) of
                true -> 0;
                false ->
                    (case (((NhrCs0 band 1) =:= 0) andalso (not ((NhrCs3 band 1) =:= 0))) of
    true -> 4096;
    false -> 0
end bor case (((NhrCs0 band 2) =:= 0) andalso (not ((NhrCs3 band 2) =:= 0))) of
    true -> 8192;
    false -> 0
end)
            end,
            CdIn = al_at(St, 13),
            Cd0 = case (((CdIn band 2097151) =:= 0) andalso (not ((Op =:= 71) orelse (Op =:= 150)))) of
                true -> CdIn;
                false ->
                    xav_amir_clob_dead_step(
                        Ins,
                        PrevIns,
                        Rsp,
                        Framed,
                        Rslots,
                        Fpm,
                        CdIn,
                        al_at(St, 11),
                        al_at(St, 12),
                        Rmask,
                        Wmask
                    )
            end,
            Cd0b = case (NhrSeed =:= 0) of
                true -> Cd0;
                false -> (Cd0 bor al_wrap((NhrSeed bsl 21)))
            end,
            Cd1 = xav_amir_adr_cd_fast(
                Ins,
                PrevIns,
                Op,
                Mkind,
                Base,
                St,
                Cd0b,
                Fpm,
                Amask,
                Aux,
                Rmask,
                Wmask,
                CodeLbls
            ),
            case ((Op =:= 18) orelse (Op =:= 20) orelse (Op =:= 19)) of
                true -> xav_amir_step_push_pop(
                    Ins,
                    PrevIns,
                    St,
                    FnName,
                    Idx,
                    MetaNgc,
                    L2b,
                    CodeLbls,
                    Sw,
                    F4,
                    Soffs1,
                    Am1,
                    B1,
                    Aux1,
                    Fpm1h,
                    Cd1,
                    InMirNhr
                );
                false -> case (((Op =:= 1) andalso (xav_i1(Ins) =:= 5) andalso (xav_i2(Ins) =:= 4)) orelse
                    ((Op =:= 1) andalso (xav_i1(Ins) =:= 4) andalso (xav_i2(Ins) =:= 5)) orelse
                    ((Op =:= 12) andalso (xav_i1(Ins) =:= 4)) orelse
                    ((Op =:= 11) andalso (xav_i1(Ins) =:= 4))) of
                    true -> xav_amir_step_rsp(
                        Ins,
                        PrevIns,
                        St,
                        FnName,
                        Idx,
                        L2b,
                        CodeLbls,
                        Sw,
                        F4,
                        Soffs1,
                        Am1,
                        B1,
                        Aux1,
                        Fpm1h,
                        Cd1
                    );
                    false -> case ((Op =:= 9) orelse (Op =:= 59)) of
                        true -> xav_amir_step_call(
                            Ins,
                            PrevIns,
                            St,
                            FnName,
                            Idx,
                            MetaNgc,
                            RtTbls,
                            L2b,
                            CodeLbls,
                            Sw,
                            F4,
                            Soffs1,
                            Am1,
                            B1,
                            Aux1
                        );
                        false -> xav_amir_step_ctl(
                            Ins,
                            PrevIns,
                            PrevVk,
                            PrevAux,
                            PrevNfx,
                            St,
                            FnName,
                            Idx,
                            L2b,
                            CodeLbls,
                            RtTbls,
                            (Wmask bor (case al_truthy(IsJtblLast) of
                                true -> 65536;
                                false -> 0
                            end bor case al_truthy(MvCmovP) of
                                true -> 131072;
                                false -> 0
                            end)),
                            F4,
                            Soffs1,
                            Am1,
                            B1,
                            Aux1,
                            Fpm1h,
                            Cd1,
                            Sw
                        )
                    end
                end
            end
    end.

%% Prologue push-i `imm` of a framed function (rsp -8, no push-i yet). A valid `0x5A5A5A__` header starts an uncounted
%% no-heap-regs frame (fpm key 38) only in a mir-nhr function (`in-mir-nhr`, meta-ngc 0); any other `0x5A5A5A__`
%% sentinel (rt_restore_heap_regs reloads r12/r13 from what it names) and any count of 65536 or more (which the GC
%% skips) is refused, never taken as a slot count; else `imm >= 0` is the GC slot count.
% local
% -spec xav_amir_step_pushi_pro(list(), any(), xai_amir_st(), string(), integer(), any(), xai_str_int_map(), xai_str_set(), integer(), integer(), any(), integer(), integer(), integer(), xai_fp_map(), integer(), boolean()) -> any().
xav_amir_step_pushi_pro(Ins, PrevIns, St, FnName, Idx, MetaNgc, L2b, CodeLbls, Sw, F4, Soffs1, Am1, B1, Aux1, Fpm1, Cd1, InMirNhr) ->
    Imm = xav_i1(Ins),
    Nrsp = al_wrap((al_at(St, 0) - 8)),
    Hm = xav_amir_nhr_hdr_meta(Imm),
    Pfl = xav_hi_set(
        xav_flag_set(xav_flag_set(F4, 2), 512),
        case (Hm > 0) of
            true -> 0;
            false -> Imm
        end
    ),
    case ((Hm > 0) andalso al_truthy(InMirNhr) andalso (MetaNgc =:= 0)) of
        true -> {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Nrsp,
    0,
    Pfl,
    Am1,
    B1,
    al_at(St, 5),
    al_at(St, 6),
    Soffs1,
    Aux1,
    al_at(St, 9),
    al_put(Fpm1, 38, Hm),
    al_at(St, 11),
    al_at(St, 12),
    Cd1
), nil};
        false -> case ((Imm bsr 8) =:= 5921370) of
            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: " ++ case (Hm > 0) of
    true -> "";
    false -> "malformed "
end ++ "no-heap-regs frame header push-i " ++ al_str(Imm) ++ case (Hm > 0) of
    true -> " outside no-heap-regs function";
    false -> ""
end)};
            false -> case (Imm < 0) of
                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": negative prologue nslots " ++ al_str(Imm))};
                false -> case (Imm >= 65536) of
                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": prologue push-i " ++ al_str(Imm) ++ " is no GC slot count (the GC scans only counts below 65536)")};
                    false -> {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Nrsp,
    Imm,
    case ((MetaNgc > 0) andalso (Imm < MetaNgc)) of
        true -> xav_flag_set(Pfl, 1024);
        false -> Pfl
    end,
    Am1,
    B1,
    al_at(St, 5),
    al_at(St, 6),
    Soffs1,
    Aux1,
    al_at(St, 9),
    Fpm1,
    al_at(St, 11),
    al_at(St, 12),
    Cd1
), nil}
                end
            end
        end
    end.

%% Transfer for push r (18), push-i (20) and pop r (19): frame-slot, saved-register and prologue checks plus the
%% pushed or popped slot's value kind.
% local
% -spec xav_amir_step_push_pop(list(), any(), xai_amir_st(), string(), integer(), any(), xai_str_int_map(), xai_str_set(), integer(), integer(), any(), integer(), integer(), integer(), xai_fp_map(), integer(), boolean()) -> any().
xav_amir_step_push_pop(Ins, PrevIns, St, FnName, Idx, MetaNgc, L2b, CodeLbls, Sw, F4, Soffs1, Am1, B1, Aux1, Fpm1, Cd1, InMirNhr) ->
    Op = al_car(Ins),
    Rsp = al_at(St, 0),
    Nslots = al_at(St, 1),
    Flags = al_at(St, 2),
    Amask = al_at(St, 3),
    Vk = al_at(St, 5),
    Rslots = al_at(St, 6),
    Aux = al_at(St, 8),
    Nfx = al_at(St, 9),
    Fpm = al_at(St, 10),
    Ubnds = al_at(St, 11),
    Um = al_at(St, 12),
    Framed = xav_flag_pm(Flags, 1),
    HasPushi = xav_flag_pm(Flags, 2),
    RbpSaved = xav_flag_pm(Flags, 4),
    InGcPro = xav_flag_pm(Flags, 512),
    Nhi = case (xav_hi(Flags) > Nslots) of
        true -> xav_hi(Flags);
        false -> Nslots
    end,
    case (Op =:= 18) of
        true -> R = xav_i1(Ins),
        Nrsp = al_wrap((Rsp - 8)),
        Poff = al_wrap((Nrsp + 8)),
        case ((R =:= 5) andalso (al_truthy(Framed) orelse (not (Rsp =:= 0)) orelse al_truthy(RbpSaved))) of
            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": non-canonical push rbp")};
            false -> case ((not al_truthy(Framed)) andalso
                ((R =:= 12) orelse (R =:= 13)) andalso
                (not al_truthy(InMirNhr))) of
                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: unframed push of heap register " ++ xav_reg_name(R) ++ " outside no-heap-regs function")};
                false -> case (al_truthy(Framed) andalso (not al_truthy(HasPushi)) andalso (Rsp =:= -8)) of
                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: framed prologue must start with push-i nslots")};
                    false -> case (al_truthy(Framed) andalso
                        al_truthy(HasPushi) andalso
                        ((Poff > -16) orelse al_truthy(xav_amir_soffs_overlap_p(Soffs1, Poff, al_wrap((Poff + 8)))))) of
                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3/R4 violation: push overwrites protected frame slot")};
                        false -> case ((not al_truthy(Framed)) andalso
                            (not (Soffs1 =:= nil orelse Soffs1 =:= [])) andalso
                            al_truthy(xav_amir_soffs_overlap_p(Soffs1, Nrsp, al_wrap((Nrsp + 8))))) of
                            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3/R4 violation: push overwrites protected frame slot")};
                            false -> Csb = xav_amir_cs_saved_bit(R),
                            IsProSave = case al_truthy(Framed) of
                                true ->
                                    case al_truthy(HasPushi) of
                                        true ->
                                            case al_truthy(InGcPro) of
                                                true ->
                                                    case (Nslots > 0) of
                                                        true ->
                                                            case (not (Csb =:= 0)) of
                                                                true ->
                                                                    case (not al_truthy(xav_flag_pm(F4, Csb))) of
                                                                        true ->
                                                                            xav_amir_is_gc_slot_p(Framed, HasPushi, Nslots, Poff);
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
                            IsCpSave = xav_amir_compact_push_cs_p(R, Framed, RbpSaved, MetaNgc, Flags, Fpm, Soffs1, InMirNhr),
                            Nfl = case ((R =:= 5) andalso
                                (not al_truthy(Framed)) andalso
                                (Rsp =:= 0) andalso
                                (not al_truthy(RbpSaved))) of
                                true -> xav_flag_set(F4, 4);
                                false -> case (al_truthy(IsProSave) orelse (al_truthy(IsCpSave) andalso (not (Csb =:= 0)))) of
                                    true -> xav_flag_set(F4, Csb);
                                    false -> xav_flag_clr(F4, 512)
                                end
                            end,
                            Soffs2 = case al_truthy(IsProSave) of
                                true -> xav_amir_soffs_put(Soffs1, R, Poff);
                                false -> case al_truthy(IsCpSave) of
                                    true -> xav_amir_soffs_put(Soffs1, R, Nrsp);
                                    false -> Soffs1
                                end
                            end,
                            Nrslots = case (al_truthy(Framed) andalso (not al_truthy(IsProSave)) andalso (Poff =< -16)) of
                                true ->
                                    Rk = xav_vk_get(Vk, R),
                                    case al_truthy(xav_amir_adr_reg_p(R, Amask, Aux, Fpm, al_at(St, 13))) of
                                        true -> xav_rs_put(Rslots, Poff, adr);
                                        false -> case ((Rk =:= 2) orelse (Rk =:= 0)) of
                                            true -> xav_rs_put(Rslots, Poff, true);
                                            false -> case al_truthy(xav_nfx_p(Nfx, R)) of
                                                true -> xav_rs_put(
                                                    Rslots,
                                                    Poff,
                                                    case ((not al_truthy(xav_cd_np60_p(al_at(St, 13)))) orelse
                                                        al_truthy(xav_amir_nfx_ptr_p(Nfx, al_at(St, 13), R))) of
                                                        true -> nfx;
                                                        false -> 'nfx-nil'
                                                    end
                                                );
                                                false -> xav_rs_del(Rslots, Poff)
                                            end
                                        end
                                    end;
                                false -> Rslots
                            end,
                            {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Nrsp,
    Nslots,
    Nfl,
    Am1,
    B1,
    Vk,
    Nrslots,
    Soffs2,
    Aux1,
    case (al_truthy(Framed) andalso (Poff =< -16)) of
        true ->
            xav_nilsm_put(
                Nfx,
                Poff,
                case (not al_truthy(IsProSave)) of true -> xav_nilm_p(Nfx, R); false -> nil end
            );
        false -> Nfx
    end,
    Fpm1,
    Ubnds,
    Um,
    Cd1
), nil}
                        end
                    end
                end
            end
        end;
        false -> case (Op =:= 20) of
            true -> Imm = xav_i1(Ins),
            Nrsp_1 = al_wrap((Rsp - 8)),
            Poff_1 = al_wrap((Nrsp_1 + 8)),
            case (al_truthy(Framed) andalso (not al_truthy(HasPushi)) andalso (Rsp =:= -8)) of
                true -> xav_amir_step_pushi_pro(
                    Ins,
                    PrevIns,
                    St,
                    FnName,
                    Idx,
                    MetaNgc,
                    L2b,
                    CodeLbls,
                    Sw,
                    F4,
                    Soffs1,
                    Am1,
                    B1,
                    Aux1,
                    Fpm1,
                    Cd1,
                    InMirNhr
                );
                false -> case ((al_truthy(Framed) andalso
                        al_truthy(HasPushi) andalso
                        ((Poff_1 > -16) orelse
                            al_truthy(xav_amir_soffs_overlap_p(Soffs1, Poff_1, al_wrap((Poff_1 + 8)))))) orelse
                    ((not al_truthy(Framed)) andalso
                        (not (Soffs1 =:= nil orelse Soffs1 =:= [])) andalso
                        al_truthy(xav_amir_soffs_overlap_p(Soffs1, Nrsp_1, al_wrap((Nrsp_1 + 8)))))) of
                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3/R4 violation: push-i overwrites protected frame slot")};
                    false -> Nfl_1 = xav_flag_clr(F4, 512),
                    Nrslots_1 = case (al_truthy(Framed) andalso (Poff_1 =< -16)) of
                        true ->
                            case (Imm =:= 7) of
                                true -> xav_rs_put(
                                    Rslots,
                                    Poff_1,
                                    case al_truthy(xav_cd_np60_p(al_at(St, 13))) of
                                        true -> 'nfx-nil';
                                        false -> nfx
                                    end
                                );
                                false -> case (al_mod(Imm, 8) =:= 0) of
                                    true -> xav_rs_del(Rslots, Poff_1);
                                    false -> xav_rs_put(Rslots, Poff_1, true)
                                end
                            end;
                        false -> Rslots
                    end,
                    {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Nrsp_1,
    Nslots,
    Nfl_1,
    Am1,
    B1,
    Vk,
    Nrslots_1,
    Soffs1,
    Aux1,
    case (al_truthy(Framed) andalso (Poff_1 =< -16)) of
        true -> xav_nilsm_put(Nfx, Poff_1, nil);
        false -> Nfx
    end,
    Fpm1,
    Ubnds,
    Um,
    Cd1
), nil}
                end
            end;
            false -> case (Op =:= 19) of
                true -> R_1 = xav_i1(Ins),
                Nrsp_2 = al_wrap((Rsp + 8)),
                IsCpPop = xav_amir_compact_pop_cs_p(19, R_1, Framed, RbpSaved, Rsp, Soffs1),
                case (R_1 =:= 4) of
                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden pop rsp")};
                    false -> case (Nrsp_2 > 0) of
                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": pop underflow (rsp > 0)")};
                        false -> case ((R_1 =:= 5) andalso ((not al_truthy(RbpSaved)) orelse (not (Rsp =:= -8)))) of
                            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": non-canonical pop rbp")};
                            false -> case (al_truthy(Framed) andalso
                                al_truthy(case al_truthy(HasPushi) of
                                    true ->
                                        case (Nrsp_2 > -16) of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                case ((Nhi > 0) andalso (Nrsp_2 > al_wrap((-8 * al_wrap((Nhi + 2)))))) of
                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                    _ ->
                                                        xav_amir_soffs_popped_p(Soffs1, al_wrap((Nrsp_2 + 8)))
                                                end
                                        end;
                                    false -> (Nrsp_2 > -8)
                                end)) of
                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3/R4 violation: pop rises into protected frame slot")};
                                false -> case ((not al_truthy(Framed)) andalso
                                    (not al_truthy(IsCpPop)) andalso
                                    (not (Soffs1 =:= nil orelse Soffs1 =:= [])) andalso
                                    al_truthy(xav_amir_soffs_popped_p(Soffs1, Nrsp_2))) of
                                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3/R4 violation: compact pop reg mismatch for saved callee-saved slot")};
                                    false -> case (al_truthy(RbpSaved) andalso (not (R_1 =:= 5)) andalso (Nrsp_2 > -8)) of
                                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3/R4 violation: pop rises above saved rbp slot")};
                                        false -> Poff_2 = al_wrap((Rsp + 8)),
                                        Rtag = case (al_truthy(Framed) andalso (Poff_2 =< -16)) of
                                            true -> xav_rs_get(Rslots, Poff_2);
                                            false -> nil
                                        end,
                                        Nfl_2 = case (R_1 =:= 5) of
                                            true -> xav_flag_clr(F4, 35391);
                                            false -> case (al_truthy(IsCpPop) andalso (not (xav_amir_cs_saved_bit(R_1) =:= 0))) of
                                                true -> xav_flag_clr(xav_flag_clr(F4, xav_amir_cs_saved_bit(R_1)), 512);
                                                false -> xav_flag_clr(F4, 512)
                                            end
                                        end,
                                        Nsoffs = case (R_1 =:= 5) of
                                            true -> nil;
                                            false -> case al_truthy(IsCpPop) of
                                                true -> xav_amir_soffs_del(Soffs1, R_1);
                                                false -> Soffs1
                                            end
                                        end,
                                        Nrslots_2 = case (al_truthy(Framed) andalso (not (Rtag =:= adr))) of
                                            true -> xav_rs_del(Rslots, Poff_2);
                                            false -> Rslots
                                        end,
                                        PopVk = case ((R_1 =:= 5) orelse (not al_truthy(Framed))) of
                                            true -> 2;
                                            false -> case (Poff_2 > -16) of
                                                true -> 2;
                                                false -> case ((Rtag =:= nfx) orelse (Rtag =:= 'nfx-nil') orelse (Rtag =:= fx)) of
                                                    true -> 1;
                                                    false -> case (Rtag =:= uninit) of
                                                        true -> case ((not al_truthy(xav_flag_pm(F4, 1024))) orelse
                                                            al_truthy(xav_cd_k57_p(al_at(St, 13))) orelse
                                                            al_truthy(xav_amir_is_gc_slot_p(Framed, HasPushi, Nhi, Poff_2))) of
                                                            true -> 2;
                                                            false -> 3
                                                        end;
                                                        false -> case (not (Rtag =:= nil orelse Rtag =:= [])) of
                                                            true -> 2;
                                                            false -> 3
                                                        end
                                                    end
                                                end
                                            end
                                        end,
                                        Nnfx = xav_nilm_step_pop(Nfx, R_1, Framed, Poff_2, Rtag),
                                        {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Nrsp_2,
    Nslots,
    Nfl_2,
    Am1,
    B1,
    xav_vk_set(Vk, R_1, PopVk),
    Nrslots_2,
    Nsoffs,
    Aux1,
    Nnfx,
    case (R_1 =:= 5) of
        true -> xav_amir_nhr_teardown_fpm(Fpm1);
        false -> Fpm1
    end,
    Ubnds,
    Um,
    Cd1
), nil}
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> nil
            end
        end
    end.

%% Transfer for the rsp/rbp frame moves (mov rbp,rsp / mov rsp,rbp) and rsp arithmetic (sub/add rsp, k).
% local
% -spec xav_amir_step_rsp(list(), any(), xai_amir_st(), string(), integer(), xai_str_int_map(), xai_str_set(), integer(), integer(), any(), integer(), integer(), integer(), xai_fp_map(), integer()) -> any().
xav_amir_step_rsp(Ins, PrevIns, St, FnName, Idx, L2b, CodeLbls, Sw, F4, Soffs1, Am1, B1, Aux1, Fpm1, Cd1) ->
    Op = al_car(Ins),
    Rsp = al_at(St, 0),
    Nslots = al_at(St, 1),
    Flags = al_at(St, 2),
    Vk = al_at(St, 5),
    Rslots = al_at(St, 6),
    Nfx = al_at(St, 9),
    Ubnds = al_at(St, 11),
    Um = al_at(St, 12),
    Framed = xav_flag_pm(Flags, 1),
    HasPushi = xav_flag_pm(Flags, 2),
    RbpSaved = xav_flag_pm(Flags, 4),
    GcLo = al_wrap((-8 * al_wrap((Nslots + 1)))),
    Nhi = case (xav_hi(Flags) > Nslots) of
        true -> xav_hi(Flags);
        false -> Nslots
    end,
    case ((Op =:= 1) andalso (xav_i1(Ins) =:= 5) andalso (xav_i2(Ins) =:= 4)) of
        true -> {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Rsp,
    Nslots,
    xav_flag_clr(xav_flag_set(F4, 1), 32768),
    Am1,
    B1,
    Vk,
    Rslots,
    Soffs1,
    Aux1,
    Nfx,
    Fpm1,
    Ubnds,
    Um,
    Cd1
), nil};
        false -> case ((Op =:= 1) andalso (xav_i1(Ins) =:= 4) andalso (xav_i2(Ins) =:= 5)) of
            true -> case (not (al_truthy(Framed) andalso al_truthy(RbpSaved))) of
                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": illegal mov rsp, rbp")};
                false ->
                    {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    -8,
    Nslots,
    xav_flag_set(xav_flag_clr(F4, 2619), 32768),
    Am1,
    B1,
    Vk,
    0,
    nil,
    Aux1,
    (Nfx band 4294967295),
    xav_amir_nhr_teardown_fpm(Fpm1),
    Ubnds,
    Um,
    Cd1
), nil}
            end;
            false -> case ((Op =:= 12) andalso (xav_i1(Ins) =:= 4)) of
                true -> K = xav_i2(Ins),
                case (al_truthy(Framed) andalso (not al_truthy(HasPushi)) andalso (Rsp =:= -8)) of
                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: framed prologue missing push-i nslots")};
                    false -> case ((K < 0) orelse (not ((K band 7) =:= 0))) of
                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": invalid sub rsp, " ++ al_str(K))};
                        false -> Nrsp = al_wrap((Rsp - K)),
                        Nrslots0 = case (al_truthy(Framed) andalso al_truthy(HasPushi) andalso (Nslots > 0)) of
                            true -> xav_amir_taint_gc_range(al_wrap((Nrsp + 8)), al_wrap((Rsp + 8)), GcLo, Rslots);
                            false -> Rslots
                        end,
                        Nrslots = case al_truthy(Framed) of
                            true -> xav_amir_uninit_below_window(al_wrap((Nrsp + 8)), al_wrap((Rsp + 8)), Nslots, Nrslots0, nil);
                            false -> Nrslots0
                        end,
                        {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Nrsp,
    Nslots,
    xav_flag_clr(F4, 512),
    Am1,
    B1,
    Vk,
    Nrslots,
    Soffs1,
    Aux1,
    case al_truthy(Framed) of
        true -> xav_nilsm_clr_range(Nfx, al_wrap((Nrsp + 8)), al_wrap((Rsp + 8)));
        false -> Nfx
    end,
    Fpm1,
    Ubnds,
    Um,
    Cd1
), nil}
                    end
                end;
                false -> case ((Op =:= 11) andalso (xav_i1(Ins) =:= 4)) of
                    true -> K_1 = xav_i2(Ins),
                    Nrsp_1 = al_wrap((Rsp + K_1)),
                    case ((K_1 < 0) orelse
                        (not ((K_1 band 7) =:= 0)) orelse
                        (Nrsp_1 > 0) orelse
                        (al_truthy(RbpSaved) andalso (Nrsp_1 > -8)) orelse
                        ((not al_truthy(Framed)) andalso
                            (not (Soffs1 =:= nil orelse Soffs1 =:= [])) andalso
                            al_truthy(xav_amir_soffs_popped_p(Soffs1, Nrsp_1))) orelse
                        (al_truthy(Framed) andalso
                            al_truthy(case al_truthy(HasPushi) of
                                true ->
                                    case (Nrsp_1 > -16) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case ((Nhi > 0) andalso (Nrsp_1 > al_wrap((-8 * al_wrap((Nhi + 2)))))) of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    xav_amir_soffs_popped_p(Soffs1, al_wrap((Nrsp_1 + 8)))
                                            end
                                    end;
                                false -> (Nrsp_1 > -8)
                            end))) of
                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": invalid add rsp, " ++ al_str(K_1))};
                        false ->
                            {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Nrsp_1,
    Nslots,
    xav_flag_clr(F4, 512),
    Am1,
    B1,
    Vk,
    Rslots,
    Soffs1,
    Aux1,
    case al_truthy(Framed) of
        true -> xav_nilsm_clr_range(Nfx, al_wrap((Rsp + 8)), al_wrap((Nrsp_1 + 8)));
        false -> Nfx
    end,
    Fpm1,
    Ubnds,
    Um,
    Cd1
), nil}
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Build the post-call MIR state for a verified returning call (`is-gc-call` / optional verifier IPRA summary).
% local
% -spec xav_amir_call_post_st(list(), any(), xai_amir_st(), string(), any(), boolean(), any(), xai_str_int_map(), xai_str_set(), integer(), integer(), any(), integer(), integer(), integer()) -> xai_amir_st().
xav_amir_call_post_st(Ins, PrevIns, St, FnName, Tgt, IsGcCall, RtTbls, L2b, CodeLbls, Sw, F4, Soffs1, Am1, B1, Aux1) ->
    Rsp = al_at(St, 0),
    Nslots = al_at(St, 1),
    Vk = al_at(St, 5),
    Rslots = al_at(St, 6),
    Nfx = al_at(St, 9),
    Fpm = al_at(St, 10),
    Ubnds = al_at(St, 11),
    Um = al_at(St, 12),
    Framed = xav_flag_pm(al_at(St, 2), 1),
    MirIpra = xav_rt_tbl(RtTbls, 13, nil),
    IsWrs = (Tgt =:= "rt_x64_wr_slow"),
    IpraCallP = case (not al_truthy(IsWrs)) of
        true ->
            case (al_car(Ins) =:= 9) of
                true ->
                    case is_list(Tgt) of
                        true ->
                            case al_truthy(xav_rt_in_ipra_p(RtTbls, FnName)) of
                                true ->
                                    ((not (MirIpra =:= nil orelse MirIpra =:= [])) andalso maps:is_key(Tgt, MirIpra));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    WIpra = case al_truthy(IpraCallP) of
        true -> maps:get(Tgt, MirIpra, nil);
        false -> 0
    end,
    WritesRax = ((not al_truthy(IsWrs)) andalso
        ((not al_truthy(IpraCallP)) orelse (not ((WIpra band 1) =:= 0)))),
    {values, Gset, Gclr, _Xset, _Xclr} = case al_truthy(IpraCallP) of
        true ->
            {values, (WIpra band 4038), case al_truthy(WritesRax) of
    true -> 1;
    false -> 0
end, 0, 0};
        false -> xav_call_clobber_masks(Tgt, RtTbls, xav_rt_tbl(RtTbls, 8, #{}))
    end,
    IsAllocCall = ((Tgt =:= "rt_alloc") orelse (Tgt =:= "rt_alloc_slow")),
    IsF64abiTgt = case is_list(Tgt) of true -> xav_str_ends_with_p(Tgt, "$f64"); false -> nil end,
    IsUserCall = case (not al_truthy(IsF64abiTgt)) of true -> xav_mv_user_call_p(Tgt); false -> nil end,
    RetVk = case (al_truthy(IsF64abiTgt) orelse al_truthy(IsAllocCall) orelse al_truthy(xav_rt_i64_unbox_p(Tgt))) of
        true -> 2;
        false -> 1
    end,
    Vk0 = xav_vk_clobber_mask_loop(Vk, Gset, 0),
    Vk1a = case al_truthy(IsWrs) of
        true -> xav_vk_set(Vk0, 10, 2);
        false -> case al_truthy(WritesRax) of
            true -> xav_vk_set(Vk0, 0, RetVk);
            false -> Vk0
        end
    end,
    Vk1 = case (al_truthy(IsUserCall) andalso
        (not al_truthy(IpraCallP)) andalso
        (not (Tgt =:= "rt_b_funcall"))) of
        true -> xav_vk_set(xav_vk_set(xav_vk_set(Vk1a, 2, 1), 1, 1), 8, 1);
        false -> Vk1a
    end,
    InMirNhr = xav_rt_in_nhr_p(RtTbls, FnName),
    R12NhrP = case InMirNhr of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((al_len(Fpm) > 0) andalso (not ((al_map_get_or(Fpm, 39, 0) band 5) =:= 0)))
    end,
    Wcall = (Gset bor Gclr),
    Keep = ((Wcall bxor 65535) band 65535),
    Nam = case al_truthy(IsGcCall) of
        true -> case al_truthy(IsAllocCall) of
            true -> 4097;
            false -> 4096
        end;
        false -> case al_truthy(IsWrs) of
            true -> (Am1 band Keep);
            false -> case al_truthy(R12NhrP) of
                true -> (Am1 band 49160);
                false -> ((Am1 band 53256) bor 4096)
            end
        end
    end,
    Nb1 = case al_truthy(IsGcCall) of
        true -> 0;
        false -> case al_truthy(IsWrs) of
            true -> (B1 band Keep);
            false -> (B1 band 53256)
        end
    end,
    NauxFx = begin
        FxKeep = case al_truthy(IsWrs) of
            true -> Keep;
            false -> case ((not al_truthy(IpraCallP)) andalso
                is_list(Tgt) andalso
                (maps:is_key(Tgt, xav_rt_tbl(RtTbls, 1, #{})) orelse
                    maps:is_key(Tgt, xav_rt_tbl(RtTbls, 2, #{})))) of
                true -> (Keep band 53199);
                false -> 49160
            end
        end,
        CsFx = ((Aux1 bsr 16) band FxKeep),
        case (al_truthy(xav_rt_fx_ret_p(Tgt)) orelse
            (al_truthy(WritesRax) andalso
                (not al_truthy(IsF64abiTgt)) andalso
                is_list(Tgt) andalso
                al_truthy(begin
                    Fxm = xav_rt_tbl(RtTbls, 22, nil),
                    ((not (Fxm =:= nil orelse Fxm =:= [])) andalso maps:is_key(xav_norm_callee_fn(Tgt), Fxm))
                end))) of
            true -> (CsFx bor 1);
            false -> CsFx
        end
    end,
    Naux = xav_amir_pack_aux(0, NauxFx, 0),
    Nnfx0 = xav_nfx_clr_mask(
        Nfx,
        (Wcall bor case al_truthy(WritesRax) of
            true -> 1;
            false -> 0
        end)
    ),
    Nnfx = case al_truthy(WritesRax) of
        true -> xav_nfx_put(Nnfx0, 0, xav_rt_nonfx_ret_p(Tgt));
        false -> Nnfx0
    end,
    Nfpm0 = case al_truthy(xav_fpm_bare_p(Fpm)) of
        true -> Fpm;
        false ->
            xav_amir_llbl_clr(
                case al_truthy(IsWrs) of
                    true -> xav_fpm_del_mask(Fpm, Wcall);
                    false -> xav_fpm_catch_changed(xav_fpm_del_mask(Fpm, Wcall))
                end,
                case al_truthy(IsWrs) of
                    true -> Wcall;
                    false -> case (Tgt =:= "rt_tail_guard_chk") of
                        true -> 0;
                        false -> Gclr
                    end
                end
            )
    end,
    Nfpm = xav_amir_nz_step_call(
        case al_truthy(IsWrs) of
            true -> Keep;
            false -> 49160
        end,
        Fpm,
        xav_amir_hp_step_call(Tgt, Fpm, Nfpm0)
    ),
    Ncd = xav_amir_call_dead_cd(al_at(St, 13), Tgt, Gset, Gclr),
    NflCall = begin
        Fc = xav_flag_clr(F4, 31232),
        case (al_truthy(IsUserCall) andalso (not al_truthy(IpraCallP))) of
            true -> xav_flag_set(Fc, 16384);
            false -> Fc
        end
    end,
    {values, Nub, Num} = case al_truthy(IpraCallP) of
        true -> {values, #{}, 0};
        false -> case (Um =:= 0) of
            true -> {values, Ubnds, 0};
            false -> xav_ubnd_del_mask(Ubnds, Um, Wcall)
        end
    end,
    Nst = xav_amir_mk_stf(
        Ins,
        PrevIns,
        St,
        Sw,
        L2b,
        CodeLbls,
        Rsp,
        Nslots,
        NflCall,
        Nam,
        Nb1,
        Vk1,
        case (al_truthy(IsGcCall) andalso al_truthy(Framed) andalso al_truthy(xav_flag_pm(F4, 1024))) of
            true -> xav_amir_uninit_below_window(al_wrap((Rsp + 8)), -8, Nslots, Rslots, true);
            false -> Rslots
        end,
        Soffs1,
        Naux,
        Nnfx,
        Nfpm,
        Nub,
        Num,
        Ncd
    ),
    case (al_truthy(IpraCallP) andalso (not (((Sw bsr 32) band 2) =:= 0))) of
        true ->
            Fkeep = ((al_at(St, 14) bor Gset) band case al_truthy(WritesRax) of
    true -> 4038;
    false -> 4039
end),
            xav_amir_st_cfi(Nst, (al_at(Nst, 14) bor Fkeep), al_at(Nst, 15), al_at(Nst, 16));
        false -> Nst
    end.

%% "" or why call or trap transfer `op` to `tgt` (state `st` before it) may reach rt_restore_heap_regs, which reloads r12
%% and r13 as the `[rbp-8]` word of every frame on the rbp chain names, while rbp names this frame but `[rbp-8]` is not
%% its verified prologue word, so a word earlier code left there (a forged `0x5A5A5A__`) would hijack r12/r13. After
%% `mov rbp, rsp` (rsp -8) until the prologue push-i, only a `call` of a trap may run: its own return address fills
%% `[rbp-8]` (the compiler's trap frame `push rbp; mov rbp, rsp; call trap`). After `mov rsp, rbp` frees the word,
%% nothing may until `pop rbp` (flag 32768).
% local
% -spec xav_amir_fp_hdr_err(xai_amir_st(), integer(), any(), string(), integer()) -> string().
xav_amir_fp_hdr_err(St, Op, Tgt, FnName, Idx) ->
    Fl = al_at(St, 2),
    case (al_truthy(xav_flag_pm(Fl, 1)) andalso
        (not al_truthy(xav_flag_pm(Fl, 2))) andalso
        (not ((Op =:= 9) andalso (al_at(St, 0) =:= -8) andalso al_truthy(xav_trap_label_p(Tgt))))) of
        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: call/trap " ++ case (Tgt =:= nil orelse Tgt =:= []) of
    true -> "<indirect>";
    false -> al_str(Tgt)
end ++ " before the prologue push-i writes the frame header [rbp-8]");
        false -> case al_truthy(xav_flag_pm(Fl, 32768)) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: call/trap " ++ case (Tgt =:= nil orelse Tgt =:= []) of
    true -> "<indirect>";
    false -> al_str(Tgt)
end ++ " after mov rsp, rbp freed the frame header [rbp-8] that rbp still names");
            false -> ""
        end
    end.

%% Check whether a call or trap transfer to `tgt` is permitted while `r12`/`r13` is borrowed (`fpm[38]` or
%% `fpm[39] != 0`): framed `0x5A5A5A__` callers allow `rt_restore_heap_regs`-backed noreturn traps and `mir-nhr`
%% callees; unframed compact `push r12`/`r13` callers allow only trap-free `mir-nhr` callees (`tk == 0`), or
%% `ipra-noreturn` fatal traps (`tk <= 1`) inside closed-world `--strict-unpriv` no-TC dumps. Returns `""` or why.
% local
% -spec xav_amir_nhr_call_err(integer(), any(), boolean(), xai_fp_map(), boolean(), boolean(), any(), string(), integer()) -> string().
xav_amir_nhr_call_err(Op, Tgt, Framed, Fpm, IsTrap, IsLocalNogc, RtTbls, FnName, Idx) ->
    case ((al_len(Fpm) =:= 0) orelse
        ((not maps:is_key(38, Fpm)) andalso (al_map_get_or(Fpm, 39, 0) =:= 0))) of
        true -> "";
        false ->
            StrictNoalloc = xav_rt_tbl(RtTbls, 0, #{}),
            MirNhr = xav_rt_tbl(RtTbls, 5, nil),
            StrictP = xav_rt_strict_unpriv_p(RtTbls),
            DumpNoTc = xav_rt_tbl(RtTbls, 14, nil),
            FramedNhr = case al_truthy(Framed) of true -> maps:is_key(38, Fpm); false -> nil end,
            ClosedFatalOk = case (not al_truthy(Framed)) of
                true ->
                    case al_truthy(StrictP) of true -> DumpNoTc; false -> nil end;
                false -> nil
            end,
            Tnm = case (Tgt =:= nil orelse Tgt =:= []) of
                true -> "<indirect>";
                false -> al_str(Tgt)
            end,
            case al_truthy(IsTrap) of
                true -> case al_truthy(FramedNhr) of
                    true -> "";
                    false -> case (al_truthy(ClosedFatalOk) andalso is_list(Tgt) andalso al_truthy(xav_amir_ipra_noreturn_p(Tgt))) of
                        true -> "";
                        false -> (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: unwinding/non-restorable trap " ++ Tnm ++ " while r12/r13 borrowed")
                    end
                end;
                false -> case (Op =:= 59) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: heap-register-clobbering call <indirect> while r12/r13 borrowed");
                    false -> case (al_truthy(FramedNhr) andalso
                        is_list(Tgt) andalso
                        al_truthy(xav_amir_rt_nhr_safe_p(Tgt, StrictNoalloc))) of
                        true -> "";
                        false -> case (al_truthy(IsLocalNogc) andalso is_list(Tgt)) of
                            true -> Ctk = al_map_get_or(MirNhr, Tgt, 2),
                            case al_truthy(FramedNhr) of
                                true -> "";
                                false -> case (Ctk =:= 0) of
                                    true -> "";
                                    false -> case (al_truthy(ClosedFatalOk) andalso (Ctk =< 1)) of
                                        true -> "";
                                        false -> (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: trap-reaching call " ++ Tnm ++ " while r12/r13 compact-saved")
                                    end
                                end
                            end;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: heap-register-clobbering call " ++ Tnm ++ " while r12/r13 borrowed")
                        end
                    end
                end
            end
    end.

%% Transfer for call (9) / call-r (59): R1 and R4 checks at the safepoint, then the post-call clobbered state.
% local
% -spec xav_amir_step_call(list(), any(), xai_amir_st(), string(), integer(), any(), any(), xai_str_int_map(), xai_str_set(), integer(), integer(), any(), integer(), integer(), integer()) -> any().
xav_amir_step_call(Ins, PrevIns, St, FnName, Idx, MetaNgc, RtTbls, L2b, CodeLbls, Sw, F4, Soffs1, Am1, B1, Aux1) ->
    Op = al_car(Ins),
    Rsp = al_at(St, 0),
    Nslots = al_at(St, 1),
    Flags = al_at(St, 2),
    Vk = al_at(St, 5),
    Rslots = al_at(St, 6),
    Fpm = al_at(St, 10),
    Framed = xav_flag_pm(Flags, 1),
    HasPushi = xav_flag_pm(Flags, 2),
    StrictNoalloc = xav_rt_tbl(RtTbls, 0, #{}),
    MirNhr = xav_rt_tbl(RtTbls, 5, nil),
    GcLo = al_wrap((-8 * al_wrap((Nslots + 1)))),
    Nhi = case (xav_hi(Flags) > Nslots) of
        true -> xav_hi(Flags);
        false -> Nslots
    end,
    Tgt = case (Op =:= 9) of
        true -> xav_i1(Ins);
        false -> nil
    end,
    IsTrap = case (not (Tgt =:= nil orelse Tgt =:= [])) of true -> xav_trap_label_p(Tgt); false -> nil end,
    IsLocalNogc = ((Op =:= 9) andalso
        is_list(Tgt) andalso
        (not (MirNhr =:= nil orelse MirNhr =:= [])) andalso
        maps:is_key(Tgt, MirNhr)),
    IsGcCall = ((not al_truthy(IsTrap)) andalso
        ((Tgt =:= nil orelse Tgt =:= []) orelse
            ((not maps:is_key(Tgt, StrictNoalloc)) andalso (not al_truthy(IsLocalNogc))))),
    Perr = xav_amir_call_prov_err(
        Op,
        case (Op =:= 59) of
            true -> xav_i1(Ins);
            false -> Tgt
        end,
        St,
        RtTbls,
        FnName,
        Idx
    ),
    NhrCerr = xav_amir_nhr_call_err(Op, Tgt, Framed, Fpm, IsTrap, IsLocalNogc, RtTbls, FnName, Idx),
    case ((Rsp > 0) orelse (not ((Rsp band 7) =:= 0))) of
        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": unaligned/positive rsp=" ++ al_str(Rsp) ++ " at call")};
        false -> case ((not al_truthy(Framed)) andalso
            (not al_truthy(IsTrap)) andalso
            al_truthy(IsLocalNogc) andalso
            (not ((Rsp band 15) =:= 8))) of
            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": unaligned rsp=" ++ al_str(Rsp) ++ " at unframed call (need rsp == -8 mod 16)")};
            false -> case ((Op =:= 59) andalso
                (al_len(Fpm) > 0) andalso
                (not ((al_map_get_or(Fpm, 36, 0) band xav_bitm(xav_i1(Ins))) =:= 0))) of
                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden indirect call-r to local code label")};
                false -> case ((Op =:= 9) andalso
                    (al_len(Fpm) > 0) andalso
                    al_truthy(xav_amir_llbl_reg_p(Fpm, xav_amir_tramp_target_reg(Tgt)))) of
                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden indirect transfer through " ++ Tgt ++ " to local code label in " ++ xav_reg_name(xav_amir_tramp_target_reg(Tgt)))};
                    false -> case (al_truthy(IsTrap) andalso
                        (Tgt =:= "rt_unwind_return") andalso
                        (not (xav_amir_deliver_err(St, 1) =:= ""))) of
                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ xav_amir_deliver_err(St, 1))};
                        false -> case al_truthy(xav_amir_nhr_unsaved_decl_p(Fpm)) of
                            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: call/trap " ++ case (Tgt =:= nil orelse Tgt =:= []) of
    true -> "<indirect>";
    false -> Tgt
end ++ " before declared r12/r13 save")};
                            false -> case (not (NhrCerr =:= "")) of
                                true -> {values, nil, St, NhrCerr};
                                false -> case ((not al_truthy(IsGcCall)) andalso (not (xav_amir_fp_hdr_err(St, Op, Tgt, FnName, Idx) =:= ""))) of
                                    true -> {values, nil, St, xav_amir_fp_hdr_err(St, Op, Tgt, FnName, Idx)};
                                    false -> case (al_truthy(IsTrap) andalso (not (Perr =:= ""))) of
                                        true -> {values, nil, St, Perr};
                                        false -> case al_truthy(IsTrap) of
                                            true -> {values, true, xav_amir_st_fin(Ins, PrevIns, St, Sw, L2b, CodeLbls, St), nil};
                                            false -> case (al_truthy(IsGcCall) andalso (not (al_truthy(Framed) andalso al_truthy(HasPushi)))) of
                                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: GC-capable call " ++ case (Tgt =:= nil orelse Tgt =:= []) of
    true -> "<indirect>";
    false -> Tgt
end ++ " without counted frame header")};
                                                false -> case (al_truthy(IsGcCall) andalso
                                                    (MetaNgc > 0) andalso
                                                    (Nslots < MetaNgc) andalso
                                                    (not al_truthy(xav_flag_pm(F4, 1024)))) of
                                                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: push-i nslots=" ++ al_str(Nslots) ++ " smaller than required GC slots " ++ al_str(MetaNgc))};
                                                    false -> case (al_truthy(IsGcCall) andalso (Nhi > 0) andalso (Rsp > al_wrap((-8 * al_wrap((Nhi + 2)))))) of
                                                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: nslots=" ++ al_str(Nhi) ++ " exceeds allocated stack rsp=" ++ al_str(Rsp))};
                                                        false -> case (al_truthy(IsGcCall) andalso
                                                            (Nhi > 0) andalso
                                                            al_truthy(xav_amir_rslots_bad_p(Rslots, Framed, HasPushi, Nslots, Nhi))) of
                                                            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R1 violation: raw/uninit value live in GC-root slot at call " ++ case (Tgt =:= nil orelse Tgt =:= []) of
    true -> "<indirect>";
    false -> Tgt
end)};
                                                            false -> case (al_truthy(IsGcCall) andalso
                                                                (Nhi > 0) andalso
                                                                ((al_truthy(xav_flag_pm(F4, 8)) andalso (xav_vk_get(Vk, 3) =:= 2)) orelse
                                                                    (al_truthy(xav_flag_pm(F4, 16)) andalso (xav_vk_get(Vk, 14) =:= 2)) orelse
                                                                    (al_truthy(xav_flag_pm(F4, 32)) andalso (xav_vk_get(Vk, 15) =:= 2)))) of
                                                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R1 violation: raw unboxed value in callee-saved GC root reg at call " ++ case (Tgt =:= nil orelse Tgt =:= []) of
    true -> "<indirect>";
    false -> Tgt
end)};
                                                                false -> case (al_truthy(IsGcCall) andalso
                                                                    al_truthy(xav_flag_pm(F4, 1024)) andalso
                                                                    al_truthy(Framed) andalso
                                                                    (MetaNgc > 0) andalso
                                                                    (not (xav_amir_fpm_uncounted_gc_err(Fpm, 0, Nslots, MetaNgc, GcLo) =:= ""))) of
                                                                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ xav_amir_fpm_uncounted_gc_err(Fpm, 0, Nslots, MetaNgc, GcLo))};
                                                                    false -> case (not (Perr =:= "")) of
                                                                        true -> {values, nil, St, Perr};
                                                                        false -> {values, true, xav_amir_call_post_st(
    Ins,
    PrevIns,
    St,
    FnName,
    Tgt,
    IsGcCall,
    RtTbls,
    L2b,
    CodeLbls,
    Sw,
    F4,
    Soffs1,
    Am1,
    B1,
    Aux1
), nil}
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Post-call slot-13 word: a user call marks every caller-saved GPR it may leave behind (`gset`) dead and any other
%% call keeps the dead marks of registers it does not return (`gclr`); a multi-value count set or published before
%% the call turns bad; `cd.adr` clears clobbered GPRs, `cd.ptr60` clears clobbered GPRs (and `rax` when overwritten)
%% and sets bit 0 when `tgt` returns a non-fixnum pointer, and sticky bit 20 / bits 53..55 (`k57..59`) are preserved.
% local
% -spec xav_amir_call_dead_cd(integer(), any(), integer(), integer()) -> integer().
xav_amir_call_dead_cd(Cd, Tgt, Gset, Gclr) ->
    Wrs = (Tgt =:= "rt_x64_wr_slow"),
    Wcall = (Gset bor Gclr),
    C0 = xav_cd_dead(Cd),
    Cprev = (C0 band ((Gclr bxor 65535) band 65535)),
    C1 = case (al_truthy(xav_mv_user_call_p(Tgt)) orelse al_truthy(Wrs)) of
        true -> (Cprev bor Gset);
        false -> Cprev
    end,
    Mv0 = xav_cd_mv(Cd),
    Mv1 = case al_truthy(Wrs) of
        true -> Mv0;
        false -> case ((Mv0 band 7) >= 2) of
            true -> (Mv0 bor 8);
            false -> 0
        end
    end,
    A0 = xav_cd_adr(Cd),
    A1 = (A0 band ((Wcall bxor 65535) band 65535)),
    P0 = xav_cd_ptr60(Cd),
    PCl = (P0 band (((Wcall bor case al_truthy(xav_rt_nonfx_ret_p(Tgt)) of
    true -> 1;
    false -> 0
end) bxor 65535) band 65535)),
    P1 = case (al_truthy(xav_cd_np60_p(Cd)) andalso al_truthy(xav_rt_nonfx_ret_p(Tgt))) of
        true -> (PCl bor 1);
        false -> PCl
    end,
    case ((C1 =:= C0) andalso (Mv1 =:= Mv0) andalso (A1 =:= A0) andalso (P1 =:= P0)) of
        true -> Cd;
        false -> (C1 bor (al_wrap((Mv1 bsl 16)) bor ((Cd band 135107988822163456) bor (al_wrap((A1 bsl 21)) bor al_wrap((P1 bsl 37))))))
    end.

%% True when any callee-saved register remains dirty or still has an unpopped compact save slot at function exit.
% local
% -spec xav_amir_cs_unrestored_p(integer(), xai_fp_map(), any()) -> boolean().
xav_amir_cs_unrestored_p(F4, Fpm1, Soffs1) ->
    case (not ((F4 band 448) =:= 0)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xav_amir_nhr_dirty_p(Fpm1) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((not (Soffs1 =:= nil orelse Soffs1 =:= [])) orelse
                        ((al_len(Fpm1) > 0) andalso (not (al_map_get_or(Fpm1, 39, 0) =:= 0))))
            end
    end.

%% Shared trap-jump check for `jcc` (`op 5/6`) and `jmp` (`op 7/8`): verifies `rt_unwind_return` delivery,
%% declared `r12`/`r13` saves, the frame header word (xav-amir-fp-hdr-err) and `xav-amir-nhr-call-err` in a single
%% evaluation. Returns `""` on pass or why.
% local
% -spec xav_amir_trap_jmp_err(integer(), any(), xai_amir_st(), boolean(), xai_fp_map(), any(), string(), integer()) -> string().
xav_amir_trap_jmp_err(Op, Tgt, St, Framed, Fpm, RtTbls, FnName, Idx) ->
    case ((Tgt =:= "rt_unwind_return") andalso (not (xav_amir_deliver_err(St, 1) =:= ""))) of
        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ xav_amir_deliver_err(St, 1));
        false -> case (al_truthy(xav_trap_label_p(Tgt)) andalso al_truthy(xav_amir_nhr_unsaved_decl_p(Fpm))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: trap jump " ++ al_str(Tgt) ++ " before declared r12/r13 save");
            false -> case (al_truthy(xav_trap_label_p(Tgt)) andalso
                (not (xav_amir_fp_hdr_err(St, Op, Tgt, FnName, Idx) =:= ""))) of
                true -> xav_amir_fp_hdr_err(St, Op, Tgt, FnName, Idx);
                false -> case al_truthy(xav_trap_label_p(Tgt)) of
                    true -> xav_amir_nhr_call_err(Op, Tgt, Framed, Fpm, true, nil, RtTbls, FnName, Idx);
                    false -> ""
                end
            end
        end
    end.

%% Transfer for conditional tail jcc, ret (21), jmp (7/8) and jmp-r (60) R3 checks; every other instruction updates
%% the value kinds and raw slots (xav-amir-update-vkind). `wm-fl` packs wmask (0..15), is-jtbl-last (bit 16), mv-cmov-p (bit 17).
% local
% -spec xav_amir_step_ctl(list(), any(), integer(), integer(), integer(), xai_amir_st(), string(), integer(), xai_str_int_map(), xai_str_set(), any(), integer(), integer(), any(), integer(), integer(), integer(), xai_fp_map(), integer(), integer()) -> any().
xav_amir_step_ctl(Ins, PrevIns, PrevVk, PrevAux, PrevNfx, St, FnName, Idx, L2b, CodeLbls, RtTbls, WmFl, F4, Soffs1, Am1, B1, Aux1, Fpm1, Cd1, Sw) ->
    Op = al_car(Ins),
    Rsp = al_at(St, 0),
    Nslots = al_at(St, 1),
    Flags = al_at(St, 2),
    Amask = al_at(St, 3),
    Vk = al_at(St, 5),
    Rslots = al_at(St, 6),
    Aux = al_at(St, 8),
    Nfx = al_at(St, 9),
    Fpm = al_at(St, 10),
    Ubnds = al_at(St, 11),
    Um = al_at(St, 12),
    Framed = xav_flag_pm(Flags, 1),
    HasPushi = xav_flag_pm(Flags, 2),
    RbpSaved = xav_flag_pm(Flags, 4),
    Nhi = case (xav_hi(Flags) > Nslots) of
        true -> xav_hi(Flags);
        false -> Nslots
    end,
    Wmask = (WmFl band 65535),
    IsJtblLast = (not ((WmFl band 65536) =:= 0)),
    MvCmovP = (not ((WmFl band 131072) =:= 0)),
    JccTerr = case ((Op =:= 5) orelse (Op =:= 6)) of
        true -> xav_amir_trap_jmp_err(Op, xav_i2(Ins), St, Framed, Fpm, RtTbls, FnName, Idx);
        false -> ""
    end,
    case (not (JccTerr =:= "")) of
        true -> {values, nil, St, JccTerr};
        false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso
            (not maps:is_key(xav_lbl_key(xav_i2(Ins)), L2b)) andalso
            (not al_truthy(xav_trap_label_p(xav_i2(Ins)))) andalso
            ((not (Rsp =:= 0)) orelse
                al_truthy(Framed) orelse
                al_truthy(RbpSaved) orelse
                al_truthy(xav_amir_cs_unrestored_p(F4, Fpm1, Soffs1)) orelse
                ((al_len(Fpm) > 0) andalso al_pairp(al_map_get_or(Fpm, 35, nil))))) of
            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: conditional tail jcc to " ++ al_str(xav_i2(Ins)) ++ case (not (Rsp =:= 0)) of
    true -> (" with rsp=" ++ al_str(Rsp));
    false -> case (al_truthy(Framed) orelse al_truthy(RbpSaved)) of
        true -> " with unpopped frame";
        false -> case al_truthy(xav_amir_cs_unrestored_p(F4, Fpm1, Soffs1)) of
            true -> " with dirty callee-saved reg";
            false -> " with a catch record still installed"
        end
    end
end)};
            false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso
                (not maps:is_key(xav_lbl_key(xav_i2(Ins)), L2b)) andalso
                (not (xav_amir_call_prov_err(Op, xav_i2(Ins), St, RtTbls, FnName, Idx) =:= ""))) of
                true -> {values, nil, St, xav_amir_call_prov_err(Op, xav_i2(Ins), St, RtTbls, FnName, Idx)};
                false -> case (Op =:= 21) of
                    true -> case (not (Rsp =:= 0)) of
                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: ret with non-zero rsp=" ++ al_str(Rsp))};
                        false -> case (al_truthy(Framed) orelse al_truthy(RbpSaved)) of
                            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: ret with unpopped frame")};
                            false -> case al_truthy(xav_amir_cs_unrestored_p(F4, Fpm1, Soffs1)) of
                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: ret with unrestored callee-saved reg")};
                                false -> case ((al_len(Fpm) > 0) andalso al_pairp(al_map_get_or(Fpm, 35, nil))) of
                                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: ret with a catch record still installed")};
                                    false -> case (not (xav_amir_ret_prov_err(St, FnName, Idx) =:= "")) of
                                        true -> {values, nil, St, xav_amir_ret_prov_err(St, FnName, Idx)};
                                        false -> {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Rsp,
    Nslots,
    F4,
    Am1,
    B1,
    Vk,
    Rslots,
    Soffs1,
    Aux1,
    Nfx,
    Fpm1,
    Ubnds,
    Um,
    Cd1
), nil}
                                    end
                                end
                            end
                        end
                    end;
                    false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                        true -> Tgt = xav_i1(Ins),
                        JmpTerr = xav_amir_trap_jmp_err(Op, Tgt, St, Framed, Fpm, RtTbls, FnName, Idx),
                        case (not (JmpTerr =:= "")) of
                            true -> {values, nil, St, JmpTerr};
                            false -> case (Tgt =:= "rt_x64_wr_slow") of
                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow")};
                                false -> case ((al_len(Fpm) > 0) andalso al_truthy(xav_amir_llbl_reg_p(Fpm, xav_amir_tramp_target_reg(Tgt)))) of
                                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden indirect transfer through " ++ Tgt ++ " to local code label in " ++ xav_reg_name(xav_amir_tramp_target_reg(Tgt)))};
                                    false -> case maps:is_key(xav_lbl_key(Tgt), L2b) of
                                        true -> {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Rsp,
    Nslots,
    xav_flag_clr(F4, 512),
    Am1,
    B1,
    Vk,
    Rslots,
    Soffs1,
    Aux1,
    Nfx,
    Fpm1,
    Ubnds,
    Um,
    Cd1
), nil};
                                        false -> case al_truthy(xav_trap_label_p(Tgt)) of
                                            true -> case (not (xav_amir_call_prov_err(Op, Tgt, St, RtTbls, FnName, Idx) =:= "")) of
                                                true -> {values, nil, St, xav_amir_call_prov_err(Op, Tgt, St, RtTbls, FnName, Idx)};
                                                false ->
                                                    {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Rsp,
    Nslots,
    xav_flag_clr(F4, 512),
    Am1,
    B1,
    Vk,
    Rslots,
    Soffs1,
    Aux1,
    Nfx,
    Fpm1,
    Ubnds,
    Um,
    Cd1
), nil}
                                            end;
                                            false -> case (not (Rsp =:= 0)) of
                                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: tail jmp to " ++ al_str(Tgt) ++ " with rsp=" ++ al_str(Rsp))};
                                                false -> case (al_truthy(Framed) orelse al_truthy(RbpSaved)) of
                                                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: tail jmp to " ++ al_str(Tgt) ++ " with unpopped frame")};
                                                    false -> case al_truthy(xav_amir_cs_unrestored_p(F4, Fpm1, Soffs1)) of
                                                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: tail jmp to " ++ al_str(Tgt) ++ " with dirty callee-saved reg")};
                                                        false -> case ((al_len(Fpm) > 0) andalso al_pairp(al_map_get_or(Fpm, 35, nil))) of
                                                            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: tail jmp to " ++ al_str(Tgt) ++ " with a catch record still installed")};
                                                            false -> case (not (xav_amir_call_prov_err(Op, Tgt, St, RtTbls, FnName, Idx) =:= "")) of
                                                                true -> {values, nil, St, xav_amir_call_prov_err(Op, Tgt, St, RtTbls, FnName, Idx)};
                                                                false -> {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Rsp,
    Nslots,
    F4,
    Am1,
    B1,
    Vk,
    Rslots,
    Soffs1,
    Aux1,
    Nfx,
    Fpm1,
    Ubnds,
    Um,
    Cd1
), nil}
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end;
                        false -> case (Op =:= 60) of
                            true -> case al_truthy(IsJtblLast) of
                                true -> {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Rsp,
    Nslots,
    xav_flag_clr(F4, 512),
    Am1,
    B1,
    Vk,
    Rslots,
    Soffs1,
    Aux1,
    Nfx,
    Fpm1,
    Ubnds,
    Um,
    Cd1
), nil};
                                false -> case ((al_len(Fpm) > 0) andalso (not ((al_map_get_or(Fpm, 36, 0) band xav_bitm(xav_i1(Ins))) =:= 0))) of
                                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden indirect jmp-r to local code label")};
                                    false -> case (not (Rsp =:= 0)) of
                                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: indirect tail jmp-r with rsp=" ++ al_str(Rsp))};
                                        false -> case (al_truthy(Framed) orelse al_truthy(RbpSaved)) of
                                            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: indirect tail jmp-r with unpopped frame")};
                                            false -> case al_truthy(xav_amir_cs_unrestored_p(F4, Fpm1, Soffs1)) of
                                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: indirect tail jmp-r with dirty callee-saved reg")};
                                                false -> case ((al_len(Fpm) > 0) andalso al_pairp(al_map_get_or(Fpm, 35, nil))) of
                                                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: indirect tail jmp-r with a catch record still installed")};
                                                    false -> case (not (xav_amir_call_prov_err(Op, xav_i1(Ins), St, RtTbls, FnName, Idx) =:= "")) of
                                                        true -> {values, nil, St, xav_amir_call_prov_err(Op, xav_i1(Ins), St, RtTbls, FnName, Idx)};
                                                        false -> {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Rsp,
    Nslots,
    F4,
    Am1,
    B1,
    Vk,
    Rslots,
    Soffs1,
    Aux1,
    Nfx,
    Fpm1,
    Ubnds,
    Um,
    Cd1
), nil}
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end;
                            false -> case (not ((Wmask band 16) =:= 0)) of
                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": unauthorized write to rsp")};
                                false -> case al_truthy(MvCmovP) of
                                    true -> D = xav_i2(Ins),
                                    S = xav_i3(Ins),
                                    Nvk = xav_vk_set(Vk, D, 1),
                                    Nnfx = xav_nilm_put(
                                        xav_nfx_put(
                                            Nfx,
                                            D,
                                            case xav_nfx_p(Nfx, D) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    xav_nfx_p(Nfx, S)
                                            end
                                        ),
                                        D,
                                        case al_truthy(xav_nilm_p(Nfx, D)) of true -> xav_nilm_p(Nfx, S); false -> nil end
                                    ),
                                    Cf0 = xav_fpm_del_reg(Fpm1, D),
                                    Cf1 = case ((al_len(Fpm) > 0) andalso maps:is_key(S, Fpm)) of
                                        true -> al_put(Cf0, D, raw);
                                        false -> Cf0
                                    end,
                                    Cf2 = case ((al_len(Fpm) > 0) andalso maps:is_key(al_wrap((S + 16)), Fpm)) of
                                        true -> al_put(Cf1, al_wrap((D + 16)), raw);
                                        false -> Cf1
                                    end,
                                    Cm0 = xav_cd_dead(Cd1),
                                    Cm1 = (Cm0 band ((xav_bitm(D) bxor 65535) band 65535)),
                                    Cm2 = case ((xav_cd_dead(al_at(St, 13)) band xav_bitm(S)) =:= 0) of
                                        true -> Cm1;
                                        false -> (Cm1 bor xav_bitm(D))
                                    end,
                                    Ncd0 = case (Cm2 =:= Cm0) of
                                        true -> Cd1;
                                        false -> xav_cd_pack(Cm2, xav_cd_mv(Cd1), Cd1)
                                    end,
                                    Ncd = case al_truthy(xav_amir_adr_reg_p(S, Amask, Aux, Fpm, al_at(St, 13))) of
                                        true -> Ncd0;
                                        false -> xav_cd_clr_adr(Ncd0, xav_bitm(D))
                                    end,
                                    {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    Sw,
    L2b,
    CodeLbls,
    Rsp,
    Nslots,
    xav_flag_clr(F4, 512),
    Am1,
    B1,
    Nvk,
    Rslots,
    Soffs1,
    Aux1,
    Nnfx,
    Cf2,
    Ubnds,
    Um,
    Ncd
), nil};
                                    false -> {values, Nvk0, Nrslots, Nnfx0} = xav_amir_update_vkind(
                                        Ins,
                                        PrevIns,
                                        PrevVk,
                                        PrevAux,
                                        PrevNfx,
                                        Rsp,
                                        Framed,
                                        HasPushi,
                                        Nhi,
                                        Amask,
                                        Aux,
                                        Vk,
                                        Rslots,
                                        Nfx,
                                        CodeLbls,
                                        Fpm,
                                        al_at(St, 13)
                                    ),
                                    Nfl = xav_flag_clr(F4, 512),
                                    RawLd = case ((Op =:= 2) orelse
                                        (Op =:= 70) orelse
                                        (Op =:= 44) orelse
                                        (Op =:= 187) orelse
                                        (Op =:= 72) orelse
                                        (Op =:= 73) orelse
                                        (Op =:= 74)) of
                                        true ->
                                            xav_amir_raw_load_p(Ins, St, xav_flag_pm(F4, 1024), Aux1);
                                        false -> nil
                                    end,
                                    Ldst = case al_truthy(RawLd) of
                                        true -> xav_amir_load_dst(Ins);
                                        false -> -1
                                    end,
                                    Nvk_1 = case al_truthy(RawLd) of
                                        true -> xav_vk_set(Nvk0, Ldst, 2);
                                        false -> Nvk0
                                    end,
                                    Nnfx1 = xav_amir_step_nilm(Ins, St, Wmask, Nnfx0),
                                    Nnfx_1 = case al_truthy(RawLd) of
                                        true -> xav_nilm_put(xav_nfx_clr(Nnfx1, Ldst), Ldst, nil);
                                        false -> Nnfx1
                                    end,
                                    Ncd_1 = case al_truthy(RawLd) of
                                        true -> xav_cd_clr_ptr60(Cd1, xav_bitm(Ldst));
                                        false -> Cd1
                                    end,
                                    {values, true, xav_amir_mk_stf(
    Ins,
    PrevIns,
    St,
    (Sw band -17179869185),
    L2b,
    CodeLbls,
    Rsp,
    Nslots,
    Nfl,
    Am1,
    B1,
    Nvk_1,
    Nrslots,
    Soffs1,
    Aux1,
    Nnfx_1,
    Fpm1,
    Ubnds,
    Um,
    Ncd_1
), nil}
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Mark every GPR whose bit is set in `mask` tagged (`1`): on a fixnum-guard edge those registers are proven to hold a
%% value with its low 3 bits clear, i.e. a valid fixnum, whatever raw producer (imul by an odd constant, add of a raw
%% operand) last wrote them, so R1 may root them and arithmetic on two of them stays tagged.
% -spec xav_vk_fx_mask_loop(integer(), integer(), integer()) -> integer().
xav_vk_fx_mask_loop(Vk, Mask, R) ->
    case (R >= 16) of
        true -> Vk;
        false ->
            xav_vk_fx_mask_loop(
                case ((Mask band xav_bit(R)) =:= 0) of
                    true -> Vk;
                    false -> xav_vk_set(Vk, R, 1)
                end,
                Mask,
                al_wrap((R + 1))
            )
    end.

%% Drop from a fixnum-guard mask the registers R2-03 keeps raw even when their low bits are clear: rsp, rbp, unborrowed
%% r12/r13 (`xav-amir-fixed-adr-mask`), frame- and TC-derived copies (`fpm`, field 10), allocation-pointer copies
%% (`amask`, field 3), untagged heap-object pointers (`aux >> 32`, field 8), local code labels or exact label addresses
%% (fpm keys 36, 37), and extra address-provenance registers (`cd.adr`, slot 13 bits 21..36) of state `st`.
% -spec xav_fx_vk_mask(integer(), xai_amir_st()) -> integer().
xav_fx_vk_mask(Mask, St) ->
    Fpm = al_at(St, 10),
    Deny = (xav_amir_fixed_adr_mask(Fpm) bor ((al_at(St, 3) band 65535) bor (((al_at(St, 8) bsr 32) band 65535) bor (xav_cd_adr(al_at(St, 13)) bor case al_truthy(xav_fpm_bare_p(Fpm)) of
    true -> 0;
    false -> (al_map_get_or(Fpm, 36, 0) bor al_map_get_or(Fpm, 37, 0))
end)))),
    xav_fx_vk_mask_loop((Mask band (Deny bxor 65535)), Fpm, 0).

%% Clear the bits of `mask` whose register has a frame-pointer or thread-context provenance entry in `fpm`.
% -spec xav_fx_vk_mask_loop(integer(), xai_fp_map(), integer()) -> integer().
xav_fx_vk_mask_loop(Mask, Fpm, R) ->
    case ((R >= 16) orelse al_truthy(xav_fpm_bare_p(Fpm))) of
        true -> Mask;
        false -> case ((not ((Mask band xav_bitm(R)) =:= 0)) andalso
            (maps:is_key(R, Fpm) orelse maps:is_key(al_wrap((R + 16)), Fpm))) of
            true -> xav_fx_vk_mask_loop((Mask bxor xav_bitm(R)), Fpm, al_wrap((R + 1)));
            false -> xav_fx_vk_mask_loop(Mask, Fpm, al_wrap((R + 1)))
        end
    end.

%% Set the value-kind of every GPR whose bit is set in `mask` to raw (`2`) after a call or exception clobber.
% -spec xav_vk_clobber_mask_loop(integer(), integer(), integer()) -> integer().
xav_vk_clobber_mask_loop(Vk, Mask, R) ->
    case ((Mask =:= 0) orelse (R >= 16)) of
        true -> Vk;
        false -> case ((Mask band 1) =:= 0) of
            true -> xav_vk_clobber_mask_loop(Vk, (Mask bsr 1), al_wrap((R + 1)));
            false -> xav_vk_clobber_mask_loop(xav_vk_set(Vk, R, 2), (Mask bsr 1), al_wrap((R + 1)))
        end
    end.

%% Return true when `ins` is a multi-value nil-clamping `cmovle` right after `cmp r11, k`
%% with proven `gs:[224] == rsp`, `r11 == gs:[216]`, and a tagged fallback operand `src`.
% -spec xav_amir_mv_cmov_ok_p(any(), list(), boolean(), integer()) -> boolean().
xav_amir_mv_cmov_ok_p(PrevIns, Ins, MvCntOk, Vk) ->
    case al_truthy(MvCntOk) of
        true ->
            case (not (PrevIns =:= nil orelse PrevIns =:= [])) of
                true ->
                    case (al_car(PrevIns) =:= 10) of
                        true ->
                            case (al_nth(1, PrevIns) =:= 11) of
                                true ->
                                    case (al_car(Ins) =:= 76) of
                                        true ->
                                            case (al_nth(1, Ins) =:= "le") of
                                                true ->
                                                    case (xav_vk_get(Vk, al_nth(3, Ins)) =:= 1) of
                                                        true ->
                                                            begin
                                                                K = al_nth(2, PrevIns),
                                                                D = al_nth(2, Ins),
                                                                (((K =:= 1) andalso (D =:= 2)) orelse
                                                                    ((K =:= 2) andalso (D =:= 1)) orelse
                                                                    ((K =:= 3) andalso (D =:= 8)))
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

%% Return true when basic block `[s, e)` ends with `(70 r 224) (22 r 4) (5|6 "ne" lbl)` (`lbl != fall-blk`),
%% proving `gs:[224] == rsp` (multi-value return active for this frame) on the fallthrough edge.
% -spec xav_amir_fallthrough_mv_marker_p(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer()) -> boolean().
xav_amir_fallthrough_mv_marker_p(Imap, S, E, L2b, FallBlk) ->
    case (al_wrap((E - S)) >= 3) of
        true ->
            begin
                I2 = al_at(Imap, al_wrap((E - 3))),
                I1 = al_at(Imap, al_wrap((E - 2))),
                I0 = al_at(Imap, al_wrap((E - 1))),
                case (al_car(I2) =:= 70) of
                    true ->
                        case (al_nth(2, I2) =:= 224) of
                            true ->
                                case (al_car(I1) =:= 22) of
                                    true ->
                                        case (al_nth(1, I1) =:= al_nth(1, I2)) of
                                            true ->
                                                case (al_nth(2, I1) =:= 4) of
                                                    true ->
                                                        case ((al_car(I0) =:= 5) orelse (al_car(I0) =:= 6)) of
                                                            true ->
                                                                case (al_nth(1, I0) =:= "ne") of
                                                                    true ->
                                                                        begin
                                                                            Tgt = al_nth(2, I0),
                                                                            case xav_trap_label_p(Tgt) of
                                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                _ ->
                                                                                    begin
                                                                                        Tk = xav_lbl_key(Tgt),
                                                                                        (maps:is_key(Tk, L2b) andalso (not (maps:get(Tk, L2b, nil) =:= FallBlk)))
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
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Return true when basic block `[s, e)` ends with `(70 9 208) (10 9 0) (5 "e" "rt_unwind_return")`,
%% proving `r9` holds a valid non-null catch-frame pointer on the fallthrough edge.
% -spec xav_amir_fallthrough_catch_ptr_p(xai_inst_vec(), integer(), integer()) -> boolean().
xav_amir_fallthrough_catch_ptr_p(Imap, S, E) ->
    ((al_wrap((E - S)) >= 3) andalso
        (al_at(Imap, al_wrap((E - 3))) =:= [70, 9, 208]) andalso
        (al_at(Imap, al_wrap((E - 2))) =:= [10, 9, 0]) andalso
        (al_at(Imap, al_wrap((E - 1))) =:= [5, "e", "rt_unwind_return"])).

%% Return true when `imap[idx..end-1]` matches the exact 20-instruction multi-value `h.catch-ret` arena-unwind block
%% that saves MV regs, aligns `rsp`, calls no-GC `rt_arena_unwind_to`, and restores `rsp` and the saved MV regs.
% -spec xav_amir_catch_arena_unwind_p(xai_inst_vec(), integer(), integer()) -> boolean().
xav_amir_catch_arena_unwind_p(Imap, Idx, End) ->
    ((al_wrap((Idx + 20)) =:= End) andalso
        (al_at(Imap, Idx) =:= [18, 7]) andalso
        (al_at(Imap, al_wrap((Idx + 1))) =:= [18, 2]) andalso
        (al_at(Imap, al_wrap((Idx + 2))) =:= [18, 1]) andalso
        (al_at(Imap, al_wrap((Idx + 3))) =:= [18, 8]) andalso
        (al_at(Imap, al_wrap((Idx + 4))) =:= [18, 9]) andalso
        (al_at(Imap, al_wrap((Idx + 5))) =:= [1, 10, 4]) andalso
        (al_at(Imap, al_wrap((Idx + 6))) =:= [31, 4, -16]) andalso
        (al_at(Imap, al_wrap((Idx + 7))) =:= [18, 10]) andalso
        (al_at(Imap, al_wrap((Idx + 8))) =:= [12, 4, 8]) andalso
        (al_at(Imap, al_wrap((Idx + 9))) =:= [2, 7, 9, 8]) andalso
        (al_at(Imap, al_wrap((Idx + 10))) =:= [1, 6, 9]) andalso
        (al_at(Imap, al_wrap((Idx + 11))) =:= [9, "rt_arena_unwind_to"]) andalso
        (al_at(Imap, al_wrap((Idx + 12))) =:= [11, 4, 8]) andalso
        (al_at(Imap, al_wrap((Idx + 13))) =:= [19, 10]) andalso
        (al_at(Imap, al_wrap((Idx + 14))) =:= [1, 4, 10]) andalso
        (al_at(Imap, al_wrap((Idx + 15))) =:= [19, 9]) andalso
        (al_at(Imap, al_wrap((Idx + 16))) =:= [19, 8]) andalso
        (al_at(Imap, al_wrap((Idx + 17))) =:= [19, 1]) andalso
        (al_at(Imap, al_wrap((Idx + 18))) =:= [19, 2]) andalso
        (al_at(Imap, al_wrap((Idx + 19))) =:= [19, 7])).

%% Return true when `imap[idx..end-1]` is the exact 11-instruction multi-value `h.catch-ret` unwind tail
%% publishing MV count/marker, popping the catch frame, restoring handler `rbp`/`rsp` from `[r9+8]`/`[r9+16]`, and jumping to `[r9+24]`.
% -spec xav_amir_catch_ret_tail_p(xai_inst_vec(), integer(), integer()) -> boolean().
xav_amir_catch_ret_tail_p(Imap, Idx, End) ->
    case (al_wrap((Idx + 11)) =:= End) of
        true ->
            case al_truthy(begin
                I0 = al_at(Imap, Idx),
                ((is_list(I0) andalso I0 =/= []) andalso
                    (xav_list_len(I0) =:= 3) andalso
                    (al_car(I0) =:= 4) andalso
                    (al_nth(1, I0) =:= 11) andalso
                    is_number(al_nth(2, I0)) andalso
                    (not is_float(al_nth(2, I0))) andalso
                    (al_nth(2, I0) >= 2) andalso
                    (al_nth(2, I0) =< 8))
            end) of
                true ->
                    ((al_at(Imap, al_wrap((Idx + 1))) =:= [71, 216, 11]) andalso
                        (al_at(Imap, al_wrap((Idx + 2))) =:= [2, 10, 9, 16]) andalso
                        (al_at(Imap, al_wrap((Idx + 3))) =:= [71, 224, 10]) andalso
                        (al_at(Imap, al_wrap((Idx + 4))) =:= [2, 10, 9, 0]) andalso
                        (al_at(Imap, al_wrap((Idx + 5))) =:= [71, 208, 10]) andalso
                        (al_at(Imap, al_wrap((Idx + 6))) =:= [2, 5, 9, 8]) andalso
                        (al_at(Imap, al_wrap((Idx + 7))) =:= [2, 4, 9, 16]) andalso
                        (al_at(Imap, al_wrap((Idx + 8))) =:= [2, 11, 9, 24]) andalso
                        (al_at(Imap, al_wrap((Idx + 9))) =:= [1, 0, 7]) andalso
                        (al_at(Imap, al_wrap((Idx + 10))) =:= [60, 11]));
                false -> nil
            end;
        false -> nil
    end.

%% Delete the `'fx` entries among keys `ks` of overflow map `ov`.
% -spec xav_rslots_drop_fx_loop(xai_int_list(), xai_rslots_ov()) -> xai_rslots_ov().
xav_rslots_drop_fx_loop(Ks, Ov) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ov;
        false -> case (maps:get(al_car(Ks), Ov, nil) =:= fx) of
            true -> xav_rslots_drop_fx_loop(al_cdr(Ks), maps:remove(al_car(Ks), Ov));
            false -> xav_rslots_drop_fx_loop(al_cdr(Ks), Ov)
        end
    end.

%% Raw-slot map without its `'fx` proofs (they become clean, i.e. tagged), for the registration edge of a handler.
% -spec xav_rslots_drop_fx(xai_rslots_map()) -> xai_rslots_map().
xav_rslots_drop_fx(Rslots) ->
    case (Rslots =:= 0) of
        true -> 0;
        false -> case is_number(Rslots) of
            true -> xav_rs_word_drop_fx(Rslots, Rslots, 0);
            false -> W0 = al_car(Rslots),
            W1 = al_car(al_cdr(Rslots)),
            Ov = al_cdr(al_cdr(Rslots)),
            Nw0 = xav_rs_word_drop_fx(W0, W0, 0),
            Nw1 = xav_rs_word_drop_fx(W1, W1, 0),
            Nov = case (al_len(Ov) =:= 0) of
                true -> Ov;
                false -> xav_rslots_drop_fx_loop(maps:keys(Ov), Ov)
            end,
            case ((Nw1 =:= 0) andalso (al_len(Nov) =:= 0)) of
                true -> Nw0;
                false -> [Nw0 | al_cons(Nw1, Nov)]
            end
        end
    end.

%% Lea-rip entry `(r L rsp)` of register `r` in `lrip`: `r` still holds label L's raw address from an earlier same-block
%% `lea-rip` executed at entry_rsp-relative `rsp`, or nil.
% -spec xav_amir_lrip_ent(list(), integer()) -> any().
xav_amir_lrip_ent(Lrip, R) ->
    case (Lrip =:= nil orelse Lrip =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Lrip)) =:= R) of
            true -> al_car(Lrip);
            false -> xav_amir_lrip_ent(al_cdr(Lrip), R)
        end
    end.

%% Keep the lea-rip provenance entries whose register is outside the write mask `wm`.
% -spec xav_amir_lrip_kill(list(), integer(), list()) -> list().
xav_amir_lrip_kill(Lrip, Wm, Acc) ->
    case (Lrip =:= nil orelse Lrip =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((Wm band xav_bit(al_car(al_car(Lrip)))) =:= 0) of
            true -> xav_amir_lrip_kill(al_cdr(Lrip), Wm, al_cons(al_car(Lrip), Acc));
            false -> xav_amir_lrip_kill(al_cdr(Lrip), Wm, Acc)
        end
    end.

%% Advance same-block lea-rip provenance across `ins`, executed at entry_rsp-relative `rsp`: drop every register `ins`
%% may write (fail-closed superset, all registers on calls and unknown ops), then record `(15 r L)` as `(r L rsp)`: `r`
%% holds label L's raw address (a named label or a numbered local code label), materialized where rsp was `rsp`.
% -spec xav_amir_lrip_step(list(), list(), integer()) -> list().
xav_amir_lrip_step(Ins, Lrip, Rsp) ->
    Wm = xav_gpr_write_superset(Ins),
    Kept = case ((Lrip =:= nil orelse Lrip =:= []) orelse (Wm =:= 0)) of
        true -> Lrip;
        false -> xav_amir_lrip_kill(Lrip, Wm, nil)
    end,
    case ((al_car(Ins) =:= 15) andalso
        is_number(al_nth(1, Ins)) andalso
        (is_list(al_nth(2, Ins)) orelse is_number(al_nth(2, Ins)))) of
        true -> al_cons([al_nth(1, Ins), al_nth(2, Ins), Rsp], Kept);
        false -> Kept
    end.

%% Previous instruction handed to the static-object tagging rules and the catch-record handler check: when `ins` tags
%% (lea-rm 14 / add-ri 11) or stores (mov-mr 3) a register that still holds a lea-rip raw address from earlier in the
%% block (a scheduler or the Rule-5d move commute may slot independent instructions in between), the synthetic adjacent
%% `(15 r L rsp)`, whose 4th element is the rsp at that lea-rip (the rsp of the catch edge it emitted); otherwise the
%% real previous instruction.
% -spec xav_amir_lrip_prev(list(), any(), list()) -> any().
xav_amir_lrip_prev(Ins, PrevIns, Lrip) ->
    case (Lrip =:= nil orelse Lrip =:= []) of
        true -> PrevIns;
        false ->
            Op = al_car(Ins),
            R = case (Op =:= 14) of
                true -> al_nth(2, Ins);
                false -> case (Op =:= 11) of
                    true -> al_nth(1, Ins);
                    false -> case (Op =:= 3) of
                        true -> al_nth(3, Ins);
                        false -> -1
                    end
                end
            end,
            Ent = case (R < 0) of
                true -> nil;
                false -> xav_amir_lrip_ent(Lrip, R)
            end,
            case (Ent =:= nil orelse Ent =:= []) of
                true -> PrevIns;
                false -> [15, R, al_nth(1, Ent), al_nth(2, Ent)]
            end
    end.

%% Advance `idx` past any leading `(0 lbl)` label pseudo-instructions inside `[idx, end)`.
% local
% -spec xav_amir_skip_lbls(xai_inst_vec(), integer(), integer()) -> integer().
xav_amir_skip_lbls(Imap, Idx, End) ->
    case ((Idx < End) andalso (al_car(al_at(Imap, Idx)) =:= 0)) of
        true -> xav_amir_skip_lbls(Imap, al_wrap((Idx + 1)), End);
        false -> Idx
    end.

%% True when flag-only `cmp`/`test` `ins` (op 10, 13, 22 or 28) reads r12 or r13 in a mir-nhr function. It must then
%% step through xav-amir-nhr-read-err: a chain of such compares and branches rebuilds all 64 bits of a caller's unsaved
%% heap register in an untainted register.
% local
% -spec xav_amir_nhr_flag_read_p(list(), integer(), any(), string()) -> boolean().
xav_amir_nhr_flag_read_p(Ins, Op, RtTbls, FnName) ->
    case al_truthy(begin
        A = xav_i1(Ins),
        case (A =:= 12) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case (A =:= 13) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case ((Op =:= 22) orelse (Op =:= 28)) of
                            true ->
                                begin
                                    B = xav_i2(Ins),
                                    ((B =:= 12) orelse (B =:= 13))
                                end;
                            false -> nil
                        end
                end
        end
    end) of
        true ->
            xav_rt_in_nhr_p(RtTbls, FnName);
        false -> nil
    end.

%% Abstractly execute all MIR instructions in basic block `[idx, end)`, also emitting the catch edges of its throw points
%% into the handler of the innermost catch record this function installed (xav-amir-throw-edge).
%% `next-tail-k` is the MV count (`2..8`) of the block's sole fallthrough `xav-amir-catch-ret-tail-p` successor (or `0`
%% when the successor is not an immediate catch-ret unwind tail, rejecting non-tail `xav-amir-catch-arena-unwind-p`).
%% `lrip` tracks registers still holding a same-block lea-rip address (see xav-amir-lrip-step); it starts empty per block.
%% `jinfo` is `nil` or `(list load-idx tlbl span)` for verified jump-table blocks (enforcing `0 <= idx < span` pre-step).
%% `need` bit 0 enables separate `(ubnds, um)` tracking only in functions that contain jump-table, staged-array or
%% multi-value count sites, bit 1 the closure CFI words only in functions with a CFI sink (xav-amir-verify-fn), bit 2
%% (an r10 reader) the guarded-closure check on every edge back into the entry block (xav-amir-entry-edges-ok-p);
%% `jspan-map` bounds every other jump-table load (xav-amir-pre-step-err).
% -spec xav_amir_exec_blk(integer(), integer(), xai_inst_vec(), xai_amir_st(), string(), any(), boolean(), any(), integer(), xai_str_int_map(), any(), xai_str_set(), xai_edge_list(), any(), integer(), integer(), integer(), list(), integer(), xai_str_int_map()) -> any().
xav_amir_exec_blk(Idx, End, Imap, St, FnName, MetaNgc, IsJtbl, Jinfo, NextTailK, L2b, RtTbls, CodeLbls, CatchEdges, PrevIns, PrevVk, PrevAux, PrevNfx, Lrip, Need, JspanMap) ->
    case (Idx >= End) of
        true -> {values, true, St, CatchEdges, nil};
        false -> case (al_truthy(xav_flag_pm(al_at(St, 2), 2048)) andalso
            (al_wrap((Idx + 20)) =:= End) andalso
            al_truthy(xav_amir_catch_arena_unwind_p(Imap, Idx, End)) andalso
            al_truthy(begin
                Rsp = al_at(St, 0),
                Fl = al_at(St, 2),
                Soffs = al_at(St, 7),
                case al_truthy(xav_flag_pm(Fl, 1)) of
                    true ->
                        case al_truthy(xav_flag_pm(Fl, 2)) of
                            true ->
                                ((not al_truthy(xav_flag_pm(Fl, 512))) andalso
                                    (Rsp =< -16) andalso
                                    ((Rsp band 7) =:= 0) andalso
                                    (not al_truthy(xav_amir_soffs_overlap_p(Soffs, al_wrap((Rsp - 32)), al_wrap((Rsp + 8))))));
                            false -> nil
                        end;
                    false -> nil
                end
            end)) of
            true -> case ((al_len(al_at(St, 10)) > 0) andalso
                (maps:is_key(38, al_at(St, 10)) orelse (not (al_map_get_or(al_at(St, 10), 39, 0) =:= 0)))) of
                true -> {values, nil, St, CatchEdges, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: h.catch-ret arena-unwind while r12/r13 borrowed")};
                false -> case (NextTailK =< 0) of
                    true -> {values, nil, St, CatchEdges, (FnName ++ "@" ++ al_str(Idx) ++ ": h.catch-ret arena-unwind block must fall through directly to a catch-ret unwind tail")};
                    false -> Derr = xav_amir_deliver_err(St, NextTailK),
                    Fpm = al_at(St, 10),
                    F0 = xav_fpm_call_clobber(Fpm, 2049, 0),
                    F1 = xav_fpm_del_mask(F0, 1088),
                    F2 = case maps:is_key(9, Fpm) of
                        true -> al_put(F1, 6, maps:get(9, Fpm, nil));
                        false -> F1
                    end,
                    F3 = case maps:is_key(25, Fpm) of
                        true -> al_put(F2, 22, maps:get(25, Fpm, nil));
                        false -> F2
                    end,
                    F4 = al_put(F3, 10, xav_fpm_add_off(al_at(St, 0), -40)),
                    {values, Nub, Num} = case (al_at(St, 12) =:= 0) of
                        true -> {values, al_at(St, 11), 0};
                        false -> xav_ubnd_del_mask(al_at(St, 11), al_at(St, 12), 4039)
                    end,
                    Nst = xav_amir_mk_st(
                        al_at(St, 0),
                        al_at(St, 1),
                        xav_flag_clr(al_at(St, 2), 29184),
                        ((al_at(St, 3) band 53256) bor 4096),
                        (al_at(St, 4) band 53256),
                        xav_vk_clobber_mask_loop(al_at(St, 5), 3137, 0),
                        al_at(St, 6),
                        al_at(St, 7),
                        xav_amir_pack_aux(0, ((al_at(St, 8) bsr 16) band 49160), 0),
                        (al_at(St, 9) band 62398),
                        xav_fpm_catch_changed(F4),
                        Nub,
                        Num,
                        xav_cd_clr_ptr60(al_at(St, 13), 3137)
                    ),
                    Nstc = xav_amir_st_cfi(
                        Nst,
                        ((al_at(St, 14) band (17347372908544 bxor -1)) bor 205589569),
                        ((al_at(St, 15) band 4294967295) band (264703943 bxor -1)),
                        al_at(St, 16)
                    ),
                    case (Derr =:= "") of
                        true -> {values, true, Nstc, CatchEdges, nil};
                        false -> {values, nil, St, CatchEdges, (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ Derr)}
                    end
                end
            end;
            false -> case (al_truthy(xav_flag_pm(al_at(St, 2), 2048)) andalso
                (al_wrap((Idx + 11)) =:= End) andalso
                al_truthy(xav_amir_catch_ret_tail_p(Imap, Idx, End)) andalso
                al_truthy(begin
                    Rsp_1 = al_at(St, 0),
                    Fl_1 = al_at(St, 2),
                    case al_truthy(xav_flag_pm(Fl_1, 1)) of
                        true ->
                            case al_truthy(xav_flag_pm(Fl_1, 2)) of
                                true ->
                                    ((not al_truthy(xav_flag_pm(Fl_1, 512))) andalso (Rsp_1 =< 0) andalso ((Rsp_1 band 7) =:= 0));
                                false -> nil
                            end;
                        false -> nil
                    end
                end)) of
                true -> Derr_1 = xav_amir_deliver_err(St, xav_i2(al_at(Imap, Idx))),
                case ((al_len(al_at(St, 10)) > 0) andalso
                    (maps:is_key(38, al_at(St, 10)) orelse (not (al_map_get_or(al_at(St, 10), 39, 0) =:= 0)))) of
                    true -> {values, nil, St, CatchEdges, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: h.catch-ret unwind tail while r12/r13 borrowed")};
                    false -> case (not (Derr_1 =:= "")) of
                        true -> {values, nil, St, CatchEdges, (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ Derr_1)};
                        false -> {values, Tok, Tedges, Terr} = xav_amir_throw_edge(al_at(Imap, Idx), St, St, true, L2b, FnName, Idx, CatchEdges),
                        case (Tok =:= nil orelse Tok =:= []) of
                            true -> {values, nil, St, CatchEdges, Terr};
                            false -> {values, true, St, Tedges, nil}
                        end
                    end
                end;
                false -> Ins = al_at(Imap, Idx),
                Op = al_car(Ins),
                CurVk = al_at(St, 5),
                CurAux = al_at(St, 8),
                CurNfx = al_at(St, 9),
                case ((not al_truthy(xav_flag_pm(al_at(St, 2), 512))) andalso
                    ((al_at(St, 13) band 144115188075855872) =:= 0) andalso
                    ((Op =:= 0) orelse
                        (Op =:= 75) orelse
                        (Op =:= 191) orelse
                        (Op =:= 267) orelse
                        (((Op =:= 10) orelse (Op =:= 13) orelse (Op =:= 22) orelse (Op =:= 28)) andalso
                            (not al_truthy(xav_amir_nhr_flag_read_p(Ins, Op, RtTbls, FnName)))) orelse
                        (((Op =:= 5) orelse (Op =:= 6)) andalso maps:is_key(xav_lbl_key(xav_i2(Ins)), L2b)) orelse
                        (((Op =:= 7) orelse (Op =:= 8)) andalso maps:is_key(xav_lbl_key(xav_i1(Ins)), L2b)))) of
                    true ->
                        xav_amir_exec_blk(
                            al_wrap((Idx + 1)),
                            End,
                            Imap,
                            St,
                            FnName,
                            MetaNgc,
                            IsJtbl,
                            Jinfo,
                            NextTailK,
                            L2b,
                            RtTbls,
                            CodeLbls,
                            CatchEdges,
                            Ins,
                            CurVk,
                            CurAux,
                            CurNfx,
                            Lrip,
                            Need,
                            JspanMap
                        );
                    false ->
                        IsLast = (Idx =:= al_wrap((End - 1))),
                        Pins = case (Lrip =:= nil orelse Lrip =:= []) of
                            true -> PrevIns;
                            false -> xav_amir_lrip_prev(Ins, PrevIns, Lrip)
                        end,
                        CfiP = (not ((Need band 2) =:= 0)),
                        Jberr = case ((is_list(Jinfo) andalso Jinfo =/= []) andalso (Idx =:= al_car(Jinfo))) of
                            true -> xav_amir_jtbl_bounds_err(Ins, St, xav_i1(Jinfo), xav_i2(Jinfo), FnName, Idx);
                            false -> xav_amir_pre_step_err(Ins, Op, St, Imap, Lrip, JspanMap, RtTbls, FnName, Idx, CfiP)
                        end,
                        case (not (Jberr =:= "")) of
                            true -> {values, nil, St, CatchEdges, Jberr};
                            false ->
                                {values, Ok, Nst_1, Err} = xav_amir_step_inst(
                                    Ins,
                                    Pins,
                                    PrevVk,
                                    PrevAux,
                                    PrevNfx,
                                    St,
                                    FnName,
                                    Idx,
                                    MetaNgc,
                                    case al_truthy(IsLast) of true -> IsJtbl; false -> nil end,
                                    L2b,
                                    RtTbls,
                                    CodeLbls,
                                    Need
                                ),
                                case ((Ok =:= nil orelse Ok =:= []) orelse
                                    (not (xav_amir_post_step_err(
                                        Ins,
                                        Op,
                                        St,
                                        Imap,
                                        FnName,
                                        Idx,
                                        CfiP,
                                        case al_truthy(IsLast) of true -> IsJtbl; false -> nil end,
                                        Need,
                                        RtTbls
                                    ) =:= ""))) of
                                    true ->
                                        {values, nil, St, CatchEdges, case (Ok =:= nil orelse Ok =:= []) of
    true -> Err;
    false ->
        xav_amir_post_step_err(
            Ins,
            Op,
            St,
            Imap,
            FnName,
            Idx,
            CfiP,
            case al_truthy(IsLast) of true -> IsJtbl; false -> nil end,
            Need,
            RtTbls
        )
end};
                                    false ->
                                        {values, Tok_1, Ce1, Terr_1} = case al_truthy(xav_fpm_bare_p(al_at(St, 10))) of
                                            true -> {values, true, CatchEdges, ""};
                                            false -> xav_amir_throw_edge(Ins, St, Nst_1, nil, L2b, FnName, Idx, CatchEdges)
                                        end,
                                        case (Tok_1 =:= nil orelse Tok_1 =:= []) of
                                            true -> {values, nil, St, CatchEdges, Terr_1};
                                            false ->
                                                Ce2 = case ((Op =:= 15) andalso
                                                    maps:is_key(xav_lbl_key(xav_i2(Ins)), L2b) andalso
                                                    (maps:get(xav_lbl_key(xav_i2(Ins)), L2b, nil) > 0)) of
                                                    true ->
                                                        al_cons(al_cons(maps:get(xav_lbl_key(xav_i2(Ins)), L2b, nil), xav_amir_handler_st(
    xav_amir_st_cfi_of(
        xav_amir_mk_st(
            al_at(Nst_1, 0),
            al_at(Nst_1, 1),
            al_at(Nst_1, 2),
            al_at(Nst_1, 3),
            al_at(Nst_1, 4),
            al_at(Nst_1, 5),
            xav_rslots_drop_fx(al_at(Nst_1, 6)),
            al_at(Nst_1, 7),
            al_at(Nst_1, 8),
            al_at(Nst_1, 9),
            al_at(Nst_1, 10),
            al_at(Nst_1, 11),
            al_at(Nst_1, 12),
            al_at(Nst_1, 13)
        ),
        Nst_1
    ),
    al_at(St, 0),
    case (al_len(al_at(St, 10)) =:= 0) of
        true -> nil;
        false -> al_map_get_or(al_at(St, 10), 35, nil)
    end
)), Ce1);
                                                    false -> Ce1
                                                end,
                                                Nlrip = case ((Lrip =:= nil orelse Lrip =:= []) andalso (not (Op =:= 15))) of
                                                    true -> nil;
                                                    false -> xav_amir_lrip_step(Ins, Lrip, al_at(St, 0))
                                                end,
                                                xav_amir_exec_blk(
                                                    al_wrap((Idx + 1)),
                                                    End,
                                                    Imap,
                                                    Nst_1,
                                                    FnName,
                                                    MetaNgc,
                                                    IsJtbl,
                                                    Jinfo,
                                                    NextTailK,
                                                    L2b,
                                                    RtTbls,
                                                    CodeLbls,
                                                    Ce2,
                                                    Ins,
                                                    CurVk,
                                                    CurAux,
                                                    CurNfx,
                                                    Nlrip,
                                                    Need,
                                                    JspanMap
                                                )
                                        end
                                end
                        end
                end
            end
        end
    end.

%% Check of `ins` at `idx` (state `st` before it) once xav-amir-step-inst accepted it: the closure CFI sink check when
%% `cfi-p` (`jtl`: the jump-table dispatch of the block), then, unless `need` bit 3 asks for the run without it
%% (xav-amir-wl-run), the stack read guard xav-amir-stack-read-err (`rt-tbls` for the Tier-2 window). "" or why.
% local
% -spec xav_amir_post_step_err(list(), integer(), xai_amir_st(), xai_inst_vec(), string(), integer(), boolean(), boolean(), integer(), any()) -> string().
xav_amir_post_step_err(Ins, Op, St, Imap, FnName, Idx, CfiP, Jtl, Need, RtTbls) ->
    Ce = case al_truthy(CfiP) of
        true -> xav_amir_cfi_sink_err(Ins, St, Jtl);
        false -> ""
    end,
    case (not (Ce =:= "")) of
        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ Ce);
        false -> case (not ((Need band 8) =:= 0)) of
            true -> "";
            false -> Se = xav_amir_stack_read_err(Ins, Op, St, Imap, Idx, RtTbls, FnName),
            case (not (Se =:= "")) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ Se);
                false -> xav_amir_transfer_adr_err(Ins, Op, St, Imap, Jtl, RtTbls, FnName, Idx)
            end
        end
    end.

%% True when register r still holds a same-block `lea-rip` of a jump table (an `xjtbl_` label).
% local
% -spec xav_amir_jtbl_lrip_p(list(), integer()) -> boolean().
xav_amir_jtbl_lrip_p(Lrip, R) ->
    Ent = xav_amir_lrip_ent(Lrip, R),
    case (is_list(Ent) andalso Ent =/= []) of
        true ->
            case is_list(al_nth(1, Ent)) of
                true ->
                    xav_amir_user_ns_p(al_nth(1, Ent), "xjtbl_");
                false -> nil
            end;
        false -> nil
    end.

%% Pre-step checks of `ins` outside a verified jump-table dispatch load: any other `(44 dst base idx)` load whose base
%% still holds a same-block `lea-rip` of a jump table must index inside that table's span, a rt_tail_guard
%% transfer may forward no call-clobbered dead register its tail callee reads (xav-amir-tg-clob-err), a closure body
%% is entered only through its own closure or a self transfer keeping its entry r10 (xav-amir-cfi-env-err), rt_alloc_clo
%% allocates at least the captured slots its closure body reads (xav-amir-alloc-clo-err), and a decremented fuel store
%% has the exact fuel tick shape (xav-amir-fuel-tick-err; a forged value is refused by xav-amir-cfi-sink-err). "" or why.
%% Without `cfi-p` (a function with no CFI sink, xav-amir-verify-fn) neither closure check can fire: every transfer to
%% rt_alloc_clo is a static CFI sink (xav-inst-needs-cfi-p).
% local
% -spec xav_amir_pre_step_err(list(), integer(), xai_amir_st(), xai_inst_vec(), list(), xai_str_int_map(), any(), string(), integer(), boolean()) -> string().
xav_amir_pre_step_err(Ins, Op, St, Imap, Lrip, JspanMap, RtTbls, FnName, Idx, CfiP) ->
    case ((Op =:= 44) andalso (not (Lrip =:= nil orelse Lrip =:= []))) of
        true -> Ent = xav_amir_lrip_ent(Lrip, xav_i2(Ins)),
        case ((is_list(Ent) andalso Ent =/= []) andalso
            is_list(al_nth(1, Ent)) andalso
            al_truthy(xav_amir_user_ns_p(al_nth(1, Ent), "xjtbl_"))) of
            true ->
                Tlbl = al_nth(1, Ent),
                case maps:is_key(Tlbl, JspanMap) of
                    true -> xav_amir_jtbl_bounds_err(Ins, St, Tlbl, maps:get(Tlbl, JspanMap, nil), FnName, Idx);
                    false -> (FnName ++ "@" ++ al_str(Idx) ++ ": jump-table load " ++ Tlbl ++ " missing jump-table metadata")
                end;
            false -> ""
        end;
        false -> case (((Op =:= 187) orelse (Op =:= 196) orelse (Op =:= 197) orelse (Op =:= 210)) andalso
            (not (Lrip =:= nil orelse Lrip =:= [])) andalso
            (al_truthy(xav_amir_jtbl_lrip_p(Lrip, xav_i2(Ins))) orelse
                al_truthy(xav_amir_jtbl_lrip_p(Lrip, xav_i3(Ins))))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": unscaled SIB load from a jump table");
            false -> case (((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9)) andalso
                (xav_i1(Ins) =:= "rt_tail_guard") andalso
                (not (xav_cd_dead(al_at(St, 13)) =:= 0)) andalso
                (not (xav_amir_tg_clob_err(St, Imap, RtTbls, FnName, Idx) =:= ""))) of
                true -> xav_amir_tg_clob_err(St, Imap, RtTbls, FnName, Idx);
                false -> case (al_truthy(CfiP) andalso (((Op >= 5) andalso (Op =< 9)) orelse (Op =:= 59) orelse (Op =:= 60))) of
                    true -> Ce = xav_amir_cfi_env_err(Ins, St, Imap, RtTbls, Idx, FnName),
                    case (not (Ce =:= "")) of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ Ce);
                        false -> case (not (case ((Op =:= 5) orelse (Op =:= 6)) of
                            true -> xav_i2(Ins);
                            false -> xav_i1(Ins)
                        end =:= "rt_alloc_clo")) of
                            true -> "";
                            false -> Ae = xav_amir_alloc_clo_err(St, Imap, Idx, RtTbls),
                            case (Ae =:= "") of
                                true -> "";
                                false -> (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ Ae)
                            end
                        end
                    end;
                    false -> case ((Op =:= 71) andalso
                        (xav_i1(Ins) =:= 328) andalso
                        al_truthy(xav_cfi_has_p(al_at(St, 15), 48, xav_i2(Ins))) andalso
                        (not (xav_amir_fuel_tick_err(Ins, Imap, Idx) =:= ""))) of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ xav_amir_fuel_tick_err(Ins, Imap, Idx));
                        false -> ""
                    end
                end
            end
        end
    end.

%% Merge outgoing MIR abstract states into target blocks and push any block whose entry state widened onto the worklist.
%% Propagate outgoing edge states into `in-states` (`!vec` of length `nb + 2`: `0..nb-1` = block states, `nb` = worklist,
%% `nb+1` = error string or nil) in O(1) per edge with zero map allocations.
% !unique: InStates: (!vec any), -> (!vec any)
% -spec xav_amir_prop_edges(xai_edge_list(), list(any()), integer(), xai_int_list(), string()) -> list(any()).
xav_amir_prop_edges(Edges, InStates, Nb, Wl, FnName) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> al_put(al_put(InStates, Nb, Wl), al_wrap((Nb + 1)), nil);
        false ->
            E = al_car(Edges),
            Tgt = al_car(E),
            St = al_cdr(E),
            Old = al_at(InStates, Tgt),
            case (Old =:= nil orelse Old =:= []) of
                true -> xav_amir_prop_edges(al_cdr(Edges), al_put(InStates, Tgt, St), Nb, al_cons(Tgt, Wl), FnName);
                false -> case (Old =:= St) of
                    true -> xav_amir_prop_edges(al_cdr(Edges), InStates, Nb, Wl, FnName);
                    false -> {values, Ok, Mrg} = xav_amir_st_merge(Old, St, FnName, Tgt),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_put(al_put(InStates, Nb, Wl), al_wrap((Nb + 1)), Mrg);
                        false -> case al_truthy(xav_amir_st_eq_p(Old, Mrg)) of
                            true -> xav_amir_prop_edges(al_cdr(Edges), InStates, Nb, Wl, FnName);
                            false -> xav_amir_prop_edges(al_cdr(Edges), al_put(InStates, Tgt, Mrg), Nb, al_cons(Tgt, Wl), FnName)
                        end
                    end
                end
            end
    end.

%% Recognize AIR switch jump-table dispatch:
%%   (15 base "xjtbl_<id>") (44 dst base idx) [<=3 non-dst-writing reloads] (60 dst)
%% The table may also sit behind an XAO object prefix (`std_xjtbl_1`, xav-amir-user-ns-p), which xav-amir-block-succs
%% then rejects as another unit's table.
%% Collects local "xjta_*" and "xjtd_*" blocks defined in THIS function (never cross-function!). The table load must
%% be the plain 4-operand form (a displacement would read past the table), and no instruction between it and the
%% `jmp dst` may write dst: xav-gpr-write-superset fails closed on calls, call-r and unknown ops (whose GPR write mask
%% is 0 in the rw tables), and a syscall or `rep movs` aborts the match outright, so the jump goes through the table
%% word the load produced.
% -spec xav_amir_jtbl_find_mov(xai_inst_vec(), integer(), integer(), integer(), integer()) -> any().
xav_amir_jtbl_find_mov(Imap, StartIdx, CurIdx, DstReg, Rem) ->
    case ((CurIdx < StartIdx) orelse (Rem < 0)) of
        true -> nil;
        false -> Ins = al_at(Imap, CurIdx),
        Op = al_car(Ins),
        case ((Op =:= 44) andalso (al_nth(1, Ins) =:= DstReg)) of
            true -> case ((CurIdx > StartIdx) andalso (xav_list_len(Ins) =:= 4)) of
                true ->
                    I2 = al_at(Imap, al_wrap((CurIdx - 1))),
                    case ((al_car(I2) =:= 15) andalso
                        (al_nth(1, I2) =:= al_nth(2, Ins)) andalso
                        is_list(al_nth(2, I2)) andalso
                        al_truthy(xav_amir_user_ns_p(al_nth(2, I2), "xjtbl_"))) of
                        true -> al_nth(2, I2);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case ((Op =:= 9) orelse
                (Op =:= 59) orelse
                (Op =:= 53) orelse
                (Op =:= 54) orelse
                (Op =:= 55) orelse
                (Op =:= 243) orelse
                (Op =:= 244)) of
                true -> nil;
                false -> case (not ((xav_gpr_write_superset(Ins) band xav_bit(DstReg)) =:= 0)) of
                    true -> nil;
                    false -> xav_amir_jtbl_find_mov(Imap, StartIdx, al_wrap((CurIdx - 1)), DstReg, al_wrap((Rem - 1)))
                end
            end
        end
    end.

%% Resolve one jump table's emitted .data target label strings into deduplicated local block IDs, failing closed
%% if any target is not a defined local label in `l2b`, and recording all claimed target label keys.
% -spec xav_amir_resolve_jtbl_tgts(any(), string(), xai_str_int_map(), string(), xai_int_set(), xai_int_list(), xai_str_set()) -> any().
xav_amir_resolve_jtbl_tgts(Tgts, Tlbl, L2b, FnName, Bseen, Bids, Claimed) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> {values, true, nil, lists:reverse(Bids), Claimed};
        false ->
            Tgt = al_car(Tgts),
            K = xav_lbl_key(Tgt),
            case (not maps:is_key(K, L2b)) of
                true -> {values, nil, (FnName ++ ": jump table " ++ Tlbl ++ " references unknown local label " ++ Tgt), nil, Claimed};
                false ->
                    Bid = maps:get(K, L2b, nil),
                    Claimed1 = al_put(Claimed, K, true),
                    case maps:is_key(Bid, Bseen) of
                        true -> xav_amir_resolve_jtbl_tgts(al_cdr(Tgts), Tlbl, L2b, FnName, Bseen, Bids, Claimed1);
                        false ->
                            xav_amir_resolve_jtbl_tgts(
                                al_cdr(Tgts),
                                Tlbl,
                                L2b,
                                FnName,
                                al_put(Bseen, Bid, true),
                                al_cons(Bid, Bids),
                                Claimed1
                            )
                    end
            end
    end.

%% Build the verified `xjtbl_* -> target-block-ids` map and the set of all claimed target labels from a function's
%% 6th-element jump-table metadata, rejecting duplicate table entries or unknown targets.
% -spec xav_amir_build_jtbl_map(any(), xai_str_int_map(), string(), xai_jtbl_map(), xai_str_set()) -> any().
xav_amir_build_jtbl_map(Jtbls, L2b, FnName, Jmap, Claimed) ->
    case (Jtbls =:= nil orelse Jtbls =:= []) of
        true -> {values, true, nil, Jmap, Claimed};
        false ->
            Jt = al_car(Jtbls),
            Tlbl = al_car(Jt),
            case maps:is_key(Tlbl, Jmap) of
                true -> {values, nil, (FnName ++ ": duplicate jump-table metadata for " ++ Tlbl), Jmap, Claimed};
                false ->
                    {values, Ok, Err, Bids, Claimed1} = xav_amir_resolve_jtbl_tgts(al_cdr(Jt), Tlbl, L2b, FnName, #{}, nil, Claimed),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Err, Jmap, Claimed1};
                        false -> xav_amir_build_jtbl_map(al_cdr(Jtbls), L2b, FnName, al_put(Jmap, Tlbl, Bids), Claimed1)
                    end
            end
    end.

%% Fail closed if any `xjta_*` or `xjtd_*` label defined in the function is omitted from jump-table metadata.
% -spec xav_amir_check_unclaimed_jtbl_lbls(list(), xai_str_set(), string()) -> any().
xav_amir_check_unclaimed_jtbl_lbls(Llist, Claimed, FnName) ->
    case (Llist =:= nil orelse Llist =:= []) of
        true -> nil;
        false ->
            Lbl = al_car(Llist),
            case (is_list(Lbl) andalso
                (al_truthy(xav_str_starts_with_p(Lbl, "xjta_")) orelse
                    al_truthy(xav_str_starts_with_p(Lbl, "xjtd_"))) andalso
                (not maps:is_key(xav_lbl_key(Lbl), Claimed))) of
                true -> (FnName ++ ": jump-table target label " ++ Lbl ++ " is unaccounted for in jump-table metadata");
                false -> xav_amir_check_unclaimed_jtbl_lbls(al_cdr(Llist), Claimed, FnName)
            end
    end.

%% Fail closed if any table in jump-table metadata was never reached by a verified `op 60` dispatch in the CFG.
% -spec xav_amir_check_unreached_jtbls(xai_str_list(), xai_str_set(), string()) -> any().
xav_amir_check_unreached_jtbls(Keys, SeenJtbls, FnName) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> nil;
        false -> case (not maps:is_key(al_car(Keys), SeenJtbls)) of
            true -> (FnName ++ ": jump table " ++ al_car(Keys) ++ " in metadata is never reached by any verified dispatch");
            false -> xav_amir_check_unreached_jtbls(al_cdr(Keys), SeenJtbls, FnName)
        end
    end.

%% Compute CFG successors and verified jump-table load site in a single backward scan.
%% Returns `(values succs is-jtbl err disp-tlbl jload-idx)`.
% local
% -spec xav_amir_block_succs_site(integer(), integer(), xai_blk_vec(), xai_inst_vec(), list(), xai_str_int_map(), string(), boolean(), xai_jtbl_map()) -> any().
xav_amir_block_succs_site(B, Nb, Bmap, Imap, Llist, L2b, FnName, HasJtblMeta, JtblMap) ->
    Br = al_at(Bmap, B),
    S = al_car(Br),
    E = al_cdr(Br),
    LastIdx = al_wrap((E - 1)),
    Ins = al_at(Imap, LastIdx),
    Op = al_car(Ins),
    case (Op =:= 60) of
        true ->
            {values, Jlidx, Tlbl} = xav_amir_jtbl_load_site(Imap, S, al_wrap((LastIdx - 1)), xav_i1(Ins), 3),
            case ((not (Tlbl =:= nil orelse Tlbl =:= [])) andalso
                (not al_truthy(string_eq_at(Tlbl, 0, "xjtbl_")))) of
                true -> {values, nil, nil, (FnName ++ "@" ++ al_str(LastIdx) ++ ": jump-table dispatch through another unit's table " ++ Tlbl), nil, -1};
                false -> case (not (Tlbl =:= nil orelse Tlbl =:= [])) of
                    true -> case al_truthy(HasJtblMeta) of
                        true ->
                            case (not maps:is_key(Tlbl, JtblMap)) of
                                true -> {values, nil, nil, (FnName ++ "@" ++ al_str(LastIdx) ++ ": jump-table dispatch " ++ Tlbl ++ " missing from jump-table metadata"), nil, -1};
                                false ->
                                    Js = maps:get(Tlbl, JtblMap, nil),
                                    case (Js =:= nil orelse Js =:= []) of
                                        true -> {values, nil, nil, (FnName ++ "@" ++ al_str(LastIdx) ++ ": empty jump-table target list for " ++ Tlbl), nil, -1};
                                        false -> {values, Js, true, nil, Tlbl, Jlidx}
                                    end
                            end;
                        false -> {values, nil, nil, (FnName ++ "@" ++ al_str(LastIdx) ++ ": jump-table dispatch " ++ Tlbl ++ " missing jump-table metadata"), nil, -1}
                    end;
                    false -> {values, nil, nil, nil, nil, -1}
                end
            end;
        false ->
            {values, Succs, IsJtbl, FallErr} = xav_block_succs(B, Nb, Bmap, Imap, Llist, L2b, FnName),
            {values, Succs, IsJtbl, FallErr, nil, -1}
    end.

%% Compute CFG successors for a MIR basic block, resolving validated `xjtbl_*` jump-table indirect jumps (`op 60`).
%% Returns (values succs is-jtbl err disp-tlbl).
% -spec xav_amir_block_succs(integer(), integer(), xai_blk_vec(), xai_inst_vec(), list(), xai_str_int_map(), string(), boolean(), xai_jtbl_map()) -> any().
xav_amir_block_succs(B, Nb, Bmap, Imap, Llist, L2b, FnName, HasJtblMeta, JtblMap) ->
    {values, Succs, IsJtbl, Err, Disp, _Jlidx} = xav_amir_block_succs_site(B, Nb, Bmap, Imap, Llist, L2b, FnName, HasJtblMeta, JtblMap),
    {values, Succs, IsJtbl, Err, Disp}.

%% Refine each rbp slot offset in `slots` to `'fx` when it currently holds a tagged Alien value (`nil`, `'nfx`, `'nfx-nil`, `'fx`).
% local
% -spec xav_amir_refine_fx_slots(xai_int_list(), xai_rslots_map()) -> xai_rslots_map().
xav_amir_refine_fx_slots(Slots, Rs) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> Rs;
        false ->
            Off = al_car(Slots),
            Rtag = xav_rs_get(Rs, Off),
            Rs1 = case ((Rtag =:= nil orelse Rtag =:= []) orelse
                (Rtag =:= nfx) orelse
                (Rtag =:= 'nfx-nil') orelse
                (Rtag =:= fx)) of
                true -> xav_rs_put(Rs, Off, fx);
                false -> Rs
            end,
            xav_amir_refine_fx_slots(al_cdr(Slots), Rs1)
    end.

%% Pair MIR CFG successors with outgoing state, refining `aux` fixnum provenance, `nfx`, value kinds and the re-tested frame
%% slots `fx-slots` along the fixnum-guard edge (`fx-blk`) and zero-equality edge (`z-blk`), and setting `r9-catch-ptr` (2048)
%% / `mv-marker-ok` (4096) along `fall-blk`.
% -spec xav_amir_make_edges_fx(xai_int_list(), xai_amir_st(), integer(), integer(), integer(), any(), integer(), integer(), boolean(), boolean(), xai_edge_list()) -> xai_edge_list().
xav_amir_make_edges_fx(Succs, St, FallBlk, FxBlk, FxMask, FxSlot, ZBlk, ZMask, CatchFallP, MvFallP, Acc) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> Acc;
        false ->
            Sb = al_car(Succs),
            DoFx1 = ((not (FxMask =:= 0)) andalso (Sb =:= FxBlk)),
            DoZ = ((not (ZMask =:= 0)) andalso (Sb =:= ZBlk)),
            DoFx = case DoFx1 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> DoZ end,
            DoSl0 = ((FxMask =:= 0) andalso (Sb =:= FxBlk) andalso (not (FxSlot =:= nil orelse FxSlot =:= []))),
            Em = (case al_truthy(DoFx1) of
    true -> FxMask;
    false -> 0
end bor case al_truthy(DoZ) of
    true -> ZMask;
    false -> 0
end),
            DoCp = case al_truthy(CatchFallP) of true -> (Sb =:= FallBlk); false -> nil end,
            DoMv = case al_truthy(MvFallP) of true -> (Sb =:= FallBlk); false -> nil end,
            Est = case (al_truthy(DoFx) orelse al_truthy(DoSl0) orelse al_truthy(DoCp) orelse al_truthy(DoMv)) of
                true ->
                    Fl0 = al_at(St, 2),
                    Fl1 = case al_truthy(DoCp) of
                        true -> xav_flag_set(Fl0, 2048);
                        false -> Fl0
                    end,
                    Nfl = case al_truthy(DoMv) of
                        true -> xav_flag_set(Fl1, 4096);
                        false -> Fl1
                    end,
                    Aux = al_at(St, 8),
                    Fvm = case al_truthy(DoFx) of
                        true -> xav_fx_vk_mask(Em, St);
                        false -> 0
                    end,
                    Nfxm = ((Fvm bxor 65535) band 65535),
                    Naux = case al_truthy(DoFx) of
                        true ->
                            xav_amir_pack_aux(
                                (Aux band 65535),
                                (((Aux bsr 16) band 65535) bor Fvm),
                                (((Aux bsr 32) band 65535) band Nfxm)
                            );
                        false -> Aux
                    end,
                    DoRsl = case ((al_truthy(DoFx1) andalso (not (Fvm =:= 0))) orelse al_truthy(DoSl0)) of
                        true ->
                            case (not (FxSlot =:= nil orelse FxSlot =:= [])) of
                                true ->
                                    xav_flag_pm(Fl0, 1);
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Nnfx0 = case al_truthy(DoFx) of
                        true -> xav_nfx_clr_mask(al_at(St, 9), Fvm);
                        false -> al_at(St, 9)
                    end,
                    Nnfx = case al_truthy(DoRsl) of
                        true ->
                            xav_nilsm_clr_slots(
                                case (is_list(FxSlot) andalso FxSlot =/= []) of
                                    true -> FxSlot;
                                    false -> [FxSlot]
                                end,
                                Nnfx0
                            );
                        false -> Nnfx0
                    end,
                    Nvk = case al_truthy(DoFx) of
                        true -> xav_vk_fx_mask_loop(al_at(St, 5), Fvm, 0);
                        false -> al_at(St, 5)
                    end,
                    Nrs = case al_truthy(DoRsl) of
                        true ->
                            xav_amir_refine_fx_slots(
                                case (is_list(FxSlot) andalso FxSlot =/= []) of
                                    true -> FxSlot;
                                    false -> [FxSlot]
                                end,
                                al_at(St, 6)
                            );
                        false -> al_at(St, 6)
                    end,
                    Ncd0 = begin
                        Cd = al_at(St, 13),
                        case (al_truthy(DoMv) andalso (not ((Cd band 262) =:= 0))) of
                            true -> (Cd band (262 bxor -1));
                            false -> Cd
                        end
                    end,
                    Ncd = case al_truthy(DoFx) of
                        true -> xav_cd_clr_ptr60(Ncd0, Fvm);
                        false -> Ncd0
                    end,
                    xav_amir_st_cfi_of(
                        xav_amir_mk_st(
                            al_at(St, 0),
                            al_at(St, 1),
                            Nfl,
                            al_at(St, 3),
                            al_at(St, 4),
                            Nvk,
                            Nrs,
                            al_at(St, 7),
                            Naux,
                            Nnfx,
                            al_at(St, 10),
                            al_at(St, 11),
                            al_at(St, 12),
                            Ncd
                        ),
                        St
                    );
                false -> St
            end,
            xav_amir_make_edges_fx(
                al_cdr(Succs),
                St,
                FallBlk,
                FxBlk,
                FxMask,
                FxSlot,
                ZBlk,
                ZMask,
                CatchFallP,
                MvFallP,
                al_cons(al_cons(Sb, Est), Acc)
            )
    end.

%% Clear a nil-only `nfx` bit (`cd.np60` set, `nfx(r)` set, `cd.ptr60(r)` clear) on edge `nn-blk` where `r != 7` is proven.
%% Sound because every non-nil non-fixnum producer sets `cd.ptr60` under `np60`, except on registers of address
%% provenance (an `adr` register stepped by `add/sub/or/xor r, 0` or `lea d, [b+0]` drops ptr60 but keeps nfx, and a
%% copy into rsp/rbp leaves cd unchanged); those are raw anyway, and the R2-03 deny filter (xav-fx-vk-mask) keeps the
%% refinement off them so the argument holds locally rather than through that invariant.
% local
% -spec xav_amir_clear_nonnil_edges(xai_edge_list(), integer(), integer(), xai_edge_list()) -> xai_edge_list().
xav_amir_clear_nonnil_edges(Edges, NnBlk, R, Acc) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Edges),
            Sb = al_car(E),
            St = al_cdr(E),
            Cd = al_at(St, 13),
            Nfx = al_at(St, 9),
            case ((Sb =:= NnBlk) andalso
                al_truthy(xav_cd_np60_p(Cd)) andalso
                al_truthy(xav_nfx_p(Nfx, R)) andalso
                ((xav_cd_ptr60(Cd) band xav_bitm(R)) =:= 0) andalso
                (not (xav_fx_vk_mask(xav_bitm(R), St) =:= 0))) of
                true ->
                    St1 = xav_amir_st_cfi_of(
                        xav_amir_mk_st(
                            al_at(St, 0),
                            al_at(St, 1),
                            al_at(St, 2),
                            al_at(St, 3),
                            al_at(St, 4),
                            al_at(St, 5),
                            al_at(St, 6),
                            al_at(St, 7),
                            al_at(St, 8),
                            xav_nilm_put(xav_nfx_clr(Nfx, R), R, nil),
                            al_at(St, 10),
                            al_at(St, 11),
                            al_at(St, 12),
                            Cd
                        ),
                        St
                    ),
                    xav_amir_clear_nonnil_edges(al_cdr(Edges), NnBlk, R, al_cons(al_cons(Sb, St1), Acc));
                false -> xav_amir_clear_nonnil_edges(al_cdr(Edges), NnBlk, R, al_cons(E, Acc))
            end
    end.

%% Target block of the zero edge of a catch-chain emptiness test ending block `[s, e)` (`cmp r, 0` or `test r, r`,
%% then `je`/`jne` between two local blocks) when `r` holds exactly gs:[208] ('ctop) in `st`, else -1.
% -spec xav_amir_cempty_blk(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer(), xai_amir_st()) -> integer().
xav_amir_cempty_blk(Imap, S, E, L2b, FallBlk, St) ->
    I0 = al_wrap((E - 1)),
    Fpm = al_at(St, 10),
    case ((al_len(Fpm) =:= 0) orelse (I0 < al_wrap((S + 1)))) of
        true -> -1;
        false ->
            Ins0 = al_at(Imap, I0),
            Ins1 = al_at(Imap, al_wrap((I0 - 1))),
            Op0 = al_car(Ins0),
            Op1 = al_car(Ins1),
            R = case ((Op1 =:= 28) andalso is_number(xav_i1(Ins1)) andalso (xav_i1(Ins1) =:= xav_i2(Ins1))) of
                true -> xav_i1(Ins1);
                false -> case ((Op1 =:= 10) andalso is_number(xav_i1(Ins1)) andalso (xav_i2(Ins1) =:= 0)) of
                    true -> xav_i1(Ins1);
                    false -> -1
                end
            end,
            case ((R < 0) orelse
                (R >= 16) orelse
                (not ((Op0 =:= 5) orelse (Op0 =:= 6))) orelse
                (not (xav_fpm_tc_kind(Fpm, R) =:= ctop))) of
                true -> -1;
                false ->
                    Cc = xav_i1(Ins0),
                    Tgt = xav_i2(Ins0),
                    Tk = xav_lbl_key(Tgt),
                    case (Cc =:= "ne") of
                        true -> case (al_truthy(xav_trap_label_p(Tgt)) orelse
                            (maps:is_key(Tk, L2b) andalso (not (maps:get(Tk, L2b, nil) =:= FallBlk)))) of
                            true -> FallBlk;
                            false -> -1
                        end;
                        false -> case ((Cc =:= "e") andalso maps:is_key(Tk, L2b) andalso (not (maps:get(Tk, L2b, nil) =:= FallBlk))) of
                            true -> maps:get(Tk, L2b, nil);
                            false -> -1
                        end
                    end
            end
    end.

%% Target block of the non-zero edge of the catch-chain emptiness test given already-computed `ce-blk`, else -1.
% local
% -spec xav_amir_cnonempty_blk_from(xai_inst_vec(), integer(), xai_str_int_map(), integer(), integer()) -> integer().
xav_amir_cnonempty_blk_from(Imap, E, L2b, FallBlk, CeBlk) ->
    case (CeBlk < 0) of
        true -> -1;
        false ->
            I0 = al_at(Imap, al_wrap((E - 1))),
            Tk = xav_lbl_key(xav_i2(I0)),
            case (xav_i1(I0) =:= "e") of
                true -> FallBlk;
                false -> case maps:is_key(Tk, L2b) of
                    true -> maps:get(Tk, L2b, nil);
                    false -> -1
                end
            end
    end.

%% Target block of the in-bounds edge of the h.catch.enter depth check ending block `[s, e)` (`cmp slot, lim` with
%% `slot` exactly the free 'cslot and `lim` exactly `tcb + 63392`), else -1.
% -spec xav_amir_cbound_blk(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer(), xai_amir_st()) -> integer().
xav_amir_cbound_blk(Imap, S, E, L2b, FallBlk, St) ->
    Fpm = al_at(St, 10),
    case ((al_len(Fpm) =:= 0) orelse (al_wrap((E - S)) < 2)) of
        true -> -1;
        false ->
            I1 = al_at(Imap, al_wrap((E - 2))),
            I0 = al_at(Imap, al_wrap((E - 1))),
            case (not ((al_car(I1) =:= 22) andalso
                ((al_car(I0) =:= 5) orelse (al_car(I0) =:= 6)) andalso
                (xav_fpm_tc_kind(Fpm, xav_i1(I1)) =:= cslot) andalso
                (xav_fpm_tc_prov(Fpm, xav_i2(I1)) =:= al_cons(tcb, 63392)))) of
                true -> -1;
                false ->
                    Cc = xav_i1(I0),
                    Tk = xav_lbl_key(xav_i2(I0)),
                    Tb = case maps:is_key(Tk, L2b) of
                        true -> maps:get(Tk, L2b, nil);
                        false -> -1
                    end,
                    case (Tb =:= FallBlk) of
                        true -> -1;
                        false -> case (Cc =:= "ae") of
                            true -> FallBlk;
                            false -> case ((Cc =:= "b") andalso (Tb >= 0)) of
                                true -> Tb;
                                false -> -1
                            end
                        end
                    end
            end
    end.

%% `fpm` with each catch-chain fact `(key . value)` of `facts` set (see xav-fpm-drop-catch-facts).
% -spec xav_fpm_put_facts(xai_fp_map(), list()) -> xai_fp_map().
xav_fpm_put_facts(Fpm, Facts) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> Fpm;
        false -> xav_fpm_put_facts(al_put(Fpm, al_car(al_car(Facts)), al_cdr(al_car(Facts))), al_cdr(Facts))
    end.

%% Mark the edges of `edges` that enter block `cb` with the catch-chain facts `facts`.
% -spec xav_amir_mark_facts(xai_edge_list(), integer(), list(), xai_edge_list()) -> xai_edge_list().
xav_amir_mark_facts(Edges, Cb, Facts, Acc) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ed = al_car(Edges),
            St = al_cdr(Ed),
            Ned = case (al_car(Ed) =:= Cb) of
                true ->
                    al_cons(al_car(Ed), xav_amir_st_cfi_of(
    xav_amir_mk_st(
        al_at(St, 0),
        al_at(St, 1),
        al_at(St, 2),
        al_at(St, 3),
        al_at(St, 4),
        al_at(St, 5),
        al_at(St, 6),
        al_at(St, 7),
        al_at(St, 8),
        al_at(St, 9),
        xav_fpm_put_facts(al_at(St, 10), Facts),
        al_at(St, 11),
        al_at(St, 12),
        al_at(St, 13)
    ),
    St
));
                false -> Ed
            end,
            xav_amir_mark_facts(al_cdr(Edges), Cb, Facts, al_cons(Ned, Acc))
    end.

%% Compute static per-block CFG, jump-table, and branch-guard facts once per block so worklist revisits reuse them in O(1).
%% Returns `(values ok desc-or-err)`.
% local
% -spec xav_amir_blk_desc(integer(), integer(), xai_blk_vec(), xai_inst_vec(), list(), xai_str_int_map(), string(), boolean(), xai_jtbl_map(), xai_str_int_map(), map(), boolean()) -> any().
xav_amir_blk_desc(B, Nb, Bmap, Imap, Llist, L2b, FnName, HasJtblMeta, JtblMap, JspanMap, EqM, NeedUbnd) ->
    Br = al_at(Bmap, B),
    S = al_car(Br),
    E = al_cdr(Br),
    Nb1 = al_wrap((B + 1)),
    {values, Succs, IsJtbl, FallErr, DispTlbl, Jlidx} = xav_amir_block_succs_site(B, Nb, Bmap, Imap, Llist, L2b, FnName, HasJtblMeta, JtblMap),
    case (not (FallErr =:= nil orelse FallErr =:= [])) of
        true -> {values, nil, FallErr};
        false ->
            Jinfo = case al_truthy(IsJtbl) of
                true ->
                    case ((DispTlbl =:= nil orelse DispTlbl =:= []) orelse
                        (not maps:is_key(DispTlbl, JspanMap)) orelse
                        (Jlidx < 0)) of
                        true -> 'jtbl-err';
                        false -> [Jlidx, DispTlbl, maps:get(DispTlbl, JspanMap, nil)]
                    end;
                false -> nil
            end,
            NextTailK = case ((Nb1 < Nb) andalso (Succs =:= [Nb1])) of
                true ->
                    Nbr = al_at(Bmap, Nb1),
                    Ns = xav_amir_skip_lbls(Imap, al_car(Nbr), al_cdr(Nbr)),
                    case al_truthy(xav_amir_catch_ret_tail_p(Imap, Ns, al_cdr(Nbr))) of
                        true -> xav_i2(al_at(Imap, Ns));
                        false -> 0
                    end;
                false -> 0
            end,
            case (Jinfo =:= 'jtbl-err') of
                true -> {values, nil, (FnName ++ ": jump-table dispatch " ++ al_str(DispTlbl) ++ " failed bounds-site match")};
                false ->
                    {values, FxBlk, FxMask, ZBlk, ZMask, FxSlots} = begin
                        Pre = case (al_len(EqM) =:= 0) of
                            true -> nil;
                            false -> maps:get(B, EqM, nil)
                        end,
                        {values, Gb, Gm} = xav_fx_guard_edge(
                            Imap,
                            S,
                            E,
                            L2b,
                            Nb1,
                            case (is_list(Pre) andalso Pre =/= []) of
                                true -> al_nth(0, Pre);
                                false -> nil
                            end
                        ),
                        {values, Zb, Zm} = xav_zero_guard_edge(
                            Imap,
                            S,
                            E,
                            L2b,
                            Nb1,
                            case (is_list(Pre) andalso Pre =/= []) of
                                true -> al_nth(0, Pre);
                                false -> nil
                            end
                        ),
                        case (Gb >= 0) of
                            true -> {values, Gb, Gm, Zb, Zm, xav_fx_guard_slot(Imap, S, E)};
                            false ->
                                {values, Ib, Im} = xav_impl_guard_edge(
                                    Imap,
                                    S,
                                    E,
                                    L2b,
                                    Nb1,
                                    case (is_list(Pre) andalso Pre =/= []) of
                                        true -> al_nth(1, Pre);
                                        false -> nil
                                    end
                                ),
                                case (Ib >= 0) of
                                    true -> {values, Ib, Im, Zb, Zm, xav_fx_guard_slot(Imap, S, E)};
                                    false ->
                                        {values, Fb, Fsl} = xav_fx_flag_slot_edge(Imap, S, E, L2b, Nb1),
                                        case (Fb >= 0) of
                                            true -> {values, Fb, 0, Zb, Zm, Fsl};
                                            false ->
                                                {values, Zb, Zm, -1, 0, case (Zb < 0) of
    true -> nil;
    false -> xav_fx_guard_slot(Imap, S, E)
end}
                                        end
                                end
                        end
                    end,
                    {values, UbBlk, UbReg, UbLim, UbCopy} = case al_truthy(NeedUbnd) of
                        true -> xav_ubnd_branch_edge(Imap, S, E, L2b, Nb1);
                        false -> {values, -1, -1, 0, -1}
                    end,
                    {values, NnBlk, NnReg} = xav_nonnil_guard_edge(Imap, S, E, L2b, Nb1),
                    {values, true, al_vec([
    S,
    E,
    Succs,
    IsJtbl,
    DispTlbl,
    Jinfo,
    NextTailK,
    FxBlk,
    FxMask,
    ZBlk,
    ZMask,
    FxSlots,
    UbBlk,
    UbReg,
    UbLim,
    xav_amir_fallthrough_catch_ptr_p(Imap, S, E),
    xav_amir_fallthrough_mv_marker_p(Imap, S, E, L2b, Nb1),
    begin
        Pre_1 = case (al_len(EqM) =:= 0) of
            true -> nil;
            false -> maps:get(B, EqM, nil)
        end,
        xav_amir_clo_guard_info(
            Imap,
            S,
            E,
            L2b,
            Nb1,
            case (is_list(Pre_1) andalso Pre_1 =/= []) of
                true -> al_nth(0, Pre_1);
                false -> nil
            end,
            case (is_list(Pre_1) andalso Pre_1 =/= []) of
                true -> al_nth(2, Pre_1);
                false -> #{}
            end
        )
    end,
    UbCopy,
    NnBlk,
    NnReg
])}
            end
    end.

%% Worklist fixed-point verifier for one lowered x86-64 AIR MIR function, checking CFG safety, R1-R4 GC/ABI invariants,
%% fixnum edges, jump-table bounds, catch-ret unwinds, and catch edges with per-block static fact caching.
% !unique: InStates: (!vec any), Bcache: (!vec any)
% -spec xav_amir_wl_loop(xai_int_list(), integer(), xai_blk_vec(), xai_inst_vec(), list(), xai_str_int_map(), list(any()), string(), any(), any(), xai_str_set(), boolean(), xai_jtbl_map(), xai_str_int_map(), xai_str_set(), integer(), map(), integer(), list(any())) -> any().
xav_amir_wl_loop(Wl, Nb, Bmap, Imap, Llist, L2b, InStates, FnName, MetaNgc, RtTbls, CodeLbls, HasJtblMeta, JtblMap, JspanMap, SeenJtbls, Steps, EqM, Need, Bcache) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> case al_truthy(HasJtblMeta) of
            true ->
                Uerr = xav_amir_check_unreached_jtbls(maps:keys(JtblMap), SeenJtbls, FnName),
                case (Uerr =:= nil orelse Uerr =:= []) of
                    true -> {values, true, "OK"};
                    false -> {values, nil, Uerr}
                end;
            false -> {values, true, "OK"}
        end;
        false -> case (Steps =< 0) of
            true -> {values, nil, (FnName ++ ": AIR MIR CFG verifier exceeded iteration bound")};
            false -> B = al_car(Wl),
            Rem = al_cdr(Wl),
            Cached = al_at(Bcache, B),
            {values, OkD, Desc} = case (not (Cached =:= nil orelse Cached =:= [])) of
                true -> {values, true, Cached};
                false ->
                    xav_amir_blk_desc(
                        B,
                        Nb,
                        Bmap,
                        Imap,
                        Llist,
                        L2b,
                        FnName,
                        HasJtblMeta,
                        JtblMap,
                        JspanMap,
                        EqM,
                        (not ((Need band 1) =:= 0))
                    )
            end,
            case (OkD =:= nil orelse OkD =:= []) of
                true -> {values, nil, Desc};
                false ->
                    Bcache2 = case (not (Cached =:= nil orelse Cached =:= [])) of
                        true -> Bcache;
                        false -> al_put(Bcache, B, Desc)
                    end,
                    S = al_at(Desc, 0),
                    E = al_at(Desc, 1),
                    Succs = al_at(Desc, 2),
                    IsJtbl = al_at(Desc, 3),
                    DispTlbl = al_at(Desc, 4),
                    Seen2 = case (DispTlbl =:= nil orelse DispTlbl =:= []) of
                        true -> SeenJtbls;
                        false -> al_put(SeenJtbls, DispTlbl, true)
                    end,
                    {values, OkB, OutSt, Cedges, ErrB} = xav_amir_exec_blk(
                        S,
                        E,
                        Imap,
                        al_at(InStates, B),
                        FnName,
                        MetaNgc,
                        IsJtbl,
                        al_at(Desc, 5),
                        al_at(Desc, 6),
                        L2b,
                        RtTbls,
                        CodeLbls,
                        nil,
                        nil,
                        0,
                        0,
                        0,
                        nil,
                        Need,
                        JspanMap
                    ),
                    case (OkB =:= nil orelse OkB =:= []) of
                        true -> {values, nil, ErrB};
                        false ->
                            Nb1 = al_wrap((B + 1)),
                            FxEdges0 = xav_amir_make_edges_fx(
                                Succs,
                                OutSt,
                                Nb1,
                                al_at(Desc, 7),
                                al_at(Desc, 8),
                                al_at(Desc, 11),
                                al_at(Desc, 9),
                                al_at(Desc, 10),
                                al_at(Desc, 15),
                                al_at(Desc, 16),
                                nil
                            ),
                            FxEdges = case (al_at(Desc, 19) < 0) of
                                true -> FxEdges0;
                                false -> xav_amir_clear_nonnil_edges(FxEdges0, al_at(Desc, 19), al_at(Desc, 20), nil)
                            end,
                            UbBlk = al_at(Desc, 12),
                            UbEdges1 = case (UbBlk < 0) of
                                true -> FxEdges;
                                false -> xav_ubnd_mark_edges(FxEdges, UbBlk, al_at(Desc, 13), al_at(Desc, 14), nil)
                            end,
                            UbEdges0 = case ((UbBlk < 0) orelse (al_at(Desc, 18) < 0)) of
                                true -> UbEdges1;
                                false -> xav_ubnd_mark_edges(UbEdges1, UbBlk, al_at(Desc, 18), al_at(Desc, 14), nil)
                            end,
                            UbEdges2 = case al_null(al_at(Desc, 17)) of
                                true -> UbEdges0;
                                false -> xav_amir_mark_clo_edges(UbEdges0, al_at(Desc, 17), nil)
                            end,
                            UbEdges = begin
                                {values, HpBlk, HpReg, HpD} = xav_amir_hp_prove_edge(Imap, S, E, L2b, Nb1, al_at(OutSt, 10)),
                                case (HpBlk < 0) of
                                    true -> UbEdges2;
                                    false -> xav_amir_mark_hp_edges(UbEdges2, HpBlk, HpReg, HpD, nil)
                                end
                            end,
                            NzEdges = begin
                                {values, NzBlk, NzM} = xav_nz_guard_edge(
                                    Imap,
                                    S,
                                    E,
                                    L2b,
                                    Nb1,
                                    begin
                                        Pre = case (al_len(EqM) =:= 0) of
                                            true -> nil;
                                            false -> maps:get(B, EqM, nil)
                                        end,
                                        case (is_list(Pre) andalso Pre =/= []) of
                                            true -> al_nth(0, Pre);
                                            false -> nil
                                        end
                                    end
                                ),
                                case (NzBlk < 0) of
                                    true -> UbEdges;
                                    false -> xav_amir_mark_nz_edges(UbEdges, NzBlk, NzM, nil)
                                end
                            end,
                            AllEdges = case al_truthy(xav_fpm_bare_p(al_at(OutSt, 10))) of
                                true ->
                                    case (Cedges =:= nil orelse Cedges =:= []) of
                                        true -> NzEdges;
                                        false -> xav_append_fast(NzEdges, Cedges)
                                    end;
                                false ->
                                    CeBlk = xav_amir_cempty_blk(Imap, S, E, L2b, Nb1, OutSt),
                                    CnBlk = xav_amir_cnonempty_blk_from(Imap, E, L2b, Nb1, CeBlk),
                                    CbBlk = xav_amir_cbound_blk(Imap, S, E, L2b, Nb1, OutSt),
                                    Ce0 = case (CeBlk < 0) of
                                        true -> NzEdges;
                                        false -> xav_amir_mark_facts(NzEdges, CeBlk, [al_cons(32, cempty), al_cons(34, cbound)], nil)
                                    end,
                                    Ce1 = case (CnBlk < 0) of
                                        true -> Ce0;
                                        false -> xav_amir_mark_facts(Ce0, CnBlk, [al_cons(32, cnonempty)], nil)
                                    end,
                                    Ce2 = case (CbBlk < 0) of
                                        true -> Ce1;
                                        false -> xav_amir_mark_facts(Ce1, CbBlk, [al_cons(34, cbound)], nil)
                                    end,
                                    case (Cedges =:= nil orelse Cedges =:= []) of
                                        true -> Ce2;
                                        false -> xav_append_fast(Ce2, Cedges)
                                    end
                            end,
                            Ee = case ((Need band 4) =:= 0) of
                                true -> "";
                                false -> xav_amir_entry_edges_err(AllEdges)
                            end,
                            case (not (Ee =:= "")) of
                                true -> {values, nil, (FnName ++ "@" ++ al_str(al_wrap((E - 1))) ++ ": " ++ Ee)};
                                false ->
                                    Is2 = xav_amir_prop_edges(AllEdges, InStates, Nb, Rem, FnName),
                                    ErrP = al_at(Is2, al_wrap((Nb + 1))),
                                    case (not (ErrP =:= nil orelse ErrP =:= [])) of
                                        true -> {values, nil, ErrP};
                                        false ->
                                            Wl2 = al_at(Is2, Nb),
                                            xav_amir_wl_loop(
                                                Wl2,
                                                Nb,
                                                Bmap,
                                                Imap,
                                                Llist,
                                                L2b,
                                                Is2,
                                                FnName,
                                                MetaNgc,
                                                RtTbls,
                                                CodeLbls,
                                                HasJtblMeta,
                                                JtblMap,
                                                JspanMap,
                                                Seen2,
                                                al_wrap((Steps - 1)),
                                                EqM,
                                                Need,
                                                Bcache2
                                            )
                                    end
                            end
                    end
            end
        end
    end.

%% Check entry stack guard covering `min-frame` bytes: fast 3-instruction `gs:[504]` guard for frames <= 4096 B,
%% or the 7-instruction frame-sized guard (or 4-instruction huge-frame trap) with verified size and skip target.
% -spec xav_amir_has_guard_p(list(), any()) -> boolean().
xav_amir_has_guard_p(Insts, MinFrame) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> nil;
        false -> case (al_pairp(al_cdr(Insts)) andalso
            al_pairp(al_cdr(al_cdr(Insts))) andalso
            (al_car(Insts) =:= [70, 11, 504]) andalso
            (((MinFrame =< 4096) andalso
                    (al_nth(1, Insts) =:= [22, 4, 11]) andalso
                    (al_nth(2, Insts) =:= [5, "be", "rt_sb_stack_err"])) orelse
                ((al_nth(1, Insts) =:= [28, 11, 11]) andalso
                    al_pairp(al_nth(2, Insts)) andalso
                    (al_car(al_nth(2, Insts)) =:= 5) andalso
                    (al_nth(1, al_nth(2, Insts)) =:= "e") andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(Insts)))) andalso
                    al_truthy(begin
                        Lok = al_nth(2, al_nth(2, Insts)),
                        R3 = al_cdr(al_cdr(al_cdr(Insts))),
                        case ((al_car(R3) =:= [7, "rt_sb_stack_err"]) andalso
                            al_pairp(al_cdr(R3)) andalso
                            (al_nth(1, R3) =:= [0, Lok])) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case al_pairp(al_cdr(R3)) of
                                    true ->
                                        case al_pairp(al_cdr(al_cdr(R3))) of
                                            true ->
                                                case al_pairp(al_cdr(al_cdr(al_cdr(R3)))) of
                                                    true ->
                                                        case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(R3))))) of
                                                            true ->
                                                                case al_pairp(al_car(R3)) of
                                                                    true ->
                                                                        case (al_car(al_car(R3)) =:= 11) of
                                                                            true ->
                                                                                case (al_nth(1, al_car(R3)) =:= 11) of
                                                                                    true ->
                                                                                        case al_truthy(begin
                                                                                            Imm = al_nth(2, al_car(R3)),
                                                                                            (is_number(Imm) andalso (not is_float(Imm)) andalso (Imm > 4096) andalso (Imm >= MinFrame))
                                                                                        end) of
                                                                                            true ->
                                                                                                ((al_nth(1, R3) =:= [5, "b", "rt_sb_stack_err"]) andalso
                                                                                                    (al_nth(2, R3) =:= [22, 4, 11]) andalso
                                                                                                    (al_nth(3, R3) =:= [5, "be", "rt_sb_stack_err"]) andalso
                                                                                                    (al_nth(4, R3) =:= [0, Lok]));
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
                        end
                    end)))) of
            true -> true;
            false -> xav_amir_has_guard_p(al_cdr(Insts), MinFrame)
        end
    end.

%% Analysis 1 checks of one MIR function entry `(fn-lbl meta-ngc tot-bytes noguard-p insts [jtbls])`: its own entry
%% label first, the entry stack guard, and every instruction's structure, operand and label bounds. nil or the error.
% local
% -spec xav_amir_fn_bounds_err(any(), any(), xai_str_set(), xai_str_set(), boolean(), any()) -> any().
xav_amir_fn_bounds_err(Fent, Ll, FnEntries, CodeLbls, StrictP, Bopts) ->
    Flen = case (is_list(Fent) andalso Fent =/= []) of
        true -> xav_list_len(Fent);
        false -> -1
    end,
    case (not ((Flen =:= 5) orelse (Flen =:= 6))) of
        true -> "malformed AIR MIR function entry";
        false ->
            FnName = al_str(al_nth(0, Fent)),
            TotBytes = al_nth(2, Fent),
            Insts = al_nth(4, Fent),
            ReqFrame = case (is_number(TotBytes) andalso (not is_float(TotBytes)) andalso (TotBytes > 0)) of
                true -> (TotBytes + 16);
                false -> 0
            end,
            case ((not (is_list(Insts) andalso Insts =/= [])) orelse
                (not al_pairp(al_car(Insts))) orelse
                (not (al_car(al_car(Insts)) =:= 0)) orelse
                (not al_pairp(al_cdr(al_car(Insts)))) orelse
                (not (xav_lbl_key(xav_i1(al_car(Insts))) =:= xav_lbl_key(FnName)))) of
                true -> (FnName ++ ": AIR MIR function must start with (0 fn-lbl)");
                false -> case (al_null(al_nth(3, Fent)) andalso (not al_truthy(xav_amir_has_guard_p(Insts, ReqFrame)))) of
                    true -> (FnName ++ ": missing entry stack guard (gs:[504])");
                    false -> Berr = xav_amir_check_bounds_loop(
                        Insts,
                        0,
                        FnName,
                        case (Ll =:= nil orelse Ll =:= []) of
                            true -> #{};
                            false -> Ll
                        end,
                        FnEntries,
                        CodeLbls,
                        StrictP,
                        Bopts
                    ),
                    case (not (Berr =:= nil orelse Berr =:= [])) of
                        true -> Berr;
                        false -> case al_truthy(xav_bopts_fpx_p(Bopts)) of
                            true -> nil;
                            false -> xav_amir_fpx_guard_err(
                                Insts,
                                FnName,
                                case (Flen =:= 6) of
                                    true -> al_nth(5, Fent);
                                    false -> nil
                                end
                            )
                        end
                    end
                end
            end
    end.

%% Worklist verification of one function body from its entry state `in0` (xav-amir-wl-loop; `has-jt` with the jump-table
%% maps): (values ok msg). A rejected body runs once more with `need` bit 3, which turns the stack read guard
%% (xav-amir-stack-read-err) off, and that run's error is the one reported when it has one: the guard only rejects
%% bodies every other rule accepts, so it never changes another rule's diagnostic (rt-tbls slot 17 runs only that
%% second pass, xav-amir-mir-fail-msg). The block-visit budget grows with
%% the block count `nb` (64 visits per block over a base of 40000), as the unwritten-byte sets (fpm key 40) of a large
%% frame can widen a block's entry state many times (a 22,255-instruction -O2 function needs 53,049 visits).
%% Allocate fresh `!vec` state table of size `nb + 2` seeded with entry state `st0` at block 0.
% local
% !unique: -> (!vec any)
% -spec xav_amir_init_in_vec(integer(), xai_amir_st()) -> list(any()).
xav_amir_init_in_vec(Nb, St0) ->
    V = al_vec(lists:duplicate(al_wrap((Nb + 2)), nil)),
    al_put(V, 0, St0).

%% Run the MIR CFG worklist verifier for one function, retrying without the stack-read guard to preserve diagnostic priority.
% local
% -spec xav_amir_wl_run(integer(), xai_blk_vec(), xai_inst_vec(), list(), xai_str_int_map(), xai_amir_st(), string(), any(), any(), xai_str_set(), boolean(), xai_jtbl_map(), xai_str_int_map(), map(), integer()) -> any().
xav_amir_wl_run(Nb, Bmap, Imap, Llist, L2b, St0, FnName, MetaNgc, RtTbls, CodeLbls, HasJt, JtblMap, JspanMap, EqM, Need) ->
    Fuel = al_wrap((40000 + al_wrap((64 * Nb)))),
    {values, Ok, Msg} = xav_amir_wl_loop(
        [0],
        Nb,
        Bmap,
        Imap,
        Llist,
        L2b,
        xav_amir_init_in_vec(Nb, St0),
        FnName,
        MetaNgc,
        RtTbls,
        CodeLbls,
        HasJt,
        JtblMap,
        JspanMap,
        #{},
        Fuel,
        EqM,
        case al_truthy(xav_rt_tbl(RtTbls, 17, nil)) of
            true -> (Need bor 8);
            false -> Need
        end,
        al_vec(lists:duplicate(Nb, nil))
    ),
    case al_truthy(Ok) of
        true -> {values, true, Msg};
        false ->
            {values, Ok2, Msg2} = xav_amir_wl_loop(
                [0],
                Nb,
                Bmap,
                Imap,
                Llist,
                L2b,
                xav_amir_init_in_vec(Nb, St0),
                FnName,
                MetaNgc,
                RtTbls,
                CodeLbls,
                HasJt,
                JtblMap,
                JspanMap,
                #{},
                Fuel,
                EqM,
                (Need bor 8),
                al_vec(lists:duplicate(Nb, nil))
            ),
            {values, nil, case al_truthy(Ok2) of
    true -> Msg;
    false -> Msg2
end}
    end.

%% Verify one AIR-lowered x86-64 MIR function entry `(fn-lbl meta-ngc tot-bytes noguard-p insts [jtbls])` that already
%% passed the module-wide Analysis 1 pre-pass (xav-amir-fn-bounds-err in xav-amir-compute-interproc). A function
%% that reads r10 on entry with no verified producer of its environment (xav-env-ungrounded, rt-tbls slot 11 value t)
%% or that materializes a refused static closure record (xav-sclo-roots, slot 11 value its diagnostic) is rejected
%% once its body verifies (a body error is reported first). The closure CFI words are tracked only when the function has a CFI sink: a static one
%% (xav-inst-needs-cfi-p) or a direct transfer into an r10-reading closure body (rt-tbls slot 10); any other function
%% runs with the fail-closed constant CFI slots of xav-amir-mk-st, which no check consults. A tracked function starts
%% with r10 a guarded closure, and an r10 reader with the EN mark that it is the very closure it was entered with
%% (xav-cfe-en-p; only a reader's self transfers consult it).
%% Populate per-function cached slots `18..21` (`in-mir-nhr`, `in-raw-mv`, `t2-in-b`, `in-mir-ipra`) on a 23-slot vec `rt-tbls` (slot 22 = `fn-fxret`).
% local
% -spec xav_amir_fn_rt_tbls(any(), string()) -> list().
xav_amir_fn_rt_tbls(RtTbls, FnName) ->
    Mnhr = xav_rt_tbl(RtTbls, 5, nil),
    InNhr = ((not (Mnhr =:= nil orelse Mnhr =:= [])) andalso maps:is_key(FnName, Mnhr)),
    Rm = xav_rt_tbl(RtTbls, 16, nil),
    InRm = ((not (Rm =:= nil orelse Rm =:= [])) andalso maps:is_key(FnName, Rm)),
    T2m = xav_rt_tbl(RtTbls, 15, nil),
    T2b = case ((not (T2m =:= nil orelse T2m =:= [])) andalso maps:is_key(FnName, T2m)) of
        true -> maps:get(FnName, T2m, nil);
        false -> 0
    end,
    Mip = xav_rt_tbl(RtTbls, 13, nil),
    InIp = ((not (Mip =:= nil orelse Mip =:= [])) andalso maps:is_key(FnName, Mip)),
    Fxr = xav_rt_tbl(RtTbls, 22, nil),
    case ((is_tuple(RtTbls) andalso element(1, RtTbls) =:= al_vec) andalso (al_len(RtTbls) >= 22)) of
        true ->
            al_vec([
                al_at(RtTbls, 0),
                al_at(RtTbls, 1),
                al_at(RtTbls, 2),
                al_at(RtTbls, 3),
                al_at(RtTbls, 4),
                Mnhr,
                al_at(RtTbls, 6),
                al_at(RtTbls, 7),
                al_at(RtTbls, 8),
                al_at(RtTbls, 9),
                al_at(RtTbls, 10),
                al_at(RtTbls, 11),
                al_at(RtTbls, 12),
                Mip,
                al_at(RtTbls, 14),
                T2m,
                Rm,
                al_at(RtTbls, 17),
                InNhr,
                InRm,
                T2b,
                InIp,
                Fxr
            ]);
        false ->
            al_vec([
                xav_rt_tbl(RtTbls, 0, #{}),
                xav_rt_tbl(RtTbls, 1, #{}),
                xav_rt_tbl(RtTbls, 2, #{}),
                xav_rt_tbl(RtTbls, 3, #{}),
                xav_rt_tbl(RtTbls, 4, #{}),
                Mnhr,
                xav_rt_tbl(RtTbls, 6, nil),
                xav_rt_tbl(RtTbls, 7, nil),
                xav_rt_tbl(RtTbls, 8, nil),
                xav_rt_tbl(RtTbls, 9, nil),
                xav_rt_tbl(RtTbls, 10, nil),
                xav_rt_tbl(RtTbls, 11, nil),
                xav_rt_tbl(RtTbls, 12, nil),
                Mip,
                xav_rt_tbl(RtTbls, 14, nil),
                T2m,
                Rm,
                xav_rt_tbl(RtTbls, 17, nil),
                InNhr,
                InRm,
                T2b,
                InIp,
                Fxr
            ])
    end.

%% Verify one x86-64 AIR MIR function entry (stack balance, R1-R4, jump tables, CFI, and closure-environment roots).
% -spec xav_amir_verify_fn(any(), xai_str_set(), any(), xai_str_set()) -> any().
xav_amir_verify_fn(Fent, FnEntries, RtTbls, CodeLbls) ->
    Flen = case (is_list(Fent) andalso Fent =/= []) of
        true -> xav_list_len(Fent);
        false -> -1
    end,
    case (not ((Flen =:= 5) orelse (Flen =:= 6))) of
        true -> {values, nil, "malformed AIR MIR function entry", 0};
        false ->
            FnName = al_str(al_nth(0, Fent)),
            MetaNgc = al_nth(1, Fent),
            Ftbls = xav_amir_fn_rt_tbls(RtTbls, FnName),
            Icache = al_at(Ftbls, 9),
            IdxRes = case ((not (Icache =:= nil orelse Icache =:= [])) andalso maps:is_key(FnName, Icache)) of
                true -> maps:get(FnName, Icache, nil);
                false -> xav_index_fn(al_nth(4, Fent))
            end,
            N = al_nth(0, IdxRes),
            Imap = al_nth(1, IdxRes),
            Bmap = al_nth(2, IdxRes),
            Nb = al_nth(3, IdxRes),
            L2b = al_nth(4, IdxRes),
            Llist = al_nth(5, IdxRes),
            NeedPtr60 = al_nth(7, IdxRes),
            Cd0 = case al_truthy(NeedPtr60) of
                true -> 72057594037927936;
                false -> 0
            end,
            CfiP = case (not al_null(al_nth(8, IdxRes))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    begin
                        Ec = al_at(Ftbls, 10),
                        ((not (Ec =:= nil orelse Ec =:= [])) andalso maps:is_key(FnName, Ec))
                    end
            end,
            RootV = begin
                Er = al_at(Ftbls, 11),
                case (Er =:= nil orelse Er =:= []) of
                    true -> nil;
                    false -> al_map_get_or(Er, FnName, nil)
                end
            end,
            ReaderP = xav_amir_env_reader_p(FnName, Ftbls),
            Need = ((case al_truthy(al_nth(6, IdxRes)) of
    true -> 1;
    false -> 0
end bor case al_truthy(CfiP) of
    true -> 2;
    false -> 0
end) bor case al_truthy(ReaderP) of
    true -> 4;
    false -> 0
end),
            Am0 = case al_truthy(al_at(Ftbls, 18)) of
                true -> 0;
                false -> 4096
            end,
            In0 = case al_truthy(CfiP) of
                true ->
                    xav_amir_st_cfie(
                        xav_amir_mk_st(0, 0, 0, Am0, 0, 1515543125, 0, nil, 0, 0, #{}, #{}, 0, Cd0),
                        2049,
                        1024,
                        nil,
                        case al_truthy(ReaderP) of
                            true -> 4294967296;
                            false -> 0
                        end
                    );
                false -> xav_amir_mk_st(0, 0, 0, Am0, 0, 1515543125, 0, nil, 0, 0, #{}, #{}, 0, Cd0)
            end,
            {values, Vok, Vmsg, Vn} = case (Flen =:= 6) of
                true ->
                    {values, Jok, Jerr, JtblMap, Claimed} = xav_amir_build_jtbl_map(al_nth(5, Fent), L2b, FnName, #{}, #{}),
                    case (Jok =:= nil orelse Jok =:= []) of
                        true -> {values, nil, Jerr, N};
                        false ->
                            Cerr = xav_amir_check_unclaimed_jtbl_lbls(Llist, Claimed, FnName),
                            JspanMap = xav_amir_build_jspan_map(al_nth(5, Fent), #{}),
                            case (not (Cerr =:= nil orelse Cerr =:= [])) of
                                true -> {values, nil, Cerr, N};
                                false ->
                                    {values, Ok, Msg} = xav_amir_wl_run(
                                        Nb,
                                        Bmap,
                                        Imap,
                                        Llist,
                                        L2b,
                                        In0,
                                        FnName,
                                        MetaNgc,
                                        Ftbls,
                                        CodeLbls,
                                        true,
                                        JtblMap,
                                        JspanMap,
                                        xav_amir_copy_eq(N, Nb, Bmap, Imap, Llist, L2b, FnName, true, JtblMap),
                                        Need
                                    ),
                                    case al_truthy(Ok) of
                                        true -> {values, true, "OK", N};
                                        false -> {values, nil, Msg, N}
                                    end
                            end
                    end;
                false ->
                    {values, Ok_1, Msg_1} = xav_amir_wl_run(
                        Nb,
                        Bmap,
                        Imap,
                        Llist,
                        L2b,
                        In0,
                        FnName,
                        MetaNgc,
                        Ftbls,
                        CodeLbls,
                        nil,
                        #{},
                        #{},
                        xav_amir_copy_eq(N, Nb, Bmap, Imap, Llist, L2b, FnName, nil, #{}),
                        Need
                    ),
                    case al_truthy(Ok_1) of
                        true -> {values, true, "OK", N};
                        false -> {values, nil, Msg_1, N}
                    end
            end,
            case ((not al_truthy(Vok)) orelse (RootV =:= nil orelse RootV =:= [])) of
                true -> {values, Vok, Vmsg, Vn};
                false -> case is_list(RootV) of
                    true -> {values, nil, (FnName ++ RootV), Vn};
                    false -> case al_truthy(xav_env_ext_entry_p(FnName)) of
                        true -> {values, nil, (FnName ++ ": externally callable entry reads r10 as its closure environment on entry;" ++ " another unit can enter it without a verified environment"), Vn};
                        false -> case (RootV =:= 'wp-top') of
                            true -> {values, nil, (FnName ++ ": top-level function reads r10 as its closure environment on entry;" ++ " the host enters it through its static closure record"), Vn};
                            false -> {values, nil, (FnName ++ ": root entrypoint reads r10 as its closure environment on entry, but no verified" ++ " caller in this dump passes it one (no function that does not read r10 itself reaches it" ++ " through direct transfers or entry addresses)"), Vn}
                        end
                    end
                end
            end
    end.

%% Record the jump-table metadata names of `jtbls` (function `fname`) in `owners`: (values owners err), err the first
%% table name already defined by any function.
% -spec xav_amir_dup_jtbl_names(any(), string(), xai_str_str_map()) -> any().
xav_amir_dup_jtbl_names(Jtbls, Fname, Owners) ->
    case (not (is_list(Jtbls) andalso Jtbls =/= [])) of
        true -> {values, Owners, nil};
        false -> case (not (al_pairp(al_car(Jtbls)) andalso is_list(al_car(al_car(Jtbls))))) of
            true -> xav_amir_dup_jtbl_names(al_cdr(Jtbls), Fname, Owners);
            false -> K = al_car(al_car(Jtbls)),
            case maps:is_key(K, Owners) of
                true -> {values, Owners, (Fname ++ ": jump table " ++ K ++ " already defined by " ++ maps:get(K, Owners, nil))};
                false -> xav_amir_dup_jtbl_names(al_cdr(Jtbls), Fname, al_put(Owners, K, ("table of " ++ Fname)))
            end
        end
    end.

%% Fold xav-amir-dup-jtbl-names over every function entry `(fn-lbl meta-ngc bytes noguard insts [jtbls])`.
% -spec xav_amir_dup_jtbl_fns(list(), xai_str_str_map()) -> any().
xav_amir_dup_jtbl_fns(Fents, Owners) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> {values, Owners, nil};
        false ->
            Fe = al_car(Fents),
            case ((is_list(Fe) andalso Fe =/= []) andalso (xav_list_len(Fe) =:= 6)) of
                true ->
                    {values, O1, Err} = xav_amir_dup_jtbl_names(al_nth(5, Fe), al_str(al_nth(0, Fe)), Owners),
                    case (Err =:= nil orelse Err =:= []) of
                        true -> xav_amir_dup_jtbl_fns(al_cdr(Fents), O1);
                        false -> {values, O1, Err}
                    end;
                false -> xav_amir_dup_jtbl_fns(al_cdr(Fents), Owners)
            end
    end.

%% Build the set of all defined function entry labels in a MIR dump so direct call/tailcall targets can be validated.
% -spec xav_amir_collect_entries(list(), xai_str_set()) -> xai_str_set().
xav_amir_collect_entries(Fents, M) ->
    case (Fents =:= nil orelse Fents =:= []) of
        true -> M;
        false ->
            Fe = al_car(Fents),
            Nm = case (is_list(Fe) andalso Fe =/= []) of
                true -> al_str(al_nth(0, Fe));
                false -> nil
            end,
            xav_amir_collect_entries(
                al_cdr(Fents),
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> M;
                    false -> al_put(M, xav_lbl_key(Nm), true)
                end
            )
    end.

%% Verify every lowered x86-64 MIR function in a module dump, accumulating total function and instruction counts.
% -spec xav_amir_verify_fns_loop(list(), xai_str_set(), any(), xai_str_set(), integer(), integer()) -> any().
xav_amir_verify_fns_loop(Fents, FnEntries, RtTbls, CodeLbls, Nf, Ni) ->
    case (Fents =:= nil orelse Fents =:= []) of
        true -> {values, true, "OK", Nf, Ni};
        false ->
            {values, Ok, Msg, Cnt} = xav_amir_verify_fn(al_car(Fents), FnEntries, RtTbls, CodeLbls),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Msg, Nf, Ni};
                false ->
                    xav_amir_verify_fns_loop(
                        al_cdr(Fents),
                        FnEntries,
                        RtTbls,
                        CodeLbls,
                        al_wrap((Nf + 1)),
                        al_wrap((Ni + Cnt))
                    )
            end
    end.

%% Analysis 0 (shape) fused with the label pre-passes in ONE traversal of the instruction stream `insts` of function
%% `fname` (each pass over the parsed dump is memory-bound, so one walk replaces four): every IR instruction must be a
%% proper list headed by a fixnum opcode in 0..242, checked before any later pass reads an operand, so a malformed dump
%% (empty instruction, non-numeric or BigInt opcode, vector, dotted stream) is rejected with a diagnostic instead of
%% crashing. Each label `(0 lbl)` joins the dump's code labels `code-lbls`, the label owners `owners` (a string or
%% numeric label some function already defines, in its stream or as a metadata jump table, is `dup-err`, the first
%% one) and, as a well-formed 2-element label, the function's local labels `ll`. Returns
%% (values shape-err code-lbls owners dup-err ll).
% local
% -spec xav_amir_pre_insts(any(), integer(), string(), xai_str_set(), xai_str_str_map(), any(), xai_str_set()) -> any().
xav_amir_pre_insts(Insts, Idx, Fname, CodeLbls, Owners, DupErr, Ll) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> {values, nil, CodeLbls, Owners, DupErr, Ll};
        false -> case (not (is_list(Insts) andalso Insts =/= [])) of
            true -> {values, (Fname ++ ": instruction stream is not a proper list"), CodeLbls, Owners, DupErr, Ll};
            false -> Ins = al_car(Insts),
            Alen = case (is_list(Ins) andalso Ins =/= []) of
                true -> xav_list_len(Ins);
                false -> -1
            end,
            case (not ((Alen > 0) andalso
                is_number(al_car(Ins)) andalso
                (al_car(Ins) >= 0) andalso
                (al_car(Ins) =< 272))) of
                true -> {values, (Fname ++ "@" ++ al_str(Idx) ++ ": malformed IR instruction (expected a proper list headed by an opcode 0..272): " ++ al_str(Ins)), CodeLbls, Owners, DupErr, Ll};
                false -> case ((not (al_car(Ins) =:= 0)) orelse (Alen < 2)) of
                    true -> xav_amir_pre_insts(al_cdr(Insts), al_wrap((Idx + 1)), Fname, CodeLbls, Owners, DupErr, Ll);
                    false -> L = xav_i1(Ins),
                    K = xav_lbl_key(L),
                    Named = (is_list(L) orelse is_number(L)),
                    Dup1 = case (not (DupErr =:= nil orelse DupErr =:= [])) of
                        true -> DupErr;
                        false -> case (al_truthy(Named) andalso maps:is_key(K, Owners)) of
                            true -> (Fname ++ ": duplicate label definition " ++ al_str(L) ++ " (already defined by " ++ maps:get(K, Owners, nil) ++ ")");
                            false -> nil
                        end
                    end,
                    xav_amir_pre_insts(
                        al_cdr(Insts),
                        al_wrap((Idx + 1)),
                        Fname,
                        al_put(CodeLbls, K, true),
                        case (al_truthy(Named) andalso (Dup1 =:= nil orelse Dup1 =:= [])) of
                            true -> al_put(Owners, K, Fname);
                            false -> Owners
                        end,
                        Dup1,
                        case ((Alen =:= 2) andalso al_truthy(xav_lbl_operand_ok_p(L))) of
                            true -> al_put(Ll, K, true);
                            false -> Ll
                        end
                    )
                end
            end
        end
    end.

%% True when `xs` is a proper list of label strings.
% -spec xav_amir_jtbl_strs_ok_p(any()) -> boolean().
xav_amir_jtbl_strs_ok_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (not is_list(al_car(Xs))) of
                true -> nil;
                false -> xav_amir_jtbl_strs_ok_p(al_cdr(Xs))
            end
        end
    end.

%% Structural check of the optional 6th element `(jtbls)` on an AIR MIR function entry: nil or a proper list of
%% `(jtbl-lbl tgt1 ...)` entries where `jtbl-lbl` starts with `xjtbl_` and every target is a string.
% -spec xav_amir_jtbls_shape_err(any(), string()) -> any().
xav_amir_jtbls_shape_err(Jtbls, FnName) ->
    case (Jtbls =:= nil orelse Jtbls =:= []) of
        true -> nil;
        false -> case (not (is_list(Jtbls) andalso Jtbls =/= [])) of
            true -> (FnName ++ ": malformed AIR MIR jump-table metadata (expected proper list)");
            false -> Jt = al_car(Jtbls),
            case ((is_list(Jt) andalso Jt =/= []) andalso
                (xav_list_len(Jt) >= 2) andalso
                is_list(al_car(Jt)) andalso
                al_truthy(xav_str_starts_with_p(al_car(Jt), "xjtbl_")) andalso
                al_truthy(xav_amir_jtbl_strs_ok_p(al_cdr(Jt)))) of
                true -> xav_amir_jtbls_shape_err(al_cdr(Jtbls), FnName);
                false -> (FnName ++ ": malformed AIR MIR jump-table entry: " ++ al_str(Jt))
            end
        end
    end.

%% Shape check (meta-ngc in 0..2147483647, then every instruction, then the jump-table metadata) and label pre-passes
%% (xav-amir-pre-insts) over every 5- or 6-element function entry `(fn-lbl meta-ngc bytes noguard insts [jtbls])`, so a
%% BigInt/string field can never reach the fixnum-only pre-passes or step pass; every named entry's own label joins
%% `code-lbls`. Returns (values shape-err code-lbls dup-err llmaps), `llmaps` the local label maps in entry order (nil
%% for a malformed entry); after a shape error the other results are not used.
% local
% -spec xav_amir_pre_fns(any(), xai_str_set(), xai_str_str_map(), any(), list()) -> any().
xav_amir_pre_fns(Fents, CodeLbls, Owners, DupErr, Lls) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> {values, nil, CodeLbls, DupErr, lists:reverse(Lls)};
        false ->
            Fe = al_car(Fents),
            Flen = case (is_list(Fe) andalso Fe =/= []) of
                true -> xav_list_len(Fe);
                false -> -1
            end,
            Cl0 = case ((is_list(Fe) andalso Fe =/= []) andalso (not al_null(al_nth(0, Fe)))) of
                true -> al_put(CodeLbls, xav_lbl_key(al_str(al_nth(0, Fe))), true);
                false -> CodeLbls
            end,
            case (not ((Flen =:= 5) orelse (Flen =:= 6))) of
                true -> xav_amir_pre_fns(al_cdr(Fents), Cl0, Owners, DupErr, al_cons(nil, Lls));
                false ->
                    Ngc = al_nth(1, Fe),
                    Fname = al_str(al_nth(0, Fe)),
                    case (not (is_number(Ngc) andalso (Ngc >= 0) andalso (Ngc =< 2147483647))) of
                        true -> {values, (Fname ++ ": malformed AIR MIR function entry (meta-ngc must be an integer 0..2147483647): " ++ al_str(Ngc)), Cl0, DupErr, nil};
                        false ->
                            {values, Ie, Cl1, Own1, Dup1, Ll} = xav_amir_pre_insts(al_nth(4, Fe), 0, Fname, Cl0, Owners, DupErr, #{}),
                            Je = case ((Ie =:= nil orelse Ie =:= []) andalso (Flen =:= 6)) of
                                true -> xav_amir_jtbls_shape_err(al_nth(5, Fe), Fname);
                                false -> nil
                            end,
                            case ((not (Ie =:= nil orelse Ie =:= [])) orelse (not (Je =:= nil orelse Je =:= []))) of
                                true ->
                                    {values, case (Ie =:= nil orelse Ie =:= []) of
    true -> Je;
    false -> Ie
end, Cl1, Dup1, nil};
                                false -> xav_amir_pre_fns(al_cdr(Fents), Cl1, Own1, Dup1, al_cons(Ll, Lls))
                            end
                    end
            end
    end.

%% Structural pre-check of an (xa-air-mir-dump[-v2] mode air-h air-l mir-fns [rt-air]) form before any pass reads it,
%% fused with the MIR label pre-passes (xav-amir-pre-fns): (values shape-err code-lbls dup-err llmaps), shape-err nil or
%% the diagnostic for a wrong element count (5, or 6 for `-v2`), a `-v2` entry without its evidence element, or a
%% malformed MIR function entry / instruction stream, dup-err nil or the first label
%% defined twice (xav-amir-dup-jtbl-fns records every metadata jump table first; a dotted function list, which
%% xav-verify-air-form-rt rejects before any duplicate is reported, skips it). Every label of a dump must name
%% exactly one place: the direct ELF assembler keeps one label table for the whole program and lets a later definition
%% silently overwrite an earlier one (xa-lbl-put), so a label defined twice would send direct calls, jumps and table
%% words to code this verifier only checked elsewhere or never.
xav_amir_dump_pre(Form) ->
    case (not al_truthy(xav_mir_dump_len_ok_p(xav_mir_dump_root_of(Form, "x64"), Form))) of
        true -> {values, "malformed xa-air-mir-dump (expected 5 elements, or 6 for -v2)", #{}, nil, nil};
        false -> case (al_null(al_nth(2, Form)) andalso al_null(al_nth(3, Form)) andalso al_null(al_nth(4, Form))) of
            true -> {values, "empty xa-air-mir-dump (no AIR or MIR input)", #{}, nil, nil};
            false -> case (not al_null(xav_mir_dump_form_ev_err(Form, "x64"))) of
                true -> {values, ("[" ++ al_str(al_nth(1, Form)) ++ " MIR] " ++ al_str(xav_mir_dump_form_ev_err(Form, "x64"))), #{}, nil, nil};
                false -> {values, Owners0, Jerr} = case (xav_list_len(al_nth(4, Form)) < 0) of
                    true -> {values, #{}, nil};
                    false -> xav_amir_dup_jtbl_fns(xav_mir_dump_strip_ev_fns(al_nth(4, Form)), #{})
                end,
                {values, E, CodeLbls, DupErr, Llmaps} = xav_amir_pre_fns(xav_mir_dump_strip_ev_fns(al_nth(4, Form)), #{}, Owners0, Jerr, nil),
                {values, case (E =:= nil orelse E =:= []) of
    true -> nil;
    false -> ("[" ++ al_str(al_nth(1, Form)) ++ " MIR] " ++ E)
end, CodeLbls, DupErr, Llmaps}
            end
        end
    end.

%% Verify either an (air-module ...) OR a full (xa-air-mir-dump[-v2] ...) using pre-built runtime tables.
% -spec xav_verify_air_form_rt(any(), any()) -> any().
xav_verify_air_form_rt(Form, RtTbls) ->
    case (not (is_list(Form) andalso Form =/= [])) of
        true -> {values, nil, "AIR dump root must be a list", 0, 0, 0};
        false -> case (xav_air_id(al_car(Form)) =:= "air-module") of
            true -> {values, Ok, Msg, Nf} = xav_air_verify_mod(Form),
            {values, Ok, Msg, Nf, 0, 0};
            false -> case (al_pairp(xav_mir_dump_root_of(Form, "x64")) andalso (xav_list_len(Form) =:= 6)) of
                true -> {values, nil, "rt-air-v1 requires linked-image verification with --image", 0, 0, 0};
                false -> case al_pairp(xav_mir_dump_root_of(Form, "x64")) of
                    true -> {values, Serr, CodeLbls, DupErr, Llmaps} = xav_amir_dump_pre(Form),
                    case (not (Serr =:= nil orelse Serr =:= [])) of
                        true -> {values, nil, Serr, 0, 0, 0};
                        false ->
                            Mode = al_nth(1, Form),
                            Hmod = al_nth(2, Form),
                            Lmod = al_nth(3, Form),
                            MirFns = xav_mir_dump_strip_ev_fns(al_nth(4, Form)),
                            {values, OkH, MsgH, NfH} = case (Hmod =:= nil orelse Hmod =:= []) of
                                true -> {values, true, "OK", 0};
                                false -> xav_air_verify_mod_opts(Hmod, (MirFns =:= nil orelse MirFns =:= []))
                            end,
                            case (OkH =:= nil orelse OkH =:= []) of
                                true -> {values, nil, ("[" ++ al_str(Mode) ++ " AIR-H] " ++ MsgH), 0, 0, 0};
                                false ->
                                    {values, OkL, MsgL, NfL} = case (Lmod =:= nil orelse Lmod =:= []) of
                                        true -> {values, true, "OK", 0};
                                        false -> xav_air_verify_mod_opts(Lmod, (MirFns =:= nil orelse MirFns =:= []))
                                    end,
                                    case (OkL =:= nil orelse OkL =:= []) of
                                        true -> {values, nil, ("[" ++ al_str(Mode) ++ " AIR-L] " ++ MsgL), NfH, 0, 0};
                                        false -> case ((not (MirFns =:= nil orelse MirFns =:= [])) andalso (xav_list_len(MirFns) < 0)) of
                                            true -> {values, nil, ("[" ++ al_str(Mode) ++ " MIR] malformed mir-fns list (dotted tail)"), al_wrap((NfH + NfL)), 0, 0};
                                            false -> FnEntries = xav_amir_collect_entries(MirFns, #{}),
                                            StrictP = xav_rt_strict_unpriv_p(RtTbls),
                                            Bopts = (case al_truthy(xav_rt_image_fpx_p(RtTbls)) of
    true -> 1;
    false -> 0
end bor case al_truthy(xav_rt_allow_priv_isa_p(RtTbls)) of
    true -> 2;
    false -> 0
end),
                                            D4aErr = case ((not al_truthy(StrictP)) andalso
                                                ((not (Hmod =:= nil orelse Hmod =:= [])) orelse (not (Lmod =:= nil orelse Lmod =:= [])))) of
                                                true -> xav_amir_check_unpriv_d4a_fns(MirFns);
                                                false -> nil
                                            end,
                                            case (not (D4aErr =:= nil orelse D4aErr =:= [])) of
                                                true -> {values, nil, ("[" ++ al_str(Mode) ++ " MIR] " ++ D4aErr), al_wrap((NfH + NfL)), 0, 0};
                                                false ->
                                                    {values, BErr, FnAmasks, FnMvmin, Icache, EnvCallers, EnvRoots, EnvExt} = case ((MirFns =:= nil orelse MirFns =:= []) orelse (not (DupErr =:= nil orelse DupErr =:= []))) of
                                                        true -> {values, nil, #{}, #{}, #{}, #{}, #{}, #{}};
                                                        false -> xav_amir_compute_interproc(MirFns, Llmaps, [FnEntries, CodeLbls, StrictP, Bopts])
                                                    end,
                                                    FnMvmin1 = case ((not (MirFns =:= nil orelse MirFns =:= [])) andalso
                                                        (DupErr =:= nil orelse DupErr =:= []) andalso
                                                        (BErr =:= nil orelse BErr =:= [])) of
                                                        true -> xav_t2_seed_raw_mv_mvmin(al_nth(4, Form), Lmod, FnMvmin, Icache);
                                                        false -> FnMvmin
                                                    end,
                                                    MirNhr = case ((not (MirFns =:= nil orelse MirFns =:= [])) andalso
                                                        (DupErr =:= nil orelse DupErr =:= []) andalso
                                                        (BErr =:= nil orelse BErr =:= [])) of
                                                        true -> xav_amir_compute_nhr_set(MirFns, xav_rt_tbl(RtTbls, 0, #{}), Icache);
                                                        false -> #{}
                                                    end,
                                                    MirIpra = case ((not (MirFns =:= nil orelse MirFns =:= [])) andalso
                                                        (DupErr =:= nil orelse DupErr =:= []) andalso
                                                        (BErr =:= nil orelse BErr =:= [])) of
                                                        true -> xav_amir_compute_ipra(MirFns, MirNhr, Icache);
                                                        false -> #{}
                                                    end,
                                                    FnFxret = case ((not (MirFns =:= nil orelse MirFns =:= [])) andalso
                                                        (DupErr =:= nil orelse DupErr =:= []) andalso
                                                        (BErr =:= nil orelse BErr =:= [])) of
                                                        true -> xav_amir_compute_fxret(MirFns, Icache);
                                                        false -> #{}
                                                    end,
                                                    DumpNoTc = case ((not (MirFns =:= nil orelse MirFns =:= [])) andalso
                                                        (DupErr =:= nil orelse DupErr =:= []) andalso
                                                        (BErr =:= nil orelse BErr =:= [])) of
                                                        true -> xav_amir_dump_no_tc_p(MirFns);
                                                        false -> nil
                                                    end,
                                                    Tbls = al_vec([
                                                        xav_rt_tbl(RtTbls, 0, #{}),
                                                        xav_rt_tbl(RtTbls, 1, #{}),
                                                        xav_rt_tbl(RtTbls, 2, #{}),
                                                        xav_rt_tbl(RtTbls, 3, #{}),
                                                        xav_rt_tbl(RtTbls, 4, #{}),
                                                        MirNhr,
                                                        StrictP,
                                                        FnAmasks,
                                                        FnMvmin1,
                                                        Icache,
                                                        EnvCallers,
                                                        EnvRoots,
                                                        EnvExt,
                                                        MirIpra,
                                                        DumpNoTc,
                                                        xav_t2_in_bytes_map(al_nth(4, Form), Lmod, #{}),
                                                        xav_t2_raw_mv_set(al_nth(4, Form), Lmod),
                                                        nil,
                                                        nil,
                                                        nil,
                                                        0,
                                                        nil,
                                                        FnFxret
                                                    ]),
                                                    {values, OkM, MsgM, MFns, MInsts} = case (MirFns =:= nil orelse MirFns =:= []) of
                                                        true -> {values, true, "OK", 0, 0};
                                                        false -> case (not (DupErr =:= nil orelse DupErr =:= [])) of
                                                            true -> {values, nil, DupErr, 0, 0};
                                                            false -> case (not (BErr =:= nil orelse BErr =:= [])) of
                                                                true -> {values, nil, BErr, 0, 0};
                                                                false -> xav_amir_verify_fns_loop(MirFns, FnEntries, Tbls, CodeLbls, 0, 0)
                                                            end
                                                        end
                                                    end,
                                                    case (OkM =:= nil orelse OkM =:= []) of
                                                        true ->
                                                            {values, nil, case ((not (DupErr =:= nil orelse DupErr =:= [])) orelse (not (BErr =:= nil orelse BErr =:= []))) of
    true -> ("[" ++ al_str(Mode) ++ " MIR] " ++ MsgM);
    false -> xav_amir_mir_fail_msg(MirFns, FnEntries, Tbls, CodeLbls, Form, Lmod, al_str(Mode), MsgM)
end, al_wrap((NfH + NfL)), MFns, MInsts};
                                                        false ->
                                                            V2P = (al_nth(1, xav_mir_dump_root_of(Form, "x64")) =:= 2),
                                                            {values, OkT2, MsgT2} = xav_x64_tier2_verify_mod(al_nth(4, Form), Lmod, V2P),
                                                            case (OkT2 =:= nil orelse OkT2 =:= []) of
                                                                true -> {values, nil, ("[" ++ al_str(Mode) ++ " MIR-T2] " ++ MsgT2), al_wrap((NfH + NfL)), MFns, MInsts};
                                                                false -> {values, true, "OK", al_wrap((NfH + NfL)), MFns, MInsts}
                                                            end
                                                    end
                                            end
                                        end
                                    end
                            end
                    end;
                    false -> {values, nil, ("unknown AIR dump head: " ++ al_str(al_car(Form))), 0, 0, 0}
                end
            end
        end
    end.

%% The error to report when the x86-64 MIR functions `mir-fns` of dump `form` failed verification with `tbls` and `msg`
%% (`mode` tags it): the Tier-2 evidence error (xav-x64-tier2-verify-mod over `lmod`) when the functions verify with the
%% stack read guard off (rt-tbls slot 17) and that evidence fails, as the guard only rejects what every other rule
%% accepts and so must not hide a Tier-2 diagnostic; else `msg` itself as an MIR error.
% local
% -spec xav_amir_mir_fail_msg(any(), any(), any(), any(), any(), any(), string(), string()) -> string().
xav_amir_mir_fail_msg(MirFns, FnEntries, Tbls, CodeLbls, Form, Lmod, Mode, Msg) ->
    {values, OkG, _Mg, _Gf, _Gi} = xav_amir_verify_fns_loop(
        MirFns,
        FnEntries,
        case (is_tuple(Tbls) andalso element(1, Tbls) =:= al_vec) of
            true -> al_put(Tbls, 17, true);
            false -> (Tbls ++ [true])
        end,
        CodeLbls,
        0,
        0
    ),
    case (not al_truthy(OkG)) of
        true -> ("[" ++ Mode ++ " MIR] " ++ Msg);
        false ->
            {values, OkT2, MsgT2} = xav_x64_tier2_verify_mod(
                al_nth(4, Form),
                Lmod,
                (al_nth(1, xav_mir_dump_root_of(Form, "x64")) =:= 2)
            ),
            case al_truthy(OkT2) of
                true -> ("[" ++ Mode ++ " MIR] " ++ Msg);
                false -> ("[" ++ Mode ++ " MIR-T2] " ++ MsgT2)
            end
    end.

%% Verify the parsed forms of one dump file: exactly one dump form, since a trailing form would never be verified.
% -spec xav_verify_air_forms_rt(list(), any(), string()) -> {boolean(), string(), integer(), integer(), integer()}.
xav_verify_air_forms_rt(Forms, RtTbls, What) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, nil, ("empty AIR file: " ++ What), 0, 0, 0};
        false -> case (not al_null(al_cdr(Forms))) of
            true -> {values, nil, ("unexpected top-level forms after the AIR dump in " ++ What), 0, 0, 0};
            false -> xav_verify_air_form_rt(al_car(Forms), RtTbls)
        end
    end.

%% Read, parse (pure `try-parse-lisp`), and verify an `.airdump` S-expression file using pre-built runtime tables.
% !caps: (!fs-ro !try)
% -spec xav_verify_air_file_rt(string(), any()) -> {boolean(), string(), integer(), integer(), integer()}.
xav_verify_air_file_rt(AirPath, RtTbls) ->
    case (not al_truthy(xav_file_exists_p(AirPath))) of
        true -> {values, nil, ("AIR file not found: " ++ AirPath), 0, 0, 0};
        false ->
            Rf = al_try(fun() -> read_file(AirPath) end),
            case (not ((is_tuple(Rf) andalso element(1, Rf) =:= al_vec) andalso (al_at(Rf, 0) =:= ok))) of
                true -> {values, nil, ("AIR parse error in " ++ AirPath ++ ": " ++ al_str(al_at(Rf, 1))), 0, 0, 0};
                false ->
                    Pr = al_try_parse_lisp(al_at(Rf, 1)),
                    case (not ((is_tuple(Pr) andalso element(1, Pr) =:= al_vec) andalso (al_at(Pr, 0) =:= ok))) of
                        true -> {values, nil, ("AIR parse error in " ++ AirPath ++ ": " ++ al_str(al_at(Pr, 1))), 0, 0, 0};
                        false -> xav_verify_air_forms_rt(al_at(Pr, 1), RtTbls, AirPath)
                    end
            end
    end.

%% Dump `-O2` AIR-H/AIR-L/MIR (running GC slot counts, xa-be-x64-gcd) for one source and verify it with pre-built
%% runtime tables, like xav-verify-lisp-air-rt.
% !caps: (!fs-ro !exec !try)
% -spec xav_verify_lisp_air_o2_rt(string(), string(), string(), string(), any()) -> any().
xav_verify_lisp_air_o2_rt(Comp, LispPath, Td, Tag, RtTbls) ->
    Ap = xav_path_join(Td, (Tag ++ ".airdump")),
    {values, OkD, MsgD} = xav_run_cmd(
        [Comp, "--call", "xa-dump-air-mir-o2-to", "--aln-file-arg", LispPath, "--arg", Ap],
        ("dump-air-o2 " ++ Tag)
    ),
    case (OkD =:= nil orelse OkD =:= []) of
        true -> {values, nil, MsgD, 0, 0, 0};
        false -> xav_verify_air_file_rt(Ap, RtTbls)
    end.

%% Dump and verify a `.aln` source file under AIR or M4b using pre-built runtime tables.
% !caps: (!fs-ro !exec !try)
% -spec xav_verify_lisp_air_rt(string(), string(), string(), string(), boolean(), any()) -> any().
xav_verify_lisp_air_rt(Comp, LispPath, Td, Tag, M4bP, RtTbls) ->
    Ap = xav_path_join(Td, (Tag ++ ".airdump")),
    FnName = case al_truthy(M4bP) of
        true -> "xa-dump-air-m4b-mir-to";
        false -> "xa-dump-air-mir-to"
    end,
    {values, OkD, MsgD} = xav_run_cmd([Comp, "--call", FnName, "--aln-file-arg", LispPath, "--arg", Ap], ("dump-air " ++ Tag)),
    case (OkD =:= nil orelse OkD =:= []) of
        true -> {values, nil, MsgD, 0, 0, 0};
        false -> xav_verify_air_file_rt(Ap, RtTbls)
    end.

%% True when `v` is an exact integer (never f64) whose low 3 bits are zero (a tagged fixnum / 8-byte aligned offset).
% local
% -spec xav_fxret_imm8_p(any()) -> boolean().
xav_fxret_imm8_p(V) ->
    (is_number(V) andalso (not is_float(V)) andalso (al_mod(V, 8) =:= 0)).

%% True when GPR `r` (0..15) is marked proven low-3-bits-zero in 16-bit mask `fxm`.
% local
% -spec xav_fxret_has_p(integer(), any()) -> boolean().
xav_fxret_has_p(Fxm, R) ->
    case al_truthy(fixnump(R)) of
        true ->
            ((R >= 0) andalso (R < 16) andalso (not ((Fxm band xav_bitm(R)) =:= 0)));
        false -> nil
    end.

%% Set GPR `r`'s bit in `fxm`, never marking rsp (4) or rbp (5) as fixnums.
% local
% -spec xav_fxret_set(integer(), any()) -> integer().
xav_fxret_set(Fxm, R) ->
    case (al_truthy(fixnump(R)) andalso
        (R >= 0) andalso
        (R < 16) andalso
        (not (R =:= 4)) andalso
        (not (R =:= 5))) of
        true -> (Fxm bor xav_bitm(R));
        false -> Fxm
    end.

%% Step `fxm` across one non-call MIR instruction (fail closed via xav-gpr-write-superset on every unmodeled opcode).
% local
% -spec xav_fxret_step_noncall(list(), integer()) -> integer().
xav_fxret_step_noncall(Ins, Fxm) ->
    Op = al_car(Ins),
    Base = (Fxm band ((xav_gpr_write_superset(Ins) bxor 65535) band 65535)),
    case Op of
        1 -> case al_truthy(xav_fxret_has_p(Fxm, xav_i2(Ins))) of
            true -> xav_fxret_set(Base, xav_i1(Ins));
            false -> Base
        end;
        4 -> case al_truthy(xav_fxret_imm8_p(xav_i2(Ins))) of
            true -> xav_fxret_set(Base, xav_i1(Ins));
            false -> Base
        end;
        163 -> D = xav_i1(Ins),
        S = xav_i2(Ins),
        case ((D =:= S) orelse
            (al_truthy(xav_fxret_has_p(Fxm, D)) andalso al_truthy(xav_fxret_has_p(Fxm, S)))) of
            true -> xav_fxret_set(Base, D);
            false -> Base
        end;
        AlCase_1 when AlCase_1 =:= 23; AlCase_1 =:= 25 -> case (al_truthy(xav_fxret_has_p(Fxm, xav_i1(Ins))) andalso
            al_truthy(xav_fxret_has_p(Fxm, xav_i2(Ins)))) of
            true -> xav_fxret_set(Base, xav_i1(Ins));
            false -> Base
        end;
        AlCase_2 when AlCase_2 =:= 24; AlCase_2 =:= 27 -> D_1 = xav_i1(Ins),
        S_1 = xav_i2(Ins),
        case ((D_1 =:= S_1) orelse
            (al_truthy(xav_fxret_has_p(Fxm, D_1)) andalso al_truthy(xav_fxret_has_p(Fxm, S_1)))) of
            true -> xav_fxret_set(Base, D_1);
            false -> Base
        end;
        26 -> case (al_truthy(xav_fxret_has_p(Fxm, xav_i1(Ins))) orelse
            al_truthy(xav_fxret_has_p(Fxm, xav_i2(Ins)))) of
            true -> xav_fxret_set(Base, xav_i1(Ins));
            false -> Base
        end;
        AlCase_3 when AlCase_3 =:= 11; AlCase_3 =:= 12; AlCase_3 =:= 32; AlCase_3 =:= 33 -> case (al_truthy(xav_fxret_has_p(Fxm, xav_i1(Ins))) andalso al_truthy(xav_fxret_imm8_p(xav_i2(Ins)))) of
            true -> xav_fxret_set(Base, xav_i1(Ins));
            false -> Base
        end;
        31 -> case (al_truthy(xav_fxret_has_p(Fxm, xav_i1(Ins))) orelse al_truthy(xav_fxret_imm8_p(xav_i2(Ins)))) of
            true -> xav_fxret_set(Base, xav_i1(Ins));
            false -> Base
        end;
        34 -> Sh = xav_i2(Ins),
        case (al_truthy(xav_fxret_has_p(Fxm, xav_i1(Ins))) orelse
            (al_truthy(fixnump(Sh)) andalso ((Sh band 63) >= 3))) of
            true -> xav_fxret_set(Base, xav_i1(Ins));
            false -> Base
        end;
        56 -> case al_truthy(xav_fxret_has_p(Fxm, xav_i2(Ins))) of
            true -> xav_fxret_set(Base, xav_i1(Ins));
            false -> Base
        end;
        AlCase_4 when AlCase_4 =:= 57; AlCase_4 =:= 61 -> case al_truthy(xav_fxret_has_p(Fxm, xav_i1(Ins))) of
            true -> xav_fxret_set(Base, xav_i1(Ins));
            false -> Base
        end;
        76 -> case (al_truthy(xav_fxret_has_p(Fxm, xav_i2(Ins))) andalso
            al_truthy(xav_fxret_has_p(Fxm, xav_i3(Ins)))) of
            true -> xav_fxret_set(Base, xav_i2(Ins));
            false -> Base
        end;
        77 -> case (al_truthy(xav_fxret_has_p(Fxm, xav_i2(Ins))) orelse al_truthy(xav_fxret_imm8_p(xav_i3(Ins)))) of
            true -> xav_fxret_set(Base, xav_i1(Ins));
            false -> Base
        end;
        14 -> case (al_truthy(xav_fxret_has_p(Fxm, xav_i2(Ins))) andalso al_truthy(xav_fxret_imm8_p(xav_i3(Ins)))) of
            true -> xav_fxret_set(Base, xav_i1(Ins));
            false -> Base
        end;
        148 -> Sc = xav_i4(Ins),
        case (al_truthy(xav_fxret_has_p(Fxm, xav_i2(Ins))) andalso
            al_truthy(xav_fxret_imm8_p(xav_i5(Ins))) andalso
            al_truthy(fixnump(Sc)) andalso
            ((Sc >= 3) orelse al_truthy(xav_fxret_has_p(Fxm, xav_i3(Ins))))) of
            true -> xav_fxret_set(Base, xav_i1(Ins));
            false -> Base
        end;
        _ -> Base
    end.

%% Execute basic block `[i, e)` under candidate fixnum-return set `fxset`: `(values trap-p fxm-out deps)`.
% local
% -spec xav_fxret_exec_blk(integer(), integer(), xai_inst_vec(), integer(), xai_str_set(), list()) -> {boolean(), integer(), list()}.
xav_fxret_exec_blk(I, E, Imap, Fxm, Fxset, Deps) ->
    case (I >= E) of
        true -> {values, nil, Fxm, Deps};
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case (Op =:= 9) of
                true -> Tgt = xav_i1(Ins),
                case al_truthy(xav_trap_label_p(Tgt)) of
                    true -> {values, true, 0, Deps};
                    false -> case (Tgt =:= "rt_x64_wr_slow") of
                        true -> xav_fxret_exec_blk(al_wrap((I + 1)), E, Imap, (Fxm band 62463), Fxset, Deps);
                        false -> case al_truthy(xav_rt_fx_ret_p(Tgt)) of
                            true -> xav_fxret_exec_blk(al_wrap((I + 1)), E, Imap, ((Fxm band 49160) bor 1), Fxset, Deps);
                            false -> case (is_list(Tgt) andalso
                                (not al_truthy(xav_str_ends_with_p(Tgt, "$f64"))) andalso
                                (not al_truthy(xav_str_starts_with_p(Tgt, "rt_"))) andalso
                                maps:is_key(xav_norm_callee_fn(Tgt), Fxset)) of
                                true -> Nt = xav_norm_callee_fn(Tgt),
                                xav_fxret_exec_blk(al_wrap((I + 1)), E, Imap, ((Fxm band 49160) bor 1), Fxset, al_cons(Nt, Deps));
                                false -> xav_fxret_exec_blk(al_wrap((I + 1)), E, Imap, (Fxm band 49160), Fxset, Deps)
                            end
                        end
                    end
                end;
                false -> case (Op =:= 59) of
                    true -> xav_fxret_exec_blk(al_wrap((I + 1)), E, Imap, (Fxm band 49160), Fxset, Deps);
                    false -> xav_fxret_exec_blk(al_wrap((I + 1)), E, Imap, xav_fxret_step_noncall(Ins, Fxm), Fxset, Deps)
                end
            end
    end.

%% Detect `[(25 r r2)] (13|31 r 7) [(140 cc f) (141 f)] (5|6 "e"|"ne" tgt)` at end of `[s, e)`: `(values zf-blk add-m)`.
% local
% -spec xav_fxret_guard_edge(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer(), integer()) -> {integer(), integer()}.
xav_fxret_guard_edge(Imap, S, E, L2b, Fall, Nb) ->
    I0 = al_wrap((E - 1)),
    case (I0 =< S) of
        true -> {values, -1, 0};
        false ->
            Last = al_at(Imap, I0),
            Lop = al_car(Last),
            case (not ((Lop =:= 5) orelse (Lop =:= 6))) of
                true -> {values, -1, 0};
                false ->
                    Cc = xav_i1(Last),
                    Tgt = xav_i2(Last),
                    Tb = al_map_get_or(L2b, xav_lbl_key(Tgt), -1),
                    ZfBlk = case (Tb =:= Fall) of
                        true -> -1;
                        false -> case (Cc =:= "e") of
                            true -> Tb;
                            false -> case (Cc =:= "ne") of
                                true -> case (Fall < Nb) of
                                    true -> Fall;
                                    false -> -1
                                end;
                                false -> -1
                            end
                        end
                    end,
                    case (ZfBlk < 0) of
                        true -> {values, -1, 0};
                        false ->
                            {values, K, KillM} = xav_fx_guard_pre_jcc(Imap, S, I0),
                            case (K < S) of
                                true -> {values, -1, 0};
                                false ->
                                    Ins1 = al_at(Imap, K),
                                    Op1 = al_car(Ins1),
                                    R = case (((Op1 =:= 13) orelse (Op1 =:= 31)) andalso (xav_i2(Ins1) =:= 7)) of
                                        true -> xav_i1(Ins1);
                                        false -> -1
                                    end,
                                    case (R < 0) of
                                        true -> {values, -1, 0};
                                        false ->
                                            M0 = xav_fxret_set(0, R),
                                            M1 = case ((K > S) andalso
                                                al_truthy(begin
                                                    P = al_at(Imap, al_wrap((K - 1))),
                                                    ((al_car(P) =:= 25) andalso (xav_i1(P) =:= R))
                                                end)) of
                                                true -> xav_fxret_set(M0, xav_i2(al_at(Imap, al_wrap((K - 1)))));
                                                false -> M0
                                            end,
                                            {values, ZfBlk, (M1 band ((KillM bxor 65535) band 65535))}
                                    end
                            end
                    end
            end
    end.

%% Join outgoing mask `fm` into block `sb` of `inm`, enqueueing `sb` onto `wl` when its MUST-mask changes.
% local
% -spec xav_fxret_push(integer(), integer(), list(), xai_int_list()) -> {list(), xai_int_list()}.
xav_fxret_push(Sb, Fm, Inm, Wl) ->
    Old = al_at(Inm, Sb),
    case (Old =:= nil orelse Old =:= []) of
        true -> {values, al_put(Inm, Sb, Fm), al_cons(Sb, Wl)};
        false -> J = (Old band Fm),
        case (J =:= Old) of
            true -> {values, Inm, Wl};
            false -> {values, al_put(Inm, Sb, J), al_cons(Sb, Wl)}
        end
    end.

%% Enqueue all local jump-table successors `succs` with mask `fm`.
% local
% -spec xav_fxret_push_all(xai_int_list(), integer(), list(), xai_int_list()) -> {list(), xai_int_list()}.
xav_fxret_push_all(Succs, Fm, Inm, Wl) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> {values, Inm, Wl};
        false ->
            {values, Inm1, Wl1} = xav_fxret_push(al_car(Succs), Fm, Inm, Wl),
            xav_fxret_push_all(al_cdr(Succs), Fm, Inm1, Wl1)
    end.

%% Check whether a non-local tail transfer target `tgt` is a trap, proven fx runtime helper, or user fn in `fxset`.
% local
% -spec xav_fxret_tail_ok(any(), xai_str_set(), list()) -> {boolean(), list()}.
xav_fxret_tail_ok(Tgt, Fxset, Deps) ->
    case (al_truthy(xav_trap_label_p(Tgt)) orelse al_truthy(xav_rt_fx_ret_p(Tgt))) of
        true -> {values, true, Deps};
        false -> case (is_list(Tgt) andalso
            (not al_truthy(xav_str_ends_with_p(Tgt, "$f64"))) andalso
            (not al_truthy(xav_str_starts_with_p(Tgt, "rt_"))) andalso
            maps:is_key(xav_norm_callee_fn(Tgt), Fxset)) of
            true -> {values, true, al_cons(xav_norm_callee_fn(Tgt), Deps)};
            false -> {values, nil, Deps}
        end
    end.

%% Bounded forward MUST-dataflow worklist proving every reachable return/tail-call of one function returns a fixnum.
% local
% -spec xav_fxret_wl(xai_int_list(), integer(), xai_blk_vec(), xai_inst_vec(), list(), xai_str_int_map(), string(), boolean(), xai_jtbl_map(), xai_str_set(), list(), list(), integer()) -> {boolean(), list()}.
xav_fxret_wl(Wl, Nb, Bmap, Imap, Llist, L2b, FnName, HasJt, Jmap, Fxset, Inm, Deps, Steps) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> {values, true, Deps};
        false -> case (Steps =< 0) of
            true -> {values, nil, nil};
            false -> B = al_car(Wl),
            Rem = al_cdr(Wl),
            Rng = al_at(Bmap, B),
            S = al_car(Rng),
            E = al_cdr(Rng),
            Fm0 = al_at(Inm, B),
            case (S >= E) of
                true ->
                    case (al_wrap((B + 1)) >= Nb) of
                        true -> {values, nil, nil};
                        false ->
                            {values, Inm1, Wl1} = xav_fxret_push(al_wrap((B + 1)), Fm0, Inm, Rem),
                            xav_fxret_wl(
                                Wl1,
                                Nb,
                                Bmap,
                                Imap,
                                Llist,
                                L2b,
                                FnName,
                                HasJt,
                                Jmap,
                                Fxset,
                                Inm1,
                                Deps,
                                al_wrap((Steps - 1))
                            )
                    end;
                false ->
                    {values, TrapP, Fm, Deps1} = xav_fxret_exec_blk(S, E, Imap, Fm0, Fxset, Deps),
                    case al_truthy(TrapP) of
                        true ->
                            xav_fxret_wl(
                                Rem,
                                Nb,
                                Bmap,
                                Imap,
                                Llist,
                                L2b,
                                FnName,
                                HasJt,
                                Jmap,
                                Fxset,
                                Inm,
                                Deps1,
                                al_wrap((Steps - 1))
                            );
                        false ->
                            Last = al_at(Imap, al_wrap((E - 1))),
                            Lop = al_car(Last),
                            case (Lop =:= 21) of
                                true -> case al_truthy(xav_fxret_has_p(Fm, 0)) of
                                    true ->
                                        xav_fxret_wl(
                                            Rem,
                                            Nb,
                                            Bmap,
                                            Imap,
                                            Llist,
                                            L2b,
                                            FnName,
                                            HasJt,
                                            Jmap,
                                            Fxset,
                                            Inm,
                                            Deps1,
                                            al_wrap((Steps - 1))
                                        );
                                    false -> {values, nil, nil}
                                end;
                                false -> case ((Lop =:= 7) orelse (Lop =:= 8)) of
                                    true -> Tgt = xav_i1(Last),
                                    Tk = xav_lbl_key(Tgt),
                                    case maps:is_key(Tk, L2b) of
                                        true ->
                                            {values, Inm1_1, Wl1_1} = xav_fxret_push(maps:get(Tk, L2b, nil), Fm, Inm, Rem),
                                            xav_fxret_wl(
                                                Wl1_1,
                                                Nb,
                                                Bmap,
                                                Imap,
                                                Llist,
                                                L2b,
                                                FnName,
                                                HasJt,
                                                Jmap,
                                                Fxset,
                                                Inm1_1,
                                                Deps1,
                                                al_wrap((Steps - 1))
                                            );
                                        false ->
                                            {values, Tok, Deps2} = xav_fxret_tail_ok(Tgt, Fxset, Deps1),
                                            case al_truthy(Tok) of
                                                true ->
                                                    xav_fxret_wl(
                                                        Rem,
                                                        Nb,
                                                        Bmap,
                                                        Imap,
                                                        Llist,
                                                        L2b,
                                                        FnName,
                                                        HasJt,
                                                        Jmap,
                                                        Fxset,
                                                        Inm,
                                                        Deps2,
                                                        al_wrap((Steps - 1))
                                                    );
                                                false -> {values, nil, nil}
                                            end
                                    end;
                                    false -> case ((Lop =:= 5) orelse (Lop =:= 6)) of
                                        true -> Tgt_1 = xav_i2(Last),
                                        Tk_1 = xav_lbl_key(Tgt_1),
                                        Fall = al_wrap((B + 1)),
                                        case (Fall >= Nb) of
                                            true -> {values, nil, nil};
                                            false ->
                                                {values, ZfBlk, AddM} = xav_fxret_guard_edge(Imap, S, E, L2b, Fall, Nb),
                                                FmFall = case (Fall =:= ZfBlk) of
                                                    true -> (Fm bor AddM);
                                                    false -> Fm
                                                end,
                                                {values, Inm1_2, Wl1_2} = xav_fxret_push(Fall, FmFall, Inm, Rem),
                                                case maps:is_key(Tk_1, L2b) of
                                                    true ->
                                                        Tb = maps:get(Tk_1, L2b, nil),
                                                        FmT = case (Tb =:= ZfBlk) of
                                                            true -> (Fm bor AddM);
                                                            false -> Fm
                                                        end,
                                                        {values, Inm2, Wl2} = xav_fxret_push(Tb, FmT, Inm1_2, Wl1_2),
                                                        xav_fxret_wl(
                                                            Wl2,
                                                            Nb,
                                                            Bmap,
                                                            Imap,
                                                            Llist,
                                                            L2b,
                                                            FnName,
                                                            HasJt,
                                                            Jmap,
                                                            Fxset,
                                                            Inm2,
                                                            Deps1,
                                                            al_wrap((Steps - 1))
                                                        );
                                                    false ->
                                                        {values, Tok_1, Deps2_1} = xav_fxret_tail_ok(Tgt_1, Fxset, Deps1),
                                                        case al_truthy(Tok_1) of
                                                            true ->
                                                                xav_fxret_wl(
                                                                    Wl1_2,
                                                                    Nb,
                                                                    Bmap,
                                                                    Imap,
                                                                    Llist,
                                                                    L2b,
                                                                    FnName,
                                                                    HasJt,
                                                                    Jmap,
                                                                    Fxset,
                                                                    Inm1_2,
                                                                    Deps2_1,
                                                                    al_wrap((Steps - 1))
                                                                );
                                                            false -> {values, nil, nil}
                                                        end
                                                end
                                        end;
                                        false -> case (Lop =:= 60) of
                                            true -> {values, Succs, IsJt, Jerr, _D} = xav_amir_block_succs(B, Nb, Bmap, Imap, Llist, L2b, FnName, HasJt, Jmap),
                                            case (al_truthy(IsJt) andalso (Jerr =:= nil orelse Jerr =:= [])) of
                                                true ->
                                                    {values, Inm1_3, Wl1_3} = xav_fxret_push_all(Succs, Fm, Inm, Rem),
                                                    xav_fxret_wl(
                                                        Wl1_3,
                                                        Nb,
                                                        Bmap,
                                                        Imap,
                                                        Llist,
                                                        L2b,
                                                        FnName,
                                                        HasJt,
                                                        Jmap,
                                                        Fxset,
                                                        Inm1_3,
                                                        Deps1,
                                                        al_wrap((Steps - 1))
                                                    );
                                                false -> {values, nil, nil}
                                            end;
                                            false -> case (al_wrap((B + 1)) >= Nb) of
                                                true -> {values, nil, nil};
                                                false ->
                                                    {values, Inm1_4, Wl1_4} = xav_fxret_push(al_wrap((B + 1)), Fm, Inm, Rem),
                                                    xav_fxret_wl(
                                                        Wl1_4,
                                                        Nb,
                                                        Bmap,
                                                        Imap,
                                                        Llist,
                                                        L2b,
                                                        FnName,
                                                        HasJt,
                                                        Jmap,
                                                        Fxset,
                                                        Inm1_4,
                                                        Deps1,
                                                        al_wrap((Steps - 1))
                                                    )
                                            end
                                        end
                                    end
                                end
                            end
                    end
            end
        end
    end.

%% Seed worklist root blocks `ks` (entry block 0 and all address-taken handler blocks) with conservative mask 0.
% local
% -spec xav_fxret_seed_roots(xai_int_list(), list()) -> list().
xav_fxret_seed_roots(Ks, Inm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Inm;
        false -> xav_fxret_seed_roots(al_cdr(Ks), al_put(Inm, al_car(Ks), 0))
    end.

%% Verify whether one MIR function entry `fe` always returns a fixnum under `fxset`: `(values ok deps)`.
% local
% -spec xav_fxret_check_fn(any(), map(), xai_str_set()) -> {boolean(), list()}.
xav_fxret_check_fn(Fe, Icache, Fxset) ->
    FnName = al_str(al_nth(0, Fe)),
    IdxRes = case maps:is_key(FnName, Icache) of
        true -> maps:get(FnName, Icache, nil);
        false -> xav_index_fn(al_nth(4, Fe))
    end,
    N = al_nth(0, IdxRes),
    Imap = al_nth(1, IdxRes),
    Bmap = al_nth(2, IdxRes),
    Nb = al_nth(3, IdxRes),
    L2b = al_nth(4, IdxRes),
    Llist = al_nth(5, IdxRes),
    case ((Nb =< 0) orelse al_truthy(xav_str_ends_with_p(FnName, "$f64"))) of
        true -> {values, nil, nil};
        false ->
            HasJt = (xav_list_len(Fe) =:= 6),
            Jmap = case al_truthy(HasJt) of
                true ->
                    {values, Jok, _Je, Jm, _Cl} = xav_amir_build_jtbl_map(al_nth(5, Fe), L2b, FnName, #{}, #{}),
                    case al_truthy(Jok) of
                        true -> Jm;
                        false -> #{}
                    end;
                false -> #{}
            end,
            Roots = al_cons(0, maps:keys(xav_eq_addr_blks(Imap, 0, N, L2b, #{}))),
            Inm = xav_fxret_seed_roots(Roots, al_vec(lists:duplicate(Nb, nil))),
            xav_fxret_wl(
                Roots,
                Nb,
                Bmap,
                Imap,
                Llist,
                L2b,
                FnName,
                HasJt,
                Jmap,
                Fxset,
                Inm,
                nil,
                al_wrap((1000 + al_wrap((64 * Nb))))
            )
    end.

%% Seed the initial greatest-fixed-point candidate set with every non-$f64 user function entry in `fents`.
% local
% -spec xav_fxret_init_set(list(), xai_str_set()) -> xai_str_set().
xav_fxret_init_set(Fents, Acc) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> Acc;
        false -> case (not al_pairp(al_car(Fents))) of
            true -> xav_fxret_init_set(al_cdr(Fents), Acc);
            false -> Nm = al_str(al_nth(0, al_car(Fents))),
            xav_fxret_init_set(
                al_cdr(Fents),
                case (al_truthy(xav_str_ends_with_p(Nm, "$f64")) orelse al_truthy(xav_str_starts_with_p(Nm, "rt_"))) of
                    true -> Acc;
                    false -> al_put(Acc, Nm, true)
                end
            )
        end
    end.

%% True when every callee recorded in `deps` remains in `fxset`.
% local
% -spec xav_fxret_deps_ok_p(list(), xai_str_set()) -> boolean().
xav_fxret_deps_ok_p(Deps, Fxset) ->
    case (Deps =:= nil orelse Deps =:= []) of
        true -> true;
        false -> case (not maps:is_key(al_car(Deps), Fxset)) of
            true -> nil;
            false -> xav_fxret_deps_ok_p(al_cdr(Deps), Fxset)
        end
    end.

%% One pruning pass of `fn-fx-ret`, re-checking only functions on pass 1 or whose recorded callee deps shrank.
% local
% -spec xav_fxret_pass(list(), map(), xai_str_set(), map(), boolean(), boolean()) -> {xai_str_set(), map(), boolean()}.
xav_fxret_pass(Fents, Icache, Fxset, Depm, FirstP, Chg) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> {values, Fxset, Depm, Chg};
        false ->
            Fe = al_car(Fents),
            Nm = case (is_list(Fe) andalso Fe =/= []) of
                true -> al_str(al_nth(0, Fe));
                false -> ""
            end,
            case ((not (is_list(Fe) andalso Fe =/= [])) orelse
                (not maps:is_key(Nm, Fxset)) orelse
                ((not al_truthy(FirstP)) andalso
                    al_truthy(xav_fxret_deps_ok_p(al_map_get_or(Depm, Nm, nil), Fxset)))) of
                true -> xav_fxret_pass(al_cdr(Fents), Icache, Fxset, Depm, FirstP, Chg);
                false ->
                    {values, Ok, Deps} = xav_fxret_check_fn(Fe, Icache, Fxset),
                    case al_truthy(Ok) of
                        true -> xav_fxret_pass(al_cdr(Fents), Icache, Fxset, al_put(Depm, Nm, Deps), FirstP, Chg);
                        false -> xav_fxret_pass(al_cdr(Fents), Icache, maps:remove(Nm, Fxset), maps:remove(Nm, Depm), FirstP, true)
                    end
            end
    end.

%% Iterate greatest-fixed-point `fn-fx-ret` pruning to convergence (fail closed to empty map if unconverged).
% local
% -spec xav_fxret_fix(list(), map(), xai_str_set(), map(), boolean(), integer()) -> xai_str_set().
xav_fxret_fix(Fents, Icache, Fxset, Depm, FirstP, Steps) ->
    case (Steps =< 0) of
        true -> #{};
        false ->
            {values, Fx1, Dm1, Chg} = xav_fxret_pass(Fents, Icache, Fxset, Depm, FirstP, nil),
            case al_truthy(Chg) of
                true -> xav_fxret_fix(Fents, Icache, Fx1, Dm1, nil, al_wrap((Steps - 1)));
                false -> Fx1
            end
    end.

%% Compute the sound greatest-fixed-point map of user functions in `fents` proven to always return a tagged fixnum.
% -spec xav_amir_compute_fxret(list(), map()) -> xai_str_set().
xav_amir_compute_fxret(Fents, Icache) ->
    S0 = xav_fxret_init_set(Fents, #{}),
    case (al_len(S0) =:= 0) of
        true -> S0;
        false -> xav_fxret_fix(Fents, Icache, S0, #{}, true, 32)
    end.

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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

