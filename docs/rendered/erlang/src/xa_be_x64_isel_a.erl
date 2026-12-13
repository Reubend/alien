% [Alien pure view (erlang) | 60 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_x64_push_nil_slots/2, xa_be_x64_push_roots/2, xa_be_x64_save_raw_roots/2, xa_be_x64_restore_roots_counted/3, xa_be_x64_restore_roots_raw/2, xa_be_x64_emit_prof_entry/2, xa_be_x64_emit_prof_exit/2, xa_be_x64_collect_entry_names/2, xa_be_x64_fn_entry_aliases/2, xa_be_x64_emit_entry_aliases/2, xa_be_x64_emit_sb_fuel/1, xa_be_x64_emit_sb_fuel_loop/2, xa_be_x64_emit_stack_guard/2, xa_be_x64_emit_prologue_opts/5, xa_be_x64_emit_prologue/3, xa_be_x64_emit_epilogue/2, xa_be_x64_live_vids_map/2, xa_be_x64_live_vids_cap/0, xa_be_x64_live_vids/2, xa_be_x64_live_vid_p/2, xa_be_x64_extra_arg_slot_ok_p/2, xa_be_x64_entry_param_split/10, xa_be_x64_load_extra_params/4, xa_be_x64_load_extra_params_loop/3, xa_be_x64_clo_self_pairs/4, xa_be_x64_emit_entry_params/8, xa_be_x64_emit_entry_params_dm/9, xa_be_x64_mul_lea_sc/1, xa_be_x64_pow2_shift_loop/2, xa_be_x64_pow2_shift/1, xa_be_x64_w64_p/1, xa_be_x64_emit_alu_gpr/11, xa_be_x64_emit_alu_ovf_core/12, xa_be_x64_emit_alu_ovf/11, xa_be_x64_test0_cc/1, xa_be_x64_swap_cc/1, xa_be_x64_emit_cmp_flags_cc/9, xa_be_x64_emit_cmp_flags/8, xa_be_x64_emit_cmp_b1/9, xa_be_x64_emit_shift/12, xa_be_x64_wrap_reg_width/4, xa_be_x64_emit_divrem/11, xa_be_x64_emit_addr_add/8, xa_be_x64_load_from_mem/6, xa_be_x64_load_i16_safe/6, xa_be_x64_load_i16_atomic/9, xa_be_x64_emit_load_ex/10, xa_be_x64_emit_load/9, xa_be_x64_emit_sc_fence/2, xa_be_x64_emit_fence/4, xa_be_x64_store_to_mem/10, xa_be_x64_emit_store/7, xa_be_x64_emit_idx_addr_clean/10, xa_be_x64_sib_disp_val/1, xa_be_x64_imm_scale/1, xa_be_x64_sib_regs_ok_p/2, xa_be_x64_lea_scale_p/1, xa_be_x64_emit_lea_scaled/4, xa_be_x64_emit_loadx_ex/9]).

%% Emit prologue + entry parameter setup
%% Push `cnt` tagged-nil (7) qwords in a counted prologue to zero-initialize GC spill/staging slots.
xa_be_x64_push_nil_slots(Cnt, St) ->
    case (Cnt =< 0) of
        true -> St;
        false -> xa_be_x64_push_nil_slots(al_wrap((Cnt - 1)), xa_be_x64_emit([20, 7], St))
    end.

%% Push callee-saved root GPRs directly into the counted GC frame area so GC scans and updates them.
xa_be_x64_push_roots(Regs, St) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> St;
        false -> xa_be_x64_push_roots(al_cdr(Regs), xa_be_x64_emit([18, xa_be_x64_gpr_id(al_car(Regs))], St))
    end.

%% Save callee-saved GPRs to their raw rbp-relative slots in uncounted (non-GC) frames.
xa_be_x64_save_raw_roots(Pairs, St) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> St;
        false ->
            P = al_car(Pairs),
            Rid = xa_be_x64_gpr_id(al_car(P)),
            Off = al_cdr(P),
            xa_be_x64_save_raw_roots(al_cdr(Pairs), xa_be_x64_emit([3, 5, Off, Rid], St))
    end.

%% Reload callee-saved root GPRs from the counted GC slots [rbp - 16 - 8*idx] during epilogue or catch entry.
xa_be_x64_restore_roots_counted(Regs, Idx, St) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> St;
        false ->
            Rid = xa_be_x64_gpr_id(al_car(Regs)),
            Off = xa_be_x64_gc_slot_off(Idx),
            xa_be_x64_restore_roots_counted(
                al_cdr(Regs),
                al_wrap((Idx + 1)),
                xa_be_x64_emit([2, Rid, 5, Off], St)
            )
    end.

%% Reload callee-saved GPRs from their raw rbp-relative save slots in uncounted epilogues.
xa_be_x64_restore_roots_raw(Pairs, St) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> St;
        false ->
            P = al_car(Pairs),
            Rid = xa_be_x64_gpr_id(al_car(P)),
            Off = al_cdr(P),
            xa_be_x64_restore_roots_raw(al_cdr(Pairs), xa_be_x64_emit([2, Rid, 5, Off], St))
    end.

%% When (prof-fid N) is set, increment call counter xpc_N_c and record entry RDTSC into the frame.
xa_be_x64_emit_prof_entry(Fr, St) ->
    Fid = xa_be_x64_fr_prof_fid(Fr),
    case (Fid =:= nil orelse Fid =:= []) of
        true -> St;
        false ->
            Clbl = ("xpc_" ++ al_str(Fid) ++ "_c"),
            Poff = xa_be_x64_fr_prof_off(Fr),
            _Th1 = St,
            _Th2 = xa_be_x64_emit([16, 11, Clbl], _Th1),
            _Th3 = xa_be_x64_emit([11, 11, 1], _Th2),
            _Th4 = xa_be_x64_emit([17, Clbl, 11], _Th3),
            _Th5 = xa_be_x64_emit([18, 2], _Th4),
            _Th6 = xa_be_x64_emit([18, 0], _Th5),
            _Th7 = xa_be_x64_emit([68], _Th6),
            _Th8 = xa_be_x64_emit([34, 2, 32], _Th7),
            _Th9 = xa_be_x64_emit([25, 0, 2], _Th8),
            _Th10 = xa_be_x64_emit([3, 5, Poff, 0], _Th9),
            _Th11 = xa_be_x64_emit([19, 0], _Th10),
            xa_be_x64_emit([19, 2], _Th11)
    end.

%% When (prof-fid N) is set, add elapsed RDTSC cycles since entry into accumulator xpc_N_t.
xa_be_x64_emit_prof_exit(Fr, St) ->
    Fid = xa_be_x64_fr_prof_fid(Fr),
    case (Fid =:= nil orelse Fid =:= []) of
        true -> St;
        false ->
            Tlbl = ("xpc_" ++ al_str(Fid) ++ "_t"),
            Poff = xa_be_x64_fr_prof_off(Fr),
            _Th1 = St,
            _Th2 = xa_be_x64_emit([18, 2], _Th1),
            _Th3 = xa_be_x64_emit([18, 0], _Th2),
            _Th4 = xa_be_x64_emit([68], _Th3),
            _Th5 = xa_be_x64_emit([34, 2, 32], _Th4),
            _Th6 = xa_be_x64_emit([25, 0, 2], _Th5),
            _Th7 = xa_be_x64_emit([2, 11, 5, Poff], _Th6),
            _Th8 = xa_be_x64_emit([24, 0, 11], _Th7),
            _Th9 = xa_be_x64_emit([16, 11, Tlbl], _Th8),
            _Th10 = xa_be_x64_emit([23, 11, 0], _Th9),
            _Th11 = xa_be_x64_emit([17, Tlbl, 11], _Th10),
            _Th12 = xa_be_x64_emit([19, 0], _Th11),
            xa_be_x64_emit([19, 2], _Th12)
    end.

%% Flatten string/symbol/list entry alias specifications into a list of assembly label names.
xa_be_x64_collect_entry_names(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            X = al_car(Xs),
            case is_list(X) of
                true -> xa_be_x64_collect_entry_names(al_cdr(Xs), al_cons(X, Acc));
                false -> case is_atom(X) of
                    true -> xa_be_x64_collect_entry_names(al_cdr(Xs), al_cons(al_str(X), Acc));
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> case al_truthy(xa_air_proper_list_p(X)) of
                            true -> xa_be_x64_collect_entry_names(xa_append_fast(X, al_cdr(Xs)), Acc);
                            false -> xa_be_x64_collect_entry_names(al_cdr(Xs), Acc)
                        end;
                        false -> xa_be_x64_collect_entry_names(al_cdr(Xs), Acc)
                    end
                end
            end
    end.

%% Extract additional public entry labels declared via (entry ...) function attributes.
xa_be_x64_fn_entry_aliases(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Attrs),
            case ((is_list(It) andalso It =/= []) andalso
                (al_str(al_car(It)) =:= "entry") andalso
                al_pairp(al_cdr(It))) of
                true -> xa_be_x64_fn_entry_aliases(al_cdr(Attrs), xa_be_x64_collect_entry_names(al_cdr(It), Acc));
                false -> xa_be_x64_fn_entry_aliases(al_cdr(Attrs), Acc)
            end
    end.

%% Emit label definitions for all extra function entry aliases at the function's start address.
xa_be_x64_emit_entry_aliases(Aliases, St) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> St;
        false -> xa_be_x64_emit_entry_aliases(al_cdr(Aliases), xa_be_x64_emit([0, al_car(Aliases)], St))
    end.

%% Emit the sandbox fuel tick: decrement the gs:[328] budget through r11 and `jl rt_sandbox_fuel_err` once it goes
%% negative (direct jump: only valid where rsp == 8 mod 16, i.e. a function entry or a frameless body).
xa_be_x64_emit_sb_fuel(St) ->
    _Th1 = St,
    _Th2 = xa_be_x64_emit([70, 11, 328], _Th1),
    _Th3 = xa_be_x64_emit([12, 11, 1], _Th2),
    _Th4 = xa_be_x64_emit([71, 328, 11], _Th3),
    xa_be_x64_emit([5, "l", "rt_sandbox_fuel_err"], _Th4).

%% Loop-header sandbox fuel tick: frameless functions keep rsp == 8 (mod 16) so the direct `jl` matches the callee
%% ABI; framed bodies sit at rsp == 0 (mod 16), so branch to a cold stub that CALLs rt_sandbox_fuel_err instead.
xa_be_x64_emit_sb_fuel_loop(FramelessP, St) ->
    case al_truthy(FramelessP) of
        true -> xa_be_x64_emit_sb_fuel(St);
        false ->
            Lr = xa_be_x64_new_lbl(".Lsbf_", St),
            Lsbf = al_car(Lr),
            _Th1 = al_cdr(Lr),
            _Th2 = xa_be_x64_emit([70, 11, 328], _Th1),
            _Th3 = xa_be_x64_emit([12, 11, 1], _Th2),
            _Th4 = xa_be_x64_emit([71, 328, 11], _Th3),
            _Th5 = xa_be_x64_emit([5, "l", Lsbf], _Th4),
            _Th6 = xa_be_x64_emit_cold([0, Lsbf], _Th5),
            _Th7 = xa_be_x64_emit_cold([9, "rt_sandbox_fuel_err"], _Th6),
            xa_be_x64_emit_cold([75], _Th7)
    end.

%% Emit the `gs:[504]` entry stack guard; frames larger than 4 KiB add `frame-bytes` to the limit
%% with unsigned-wrap trapping so a large `sub rsp` cannot jump into or past a guard page.
xa_be_x64_emit_stack_guard(FrameBytes, St) ->
    case (FrameBytes =< 4096) of
        true -> _Th1 = St,
        _Th2 = xa_be_x64_emit([70, 11, 504], _Th1),
        _Th3 = xa_be_x64_emit([22, 4, 11], _Th2),
        xa_be_x64_emit([5, "be", "rt_sb_stack_err"], _Th3);
        false -> case al_truthy(xa_be_x64_i32_fits(FrameBytes)) of
            true -> Lr = xa_be_x64_new_lbl(".Lsg_", St),
            Lok = al_car(Lr),
            _Th1_1 = al_cdr(Lr),
            _Th2_1 = xa_be_x64_emit([70, 11, 504], _Th1_1),
            _Th3_1 = xa_be_x64_emit([28, 11, 11], _Th2_1),
            _Th4 = xa_be_x64_emit([5, "e", Lok], _Th3_1),
            _Th5 = xa_be_x64_emit([11, 11, FrameBytes], _Th4),
            _Th6 = xa_be_x64_emit([5, "b", "rt_sb_stack_err"], _Th5),
            _Th7 = xa_be_x64_emit([22, 4, 11], _Th6),
            _Th8 = xa_be_x64_emit([5, "be", "rt_sb_stack_err"], _Th7),
            xa_be_x64_emit([0, Lok], _Th8);
            false -> Lr_1 = xa_be_x64_new_lbl(".Lsg_", St),
            Lok_1 = al_car(Lr_1),
            _Th1_2 = al_cdr(Lr_1),
            _Th2_2 = xa_be_x64_emit([70, 11, 504], _Th1_2),
            _Th3_2 = xa_be_x64_emit([28, 11, 11], _Th2_2),
            _Th4_1 = xa_be_x64_emit([5, "e", Lok_1], _Th3_2),
            _Th5_1 = xa_be_x64_emit([7, "rt_sb_stack_err"], _Th4_1),
            xa_be_x64_emit([0, Lok_1], _Th5_1)
        end
    end.

%% Emit the function entry label(s), gs:[504] stack overflow guard (unless noguard), the sandbox frame-size cap and
%% fuel tick (sandbox JIT units), counted/uncounted/frameless frame setup, callee-root saves, and optional profiler hook.
%% A counted frame whose GC slot count the GC walkers could not scan fails the compile (`xa-frame-slots-check`).
xa_be_x64_emit_prologue_opts(FnLbl, Aliases, NoguardP, Fr, St) ->
    CountedP = xa_be_x64_fr_counted_p(Fr),
    FramelessP = xa_be_x64_fr_frameless_p(Fr),
    NTot = xa_be_x64_fr_n_tot(Fr),
    SavedRoots = xa_be_x64_fr_saved_roots(Fr),
    KRoots = xa_list_len(SavedRoots),
    RawSub = xa_be_x64_fr_raw_sub(Fr),
    TotBytes = xa_be_x64_fr_tot_bytes(Fr),
    SbP = case (not al_truthy(NoguardP)) of true -> xa_cmod_sandbox_p(al_nth(2, St)); false -> nil end,
    _SbFchk = case (al_truthy(SbP) andalso (TotBytes > 32768)) of
        true -> error("Sandbox frame size limit exceeded");
        false -> true
    end,
    _GcFchk = case al_truthy(CountedP) of
        true -> xa_frame_slots_check(NTot);
        false -> 0
    end,
    St0 = xa_be_x64_emit_entry_aliases(Aliases, xa_be_x64_emit([0, FnLbl], St)),
    St1a = case al_truthy(NoguardP) of
        true -> St0;
        false ->
            xa_be_x64_emit_stack_guard(
                case al_truthy(FramelessP) of
                    true -> 0;
                    false -> al_wrap((TotBytes + 16))
                end,
                St0
            )
    end,
    St1 = case al_truthy(SbP) of
        true -> xa_be_x64_emit_sb_fuel(St1a);
        false -> St1a
    end,
    case al_truthy(FramelessP) of
        true -> St1;
        false -> case al_truthy(CountedP) of
            true -> St2 = begin
                _Th1 = St1,
                _Th2 = xa_be_x64_emit([18, 5], _Th1),
                _Th3 = xa_be_x64_emit([1, 5, 4], _Th2),
                xa_be_x64_emit([20, NTot], _Th3)
            end,
            St3 = xa_be_x64_push_roots(SavedRoots, St2),
            St4 = xa_be_x64_push_nil_slots(al_wrap((NTot - KRoots)), St3),
            St5 = case (RawSub > 0) of
                true -> xa_be_x64_emit([12, 4, RawSub], St4);
                false -> St4
            end,
            xa_be_x64_emit_prof_entry(Fr, St5);
            false -> Sraw = xa_be_x64_fr_saved_raw_offs(Fr),
            St2_1 = begin
                _Th1_1 = St1,
                _Th2_1 = xa_be_x64_emit([18, 5], _Th1_1),
                _Th3_1 = xa_be_x64_emit([1, 5, 4], _Th2_1),
                xa_be_x64_emit([20, xa_be_x64_nhr_hdr_tag(Sraw)], _Th3_1)
            end,
            _Th1_2 = case (RawSub > 0) of
                true -> xa_be_x64_emit([12, 4, RawSub], St2_1);
                false -> St2_1
            end,
            _Th2_2 = xa_be_x64_save_raw_roots(Sraw, _Th1_2),
            xa_be_x64_emit_prof_entry(Fr, _Th2_2)
        end
    end.

%% Emit the standard guarded prologue with no extra entry aliases.
xa_be_x64_emit_prologue(FnLbl, Fr, St) ->
    xa_be_x64_emit_prologue_opts(FnLbl, nil, nil, Fr, St).

%% Restore callee-saved roots and tear down the rbp/rsp stack frame (no-op for frameless leaves).
xa_be_x64_emit_epilogue(Fr, St) ->
    case al_truthy(xa_be_x64_fr_frameless_p(Fr)) of
        true -> St;
        false -> case al_truthy(xa_be_x64_fr_counted_p(Fr)) of
            true -> _Th1 = St,
            _Th2 = xa_be_x64_restore_roots_counted(xa_be_x64_fr_saved_roots(Fr), 0, _Th1),
            _Th3 = xa_be_x64_emit([1, 4, 5], _Th2),
            xa_be_x64_emit([19, 5], _Th3);
            false -> _Th1_1 = St,
            _Th2_1 = xa_be_x64_restore_roots_raw(xa_be_x64_fr_saved_raw_offs(Fr), _Th1_1),
            _Th3_1 = xa_be_x64_emit([1, 4, 5], _Th2_1),
            xa_be_x64_emit([19, 5], _Th3_1)
        end
    end.

%% Build a fast lookup set of vreg ids whose RA live interval has a valid start position.
xa_be_x64_live_vids_map(Ivs, M) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> M;
        false ->
            Iv = al_car(Ivs),
            S = xa_air_ra_iv_start(Iv),
            xa_be_x64_live_vids_map(
                al_cdr(Ivs),
                case (S >= 0) of
                    true -> al_put(M, xa_air_ra_iv_vid(Iv), true);
                    false -> M
                end
            )
    end.

%% Largest vreg id a dense live-set bit table covers: 4000 slots (32000 bytes) stay below the 32 KiB young-generation
%% object limit and bound the whole-vector copy each `i64-vec-set` makes in the Stage-0 VM.
% -spec xa_be_x64_live_vids_cap() -> integer().
xa_be_x64_live_vids_cap() ->
    4000.

%% Sets slot `vid` of an `nv`-slot dense live-set bit table for every interval with a valid start position, or nil
%% for an interval whose vreg id falls outside the table (RA leaves ids equal to their vreg index except on its
%% restart path), which sends the caller back to the hash set.
% local
% !unique: V: !i64-vec
% -spec xa_be_x64_live_vids_fill(any(), list(integer()), integer()) -> any().
xa_be_x64_live_vids_fill(Ivs, V, Nv) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> V;
        false ->
            Iv = al_car(Ivs),
            S = xa_air_ra_iv_start(Iv),
            Vid = xa_air_ra_iv_vid(Iv),
            case (S < 0) of
                true -> xa_be_x64_live_vids_fill(al_cdr(Ivs), V, Nv);
                false -> case (is_number(Vid) andalso (Vid >= 0) andalso (Vid < Nv)) of
                    true -> xa_be_x64_live_vids_fill(al_cdr(Ivs), i64_vec_set(V, Vid, 1), Nv);
                    false -> nil
                end
            end
    end.

%% Live-vreg set of an RA interval list over `nv` vregs as a dense bit table, falling back to the hash set past the
%% dense cap or for an out-of-range id. Read it only through xa-be-x64-live-vid-p: a function's hundreds of live
%% vreg ids cost one vector slot each here instead of a hashed map insertion.
% -spec xa_be_x64_live_vids(any(), integer()) -> any().
xa_be_x64_live_vids(Ivs, Nv) ->
    case ((Nv =< 0) orelse (Nv > xa_be_x64_live_vids_cap())) of
        true -> xa_be_x64_live_vids_map(Ivs, #{});
        false ->
            V = xa_be_x64_live_vids_fill(Ivs, al_vec(lists:duplicate(Nv, 0)), Nv),
            case (V =:= nil orelse V =:= []) of
                true -> xa_be_x64_live_vids_map(Ivs, #{});
                false -> V
            end
    end.

%% True when vreg id `vid` has a live RA interval in either live-set representation (a nil id is never live).
xa_be_x64_live_vid_p(LiveM, Vid) ->
    case (is_tuple(LiveM) andalso element(1, LiveM) =:= al_vec) of
        true ->
            (is_number(Vid) andalso
                (Vid >= 0) andalso
                (Vid < al_len(LiveM)) andalso
                (al_at(LiveM, Vid) =:= 1));
        false -> maps:is_key(Vid, LiveM)
    end.

%% Bounds-check an overflow argument slot against the 1024-qword gs:[512..] thread-context buffer.
xa_be_x64_extra_arg_slot_ok_p(Eidx, Rk) ->
    Nq = case (Rk =:= simd) of
        true -> 2;
        false -> 1
    end,
    (al_wrap((Eidx + Nq)) =< 1024).

%% Split incoming parameters into SysV register parcopy pairs (6 GPR, 8 XMM), gs:[512..]
%% overflow loads (skipping dead parameters), and `has-extra-p` so stale gs:[200] is always cleared.
xa_be_x64_entry_param_split(Params, Gidx, Fidx, Eidx, LocMap, Vmap, LiveM, Target, RegPairs, Extras) ->
    case (Params =:= nil orelse Params =:= []) of
        true ->
            case (Eidx > 1024) of
                true -> error(("x64 entry extra-args overflow: max 1024 qwords, got " ++ al_str(Eidx)));
                false -> [lists:reverse(RegPairs), lists:reverse(Extras), (Eidx > 0)]
            end;
        false ->
            P = al_car(Params),
            Pname = xa_air_v_param_name(P),
            Pty = xa_air_v_param_type(P),
            Rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(Pty)),
            FpOrSimd = ((Rk =:= fp) orelse (Rk =:= simd)),
            SimdP = (Rk =:= simd),
            Vid0 = xa_air_ra_vmap_get(Vmap, Pname),
            Vid = case (Vid0 =:= nil orelse Vid0 =:= []) of
                true -> -1;
                false -> Vid0
            end,
            LiveP = case (Vid >= 0) of true -> xa_be_x64_live_vid_p(LiveM, Vid); false -> nil end,
            LocRaw = case (not al_truthy(LiveP)) of
                true -> nil;
                false -> maps:get(Vid, LocMap, nil)
            end,
            Loc = case ((not (LocRaw =:= nil orelse LocRaw =:= [])) andalso
                al_truthy(SimdP) andalso
                al_truthy(xa_air_ra_raw_slot_p(LocRaw))) of
                true -> ['simd-slot', al_nth(1, LocRaw)];
                false -> LocRaw
            end,
            Targs = xa_air_ra_tgt_args(Target),
            Tfp = xa_air_ra_tgt_fp(Target),
            case al_truthy(FpOrSimd) of
                true -> case al_truthy(xa_air_int_fp_arg_reg_p(nil, Fidx)) of
                    true -> xa_be_x64_entry_param_split(
                        al_cdr(Params),
                        Gidx,
                        al_wrap((Fidx + 1)),
                        Eidx,
                        LocMap,
                        Vmap,
                        LiveM,
                        Target,
                        case (Loc =:= nil orelse Loc =:= []) of
                            true -> RegPairs;
                            false -> al_cons(al_cons(Loc, al_nth(Fidx, Tfp)), RegPairs)
                        end,
                        Extras
                    );
                    false -> NextEidx = al_wrap((Eidx + case al_truthy(SimdP) of
    true -> 2;
    false -> 1
end)),
                    case (not al_truthy(xa_be_x64_extra_arg_slot_ok_p(Eidx, Rk))) of
                        true -> error(("x64 entry extra-args overflow at slot " ++ al_str(Eidx)));
                        false ->
                            xa_be_x64_entry_param_split(
                                al_cdr(Params),
                                Gidx,
                                al_wrap((Fidx + 1)),
                                NextEidx,
                                LocMap,
                                Vmap,
                                LiveM,
                                Target,
                                RegPairs,
                                case (Loc =:= nil orelse Loc =:= []) of
                                    true -> Extras;
                                    false -> al_cons([Eidx, Rk, Loc], Extras)
                                end
                            )
                    end
                end;
                false -> case (Gidx < 6) of
                    true -> xa_be_x64_entry_param_split(
                        al_cdr(Params),
                        al_wrap((Gidx + 1)),
                        Fidx,
                        Eidx,
                        LocMap,
                        Vmap,
                        LiveM,
                        Target,
                        case (Loc =:= nil orelse Loc =:= []) of
                            true -> RegPairs;
                            false -> al_cons(al_cons(Loc, al_nth(Gidx, Targs)), RegPairs)
                        end,
                        Extras
                    );
                    false -> case (not al_truthy(xa_be_x64_extra_arg_slot_ok_p(Eidx, gpr))) of
                        true -> error(("x64 entry extra-args overflow at slot " ++ al_str(Eidx)));
                        false ->
                            xa_be_x64_entry_param_split(
                                al_cdr(Params),
                                al_wrap((Gidx + 1)),
                                Fidx,
                                al_wrap((Eidx + 1)),
                                LocMap,
                                Vmap,
                                LiveM,
                                Target,
                                RegPairs,
                                case (Loc =:= nil orelse Loc =:= []) of
                                    true -> Extras;
                                    false -> al_cons([Eidx, Rk, Loc], Extras)
                                end
                            )
                    end
                end
            end
    end.

%% Load overflow parameters (>6 GPR / >8 XMM) from gs:[512..] and clear gs:[200] extra-argc whenever
%% any overflow slot exists, even if all overflow parameters are dead.
xa_be_x64_load_extra_params(HasExtraP, Extras, Fr, St) ->
    case (not al_truthy(HasExtraP)) of
        true -> St;
        false ->
            _Th1 = St,
            _Th2 = xa_be_x64_load_extra_params_loop(Extras, Fr, _Th1),
            xa_be_x64_emit([150, 200, 0], _Th2)
    end.

%% Emit per-slot loads from the thread-context extra-args buffer into allocated GPR/XMM/stack locations.
xa_be_x64_load_extra_params_loop(Extras, Fr, St) ->
    case (Extras =:= nil orelse Extras =:= []) of
        true -> St;
        false ->
            It = al_car(Extras),
            Eidx = al_nth(0, It),
            Rk = al_nth(1, It),
            _Chk = case al_truthy(xa_be_x64_extra_arg_slot_ok_p(Eidx, Rk)) of
                true -> nil;
                false -> error(("x64 callee extra-args overflow at slot " ++ al_str(Eidx)))
            end,
            Xloc = xa_be_x64_resolve_loc_typed(al_nth(2, It), (Rk =:= simd), Fr),
            Off = al_wrap((512 + al_wrap((8 * Eidx)))),
            St1 = case (Rk =:= simd) of
                true -> case (al_car(Xloc) =:= xmm) of
                    true ->
                        _Th1 = St,
                        _Th2 = xa_be_x64_emit([70, 11, 0], _Th1),
                        xa_be_x64_emit([97, al_cdr(Xloc), 11, Off], _Th2);
                    false ->
                        Tx = xa_be_x64_pick_xmm_temp(Fr, nil),
                        Tmp0 = xa_be_x64_fr_tmp0(Fr),
                        _Th1_1 = St,
                        _Th2_1 = xa_be_x64_emit([98, 5, Tmp0, Tx], _Th1_1),
                        _Th3 = xa_be_x64_emit([70, 11, 0], _Th2_1),
                        _Th4 = xa_be_x64_emit([97, Tx, 11, Off], _Th3),
                        _Th5 = xa_be_x64_store_xmm(Xloc, Tx, Fr, _Th4),
                        xa_be_x64_emit([97, Tx, 5, Tmp0], _Th5)
                end;
                false -> case (Rk =:= fp) of
                    true -> case (al_car(Xloc) =:= xmm) of
                        true ->
                            _Th1_2 = St,
                            _Th2_2 = xa_be_x64_emit([70, 11, Off], _Th1_2),
                            xa_be_x64_emit([79, al_cdr(Xloc), 11], _Th2_2);
                        false ->
                            _Th1_3 = St,
                            _Th2_3 = xa_be_x64_emit([70, 11, Off], _Th1_3),
                            xa_be_x64_store_gpr(Xloc, 11, _Th2_3)
                    end;
                    false -> case (al_car(Xloc) =:= gpr) of
                        true -> xa_be_x64_emit([70, al_cdr(Xloc), Off], St);
                        false -> _Th1_4 = St,
                        _Th2_4 = xa_be_x64_emit([70, 11, Off], _Th1_4),
                        xa_be_x64_store_gpr(Xloc, 11, _Th2_4)
                    end
                end
            end,
            xa_be_x64_load_extra_params_loop(al_cdr(Extras), Fr, St1)
    end.

%% Build entry parallel-copy pairs capturing closure-self from r10 for live l.clo.self vregs.
xa_be_x64_clo_self_pairs(Vids, LocMap, LiveM, Acc) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Vid = al_car(Vids),
            LiveP = xa_be_x64_live_vid_p(LiveM, Vid),
            Loc = case al_truthy(LiveP) of
                true -> maps:get(Vid, LocMap, nil);
                false -> nil
            end,
            xa_be_x64_clo_self_pairs(
                al_cdr(Vids),
                LocMap,
                LiveM,
                case (Loc =:= nil orelse Loc =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(Loc, "r10"), Acc)
                end
            )
    end.

%% Resolve and emit cycle-free entry parameter and r10 closure-self copies plus overflow arg loads.
xa_be_x64_emit_entry_params(AirFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, St) ->
    case al_truthy(xa_air_int_fn_v2_p(AirFn)) of
        true -> xa_be_x64_emit_entry_params_v2(AirFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, St);
        false ->
            Params = xa_air_fn_params(AirFn),
            LiveM = xa_be_x64_fr_live_m(Fr),
            Sp = xa_be_x64_entry_param_split(Params, 0, 0, 0, LocMap, Vmap, LiveM, Target, nil, nil),
            CloPairs = xa_be_x64_clo_self_pairs(CloSelfVids, LocMap, LiveM, nil),
            RegPairs = xa_append_fast(al_nth(0, Sp), CloPairs),
            Extras = al_nth(1, Sp),
            HasExtraP = al_nth(2, Sp),
            Movs = case (RegPairs =:= nil orelse RegPairs =:= []) of
                true -> nil;
                false -> xa_be_x64_resolve_parcopy_fr(RegPairs, Fr)
            end,
            case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
                true -> error(("Entry parcopy error: " ++ al_nth(1, Movs)));
                false ->
                    St1 = xa_be_x64_emit_parcopy_movs(Movs, Fr, St),
                    xa_be_x64_load_extra_params(HasExtraP, Extras, Fr, St1)
            end
    end.

%% Dispatch entry parameter emission, honoring Wave 4A-3 `"leaf-c-abi"` classifier plans in `data-map`.
xa_be_x64_emit_entry_params_dm(AirFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, DataMap, St) ->
    Plan = xa_be_leaf_c_abi_plan(DataMap),
    case (not (Plan =:= nil orelse Plan =:= [])) of
        true ->
            xa_be_x64_emit_entry_params_leaf_c_abi(
                AirFn,
                RaRes,
                LocMap,
                Vmap,
                Fr,
                Target,
                CloSelfVids,
                Plan,
                St
            );
        false -> xa_be_x64_emit_entry_params(AirFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, St)
    end.

%% Map immediate multipliers 3, 5, and 9 to LEA SIB scale shifts (1, 2, 3) for single-cycle multiply.
xa_be_x64_mul_lea_sc(Imm) ->
    case (Imm =:= 3) of
        true -> 1;
        false -> case (Imm =:= 5) of
            true -> 2;
            false -> case (Imm =:= 9) of
                true -> 3;
                false -> 0
            end
        end
    end.

%% Count trailing zero bits of a positive integer to compute log2 for power-of-two shift lowering, or -1 if non-power-of-two.
xa_be_x64_pow2_shift_loop(N, Sh) ->
    case (N =:= 1) of
        true -> Sh;
        false -> case ((N band 1) =:= 1) of
            true -> -1;
            false -> xa_be_x64_pow2_shift_loop((N bsr 1), al_wrap((Sh + 1)))
        end
    end.

%% Return log2(imm) when `imm >= 2` is an exact power of two for shift strength reduction, or -1 otherwise.
xa_be_x64_pow2_shift(Imm) ->
    case ((Imm >= 2) andalso ((Imm band al_wrap((Imm - 1))) =:= 0)) of
        true -> xa_be_x64_pow2_shift_loop(Imm, 0);
        false -> -1
    end.

%% Return true if an AIR type string is a 64-bit GPR-wide value (`i64`, `val`, or `ptr`).
xa_be_x64_w64_p(Dty) ->
    ((Dty =:= "i64") orelse (Dty =:= "val") orelse (Dty =:= "ptr")).

%% Helper for 2-operand ALU on GPRs (handles any combination of reg/mem/imm)
xa_be_x64_emit_alu_gpr(RrOp, RiOp, DstXloc, OpA0, OpB0, Dty, LocMap, Vmap, Fr, DataMap, St) ->
    CommP = ((RrOp =:= 23) orelse
        (RrOp =:= 37) orelse
        (RrOp =:= 26) orelse
        (RrOp =:= 25) orelse
        (RrOp =:= 27)),
    SwapAb = case al_truthy(CommP) of
        true ->
            ((xa_air_v_op_tag(OpA0) =:= 'imm-i') andalso (not (xa_air_v_op_tag(OpB0) =:= 'imm-i')));
        false -> nil
    end,
    OpA = case al_truthy(SwapAb) of
        true -> OpB0;
        false -> OpA0
    end,
    OpB = case al_truthy(SwapAb) of
        true -> OpA0;
        false -> OpB0
    end,
    AVarP = (xa_air_v_op_tag(OpA) =:= var),
    BVarP = (xa_air_v_op_tag(OpB) =:= var),
    AXloc = case al_truthy(AVarP) of
        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr);
        false -> nil
    end,
    BXloc = case al_truthy(BVarP) of
        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpB), LocMap, Vmap, Fr);
        false -> nil
    end,
    Dg = xa_be_x64_op_gpr_id(DstXloc),
    Ag = case al_truthy(AVarP) of
        true -> xa_be_x64_op_gpr_id(AXloc);
        false -> -1
    end,
    Bg = case al_truthy(BVarP) of
        true -> xa_be_x64_op_gpr_id(BXloc);
        false -> -1
    end,
    BImmOk = case (not (RiOp =:= nil orelse RiOp =:= [])) of
        true ->
            case (xa_air_v_op_tag(OpB) =:= 'imm-i') of
                true ->
                    xa_be_x64_i32_fits(xa_air_v_op_arg1(OpB));
                false -> nil
            end;
        false -> nil
    end,
    case ((RrOp =:= 26) andalso
        al_truthy(xa_be_x64_w64_p(Dty)) andalso
        (xa_air_v_op_tag(OpB) =:= 'imm-i') andalso
        (xa_air_v_op_arg1(OpB) =:= 4294967295)) of
        true -> RD = case (Dg >= 0) of
            true -> Dg;
            false -> 11
        end,
        case (Ag >= 0) of
            true ->
                _Th1 = St,
                _Th2 = xa_be_x64_emit([56, RD, Ag], _Th1),
                xa_be_x64_store_gpr(DstXloc, RD, _Th2);
            false ->
                _Th1_1 = St,
                _Th2_1 = xa_be_x64_load_op_gpr(OpA, RD, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                _Th3 = xa_be_x64_emit([56, RD, RD], _Th2_1),
                xa_be_x64_store_gpr(DstXloc, RD, _Th3)
        end;
        false -> case ((RrOp =:= 24) andalso
            (xa_air_v_op_tag(OpA) =:= 'imm-i') andalso
            (xa_air_v_op_arg1(OpA) =:= 0) andalso
            al_truthy(BVarP)) of
            true -> RD_1 = case (Dg >= 0) of
                true -> Dg;
                false -> 11
            end,
            _Th1_2 = St,
            _Th2_2 = xa_be_x64_load_op_gpr(OpB, RD_1, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
            _Th3_1 = xa_be_x64_emit([61, RD_1], _Th2_2),
            _Th4 = xa_be_x64_wrap_reg_width(RD_1, Dty, true, _Th3_1),
            xa_be_x64_store_gpr(DstXloc, RD_1, _Th4);
            false -> case al_truthy(BImmOk) of
                true -> RD_2 = case (Dg >= 0) of
                    true -> Dg;
                    false -> 11
                end,
                Imm = xa_air_v_op_arg1(OpB),
                W64P = xa_be_x64_w64_p(Dty),
                MulSc = case ((RiOp =:= 77) andalso (Ag >= 0) andalso (not ((Ag band 7) =:= 4))) of
                    true -> xa_be_x64_mul_lea_sc(Imm);
                    false -> 0
                end,
                MulSh = case (RiOp =:= 77) of
                    true -> xa_be_x64_pow2_shift(Imm);
                    false -> -1
                end,
                St1 = case (al_truthy(W64P) andalso
                    (Imm =:= 0) andalso
                    ((RiOp =:= 11) orelse (RiOp =:= 12) orelse (RiOp =:= 32) orelse (RiOp =:= 33))) of
                    true -> xa_be_x64_load_op_gpr(OpA, RD_2, LocMap, Vmap, Fr, nil, DataMap, St);
                    false -> case (al_truthy(W64P) andalso
                        (((RiOp =:= 31) andalso (Imm =:= -1)) orelse ((RiOp =:= 77) andalso (Imm =:= 1)))) of
                        true -> xa_be_x64_load_op_gpr(OpA, RD_2, LocMap, Vmap, Fr, nil, DataMap, St);
                        false -> case ((Imm =:= 0) andalso ((RiOp =:= 77) orelse (RiOp =:= 31))) of
                            true -> xa_be_x64_emit([4, RD_2, 0], St);
                            false -> case ((RiOp =:= 77) andalso
                                (Imm =:= 2) andalso
                                (Ag >= 0) andalso
                                (not (RD_2 =:= Ag)) andalso
                                (not ((Ag band 7) =:= 4))) of
                                true -> xa_be_x64_emit([148, RD_2, Ag, Ag, 0, 0], St);
                                false -> case ((RiOp =:= 77) andalso (MulSh > 0) andalso (MulSh < 64)) of
                                    true -> _Th1_3 = St,
                                    _Th2_3 = xa_be_x64_load_op_gpr(OpA, RD_2, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                                    xa_be_x64_emit([34, RD_2, MulSh], _Th2_3);
                                    false -> case (MulSc > 0) of
                                        true -> xa_be_x64_emit([148, RD_2, Ag, Ag, MulSc, 0], St);
                                        false -> case ((RiOp =:= 11) andalso (Ag >= 0) andalso (not (RD_2 =:= Ag))) of
                                            true -> xa_be_x64_emit([14, RD_2, Ag, Imm], St);
                                            false -> case ((RiOp =:= 12) andalso
                                                (Ag >= 0) andalso
                                                (not (RD_2 =:= Ag)) andalso
                                                al_truthy(xa_be_x64_i32_fits((0 - Imm)))) of
                                                true -> xa_be_x64_emit([14, RD_2, Ag, (0 - Imm)], St);
                                                false -> _Th1_4 = St,
                                                _Th2_4 = xa_be_x64_load_op_gpr(OpA, RD_2, LocMap, Vmap, Fr, nil, DataMap, _Th1_4),
                                                xa_be_x64_emit(
                                                    case (RiOp =:= 77) of
                                                        true -> [77, RD_2, RD_2, Imm];
                                                        false -> [RiOp, RD_2, Imm]
                                                    end,
                                                    _Th2_4
                                                )
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end,
                _Th1_5 = St1,
                _Th2_5 = xa_be_x64_wrap_reg_width(RD_2, Dty, true, _Th1_5),
                xa_be_x64_store_gpr(DstXloc, RD_2, _Th2_5);
                false -> case (Dg >= 0) of
                    true -> AddSwap = ((Bg band 7) =:= 4),
                    AddBase = case al_truthy(AddSwap) of
                        true -> Bg;
                        false -> Ag
                    end,
                    AddIdx = case al_truthy(AddSwap) of
                        true -> Ag;
                        false -> Bg
                    end,
                    CanLea3 = ((RrOp =:= 23) andalso
                        (Ag >= 0) andalso
                        (Bg >= 0) andalso
                        (not (Dg =:= Ag)) andalso
                        (not ((AddIdx band 7) =:= 4))),
                    case al_truthy(CanLea3) of
                        true -> _Th1_6 = St,
                        _Th2_6 = xa_be_x64_emit([148, Dg, AddBase, AddIdx, 0, 0], _Th1_6),
                        xa_be_x64_wrap_reg_width(Dg, Dty, true, _Th2_6);
                        false -> case (al_truthy(CommP) andalso (Bg =:= Dg) andalso (not (Ag =:= Dg))) of
                            true -> St1_1 = case (Ag >= 0) of
                                true -> St;
                                false -> xa_be_x64_load_op_gpr(OpA, 11, LocMap, Vmap, Fr, nil, DataMap, St)
                            end,
                            _Th1_7 = St1_1,
                            _Th2_7 = xa_be_x64_emit(
                                [
                                    RrOp,
                                    Dg,
                                    case (Ag >= 0) of
                                        true -> Ag;
                                        false -> 11
                                    end
                                ],
                                _Th1_7
                            ),
                            xa_be_x64_wrap_reg_width(Dg, Dty, true, _Th2_7);
                            false -> case (al_truthy(CommP) andalso (Ag >= 0) andalso (Bg < 0) andalso (not (Ag =:= Dg))) of
                                true -> _Th1_8 = St,
                                _Th2_8 = xa_be_x64_load_op_gpr(OpB, Dg, LocMap, Vmap, Fr, nil, DataMap, _Th1_8),
                                _Th3_2 = xa_be_x64_emit([RrOp, Dg, Ag], _Th2_8),
                                xa_be_x64_wrap_reg_width(Dg, Dty, true, _Th3_2);
                                false -> case ((Bg =:= Dg) andalso (not (AXloc =:= BXloc))) of
                                    true -> _Th1_9 = St,
                                    _Th2_9 = xa_be_x64_emit([1, 11, Bg], _Th1_9),
                                    _Th3_3 = xa_be_x64_load_op_gpr(OpA, Dg, LocMap, Vmap, Fr, nil, DataMap, _Th2_9),
                                    _Th4_1 = xa_be_x64_emit([RrOp, Dg, 11], _Th3_3),
                                    xa_be_x64_wrap_reg_width(Dg, Dty, true, _Th4_1);
                                    false -> St1_2 = xa_be_x64_load_op_gpr(OpA, Dg, LocMap, Vmap, Fr, nil, DataMap, St),
                                    case (Bg >= 0) of
                                        true ->
                                            _Th1_10 = St1_2,
                                            _Th2_10 = xa_be_x64_emit([RrOp, Dg, Bg], _Th1_10),
                                            xa_be_x64_wrap_reg_width(Dg, Dty, true, _Th2_10);
                                        false ->
                                            _Th1_11 = St1_2,
                                            _Th2_11 = xa_be_x64_load_op_gpr(OpB, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_11),
                                            _Th3_4 = xa_be_x64_emit([RrOp, Dg, 11], _Th2_11),
                                            xa_be_x64_wrap_reg_width(Dg, Dty, true, _Th3_4)
                                    end
                                end
                            end
                        end
                    end;
                    false -> case (Bg >= 0) of
                        true -> AddSwap_1 = ((Bg band 7) =:= 4),
                        AddBase_1 = case al_truthy(AddSwap_1) of
                            true -> Bg;
                            false -> Ag
                        end,
                        AddIdx_1 = case al_truthy(AddSwap_1) of
                            true -> Ag;
                            false -> Bg
                        end,
                        CanLea3_1 = ((RrOp =:= 23) andalso (Ag >= 0) andalso (not ((AddIdx_1 band 7) =:= 4))),
                        St1_3 = case al_truthy(CanLea3_1) of
                            true -> xa_be_x64_emit([148, 11, AddBase_1, AddIdx_1, 0, 0], St);
                            false ->
                                _Th1_12 = St,
                                _Th2_12 = xa_be_x64_load_op_gpr(OpA, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_12),
                                xa_be_x64_emit([RrOp, 11, Bg], _Th2_12)
                        end,
                        _Th1_13 = St1_3,
                        _Th2_13 = xa_be_x64_wrap_reg_width(11, Dty, true, _Th1_13),
                        xa_be_x64_store_gpr(DstXloc, 11, _Th2_13);
                        false -> T0 = xa_be_x64_pick_gpr_temp(
                            case (Ag >= 0) of
                                true -> [Ag];
                                false -> nil
                            end
                        ),
                        Tmp0 = xa_be_x64_fr_tmp0(Fr),
                        _Th1_14 = St,
                        _Th2_14 = xa_be_x64_emit([3, 5, Tmp0, T0], _Th1_14),
                        _Th3_5 = xa_be_x64_load_op_gpr(OpA, T0, LocMap, Vmap, Fr, nil, DataMap, _Th2_14),
                        _Th4_2 = xa_be_x64_load_op_gpr(OpB, 11, LocMap, Vmap, Fr, nil, DataMap, _Th3_5),
                        _Th5 = xa_be_x64_emit([RrOp, T0, 11], _Th4_2),
                        _Th6 = xa_be_x64_wrap_reg_width(T0, Dty, true, _Th5),
                        _Th7 = xa_be_x64_store_gpr(DstXloc, T0, _Th6),
                        xa_be_x64_emit([2, T0, 5, Tmp0], _Th7)
                    end
                end
            end
        end
    end.

%% Emit ovf/carry arithmetic: sets res_dst and RFLAGS; optionally materializes flag_dst
xa_be_x64_emit_alu_ovf_core(RrOp, Cc, DRes, DFlag, MatFlagP, OpA, OpB, LocMap, Vmap, Fr, DataMap, St) ->
    Dg = xa_be_x64_op_gpr_id(DRes),
    Fg = case al_truthy(MatFlagP) of
        true -> xa_be_x64_op_gpr_id(DFlag);
        false -> 0
    end,
    AVarP = (xa_air_v_op_tag(OpA) =:= var),
    BVarP = (xa_air_v_op_tag(OpB) =:= var),
    AXloc = case al_truthy(AVarP) of
        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr);
        false -> nil
    end,
    BXloc = case al_truthy(BVarP) of
        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpB), LocMap, Vmap, Fr);
        false -> nil
    end,
    Ag = case al_truthy(AVarP) of
        true -> xa_be_x64_op_gpr_id(AXloc);
        false -> -1
    end,
    Bg = case al_truthy(BVarP) of
        true -> xa_be_x64_op_gpr_id(BXloc);
        false -> -1
    end,
    NeedT0 = case (Dg < 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(MatFlagP) of true -> (Fg < 0); false -> nil end
    end,
    Forb = begin
        F1 = case (Dg >= 0) of
            true -> [Dg];
            false -> nil
        end,
        F2 = case (al_truthy(MatFlagP) andalso (Fg >= 0)) of
            true -> al_cons(Fg, F1);
            false -> F1
        end,
        F3 = case (Ag >= 0) of
            true -> al_cons(Ag, F2);
            false -> F2
        end,
        case (Bg >= 0) of
            true -> al_cons(Bg, F3);
            false -> F3
        end
    end,
    T0 = case al_truthy(NeedT0) of
        true -> xa_be_x64_pick_gpr_temp(Forb);
        false -> -1
    end,
    Tmp0 = xa_be_x64_fr_tmp0(Fr),
    RRes = case (Dg >= 0) of
        true -> Dg;
        false -> T0
    end,
    RFlg = case (al_truthy(MatFlagP) andalso (Fg >= 0)) of
        true -> Fg;
        false -> T0
    end,
    St0 = case al_truthy(NeedT0) of
        true -> xa_be_x64_emit([3, 5, Tmp0, T0], St);
        false -> St
    end,
    BImm = case ((RrOp =:= 37) andalso
        (xa_air_v_op_tag(OpB) =:= 'imm-i') andalso
        al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(OpB)))) of
        true -> xa_air_v_op_arg1(OpB);
        false -> nil
    end,
    St1 = case (not (BImm =:= nil orelse BImm =:= [])) of
        true -> case (Ag >= 0) of
            true -> xa_be_x64_emit([77, RRes, Ag, BImm], St0);
            false ->
                _Th1 = St0,
                _Th2 = xa_be_x64_load_op_gpr(OpA, RRes, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                xa_be_x64_emit([77, RRes, RRes, BImm], _Th2)
        end;
        false -> case ((Bg =:= RRes) andalso (not (AXloc =:= BXloc))) of
            true -> _Th1_1 = St0,
            _Th2_1 = xa_be_x64_emit([1, 11, Bg], _Th1_1),
            _Th3 = xa_be_x64_load_op_gpr(OpA, RRes, LocMap, Vmap, Fr, nil, DataMap, _Th2_1),
            xa_be_x64_emit([RrOp, RRes, 11], _Th3);
            false -> S1 = xa_be_x64_load_op_gpr(OpA, RRes, LocMap, Vmap, Fr, nil, DataMap, St0),
            case (Bg >= 0) of
                true -> xa_be_x64_emit([RrOp, RRes, Bg], S1);
                false ->
                    _Th1_2 = S1,
                    _Th2_2 = xa_be_x64_load_op_gpr(OpB, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                    xa_be_x64_emit([RrOp, RRes, 11], _Th2_2)
            end
        end
    end,
    St2 = case (Dg < 0) of
        true -> xa_be_x64_store_gpr(DRes, RRes, St1);
        false -> St1
    end,
    St4 = case (not al_truthy(MatFlagP)) of
        true -> St2;
        false ->
            St3 = begin
                _Th1_3 = St2,
                _Th2_3 = xa_be_x64_emit([140, Cc, RFlg], _Th1_3),
                xa_be_x64_emit([141, RFlg], _Th2_3)
            end,
            case (Fg < 0) of
                true -> xa_be_x64_store_gpr(DFlag, RFlg, St3);
                false -> St3
            end
    end,
    case al_truthy(NeedT0) of
        true -> xa_be_x64_emit([2, T0, 5, Tmp0], St4);
        false -> St4
    end.

%% Emit overflow- or carry-checked arithmetic that materializes both result and b1 flag.
xa_be_x64_emit_alu_ovf(RrOp, Cc, DRes, DFlag, OpA, OpB, LocMap, Vmap, Fr, DataMap, St) ->
    xa_be_x64_emit_alu_ovf_core(RrOp, Cc, DRes, DFlag, true, OpA, OpB, LocMap, Vmap, Fr, DataMap, St).

%% Map zero-comparison condition codes to flag predicates valid after `test r, r` (identical ZF/SF/OF=0/CF=0 to `cmp r, 0`).
xa_be_x64_test0_cc(Cc) ->
    case ((Cc =:= "e") orelse (Cc =:= "ne") orelse (Cc =:= "le") orelse (Cc =:= "g")) of
        true -> Cc;
        false -> case (Cc =:= "l") of
            true -> "s";
            false -> case (Cc =:= "ge") of
                true -> "ns";
                false -> case (Cc =:= "a") of
                    true -> "ne";
                    false -> case (Cc =:= "be") of
                        true -> "e";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Reverse an x86-64 condition code for swapped comparison operands (`a < b` -> `b > a`), or nil if unknown.
xa_be_x64_swap_cc(Cc) ->
    case (Cc =:= "e") of
        true -> "e";
        false -> case (Cc =:= "ne") of
            true -> "ne";
            false -> case (Cc =:= "l") of
                true -> "g";
                false -> case (Cc =:= "g") of
                    true -> "l";
                    false -> case (Cc =:= "le") of
                        true -> "ge";
                        false -> case (Cc =:= "ge") of
                            true -> "le";
                            false -> case (Cc =:= "b") of
                                true -> "a";
                                false -> case (Cc =:= "a") of
                                    true -> "b";
                                    false -> case (Cc =:= "be") of
                                        true -> "ae";
                                        false -> case (Cc =:= "ae") of
                                            true -> "be";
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

%% Emit integer comparison into RFLAGS without clobbering any vreg; returns (cons eff-cc st1)
xa_be_x64_emit_cmp_flags_cc(Cc0, Forbid, OpA0, OpB0, LocMap, Vmap, Fr, DataMap, St) ->
    SwapCc = case ((not (Cc0 =:= nil orelse Cc0 =:= [])) andalso
        (xa_air_v_op_tag(OpA0) =:= 'imm-i') andalso
        al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(OpA0))) andalso
        (xa_air_v_op_tag(OpB0) =:= var)) of
        true -> xa_be_x64_swap_cc(Cc0);
        false -> nil
    end,
    Cc = case (SwapCc =:= nil orelse SwapCc =:= []) of
        true -> Cc0;
        false -> SwapCc
    end,
    OpA = case (SwapCc =:= nil orelse SwapCc =:= []) of
        true -> OpA0;
        false -> OpB0
    end,
    OpB = case (SwapCc =:= nil orelse SwapCc =:= []) of
        true -> OpB0;
        false -> OpA0
    end,
    AVarP = (xa_air_v_op_tag(OpA) =:= var),
    BVarP = (xa_air_v_op_tag(OpB) =:= var),
    AXloc = case al_truthy(AVarP) of
        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr);
        false -> nil
    end,
    BXloc = case al_truthy(BVarP) of
        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpB), LocMap, Vmap, Fr);
        false -> nil
    end,
    Ag = case al_truthy(AVarP) of
        true -> xa_be_x64_op_gpr_id(AXloc);
        false -> -1
    end,
    Bg = case al_truthy(BVarP) of
        true -> xa_be_x64_op_gpr_id(BXloc);
        false -> -1
    end,
    BImmOk = case (xa_air_v_op_tag(OpB) =:= 'imm-i') of
        true ->
            xa_be_x64_i32_fits(xa_air_v_op_arg1(OpB));
        false -> nil
    end,
    T0cc = case (al_truthy(BImmOk) andalso (xa_air_v_op_arg1(OpB) =:= 0)) of
        true -> xa_be_x64_test0_cc(Cc);
        false -> nil
    end,
    case ((Ag >= 0) andalso (not (T0cc =:= nil orelse T0cc =:= []))) of
        true -> al_cons(T0cc, xa_be_x64_emit([28, Ag, Ag], St));
        false -> case ((Ag >= 0) andalso al_truthy(BImmOk)) of
            true -> al_cons(Cc, xa_be_x64_emit([10, Ag, xa_air_v_op_arg1(OpB)], St));
            false -> case ((Ag >= 0) andalso (Bg >= 0)) of
                true -> al_cons(Cc, xa_be_x64_emit([22, Ag, Bg], St));
                false -> case (Ag >= 0) of
                    true -> al_cons(Cc, begin
    _Th1 = St,
    _Th2 = xa_be_x64_load_op_gpr(OpB, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1),
    xa_be_x64_emit([22, Ag, 11], _Th2)
end);
                    false -> case (not (T0cc =:= nil orelse T0cc =:= [])) of
                        true -> al_cons(T0cc, begin
    _Th1_1 = St,
    _Th2_1 = xa_be_x64_load_op_gpr(OpA, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
    xa_be_x64_emit([28, 11, 11], _Th2_1)
end);
                        false -> case al_truthy(BImmOk) of
                            true -> al_cons(Cc, begin
    _Th1_2 = St,
    _Th2_2 = xa_be_x64_load_op_gpr(OpA, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
    xa_be_x64_emit([10, 11, xa_air_v_op_arg1(OpB)], _Th2_2)
end);
                            false -> case (Bg >= 0) of
                                true -> al_cons(Cc, begin
    _Th1_3 = St,
    _Th2_3 = xa_be_x64_load_op_gpr(OpA, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
    xa_be_x64_emit([22, 11, Bg], _Th2_3)
end);
                                false -> T0 = xa_be_x64_pick_gpr_temp(Forbid),
                                Tmp0 = xa_be_x64_fr_tmp0(Fr),
                                al_cons(Cc, begin
    _Th1_4 = St,
    _Th2_4 = xa_be_x64_emit([3, 5, Tmp0, T0], _Th1_4),
    _Th3 = xa_be_x64_load_op_gpr(OpA, T0, LocMap, Vmap, Fr, nil, DataMap, _Th2_4),
    _Th4 = xa_be_x64_load_op_gpr(OpB, 11, LocMap, Vmap, Fr, nil, DataMap, _Th3),
    _Th5 = xa_be_x64_emit([22, T0, 11], _Th4),
    xa_be_x64_emit([2, T0, 5, Tmp0], _Th5)
end)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Emit an integer comparison into RFLAGS discarding any `test r, r` condition-code remapping.
xa_be_x64_emit_cmp_flags(Forbid, OpA, OpB, LocMap, Vmap, Fr, DataMap, St) ->
    al_cdr(xa_be_x64_emit_cmp_flags_cc(nil, Forbid, OpA, OpB, LocMap, Vmap, Fr, DataMap, St)).

%% Emit integer comparison -> 0/1 in d-xloc
xa_be_x64_emit_cmp_b1(Cc, DXloc, OpA, OpB, LocMap, Vmap, Fr, DataMap, St) ->
    Dg = xa_be_x64_op_gpr_id(DXloc),
    Cres = xa_be_x64_emit_cmp_flags_cc(
        Cc,
        case (Dg >= 0) of
            true -> [Dg];
            false -> nil
        end,
        OpA,
        OpB,
        LocMap,
        Vmap,
        Fr,
        DataMap,
        St
    ),
    EffCc = al_car(Cres),
    St1 = al_cdr(Cres),
    case (Dg >= 0) of
        true ->
            _Th1 = St1,
            _Th2 = xa_be_x64_emit([140, EffCc, Dg], _Th1),
            xa_be_x64_emit([141, Dg], _Th2);
        false ->
            _Th1_1 = St1,
            _Th2_1 = xa_be_x64_emit([140, EffCc, 11], _Th1_1),
            _Th3 = xa_be_x64_emit([141, 11], _Th2_1),
            xa_be_x64_store_gpr(DXloc, 11, _Th3)
    end.

%% Emit shifts (l.shl=34/57, l.shr=35/58, l.sar=36/67)
xa_be_x64_emit_shift(RiOp, RclOp, Skind, Dty, DstXloc, OpA, OpB, LocMap, Vmap, Fr, DataMap, St) ->
    Dg = xa_be_x64_op_gpr_id(DstXloc),
    IsShr = (Skind =:= "shr"),
    IsSar = (Skind =:= "sar"),
    case (xa_air_v_op_tag(OpB) =:= 'imm-i') of
        true ->
            Cnt = al_mod(xa_air_v_op_arg1(OpB), 64),
            RD = case (Dg >= 0) of
                true -> Dg;
                false -> 11
            end,
            W64P = xa_be_x64_w64_p(Dty),
            Ag = case (xa_air_v_op_tag(OpA) =:= var) of
                true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr));
                false -> -1
            end,
            case (al_truthy(W64P) andalso (Cnt =:= 0)) of
                true -> _Th1 = St,
                _Th2 = xa_be_x64_load_op_gpr(OpA, RD, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                xa_be_x64_store_gpr(DstXloc, RD, _Th2);
                false -> case (al_truthy(W64P) andalso
                    (RiOp =:= 34) andalso
                    (Cnt =:= 1) andalso
                    (Ag >= 0) andalso
                    (not (RD =:= Ag)) andalso
                    (not ((Ag band 7) =:= 4))) of
                    true -> _Th1_1 = St,
                    _Th2_1 = xa_be_x64_emit([148, RD, Ag, Ag, 0, 0], _Th1_1),
                    xa_be_x64_store_gpr(DstXloc, RD, _Th2_1);
                    false -> S0 = xa_be_x64_load_op_gpr(OpA, RD, LocMap, Vmap, Fr, nil, DataMap, St),
                    S1 = case al_truthy(IsShr) of
                        true -> xa_be_x64_wrap_reg_width(RD, Dty, nil, S0);
                        false -> case al_truthy(IsSar) of
                            true -> xa_be_x64_wrap_reg_width(RD, Dty, true, S0);
                            false -> S0
                        end
                    end,
                    _Th1_2 = S1,
                    _Th2_2 = xa_be_x64_emit([RiOp, RD, Cnt], _Th1_2),
                    _Th3 = xa_be_x64_wrap_reg_width(RD, Dty, true, _Th2_2),
                    xa_be_x64_store_gpr(DstXloc, RD, _Th3)
                end
            end;
        false ->
            AVarP = (xa_air_v_op_tag(OpA) =:= var),
            AXloc = case al_truthy(AVarP) of
                true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr);
                false -> nil
            end,
            BXloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpB), LocMap, Vmap, Fr),
            Ag_1 = case al_truthy(AVarP) of
                true -> xa_be_x64_op_gpr_id(AXloc);
                false -> -1
            end,
            Bg = xa_be_x64_op_gpr_id(BXloc),
            case ((Dg >= 0) andalso (not (Dg =:= 1))) of
                true -> St1 = case ((Ag_1 =:= 1) andalso (Bg =:= Dg)) of
                    true -> _Th1_3 = St,
                    _Th2_3 = xa_be_x64_emit([1, 11, Dg], _Th1_3),
                    _Th3_1 = xa_be_x64_emit([1, Dg, 1], _Th2_3),
                    xa_be_x64_emit([1, 1, 11], _Th3_1);
                    false -> case (Ag_1 =:= 1) of
                        true -> _Th1_4 = St,
                        _Th2_4 = xa_be_x64_load_op_gpr(OpA, Dg, LocMap, Vmap, Fr, nil, DataMap, _Th1_4),
                        xa_be_x64_load_gpr(BXloc, 1, _Th2_4);
                        false -> _Th1_5 = St,
                        _Th2_5 = xa_be_x64_load_gpr(BXloc, 1, _Th1_5),
                        xa_be_x64_load_op_gpr(OpA, Dg, LocMap, Vmap, Fr, nil, DataMap, _Th2_5)
                    end
                end,
                St1b = case al_truthy(IsShr) of
                    true -> xa_be_x64_wrap_reg_width(Dg, Dty, nil, St1);
                    false -> case al_truthy(IsSar) of
                        true -> xa_be_x64_wrap_reg_width(Dg, Dty, true, St1);
                        false -> St1
                    end
                end,
                _Th1_6 = St1b,
                _Th2_6 = xa_be_x64_emit([RclOp, Dg], _Th1_6),
                xa_be_x64_wrap_reg_width(Dg, Dty, true, _Th2_6);
                false -> St1_1 = case (Ag_1 =:= 1) of
                    true ->
                        _Th1_7 = St,
                        _Th2_7 = xa_be_x64_load_op_gpr(OpA, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_7),
                        xa_be_x64_load_gpr(BXloc, 1, _Th2_7);
                    false ->
                        _Th1_8 = St,
                        _Th2_8 = xa_be_x64_load_gpr(BXloc, 1, _Th1_8),
                        xa_be_x64_load_op_gpr(OpA, 11, LocMap, Vmap, Fr, nil, DataMap, _Th2_8)
                end,
                St1b_1 = case al_truthy(IsShr) of
                    true -> xa_be_x64_wrap_reg_width(11, Dty, nil, St1_1);
                    false -> case al_truthy(IsSar) of
                        true -> xa_be_x64_wrap_reg_width(11, Dty, true, St1_1);
                        false -> St1_1
                    end
                end,
                St2 = begin
                    _Th1_9 = St1b_1,
                    _Th2_9 = xa_be_x64_emit([RclOp, 11], _Th1_9),
                    xa_be_x64_wrap_reg_width(11, Dty, true, _Th2_9)
                end,
                xa_be_x64_store_gpr(DstXloc, 11, St2)
            end
    end.

%% Emit signed/unsigned div/rem (opstr: l.sdiv/l.udiv/l.srem/l.urem)
%% Narrow and sign- or zero-extend a GPR to match sub-64-bit AIR integer widths (i8, i16, i32).
xa_be_x64_wrap_reg_width(Reg, Wty, SignedP, St) ->
    case (Wty =:= "i8") of
        true -> case al_truthy(SignedP) of
            true -> xa_be_x64_emit([145, 8, Reg, Reg], St);
            false -> xa_be_x64_emit([31, Reg, 255], St)
        end;
        false -> case (Wty =:= "i16") of
            true -> case al_truthy(SignedP) of
                true -> xa_be_x64_emit([145, 16, Reg, Reg], St);
                false -> xa_be_x64_emit([31, Reg, 65535], St)
            end;
            false -> case (Wty =:= "i32") of
                true -> case al_truthy(SignedP) of
                    true -> xa_be_x64_emit([145, 32, Reg, Reg], St);
                    false -> xa_be_x64_emit([56, Reg, Reg], St)
                end;
                false -> St
            end
        end
    end.

%% Lower signed/unsigned division and remainder with explicit zero-divisor trap (rt_div_zero)
%% and signed INT64_MIN / -1 overflow guard so x86-64 idiv never raises #DE.
%% Signed/unsigned div/rem (`l.sdiv`/`l.udiv`/`l.srem`/`l.urem`) with div-by-zero trap (skipped when `(attr nz t)`),
%% 32-bit `div r32` fast path when `(attr u32 t)` proves operands in `[0, 2^32-1]`, and INT64_MIN/-1 guard
%% (skipped when numerator is a known non-INT64_MIN immediate).
xa_be_x64_emit_divrem(Opstr, D0Ty, DstXloc, OpA, OpB, Attrs, LocMap, Vmap, Fr, DataMap, St) ->
    SignedP = ((Opstr =:= "l.sdiv") orelse (Opstr =:= "l.srem")),
    RemP = ((Opstr =:= "l.srem") orelse (Opstr =:= "l.urem")),
    NzP = xa_be_x64_attr_flag_p(Attrs, "nz"),
    Wty = al_str(D0Ty),
    U32P = case (not al_truthy(SignedP)) of
        true ->
            case (not al_truthy(RemP)) of
                true ->
                    case (Wty =:= "i64") of true -> xa_be_x64_attr_flag_p(Attrs, "u32"); false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    St0 = begin
        _Th1 = St,
        _Th2 = xa_be_x64_load_op_gpr(OpB, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1),
        _Th3 = xa_be_x64_load_op_gpr(OpA, 0, LocMap, Vmap, Fr, nil, DataMap, _Th2),
        _Th4 = xa_be_x64_wrap_reg_width(11, Wty, SignedP, _Th3),
        xa_be_x64_wrap_reg_width(0, Wty, SignedP, _Th4)
    end,
    St1 = case al_truthy(NzP) of
        true -> St0;
        false ->
            LzR = xa_be_x64_new_lbl(".Ldivz_", St0),
            Ldivz = al_car(LzR),
            _Th1_1 = al_cdr(LzR),
            _Th2_1 = xa_be_x64_emit([28, 11, 11], _Th1_1),
            _Th3_1 = xa_be_x64_emit([5, "e", Ldivz], _Th2_1),
            _Th4_1 = xa_be_x64_emit_cold([0, Ldivz], _Th3_1),
            xa_be_x64_emit_trap_call_cold("rt_div_zero", Fr, _Th4_1)
    end,
    case al_truthy(SignedP) of
        true -> xa_be_x64_emit_divrem_signed(RemP, Wty, DstXloc, OpA, St1);
        false ->
            ResR = case al_truthy(RemP) of
                true -> 2;
                false -> 0
            end,
            St2 = begin
                _Th1_2 = St1,
                _Th2_2 = xa_be_x64_emit([163, 2, 2], _Th1_2),
                _Th3_2 = xa_be_x64_emit(
                    [
                        case al_truthy(U32P) of
                            true -> 238;
                            false -> 65
                        end,
                        11
                    ],
                    _Th2_2
                ),
                xa_be_x64_wrap_reg_width(ResR, Wty, true, _Th3_2)
            end,
            xa_be_x64_store_gpr(DstXloc, ResR, St2)
    end.

%% Compute byte address (base + off) into `addr-reg`
xa_be_x64_emit_addr_add(AddrReg, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, St) ->
    BVarP = (xa_air_v_op_tag(OpBase) =:= var),
    BXloc = case al_truthy(BVarP) of
        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr);
        false -> nil
    end,
    Bg = case al_truthy(BVarP) of
        true -> xa_be_x64_op_gpr_id(BXloc);
        false -> -1
    end,
    OffImmP = case (xa_air_v_op_tag(OpOff) =:= 'imm-i') of
        true ->
            xa_be_x64_i32_fits(xa_air_v_op_arg1(OpOff));
        false -> nil
    end,
    case ((Bg >= 0) andalso al_truthy(OffImmP)) of
        true -> Imm = xa_air_v_op_arg1(OpOff),
        case (Imm =:= 0) of
            true ->
                case (AddrReg =:= Bg) of
                    true -> St;
                    false -> xa_be_x64_emit([1, AddrReg, Bg], St)
                end;
            false -> xa_be_x64_emit([14, AddrReg, Bg, Imm], St)
        end;
        false -> case al_truthy(OffImmP) of
            true -> Imm_1 = xa_air_v_op_arg1(OpOff),
            case (Imm_1 =:= 0) of
                true -> xa_be_x64_load_op_gpr(OpBase, AddrReg, LocMap, Vmap, Fr, nil, DataMap, St);
                false ->
                    _Th1 = St,
                    _Th2 = xa_be_x64_load_op_gpr(OpBase, AddrReg, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                    xa_be_x64_emit([11, AddrReg, Imm_1], _Th2)
            end;
            false -> OVarP = (xa_air_v_op_tag(OpOff) =:= var),
            OXloc = case al_truthy(OVarP) of
                true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpOff), LocMap, Vmap, Fr);
                false -> nil
            end,
            Og = case al_truthy(OVarP) of
                true -> xa_be_x64_op_gpr_id(OXloc);
                false -> -1
            end,
            case ((Bg >= 0) andalso
                (Og >= 0) andalso
                ((not ((Og band 7) =:= 4)) orelse (not ((Bg band 7) =:= 4)))) of
                true -> SwapBo = ((Og band 7) =:= 4),
                Lb = case al_truthy(SwapBo) of
                    true -> Og;
                    false -> Bg
                end,
                Li = case al_truthy(SwapBo) of
                    true -> Bg;
                    false -> Og
                end,
                xa_be_x64_emit([148, AddrReg, Lb, Li, 0, 0], St);
                false -> case (al_truthy(OVarP) andalso (Og >= 0) andalso (not (Og =:= AddrReg))) of
                    true -> _Th1_1 = St,
                    _Th2_1 = xa_be_x64_load_op_gpr(OpBase, AddrReg, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                    xa_be_x64_emit([23, AddrReg, Og], _Th2_1);
                    false -> case (al_truthy(BVarP) andalso (Bg >= 0) andalso (not (Bg =:= AddrReg))) of
                        true -> _Th1_2 = St,
                        _Th2_2 = xa_be_x64_load_op_gpr(OpOff, AddrReg, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                        xa_be_x64_emit([23, AddrReg, Bg], _Th2_2);
                        false -> T0 = xa_be_x64_pick_gpr_temp(
                            case (Bg >= 0) of
                                true -> [AddrReg, Bg];
                                false -> [AddrReg]
                            end
                        ),
                        Tmp2 = xa_be_x64_fr_tmp2(Fr),
                        _Th1_3 = St,
                        _Th2_3 = xa_be_x64_emit([3, 5, Tmp2, T0], _Th1_3),
                        _Th3 = xa_be_x64_load_op_gpr(OpOff, T0, LocMap, Vmap, Fr, nil, DataMap, _Th2_3),
                        _Th4 = xa_be_x64_load_op_gpr(OpBase, AddrReg, LocMap, Vmap, Fr, nil, DataMap, _Th3),
                        _Th5 = xa_be_x64_emit([23, AddrReg, T0], _Th4),
                        xa_be_x64_emit([2, T0, 5, Tmp2], _Th5)
                    end
                end
            end
        end
    end.

%% Load width `ty` from `[base_reg + disp]` into `dst-xloc` (using `r11` or `t0` if needed)
xa_be_x64_load_from_mem(DstXloc, Ty, BaseReg, Disp, Fr, St) ->
    case (Ty =:= "f64") of
        true -> Dx = xa_be_x64_op_xmm_id(DstXloc),
        case (Dx >= 0) of
            true -> xa_be_x64_emit([95, Dx, BaseReg, Disp], St);
            false ->
                _Th1 = St,
                _Th2 = xa_be_x64_emit([2, 11, BaseReg, Disp], _Th1),
                xa_be_x64_store_gpr(DstXloc, 11, _Th2)
        end;
        false -> case (Ty =:= "f32") of
            true -> Dx_1 = xa_be_x64_op_xmm_id(DstXloc),
            case (Dx_1 >= 0) of
                true -> xa_be_x64_emit([114, Dx_1, BaseReg, Disp], St);
                false ->
                    _Th1_1 = St,
                    _Th2_1 = xa_be_x64_emit([135, 11, BaseReg, Disp], _Th1_1),
                    xa_be_x64_store_gpr(DstXloc, 11, _Th2_1)
            end;
            false -> case (Ty =:= "b1") of
                true -> Dg = xa_be_x64_op_gpr_id(DstXloc),
                case (Dg >= 0) of
                    true ->
                        _Th1_2 = St,
                        _Th2_2 = xa_be_x64_emit([38, Dg, BaseReg, Disp], _Th1_2),
                        _Th3 = xa_be_x64_emit([28, Dg, Dg], _Th2_2),
                        _Th4 = xa_be_x64_emit([140, "ne", Dg], _Th3),
                        xa_be_x64_emit([141, Dg], _Th4);
                    false ->
                        T0 = xa_be_x64_pick_gpr_temp(nil),
                        Tmp1 = xa_be_x64_fr_tmp1(Fr),
                        _Th1_3 = St,
                        _Th2_3 = xa_be_x64_emit([3, 5, Tmp1, T0], _Th1_3),
                        _Th3_1 = xa_be_x64_emit([38, T0, BaseReg, Disp], _Th2_3),
                        _Th4_1 = xa_be_x64_emit([28, T0, T0], _Th3_1),
                        _Th5 = xa_be_x64_emit([140, "ne", T0], _Th4_1),
                        _Th6 = xa_be_x64_emit([141, T0], _Th5),
                        _Th7 = xa_be_x64_store_gpr(DstXloc, T0, _Th6),
                        xa_be_x64_emit([2, T0, 5, Tmp1], _Th7)
                end;
                false -> case (Ty =:= "i8") of
                    true -> Dg_1 = xa_be_x64_op_gpr_id(DstXloc),
                    case (Dg_1 >= 0) of
                        true ->
                            _Th1_4 = St,
                            _Th2_4 = xa_be_x64_emit([38, Dg_1, BaseReg, Disp], _Th1_4),
                            xa_be_x64_wrap_reg_width(Dg_1, "i8", true, _Th2_4);
                        false ->
                            _Th1_5 = St,
                            _Th2_5 = xa_be_x64_emit([38, 11, BaseReg, Disp], _Th1_5),
                            _Th3_2 = xa_be_x64_wrap_reg_width(11, "i8", true, _Th2_5),
                            xa_be_x64_store_gpr(DstXloc, 11, _Th3_2)
                    end;
                    false -> case (Ty =:= "i16") of
                        true -> Dg_2 = xa_be_x64_op_gpr_id(DstXloc),
                        case (Dg_2 >= 0) of
                            true -> xa_be_x64_emit([143, Dg_2, BaseReg, Disp], St);
                            false ->
                                _Th1_6 = St,
                                _Th2_6 = xa_be_x64_emit([143, 11, BaseReg, Disp], _Th1_6),
                                xa_be_x64_store_gpr(DstXloc, 11, _Th2_6)
                        end;
                        false -> case (Ty =:= "i32") of
                            true -> Dg_3 = xa_be_x64_op_gpr_id(DstXloc),
                            case (Dg_3 >= 0) of
                                true ->
                                    _Th1_7 = St,
                                    _Th2_7 = xa_be_x64_emit([135, Dg_3, BaseReg, Disp], _Th1_7),
                                    xa_be_x64_wrap_reg_width(Dg_3, "i32", true, _Th2_7);
                                false ->
                                    _Th1_8 = St,
                                    _Th2_8 = xa_be_x64_emit([135, 11, BaseReg, Disp], _Th1_8),
                                    _Th3_3 = xa_be_x64_wrap_reg_width(11, "i32", true, _Th2_8),
                                    xa_be_x64_store_gpr(DstXloc, 11, _Th3_3)
                            end;
                            false -> Dg_4 = xa_be_x64_op_gpr_id(DstXloc),
                            case (Dg_4 >= 0) of
                                true -> xa_be_x64_emit([2, Dg_4, BaseReg, Disp], St);
                                false ->
                                    _Th1_9 = St,
                                    _Th2_9 = xa_be_x64_emit([2, 11, BaseReg, Disp], _Th1_9),
                                    xa_be_x64_store_gpr(DstXloc, 11, _Th2_9)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Clean 16-bit load via movsx (Op 143) or movzx (Op 245, when `zext-p`) r64, word ptr [base+disp].
xa_be_x64_load_i16_safe(DstXloc, BaseReg, Disp, ZextP, Fr, St) ->
    Dg = xa_be_x64_op_gpr_id(DstXloc),
    Opc = case al_truthy(ZextP) of
        true -> 245;
        false -> 143
    end,
    case (Dg >= 0) of
        true -> xa_be_x64_emit([Opc, Dg, BaseReg, Disp], St);
        false -> case (not (BaseReg =:= 11)) of
            true -> _Th1 = St,
            _Th2 = xa_be_x64_emit([Opc, 11, BaseReg, Disp], _Th1),
            xa_be_x64_store_gpr(DstXloc, 11, _Th2);
            false -> T0 = xa_be_x64_pick_gpr_temp([BaseReg]),
            Tmp1 = xa_be_x64_fr_tmp1(Fr),
            _Th1_1 = St,
            _Th2_1 = xa_be_x64_emit([3, 5, Tmp1, T0], _Th1_1),
            _Th3 = xa_be_x64_emit([Opc, T0, BaseReg, Disp], _Th2_1),
            _Th4 = xa_be_x64_store_gpr(DstXloc, T0, _Th3),
            xa_be_x64_emit([2, T0, 5, Tmp1], _Th4)
        end
    end.

%% Single-copy atomic 16-bit load via 8B-aligned qword read (for l.load.acq / l.load.sc)
xa_be_x64_load_i16_atomic(DstXloc, OpBase, OpOff, ZextP, LocMap, Vmap, Fr, DataMap, St) ->
    Dg = xa_be_x64_op_gpr_id(DstXloc),
    NeedSaveRcx = (not (Dg =:= 1)),
    T0 = case ((Dg >= 0) andalso (not (Dg =:= 1))) of
        true -> Dg;
        false -> xa_be_x64_pick_gpr_temp([1])
    end,
    NeedSaveT0 = (not (Dg =:= T0)),
    Tmp1 = xa_be_x64_fr_tmp1(Fr),
    Tmp3 = xa_be_x64_fr_tmp3(Fr),
    S0 = case al_truthy(NeedSaveRcx) of
        true -> xa_be_x64_emit([3, 5, Tmp1, 1], St);
        false -> St
    end,
    S1 = case al_truthy(NeedSaveT0) of
        true -> xa_be_x64_emit([3, 5, Tmp3, T0], S0);
        false -> S0
    end,
    S2a = begin
        _Th1 = S1,
        _Th2 = xa_be_x64_emit_addr_add(11, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, _Th1),
        _Th3 = xa_be_x64_emit([1, 1, 11], _Th2),
        _Th4 = xa_be_x64_emit([31, 1, 7], _Th3),
        _Th5 = xa_be_x64_emit([34, 1, 3], _Th4),
        _Th6 = xa_be_x64_emit([31, 11, -8], _Th5),
        _Th7 = xa_be_x64_emit([2, T0, 11, 0], _Th6),
        _Th8 = xa_be_x64_emit([58, T0], _Th7),
        xa_be_x64_emit([31, T0, 65535], _Th8)
    end,
    S2 = case al_truthy(ZextP) of
        true -> S2a;
        false -> xa_be_x64_wrap_reg_width(T0, "i16", true, S2a)
    end,
    S3 = case al_truthy(NeedSaveRcx) of
        true -> xa_be_x64_emit([2, 1, 5, Tmp1], S2);
        false -> S2
    end,
    S4 = xa_be_x64_store_gpr(DstXloc, T0, S3),
    case al_truthy(NeedSaveT0) of
        true -> xa_be_x64_emit([2, T0, 5, Tmp3], S4);
        false -> S4
    end.

%% Lower l.load / l.load.imm / l.load.vol / l.load.acq / l.load.sc, dispatching base+disp32
%% direct loads, computed addresses, and single-copy atomic 16-bit loads.
xa_be_x64_emit_load_ex(DstXloc, Args, Dty, AtomP, ZextP, LocMap, Vmap, Fr, DataMap, St) ->
    HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
    Mty = al_str(case al_truthy(HasTy) of
    true -> xa_air_v_op_arg1(al_car(Args));
    false -> Dty
end),
    Rem = case al_truthy(HasTy) of
        true -> al_cdr(Args);
        false -> Args
    end,
    OpBase = al_nth(0, Rem),
    OpOff = al_nth(1, Rem),
    BVarP = (xa_air_v_op_tag(OpBase) =:= var),
    BXloc = case al_truthy(BVarP) of
        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr);
        false -> nil
    end,
    Bg = case al_truthy(BVarP) of
        true -> xa_be_x64_op_gpr_id(BXloc);
        false -> -1
    end,
    OffImmP = case (xa_air_v_op_tag(OpOff) =:= 'imm-i') of
        true ->
            xa_be_x64_i32_fits(xa_air_v_op_arg1(OpOff));
        false -> nil
    end,
    OVarP = (xa_air_v_op_tag(OpOff) =:= var),
    Og = case al_truthy(OVarP) of
        true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpOff), LocMap, Vmap, Fr));
        false -> -1
    end,
    Dg = xa_be_x64_op_gpr_id(DstXloc),
    case (al_truthy(AtomP) andalso (Mty =:= "i16")) of
        true -> xa_be_x64_load_i16_atomic(DstXloc, OpBase, OpOff, ZextP, LocMap, Vmap, Fr, DataMap, St);
        false -> case ((Bg >= 0) andalso al_truthy(OffImmP)) of
            true -> Disp = xa_air_v_op_arg1(OpOff),
            case (al_truthy(ZextP) andalso (Mty =:= "i8")) of
                true -> Rd = case (Dg >= 0) of
                    true -> Dg;
                    false -> 11
                end,
                _Th1 = St,
                _Th2 = xa_be_x64_emit([38, Rd, Bg, Disp], _Th1),
                xa_be_x64_store_gpr(DstXloc, Rd, _Th2);
                false -> case (al_truthy(ZextP) andalso (Mty =:= "i32")) of
                    true -> Rd_1 = case (Dg >= 0) of
                        true -> Dg;
                        false -> 11
                    end,
                    _Th1_1 = St,
                    _Th2_1 = xa_be_x64_emit([135, Rd_1, Bg, Disp], _Th1_1),
                    xa_be_x64_store_gpr(DstXloc, Rd_1, _Th2_1);
                    false -> case (Mty =:= "i16") of
                        true -> xa_be_x64_load_i16_safe(DstXloc, Bg, Disp, ZextP, Fr, St);
                        false -> xa_be_x64_load_from_mem(DstXloc, Mty, Bg, Disp, Fr, St)
                    end
                end
            end;
            false -> case (((Mty =:= "i8") orelse (Mty =:= "b1")) andalso
                (al_truthy(xa_be_x64_sib_regs_ok_p(Bg, Og)) orelse al_truthy(xa_be_x64_sib_regs_ok_p(Og, Bg)))) of
                true -> SwapBo = (not al_truthy(xa_be_x64_sib_regs_ok_p(Bg, Og))),
                Sb = case al_truthy(SwapBo) of
                    true -> Og;
                    false -> Bg
                end,
                Si = case al_truthy(SwapBo) of
                    true -> Bg;
                    false -> Og
                end,
                Rd_2 = case (Dg >= 0) of
                    true -> Dg;
                    false -> 11
                end,
                case (Mty =:= "b1") of
                    true -> _Th1_2 = St,
                    _Th2_2 = xa_be_x64_emit([40, Rd_2, Sb, Si], _Th1_2),
                    _Th3 = xa_be_x64_emit([28, Rd_2, Rd_2], _Th2_2),
                    _Th4 = xa_be_x64_emit([140, "ne", Rd_2], _Th3),
                    _Th5 = xa_be_x64_emit([141, Rd_2], _Th4),
                    xa_be_x64_store_gpr(DstXloc, Rd_2, _Th5);
                    false -> case al_truthy(ZextP) of
                        true -> _Th1_3 = St,
                        _Th2_3 = xa_be_x64_emit([40, Rd_2, Sb, Si], _Th1_3),
                        xa_be_x64_store_gpr(DstXloc, Rd_2, _Th2_3);
                        false -> _Th1_4 = St,
                        _Th2_4 = xa_be_x64_emit([40, Rd_2, Sb, Si], _Th1_4),
                        _Th3_1 = xa_be_x64_wrap_reg_width(Rd_2, "i8", true, _Th2_4),
                        xa_be_x64_store_gpr(DstXloc, Rd_2, _Th3_1)
                    end
                end;
                false -> case ((al_truthy(xa_be_x64_w64_p(Mty)) orelse
                        (al_truthy(ZextP) andalso ((Mty =:= "i16") orelse (Mty =:= "i32")))) andalso
                    (al_truthy(xa_be_x64_sib_regs_ok_p(Bg, Og)) orelse al_truthy(xa_be_x64_sib_regs_ok_p(Og, Bg)))) of
                    true -> SwapBo_1 = (not al_truthy(xa_be_x64_sib_regs_ok_p(Bg, Og))),
                    Rd_3 = case (Dg >= 0) of
                        true -> Dg;
                        false -> 11
                    end,
                    Opc = case (Mty =:= "i16") of
                        true -> 246;
                        false -> case (Mty =:= "i32") of
                            true -> 247;
                            false -> 187
                        end
                    end,
                    _Th1_5 = St,
                    _Th2_5 = xa_be_x64_emit(
                        [
                            Opc,
                            Rd_3,
                            case al_truthy(SwapBo_1) of
                                true -> Og;
                                false -> Bg
                            end,
                            case al_truthy(SwapBo_1) of
                                true -> Bg;
                                false -> Og
                            end
                        ],
                        _Th1_5
                    ),
                    xa_be_x64_store_gpr(DstXloc, Rd_3, _Th2_5);
                    false -> UseT0 = ((Dg < 0) andalso (not (Mty =:= "f64")) andalso (not (Mty =:= "f32"))),
                    Areg = case al_truthy(UseT0) of
                        true -> xa_be_x64_pick_gpr_temp(nil);
                        false -> 11
                    end,
                    Tmp0 = xa_be_x64_fr_tmp0(Fr),
                    Disp_1 = case al_truthy(OffImmP) of
                        true -> xa_air_v_op_arg1(OpOff);
                        false -> 0
                    end,
                    St0 = case al_truthy(UseT0) of
                        true -> xa_be_x64_emit([3, 5, Tmp0, Areg], St);
                        false -> St
                    end,
                    St1 = case al_truthy(OffImmP) of
                        true -> xa_be_x64_load_op_gpr(OpBase, Areg, LocMap, Vmap, Fr, nil, DataMap, St0);
                        false -> xa_be_x64_emit_addr_add(Areg, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, St0)
                    end,
                    St2 = case (al_truthy(ZextP) andalso (Mty =:= "i8")) of
                        true -> Rd_4 = case (Dg >= 0) of
                            true -> Dg;
                            false -> 11
                        end,
                        _Th1_6 = St1,
                        _Th2_6 = xa_be_x64_emit([38, Rd_4, Areg, Disp_1], _Th1_6),
                        xa_be_x64_store_gpr(DstXloc, Rd_4, _Th2_6);
                        false -> case (al_truthy(ZextP) andalso (Mty =:= "i32")) of
                            true -> Rd_5 = case (Dg >= 0) of
                                true -> Dg;
                                false -> 11
                            end,
                            _Th1_7 = St1,
                            _Th2_7 = xa_be_x64_emit([135, Rd_5, Areg, Disp_1], _Th1_7),
                            xa_be_x64_store_gpr(DstXloc, Rd_5, _Th2_7);
                            false -> case (Mty =:= "i16") of
                                true -> xa_be_x64_load_i16_safe(DstXloc, Areg, Disp_1, ZextP, Fr, St1);
                                false -> xa_be_x64_load_from_mem(DstXloc, Mty, Areg, Disp_1, Fr, St1)
                            end
                        end
                    end,
                    case al_truthy(UseT0) of
                        true -> xa_be_x64_emit([2, Areg, 5, Tmp0], St2);
                        false -> St2
                    end
                end
            end
        end
    end.

%% Lower `l.load*` without forced zero-extension via `xa-be-x64-emit-load-ex`.
xa_be_x64_emit_load(DstXloc, Args, Dty, AtomP, LocMap, Vmap, Fr, DataMap, St) ->
    xa_be_x64_emit_load_ex(DstXloc, Args, Dty, AtomP, nil, LocMap, Vmap, Fr, DataMap, St).

%% Emit a sequentially-consistent memory barrier via locked `xchg [rbp+tmp2], r11`.
xa_be_x64_emit_sc_fence(Fr, St) ->
    _Th1 = St,
    _Th2 = xa_be_x64_emit([4, 11, 0], _Th1),
    xa_be_x64_emit([73, 5, xa_be_x64_fr_tmp2(Fr), 11], _Th2).

%% Lower `l.fence`: emit hardware I/O fences via opcode 186 (0=lfence, 1=sfence, 2=mfence) for io-acq/io-rel/io-seq,
%% preserving legacy `(ord ...)` lowering otherwise. On x86-64 sfence orders stores only (not a full release fence).
xa_be_x64_emit_fence(Ins, Args, Fr, St) ->
    IoOrd = xa_air_v_io_fence_ord(Args, xa_air_inst_attrs(Ins)),
    case (IoOrd =:= "io-acq") of
        true -> xa_be_x64_emit([186, 0], St);
        false -> case (IoOrd =:= "io-rel") of
            true -> xa_be_x64_emit([186, 1], St);
            false -> case (IoOrd =:= "io-seq") of
                true -> xa_be_x64_emit([186, 2], St);
                false -> Ord = begin
                    H = xa_air_v_get_attr(xa_air_inst_attrs(Ins), "ord"),
                    case (H =:= nil orelse H =:= []) of
                        true -> "sc";
                        false -> al_str(al_cdr(H))
                    end
                end,
                case ((Ord =:= "sc") orelse (Ord =:= "acqrel")) of
                    true ->
                        _Th1 = St,
                        _Th2 = xa_be_x64_emit([4, 11, 0], _Th1),
                        xa_be_x64_emit([73, 5, xa_be_x64_fr_tmp2(Fr), 11], _Th2);
                    false -> St
                end
            end
        end
    end.

%% Emit a typed store (f64/f32/b1/i8/i16/i32/i64/val) to [base+disp], using xchg or a
%% trailing SC fence when sequential consistency is required.
xa_be_x64_store_to_mem(Ty, BaseReg, Disp, OpVal, ScP, LocMap, Vmap, Fr, DataMap, St) ->
    VVarP = (xa_air_v_op_tag(OpVal) =:= var),
    VXloc = case al_truthy(VVarP) of
        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpVal), LocMap, Vmap, Fr);
        false -> nil
    end,
    Vg = case al_truthy(VVarP) of
        true -> xa_be_x64_op_gpr_id(VXloc);
        false -> -1
    end,
    Vx = case al_truthy(VVarP) of
        true -> xa_be_x64_op_xmm_id(VXloc);
        false -> -1
    end,
    St1 = case (Ty =:= "f64") of
        true -> case (Vx >= 0) of
            true -> xa_be_x64_emit([96, BaseReg, Disp, Vx], St);
            false ->
                T0 = xa_be_x64_pick_xmm_temp(Fr, nil),
                Tmp1 = xa_be_x64_fr_tmp1(Fr),
                _Th1 = St,
                _Th2 = xa_be_x64_emit_xmm_tmp_save(Fr, 5, Tmp1, T0, _Th1),
                _Th3 = xa_be_x64_load_op_xmm(OpVal, T0, LocMap, Vmap, Fr, DataMap, _Th2),
                _Th4 = xa_be_x64_emit([96, BaseReg, Disp, T0], _Th3),
                xa_be_x64_emit_xmm_tmp_rest(Fr, T0, 5, Tmp1, _Th4)
        end;
        false -> case (Ty =:= "f32") of
            true -> NeedCvt = ((not al_truthy(VVarP)) andalso (not (xa_air_v_op_tag(OpVal) =:= 'imm-i'))),
            case ((Vx >= 0) andalso (not al_truthy(NeedCvt))) of
                true -> xa_be_x64_emit([115, BaseReg, Disp, Vx], St);
                false ->
                    T0_1 = xa_be_x64_pick_xmm_temp(Fr, nil),
                    Tmp1_1 = xa_be_x64_fr_tmp1(Fr),
                    S0 = xa_be_x64_emit_xmm_tmp_save(Fr, 5, Tmp1_1, T0_1, St),
                    S1 = xa_be_x64_load_op_xmm(OpVal, T0_1, LocMap, Vmap, Fr, DataMap, S0),
                    S2 = case al_truthy(NeedCvt) of
                        true -> xa_be_x64_emit([117, T0_1, T0_1], S1);
                        false -> S1
                    end,
                    _Th1_1 = S2,
                    _Th2_1 = xa_be_x64_emit([115, BaseReg, Disp, T0_1], _Th1_1),
                    xa_be_x64_emit_xmm_tmp_rest(Fr, T0_1, 5, Tmp1_1, _Th2_1)
            end;
            false -> case (Ty =:= "b1") of
                true -> case (not (BaseReg =:= 11)) of
                    true ->
                        _Th1_2 = St,
                        _Th2_2 = xa_be_x64_load_op_gpr(OpVal, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                        _Th3_1 = xa_be_x64_emit([28, 11, 11], _Th2_2),
                        _Th4_1 = xa_be_x64_emit([140, "ne", 11], _Th3_1),
                        _Th5 = xa_be_x64_emit([141, 11], _Th4_1),
                        xa_be_x64_emit([39, BaseReg, Disp, 11], _Th5);
                    false ->
                        T0_2 = xa_be_x64_pick_gpr_temp([BaseReg]),
                        Tmp1_2 = xa_be_x64_fr_tmp1(Fr),
                        _Th1_3 = St,
                        _Th2_3 = xa_be_x64_emit([3, 5, Tmp1_2, T0_2], _Th1_3),
                        _Th3_2 = xa_be_x64_load_op_gpr(OpVal, T0_2, LocMap, Vmap, Fr, nil, DataMap, _Th2_3),
                        _Th4_2 = xa_be_x64_emit([28, T0_2, T0_2], _Th3_2),
                        _Th5_1 = xa_be_x64_emit([140, "ne", T0_2], _Th4_2),
                        _Th6 = xa_be_x64_emit([141, T0_2], _Th5_1),
                        _Th7 = xa_be_x64_emit([39, BaseReg, Disp, T0_2], _Th6),
                        xa_be_x64_emit([2, T0_2, 5, Tmp1_2], _Th7)
                end;
                false -> case (Ty =:= "i8") of
                    true -> case (Vg >= 0) of
                        true -> xa_be_x64_emit([39, BaseReg, Disp, Vg], St);
                        false -> case (not (BaseReg =:= 11)) of
                            true -> _Th1_4 = St,
                            _Th2_4 = xa_be_x64_load_op_gpr(OpVal, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_4),
                            xa_be_x64_emit([39, BaseReg, Disp, 11], _Th2_4);
                            false -> T0_3 = xa_be_x64_pick_gpr_temp([BaseReg]),
                            Tmp1_3 = xa_be_x64_fr_tmp1(Fr),
                            _Th1_5 = St,
                            _Th2_5 = xa_be_x64_emit([3, 5, Tmp1_3, T0_3], _Th1_5),
                            _Th3_3 = xa_be_x64_load_op_gpr(OpVal, T0_3, LocMap, Vmap, Fr, nil, DataMap, _Th2_5),
                            _Th4_3 = xa_be_x64_emit([39, BaseReg, Disp, T0_3], _Th3_3),
                            xa_be_x64_emit([2, T0_3, 5, Tmp1_3], _Th4_3)
                        end
                    end;
                    false -> case (Ty =:= "i16") of
                        true -> case (Vg >= 0) of
                            true -> xa_be_x64_emit([144, BaseReg, Disp, Vg], St);
                            false -> case (not (BaseReg =:= 11)) of
                                true -> _Th1_6 = St,
                                _Th2_6 = xa_be_x64_load_op_gpr(OpVal, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_6),
                                xa_be_x64_emit([144, BaseReg, Disp, 11], _Th2_6);
                                false -> T0_4 = xa_be_x64_pick_gpr_temp([BaseReg]),
                                Tmp1_4 = xa_be_x64_fr_tmp1(Fr),
                                _Th1_7 = St,
                                _Th2_7 = xa_be_x64_emit([3, 5, Tmp1_4, T0_4], _Th1_7),
                                _Th3_4 = xa_be_x64_load_op_gpr(OpVal, T0_4, LocMap, Vmap, Fr, nil, DataMap, _Th2_7),
                                _Th4_4 = xa_be_x64_emit([144, BaseReg, Disp, T0_4], _Th3_4),
                                xa_be_x64_emit([2, T0_4, 5, Tmp1_4], _Th4_4)
                            end
                        end;
                        false -> case (Ty =:= "i32") of
                            true -> case (Vg >= 0) of
                                true -> xa_be_x64_emit([136, BaseReg, Disp, Vg], St);
                                false -> case (not (BaseReg =:= 11)) of
                                    true -> _Th1_8 = St,
                                    _Th2_8 = xa_be_x64_load_op_gpr(OpVal, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_8),
                                    xa_be_x64_emit([136, BaseReg, Disp, 11], _Th2_8);
                                    false -> T0_5 = xa_be_x64_pick_gpr_temp([BaseReg]),
                                    Tmp1_5 = xa_be_x64_fr_tmp1(Fr),
                                    _Th1_9 = St,
                                    _Th2_9 = xa_be_x64_emit([3, 5, Tmp1_5, T0_5], _Th1_9),
                                    _Th3_5 = xa_be_x64_load_op_gpr(OpVal, T0_5, LocMap, Vmap, Fr, nil, DataMap, _Th2_9),
                                    _Th4_5 = xa_be_x64_emit([136, BaseReg, Disp, T0_5], _Th3_5),
                                    xa_be_x64_emit([2, T0_5, 5, Tmp1_5], _Th4_5)
                                end
                            end;
                            false -> case al_truthy(ScP) of
                                true -> case (not (BaseReg =:= 11)) of
                                    true ->
                                        _Th1_10 = St,
                                        _Th2_10 = xa_be_x64_load_op_gpr(OpVal, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_10),
                                        xa_be_x64_emit([73, BaseReg, Disp, 11], _Th2_10);
                                    false ->
                                        T0_6 = xa_be_x64_pick_gpr_temp([BaseReg]),
                                        Tmp1_6 = xa_be_x64_fr_tmp1(Fr),
                                        _Th1_11 = St,
                                        _Th2_11 = xa_be_x64_emit([3, 5, Tmp1_6, T0_6], _Th1_11),
                                        _Th3_6 = xa_be_x64_load_op_gpr(OpVal, T0_6, LocMap, Vmap, Fr, nil, DataMap, _Th2_11),
                                        _Th4_6 = xa_be_x64_emit([73, BaseReg, Disp, T0_6], _Th3_6),
                                        xa_be_x64_emit([2, T0_6, 5, Tmp1_6], _Th4_6)
                                end;
                                false -> case (Vg >= 0) of
                                    true -> xa_be_x64_emit([3, BaseReg, Disp, Vg], St);
                                    false ->
                                        Imm32 = xa_be_x64_const_i32_if_ok(OpVal, nil, DataMap),
                                        case (not (Imm32 =:= nil orelse Imm32 =:= [])) of
                                            true -> xa_be_x64_emit([142, BaseReg, Disp, Imm32], St);
                                            false -> case (not (BaseReg =:= 11)) of
                                                true -> _Th1_12 = St,
                                                _Th2_12 = xa_be_x64_load_op_gpr(OpVal, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_12),
                                                xa_be_x64_emit([3, BaseReg, Disp, 11], _Th2_12);
                                                false -> T0_7 = xa_be_x64_pick_gpr_temp([BaseReg]),
                                                Tmp1_7 = xa_be_x64_fr_tmp1(Fr),
                                                _Th1_13 = St,
                                                _Th2_13 = xa_be_x64_emit([3, 5, Tmp1_7, T0_7], _Th1_13),
                                                _Th3_7 = xa_be_x64_load_op_gpr(OpVal, T0_7, LocMap, Vmap, Fr, nil, DataMap, _Th2_13),
                                                _Th4_7 = xa_be_x64_emit([3, BaseReg, Disp, T0_7], _Th3_7),
                                                xa_be_x64_emit([2, T0_7, 5, Tmp1_7], _Th4_7)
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
    case (al_truthy(ScP) andalso
        ((Ty =:= "b1") orelse
            (Ty =:= "i8") orelse
            (Ty =:= "i16") orelse
            (Ty =:= "i32") orelse
            (Ty =:= "f32") orelse
            (Ty =:= "f64"))) of
        true -> xa_be_x64_emit_sc_fence(Fr, St1);
        false -> St1
    end.

%% Lower l.store / l.store.vol / l.store.rel / l.store.sc using direct [base+disp32] or an address temp.
xa_be_x64_emit_store(Args, ScP, LocMap, Vmap, Fr, DataMap, St) ->
    HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
    Rem = case al_truthy(HasTy) of
        true -> al_cdr(Args);
        false -> Args
    end,
    OpBase = al_nth(0, Rem),
    OpOff = al_nth(1, Rem),
    OpVal = al_nth(2, Rem),
    Mty = al_str(case al_truthy(HasTy) of
    true -> xa_air_v_op_arg1(al_car(Args));
    false -> case (xa_air_v_op_tag(OpVal) =:= var) of
        true -> case al_null(xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(OpVal))) of
            true -> "i64";
            false -> "val"
        end;
        false -> "i64"
    end
end),
    BVarP = (xa_air_v_op_tag(OpBase) =:= var),
    BXloc = case al_truthy(BVarP) of
        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr);
        false -> nil
    end,
    Bg = case al_truthy(BVarP) of
        true -> xa_be_x64_op_gpr_id(BXloc);
        false -> -1
    end,
    OffImmP = case (xa_air_v_op_tag(OpOff) =:= 'imm-i') of
        true ->
            xa_be_x64_i32_fits(xa_air_v_op_arg1(OpOff));
        false -> nil
    end,
    OVarP = (xa_air_v_op_tag(OpOff) =:= var),
    Og = case al_truthy(OVarP) of
        true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpOff), LocMap, Vmap, Fr));
        false -> -1
    end,
    VVarP = (xa_air_v_op_tag(OpVal) =:= var),
    VXloc = case al_truthy(VVarP) of
        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpVal), LocMap, Vmap, Fr);
        false -> nil
    end,
    Vg = case al_truthy(VVarP) of
        true -> xa_be_x64_op_gpr_id(VXloc);
        false -> -1
    end,
    case ((Bg >= 0) andalso al_truthy(OffImmP)) of
        true -> xa_be_x64_store_to_mem(Mty, Bg, xa_air_v_op_arg1(OpOff), OpVal, ScP, LocMap, Vmap, Fr, DataMap, St);
        false -> case ((not al_truthy(ScP)) andalso
            (Mty =:= "i8") andalso
            (al_truthy(xa_be_x64_sib_regs_ok_p(Bg, Og)) orelse al_truthy(xa_be_x64_sib_regs_ok_p(Og, Bg)))) of
            true -> SwapBo = (not al_truthy(xa_be_x64_sib_regs_ok_p(Bg, Og))),
            Sb = case al_truthy(SwapBo) of
                true -> Og;
                false -> Bg
            end,
            Si = case al_truthy(SwapBo) of
                true -> Bg;
                false -> Og
            end,
            case (Vg >= 0) of
                true -> xa_be_x64_emit([41, Sb, Si, Vg], St);
                false ->
                    _Th1 = St,
                    _Th2 = xa_be_x64_load_op_gpr(OpVal, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                    xa_be_x64_emit([41, Sb, Si, 11], _Th2)
            end;
            false -> case ((not al_truthy(ScP)) andalso
                al_truthy(xa_be_x64_w64_p(Mty)) andalso
                (al_truthy(xa_be_x64_sib_regs_ok_p(Bg, Og)) orelse al_truthy(xa_be_x64_sib_regs_ok_p(Og, Bg)))) of
                true -> SwapBo_1 = (not al_truthy(xa_be_x64_sib_regs_ok_p(Bg, Og))),
                Sb_1 = case al_truthy(SwapBo_1) of
                    true -> Og;
                    false -> Bg
                end,
                Si_1 = case al_truthy(SwapBo_1) of
                    true -> Bg;
                    false -> Og
                end,
                case (Vg >= 0) of
                    true -> xa_be_x64_emit([188, Sb_1, Si_1, Vg], St);
                    false ->
                        _Th1_1 = St,
                        _Th2_1 = xa_be_x64_load_op_gpr(OpVal, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                        xa_be_x64_emit([188, Sb_1, Si_1, 11], _Th2_1)
                end;
                false -> case ((not al_truthy(ScP)) andalso
                    (not (Mty =:= "b1")) andalso
                    ((Vg >= 0) orelse
                        (al_truthy(xa_be_x64_w64_p(Mty)) andalso
                            (not al_null(xa_be_x64_const_i32_if_ok(OpVal, nil, DataMap)))))) of
                    true -> Disp = case al_truthy(OffImmP) of
                        true -> xa_air_v_op_arg1(OpOff);
                        false -> 0
                    end,
                    St1 = case al_truthy(OffImmP) of
                        true -> xa_be_x64_load_op_gpr(OpBase, 11, LocMap, Vmap, Fr, nil, DataMap, St);
                        false -> xa_be_x64_emit_addr_add(11, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, St)
                    end,
                    xa_be_x64_store_to_mem(Mty, 11, Disp, OpVal, nil, LocMap, Vmap, Fr, DataMap, St1);
                    false -> Areg = xa_be_x64_pick_gpr_temp(
                        case (Vg >= 0) of
                            true -> [Vg];
                            false -> nil
                        end
                    ),
                    Tmp0 = xa_be_x64_fr_tmp0(Fr),
                    Disp_1 = case al_truthy(OffImmP) of
                        true -> xa_air_v_op_arg1(OpOff);
                        false -> 0
                    end,
                    St0 = xa_be_x64_emit([3, 5, Tmp0, Areg], St),
                    St1_1 = case al_truthy(OffImmP) of
                        true -> xa_be_x64_load_op_gpr(OpBase, Areg, LocMap, Vmap, Fr, nil, DataMap, St0);
                        false -> xa_be_x64_emit_addr_add(Areg, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, St0)
                    end,
                    _Th1_2 = St1_1,
                    _Th2_2 = xa_be_x64_store_to_mem(Mty, Areg, Disp_1, OpVal, ScP, LocMap, Vmap, Fr, DataMap, _Th1_2),
                    xa_be_x64_emit([2, Areg, 5, Tmp0], _Th2_2)
                end
            end
        end
    end.

%% Compute indexed byte address `base + idx * scale + disp` into areg without clobbering live vregs.
xa_be_x64_emit_idx_addr_clean(Areg, OpBase, OpIdx, OpSc, OpDisp, LocMap, Vmap, Fr, DataMap, St) ->
    BVarP = (xa_air_v_op_tag(OpBase) =:= var),
    Bg = case al_truthy(BVarP) of
        true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr));
        false -> -1
    end,
    ScVarP = ((not (OpSc =:= nil orelse OpSc =:= [])) andalso (xa_air_v_op_tag(OpSc) =:= var)),
    Sg = case al_truthy(ScVarP) of
        true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpSc), LocMap, Vmap, Fr));
        false -> -1
    end,
    DispVarP = ((not (OpDisp =:= nil orelse OpDisp =:= [])) andalso (xa_air_v_op_tag(OpDisp) =:= var)),
    Dg = case al_truthy(DispVarP) of
        true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpDisp), LocMap, Vmap, Fr));
        false -> -1
    end,
    ScImmP = ((not (OpSc =:= nil orelse OpSc =:= [])) andalso (xa_air_v_op_tag(OpSc) =:= 'imm-i')),
    ScVal = case (OpSc =:= nil orelse OpSc =:= []) of
        true -> 8;
        false -> case al_truthy(ScImmP) of
            true -> xa_air_v_op_arg1(OpSc);
            false -> -1
        end
    end,
    DispImmOk = case (OpDisp =:= nil orelse OpDisp =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (xa_air_v_op_tag(OpDisp) =:= 'imm-i') of
                true ->
                    xa_be_x64_i32_fits(xa_air_v_op_arg1(OpDisp));
                false -> nil
            end
    end,
    DispVal = case (OpDisp =:= nil orelse OpDisp =:= []) of
        true -> 0;
        false -> case al_truthy(DispImmOk) of
            true -> xa_air_v_op_arg1(OpDisp);
            false -> 0
        end
    end,
    Lsc = case (ScVal =:= 1) of
        true -> 0;
        false -> case (ScVal =:= 2) of
            true -> 1;
            false -> case (ScVal =:= 4) of
                true -> 2;
                false -> case (ScVal =:= 8) of
                    true -> 3;
                    false -> -1
                end
            end
        end
    end,
    UseR11T0 = case (not (Areg =:= 11)) of
        true ->
            case (not (Bg =:= 11)) of
                true ->
                    case (ScVal >= 0) of
                        true ->
                            case al_truthy(xa_be_x64_i32_fits(ScVal)) of true -> DispImmOk; false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case ((Bg >= 0) andalso (not (Bg =:= 11)) andalso (Lsc >= 0) andalso al_truthy(DispImmOk)) of
        true ->
            _Th1 = St,
            _Th2 = xa_be_x64_load_op_gpr(OpIdx, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1),
            xa_be_x64_emit([148, Areg, Bg, 11, Lsc, DispVal], _Th2);
        false ->
            Forb0 = case (Bg >= 0) of
                true -> [Areg, Bg];
                false -> [Areg]
            end,
            Forb1 = case (Sg >= 0) of
                true -> al_cons(Sg, Forb0);
                false -> Forb0
            end,
            Forb = case (Dg >= 0) of
                true -> al_cons(Dg, Forb1);
                false -> Forb1
            end,
            T0 = case al_truthy(UseR11T0) of
                true -> 11;
                false -> xa_be_x64_pick_gpr_temp(Forb)
            end,
            Tmp1 = xa_be_x64_fr_tmp1(Fr),
            St0 = case al_truthy(UseR11T0) of
                true -> St;
                false -> xa_be_x64_emit([3, 5, Tmp1, T0], St)
            end,
            St1 = xa_be_x64_load_op_gpr(OpIdx, T0, LocMap, Vmap, Fr, nil, DataMap, St0),
            St2 = case (ScVal =:= 1) of
                true -> St1;
                false -> case (ScVal =:= 2) of
                    true -> xa_be_x64_emit([34, T0, 1], St1);
                    false -> case (ScVal =:= 4) of
                        true -> xa_be_x64_emit([34, T0, 2], St1);
                        false -> case (ScVal =:= 8) of
                            true -> xa_be_x64_emit([34, T0, 3], St1);
                            false -> case ((ScVal >= 0) andalso al_truthy(xa_be_x64_i32_fits(ScVal))) of
                                true -> xa_be_x64_emit([77, T0, T0, ScVal], St1);
                                false -> _Th1_1 = St1,
                                _Th2_1 = xa_be_x64_load_op_gpr(OpSc, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                                xa_be_x64_emit([37, T0, 11], _Th2_1)
                            end
                        end
                    end
                end
            end,
            St3 = case ((not (OpDisp =:= nil orelse OpDisp =:= [])) andalso (not al_truthy(DispImmOk))) of
                true ->
                    _Th1_2 = St2,
                    _Th2_2 = xa_be_x64_load_op_gpr(OpDisp, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                    xa_be_x64_emit([23, T0, 11], _Th2_2);
                false -> St2
            end,
            St4 = begin
                _Th1_3 = St3,
                _Th2_3 = xa_be_x64_load_op_gpr(OpBase, Areg, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                xa_be_x64_emit([23, Areg, T0], _Th2_3)
            end,
            St5 = case (al_truthy(DispImmOk) andalso (not (DispVal =:= 0))) of
                true -> xa_be_x64_emit([11, Areg, DispVal], St4);
                false -> St4
            end,
            case al_truthy(UseR11T0) of
                true -> St5;
                false -> xa_be_x64_emit([2, T0, 5, Tmp1], St5)
            end
    end.

%% Extract an optional disp32 displacement for x86-64 SIB addressing, or nil if dynamic/out-of-range.
xa_be_x64_sib_disp_val(OpDisp) ->
    case (OpDisp =:= nil orelse OpDisp =:= []) of
        true -> 0;
        false -> case ((xa_air_v_op_tag(OpDisp) =:= 'imm-i') andalso
            al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(OpDisp)))) of
            true -> xa_air_v_op_arg1(OpDisp);
            false -> nil
        end
    end.

%% Extract an immediate index scale factor (default 8 when omitted), or -1 if dynamic.
xa_be_x64_imm_scale(OpSc) ->
    case (OpSc =:= nil orelse OpSc =:= []) of
        true -> 8;
        false -> case (xa_air_v_op_tag(OpSc) =:= 'imm-i') of
            true -> xa_air_v_op_arg1(OpSc);
            false -> -1
        end
    end.

%% Verify base/index GPRs are valid for direct x86-64 SIB encoding (rejecting r11 scratch and an rsp index).
xa_be_x64_sib_regs_ok_p(Bg, Ig) ->
    ((Bg >= 0) andalso
        (not (Bg =:= 11)) andalso
        (Ig >= 0) andalso
        (not (Ig =:= 11)) andalso
        (not (Ig =:= 4))).

%% Whether an immediate index scale has a register-only address form in xa-be-x64-emit-lea-scaled.
xa_be_x64_lea_scale_p(Sc) ->
    ((Sc =:= 1) orelse (Sc =:= 2) orelse (Sc =:= 4) orelse (Sc =:= 8) orelse (Sc =:= 16)).

%% r11 = bg + ig * sc for register-resident base and index (one lea-sib; scale 16 doubles the index first), so an
%% indexed f64/f32 access needs no saved temporary.
xa_be_x64_emit_lea_scaled(Bg, Ig, Sc, St) ->
    case (Sc =:= 16) of
        true -> _Th1 = St,
        _Th2 = xa_be_x64_emit([148, 11, Ig, Ig, 0, 0], _Th1),
        xa_be_x64_emit([148, 11, Bg, 11, 3, 0], _Th2);
        false -> xa_be_x64_emit(
            [
                148,
                11,
                Bg,
                Ig,
                case (Sc =:= 1) of
                    true -> 0;
                    false -> case (Sc =:= 2) of
                        true -> 1;
                        false -> case (Sc =:= 4) of
                            true -> 2;
                            false -> 3
                        end
                    end
                end,
                0
            ],
            St
        )
    end.

%% Lower indexed l.loadx using direct x86-64 SIB loads (scales 1/4/8) when legal, else clean address calc.
xa_be_x64_emit_loadx_ex(DstXloc, Args, Dty, ZextP, LocMap, Vmap, Fr, DataMap, St) ->
    HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
    Mty = al_str(case al_truthy(HasTy) of
    true -> xa_air_v_op_arg1(al_car(Args));
    false -> Dty
end),
    Rem = case al_truthy(HasTy) of
        true -> al_cdr(Args);
        false -> Args
    end,
    OpBase = al_nth(0, Rem),
    OpIdx = al_nth(1, Rem),
    Nrem = xa_list_len(Rem),
    OpSc = case (Nrem >= 3) of
        true -> al_nth(2, Rem);
        false -> nil
    end,
    OpDisp = case (Nrem >= 4) of
        true -> al_nth(3, Rem);
        false -> nil
    end,
    Dg = xa_be_x64_op_gpr_id(DstXloc),
    Bg = case (xa_air_v_op_tag(OpBase) =:= var) of
        true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr));
        false -> -1
    end,
    Ig = case (xa_air_v_op_tag(OpIdx) =:= var) of
        true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpIdx), LocMap, Vmap, Fr));
        false -> -1
    end,
    ScVal = xa_be_x64_imm_scale(OpSc),
    DispVal = xa_be_x64_sib_disp_val(OpDisp),
    SibBoth = xa_be_x64_sib_regs_ok_p(Bg, Ig),
    SibLoadIdx = ((not al_truthy(SibBoth)) andalso (Bg >= 0) andalso (not (Bg =:= 11)) andalso (Ig < 0)),
    SibLoadBase = ((not al_truthy(SibBoth)) andalso
        (Bg < 0) andalso
        (Ig >= 0) andalso
        (not (Ig =:= 11)) andalso
        (not ((Ig band 7) =:= 4))),
    SibOk = case (not (DispVal =:= nil orelse DispVal =:= [])) of
        true ->
            case SibBoth of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case SibLoadIdx of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> SibLoadBase end
            end;
        false -> nil
    end,
    SibB = case al_truthy(SibLoadBase) of
        true -> 11;
        false -> Bg
    end,
    SibI = case al_truthy(SibLoadIdx) of
        true -> 11;
        false -> Ig
    end,
    case (al_truthy(SibOk) andalso
        (ScVal =:= 8) andalso
        ((Mty =:= "i64") orelse (Mty =:= "val") orelse (Mty =:= "ptr"))) of
        true -> Rd = case (Dg >= 0) of
            true -> Dg;
            false -> 11
        end,
        St0 = case al_truthy(SibLoadIdx) of
            true -> xa_be_x64_load_op_gpr(OpIdx, 11, LocMap, Vmap, Fr, nil, DataMap, St);
            false -> case al_truthy(SibLoadBase) of
                true -> xa_be_x64_load_op_gpr(OpBase, 11, LocMap, Vmap, Fr, nil, DataMap, St);
                false -> St
            end
        end,
        _Th1 = St0,
        _Th2 = xa_be_x64_emit(
            case (DispVal =:= 0) of
                true -> [44, Rd, SibB, SibI];
                false -> [44, Rd, SibB, SibI, DispVal]
            end,
            _Th1
        ),
        xa_be_x64_store_gpr(DstXloc, Rd, _Th2);
        false -> case (al_truthy(SibOk) andalso (ScVal =:= 1) andalso al_truthy(xa_be_x64_w64_p(Mty))) of
            true -> Rd_1 = case (Dg >= 0) of
                true -> Dg;
                false -> 11
            end,
            St0_1 = case al_truthy(SibLoadIdx) of
                true -> xa_be_x64_load_op_gpr(OpIdx, 11, LocMap, Vmap, Fr, nil, DataMap, St);
                false -> case al_truthy(SibLoadBase) of
                    true -> xa_be_x64_load_op_gpr(OpBase, 11, LocMap, Vmap, Fr, nil, DataMap, St);
                    false -> St
                end
            end,
            _Th1_1 = St0_1,
            _Th2_1 = xa_be_x64_emit(
                case (DispVal =:= 0) of
                    true -> [187, Rd_1, SibB, SibI];
                    false -> [187, Rd_1, SibB, SibI, DispVal]
                end,
                _Th1_1
            ),
            xa_be_x64_store_gpr(DstXloc, Rd_1, _Th2_1);
            false -> case (al_truthy(SibOk) andalso (ScVal =:= 4) andalso (Mty =:= "i32")) of
                true -> Rd_2 = case (Dg >= 0) of
                    true -> Dg;
                    false -> 11
                end,
                Opc = case al_truthy(ZextP) of
                    true -> 42;
                    false -> 120
                end,
                St0_2 = case al_truthy(SibLoadIdx) of
                    true -> xa_be_x64_load_op_gpr(OpIdx, 11, LocMap, Vmap, Fr, nil, DataMap, St);
                    false -> case al_truthy(SibLoadBase) of
                        true -> xa_be_x64_load_op_gpr(OpBase, 11, LocMap, Vmap, Fr, nil, DataMap, St);
                        false -> St
                    end
                end,
                _Th1_2 = St0_2,
                _Th2_2 = xa_be_x64_emit(
                    case (DispVal =:= 0) of
                        true -> [Opc, Rd_2, SibB, SibI];
                        false -> [Opc, Rd_2, SibB, SibI, DispVal]
                    end,
                    _Th1_2
                ),
                xa_be_x64_store_gpr(DstXloc, Rd_2, _Th2_2);
                false -> case (al_truthy(SibOk) andalso
                    (ScVal =:= 1) andalso
                    ((Mty =:= "i32") orelse (al_truthy(ZextP) andalso (Mty =:= "i16")))) of
                    true -> Rd_3 = case (Dg >= 0) of
                        true -> Dg;
                        false -> 11
                    end,
                    Opc_1 = case (Mty =:= "i16") of
                        true -> 246;
                        false -> 247
                    end,
                    St0_3 = case al_truthy(SibLoadIdx) of
                        true -> xa_be_x64_load_op_gpr(OpIdx, 11, LocMap, Vmap, Fr, nil, DataMap, St);
                        false -> case al_truthy(SibLoadBase) of
                            true -> xa_be_x64_load_op_gpr(OpBase, 11, LocMap, Vmap, Fr, nil, DataMap, St);
                            false -> St
                        end
                    end,
                    St1 = xa_be_x64_emit(
                        case (DispVal =:= 0) of
                            true -> [Opc_1, Rd_3, SibB, SibI];
                            false -> [Opc_1, Rd_3, SibB, SibI, DispVal]
                        end,
                        St0_3
                    ),
                    St2 = case al_truthy(ZextP) of
                        true -> St1;
                        false -> xa_be_x64_wrap_reg_width(Rd_3, "i32", true, St1)
                    end,
                    xa_be_x64_store_gpr(DstXloc, Rd_3, St2);
                    false -> case (al_truthy(SibOk) andalso (ScVal =:= 1) andalso (Mty =:= "i8")) of
                        true -> Rd_4 = case (Dg >= 0) of
                            true -> Dg;
                            false -> 11
                        end,
                        St0_4 = case al_truthy(SibLoadIdx) of
                            true -> xa_be_x64_load_op_gpr(OpIdx, 11, LocMap, Vmap, Fr, nil, DataMap, St);
                            false -> case al_truthy(SibLoadBase) of
                                true -> xa_be_x64_load_op_gpr(OpBase, 11, LocMap, Vmap, Fr, nil, DataMap, St);
                                false -> St
                            end
                        end,
                        case al_truthy(ZextP) of
                            true ->
                                _Th1_3 = St0_4,
                                _Th2_3 = xa_be_x64_emit(
                                    case (DispVal =:= 0) of
                                        true -> [40, Rd_4, SibB, SibI];
                                        false -> [40, Rd_4, SibB, SibI, DispVal]
                                    end,
                                    _Th1_3
                                ),
                                xa_be_x64_store_gpr(DstXloc, Rd_4, _Th2_3);
                            false ->
                                _Th1_4 = St0_4,
                                _Th2_4 = xa_be_x64_emit(
                                    case (DispVal =:= 0) of
                                        true -> [40, Rd_4, SibB, SibI];
                                        false -> [40, Rd_4, SibB, SibI, DispVal]
                                    end,
                                    _Th1_4
                                ),
                                _Th3 = xa_be_x64_wrap_reg_width(Rd_4, "i8", true, _Th2_4),
                                xa_be_x64_store_gpr(DstXloc, Rd_4, _Th3)
                        end;
                        false -> case (al_truthy(SibOk) andalso (ScVal =:= 1) andalso (Mty =:= "b1") andalso (Dg >= 0)) of
                            true -> St0_5 = case al_truthy(SibLoadIdx) of
                                true -> xa_be_x64_load_op_gpr(OpIdx, 11, LocMap, Vmap, Fr, nil, DataMap, St);
                                false -> case al_truthy(SibLoadBase) of
                                    true -> xa_be_x64_load_op_gpr(OpBase, 11, LocMap, Vmap, Fr, nil, DataMap, St);
                                    false -> St
                                end
                            end,
                            _Th1_5 = St0_5,
                            _Th2_5 = xa_be_x64_emit(
                                case (DispVal =:= 0) of
                                    true -> [40, Dg, SibB, SibI];
                                    false -> [40, Dg, SibB, SibI, DispVal]
                                end,
                                _Th1_5
                            ),
                            _Th3_1 = xa_be_x64_emit([28, Dg, Dg], _Th2_5),
                            _Th4 = xa_be_x64_emit([140, "ne", Dg], _Th3_1),
                            xa_be_x64_emit([141, Dg], _Th4);
                            false -> case (((Mty =:= "f64") orelse (Mty =:= "f32")) andalso
                                al_truthy(SibBoth) andalso
                                (not (DispVal =:= nil orelse DispVal =:= [])) andalso
                                (xa_be_x64_op_xmm_id(DstXloc) >= 0) andalso
                                ((ScVal =:= 1) orelse (ScVal =:= 2) orelse (ScVal =:= 4) orelse (ScVal =:= 8))) of
                                true -> xa_be_x64_emit(
                                    [
                                        case (Mty =:= "f64") of
                                            true -> 196;
                                            false -> 197
                                        end,
                                        xa_be_x64_op_xmm_id(DstXloc),
                                        Bg,
                                        Ig,
                                        DispVal,
                                        case (ScVal =:= 1) of
                                            true -> 0;
                                            false -> case (ScVal =:= 2) of
                                                true -> 1;
                                                false -> case (ScVal =:= 4) of
                                                    true -> 2;
                                                    false -> 3
                                                end
                                            end
                                        end
                                    ],
                                    St
                                );
                                false -> case (((Mty =:= "f64") orelse (Mty =:= "f32")) andalso
                                    al_truthy(SibBoth) andalso
                                    (not (DispVal =:= nil orelse DispVal =:= [])) andalso
                                    al_truthy(xa_be_x64_lea_scale_p(ScVal))) of
                                    true -> xa_be_x64_load_from_mem(DstXloc, Mty, 11, DispVal, Fr, xa_be_x64_emit_lea_scaled(Bg, Ig, ScVal, St));
                                    false -> UseT0 = ((Dg < 0) andalso (not (Mty =:= "f64")) andalso (not (Mty =:= "f32"))),
                                    Areg = case al_truthy(UseT0) of
                                        true -> xa_be_x64_pick_gpr_temp(nil);
                                        false -> 11
                                    end,
                                    Tmp0 = xa_be_x64_fr_tmp0(Fr),
                                    St0_6 = case al_truthy(UseT0) of
                                        true -> xa_be_x64_emit([3, 5, Tmp0, Areg], St);
                                        false -> St
                                    end,
                                    Lsh = case (ScVal =:= 1) of
                                        true -> 0;
                                        false -> case (ScVal =:= 2) of
                                            true -> 1;
                                            false -> case (ScVal =:= 4) of
                                                true -> 2;
                                                false -> case (ScVal =:= 8) of
                                                    true -> 3;
                                                    false -> -1
                                                end
                                            end
                                        end
                                    end,
                                    St1_1 = case ((not al_truthy(UseT0)) andalso
                                        al_truthy(SibBoth) andalso
                                        (not (DispVal =:= nil orelse DispVal =:= [])) andalso
                                        (Lsh >= 0)) of
                                        true -> xa_be_x64_emit([148, 11, Bg, Ig, Lsh, DispVal], St0_6);
                                        false -> xa_be_x64_emit_idx_addr_clean(Areg, OpBase, OpIdx, OpSc, OpDisp, LocMap, Vmap, Fr, DataMap, St0_6)
                                    end,
                                    St2_1 = case (al_truthy(ZextP) andalso (Mty =:= "i8")) of
                                        true -> Rd_5 = case (Dg >= 0) of
                                            true -> Dg;
                                            false -> 11
                                        end,
                                        _Th1_6 = St1_1,
                                        _Th2_6 = xa_be_x64_emit([38, Rd_5, Areg, 0], _Th1_6),
                                        xa_be_x64_store_gpr(DstXloc, Rd_5, _Th2_6);
                                        false -> case (al_truthy(ZextP) andalso (Mty =:= "i32")) of
                                            true -> Rd_6 = case (Dg >= 0) of
                                                true -> Dg;
                                                false -> 11
                                            end,
                                            _Th1_7 = St1_1,
                                            _Th2_7 = xa_be_x64_emit([135, Rd_6, Areg, 0], _Th1_7),
                                            xa_be_x64_store_gpr(DstXloc, Rd_6, _Th2_7);
                                            false -> case (Mty =:= "i16") of
                                                true -> xa_be_x64_load_i16_safe(DstXloc, Areg, 0, ZextP, Fr, St1_1);
                                                false -> xa_be_x64_load_from_mem(DstXloc, Mty, Areg, 0, Fr, St1_1)
                                            end
                                        end
                                    end,
                                    case al_truthy(UseT0) of
                                        true -> xa_be_x64_emit([2, Areg, 5, Tmp0], St2_1);
                                        false -> St2_1
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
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

