% [Alien pure view (erlang) | 145 fns, 0 structs | 5 effectful]
-module(alien_mod).
-export([xcl_pv/1, xcl_k/1, xcl_ub/1, xcl_spv/2, xcl_splo/1, xcl_sphi/1, xcl_stk_p/1, xcl_min/2, xcl_max/2, xcl_join/2, xcl_widen/2, xcl_norm/1, xcl_rv/2, xcl_set/3, xcl_cget/2, xcl_cput/3, xcl_ckey/1, xcl_coff/1, xcl_init_st/2, xcl_set_args/2, xcl_cjoin_keys/5, xcl_rjoin/5, xcl_sjoin/3, xcl_req/3, xcl_ceq/3, xcl_seq/2, xcl_ea/2, xcl_cjoin_range/4, xcl_call_join/3, xcl_load/4, xcl_load_ex/5, xcl_cell_v/4, xcl_cstore/7, xcl_smear/3, xcl_smear_keys/3, xcl_store/5, xcl_store_ex/6, xcl_jkeys/3, xcl_wkeys/4, xcl_cmp_slots/3, xcl_finish/5, xcl_mload/3, xcl_mload_ex/5, xcl_saddr_err/2, xcl_addi_v/2, xcl_addi_v_ex/3, xcl_add2_v/2, xcl_lea_v/2, xcl_lea_v_ex/3, xcl_step_stack/4, xcl_a64_frame_err/3, xcl_step/3, xcl_refine/3, xcl_err_k/4, xcl_err/3, xcl_errs/3, xcl_prop/3, xcl_verdict_linear/3, xcl_cc_verdict/5, xcl_cond_chk/5, xcl_walk_cbr/5, xcl_zref/3, xcl_kname/2, xcl_sec_keys/3, xcl_ret_ecc/3, xcl_ret_ext/3, xcl_ret/3, xcl_sec_keys_c/3, xcl_cell_span/1, xcl_walk/4, xcl_fix/2, xcl_ins/7, xcl_bad/2, xcl_pub/4, xcl_memw/3, xcl_dec_loop/10, xcl_resolve/7, xcl_resolve_ex/10, xcl_x64_ecc_leaves/0, xcl_policy/2, xcl_policy_find/2, xcl_known_leaves/1, xcl_av/2, xcl_mapl/2, xcl_mapl_loop/3, xcl_lmin/2, xcl_print_all/1, xcl_range/3, xcl_unreached/4, xcl_cx_new/2, xcl_audit/7, xcl_audit_ex/9, xcl_s8/2, xcl_s32/2, xcl_disp/9, xcl_sib/7, xcl_modrm/4, xcl_b8/2, xcl_ow/2, xcl_eop/10, xcl_mregs/1, xcl_vd/1, xcl_x86_cls/1, xcl_jcc/4, xcl_x86_pfx/7, xcl_x86_dec/4, xcl_alu_ss/2, xcl_alu_name/1, xcl_x86_alu/7, xcl_x86_grp1/7, xcl_x86_grp2/7, xcl_x86_grp3/7, xcl_x86_grp5/7, xcl_x86_movs/7, xcl_x86_1b/8, xcl_x86_0f/7, xcl_x86_gpr0f/7, xcl_xop/12, xcl_same_rr/3, xcl_x86_sse/7, xcl_x86_adx/6, xcl_x86_0f38/6, xcl_x86_0f3a/6, xcl_x86_vex/4, xcl_vk/2, xcl_vex_form/3, xcl_vex_op/9, xcl_vex_build/8, xcl_x86_evex/4, xcl_evex_form/5, xcl_evex_op/10, xcl_hex/1, xcl_unhex/3, xcl_cstr/2, xcl_shdr/3, xcl_find_symtab/4, xcl_ptload_ok/9, xcl_syms/11, xcl_elf/1, xcl_report/4, xcl_run_syms/9, xcl_run_elf/2, xcl_run_hex/3]).

%% Public value with unsigned upper bound ub (-1 = unbounded; bounds past 2^32 widen to unbounded).
% -spec xcl_pv(integer()) -> integer().
xcl_pv(Ub) ->
    case ((Ub < 0) orelse (Ub > 4294967296)) of
        true -> 1;
        false -> al_wrap((1 + al_wrap((8 * al_wrap((Ub + 1))))))
    end.

%% Kind of an abstract value.
% -spec xcl_k(integer()) -> integer().
xcl_k(V) ->
    (V band 7).

%% Upper bound of a public value, -1 when unbounded or not a public scalar.
% -spec xcl_ub(integer()) -> integer().
xcl_ub(V) ->
    case (xcl_k(V) =:= 1) of
        true -> al_wrap(((V bsr 3) - 1));
        false -> -1
    end.

%% Stack pointer value with offset range [lo, hi] (X when out of range).
% -spec xcl_spv(integer(), integer()) -> integer().
xcl_spv(Lo, Hi) ->
    case ((Lo < -1000000) orelse (Hi > 1000000) orelse (Lo > Hi)) of
        true -> 4;
        false -> al_wrap((5 + al_wrap((8 * al_wrap((al_wrap((Lo + 2097152)) + al_wrap((4194304 * al_wrap((Hi + 2097152))))))))))
    end.

%% Lowest offset of a stack pointer value.
% -spec xcl_splo(integer()) -> integer().
xcl_splo(V) ->
    al_wrap((((V bsr 3) band 4194303) - 2097152)).

%% Highest offset of a stack pointer value.
% -spec xcl_sphi(integer()) -> integer().
xcl_sphi(V) ->
    al_wrap(((V bsr 25) - 2097152)).

%% True for stack pointer kinds (X or SP).
% -spec xcl_stk_p(integer()) -> boolean().
xcl_stk_p(V) ->
    ((xcl_k(V) =:= 4) orelse (xcl_k(V) =:= 5)).

%% Smaller / larger of two integers.
% -spec xcl_min(integer(), integer()) -> integer().
xcl_min(A, B) ->
    case (A < B) of
        true -> A;
        false -> B
    end.

% -spec xcl_max(integer(), integer()) -> integer().
xcl_max(A, B) ->
    case (A > B) of
        true -> A;
        false -> B
    end.

%% Least upper bound of two abstract values.
% -spec xcl_join(integer(), integer()) -> integer().
xcl_join(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case ((A =:= 2) orelse (B =:= 2)) of
            true -> 2;
            false -> case ((xcl_k(A) =:= 5) andalso (xcl_k(B) =:= 5)) of
                true -> xcl_spv(xcl_min(xcl_splo(A), xcl_splo(B)), xcl_max(xcl_sphi(A), xcl_sphi(B)));
                false -> case (al_truthy(xcl_stk_p(A)) orelse al_truthy(xcl_stk_p(B)) orelse (A =:= 7) orelse (B =:= 7)) of
                    true -> 4;
                    false -> case (al_truthy(xcl_global_p(A)) andalso al_truthy(xcl_global_p(B))) of
                        true -> 27;
                        false -> case ((A =:= 0) orelse (B =:= 0) orelse (xcl_k(A) =:= 3) orelse (xcl_k(B) =:= 3)) of
                            true -> 0;
                            false -> case ((xcl_k(A) =:= 6) andalso (xcl_k(B) =:= 6)) of
                                true -> 6;
                                false -> case ((A =:= 14) andalso (xcl_k(B) =:= 1)) of
                                    true -> xcl_join(xcl_pv(1), B);
                                    false -> case ((B =:= 14) andalso (xcl_k(A) =:= 1)) of
                                        true -> xcl_join(A, xcl_pv(1));
                                        false -> case ((xcl_k(A) =:= 1) andalso (xcl_k(B) =:= 1)) of
                                            true -> case ((xcl_ub(A) < 0) orelse (xcl_ub(B) < 0)) of
                                                true -> 1;
                                                false -> xcl_pv(xcl_max(xcl_ub(A), xcl_ub(B)))
                                            end;
                                            false -> 1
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

%% Join with widening: a growing stack range becomes X and a growing public bound becomes unbounded.
% -spec xcl_widen(integer(), integer()) -> integer().
xcl_widen(Old, New) ->
    J = xcl_join(Old, New),
    case (J =:= Old) of
        true -> Old;
        false -> case (xcl_k(J) =:= 5) of
            true -> 4;
            false -> case (xcl_k(J) =:= 1) of
                true -> 1;
                false -> J
            end
        end
    end.

%% Result of an arithmetic instruction over value v: stack pointers and wide-pointer upper sentinel (7) become X (4),
%% context/global/TCB provenance (`k == 3` or `M = 0`) becomes M (0: loads as secret, forbids secret stores).
% -spec xcl_norm(integer()) -> integer().
xcl_norm(V) ->
    case (V =:= 2) of
        true -> 2;
        false -> case (al_truthy(xcl_stk_p(V)) orelse (V =:= 7)) of
            true -> 4;
            false -> case ((V =:= 0) orelse (xcl_k(V) =:= 3)) of
                true -> 0;
                false -> 1
            end
        end
    end.

%% Value of register key k.
% -spec xcl_rv(any(), integer()) -> integer().
xcl_rv(St, K) ->
    al_at(al_at(St, 0), K).

%% State with register key k set to v.
% -spec xcl_set(any(), integer(), integer()) -> any().
xcl_set(St, K, V) ->
    al_vec([i64_vec_set(al_at(St, 0), K, V), al_at(St, 1)]).

%% Value of frame cell c (never-written cells are secret fail-closed).
% -spec xcl_cget(any(), integer()) -> integer().
xcl_cget(St, C) ->
    al_map_get_or(al_at(St, 1), C, 2).

%% State with frame cell c set to v.
% -spec xcl_cput(any(), integer(), integer()) -> any().
xcl_cput(St, C, V) ->
    al_vec([al_at(St, 0), al_put(al_at(St, 1), C, V)]).

%% Frame cell holding byte offset off (relative to the entry stack pointer).
% -spec xcl_ckey(integer()) -> integer().
xcl_ckey(Off) ->
    (al_wrap((Off + 1048576)) bsr 2).

%% Byte offset of the first byte of frame cell c.
% -spec xcl_coff(integer()) -> integer().
xcl_coff(C) ->
    al_wrap((al_wrap((C * 4)) - 1048576)).

%% Entry state: every register public, the stack pointer at offset 0, argument registers from `args` (key . value).
%% Slots 85 (`gs-tcb-active` = 0) and 86 (`active-catch-idx` = -1) track slow-shim %gs and catch-handler state.
% -spec xcl_init_st(integer(), any()) -> any().
xcl_init_st(Spk, Args) ->
    St = xcl_set(al_vec([al_vec(lists:duplicate(87, 1)), #{}]), Spk, xcl_spv(0, 0)),
    xcl_set(xcl_set(xcl_set(xcl_set(xcl_set_args(St, Args), 81, -1), 84, 0), 85, 0), 86, -1).

%% State with every (key . value) of args written.
xcl_set_args(St, Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> St;
        false -> xcl_set_args(xcl_set(St, al_car(al_car(Args)), al_cdr(al_car(Args))), al_cdr(Args))
    end.

%% Pointwise join (widening when w) of frame cells over keys ks.
%% Enforce lattice: public < absent (unwritten -> secret on read) < 2 (secret-written -> must wipe on ret).
% -spec xcl_cjoin_keys(any(), any(), any(), any(), boolean()) -> any().
xcl_cjoin_keys(Ks, Acc, A, B, W) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            C = al_car(Ks),
            Ha = maps:is_key(C, A),
            Hb = maps:is_key(C, B),
            case (al_truthy(Ha) andalso al_truthy(Hb)) of
                true -> X = maps:get(C, A, nil),
                Y = maps:get(C, B, nil),
                xcl_cjoin_keys(
                    al_cdr(Ks),
                    al_put(Acc, C, case al_truthy(W) of
                        true -> xcl_widen(X, Y);
                        false -> xcl_join(X, Y)
                    end),
                    A,
                    B,
                    W
                );
                false -> case ((al_truthy(Ha) andalso (maps:get(C, A, nil) =:= 2)) orelse
                    (al_truthy(Hb) andalso (maps:get(C, B, nil) =:= 2))) of
                    true -> xcl_cjoin_keys(al_cdr(Ks), al_put(Acc, C, 2), A, B, W);
                    false -> xcl_cjoin_keys(al_cdr(Ks), Acc, A, B, W)
                end
            end
    end.

%% Pointwise join of register keys i..80 into the i64-vec acc.
% -spec xcl_rjoin(any(), any(), any(), integer(), boolean()) -> any().
xcl_rjoin(Acc, Ra, Rb, I, W) ->
    case (I > 80) of
        true -> Acc;
        false ->
            X = al_at(Ra, I),
            Y = al_at(Rb, I),
            V = case (X =:= Y) of
                true -> X;
                false -> case al_truthy(W) of
                    true -> xcl_widen(X, Y);
                    false -> xcl_join(X, Y)
                end
            end,
            xcl_rjoin(
                case (V =:= X) of
                    true -> Acc;
                    false -> i64_vec_set(Acc, I, V)
                end,
                Ra,
                Rb,
                al_wrap((I + 1)),
                W
            )
    end.

%% Join of two states (widening when w); the compare tuple (81..83) survives only when all three slots match.
% -spec xcl_sjoin(any(), any(), boolean()) -> any().
xcl_sjoin(A, B, W) ->
    Ra = al_at(A, 0),
    Rb = al_at(B, 0),
    R0 = xcl_rjoin(Ra, Ra, Rb, 0, W),
    CmpOk = ((al_at(Ra, 81) =:= al_at(Rb, 81)) andalso
        (al_at(Ra, 82) =:= al_at(Rb, 82)) andalso
        (al_at(Ra, 83) =:= al_at(Rb, 83))),
    R1 = case al_truthy(CmpOk) of
        true -> R0;
        false -> i64_vec_set(i64_vec_set(i64_vec_set(R0, 81, -1), 82, -1), 83, 0)
    end,
    Va = al_at(Ra, 84),
    Vb = al_at(Rb, 84),
    R2 = case (Va >= Vb) of
        true -> R1;
        false -> i64_vec_set(R1, 84, Vb)
    end,
    Ga = al_at(Ra, 85),
    Gb = al_at(Rb, 85),
    R3 = i64_vec_set(R2, 85, xcl_min(Ga, Gb)),
    Ca = al_at(Ra, 86),
    Cb = al_at(Rb, 86),
    R4 = i64_vec_set(
        R3,
        86,
        case (Ca =:= Cb) of
            true -> Ca;
            false -> -1
        end
    ),
    Cs = xcl_cjoin_keys(
        maps:keys(al_at(B, 1)),
        xcl_cjoin_keys(maps:keys(al_at(A, 1)), #{}, al_at(A, 1), al_at(B, 1), W),
        al_at(A, 1),
        al_at(B, 1),
        W
    ),
    al_vec([R4, Cs]).

%% True when register vectors agree on keys i..86.
% -spec xcl_req(any(), any(), integer()) -> boolean().
xcl_req(Ra, Rb, I) ->
    case (I > 86) of
        true -> true;
        false -> case (al_at(Ra, I) =:= al_at(Rb, I)) of
            true -> xcl_req(Ra, Rb, al_wrap((I + 1)));
            false -> nil
        end
    end.

%% True when every cell of map a has the same value in b (-1 sentinel keeps absent distinct from public 1).
% -spec xcl_ceq(any(), any(), any()) -> boolean().
xcl_ceq(Ks, A, B) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (al_map_get_or(A, al_car(Ks), -1) =:= al_map_get_or(B, al_car(Ks), -1)) of
            true -> xcl_ceq(al_cdr(Ks), A, B);
            false -> nil
        end
    end.

%% State equality.
% -spec xcl_seq(any(), any()) -> boolean().
xcl_seq(A, B) ->
    case al_truthy(xcl_req(al_at(A, 0), al_at(B, 0), 0)) of
        true ->
            case al_truthy(xcl_ceq(maps:keys(al_at(A, 1)), al_at(A, 1), al_at(B, 1))) of
                true ->
                    xcl_ceq(maps:keys(al_at(B, 1)), al_at(B, 1), al_at(A, 1));
                false -> nil
            end;
        false -> nil
    end.

%% Classify the address of mem: (vec kind lo hi) with kind 0 = stack bytes [lo, hi] (first-byte offsets), 1 = stack
%% at an unknown offset, 2 = context field lo, 3 = public pointer, 4 = pc-relative global, 5 = secret address.
xcl_ea(St, Mem) ->
    B = al_at(Mem, 0),
    X = al_at(Mem, 1),
    D = al_at(Mem, 2),
    Bv = case (B >= 0) of
        true -> xcl_rv(St, B);
        false -> 1
    end,
    Xv = case (X >= 0) of
        true -> xcl_rv(St, X);
        false -> xcl_pv(0)
    end,
    case ((Bv =:= 2) orelse (Xv =:= 2)) of
        true -> al_vec([5, 0, 0]);
        false -> case ((B =:= -2) orelse ((B =:= -1) andalso (X =:= -1))) of
            true -> al_vec([4, 0, 0]);
            false -> case al_truthy(xcl_stk_p(Xv)) of
                true -> al_vec([1, 0, 0]);
                false -> case (xcl_k(Bv) =:= 5) of
                    true -> U = xcl_ub(Xv),
                    case ((U < 0) orelse (U > 1000000) orelse (al_wrap((xcl_sphi(Bv) - xcl_splo(Bv))) > 1000000)) of
                        true -> al_vec([1, 0, 0]);
                        false ->
                            al_vec([
                                0,
                                al_wrap((xcl_splo(Bv) + D)),
                                al_wrap((al_wrap((xcl_sphi(Bv) + D)) + al_wrap((U * al_at(Mem, 5)))))
                            ])
                    end;
                    false -> case (Bv =:= 4) of
                        true -> al_vec([1, 0, 0]);
                        false -> case ((Bv =:= 0) orelse
                            (Xv =:= 0) orelse
                            (Bv =:= 43) orelse
                            ((xcl_k(Bv) =:= 3) andalso (X >= 0)) orelse
                            (xcl_k(Xv) =:= 3)) of
                            true -> al_vec([6, 0, 0]);
                            false -> case ((xcl_k(Bv) =:= 3) andalso (X < 0)) of
                                true -> al_vec([2, D, Bv]);
                                false -> al_vec([3, 0, 0])
                            end
                        end
                    end
                end
            end
        end
    end.

%% Join of cells c..ce starting from acc.
% -spec xcl_cjoin_range(any(), integer(), integer(), integer()) -> integer().
xcl_cjoin_range(St, C, Ce, Acc) ->
    case (C > Ce) of
        true -> Acc;
        false -> xcl_cjoin_range(St, al_wrap((C + 1)), Ce, xcl_join(Acc, xcl_cget(St, C)))
    end.

%% Join of every recorded frame cell starting from acc.
% -spec xcl_call_join(any(), any(), integer()) -> integer().
xcl_call_join(St, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xcl_call_join(St, al_cdr(Ks), xcl_join(Acc, xcl_cget(St, al_car(Ks))))
    end.

%% Value loaded from address class ea with width w (pubm: every public pointer reads public data).
%% SP(lo, hi) and C survive only across an exact 4-byte-aligned 8-byte reload whose upper cell holds the
%% wide-pointer sentinel 7; all other loads normalize SP -> X and C/7 -> P.
% -spec xcl_load(any(), any(), integer(), boolean()) -> integer().
xcl_load(St, Ea, W, Pubm) ->
    xcl_load_ex(St, Ea, W, Pubm, 0).

%% Policy-aware variant of `xcl-load`: enforces exact provenance subkinds for slow trampolines (`pk == 6`) and
%% AArch64 TC save/restore helpers (`pk == 7`) without changing HW leaf (`pk 0..3`) behavior (`sub == 3`).
% -spec xcl_load_ex(any(), any(), integer(), boolean(), integer()) -> integer().
xcl_load_ex(St, Ea, W, Pubm, Pk) ->
    K = al_at(Ea, 0),
    case (K =:= 0) of
        true -> Lo = al_at(Ea, 1),
        Exact = (Lo =:= al_at(Ea, 2)),
        Al = ((Lo band 3) =:= 0),
        C0 = xcl_ckey(Lo),
        Ce = xcl_ckey(al_wrap((al_at(Ea, 2) + al_wrap((W - 1))))),
        V0 = xcl_cget(St, C0),
        case (al_truthy(Exact) andalso
            al_truthy(Al) andalso
            (W =:= 8) andalso
            ((xcl_k(V0) =:= 3) orelse (xcl_k(V0) =:= 5) orelse (xcl_k(V0) =:= 6)) andalso
            (xcl_cget(St, al_wrap((C0 + 1))) =:= 7)) of
            true -> V0;
            false ->
                V = xcl_cjoin_range(St, al_wrap((C0 + 1)), Ce, V0),
                case (V =:= 2) of
                    true -> 2;
                    false -> case ((xcl_k(V) =:= 1) andalso (xcl_ub(V) >= 0)) of
                        true -> case (C0 =:= Ce) of
                            true -> V;
                            false -> case (al_truthy(Exact) andalso
                                al_truthy(Al) andalso
                                (W =< 8) andalso
                                (xcl_cjoin_range(St, al_wrap((C0 + 2)), Ce, xcl_cget(St, al_wrap((C0 + 1)))) =:= xcl_pv(0))) of
                                true -> V0;
                                false -> 1
                            end
                        end;
                        false -> xcl_norm(V)
                    end
                end
        end;
        false -> case (K =:= 1) of
            true -> 2;
            false -> case (K =:= 2) of
                true -> D = al_at(Ea, 1),
                Sub = al_at(Ea, 2),
                case (Sub =:= 3) of
                    true -> 1;
                    false -> case (Sub =:= 11) of
                        true -> case (D =:= 0) of
                            true -> 11;
                            false -> case (D =:= 208) of
                                true -> 19;
                                false -> case (D =:= 344) of
                                    true -> al_map_get_or(al_at(St, 1), -1, 1);
                                    false -> case (D =:= 352) of
                                        true -> al_map_get_or(al_at(St, 1), -2, 1);
                                        false -> case (D =:= 360) of
                                            true -> 27;
                                            false -> case (D =:= 70032) of
                                                true -> 43;
                                                false -> 1
                                            end
                                        end
                                    end
                                end
                            end
                        end;
                        false -> case (Sub =:= 51) of
                            true -> 1;
                            false -> case al_truthy(xcl_global_p(Sub)) of
                                true -> 1;
                                false -> case ((Sub =:= 35) andalso (Pk =:= 7) andalso (D >= 0) andalso (al_wrap((D + W)) =< 120)) of
                                    true -> case (D =:= 0) of
                                        true -> 19;
                                        false -> case (D =:= 48) of
                                            true -> 27;
                                            false -> 1
                                        end
                                    end;
                                    false -> 2
                                end
                            end
                        end
                    end
                end;
                false -> case ((K =:= 4) orelse al_truthy(Pubm)) of
                    true -> 1;
                    false -> 2
                end
            end
        end
    end.

%% Part of a store of v that lands in the cell at byte o: SP(lo, hi), C subkinds, and NZ/EXACT1 stay only on exact
%% 4-byte-aligned 8-byte stores (low cell holds v, upper cell holds sentinel 7); bounds below 2^32 stay on the first
%% cell with P(0) above; unaligned or mismatched-width stores normalize SP -> X and C/bounds -> P.
% -spec xcl_cell_v(integer(), integer(), integer(), integer()) -> integer().
xcl_cell_v(V, O, Lo, W) ->
    K = xcl_k(V),
    case (K =:= 6) of
        true -> case ((W =:= 8) andalso ((Lo band 3) =:= 0)) of
            true ->
                case (O =:= Lo) of
                    true -> V;
                    false -> 7
                end;
            false -> 1
        end;
        false -> case ((K =:= 3) orelse (K =:= 5)) of
            true -> case ((W =:= 8) andalso ((Lo band 3) =:= 0)) of
                true ->
                    case (O =:= Lo) of
                        true -> V;
                        false -> 7
                    end;
                false -> xcl_norm(V)
            end;
            false -> case ((W > 4) andalso (not ((Lo band 3) =:= 0))) of
                true -> case (V =:= xcl_pv(0)) of
                    true -> V;
                    false -> xcl_norm(V)
                end;
                false -> case ((W =< 4) orelse (not (K =:= 1)) orelse (xcl_ub(V) < 0)) of
                    true -> V;
                    false -> case (xcl_ub(V) >= 4294967296) of
                        true -> 1;
                        false -> case (O =:= Lo) of
                            true -> V;
                            false -> xcl_pv(0)
                        end
                    end
                end
            end
        end
    end.

%% Store v over bytes [lo, hi + w): cells fully covered by an exact (lo = hi) store take v; weak stores join into
%% already-written cells and record only secrets into previously unwritten cells (preserving unwritten-read secrecy).
% -spec xcl_cstore(any(), integer(), integer(), integer(), integer(), integer(), boolean()) -> any().
xcl_cstore(St, C, Ce, Lo, End, V, Strong) ->
    case (C > Ce) of
        true -> St;
        false ->
            O = xcl_coff(C),
            Full = case al_truthy(Strong) of
                true ->
                    ((O >= Lo) andalso (al_wrap((O + 4)) =< End));
                false -> nil
            end,
            Cv = xcl_cell_v(V, O, Lo, al_wrap((End - Lo))),
            Nv = xcl_norm(V),
            St1 = case al_truthy(Full) of
                true -> xcl_cput(St, C, Cv);
                false -> case maps:is_key(C, al_at(St, 1)) of
                    true -> xcl_cput(St, C, xcl_join(xcl_cget(St, C), Nv));
                    false -> case (Nv =:= 2) of
                        true -> xcl_cput(St, C, 2);
                        false -> St
                    end
                end
            end,
            xcl_cstore(St1, al_wrap((C + 1)), Ce, Lo, End, V, Strong)
    end.

%% Join v into every frame cell from the stack pointer value sp up to the entry stack pointer and every recorded cell.
% -spec xcl_smear(any(), integer(), integer()) -> any().
xcl_smear(St, Sp, V) ->
    Lo = case (xcl_k(Sp) =:= 5) of
        true -> xcl_splo(Sp);
        false -> 0
    end,
    St1 = xcl_cstore(St, xcl_ckey(Lo), al_wrap((xcl_ckey(0) - 1)), Lo, 0, V, nil),
    xcl_smear_keys(St1, maps:keys(al_at(St1, 1)), V).

%% Join v into every cell of ks.
% -spec xcl_smear_keys(any(), any(), integer()) -> any().
xcl_smear_keys(St, Ks, V) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> St;
        false -> xcl_smear_keys(xcl_cput(St, al_car(Ks), xcl_join(xcl_cget(St, al_car(Ks)), V)), al_cdr(Ks), V)
    end.

%% Store v of width w at address class ea: (pair state error-or-nil).
% -spec xcl_store(any(), any(), integer(), integer(), integer()) -> any().
xcl_store(St, Ea, W, V, Sp) ->
    xcl_store_ex(St, Ea, W, V, Sp, 0).

%% Policy-aware variant of `xcl-store`: slow trampolines (`pk == 6`) may save `SP` (rbp/rsp/x29/sp) into TCB (`k == 2`),
%% remembering TCB_TRAP_FP (344) / TCB_TRAP_SP (352) for catch-handler frame reload, and split `st[84]` on exact
%% Policy-aware variant of `xcl-store`: enforces strict provenance separation on TCB (`11`), TCB_HI (`51`),
%% write-only CATCH_REC (`19`), read-only GLOBAL (`27`), and bounded TC_SAVE_BUF (`35`), clears stale trap FP/SP
%% (`-1`/`-2`) on non-SP stores, and splits `st[84]` ONLY on exact literal `EXACT1 (14)` (never `P(1)`).
% -spec xcl_store_ex(any(), any(), integer(), integer(), integer(), integer()) -> any().
xcl_store_ex(St, Ea, W, V, Sp, Pk) ->
    K = al_at(Ea, 0),
    Vk = xcl_k(V),
    case (K =:= 0) of
        true -> Lo = al_at(Ea, 1),
        End = al_wrap((al_at(Ea, 2) + W)),
        case (End > 0) of
            true -> al_cons(St, "stack store above the entry stack pointer");
            false ->
                Exact = (Lo =:= al_at(Ea, 2)),
                IsFlag1 = case (Pk =:= 6) of
                    true ->
                        case al_truthy(Exact) of
                            true ->
                                ((W =:= 8) andalso (V =:= 14) andalso (xcl_rv(St, 84) =:= 0));
                            false -> nil
                        end;
                    false -> nil
                end,
                St1 = xcl_cstore(St, xcl_ckey(Lo), xcl_ckey(al_wrap((End - 1))), Lo, End, V, Exact),
                [case al_truthy(IsFlag1) of
    true -> xcl_set(St1, 84, 2);
    false -> St1
end]
        end;
        false -> case (K =:= 1) of
            true -> al_cons(xcl_smear(St, Sp, V), case (V =:= 2) of
    true -> "secret stored to the stack at an unbounded offset";
    false -> nil
end);
            false -> case ((K =:= 2) andalso (not (al_at(Ea, 2) =:= 3))) of
                true -> D = al_at(Ea, 1),
                Sub = al_at(Ea, 2),
                PubSc = ((Vk =:= 1) orelse (Vk =:= 6)),
                case (V =:= 2) of
                    true -> al_cons(St, "secret stored into TCB/context memory");
                    false -> case (Sub =:= 11) of
                        true -> case (D =:= 0) of
                            true -> al_cons(St, "TCB self-pointer [TCB+0] is read-only");
                            false -> case (D =:= 208) of
                                true -> case ((V =:= 19) orelse (V =:= xcl_pv(0))) of
                                    true -> [St];
                                    false -> al_cons(St, "invalid non-CATCH_REC value stored to TCB catch-stack head [TCB+208]")
                                end;
                                false -> case ((D =:= 344) orelse (D =:= 352)) of
                                    true -> Ck = case (D =:= 344) of
                                        true -> -1;
                                        false -> -2
                                    end,
                                    case ((W =:= 8) andalso (Vk =:= 5)) of
                                        true -> [xcl_cput(St, Ck, V)];
                                        false -> case al_truthy(PubSc) of
                                            true -> [xcl_cput(St, Ck, 1)];
                                            false -> al_cons(St, "invalid value stored to TCB trap FP/SP")
                                        end
                                    end;
                                    false -> case (D =:= 360) of
                                        true -> case al_truthy(xcl_global_p(V)) of
                                            true -> Ci = xcl_global_ci(V),
                                            [case (Ci >= 0) of
    true -> xcl_set(St, 86, Ci);
    false -> St
end];
                                            false -> case al_truthy(PubSc) of
                                                true -> [St];
                                                false -> al_cons(St, "invalid value stored to TCB trap IP [TCB+360]")
                                            end
                                        end;
                                        false -> case (D =:= 70032) of
                                            true -> case ((V =:= 43) orelse al_truthy(PubSc)) of
                                                true -> [St];
                                                false -> al_cons(St, "invalid value stored to TCB saved gs_base")
                                            end;
                                            false -> case al_truthy(PubSc) of
                                                true -> [St];
                                                false -> al_cons(St, "pointer/SP value stored to scalar TCB slot")
                                            end
                                        end
                                    end
                                end
                            end
                        end;
                        false -> case (Sub =:= 51) of
                            true -> case al_truthy(PubSc) of
                                true -> [St];
                                false -> al_cons(St, "non-scalar value stored to shifted TCB slot")
                            end;
                            false -> case (Sub =:= 19) of
                                true -> case ((D =:= 0) andalso ((V =:= 19) orelse (V =:= xcl_pv(0)))) of
                                    true -> [St];
                                    false -> case (((D =:= 8) orelse (D =:= 16)) andalso (Vk =:= 5)) of
                                        true -> [St];
                                        false -> case ((D =:= 24) andalso al_truthy(xcl_global_p(V))) of
                                            true -> [St];
                                            false -> al_cons(St, "invalid offset or value stored to CATCH_REC")
                                        end
                                    end
                                end;
                                false -> case ((Sub =:= 35) andalso (Pk =:= 7)) of
                                    true -> case ((D < 0) orelse (al_wrap((D + W)) > 120)) of
                                        true -> al_cons(St, "TC save buffer store outside [0, 120)");
                                        false -> case ((D =:= 0) andalso ((V =:= 19) orelse al_truthy(PubSc))) of
                                            true -> [St];
                                            false -> case ((D =:= 48) andalso (al_truthy(xcl_global_p(V)) orelse al_truthy(PubSc))) of
                                                true -> [St];
                                                false -> case al_truthy(PubSc) of
                                                    true -> [St];
                                                    false -> al_cons(St, "invalid value stored to TC save buffer")
                                                end
                                            end
                                        end
                                    end;
                                    false -> case al_truthy(xcl_global_p(Sub)) of
                                        true -> al_cons(St, "plain store to GLOBAL memory forbidden");
                                        false -> al_cons(St, "store through disallowed context subkind")
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case al_truthy(xcl_stk_p(V)) of
                    true -> al_cons(St, "stack pointer stored outside the frame");
                    false -> case ((V =:= 2) andalso (K =:= 2)) of
                        true -> al_cons(St, "secret stored into the public context struct");
                        false -> case ((V =:= 2) andalso (K =:= 4)) of
                            true -> al_cons(St, "secret stored to pc-relative global memory");
                            false -> case ((V =:= 2) andalso (K =:= 6)) of
                                true -> al_cons(St, "secret stored through a pointer that may alias context or global memory");
                                false -> case (((Vk =:= 3) orelse (V =:= 0)) andalso ((K =:= 2) orelse (K =:= 4) orelse (K =:= 6))) of
                                    true -> al_cons(St, "context/global pointer stored into public-read memory");
                                    false -> case (K =:= 5) of
                                        true -> al_cons(St, "secret-indexed memory access");
                                        false -> [St]
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Join of the values of register keys ks starting from acc (-1 = no value yet).
% -spec xcl_jkeys(any(), any(), integer()) -> integer().
xcl_jkeys(St, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xcl_jkeys(
                St,
                al_cdr(Ks),
                begin
                    V = xcl_rv(St, al_car(Ks)),
                    case (Acc =:= -1) of
                        true -> V;
                        false -> xcl_join(Acc, V)
                    end
                end
            )
    end.

%% Write v to every key of ks (the flags key fk records only public/secret) and refresh the compare slots.
% -spec xcl_wkeys(any(), any(), integer(), integer()) -> any().
xcl_wkeys(St, Ks, V, Fk) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> St;
        false ->
            K = al_car(Ks),
            St1 = xcl_set(
                St,
                K,
                case (K =:= Fk) of
                    true ->
                        case (V =:= 2) of
                            true -> 2;
                            false -> 1
                        end;
                    false -> V
                end
            ),
            A = xcl_rv(St1, 81),
            xcl_wkeys(
                case ((A >= 0) andalso (not (K =:= Fk)) andalso ((K =:= A) orelse (K =:= xcl_rv(St1, 82)))) of
                    true -> xcl_set(St1, 81, -1);
                    false -> St1
                end,
                al_cdr(Ks),
                V,
                Fk
            )
    end.

%% Record the compare facts of ins (a b imm) or clear them when ins writes the flags without a compare.
% -spec xcl_cmp_slots(any(), any(), integer()) -> any().
xcl_cmp_slots(St, Ins, Fk) ->
    C = al_at(Ins, 10),
    case (not (C =:= nil orelse C =:= [])) of
        true -> xcl_set(xcl_set(xcl_set(St, 81, al_at(C, 0)), 82, al_at(C, 1)), 83, al_at(C, 2));
        false -> case al_truthy(member(Fk, al_at(Ins, 2))) of
            true -> xcl_set(St, 81, -1);
            false -> St
        end
    end.

%% Finish an instruction: write v to its destinations, zero its zero-destinations, store to memory when it writes
%% memory, refresh compare facts. Returns (pair state errors).
% -spec xcl_finish(any(), any(), integer(), any(), any()) -> any().
xcl_finish(St, Ins, V, Av, Errs) ->
    Fk = al_at(Av, 1),
    Pk = case (al_len(Av) > 4) of
        true -> al_at(al_at(Av, 4), 0);
        false -> 0
    end,
    St1 = xcl_wkeys(St, al_at(Ins, 2), V, Fk),
    St2 = xcl_wkeys(
        St1,
        case al_null(al_at(Ins, 8)) of
            true -> nil;
            false -> al_at(Ins, 8)
        end,
        1,
        Fk
    ),
    Mem = al_at(Ins, 4),
    R = case ((not (Mem =:= nil orelse Mem =:= [])) andalso (al_at(Mem, 4) >= 2)) of
        true -> xcl_store_ex(St2, xcl_ea(St, Mem), al_at(Mem, 3), V, xcl_rv(St, al_at(Av, 0)), Pk);
        false -> [St2]
    end,
    al_cons(xcl_cmp_slots(al_car(R), Ins, Fk), case al_null(al_cdr(R)) of
    true -> Errs;
    false -> al_cons(al_cdr(R), Errs)
end).

%% Value read through the load operand of ins (or `none` when it has none), failing closed on secret-indexed
%% addresses and (for secret-bearing leaves, pubm=nil) stack loads at or above the entry stack pointer
%% (except exact incoming caller stack-arg slots on 12-arg AEAD C-ABI shims).
% -spec xcl_mload(any(), any(), boolean()) -> {integer(), any()}.
xcl_mload(St, Ins, Pubm) ->
    xcl_mload_ex(St, Ins, Pubm, nil, "").

%% Policy-aware variant of `xcl-mload`.
% -spec xcl_mload_ex(any(), any(), boolean(), any(), string()) -> {integer(), any()}.
xcl_mload_ex(St, Ins, Pubm, Pol, Arch) ->
    Mem = al_at(Ins, 4),
    case ((Mem =:= nil orelse Mem =:= []) orelse (al_at(Mem, 4) =:= 2)) of
        true -> [-1];
        false ->
            Ea = xcl_ea(St, Mem),
            Pk = case (Pol =:= nil orelse Pol =:= []) of
                true -> 0;
                false -> al_at(Pol, 0)
            end,
            case (al_at(Ea, 0) =:= 5) of
                true -> al_cons(2, "secret-indexed memory access");
                false -> case ((al_at(Ea, 0) =:= 2) andalso (al_at(Ea, 2) =:= 19) andalso (not (al_at(Mem, 4) =:= 0))) of
                    true -> al_cons(2, "load from write-only CATCH_REC");
                    false -> case ((al_at(Ea, 0) =:= 2) andalso
                        (al_at(Ea, 2) =:= 35) andalso
                        ((not (Pk =:= 7)) orelse
                            (al_at(Ea, 1) < 0) orelse
                            (al_wrap((al_at(Ea, 1) + al_at(Mem, 3))) > 120))) of
                        true -> al_cons(2, "TC save buffer load outside [0, 120)");
                        false -> case ((not al_truthy(Pubm)) andalso
                            (al_at(Ea, 0) =:= 0) andalso
                            (al_wrap((al_at(Ea, 2) + al_at(Mem, 3))) > 0)) of
                            true -> case ((not (Pol =:= nil orelse Pol =:= [])) andalso
                                (al_at(Ea, 1) =:= al_at(Ea, 2)) andalso
                                al_truthy(xcl_shim_stack_arg_ok_p(Arch, Pol, al_at(Ea, 1), al_wrap((al_at(Ea, 2) + al_at(Mem, 3)))))) of
                                true -> [1];
                                false -> al_cons(2, "stack load above the entry stack pointer")
                            end;
                            false -> [case al_truthy(Pubm) of
    true -> 1;
    false -> xcl_load_ex(St, Ea, al_at(Mem, 3), Pubm, Pk)
end]
                        end
                    end
                end
            end
    end.

%% Store-address check for stores whose value is computed later: a secret base/index is an error.
xcl_saddr_err(St, Ins) ->
    Mem = al_at(Ins, 4),
    case ((not (Mem =:= nil orelse Mem =:= [])) andalso
        (al_at(Mem, 4) =:= 2) andalso
        (al_at(xcl_ea(St, Mem), 0) =:= 5)) of
        true -> "secret-indexed memory access";
        false -> nil
    end.

%% Value of an add-immediate: stack offsets shift, context/global pointers downgrade to M (0) for HW leaves
%% (or stay C for slow trampolines/TC helpers `pk >= 6` so TCB+imm accesses remain classified as TCB).
% -spec xcl_addi_v(integer(), integer()) -> integer().
xcl_addi_v(V, Imm) ->
    xcl_addi_v_ex(V, Imm, 0).

%% Policy-aware variant of `xcl-addi-v` with strict provenance transitions for TCB/CATCH_REC/GLOBAL/TCB_HI.
% -spec xcl_addi_v_ex(integer(), integer(), integer()) -> integer().
xcl_addi_v_ex(V, Imm, Pk) ->
    case (xcl_k(V) =:= 5) of
        true -> xcl_spv(al_wrap((xcl_splo(V) + Imm)), al_wrap((xcl_sphi(V) + Imm)));
        false -> case (V =:= 2) of
            true -> 2;
            false -> case al_truthy(xcl_stk_p(V)) of
                true -> 4;
                false -> case ((Pk >= 6) andalso (V =:= 11)) of
                    true -> case ((Imm =:= 8704) orelse (Imm =:= 66624)) of
                        true -> 19;
                        false -> case (Imm >= 4096) of
                            true -> 51;
                            false -> 0
                        end
                    end;
                    false -> case ((Pk =:= 6) andalso (V =:= 51)) of
                        true -> case ((Imm =:= 512) orelse (Imm =:= 1088)) of
                            true -> 19;
                            false -> case (Imm >= 0) of
                                true -> 51;
                                false -> 0
                            end
                        end;
                        false -> case ((Pk =:= 6) andalso (V =:= 19) andalso (Imm =:= 32)) of
                            true -> 19;
                            false -> case ((Pk >= 4) andalso al_truthy(xcl_global_p(V)) andalso (Imm >= 0) andalso (Imm < 4096)) of
                                true -> V;
                                false -> case ((xcl_k(V) =:= 3) orelse (V =:= 0)) of
                                    true -> 0;
                                    false -> case ((Imm >= 0) andalso (xcl_ub(V) >= 0)) of
                                        true -> xcl_pv(al_wrap((xcl_ub(V) + Imm)));
                                        false -> 1
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Value of a register add a + b: a stack pointer plus a bounded public index widens its range.
% -spec xcl_add2_v(integer(), integer()) -> integer().
xcl_add2_v(A, B) ->
    case ((A =:= 2) orelse (B =:= 2)) of
        true -> 2;
        false -> case ((xcl_k(A) =:= 5) andalso (xcl_ub(B) >= 0)) of
            true -> xcl_spv(xcl_splo(A), al_wrap((xcl_sphi(A) + xcl_ub(B))));
            false -> case ((xcl_k(B) =:= 5) andalso (xcl_ub(A) >= 0)) of
                true -> xcl_spv(xcl_splo(B), al_wrap((xcl_sphi(B) + xcl_ub(A))));
                false -> case ((xcl_ub(A) >= 0) andalso (xcl_ub(B) >= 0)) of
                    true -> xcl_pv(al_wrap((xcl_ub(A) + xcl_ub(B))));
                    false -> xcl_norm(xcl_join(A, B))
                end
            end
        end
    end.

%% Value of `lea` of mem (materialized RIP-relative or context-derived addresses become M = 0 via xcl-norm/join;
%% for shims `pk >= 4`, RIP-relative becomes GLOBAL (27), and `[TCB + 0x2200/0x10440]` / `[CATCH_REC + 32]` become CATCH_REC (19)).
% -spec xcl_lea_v(any(), any()) -> integer().
xcl_lea_v(St, Mem) ->
    xcl_lea_v_ex(St, Mem, 0).

%% Policy-aware variant of `xcl-lea-v`.
% -spec xcl_lea_v_ex(any(), any(), integer()) -> integer().
xcl_lea_v_ex(St, Mem, Pk) ->
    B = al_at(Mem, 0),
    X = al_at(Mem, 1),
    D = al_at(Mem, 2),
    Bv = case (B >= 0) of
        true -> xcl_rv(St, B);
        false -> 1
    end,
    Xv = case (X >= 0) of
        true -> xcl_rv(St, X);
        false -> xcl_pv(0)
    end,
    case ((Bv =:= 2) orelse (Xv =:= 2)) of
        true -> 2;
        false -> case ((Pk >= 4) andalso (B =:= -2)) of
            true -> 27;
            false -> case (B =:= -2) of
                true -> 0;
                false -> case ((Pk =:= 6) andalso (Bv =:= 11) andalso (X < 0)) of
                    true -> case ((D =:= 8704) orelse (D =:= 66624)) of
                        true -> 19;
                        false -> case (D >= 4096) of
                            true -> 51;
                            false -> 0
                        end
                    end;
                    false -> case ((Pk =:= 6) andalso (Bv =:= 19) andalso (X < 0) andalso (D =:= 32)) of
                        true -> 19;
                        false -> case ((xcl_k(Bv) =:= 5) andalso (xcl_ub(Xv) >= 0)) of
                            true -> xcl_spv(
                                al_wrap((xcl_splo(Bv) + D)),
                                al_wrap((al_wrap((xcl_sphi(Bv) + D)) + al_wrap((xcl_ub(Xv) * al_at(Mem, 5)))))
                            );
                            false -> xcl_norm(xcl_join(Bv, Xv))
                        end
                    end
                end
            end
        end
    end.

%% Push/pop/stos transfer: (pair state errors).
% -spec xcl_step_stack(any(), any(), integer(), any()) -> any().
xcl_step_stack(St, Ins, Op, Av) ->
    Spk = al_at(Av, 0),
    Sp = xcl_rv(St, Spk),
    case ((Op < 10) andalso (not ((xcl_k(Sp) =:= 5) andalso (xcl_splo(Sp) =:= xcl_sphi(Sp))))) of
        true -> [St | ["push/pop with an untracked stack pointer"]];
        false -> case (Op =:= 8) of
            true -> O = al_wrap((xcl_splo(Sp) - 8)),
            xcl_finish(
                xcl_set(St, Spk, xcl_spv(O, O)),
                al_vec([0, 0, nil, nil, al_vec([Spk, -1, 0, 8, 2, 1]), -1, "", nil, nil, 0, nil, 0]),
                xcl_rv(St, al_car(al_at(Ins, 3))),
                Av,
                nil
            );
            false -> case (Op =:= 9) of
                true -> O_1 = xcl_splo(Sp),
                [xcl_set(
    xcl_set(
        xcl_set(St, Spk, xcl_spv(al_wrap((O_1 + 8)), al_wrap((O_1 + 8)))),
        al_car(al_at(Ins, 2)),
        xcl_load(St, al_vec([0, O_1, O_1]), 8, nil)
    ),
    81,
    -1
)];
                false -> Dv = xcl_rv(St, 7),
                Cv = xcl_rv(St, 1),
                case ((Dv =:= 2) orelse (Cv =:= 2)) of
                    true -> [St | ["secret-indexed memory access"]];
                    false ->
                        R = xcl_store(
                            St,
                            case al_truthy(xcl_stk_p(Dv)) of
                                true -> al_vec([1, 0, 0]);
                                false -> case (Dv =:= 0) of
                                    true -> al_vec([6, 0, 0]);
                                    false -> case (Dv =:= 3) of
                                        true -> al_vec([2, 0, 0]);
                                        false -> al_vec([3, 0, 0])
                                    end
                                end
                            end,
                            1,
                            xcl_rv(St, 0),
                            xcl_rv(St, Spk)
                        ),
                        al_cons(xcl_set(xcl_set(xcl_set(al_car(R), 7, xcl_norm(Dv)), 1, xcl_pv(0)), 81, -1), case al_null(al_cdr(R)) of
    true -> nil;
    false -> [al_cdr(R)]
end)
                end
            end
        end
    end.

%% AArch64 has no red zone: tracked stack accesses must fit in the currently allocated frame
%% (except exact incoming caller stack-arg reads on 12-arg AEAD C-ABI shims).
xcl_a64_frame_err(St, Ins, Av) ->
    Mem = al_at(Ins, 4),
    case ((Mem =:= nil orelse Mem =:= []) orelse (not (al_at(Av, 0) =:= 31))) of
        true -> nil;
        false ->
            Ea = xcl_ea(St, Mem),
            K = al_at(Ea, 0),
            Sp = xcl_rv(St, 31),
            Pol = case (al_len(Av) > 4) of
                true -> al_at(Av, 4);
                false -> nil
            end,
            case (K =:= 1) of
                true -> "unbounded offset in AArch64 stack access";
                false -> case ((K =:= 0) andalso
                    (al_at(Mem, 4) =:= 1) andalso
                    (not (Pol =:= nil orelse Pol =:= [])) andalso
                    (al_at(Ea, 1) =:= al_at(Ea, 2)) andalso
                    al_truthy(xcl_shim_stack_arg_ok_p("aarch64", Pol, al_at(Ea, 1), al_wrap((al_at(Ea, 2) + al_at(Mem, 3)))))) of
                    true -> nil;
                    false -> case ((K =:= 0) andalso
                        ((not (xcl_k(Sp) =:= 5)) orelse
                            (al_at(Ea, 1) < xcl_sphi(Sp)) orelse
                            (al_wrap((al_at(Ea, 2) + al_at(Mem, 3))) > 0))) of
                        true -> "stack access outside the allocated frame";
                        false -> nil
                    end
                end
            end
    end.

%% Transfer of one non-branch instruction under arch info av (vec spk fk vkeys pubm [pol arch]): (pair state errors).
xcl_step(St, Ins, Av) ->
    Op = al_at(Ins, 1),
    Fk = al_at(Av, 1),
    Pubm = al_at(Av, 3),
    Pol = case (al_len(Av) > 4) of
        true -> al_at(Av, 4);
        false -> nil
    end,
    Pk = case (Pol =:= nil orelse Pol =:= []) of
        true -> 0;
        false -> al_at(Pol, 0)
    end,
    Arch = case (al_len(Av) > 5) of
        true -> al_at(Av, 5);
        false -> ""
    end,
    Ml = xcl_mload_ex(St, Ins, Pubm, Pol, Arch),
    Lv = al_car(Ml),
    TcErr = xcl_shim_tc_reg_err(Arch, Pk, Ins),
    Err = case TcErr of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xcl_a64_frame_err(St, Ins, Av) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_cdr(Ml) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xcl_saddr_err(St, Ins)
                    end
            end
    end,
    E0 = case (Err =:= nil orelse Err =:= []) of
        true -> nil;
        false -> [Err]
    end,
    Sv = xcl_jkeys(
        St,
        al_at(Ins, 3),
        case (Lv =:= -1) of
            true -> -1;
            false -> Lv
        end
    ),
    Gv = case (Sv =:= -1) of
        true -> 1;
        false -> Sv
    end,
    case (Op =:= 14) of
        true -> [St];
        false -> case (Op >= 8) of
            true -> case (Op =< 10) of
                true -> xcl_step_stack(St, Ins, Op, Av);
                false -> case (Op =:= 11) of
                    true -> xcl_finish(St, Ins, xcl_addi_v_ex(xcl_rv(St, al_car(al_at(Ins, 3))), al_at(Ins, 9), Pk), Av, E0);
                    false -> case (Op =:= 12) of
                        true -> Lv_1 = xcl_lea_v_ex(St, al_at(Ins, 4), Pk),
                        xcl_finish(
                            St,
                            Ins,
                            case al_null(al_at(Ins, 3)) of
                                true -> Lv_1;
                                false -> xcl_join(xcl_jkeys(St, al_at(Ins, 3), -1), Lv_1)
                            end,
                            Av,
                            E0
                        );
                        false -> case (Op =:= 13) of
                            true -> xcl_finish(
                                St,
                                Ins,
                                xcl_norm(Gv),
                                Av,
                                case (Gv =:= 2) of
                                    true -> al_cons("bit scan of a secret operand", E0);
                                    false -> E0
                                end
                            );
                            false -> case (Op =:= 16) of
                                true -> xcl_finish(
                                    St,
                                    Ins,
                                    case (xcl_k(Gv) =:= 1) of
                                        true -> xcl_pv(al_at(Ins, 9));
                                        false -> xcl_norm(Gv)
                                    end,
                                    Av,
                                    E0
                                );
                                false -> case (Op =:= 17) of
                                    true -> xcl_finish(
                                        St,
                                        Ins,
                                        xcl_norm(Gv),
                                        Av,
                                        case (xcl_rv(St, al_at(Ins, 9)) =:= 2) of
                                            true -> al_cons("secret variable shift count", E0);
                                            false -> E0
                                        end
                                    );
                                    false -> xcl_finish(
                                        St,
                                        Ins,
                                        xcl_add2_v(xcl_rv(St, al_car(al_at(Ins, 3))), xcl_rv(St, al_nth(1, al_at(Ins, 3)))),
                                        Av,
                                        E0
                                    )
                                end
                            end
                        end
                    end
                end
            end;
            false -> case (Op =:= 2) of
                true -> xcl_finish(
                    St,
                    Ins,
                    case ((Pk =:= 6) andalso (al_at(Ins, 9) =:= 1)) of
                        true -> 14;
                        false -> xcl_pv(al_at(Ins, 9))
                    end,
                    Av,
                    E0
                );
                false -> case (Op =:= 1) of
                    true -> xcl_finish(
                        St,
                        Ins,
                        begin
                            V = case (Lv =:= -1) of
                                true -> xcl_rv(St, al_car(al_at(Ins, 3)));
                                false -> Lv
                            end,
                            case ((xcl_k(V) =:= 6) andalso (not (Pk =:= 6))) of
                                true -> 1;
                                false -> V
                            end
                        end,
                        Av,
                        E0
                    );
                    false -> xcl_finish(St, Ins, xcl_norm(Gv), Av, E0)
                end
            end
        end
    end.

%% Refine the last unsigned compare a < b / a <= b on a branch edge (taken = t): class 1 jb/lo, 2 jae/hs, 3 jbe/ls,
%% 4 ja/hi.
% -spec xcl_refine(any(), any(), boolean()) -> any().
xcl_refine(St, Ins, Taken) ->
    Cls = al_at(Ins, 9),
    A = xcl_rv(St, 81),
    Lt = case al_truthy(Taken) of
        true -> (Cls =:= 1);
        false -> (Cls =:= 2)
    end,
    Le = case al_truthy(Taken) of
        true -> (Cls =:= 3);
        false -> (Cls =:= 4)
    end,
    case ((A < 0) orelse
        (not (al_truthy(Lt) orelse al_truthy(Le))) orelse
        (not (xcl_k(xcl_rv(St, A)) =:= 1))) of
        true -> St;
        false ->
            B = xcl_rv(St, 82),
            Bound = case (B < 0) of
                true -> xcl_rv(St, 83);
                false -> xcl_ub(xcl_rv(St, B))
            end,
            Nb = case al_truthy(Lt) of
                true -> al_wrap((Bound - 1));
                false -> Bound
            end,
            Ua = xcl_ub(xcl_rv(St, A)),
            case (Bound < 0) of
                true -> St;
                false ->
                    xcl_set(
                        St,
                        A,
                        xcl_pv(
                            case (Ua < 0) of
                                true -> xcl_max(Nb, 0);
                                false -> xcl_min(Ua, xcl_max(Nb, 0))
                            end
                        )
                    )
            end
    end.

%% Record error msg at instruction i under category key k: a later message of the same instruction and category
%% (from a larger fixpoint state) replaces the earlier one.
% -spec xcl_err_k(any(), integer(), string(), string()) -> any().
xcl_err_k(Cx, I, K, Msg) ->
    Ins = maps:get(I, maps:get("ins", Cx, nil), nil),
    Key = (al_str(I) ++ ":" ++ K),
    M = ("+0x" ++ xcl_hex(
    case (Ins =:= nil orelse Ins =:= []) of
        true -> maps:get("size", Cx, nil);
        false -> al_at(Ins, 11)
    end
) ++ case (Ins =:= nil orelse Ins =:= []) of
    true -> "";
    false -> (" " ++ al_at(Ins, 6))
end ++ ": " ++ Msg),
    case maps:is_key(Key, maps:get("eset", Cx, nil)) of
        true -> al_put(Cx, "eset", al_put(maps:get("eset", Cx, nil), Key, M));
        false -> al_put(al_put(Cx, "eset", al_put(maps:get("eset", Cx, nil), Key, M)), "errs", al_cons(Key, maps:get("errs", Cx, nil)))
    end.

%% Record error msg at instruction i (deduplicated by message).
% -spec xcl_err(any(), integer(), string()) -> any().
xcl_err(Cx, I, Msg) ->
    xcl_err_k(Cx, I, Msg, Msg).

%% Record every message of errs at instruction i.
% -spec xcl_errs(any(), integer(), any()) -> any().
xcl_errs(Cx, I, Errs) ->
    case (Errs =:= nil orelse Errs =:= []) of
        true -> Cx;
        false -> xcl_errs(xcl_err(Cx, I, al_car(Errs)), I, al_cdr(Errs))
    end.

%% Join st into the state of leader j0 with st's verdict count (widening after 64 visits) and queue that key when it
%% changed; a nil st (infeasible edge) is dropped.
% -spec xcl_prop(any(), integer(), any()) -> any().
xcl_prop(Cx, J0, St) ->
    case (St =:= nil orelse St =:= []) of
        true -> Cx;
        false ->
            J = al_wrap((al_wrap((J0 * 8)) + xcl_rv(St, 84))),
            Sts = maps:get("st", Cx, nil),
            Old = maps:get(J, Sts, nil),
            Vis = al_wrap((1 + al_map_get_or(maps:get("vis", Cx, nil), J, 0))),
            Cx1 = al_put(Cx, "vis", al_put(maps:get("vis", Cx, nil), J, Vis)),
            case (Old =:= nil orelse Old =:= []) of
                true -> al_put(al_put(Cx1, "st", al_put(Sts, J, St)), "wl", al_cons(J, maps:get("wl", Cx1, nil)));
                false ->
                    Nw = xcl_sjoin(Old, St, (Vis > 64)),
                    case al_truthy(xcl_seq(Nw, Old)) of
                        true -> Cx1;
                        false -> al_put(al_put(Cx1, "st", al_put(Sts, J, Nw)), "wl", al_cons(J, maps:get("wl", Cx1, nil)))
                    end
            end
    end.

%% Check that no branch can enter a verdict sequence after its first instruction.
% -spec xcl_verdict_linear(integer(), integer(), any()) -> any().
xcl_verdict_linear(Lo, Hi, Leaders) ->
    case (Lo > Hi) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not maps:is_key(Lo, Leaders)) of
                true ->
                    xcl_verdict_linear(al_wrap((Lo + 1)), Hi, Leaders);
                false -> nil
            end
    end.

%% The AArch64 ChaCha verdict must test both tag words from ctx+56. Pin the contiguous six-word sequence
%% (tag pointer load, two tag loads, two XORs, ORR); the only variable encoding is the CBZ target.
% -spec xcl_cc_verdict(any(), integer(), any(), any(), integer()) -> any().
xcl_cc_verdict(Cx, I, Ins, St, Key) ->
    Sig = maps:get("cc-verdict", Cx, nil),
    Off = al_wrap((al_at(Ins, 11) - 24)),
    case (Sig =:= nil orelse Sig =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Off >= 0) of
                true ->
                    case (Key =:= 8) of
                        true ->
                            case (al_at(Ins, 9) =:= 10) of
                                true ->
                                    case (xcl_rv(St, 15) =:= 3) of
                                        true ->
                                            case al_truthy(xcl_verdict_linear(al_wrap((I - 5)), I, maps:get("lead", Cx, nil))) of
                                                true ->
                                                    string_eq_at(maps:get("code", Cx, nil), al_wrap((maps:get("base", Cx, nil) + Off)), Sig);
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
    end.

%% Check that a conditional branch tests public data, or directly tests a declared OR fold / vptest verdict.
%% Both x86-64 (jz/jnz only) and AArch64 (cbz/cbnz only) require a zero test with no edge bypassing the fold.
% -spec xcl_cond_chk(any(), integer(), any(), any(), any()) -> any().
xcl_cond_chk(Cx, I, Ins, St, Prev) ->
    Fk = al_at(maps:get("av", Cx, nil), 1),
    Key = case (al_at(Ins, 1) =:= 3) of
        true -> Fk;
        false -> al_car(al_at(Ins, 3))
    end,
    case (not (xcl_rv(St, Key) =:= 2)) of
        true -> [Cx];
        false -> case ((not (Prev =:= nil orelse Prev =:= [])) andalso
            al_truthy(al_at(Prev, 7)) andalso
            al_truthy(member(Key, al_at(Prev, 2))) andalso
            (al_at(maps:get("pol", Cx, nil), 1) > 0) andalso
            al_truthy(case (maps:get("arch", Cx, nil) =:= "aarch64") of
                true ->
                    case al_truthy(member(al_at(Ins, 9), [10, 11])) of
                        true ->
                            (not maps:is_key(I, maps:get("lead", Cx, nil)));
                        false -> nil
                    end;
                false ->
                    case al_truthy(member(al_at(Ins, 9), [5, 6])) of
                        true ->
                            (not maps:is_key(I, maps:get("lead", Cx, nil)));
                        false -> nil
                    end
            end) andalso
            al_truthy(xcl_cc_verdict(Cx, I, Ins, St, Key))) of
            true -> al_cons(al_put(Cx, "vd", al_put(maps:get("vd", Cx, nil), I, true)), true);
            false -> [xcl_err(Cx, I, "conditional branch on secret data")]
        end
    end.

%% Conditional branch at i: count a verdict on this path (failing when one path takes more than the declared number,
%% e.g. a verdict inside an early-exit compare loop), then propagate both refined edges (or check external shim edge).
% -spec xcl_walk_cbr(any(), integer(), any(), any(), any()) -> any().
xcl_walk_cbr(Cx, I, Ins, St, Prev) ->
    R = xcl_cond_chk(Cx, I, Ins, St, Prev),
    Cx1 = al_car(R),
    St1 = case al_truthy(al_cdr(R)) of
        true -> xcl_set(St, 84, al_wrap((1 + xcl_rv(St, 84))));
        false -> St
    end,
    Mx = al_at(maps:get("pol", Cx, nil), 1),
    Tgt = al_at(Ins, 5),
    case (al_truthy(al_cdr(R)) andalso (xcl_rv(St1, 84) > Mx)) of
        true ->
            xcl_err(
                Cx1,
                I,
                ("verdict branch inside a loop or taken more than the declared " ++ al_str(Mx) ++ " time(s) on one path")
            );
        false ->
            StT = xcl_zref(xcl_refine(St1, Ins, true), Ins, true),
            StF = xcl_zref(xcl_refine(St1, Ins, nil), Ins, nil),
            Cx2 = case (Tgt =:= -2) of
                true -> case (StT =:= nil orelse StT =:= []) of
                    true -> Cx1;
                    false -> xcl_ret_ext(Cx1, I, StT)
                end;
                false -> case (Tgt =:= -3) of
                    true -> Cx1;
                    false -> xcl_prop(Cx1, Tgt, StT)
                end
            end,
            xcl_prop(Cx2, al_wrap((I + 1)), StF)
    end.

%% Zero/nonzero refinement of a public register on a cbz/cbnz edge (slot 9: 10..13) or x86-64 `test r, r; je/jne`
%% edge (slot 9: 5 je, 6 jne with compare slot `st[83] == -2`): nil when the edge is infeasible.
% -spec xcl_zref(any(), any(), boolean()) -> any().
xcl_zref(St, Ins, Taken) ->
    Cls = al_at(Ins, 9),
    case (((Cls =:= 5) orelse (Cls =:= 6)) andalso
        (xcl_rv(St, 81) >= 0) andalso
        (xcl_rv(St, 82) =:= -1) andalso
        (xcl_rv(St, 83) =:= -2)) of
        true -> R = xcl_rv(St, 81),
        V = xcl_rv(St, R),
        Zero = case (Cls =:= 5) of
            true -> Taken;
            false -> (not al_truthy(Taken))
        end,
        case (al_truthy(Zero) andalso (xcl_k(V) =:= 6)) of
            true -> nil;
            false -> case ((not al_truthy(Zero)) andalso (xcl_ub(V) =:= 0)) of
                true -> nil;
                false -> St
            end
        end;
        false -> case ((Cls < 10) orelse (Cls > 13)) of
            true -> St;
            false -> R_1 = al_car(al_at(Ins, 3)),
            V_1 = xcl_rv(St, R_1),
            Zero_1 = case ((Cls band 1) =:= 0) of
                true -> Taken;
                false -> (not al_truthy(Taken))
            end,
            case (al_truthy(Zero_1) andalso (Cls >= 12)) of
                true -> St;
                false -> case (al_truthy(Zero_1) andalso (xcl_k(V_1) =:= 6)) of
                    true -> nil;
                    false -> case (al_truthy(Zero_1) andalso (xcl_k(V_1) =:= 1)) of
                        true -> xcl_set(St, R_1, xcl_pv(0));
                        false -> case al_truthy(Zero_1) of
                            true -> St;
                            false -> case (xcl_ub(V_1) =:= 0) of
                                true -> nil;
                                false -> case (V_1 =:= 1) of
                                    true -> xcl_set(St, R_1, 6);
                                    false -> St
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Register name of key k for diagnostics.
% -spec xcl_kname(any(), integer()) -> string().
xcl_kname(Cx, K) ->
    case (maps:get("arch", Cx, nil) =:= "aarch64") of
        true -> case (K >= 32) of
            true -> ("v" ++ al_str(al_wrap((K - 32))));
            false -> ("x" ++ al_str(K))
        end;
        false -> case (K < 16) of
            true -> ("r" ++ al_str(K));
            false -> case (K < 48) of
                true -> ("xmm" ++ al_str(al_wrap((K - 16))));
                false -> ("ymm" ++ al_str(al_wrap((K - 48))) ++ ".hi")
            end
        end
    end.

%% Secret-holding keys among ks.
xcl_sec_keys(St, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xcl_sec_keys(
                St,
                al_cdr(Ks),
                case (xcl_rv(St, al_car(Ks)) =:= 2) of
                    true -> al_cons(al_car(Ks), Acc);
                    false -> Acc
                end
            )
    end.

%% ECC arithmetic leaves (`pk == 3`) and AArch64 TC helpers (`pk == 7`) must leave GPRs and flags free of secrets.
% -spec xcl_ret_ecc(any(), integer(), any()) -> any().
xcl_ret_ecc(Cx, I, St) ->
    Pk = al_at(maps:get("pol", Cx, nil), 0),
    case (Pk =:= 3) of
        true -> Lim = case (maps:get("arch", Cx, nil) =:= "aarch64") of
            true -> 31;
            false -> 16
        end,
        Ks = xcl_sec_keys(St, xcl_range(0, Lim, [80]), nil),
        case (Ks =:= nil orelse Ks =:= []) of
            true -> Cx;
            false -> xcl_err_k(Cx, I, "gpr", "missing zeroization: secret left in ECC registers or flags at ret")
        end;
        false -> case (Pk =:= 7) of
            true -> Ks_1 = xcl_sec_keys(St, [16, 17, 80], nil),
            case (Ks_1 =:= nil orelse Ks_1 =:= []) of
                true -> Cx;
                false ->
                    xcl_err_k(
                        Cx,
                        I,
                        "gpr",
                        "missing zeroization: secret left in TC helper scratch registers or flags at ret"
                    )
            end;
            false -> Cx
        end
    end.

%% External transfer check (tail-jump `tgt == -2` or `alien_<op>` fallthrough): enforces `xcl-ret` plus zero secrets
%% in ALL GPRs and flags so a shim can never pass a secret scalar into a public-arg entry point or `rt_zc_*`.
% -spec xcl_ret_ext(any(), integer(), any()) -> any().
xcl_ret_ext(Cx, I, St) ->
    Cx1 = xcl_ret(Cx, I, St),
    Lim = case (maps:get("arch", Cx, nil) =:= "aarch64") of
        true -> 31;
        false -> 16
    end,
    Ks = xcl_sec_keys(St, xcl_range(0, Lim, [80]), nil),
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Cx1;
        false -> xcl_err_k(Cx1, I, "ext-gpr", "secret left in GPR or flags across external shim transfer")
    end.

%% Check stack balance, AArch64 link register taint, and the register and frame wipe requirements at each return.
% -spec xcl_ret(any(), integer(), any()) -> any().
xcl_ret(Cx, I, St) ->
    Av = maps:get("av", Cx, nil),
    Sp = xcl_rv(St, al_at(Av, 0)),
    Cx0 = case (Sp =:= xcl_spv(0, 0)) of
        true -> Cx;
        false -> xcl_err(Cx, I, "unbalanced stack pointer at ret")
    end,
    Cx1 = case ((maps:get("arch", Cx, nil) =:= "aarch64") andalso (xcl_rv(St, 30) =:= 2)) of
        true -> xcl_err(Cx0, I, "secret link register x30 at ret");
        false -> Cx0
    end,
    Cx1_1 = xcl_ret_ecc(Cx1, I, St),
    Vs = xcl_sec_keys(St, (maps:get("wipe-gprs", Cx, nil) ++ al_at(Av, 2)), nil),
    Cx2 = case (Vs =:= nil orelse Vs =:= []) of
        true -> Cx1_1;
        false ->
            xcl_err_k(
                Cx1_1,
                I,
                "vec",
                ("missing zeroization: secret left in " ++ string_join(xcl_mapl(fun(K) -> xcl_kname(Cx, K) end, Vs), ",") ++ " at ret")
            )
    end,
    Cs = xcl_sec_keys_c(St, maps:keys(al_at(St, 1)), nil),
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Cx2;
        false ->
            xcl_err_k(
                Cx2,
                I,
                "stack",
                ("missing zeroization: " ++ al_str(xav_list_len(Cs)) ++ " stack cells hold secret data at ret (" ++ xcl_cell_span(Cs) ++ ")")
            )
    end.

%% Secret frame cells among ks.
xcl_sec_keys_c(St, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xcl_sec_keys_c(
                St,
                al_cdr(Ks),
                case (xcl_cget(St, al_car(Ks)) =:= 2) of
                    true -> al_cons(al_car(Ks), Acc);
                    false -> Acc
                end
            )
    end.

%% "entry_sp-0x..+0x.." span of cells cs.
% -spec xcl_cell_span(any()) -> string().
xcl_cell_span(Cs) ->
    Lo = xcl_lmin(Cs, al_car(Cs)),
    Hi = al_wrap((0 - xcl_lmin(xcl_mapl(fun(C) -> al_wrap((0 - C)) end, Cs), al_wrap((0 - al_car(Cs)))))),
    ("entry_sp-0x" ++ xcl_hex(al_wrap((0 - xcl_coff(Lo)))) ++ " .. entry_sp-0x" ++ xcl_hex(al_wrap((0 - xcl_coff(Hi))))).

%% Walk from instruction i with state st (prev = previous instruction of this walk).
% -spec xcl_walk(any(), integer(), any(), any()) -> any().
xcl_walk(Cx, I, St, Prev) ->
    case (I >= maps:get("n", Cx, nil)) of
        true ->
            case al_truthy(xcl_shim_fallthrough_ok_p(Cx)) of
                true -> xcl_ret_ext(Cx, I, St);
                false -> xcl_err(Cx, I, "execution falls off the end of the leaf")
            end;
        false ->
            Ins = maps:get(I, maps:get("ins", Cx, nil), nil),
            Op = al_at(Ins, 1),
            Pk = al_at(maps:get("pol", Cx, nil), 0),
            Arch = maps:get("arch", Cx, nil),
            TcE = xcl_shim_tc_reg_err(Arch, Pk, Ins),
            ThE = xcl_shim_tc_helper_err(Pk, Ins),
            Cx0 = al_put(Cx, "seen", al_put(maps:get("seen", Cx, nil), I, true)),
            Cx1 = case (TcE =:= nil orelse TcE =:= []) of
                true -> Cx0;
                false -> xcl_err(Cx0, I, TcE)
            end,
            Cx_1 = case (ThE =:= nil orelse ThE =:= []) of
                true -> Cx1;
                false -> xcl_err(Cx1, I, ThE)
            end,
            case (Op =:= 7) of
                true -> xcl_err(Cx_1, I, ("forbidden or unmodeled instruction: " ++ al_at(Ins, 6)));
                false -> case (Op =:= 6) of
                    true -> xcl_ret(Cx_1, I, St);
                    false -> case (Op =:= 5) of
                        true -> Tgt = al_at(Ins, 5),
                        case (Tgt =:= -2) of
                            true -> xcl_ret_ext(Cx_1, I, St);
                            false -> case (Tgt =:= -3) of
                                true -> Cx_1;
                                false -> xcl_prop(Cx_1, Tgt, St)
                            end
                        end;
                        false -> case ((Op =:= 3) orelse (Op =:= 4)) of
                            true -> xcl_walk_cbr(Cx_1, I, Ins, St, Prev);
                            false -> R = case (Op =:= 18) of
                                true -> xcl_shim_step_call(St, Ins, Cx_1);
                                false -> case (Op >= 19) of
                                    true -> xcl_shim_step_op(St, Ins, I, Cx_1);
                                    false -> xcl_step(St, Ins, maps:get("av", Cx_1, nil))
                                end
                            end,
                            Cm = maps:get("catch-map", Cx_1, nil),
                            Ci = case (Cm =:= nil orelse Cm =:= []) of
                                true -> nil;
                                false -> maps:get(I, Cm, nil)
                            end,
                            StNxt = case ((Op =:= 12) andalso (not (Ci =:= nil orelse Ci =:= [])) andalso al_pairp(al_at(Ins, 2))) of
                                true -> xcl_set(al_car(R), al_car(al_at(Ins, 2)), xcl_global_with_ci(Ci));
                                false -> al_car(R)
                            end,
                            Cx1_1 = xcl_errs(Cx_1, I, al_cdr(R)),
                            Cx2 = case (Op =:= 18) of
                                true -> xcl_shim_prop_catch(Cx1_1, I, Ins, StNxt);
                                false -> Cx1_1
                            end,
                            J = al_wrap((I + 1)),
                            case maps:is_key(J, maps:get("lead", Cx2, nil)) of
                                true -> xcl_prop(Cx2, J, StNxt);
                                false -> xcl_walk(Cx2, J, StNxt, Ins)
                            end
                        end
                    end
                end
            end
    end.

%% Run the worklist to a fixpoint (fails closed after `fuel` walks).
% -spec xcl_fix(any(), integer()) -> any().
xcl_fix(Cx, Fuel) ->
    Wl = maps:get("wl", Cx, nil),
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Cx;
        false -> case (Fuel =< 0) of
            true -> xcl_err(al_put(Cx, "wl", nil), 0, "taint fixpoint did not converge");
            false -> Cx1 = al_put(Cx, "wl", al_cdr(Wl)),
            xcl_fix(
                xcl_walk(Cx1, (al_car(Wl) bsr 3), maps:get(al_car(Wl), maps:get("st", Cx1, nil), nil), nil),
                al_wrap((Fuel - 1))
            )
        end
    end.

%% Instruction record constructor.
% -spec xcl_ins(integer(), integer(), any(), any(), any(), integer(), string()) -> any().
xcl_ins(N, Op, Dsts, Srcs, Mem, Tgt, Txt) ->
    al_vec([N, Op, Dsts, Srcs, Mem, Tgt, Txt, nil, nil, 0, nil, 0]).

%% Forbidden / undecodable instruction of length n.
% -spec xcl_bad(integer(), string()) -> any().
xcl_bad(N, Txt) ->
    xcl_ins(N, 7, nil, nil, nil, -1, Txt).

%% Public-constant instruction writing keys ds with constant imm (-1 = unknown).
% -spec xcl_pub(integer(), any(), integer(), string()) -> any().
xcl_pub(N, Ds, Imm, Txt) ->
    vec_set(xcl_ins(N, 2, Ds, nil, nil, -1, Txt), 9, Imm).

%% Mem operand with width w and direction dir.
% -spec xcl_memw(any(), integer(), integer()) -> any().
xcl_memw(M, W, Dir) ->
    al_vec([al_at(M, 0), al_at(M, 1), al_at(M, 2), W, Dir, al_at(M, 5)]).

%% Decode loop: records (map idx -> ins), offsets (map off -> idx), errors; stops at the first undecodable byte.
% -spec xcl_dec_loop(string(), integer(), integer(), integer(), integer(), string(), integer(), any(), any(), any()) -> any().
xcl_dec_loop(Code, P, End, Base, Addr, Arch, I, Im, Om, Errs) ->
    case (P >= End) of
        true -> al_vec([Im, Om, I, Errs]);
        false ->
            Ins0 = case (Arch =:= "aarch64") of
                true -> xcl_a64_dec(Code, P, End, al_wrap((Addr + al_wrap((P - Base)))));
                false -> xcl_x86_dec(Code, P, End, al_wrap((Addr + al_wrap((P - Base)))))
            end,
            N = al_at(Ins0, 0),
            Off = al_wrap((P - Base)),
            Ins = vec_set(Ins0, 11, Off),
            E = case ((N =< 0) orelse (al_wrap((P + N)) > End)) of
                true -> ("+0x" ++ xcl_hex(Off) ++ ": truncated or undecodable instruction bytes");
                false -> case (al_at(Ins, 1) =:= 7) of
                    true -> ("+0x" ++ xcl_hex(Off) ++ " " ++ al_at(Ins, 6) ++ ": forbidden or unmodeled instruction");
                    false -> nil
                end
            end,
            case ((N =< 0) orelse (al_wrap((P + N)) > End)) of
                true -> al_vec([Im, Om, I, al_cons(E, Errs)]);
                false ->
                    xcl_dec_loop(
                        Code,
                        al_wrap((P + N)),
                        End,
                        Base,
                        Addr,
                        Arch,
                        al_wrap((I + 1)),
                        al_put(Im, I, Ins),
                        al_put(Om, Off, I),
                        case (E =:= nil orelse E =:= []) of
                            true -> Errs;
                            false -> al_cons(E, Errs)
                        end
                    )
            end
    end.

%% Resolve branch targets (absolute addresses -> instruction indices) and the leader set: (vec im lead errs).
%% For C-ABI shims (`pk >= 4`), also validates exact-allowlisted external branches and direct `call`/`bl` targets.
% -spec xcl_resolve(any(), any(), integer(), integer(), integer(), any(), any()) -> any().
xcl_resolve(Im, Om, N, Addr, I, Lead, Errs) ->
    xcl_resolve_ex(Im, Om, N, Addr, I, Lead, Errs, "", al_vec([2, 0]), nil).

%% Policy- and symbol-aware branch/call resolver.
% -spec xcl_resolve_ex(any(), any(), integer(), integer(), integer(), any(), any(), string(), any(), any()) -> any().
xcl_resolve_ex(Im, Om, N, Addr, I, Lead, Errs, Arch, Pol, Asym) ->
    case (I >= N) of
        true -> al_vec([Im, Lead, Errs]);
        false ->
            Ins = maps:get(I, Im, nil),
            Op = al_at(Ins, 1),
            Pk = al_at(Pol, 0),
            Br = ((Op =:= 3) orelse (Op =:= 4) orelse (Op =:= 5)),
            Ti = case al_truthy(Br) of
                true -> maps:get(al_wrap((al_at(Ins, 5) - Addr)), Om, nil);
                false -> nil
            end,
            Lead1 = case (al_truthy(Br) orelse (Op =:= 6)) of
                true -> al_put(Lead, al_wrap((I + 1)), true);
                false -> Lead
            end,
            case ((Pk < 4) andalso (Op >= 19)) of
                true -> xcl_resolve_ex(
                    Im,
                    Om,
                    N,
                    Addr,
                    al_wrap((I + 1)),
                    Lead1,
                    al_cons(("+0x" ++ xcl_hex(al_at(Ins, 11)) ++ " " ++ al_at(Ins, 6) ++ ": forbidden or unmodeled instruction"), Errs),
                    Arch,
                    Pol,
                    Asym
                );
                false -> case (Op =:= 18) of
                    true -> Tnm = case (Asym =:= nil orelse Asym =:= []) of
                        true -> nil;
                        false -> maps:get(al_at(Ins, 5), Asym, nil)
                    end,
                    Ck = case (Pk >= 4) of
                        true -> xcl_shim_call_kind(Arch, Pol, Tnm);
                        false -> nil
                    end,
                    case (Ck =:= nil orelse Ck =:= []) of
                        true ->
                            xcl_resolve_ex(
                                Im,
                                Om,
                                N,
                                Addr,
                                al_wrap((I + 1)),
                                Lead1,
                                al_cons(("+0x" ++ xcl_hex(al_at(Ins, 11)) ++ " " ++ al_at(Ins, 6) ++ case (Pk < 4) of
                                    true -> " (leaves must not call out): forbidden or unmodeled instruction";
                                    false ->
                                        (": unallowlisted call target " ++ case (Tnm =:= nil orelse Tnm =:= []) of
                                    true -> ("0x" ++ xcl_hex(al_at(Ins, 5)));
                                    false -> Tnm
                                end)
                                end), Errs),
                                Arch,
                                Pol,
                                Asym
                            );
                        false ->
                            xcl_resolve_ex(
                                al_put(Im, I, vec_set(Ins, 10, Ck)),
                                Om,
                                N,
                                Addr,
                                al_wrap((I + 1)),
                                Lead1,
                                Errs,
                                Arch,
                                Pol,
                                Asym
                            )
                    end;
                    false -> case (not al_truthy(Br)) of
                        true -> xcl_resolve_ex(Im, Om, N, Addr, al_wrap((I + 1)), Lead1, Errs, Arch, Pol, Asym);
                        false -> case (Ti =:= nil orelse Ti =:= []) of
                            true -> Tnm_1 = case (Asym =:= nil orelse Asym =:= []) of
                                true -> nil;
                                false -> maps:get(al_at(Ins, 5), Asym, nil)
                            end,
                            Ek = case (Pk >= 4) of
                                true -> xcl_shim_ext_branch_kind(Pol, Op, Tnm_1);
                                false -> -1
                            end,
                            case (Ek < -1) of
                                true ->
                                    xcl_resolve_ex(
                                        al_put(Im, I, vec_set(Ins, 5, Ek)),
                                        Om,
                                        N,
                                        Addr,
                                        al_wrap((I + 1)),
                                        Lead1,
                                        Errs,
                                        Arch,
                                        Pol,
                                        Asym
                                    );
                                false ->
                                    xcl_resolve_ex(
                                        Im,
                                        Om,
                                        N,
                                        Addr,
                                        al_wrap((I + 1)),
                                        Lead1,
                                        al_cons(("+0x" ++ xcl_hex(al_at(Ins, 11)) ++ " " ++ al_at(Ins, 6) ++ ": branch target outside the leaf or inside an instruction"), Errs),
                                        Arch,
                                        Pol,
                                        Asym
                                    )
                            end;
                            false -> xcl_resolve_ex(
                                al_put(Im, I, vec_set(Ins, 5, Ti)),
                                Om,
                                N,
                                Addr,
                                al_wrap((I + 1)),
                                al_put(Lead1, Ti, true),
                                Errs,
                                Arch,
                                Pol,
                                Asym
                            )
                        end
                    end
                end
            end
    end.

%% The x86-64 ECC arithmetic leaves share the stricter register scrub policy and allow no verdict branches.
xcl_x64_ecc_leaves() ->
    [
        "rt_fe25519_mul_hw",
        "rt_fe25519_sq_hw",
        "rt_fe25519_add_hw",
        "rt_fe25519_sub_hw",
        "rt_p256_mont_mul_hw",
        "rt_p256_mont_sq_hw",
        "rt_p256_add_hw",
        "rt_p256_sub_hw",
        "rt_p256_dbl_hw",
        "rt_p256_madd_hw",
        "rt_fe25519_ed_dbl_hw",
        "rt_fe25519_ed_add_hw",
        "rt_ecc_lookup_hw",
        "rt_p384_mont_mul_hw",
        "rt_p384_mont_sq_hw",
        "rt_p384_add_hw",
        "rt_p384_sub_hw",
        "rt_p384_lookup_hw",
        "rt_mont_mul_hw",
        "rt_mont_sqr_hw",
        "rt_mont_gather_hw",
        "rt_mont_rmodn_hw"
    ].

%% Policy of a known leaf: (vec kind max-verdicts [strict-cc or GPR wipe list]), or nil for unknown symbols. Kind 0 is a
%% probe (public inputs only), 1 is a context pointer in the first argument, 2 is pointer arguments, and 3 is
%% pointer arguments with the ECC register and flag scrub.
% -spec xcl_policy(string(), string()) -> any().
xcl_policy(Arch, Name) ->
    Tbl = case (Arch =:= "aarch64") of
        true ->
            [
                ["rt_aead_hw_probe", 0, 0],
                ["rt_sha512_hw_probe", 0, 0],
                ["rt_pqc_hw_probe", 0, 0],
                ["rt_aead_aes128_ecb_hw", 1, 0, [1, 2, 3, 4, 9]],
                ["rt_aead_aes_ecb_hw", 1, 0, [1, 2, 3, 4, 5, 6, 7, 8, 9]],
                ["rt_aead_aes128_cbcmac_hw", 1, 0, [1, 2, 3, 4, 9]],
                ["rt_aead_aes128_ctr_hw", 1, 0, [1, 2, 3, 4, 9, 13, 14]],
                ["rt_aead_aes128_gcm_hw", 1, 1],
                ["rt_aead_aes256_gcm_hw", 1, 1],
                ["rt_aead_chacha20_avx2", 1, 1, 'strict-cc'],
                ["rt_sha512_blocks_hw", 2, 0],
                ["rt_keccak1x_hw", 2, 0],
                ["rt_sha256_blocks_shani", 2, 0],
                ["rt_sha1_blocks_shani", 2, 0],
                ["rt_ntt_a64", 2, 0],
                ["rt_pqmul_a64", 2, 0]
            ];
        false ->
            [
                ["rt_aead_hw_probe", 0, 0],
                ["rt_sha512_hw_probe", 0, 0],
                ["rt_pqc_hw_probe", 0, 0],
                ["rt_aead_aes128_ecb_hw", 1, 0],
                ["rt_aead_aes_ecb_hw", 1, 0],
                ["rt_aead_aes128_cbcmac_hw", 1, 0],
                ["rt_aead_aes128_ctr_hw", 1, 0],
                ["rt_aead_aes128_gcm_hw", 1, 1],
                ["rt_aead_aes256_gcm_hw", 1, 1],
                ["rt_aead_chacha20_avx2", 1, 1],
                ["rt_aead_chacha20_avx512", 1, 1],
                ["rt_aead_aes256_gcm_siv_hw", 1, 1],
                ["rt_argon2_fill_block_avx512", 2, 0],
                ["rt_argon2_fill_block_avx2", 2, 0],
                ["rt_sha512_blocks_hw", 2, 0],
                ["rt_sha512_blocks_avx512", 2, 0],
                ["rt_keccak1x_hw", 2, 0],
                ["rt_keccak1x_avx512", 2, 0],
                ["rt_keccak1x_absorb_avx512", 2, 0],
                ["rt_keccak4x_hw", 2, 0],
                ["rt_ntt_avx2", 2, 4],
                ["rt_pqmul_avx2", 2, 2],
                ["rt_sha256_blocks_shani", 2, 0],
                ["rt_sha1_blocks_shani", 2, 0]
            ]
    end,
    case ((Arch =:= "x86-64") andalso
        ((Name =:= "rt_ecc_hw_probe") orelse (Name =:= "rt_modexp_hw_probe"))) of
        true -> al_vec([0, 0]);
        false -> case ((Arch =:= "x86-64") andalso al_truthy(member(Name, xcl_x64_ecc_leaves()))) of
            true -> al_vec([3, 0]);
            false -> P = xcl_policy_find(Tbl, Name),
            case (P =:= nil orelse P =:= []) of
                true -> xcl_shim_policy(Arch, Name);
                false -> P
            end
        end
    end.

%% Linear lookup in a policy table.
% -spec xcl_policy_find(any(), string()) -> any().
xcl_policy_find(Tbl, Name) ->
    case (Tbl =:= nil orelse Tbl =:= []) of
        true -> nil;
        false -> case (caar(Tbl) =:= Name) of
            true -> Row = cdar(Tbl),
            case al_null(al_cdr(al_cdr(Row))) of
                true -> al_vec([al_car(Row), al_nth(1, Row)]);
                false -> al_vec([al_car(Row), al_nth(1, Row), al_nth(2, Row)])
            end;
            false -> xcl_policy_find(al_cdr(Tbl), Name)
        end
    end.

%% Every known leaf (and C-ABI crypto shim) name of arch.
% -spec xcl_known_leaves(string()) -> any().
xcl_known_leaves(Arch) ->
    xav_append_fast(
        case (Arch =:= "aarch64") of
            true ->
                [
                    "rt_aead_hw_probe",
                    "rt_sha512_hw_probe",
                    "rt_pqc_hw_probe",
                    "rt_aead_aes128_ecb_hw",
                    "rt_aead_aes_ecb_hw",
                    "rt_aead_aes128_cbcmac_hw",
                    "rt_aead_aes128_ctr_hw",
                    "rt_aead_aes128_gcm_hw",
                    "rt_aead_aes256_gcm_hw",
                    "rt_aead_chacha20_avx2",
                    "rt_sha512_blocks_hw",
                    "rt_keccak1x_hw",
                    "rt_sha256_blocks_shani",
                    "rt_sha1_blocks_shani",
                    "rt_ntt_a64",
                    "rt_pqmul_a64"
                ];
            false ->
                xav_append_fast(
                    [
                        "rt_aead_hw_probe",
                        "rt_sha512_hw_probe",
                        "rt_pqc_hw_probe",
                        "rt_aead_aes128_ecb_hw",
                        "rt_aead_aes_ecb_hw",
                        "rt_aead_aes128_cbcmac_hw",
                        "rt_aead_aes128_ctr_hw",
                        "rt_aead_aes128_gcm_hw",
                        "rt_aead_aes256_gcm_hw",
                        "rt_aead_chacha20_avx2",
                        "rt_aead_chacha20_avx512",
                        "rt_aead_aes256_gcm_siv_hw",
                        "rt_argon2_fill_block_avx512",
                        "rt_argon2_fill_block_avx2",
                        "rt_sha512_blocks_hw",
                        "rt_sha512_blocks_avx512",
                        "rt_keccak1x_hw",
                        "rt_keccak1x_avx512",
                        "rt_keccak1x_absorb_avx512",
                        "rt_keccak4x_hw",
                        "rt_ntt_avx2",
                        "rt_pqmul_avx2",
                        "rt_sha256_blocks_shani",
                        "rt_sha1_blocks_shani",
                        "rt_ecc_hw_probe",
                        "rt_modexp_hw_probe"
                    ],
                    xcl_x64_ecc_leaves()
                )
        end,
        xcl_shim_known_names(Arch)
    ).

%% Arch info (vec sp-key flags-key vector-keys pubm [pol arch]) for policy kind pk.
% -spec xcl_av(string(), integer()) -> any().
xcl_av(Arch, Pk) ->
    case (Arch =:= "aarch64") of
        true -> al_vec([31, 80, xcl_range(32, 64, nil), (Pk =:= 0)]);
        false -> al_vec([4, 80, xcl_range(16, 80, nil), (Pk =:= 0)])
    end.

%% Policy-carrying variant of `xcl-av` used inside `xcl-audit-ex`.
% local
% -spec xcl_av_pol(string(), any()) -> any().
xcl_av_pol(Arch, Pol) ->
    Pk = al_at(Pol, 0),
    case (Arch =:= "aarch64") of
        true -> al_vec([31, 80, xcl_range(32, 64, nil), (Pk =:= 0), Pol, Arch]);
        false -> al_vec([4, 80, xcl_range(16, 80, nil), (Pk =:= 0), Pol, Arch])
    end.

%% List of (f x) for every x of xs.
xcl_mapl(F, Xs) ->
    xcl_mapl_loop(F, Xs, nil).

%% Accumulating loop of `xcl-mapl`.
xcl_mapl_loop(F, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xcl_mapl_loop(F, al_cdr(Xs), al_cons(F(al_car(Xs)), Acc))
    end.

%% Minimum of the integers xs and m.
% -spec xcl_lmin(any(), integer()) -> integer().
xcl_lmin(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xcl_lmin(al_cdr(Xs), xcl_min(M, al_car(Xs)))
    end.

%% Print every string of xs indented.
% !caps: !io
xcl_print_all(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> 0;
        false ->
            print(("  " ++ al_car(Xs))),
            xcl_print_all(al_cdr(Xs))
    end.

%% Integers lo..hi-1.
% -spec xcl_range(integer(), integer(), any()) -> any().
xcl_range(Lo, Hi, Acc) ->
    case (Lo >= Hi) of
        true -> lists:reverse(Acc);
        false -> xcl_range(al_wrap((Lo + 1)), Hi, al_cons(Lo, Acc))
    end.

%% Fail closed on instructions that no path reaches (other than nop padding): they may be inline data.
% -spec xcl_unreached(any(), integer(), integer(), any()) -> any().
xcl_unreached(Cx, I, N, Acc) ->
    case (I < N) of
        true -> xcl_unreached(
            Cx,
            al_wrap((I + 1)),
            N,
            case (maps:is_key(I, maps:get("seen", Cx, nil)) orelse
                (al_at(maps:get(I, maps:get("ins", Cx, nil), nil), 1) =:= 14)) of
                true -> Acc;
                false -> al_cons(I, Acc)
            end
        );
        false -> case (Acc =:= nil orelse Acc =:= []) of
            true -> Cx;
            false -> xcl_err(
                Cx,
                al_car(lists:reverse(Acc)),
                (al_str(xav_list_len(Acc)) ++ " unreachable non-padding instruction(s) (possible inline data)")
            )
        end
    end.

%% Context map from a flat key/value list.
xcl_cx_new(Kv, M) ->
    case (Kv =:= nil orelse Kv =:= []) of
        true -> M;
        false -> xcl_cx_new(al_cdr(al_cdr(Kv)), al_put(M, al_car(Kv), al_car(al_cdr(Kv))))
    end.

%% Insert every leader index of `xs` into leader map `m`.
% local
xcl_add_leaders(M, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xcl_add_leaders(al_put(M, al_car(Xs), true), al_cdr(Xs))
    end.

%% Audit the leaf bytes code[p, p + size) at address addr: (vec ok-p errors n-insns n-verdicts).
% -spec xcl_audit(string(), integer(), integer(), integer(), string(), string(), any()) -> any().
xcl_audit(Code, P, Size, Addr, Arch, Sym, Pol) ->
    xcl_audit_ex(Code, P, Size, Addr, Arch, Sym, Pol, nil, nil).

%% Symbol- and relocation-aware leaf/shim audit: `asym` maps address -> ELF symbol name, `relas` carries `.rela.text`.
% -spec xcl_audit_ex(string(), integer(), integer(), integer(), string(), string(), any(), any(), any()) -> any().
xcl_audit_ex(Code, P, Size, Addr, Arch, Sym, Pol, Asym, Relas) ->
    D = xcl_dec_loop(Code, P, al_wrap((P + Size)), P, Addr, Arch, 0, #{}, #{}, nil),
    N = al_at(D, 2),
    Pk = al_at(Pol, 0),
    R = xcl_resolve_ex(
        al_at(D, 0),
        al_at(D, 1),
        N,
        Addr,
        0,
        al_put(#{}, 0, true),
        al_at(D, 3),
        Arch,
        Pol,
        Asym
    ),
    Rc = xcl_shim_check_relas(Relas, al_at(R, 0), al_at(D, 1), N, Addr, Size, Arch, Pk, Asym),
    RErrs = xav_append_fast(al_at(Rc, 2), al_at(R, 2)),
    Lead = xcl_add_leaders(al_at(R, 1), al_at(Rc, 1)),
    Av = xcl_av_pol(Arch, Pol),
    Ctxk = case (Arch =:= "aarch64") of
        true -> 0;
        false -> 7
    end,
    InitRegs = case (Pk =:= 1) of
        true -> [al_cons(Ctxk, 3)];
        false -> case (Pk =:= 7) of
            true -> [al_cons(28, 11), al_cons(9, 35)];
            false -> case ((Arch =:= "x86-64") andalso
                ((Sym =:= "rt_p256_madd_hw") orelse
                    (Sym =:= "rt_fe25519_ed_add_hw") orelse
                    (Sym =:= "rt_mont_gather_hw") orelse
                    (Sym =:= "rt_p384_lookup_hw"))) of
                true -> [al_cons(2, 2)];
                false -> case ((Arch =:= "x86-64") andalso (Sym =:= "rt_ecc_lookup_hw")) of
                    true -> [al_cons(8, 2)];
                    false -> nil
                end
            end
        end
    end,
    St0 = xcl_init_st(al_at(Av, 0), InitRegs),
    Extra = case ((Pk < 4) andalso (al_len(Pol) > 2)) of
        true -> al_at(Pol, 2);
        false -> nil
    end,
    StrictCc = (Extra =:= 'strict-cc'),
    CcSig = case al_truthy(StrictCc) of
        true -> xcl_unhex("ee1d40f9 c60140f9 c70540f9 080106ca 290107ca 080109aa", 0, nil);
        false -> nil
    end,
    Cx0 = xcl_cx_new(
        [
            "cc-verdict",
            CcSig,
            "wipe-gprs",
            case al_truthy(StrictCc) of
                true -> nil;
                false -> Extra
            end,
            "code",
            Code,
            "base",
            P,
            "addr",
            Addr,
            "asym",
            Asym,
            "catch-map",
            al_at(Rc, 0),
            "ins",
            al_at(R, 0),
            "n",
            N,
            "lead",
            Lead,
            "st",
            al_put(#{}, 0, St0),
            "vis",
            #{},
            "wl",
            [0],
            "errs",
            nil,
            "eset",
            #{},
            "vd",
            #{},
            "seen",
            #{},
            "pol",
            Pol,
            "av",
            Av,
            "arch",
            Arch,
            "sym",
            Sym,
            "size",
            Size
        ],
        #{}
    ),
    Cx = case ((N =:= 0) orelse (not (RErrs =:= nil orelse RErrs =:= []))) of
        true -> Cx0;
        false -> xcl_fix(Cx0, 400000)
    end,
    Cx_1 = case ((N =:= 0) orelse (not (RErrs =:= nil orelse RErrs =:= []))) of
        true -> Cx;
        false -> xcl_unreached(Cx, 0, N, nil)
    end,
    Nv = xav_list_len(maps:keys(maps:get("vd", Cx_1, nil))),
    Errs = xcl_mapl(
        fun(E) -> (Sym ++ E) end,
        xav_append_fast(
            lists:reverse(RErrs),
            xcl_mapl(
                fun(K) -> maps:get(K, maps:get("eset", Cx_1, nil), nil) end,
                lists:reverse(maps:get("errs", Cx_1, nil))
            )
        )
    ),
    Errs2 = case (N =:= 0) of
        true -> al_cons((Sym ++ ": empty leaf"), Errs);
        false -> case (Nv > al_at(Pol, 1)) of
            true -> al_cons((Sym ++ ": " ++ al_str(Nv) ++ " verdict branches exceed the declared " ++ al_str(al_at(Pol, 1))), Errs);
            false -> Errs
        end
    end,
    al_vec([(Errs2 =:= nil orelse Errs2 =:= []), Errs2, N, Nv]).

%% Signed 8-bit and 32-bit immediates at byte q.
% -spec xcl_s8(string(), integer()) -> integer().
xcl_s8(Code, Q) ->
    B = al_at(Code, Q),
    case (B >= 128) of
        true -> al_wrap((B - 256));
        false -> B
    end.

% -spec xcl_s32(string(), integer()) -> integer().
xcl_s32(Code, Q) ->
    U = bytes_u32_at(Code, Q),
    case (U >= 2147483648) of
        true -> al_wrap((U - 4294967296));
        false -> U
    end.

%% ModRM displacement tail: (vec nbytes mod reg rmreg mem) with mem (vec base index disp 0 0 scale).
% -spec xcl_disp(string(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_disp(Code, P, End, Md, Rg, Base, Idx, Sc, Nb) ->
    case (Md =:= 0) of
        true -> al_vec([Nb, Md, Rg, -1, al_vec([Base, Idx, 0, 0, 0, Sc])]);
        false -> case (Md =:= 1) of
            true -> case (P >= End) of
                true -> nil;
                false -> al_vec([al_wrap((Nb + 1)), Md, Rg, -1, al_vec([Base, Idx, xcl_s8(Code, P), 0, 0, Sc])])
            end;
            false -> case (al_wrap((P + 4)) > End) of
                true -> nil;
                false -> al_vec([al_wrap((Nb + 4)), Md, Rg, -1, al_vec([Base, Idx, xcl_s32(Code, P), 0, 0, Sc])])
            end
        end
    end.

%% SIB byte at p.
% -spec xcl_sib(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_sib(Code, P, End, Md, Rg, Bx, Xx) ->
    case (P >= End) of
        true -> nil;
        false ->
            S = al_at(Code, P),
            Sc = al_wrap((1 bsl ((S bsr 6) band 63))),
            Ix = (((S bsr 3) band 7) bor Xx),
            Bs = (S band 7),
            Idx = case (Ix =:= 4) of
                true -> -1;
                false -> Ix
            end,
            case ((Md =:= 0) andalso (Bs =:= 5)) of
                true ->
                    case (al_wrap((P + 5)) > End) of
                        true -> nil;
                        false -> al_vec([6, 0, Rg, -1, al_vec([-1, Idx, xcl_s32(Code, al_wrap((P + 1))), 0, 0, Sc])])
                    end;
                false -> xcl_disp(Code, al_wrap((P + 1)), End, Md, Rg, (Bs bor Bx), Idx, Sc, 2)
            end
    end.

%% ModRM (+ SIB + displacement) at q under REX bits rex: (vec nbytes mod reg rmreg mem), nil when truncated.
% -spec xcl_modrm(string(), integer(), integer(), integer()) -> any().
xcl_modrm(Code, Q, End, Rex) ->
    case (Q >= End) of
        true -> nil;
        false ->
            M = al_at(Code, Q),
            Md = (M bsr 6),
            Rg = (((M bsr 3) band 7) bor case ((Rex band 4) =:= 0) of
    true -> 0;
    false -> 8
end),
            Rm = (M band 7),
            Bx = case ((Rex band 1) =:= 0) of
                true -> 0;
                false -> 8
            end,
            Xx = case ((Rex band 2) =:= 0) of
                true -> 0;
                false -> 8
            end,
            case (Md =:= 3) of
                true -> al_vec([1, 3, Rg, (Rm bor Bx), nil]);
                false -> case (Rm =:= 4) of
                    true -> xcl_sib(Code, al_wrap((Q + 1)), End, Md, Rg, Bx, Xx);
                    false -> case ((Md =:= 0) andalso (Rm =:= 5)) of
                        true -> case (al_wrap((Q + 5)) > End) of
                            true -> nil;
                            false -> al_vec([5, 0, Rg, -1, al_vec([-2, -1, xcl_s32(Code, al_wrap((Q + 1))), 0, 0, 1])])
                        end;
                        false -> xcl_disp(Code, al_wrap((Q + 1)), End, Md, Rg, (Rm bor Bx), -1, 1, 1)
                    end
                end
            end
    end.

%% Byte register key: without any REX prefix, 4..7 name ah..bh (parts of rax..rbx).
% -spec xcl_b8(integer(), integer()) -> integer().
xcl_b8(R, Rex) ->
    case ((Rex =:= 0) andalso (R >= 4) andalso (R < 8)) of
        true -> al_wrap((R - 4));
        false -> R
    end.

%% GPR operand width from prefixes.
% -spec xcl_ow(integer(), integer()) -> integer().
xcl_ow(Pf, Rex) ->
    case (not ((Rex band 8) =:= 0)) of
        true -> 8;
        false -> case (not ((Pf band 1) =:= 0)) of
            true -> 2;
            false -> 4
        end
    end.

%% Instruction over ModRM operand E (register keys ekl in register form): E is read when er and written when ew,
%% plus destination keys ds and source keys ss.
% -spec xcl_eop(integer(), integer(), any(), any(), integer(), any(), any(), any(), any(), string()) -> any().
xcl_eop(N, Op, Mr, Ekl, W, Er, Ew, Ds, Ss, Txt) ->
    case (al_at(Mr, 1) =:= 3) of
        true ->
            xcl_ins(
                N,
                Op,
                case al_truthy(Ew) of
                    true -> xav_append_fast(Ekl, Ds);
                    false -> Ds
                end,
                case al_truthy(Er) of
                    true -> xav_append_fast(Ekl, Ss);
                    false -> Ss
                end,
                nil,
                -1,
                Txt
            );
        false ->
            xcl_ins(
                N,
                Op,
                Ds,
                Ss,
                xcl_memw(
                    al_at(Mr, 4),
                    W,
                    case (al_truthy(Er) andalso al_truthy(Ew)) of
                        true -> 3;
                        false -> case al_truthy(Ew) of
                            true -> 2;
                            false -> 1
                        end
                    end
                ),
                -1,
                Txt
            )
    end.

%% Base and index register keys of mem (pc-relative and absent ones dropped).
xcl_mregs(M) ->
    xav_append_fast(
        case (al_at(M, 0) >= 0) of
            true -> [al_at(M, 0)];
            false -> nil
        end,
        case (al_at(M, 1) >= 0) of
            true -> [al_at(M, 1)];
            false -> nil
        end
    ).

%% Mark ins as a verdict-capable OR fold / vptest.
xcl_vd(Ins) ->
    vec_set(Ins, 7, true).

%% Condition class of x86 condition code cc for compare refinement (1..4) and verdict zero-test (5=jz, 6=jnz).
% -spec xcl_x86_cls(integer()) -> integer().
xcl_x86_cls(Cc) ->
    case (Cc =:= 2) of
        true -> 1;
        false -> case (Cc =:= 3) of
            true -> 2;
            false -> case (Cc =:= 6) of
                true -> 3;
                false -> case (Cc =:= 7) of
                    true -> 4;
                    false -> case (Cc =:= 4) of
                        true -> 5;
                        false -> case (Cc =:= 5) of
                            true -> 6;
                            false -> 0
                        end
                    end
                end
            end
        end
    end.

%% Conditional branch record.
% -spec xcl_jcc(integer(), integer(), integer(), string()) -> any().
xcl_jcc(N, Tgt, Cls, Txt) ->
    vec_set(xcl_ins(N, 3, nil, [80], nil, Tgt, Txt), 9, Cls).

%% Prefix scanner: pf bits 1 = 66, 2 = F2, 4 = F3, 8 = GS (0x65), 16 = LOCK (0xF0); rex = 256 | REX byte.
% -spec xcl_x86_pfx(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_pfx(Code, P0, Q, End, Addr, Pf, Rex) ->
    case ((Q >= End) orelse (al_wrap((Q - P0)) > 14)) of
        true -> xcl_bad(0, "truncated");
        false ->
            B = al_at(Code, Q),
            case (B =:= 102) of
                true -> xcl_x86_pfx(Code, P0, al_wrap((Q + 1)), End, Addr, (Pf bor 1), 0);
                false -> case (B =:= 242) of
                    true -> xcl_x86_pfx(Code, P0, al_wrap((Q + 1)), End, Addr, (Pf bor 2), 0);
                    false -> case (B =:= 243) of
                        true -> xcl_x86_pfx(Code, P0, al_wrap((Q + 1)), End, Addr, (Pf bor 4), 0);
                        false -> case (B =:= 101) of
                            true -> xcl_x86_pfx(Code, P0, al_wrap((Q + 1)), End, Addr, (Pf bor 8), 0);
                            false -> case (B =:= 240) of
                                true -> xcl_x86_pfx(Code, P0, al_wrap((Q + 1)), End, Addr, (Pf bor 16), 0);
                                false -> case ((B >= 64) andalso (B =< 79)) of
                                    true -> xcl_x86_pfx(Code, P0, al_wrap((Q + 1)), End, Addr, Pf, (256 bor B));
                                    false -> case (not ((Pf band 8) =:= 0)) of
                                        true -> xcl_x86_gs_dec(Code, P0, Q, End, Pf, Rex, B);
                                        false -> case (not ((Pf band 16) =:= 0)) of
                                            true -> xcl_x86_lock_dec(Code, P0, Q, End, Pf, Rex);
                                            false -> case ((B =:= 196) orelse (B =:= 197)) of
                                                true -> case ((not (Pf =:= 0)) orelse (not (Rex =:= 0))) of
                                                    true -> xcl_bad(1, "prefixed VEX");
                                                    false -> xcl_x86_vex(Code, P0, Q, End)
                                                end;
                                                false -> case (B =:= 98) of
                                                    true -> case ((not (Pf =:= 0)) orelse (not (Rex =:= 0))) of
                                                        true -> xcl_bad(1, "prefixed EVEX");
                                                        false -> xcl_x86_evex(Code, P0, Q, End)
                                                    end;
                                                    false -> case (B =:= 15) of
                                                        true -> xcl_x86_0f(Code, P0, al_wrap((Q + 1)), End, Addr, Pf, Rex);
                                                        false -> xcl_x86_1b(Code, P0, Q, End, Addr, Pf, Rex, B)
                                                    end
                                                end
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

%% Decode one x86-64 instruction at p (virtual address addr).
% -spec xcl_x86_dec(string(), integer(), integer(), integer()) -> any().
xcl_x86_dec(Code, P, End, Addr) ->
    xcl_x86_pfx(Code, P, P, End, Addr, 0, 0).

%% Integer ALU source keys: adc / sbb (k = 2, 3) also read the flags.
% -spec xcl_alu_ss(integer(), any()) -> any().
xcl_alu_ss(K, Ss) ->
    case ((K =:= 2) orelse (K =:= 3)) of
        true -> al_cons(80, Ss);
        false -> Ss
    end.

%% Mnemonic of ALU group index k.
% -spec xcl_alu_name(integer()) -> string().
xcl_alu_name(K) ->
    al_nth(K, ["add", "or", "adc", "sbb", "and", "sub", "xor", "cmp"]).

%% ALU opcodes 00..3D (forms E,G / G,E / AL|eAX,imm).
% -spec xcl_x86_alu(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_alu(Code, P0, Q, End, Pf, Rex, B) ->
    K = (B bsr 3),
    Form = (B band 7),
    Byte = ((Form band 1) =:= 0),
    Nm = xcl_alu_name(K),
    case (Form >= 4) of
        true ->
            Isz = case al_truthy(Byte) of
                true -> 1;
                false -> case (xcl_ow(Pf, Rex) =:= 2) of
                    true -> 2;
                    false -> 4
                end
            end,
            N = al_wrap((al_wrap((Q - P0)) + al_wrap((1 + Isz)))),
            case (al_wrap((P0 + N)) > End) of
                true -> xcl_bad(0, "truncated");
                false -> case (K =:= 7) of
                    true -> xcl_ins(N, 0, [80], [0], nil, -1, Nm);
                    false -> xcl_ins(N, 0, [0, 80], xcl_alu_ss(K, [0]), nil, -1, Nm)
                end
            end;
        false ->
            Mr = xcl_modrm(Code, al_wrap((Q + 1)), End, Rex),
            case (Mr =:= nil orelse Mr =:= []) of
                true -> xcl_bad(0, "truncated");
                false ->
                    N_1 = al_wrap((al_wrap((Q - P0)) + al_wrap((1 + al_at(Mr, 0))))),
                    W = case al_truthy(Byte) of
                        true -> 1;
                        false -> xcl_ow(Pf, Rex)
                    end,
                    Gk = case al_truthy(Byte) of
                        true -> xcl_b8(al_at(Mr, 2), Rex);
                        false -> al_at(Mr, 2)
                    end,
                    Ek = case al_truthy(Byte) of
                        true -> xcl_b8(al_at(Mr, 3), Rex);
                        false -> al_at(Mr, 3)
                    end,
                    Edst = (Form < 2),
                    R3 = (al_at(Mr, 1) =:= 3),
                    case (al_truthy(R3) andalso ((K =:= 5) orelse (K =:= 6)) andalso (Gk =:= Ek) andalso (W >= 4)) of
                        true -> xcl_pub(N_1, [Ek, 80], 0, Nm);
                        false -> case (al_truthy(R3) andalso (K =:= 0) andalso (W =:= 8)) of
                            true -> xcl_ins(
                                N_1,
                                15,
                                [
                                    case al_truthy(Edst) of
                                        true -> Ek;
                                        false -> Gk
                                    end,
                                    80
                                ],
                                [Ek, Gk],
                                nil,
                                -1,
                                Nm
                            );
                            false -> case (K =:= 7) of
                                true -> Ins = xcl_eop(N_1, 0, Mr, [Ek], W, true, nil, [80], [Gk], Nm),
                                case (al_truthy(R3) andalso (W =:= 8)) of
                                    true ->
                                        vec_set(
                                            Ins,
                                            10,
                                            al_vec([
                                                case al_truthy(Edst) of
                                                    true -> Ek;
                                                    false -> Gk
                                                end,
                                                case al_truthy(Edst) of
                                                    true -> Gk;
                                                    false -> Ek
                                                end,
                                                0
                                            ])
                                        );
                                    false -> Ins
                                end;
                                false -> Ins_1 = case al_truthy(Edst) of
                                    true -> xcl_eop(N_1, 0, Mr, [Ek], W, true, true, [80], xcl_alu_ss(K, [Gk]), Nm);
                                    false -> xcl_eop(N_1, 0, Mr, [Ek], W, true, nil, [Gk, 80], xcl_alu_ss(K, [Gk]), Nm)
                                end,
                                case (al_truthy(R3) andalso (K =:= 1) andalso (W =:= 8) andalso (not (Gk =:= Ek))) of
                                    true -> xcl_vd(Ins_1);
                                    false -> Ins_1
                                end
                            end
                        end
                    end
            end
    end.

%% Group 1 (80, 81, 83): ALU E, imm; add/sub of a register is an add-immediate (tracks stack offsets and bounds).
% -spec xcl_x86_grp1(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_grp1(Code, P0, Q, End, Pf, Rex, B) ->
    Mr = xcl_modrm(Code, al_wrap((Q + 1)), End, Rex),
    case ((Mr =:= nil orelse Mr =:= []) orelse (B =:= 130)) of
        true -> xcl_bad(0, "truncated or invalid group 1");
        false ->
            Byte = (B =:= 128),
            Isz = case (B =:= 129) of
                true -> case (xcl_ow(Pf, Rex) =:= 2) of
                    true -> 2;
                    false -> 4
                end;
                false -> 1
            end,
            Ip = al_wrap((al_wrap((Q + 1)) + al_at(Mr, 0))),
            N = al_wrap((al_wrap((Ip - P0)) + Isz)),
            Imm = case (al_wrap((Ip + Isz)) > End) of
                true -> 0;
                false -> case (Isz =:= 4) of
                    true -> xcl_s32(Code, Ip);
                    false -> case (Isz =:= 1) of
                        true -> xcl_s8(Code, Ip);
                        false -> U = bytes_u16_at(Code, Ip),
                        case (U >= 32768) of
                            true -> al_wrap((U - 65536));
                            false -> U
                        end
                    end
                end
            end,
            K = (al_at(Mr, 2) band 7),
            W = case al_truthy(Byte) of
                true -> 1;
                false -> xcl_ow(Pf, Rex)
            end,
            R3 = (al_at(Mr, 1) =:= 3),
            Ek = case al_truthy(Byte) of
                true -> xcl_b8(al_at(Mr, 3), Rex);
                false -> al_at(Mr, 3)
            end,
            Nm = xcl_alu_name(K),
            case (al_wrap((Ip + Isz)) > End) of
                true -> xcl_bad(0, "truncated");
                false -> case (K =:= 7) of
                    true -> Ins = xcl_eop(N, 0, Mr, [Ek], W, true, nil, [80], nil, Nm),
                    case (al_truthy(R3) andalso (W =:= 8) andalso (Imm >= 0)) of
                        true -> vec_set(Ins, 10, al_vec([Ek, -1, Imm]));
                        false -> Ins
                    end;
                    false -> case (al_truthy(R3) andalso (W =:= 8) andalso ((K =:= 0) orelse (K =:= 5))) of
                        true -> vec_set(
                            xcl_ins(N, 11, [Ek, 80], [Ek], nil, -1, Nm),
                            9,
                            case (K =:= 5) of
                                true -> al_wrap((0 - Imm));
                                false -> Imm
                            end
                        );
                        false -> xcl_eop(N, 0, Mr, [Ek], W, true, true, [80], xcl_alu_ss(K, nil), Nm)
                    end
                end
            end
    end.

%% Shift group 2 (C0, C1, D0..D3): E <- shift(E) (D2/D3 count in cl); flags are read because a zero count keeps them.
% -spec xcl_x86_grp2(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_grp2(Code, P0, Q, End, Pf, Rex, B) ->
    Mr = xcl_modrm(Code, al_wrap((Q + 1)), End, Rex),
    case (Mr =:= nil orelse Mr =:= []) of
        true -> xcl_bad(0, "truncated");
        false ->
            Byte = ((B =:= 192) orelse (B =:= 208) orelse (B =:= 210)),
            Isz = case (B < 194) of
                true -> 1;
                false -> 0
            end,
            N = al_wrap((al_wrap((Q - P0)) + al_wrap((1 + al_wrap((al_at(Mr, 0) + Isz)))))),
            Ek = case al_truthy(Byte) of
                true -> xcl_b8(al_at(Mr, 3), Rex);
                false -> al_at(Mr, 3)
            end,
            case (al_wrap((P0 + N)) > End) of
                true -> xcl_bad(0, "truncated");
                false ->
                    Ins = xcl_eop(
                        N,
                        case (B >= 210) of
                            true -> 17;
                            false -> 0
                        end,
                        Mr,
                        [Ek],
                        case al_truthy(Byte) of
                            true -> 1;
                            false -> xcl_ow(Pf, Rex)
                        end,
                        true,
                        true,
                        [80],
                        case (B >= 210) of
                            true -> [1, 80];
                            false -> [80]
                        end,
                        "shift"
                    ),
                    case (B >= 210) of
                        true -> vec_set(Ins, 9, 1);
                        false -> Ins
                    end
            end
    end.

%% Group 3 (F6, F7): test imm / not / neg / mul / imul; div and idiv are forbidden (variable latency).
% -spec xcl_x86_grp3(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_grp3(Code, P0, Q, End, Pf, Rex, B) ->
    Mr = xcl_modrm(Code, al_wrap((Q + 1)), End, Rex),
    case (Mr =:= nil orelse Mr =:= []) of
        true -> xcl_bad(0, "truncated");
        false ->
            Byte = (B =:= 246),
            K = (al_at(Mr, 2) band 7),
            Isz = case (K < 2) of
                true ->
                    case al_truthy(Byte) of
                        true -> 1;
                        false -> case (xcl_ow(Pf, Rex) =:= 2) of
                            true -> 2;
                            false -> 4
                        end
                    end;
                false -> 0
            end,
            N = al_wrap((al_wrap((Q - P0)) + al_wrap((1 + al_wrap((al_at(Mr, 0) + Isz)))))),
            W = case al_truthy(Byte) of
                true -> 1;
                false -> xcl_ow(Pf, Rex)
            end,
            Ek = [
                case al_truthy(Byte) of
                    true -> xcl_b8(al_at(Mr, 3), Rex);
                    false -> al_at(Mr, 3)
                end
            ],
            case (al_wrap((P0 + N)) > End) of
                true -> xcl_bad(0, "truncated");
                false -> case (K < 2) of
                    true -> xcl_eop(N, 0, Mr, Ek, W, true, nil, [80], nil, "test");
                    false -> case (K =:= 2) of
                        true -> xcl_eop(N, 0, Mr, Ek, W, true, true, nil, nil, "not");
                        false -> case (K =:= 3) of
                            true -> xcl_eop(N, 0, Mr, Ek, W, true, true, [80], nil, "neg");
                            false -> case (K < 6) of
                                true -> xcl_eop(
                                    N,
                                    0,
                                    Mr,
                                    Ek,
                                    W,
                                    true,
                                    nil,
                                    case al_truthy(Byte) of
                                        true -> [0, 80];
                                        false -> [0, 2, 80]
                                    end,
                                    case (W =:= 2) of
                                        true -> [0, 2];
                                        false -> [0]
                                    end,
                                    "mul"
                                );
                                false -> xcl_bad(
                                    N,
                                    case (K =:= 6) of
                                        true -> "div (variable-latency divide)";
                                        false -> "idiv (variable-latency divide)"
                                    end
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Groups 4/5 (FE, FF): inc / dec / push; call and jmp through registers or memory are forbidden.
% -spec xcl_x86_grp5(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_grp5(Code, P0, Q, End, Pf, Rex, B) ->
    Mr = xcl_modrm(Code, al_wrap((Q + 1)), End, Rex),
    case (Mr =:= nil orelse Mr =:= []) of
        true -> xcl_bad(0, "truncated");
        false ->
            K = (al_at(Mr, 2) band 7),
            N = al_wrap((al_wrap((Q - P0)) + al_wrap((1 + al_at(Mr, 0))))),
            Byte = (B =:= 254),
            Ek = case al_truthy(Byte) of
                true -> xcl_b8(al_at(Mr, 3), Rex);
                false -> al_at(Mr, 3)
            end,
            case (K < 2) of
                true -> xcl_eop(
                    N,
                    0,
                    Mr,
                    [Ek],
                    case al_truthy(Byte) of
                        true -> 1;
                        false -> xcl_ow(Pf, Rex)
                    end,
                    true,
                    true,
                    [80],
                    [80],
                    case (K =:= 0) of
                        true -> "inc";
                        false -> "dec"
                    end
                );
                false -> case ((K =:= 6) andalso (not al_truthy(Byte)) andalso (al_at(Mr, 1) =:= 3)) of
                    true -> case (xcl_ow(Pf, Rex) =:= 2) of
                        true -> xcl_bad(N, "16-bit push");
                        false -> xcl_ins(N, 8, nil, [Ek], nil, -1, "push")
                    end;
                    false -> xcl_bad(N, "indirect call/jmp or unmodeled group 5")
                end
            end
    end.

%% MOV / LEA / TEST forms with a ModRM operand (84, 85, 88..8B, 8D, C6, C7).
% -spec xcl_x86_movs(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_movs(Code, P0, Q, End, Pf, Rex, B) ->
    Mr = xcl_modrm(Code, al_wrap((Q + 1)), End, Rex),
    case (Mr =:= nil orelse Mr =:= []) of
        true -> xcl_bad(0, "truncated");
        false ->
            Byte = ((B =:= 132) orelse (B =:= 136) orelse (B =:= 138) orelse (B =:= 198)),
            W = case al_truthy(Byte) of
                true -> 1;
                false -> xcl_ow(Pf, Rex)
            end,
            Gk = case al_truthy(Byte) of
                true -> xcl_b8(al_at(Mr, 2), Rex);
                false -> al_at(Mr, 2)
            end,
            Ek = [
                case al_truthy(Byte) of
                    true -> xcl_b8(al_at(Mr, 3), Rex);
                    false -> al_at(Mr, 3)
                end
            ],
            Isz = case (B =:= 198) of
                true -> 1;
                false -> case (B =:= 199) of
                    true -> case (xcl_ow(Pf, Rex) =:= 2) of
                        true -> 2;
                        false -> 4
                    end;
                    false -> 0
                end
            end,
            Ip = al_wrap((al_wrap((Q + 1)) + al_at(Mr, 0))),
            N = al_wrap((al_wrap((Ip - P0)) + Isz)),
            case (al_wrap((Ip + Isz)) > End) of
                true -> xcl_bad(0, "truncated");
                false -> case (B < 134) of
                    true -> Ins = xcl_eop(N, 0, Mr, Ek, W, true, nil, [80], [Gk], "test"),
                    case ((al_at(Mr, 1) =:= 3) andalso (W =:= 8) andalso (Gk =:= al_car(Ek))) of
                        true -> vec_set(Ins, 10, al_vec([Gk, -1, -2]));
                        false -> Ins
                    end;
                    false -> case ((B < 138) andalso (W < 4)) of
                        true -> xcl_eop(N, 0, Mr, Ek, W, true, true, nil, [Gk], "mov");
                        false -> case ((B < 138) andalso (W =:= 8)) of
                            true -> xcl_eop(N, 1, Mr, Ek, W, nil, true, nil, [Gk], "mov");
                            false -> case (B < 138) of
                                true -> xcl_eop(N, 0, Mr, Ek, W, nil, true, nil, [Gk], "mov");
                                false -> case ((B < 140) andalso (W < 4)) of
                                    true -> xcl_eop(N, 0, Mr, Ek, W, true, nil, [Gk], [Gk], "mov");
                                    false -> case ((B < 140) andalso (W =:= 8)) of
                                        true -> xcl_eop(N, 1, Mr, Ek, W, true, nil, [Gk], nil, "mov");
                                        false -> case (B < 140) of
                                            true -> xcl_eop(N, 0, Mr, Ek, W, true, nil, [Gk], nil, "mov");
                                            false -> case (B =:= 141) of
                                                true -> case (al_at(Mr, 1) =:= 3) of
                                                    true -> xcl_bad(N, "lea with a register operand");
                                                    false -> case ((W =:= 8) orelse (al_at(al_at(Mr, 4), 0) =:= -2)) of
                                                        true -> xcl_ins(
                                                            N,
                                                            12,
                                                            [Gk],
                                                            case (W =:= 2) of
                                                                true -> [Gk];
                                                                false -> nil
                                                            end,
                                                            xcl_memw(al_at(Mr, 4), 0, 0),
                                                            -1,
                                                            "lea"
                                                        );
                                                        false -> case (W =:= 2) of
                                                            true -> xcl_ins(N, 0, [Gk], al_cons(Gk, xcl_mregs(al_at(Mr, 4))), nil, -1, "lea");
                                                            false -> xcl_ins(N, 0, [Gk], xcl_mregs(al_at(Mr, 4)), nil, -1, "lea")
                                                        end
                                                    end
                                                end;
                                                false -> case (not ((al_at(Mr, 2) band 7) =:= 0)) of
                                                    true -> xcl_bad(N, "unmodeled C6/C7");
                                                    false -> case ((al_at(Mr, 1) =:= 3) andalso (W < 4)) of
                                                        true -> xcl_ins(N, 0, Ek, Ek, nil, -1, "mov");
                                                        false -> case (al_at(Mr, 1) =:= 3) of
                                                            true -> xcl_pub(N, Ek, xcl_s32(Code, Ip), "mov");
                                                            false -> vec_set(
                                                                xcl_eop(N, 2, Mr, Ek, W, nil, true, nil, nil, "mov"),
                                                                9,
                                                                case (Isz =:= 1) of
                                                                    true -> al_at(Code, Ip);
                                                                    false -> case (Isz =:= 2) of
                                                                        true -> bytes_u16_at(Code, Ip);
                                                                        false -> case (W =:= 4) of
                                                                            true -> bytes_u32_at(Code, Ip);
                                                                            false -> xcl_s32(Code, Ip)
                                                                        end
                                                                    end
                                                                end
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

%% One-byte opcode map.
% -spec xcl_x86_1b(string(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_1b(Code, P0, Q, End, Addr, Pf, Rex, B) ->
    Bx = case ((Rex band 1) =:= 0) of
        true -> 0;
        false -> 8
    end,
    N1 = al_wrap((al_wrap((Q - P0)) + 1)),
    case ((B < 64) andalso ((B band 7) < 6)) of
        true -> xcl_x86_alu(Code, P0, Q, End, Pf, Rex, B);
        false -> case ((B >= 80) andalso (B < 88)) of
            true -> case (xcl_ow(Pf, Rex) =:= 2) of
                true -> xcl_bad(N1, "16-bit push");
                false -> xcl_ins(N1, 8, nil, [(al_wrap((B - 80)) bor Bx)], nil, -1, "push")
            end;
            false -> case ((B >= 88) andalso (B < 96)) of
                true -> case (xcl_ow(Pf, Rex) =:= 2) of
                    true -> xcl_bad(N1, "16-bit pop");
                    false -> xcl_ins(N1, 9, [(al_wrap((B - 88)) bor Bx)], nil, nil, -1, "pop")
                end;
                false -> case (B =:= 106) of
                    true -> case (xcl_ow(Pf, Rex) =:= 2) of
                        true -> xcl_bad(N1, "16-bit push imm8");
                        false -> case (al_wrap((Q + 1)) >= End) of
                            true -> xcl_bad(0, "truncated");
                            false -> vec_set(
                                xcl_ins(al_wrap((N1 + 1)), 19, nil, nil, nil, -1, "push imm8"),
                                9,
                                xcl_s8(Code, al_wrap((Q + 1)))
                            )
                        end
                    end;
                    false -> case ((not ((Pf band 1) =:= 0)) andalso
                        (((B >= 112) andalso (B < 128)) orelse
                            (B =:= 195) orelse
                            (B =:= 232) orelse
                            (B =:= 233) orelse
                            (B =:= 235))) of
                        true -> xcl_bad(N1, "operand-size prefixed near branch or return (vendor-dependent width)");
                        false -> case ((B >= 112) andalso (B < 128)) of
                            true -> case (al_wrap((Q + 1)) >= End) of
                                true -> xcl_bad(0, "truncated");
                                false ->
                                    xcl_jcc(
                                        al_wrap((N1 + 1)),
                                        al_wrap((al_wrap((Addr + al_wrap((N1 + 1)))) + xcl_s8(Code, al_wrap((Q + 1))))),
                                        xcl_x86_cls(al_wrap((B - 112))),
                                        "jcc"
                                    )
                            end;
                            false -> case ((B >= 128) andalso (B =< 131)) of
                                true -> xcl_x86_grp1(Code, P0, Q, End, Pf, Rex, B);
                                false -> case ((B =:= 132) orelse
                                    (B =:= 133) orelse
                                    ((B >= 136) andalso (B =< 139)) orelse
                                    (B =:= 141) orelse
                                    (B =:= 198) orelse
                                    (B =:= 199)) of
                                    true -> xcl_x86_movs(Code, P0, Q, End, Pf, Rex, B);
                                    false -> case ((B =:= 144) andalso (Bx =:= 0)) of
                                        true -> xcl_ins(N1, 14, nil, nil, nil, -1, "nop");
                                        false -> case ((B =:= 46) andalso
                                            (Pf =:= 1) andalso
                                            (Rex =:= 0) andalso
                                            (al_wrap((Q + 9)) =< End) andalso
                                            (al_at(Code, al_wrap((Q + 1))) =:= 15) andalso
                                            (al_at(Code, al_wrap((Q + 2))) =:= 31) andalso
                                            (al_at(Code, al_wrap((Q + 3))) =:= 132) andalso
                                            (al_at(Code, al_wrap((Q + 4))) =:= 0) andalso
                                            (al_at(Code, al_wrap((Q + 5))) =:= 0) andalso
                                            (al_at(Code, al_wrap((Q + 6))) =:= 0) andalso
                                            (al_at(Code, al_wrap((Q + 7))) =:= 0) andalso
                                            (al_at(Code, al_wrap((Q + 8))) =:= 0)) of
                                            true -> xcl_ins(al_wrap((N1 + 8)), 14, nil, nil, nil, -1, "nop");
                                            false -> case (B =:= 168) of
                                                true -> case (al_wrap((Q + 1)) >= End) of
                                                    true -> xcl_bad(0, "truncated");
                                                    false -> xcl_ins(al_wrap((N1 + 1)), 0, [80], [0], nil, -1, "test")
                                                end;
                                                false -> case (B =:= 169) of
                                                    true -> N = al_wrap((N1 + case (xcl_ow(Pf, Rex) =:= 2) of
    true -> 2;
    false -> 4
end)),
                                                    case (al_wrap((P0 + N)) > End) of
                                                        true -> xcl_bad(0, "truncated");
                                                        false -> xcl_ins(N, 0, [80], [0], nil, -1, "test")
                                                    end;
                                                    false -> case (((B =:= 170) orelse (B =:= 171)) andalso ((Pf band 4) =:= 0)) of
                                                        true -> xcl_bad(N1, "stos without rep (unmodeled)");
                                                        false -> case ((B =:= 170) orelse (B =:= 171)) of
                                                            true -> xcl_ins(N1, 10, [7, 1], [0, 7, 1], nil, -1, "rep stos");
                                                            false -> case ((B >= 176) andalso (B < 184)) of
                                                                true -> case (al_wrap((Q + 1)) >= End) of
                                                                    true -> xcl_bad(0, "truncated");
                                                                    false ->
                                                                        R = [xcl_b8((al_wrap((B - 176)) bor Bx), Rex)],
                                                                        xcl_ins(al_wrap((N1 + 1)), 0, R, R, nil, -1, "mov")
                                                                end;
                                                                false -> case ((B >= 184) andalso (B < 192)) of
                                                                    true -> Isz = case (not ((Rex band 8) =:= 0)) of
                                                                        true -> 8;
                                                                        false -> case (not ((Pf band 1) =:= 0)) of
                                                                            true -> 2;
                                                                            false -> 4
                                                                        end
                                                                    end,
                                                                    N_1 = al_wrap((N1 + Isz)),
                                                                    case (al_wrap((P0 + N_1)) > End) of
                                                                        true -> xcl_bad(0, "truncated");
                                                                        false -> case (Isz =:= 2) of
                                                                            true -> R_1 = [(al_wrap((B - 184)) bor Bx)],
                                                                            xcl_ins(N_1, 0, R_1, R_1, nil, -1, "mov");
                                                                            false -> xcl_pub(
                                                                                N_1,
                                                                                [(al_wrap((B - 184)) bor Bx)],
                                                                                case (Isz =:= 4) of
                                                                                    true -> bytes_u32_at(Code, al_wrap((Q + 1)));
                                                                                    false -> -1
                                                                                end,
                                                                                "mov"
                                                                            )
                                                                        end
                                                                    end;
                                                                    false -> case ((B =:= 192) orelse (B =:= 193) orelse ((B >= 208) andalso (B =< 211))) of
                                                                        true -> xcl_x86_grp2(Code, P0, Q, End, Pf, Rex, B);
                                                                        false -> case (B =:= 195) of
                                                                            true -> xcl_ins(N1, 6, nil, nil, nil, -1, "ret");
                                                                            false -> case ((B =:= 233) orelse (B =:= 235)) of
                                                                                true -> N_2 = al_wrap((N1 + case (B =:= 233) of
    true -> 4;
    false -> 1
end)),
                                                                                case (al_wrap((P0 + N_2)) > End) of
                                                                                    true -> xcl_bad(0, "truncated");
                                                                                    false ->
                                                                                        xcl_ins(
                                                                                            N_2,
                                                                                            5,
                                                                                            nil,
                                                                                            nil,
                                                                                            nil,
                                                                                            al_wrap((al_wrap((Addr + N_2)) + case (B =:= 233) of
                                                                                                true -> xcl_s32(Code, al_wrap((Q + 1)));
                                                                                                false -> xcl_s8(Code, al_wrap((Q + 1)))
                                                                                            end)),
                                                                                            "jmp"
                                                                                        )
                                                                                end;
                                                                                false -> case ((B =:= 246) orelse (B =:= 247)) of
                                                                                    true -> xcl_x86_grp3(Code, P0, Q, End, Pf, Rex, B);
                                                                                    false -> case ((B =:= 254) orelse (B =:= 255)) of
                                                                                        true -> xcl_x86_grp5(Code, P0, Q, End, Pf, Rex, B);
                                                                                        false -> case (B =:= 232) of
                                                                                            true -> N_3 = al_wrap((N1 + 4)),
                                                                                            case (al_wrap((P0 + N_3)) > End) of
                                                                                                true -> xcl_bad(0, "truncated");
                                                                                                false ->
                                                                                                    xcl_ins(
                                                                                                        N_3,
                                                                                                        18,
                                                                                                        nil,
                                                                                                        nil,
                                                                                                        nil,
                                                                                                        al_wrap((al_wrap((Addr + N_3)) + xcl_s32(Code, al_wrap((Q + 1))))),
                                                                                                        "call"
                                                                                                    )
                                                                                            end;
                                                                                            false -> xcl_bad(N1, ("unknown opcode 0x" ++ xcl_hex(B)))
                                                                                        end
                                                                                    end
                                                                                end
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Two-byte opcode map (q = byte after 0F).
% -spec xcl_x86_0f(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_0f(Code, P0, Q, End, Addr, Pf, Rex) ->
    case (Q >= End) of
        true -> xcl_bad(0, "truncated");
        false ->
            B = al_at(Code, Q),
            N1 = al_wrap((al_wrap((Q - P0)) + 1)),
            case (B =:= 5) of
                true -> xcl_ins(N1, 21, [0, 1, 11, 80], [0, 7, 6, 2, 10, 8, 9], nil, -1, "syscall");
                false -> case ((B =:= 174) andalso
                    (Pf =:= 4) andalso
                    (al_wrap((Q + 1)) < End) andalso
                    al_truthy(begin
                        Mb = al_at(Code, al_wrap((Q + 1))),
                        ((Mb >= 192) andalso ((((Mb bsr 3) band 7) =:= 1) orelse (((Mb bsr 3) band 7) =:= 3)))
                    end)) of
                    true -> Mb_1 = al_at(Code, al_wrap((Q + 1))),
                    Rg = ((Mb_1 bsr 3) band 7),
                    Rm = ((Mb_1 band 7) bor case ((Rex band 1) =:= 0) of
    true -> 0;
    false -> 8
end),
                    case (Rg =:= 1) of
                        true -> xcl_ins(al_wrap((N1 + 1)), 21, [Rm], nil, nil, -1, "rdgsbase");
                        false -> xcl_ins(al_wrap((N1 + 1)), 21, nil, [Rm], nil, -1, "wrgsbase")
                    end;
                    false -> case (B =:= 31) of
                        true -> Mr = xcl_modrm(Code, al_wrap((Q + 1)), End, Rex),
                        case ((Mr =:= nil orelse Mr =:= []) orelse (not ((al_at(Mr, 2) band 7) =:= 0))) of
                            true -> xcl_bad(N1, "unmodeled 0x0f 0x1f");
                            false -> xcl_ins(al_wrap((N1 + al_at(Mr, 0))), 14, nil, nil, nil, -1, "nop")
                        end;
                        false -> case (B =:= 56) of
                            true -> xcl_x86_0f38(Code, P0, al_wrap((Q + 1)), End, Pf, Rex);
                            false -> case (B =:= 58) of
                                true -> xcl_x86_0f3a(Code, P0, al_wrap((Q + 1)), End, Pf, Rex);
                                false -> case (B =:= 162) of
                                    true -> xcl_ins(N1, 0, [0, 1, 2, 3], [0, 1], nil, -1, "cpuid");
                                    false -> case ((B =:= 1) andalso (al_wrap((Q + 1)) < End) andalso (al_at(Code, al_wrap((Q + 1))) =:= 208)) of
                                        true -> xcl_ins(al_wrap((N1 + 1)), 0, [0, 2], [1], nil, -1, "xgetbv");
                                        false -> case ((B >= 128) andalso (B < 144) andalso (not ((Pf band 1) =:= 0))) of
                                            true -> xcl_bad(N1, "operand-size prefixed near branch or return (vendor-dependent width)");
                                            false -> case ((B >= 128) andalso (B < 144)) of
                                                true -> case (al_wrap((Q + 5)) > End) of
                                                    true -> xcl_bad(0, "truncated");
                                                    false ->
                                                        xcl_jcc(
                                                            al_wrap((N1 + 4)),
                                                            al_wrap((al_wrap((Addr + al_wrap((N1 + 4)))) + xcl_s32(Code, al_wrap((Q + 1))))),
                                                            xcl_x86_cls(al_wrap((B - 128))),
                                                            "jcc"
                                                        )
                                                end;
                                                false -> case ((B >= 200) andalso (B < 208)) of
                                                    true -> R = (al_wrap((B - 200)) bor case ((Rex band 1) =:= 0) of
    true -> 0;
    false -> 8
end),
                                                    xcl_ins(N1, 0, [R], [R], nil, -1, "bswap");
                                                    false -> xcl_x86_gpr0f(Code, P0, Q, End, Pf, Rex, B)
                                                end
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

%% Two-byte map GPR forms with ModRM (nop, cmov, setcc, imul, movzx/movsx, bsf/bsr/tzcnt/lzcnt, popcnt), else SSE.
% -spec xcl_x86_gpr0f(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_gpr0f(Code, P0, Q, End, Pf, Rex, B) ->
    Mr = xcl_modrm(Code, al_wrap((Q + 1)), End, Rex),
    case (Mr =:= nil orelse Mr =:= []) of
        true -> xcl_bad(0, "truncated");
        false ->
            N = al_wrap((al_wrap((Q - P0)) + al_wrap((1 + al_at(Mr, 0))))),
            W = xcl_ow(Pf, Rex),
            Gk = al_at(Mr, 2),
            Ek = [al_at(Mr, 3)],
            Bk = [xcl_b8(al_at(Mr, 3), Rex)],
            Gs = case (W =:= 2) of
                true -> [Gk];
                false -> nil
            end,
            case ((B =:= 31) andalso ((Gk band 7) =:= 0)) of
                true -> xcl_ins(N, 14, nil, nil, nil, -1, "nop");
                false -> case ((B >= 64) andalso (B < 80)) of
                    true -> xcl_eop(N, 0, Mr, Ek, W, true, nil, [Gk], [Gk, 80], "cmov");
                    false -> case ((B >= 144) andalso (B < 160)) of
                        true -> xcl_eop(N, 0, Mr, Bk, 1, true, true, nil, [80], "setcc");
                        false -> case (B =:= 175) of
                            true -> xcl_eop(N, 0, Mr, Ek, W, true, nil, [Gk, 80], [Gk], "imul");
                            false -> case ((B =:= 182) orelse (B =:= 190)) of
                                true -> xcl_eop(N, 0, Mr, Bk, 1, true, nil, [Gk], Gs, "movzx");
                                false -> case ((B =:= 183) orelse (B =:= 191)) of
                                    true -> xcl_eop(N, 0, Mr, Ek, 2, true, nil, [Gk], Gs, "movzx");
                                    false -> case ((B =:= 188) orelse (B =:= 189)) of
                                        true -> xcl_eop(N, 13, Mr, Ek, W, true, nil, [Gk, 80], [Gk], "bit scan");
                                        false -> case ((B =:= 184) andalso (Pf =:= 4)) of
                                            true -> xcl_eop(N, 0, Mr, Ek, W, true, nil, [Gk, 80], Gs, "popcnt");
                                            false -> xcl_x86_sse(Code, P0, Q, End, Pf, Rex, B)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Legacy SSE operation at opcode byte q (ModRM at q + 1) in mode 0 = G op= E, 1 = G <- E, 2 = E <- G, 3 = flags,
%% 4 = shift E by imm; eg / gg select GPR (else xmm) operands; isz immediate bytes; xs extra sources.
% -spec xcl_xop(string(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), string(), boolean(), boolean(), any()) -> any().
xcl_xop(Code, P0, Q, End, Rex, Mode, W, Isz, Txt, Eg, Gg, Xs) ->
    Mr = xcl_modrm(Code, al_wrap((Q + 1)), End, Rex),
    case (Mr =:= nil orelse Mr =:= []) of
        true -> xcl_bad(0, "truncated");
        false ->
            N = al_wrap((al_wrap((Q - P0)) + al_wrap((1 + al_wrap((al_at(Mr, 0) + Isz)))))),
            Gk = case al_truthy(Gg) of
                true -> al_at(Mr, 2);
                false -> al_wrap((16 + al_at(Mr, 2)))
            end,
            Ek = case al_truthy(Eg) of
                true -> al_at(Mr, 3);
                false -> al_wrap((16 + al_at(Mr, 3)))
            end,
            R3 = (al_at(Mr, 1) =:= 3),
            case (al_wrap((P0 + N)) > End) of
                true -> xcl_bad(0, "truncated");
                false -> case (Mode =:= 0) of
                    true -> xcl_eop(N, 0, Mr, [Ek], W, true, nil, [Gk], al_cons(Gk, Xs), Txt);
                    false -> case (Mode =:= 1) of
                        true -> xcl_eop(N, 0, Mr, [Ek], W, true, nil, [Gk], Xs, Txt);
                        false -> case (Mode =:= 2) of
                            true -> xcl_eop(N, 0, Mr, [Ek], W, nil, true, nil, [Gk], Txt);
                            false -> case (Mode =:= 3) of
                                true -> Ins = xcl_eop(N, 0, Mr, [Ek], W, true, nil, [80], [Gk], Txt),
                                case (al_truthy(R3) andalso (Gk =:= Ek)) of
                                    true -> xcl_vd(Ins);
                                    false -> Ins
                                end;
                                false -> case al_truthy(R3) of
                                    true -> xcl_ins(N, 0, [Ek], [Ek], nil, -1, Txt);
                                    false -> xcl_bad(N, "shift with a memory operand")
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when the ModRM at q + 1 is a register form whose reg and rm fields name the same register.
% -spec xcl_same_rr(string(), integer(), integer()) -> boolean().
xcl_same_rr(Code, Q, End) ->
    case (al_wrap((Q + 1)) < End) of
        true ->
            begin
                M = al_at(Code, al_wrap((Q + 1))),
                (((M bsr 6) =:= 3) andalso (((M bsr 3) band 7) =:= (M band 7)))
            end;
        false -> nil
    end.

%% Legacy SSE two-byte map (pxor/pand/por/padd*/punpck*, movdqa/movdqu, pshufd, shifts, movd/movq, movups/movaps).
% -spec xcl_x86_sse(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_sse(Code, P0, Q, End, Pf, Rex, B) ->
    Wq = case ((Rex band 8) =:= 0) of
        true -> 4;
        false -> 8
    end,
    Rb = ((Rex band 4) =:= al_wrap(((Rex band 1) bsl 2))),
    case ((Pf =:= 1) andalso
        al_truthy(member(B, [239])) andalso
        al_truthy(xcl_same_rr(Code, Q, End)) andalso
        al_truthy(Rb)) of
        true -> xcl_pub(
            al_wrap((al_wrap((Q - P0)) + 2)),
            [
                al_wrap((16 + (((al_at(Code, al_wrap((Q + 1))) bsr 3) band 7) bor case ((Rex band 4) =:= 0) of
                    true -> 0;
                    false -> 8
                end)))
            ],
            0,
            "pxor"
        );
        false -> case ((Pf =:= 1) andalso
            al_truthy(member(B, [212, 219, 223, 235, 239, 254, 250, 251, 108, 109, 98, 106, 97, 105, 244, 118, 102]))) of
            true -> xcl_xop(Code, P0, Q, End, Rex, 0, 16, 0, "sse", nil, nil, nil);
            false -> case (((Pf =:= 1) orelse (Pf =:= 4)) andalso (B =:= 111)) of
                true -> xcl_xop(Code, P0, Q, End, Rex, 1, 16, 0, "movdqu", nil, nil, nil);
                false -> case (((Pf =:= 1) orelse (Pf =:= 4)) andalso (B =:= 127)) of
                    true -> xcl_xop(Code, P0, Q, End, Rex, 2, 16, 0, "movdqu", nil, nil, nil);
                    false -> case ((not (Pf =:= 0)) andalso (B =:= 112)) of
                        true -> xcl_xop(Code, P0, Q, End, Rex, 1, 16, 1, "pshufd", nil, nil, nil);
                        false -> case ((Pf =:= 1) andalso ((B =:= 113) orelse (B =:= 114) orelse (B =:= 115))) of
                            true -> xcl_xop(Code, P0, Q, End, Rex, 4, 16, 1, "psh", nil, nil, nil);
                            false -> case ((Pf =:= 1) andalso (B =:= 110)) of
                                true -> xcl_xop(Code, P0, Q, End, Rex, 1, Wq, 0, "movd", true, nil, nil);
                                false -> case ((Pf =:= 1) andalso (B =:= 126)) of
                                    true -> xcl_xop(Code, P0, Q, End, Rex, 2, Wq, 0, "movd", true, nil, nil);
                                    false -> case ((Pf =:= 4) andalso (B =:= 126)) of
                                        true -> xcl_xop(Code, P0, Q, End, Rex, 1, 8, 0, "movq", nil, nil, nil);
                                        false -> case ((Pf =:= 1) andalso (B =:= 214)) of
                                            true -> xcl_xop(Code, P0, Q, End, Rex, 2, 8, 0, "movq", nil, nil, nil);
                                            false -> case ((Pf =:= 0) andalso ((B =:= 16) orelse (B =:= 40))) of
                                                true -> xcl_xop(Code, P0, Q, End, Rex, 1, 16, 0, "movups", nil, nil, nil);
                                                false -> case ((Pf =:= 0) andalso ((B =:= 17) orelse (B =:= 41))) of
                                                    true -> xcl_xop(Code, P0, Q, End, Rex, 2, 16, 0, "movups", nil, nil, nil);
                                                    false -> xcl_bad(al_wrap((al_wrap((Q - P0)) + 1)), ("unknown opcode 0x0f 0x" ++ xcl_hex(B)))
                                                end
                                            end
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

%% ADX preserves every flag except its own carry bit. The shared flags key joins all flags, so it is both read
%% and written, even when the two explicit operands are public.
% -spec xcl_x86_adx(string(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_adx(Code, P0, Q, End, Pf, Rex) ->
    Mr = xcl_modrm(Code, al_wrap((Q + 1)), End, Rex),
    case (Mr =:= nil orelse Mr =:= []) of
        true -> xcl_bad(0, "truncated ADX operand");
        false ->
            G = al_at(Mr, 2),
            N = al_wrap((al_wrap((al_wrap((Q - P0)) + 1)) + al_at(Mr, 0))),
            xcl_eop(
                N,
                0,
                Mr,
                [al_at(Mr, 3)],
                case ((Rex band 8) =:= 0) of
                    true -> 4;
                    false -> 8
                end,
                true,
                nil,
                [G, 80],
                [G, 80],
                case (Pf =:= 1) of
                    true -> "adcx";
                    false -> "adox"
                end
            )
    end.

%% Three-byte map 0F 38 (ADX, pshufb, aesenc*, aesimc, ptest, sha1nexte/msg1/msg2, sha256rnds2/msg1/msg2).
% -spec xcl_x86_0f38(string(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_0f38(Code, P0, Q, End, Pf, Rex) ->
    case (Q >= End) of
        true -> xcl_bad(0, "truncated");
        false ->
            B = al_at(Code, Q),
            case ((B =:= 246) andalso ((Pf =:= 1) orelse (Pf =:= 4))) of
                true -> xcl_x86_adx(Code, P0, Q, End, Pf, Rex);
                false -> case ((Pf =:= 1) andalso al_truthy(member(B, [0, 220, 221, 222, 223, 4, 11, 28, 29, 30]))) of
                    true -> xcl_xop(Code, P0, Q, End, Rex, 0, 16, 0, "sse38", nil, nil, nil);
                    false -> case ((Pf =:= 1) andalso (B =:= 219)) of
                        true -> xcl_xop(Code, P0, Q, End, Rex, 1, 16, 0, "aesimc", nil, nil, nil);
                        false -> case ((Pf =:= 1) andalso (B =:= 23)) of
                            true -> xcl_xop(Code, P0, Q, End, Rex, 3, 16, 0, "ptest", nil, nil, nil);
                            false -> case ((Pf =:= 0) andalso ((B =:= 200) orelse (B =:= 201) orelse (B =:= 202))) of
                                true -> xcl_xop(Code, P0, Q, End, Rex, 0, 16, 0, "sha1", nil, nil, nil);
                                false -> case ((Pf =:= 0) andalso (B =:= 203)) of
                                    true -> xcl_xop(Code, P0, Q, End, Rex, 0, 16, 0, "sha256rnds2", nil, nil, [16]);
                                    false -> case ((Pf =:= 0) andalso ((B =:= 204) orelse (B =:= 205))) of
                                        true -> xcl_xop(Code, P0, Q, End, Rex, 0, 16, 0, "sha256msg", nil, nil, nil);
                                        false -> xcl_bad(al_wrap((al_wrap((Q - P0)) + 1)), ("unknown opcode 0x0f 0x38 0x" ++ xcl_hex(B)))
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Three-byte map 0F 3A (palignr, pclmulqdq, aeskeygenassist, pblendw, sha1rnds4).
% -spec xcl_x86_0f3a(string(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_0f3a(Code, P0, Q, End, Pf, Rex) ->
    case (Q >= End) of
        true -> xcl_bad(0, "truncated");
        false ->
            B = al_at(Code, Q),
            case ((Pf =:= 1) andalso al_truthy(member(B, [15, 68, 14]))) of
                true -> xcl_xop(Code, P0, Q, End, Rex, 0, 16, 1, "sse3a", nil, nil, nil);
                false -> case ((Pf =:= 1) andalso (B =:= 223)) of
                    true -> xcl_xop(Code, P0, Q, End, Rex, 1, 16, 1, "aeskeygenassist", nil, nil, nil);
                    false -> case ((Pf =:= 0) andalso (B =:= 204)) of
                        true -> xcl_xop(Code, P0, Q, End, Rex, 0, 16, 1, "sha1rnds4", nil, nil, nil);
                        false -> xcl_bad(al_wrap((al_wrap((Q - P0)) + 1)), ("unknown opcode 0x0f 0x3a 0x" ++ xcl_hex(B)))
                    end
                end
            end
    end.

%% VEX prefix (C4 / C5 at q): decode the fields and dispatch the opcode.
% -spec xcl_x86_vex(string(), integer(), integer(), integer()) -> any().
xcl_x86_vex(Code, P0, Q, End) ->
    Three = (al_at(Code, Q) =:= 196),
    case (al_wrap((Q + case al_truthy(Three) of
        true -> 4;
        false -> 3
    end)) >= End) of
        true -> xcl_bad(0, "truncated");
        false ->
            B1 = al_at(Code, al_wrap((Q + 1))),
            B2 = case al_truthy(Three) of
                true -> al_at(Code, al_wrap((Q + 2)));
                false -> B1
            end,
            R = case ((B1 band 128) =:= 0) of
                true -> 4;
                false -> 0
            end,
            X = case (al_truthy(Three) andalso ((B1 band 64) =:= 0)) of
                true -> 2;
                false -> 0
            end,
            Bb = case (al_truthy(Three) andalso ((B1 band 32) =:= 0)) of
                true -> 1;
                false -> 0
            end,
            Mm = case al_truthy(Three) of
                true -> (B1 band 31);
                false -> 1
            end,
            W = case (al_truthy(Three) andalso (B2 >= 128)) of
                true -> 8;
                false -> 0
            end,
            Vvvv = (((B2 bsr 3) band 15) bxor 15),
            L = ((B2 bsr 2) band 1),
            Pp = (B2 band 3),
            xcl_vex_op(
                Code,
                P0,
                al_wrap((Q + case al_truthy(Three) of
                    true -> 3;
                    false -> 2
                end)),
                End,
                (320 bor (W bor (R bor (X bor Bb)))),
                Mm,
                Pp,
                L,
                Vvvv
            )
    end.

%% Vector operand keys of register n (both halves when l = 1).
% -spec xcl_vk(integer(), integer()) -> any().
xcl_vk(N, L) ->
    case (L =:= 1) of
        true -> [al_wrap((16 + N)), al_wrap((48 + N))];
        false -> [al_wrap((16 + N))]
    end.

%% VEX operand form of (map, pp, opcode): 1 rvm, 2 rm, 3 vmi (shift imm), 4 mr (store / extract), 5 vptest,
%% 6 rorx, 7 andn, 8 mulx, 9 vmovd/q xmm <- gpr, 10 vmovd/q gpr <- xmm; 0 unmodeled.
% -spec xcl_vex_form(integer(), integer(), integer()) -> integer().
xcl_vex_form(Mm, Pp, O) ->
    case ((Mm =:= 1) andalso (Pp =:= 1)) of
        true -> case al_truthy(member(
            O,
            [212, 219, 223, 235, 239, 254, 250, 251, 108, 109, 98, 106, 97, 105, 244, 118, 102, 252, 213, 214]
        )) of
            true -> case (O =:= 214) of
                true -> 4;
                false -> 1
            end;
            false -> case ((O =:= 111) orelse (O =:= 112)) of
                true -> 2;
                false -> case al_truthy(member(O, [113, 114, 115])) of
                    true -> 3;
                    false -> case (O =:= 127) of
                        true -> 4;
                        false -> case (O =:= 110) of
                            true -> 9;
                            false -> case (O =:= 126) of
                                true -> 10;
                                false -> 0
                            end
                        end
                    end
                end
            end
        end;
        false -> case ((Mm =:= 1) andalso (Pp =:= 2)) of
            true -> case ((O =:= 111) orelse (O =:= 126)) of
                true -> 2;
                false -> case (O =:= 127) of
                    true -> 4;
                    false -> 0
                end
            end;
            false -> case ((Mm =:= 1) andalso (Pp =:= 0)) of
                true -> case (O =:= 87) of
                    true -> 1;
                    false -> case ((O =:= 16) orelse (O =:= 40)) of
                        true -> 2;
                        false -> case ((O =:= 17) orelse (O =:= 41)) of
                            true -> 4;
                            false -> 0
                        end
                    end
                end;
                false -> case ((Mm =:= 2) andalso (Pp =:= 1)) of
                    true -> case al_truthy(member(
                        O,
                        [0, 220, 221, 222, 223, 40, 64, 54, 69, 70, 71, 11, 43, 57, 59, 61, 63, 62, 4, 28, 29, 30]
                    )) of
                        true -> 1;
                        false -> case al_truthy(member(O, [88, 89, 90, 37, 24, 25, 32, 33, 35, 36])) of
                            true -> 2;
                            false -> case (O =:= 23) of
                                true -> 5;
                                false -> 0
                            end
                        end
                    end;
                    false -> case ((Mm =:= 2) andalso (Pp =:= 0) andalso (O =:= 242)) of
                        true -> 7;
                        false -> case ((Mm =:= 2) andalso (Pp =:= 3) andalso (O =:= 246)) of
                            true -> 8;
                            false -> case ((Mm =:= 3) andalso (Pp =:= 1)) of
                                true -> case al_truthy(member(O, [15, 68, 70, 56, 2, 14, 0, 1])) of
                                    true -> case (O =< 1) of
                                        true -> 2;
                                        false -> 1
                                    end;
                                    false -> case (O =:= 57) of
                                        true -> 4;
                                        false -> 0
                                    end
                                end;
                                false -> case ((Mm =:= 3) andalso (Pp =:= 3) andalso (O =:= 240)) of
                                    true -> 6;
                                    false -> 0
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% VEX instruction at opcode byte q (rexlike carries W/R/X/B), length-checked.
% -spec xcl_vex_op(string(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_vex_op(Code, P0, Q, End, Rx, Mm, Pp, L, V) ->
    O = al_at(Code, Q),
    N1 = al_wrap((al_wrap((Q - P0)) + 1)),
    case ((Mm =:= 1) andalso (O =:= 119)) of
        true ->
            xcl_pub(
                N1,
                case (L =:= 1) of
                    true -> xcl_range(16, 32, lists:reverse(xcl_range(48, 64, nil)));
                    false -> xcl_range(48, 64, nil)
                end,
                0,
                case (L =:= 1) of
                    true -> "vzeroall";
                    false -> "vzeroupper"
                end
            );
        false ->
            F = xcl_vex_form(Mm, Pp, O),
            Mr = xcl_modrm(Code, al_wrap((Q + 1)), End, Rx),
            case ((F =:= 0) orelse (Mr =:= nil orelse Mr =:= []) orelse ((F =:= 8) andalso (not (L =:= 0)))) of
                true -> xcl_bad(N1, ("unmodeled VEX opcode map " ++ al_str(Mm) ++ " 0x" ++ xcl_hex(O)));
                false ->
                    Isz = case ((Mm =:= 3) orelse ((Mm =:= 1) andalso (O >= 112) andalso (O =< 115))) of
                        true -> 1;
                        false -> 0
                    end,
                    N = al_wrap((N1 + al_wrap((al_at(Mr, 0) + Isz)))),
                    case (al_wrap((P0 + N)) > End) of
                        true -> xcl_bad(0, "truncated");
                        false ->
                            xcl_vex_build(
                                N,
                                F,
                                Mr,
                                O,
                                L,
                                V,
                                case ((Rx band 8) =:= 0) of
                                    true -> 4;
                                    false -> 8
                                end,
                                ((F =:= 1) andalso (Mm =:= 1) andalso ((O =:= 239) orelse (O =:= 87)))
                            )
                    end
            end
    end.

%% Build the record of a decoded VEX instruction of form f (see `xcl-vex-form`).
% -spec xcl_vex_build(integer(), integer(), any(), integer(), integer(), integer(), integer(), boolean()) -> any().
xcl_vex_build(N, F, Mr, O, L, V, Wq, Zp) ->
    G = al_at(Mr, 2),
    E = al_at(Mr, 3),
    R3 = (al_at(Mr, 1) =:= 3),
    Vw = case (L =:= 1) of
        true -> 32;
        false -> 16
    end,
    Zd = case (L =:= 1) of
        true -> nil;
        false -> [al_wrap((48 + G))]
    end,
    Ek = case al_truthy(R3) of
        true -> xcl_vk(E, L);
        false -> nil
    end,
    case (al_truthy(Zp) andalso al_truthy(R3) andalso (V =:= E)) of
        true -> xcl_pub(N, [al_wrap((16 + G)), al_wrap((48 + G))], 0, "vpxor");
        false -> case (F =:= 1) of
            true -> vec_set(xcl_eop(N, 0, Mr, Ek, Vw, true, nil, xcl_vk(G, L), xcl_vk(V, L), "vex"), 8, Zd);
            false -> case (F =:= 2) of
                true -> vec_set(
                    xcl_eop(
                        N,
                        0,
                        Mr,
                        Ek,
                        case (O =:= 126) of
                            true -> 8;
                            false -> Vw
                        end,
                        true,
                        nil,
                        xcl_vk(G, L),
                        nil,
                        "vex"
                    ),
                    8,
                    Zd
                );
                false -> case (F =:= 3) of
                    true -> case al_truthy(R3) of
                        true ->
                            vec_set(
                                xcl_ins(N, 0, xcl_vk(V, L), Ek, nil, -1, "vshift"),
                                8,
                                case (L =:= 1) of
                                    true -> nil;
                                    false -> [al_wrap((48 + V))]
                                end
                            );
                        false -> xcl_bad(N, "vex shift with memory")
                    end;
                    false -> case (F =:= 4) of
                        true -> case (O =:= 57) of
                            true ->
                                vec_set(
                                    xcl_eop(
                                        N,
                                        0,
                                        Mr,
                                        case al_truthy(R3) of
                                            true -> [al_wrap((16 + E))];
                                            false -> nil
                                        end,
                                        16,
                                        nil,
                                        true,
                                        nil,
                                        xcl_vk(G, 1),
                                        "vextracti128"
                                    ),
                                    8,
                                    case al_truthy(R3) of
                                        true -> [al_wrap((48 + E))];
                                        false -> nil
                                    end
                                );
                            false ->
                                vec_set(
                                    xcl_eop(
                                        N,
                                        0,
                                        Mr,
                                        Ek,
                                        case (O =:= 214) of
                                            true -> 8;
                                            false -> Vw
                                        end,
                                        nil,
                                        true,
                                        nil,
                                        xcl_vk(G, L),
                                        "vmov"
                                    ),
                                    8,
                                    case (al_truthy(R3) andalso (L =:= 0)) of
                                        true -> [al_wrap((48 + E))];
                                        false -> nil
                                    end
                                )
                        end;
                        false -> case (F =:= 5) of
                            true -> Ins = xcl_eop(N, 0, Mr, Ek, Vw, true, nil, [80], xcl_vk(G, L), "vptest"),
                            case (al_truthy(R3) andalso (G =:= E)) of
                                true -> xcl_vd(Ins);
                                false -> Ins
                            end;
                            false -> case (F =:= 6) of
                                true -> xcl_eop(N, 0, Mr, [E], Wq, true, nil, [G], nil, "rorx");
                                false -> case (F =:= 7) of
                                    true -> xcl_eop(N, 0, Mr, [E], Wq, true, nil, [G, 80], [V], "andn");
                                    false -> case (F =:= 8) of
                                        true -> xcl_eop(N, 0, Mr, [E], Wq, true, nil, [G, V], [2], "mulx");
                                        false -> case (F =:= 9) of
                                            true -> vec_set(
                                                xcl_eop(N, 0, Mr, [E], Wq, true, nil, [al_wrap((16 + G))], nil, "vmovd"),
                                                8,
                                                [al_wrap((48 + G))]
                                            );
                                            false -> xcl_eop(N, 0, Mr, [E], Wq, nil, true, nil, [al_wrap((16 + G))], "vmovd")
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

%% EVEX (62 at q): unmasked, no broadcast / rounding, L'L <= 2 (xmm, ymm, zmm) and registers 0..31; the high key of a
%% vector register covers all of its bits above 127. Only the opcodes of `xcl-evex-form` are modeled (fail closed).
% -spec xcl_x86_evex(string(), integer(), integer(), integer()) -> any().
xcl_x86_evex(Code, P0, Q, End) ->
    case (al_wrap((Q + 5)) >= End) of
        true -> xcl_bad(0, "truncated");
        false ->
            E0 = al_at(Code, al_wrap((Q + 1))),
            E1 = al_at(Code, al_wrap((Q + 2))),
            E2 = al_at(Code, al_wrap((Q + 3))),
            W = (E1 bsr 7),
            Ll = ((E2 bsr 5) band 3),
            V = ((((E1 bsr 3) band 15) bxor 15) bor case ((E2 band 8) =:= 0) of
    true -> 16;
    false -> 0
end),
            Rx = (320 bor (al_wrap((W bsl 3)) bor (case ((E0 band 128) =:= 0) of
    true -> 4;
    false -> 0
end bor (case ((E0 band 64) =:= 0) of
    true -> 2;
    false -> 0
end bor case ((E0 band 32) =:= 0) of
    true -> 1;
    false -> 0
end)))),
            case ((not ((E0 band 12) =:= 0)) orelse
                ((E1 band 4) =:= 0) orelse
                (not ((E2 band 151) =:= 0)) orelse
                (Ll > 2)) of
                true ->
                    xcl_bad(
                        al_wrap((al_wrap((Q - P0)) + 5)),
                        "unmodeled EVEX instruction (masking, broadcast, rounding or reserved bits)"
                    );
                false -> xcl_evex_op(Code, P0, al_wrap((Q + 4)), End, Rx, (E0 band 3), (E1 band 3), Ll, V, E0)
            end
    end.

%% EVEX operand form of (map, pp, opcode, w) as in `xcl-vex-form` (1 rvm, 2 rm, 3 vmi shift, 4 mr) and the memory operand
%% size for vector length ll: (pair form size), form 0 = unmodeled. Full-vector operands have size 16 << ll; the
%% 128 / 256-bit broadcast, insert and extract forms have their fixed tuple size, and W-sensitive T1S forms validate W.
% -spec xcl_evex_form(integer(), integer(), integer(), integer(), integer()) -> {integer(), integer()}.
xcl_evex_form(Mm, Pp, O, Ll, W) ->
    Fv = al_wrap((16 bsl (Ll band 63))),
    W1 = (not (W =:= 0)),
    case ((Mm =:= 1) andalso (Pp =:= 1)) of
        true -> case al_truthy(member(O, [239, 254, 212, 219, 235, 223, 108, 109, 98, 106, 244, 250, 251])) of
            true -> al_cons(1, Fv);
            false -> case ((O =:= 111) orelse (O =:= 112)) of
                true -> al_cons(2, Fv);
                false -> case al_truthy(member(O, [113, 114, 115])) of
                    true -> al_cons(3, Fv);
                    false -> case (O =:= 127) of
                        true -> al_cons(4, Fv);
                        false -> case ((O =:= 214) andalso (Ll =:= 0) andalso al_truthy(W1)) of
                            true -> al_cons(4, 8);
                            false -> case ((O =:= 110) andalso (Ll =:= 0)) of
                                true -> al_cons(9, case al_truthy(W1) of
    true -> 8;
    false -> 4
end);
                                false -> case ((O =:= 126) andalso (Ll =:= 0)) of
                                    true -> al_cons(10, case al_truthy(W1) of
    true -> 8;
    false -> 4
end);
                                    false -> al_cons(0, 0)
                                end
                            end
                        end
                    end
                end
            end
        end;
        false -> case ((Mm =:= 1) andalso (Pp =:= 2)) of
            true -> case (O =:= 111) of
                true -> al_cons(2, Fv);
                false -> case ((O =:= 126) andalso (Ll =:= 0) andalso al_truthy(W1)) of
                    true -> al_cons(2, 8);
                    false -> case (O =:= 127) of
                        true -> al_cons(4, Fv);
                        false -> al_cons(0, 0)
                    end
                end
            end;
            false -> case ((Mm =:= 2) andalso (Pp =:= 1)) of
                true -> case al_truthy(member(O, [0, 220, 221, 222, 223, 64, 180, 181])) of
                    true -> al_cons(1, Fv);
                    false -> case ((O =:= 88) andalso (not al_truthy(W1))) of
                        true -> al_cons(2, 4);
                        false -> case ((O =:= 89) andalso al_truthy(W1)) of
                            true -> al_cons(2, 8);
                            false -> case ((O =:= 90) andalso (Ll > 0)) of
                                true -> al_cons(2, 16);
                                false -> al_cons(0, 0)
                            end
                        end
                    end
                end;
                false -> case ((Mm =:= 3) andalso (Pp =:= 1)) of
                    true -> case al_truthy(member(O, [68, 37, 67, 3, 15])) of
                        true -> al_cons(1, Fv);
                        false -> case ((O =:= 0) andalso (Ll > 0) andalso al_truthy(W1)) of
                            true -> al_cons(2, Fv);
                            false -> case (O =:= 56) of
                                true -> al_cons(1, 16);
                                false -> case (O =:= 58) of
                                    true -> al_cons(1, 32);
                                    false -> case (O =:= 57) of
                                        true -> al_cons(4, 16);
                                        false -> case (O =:= 59) of
                                            true -> al_cons(4, 32);
                                            false -> al_cons(0, 0)
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> al_cons(0, 0)
                end
            end
        end
    end.

%% EVEX instruction at opcode byte q: extend ModRM.reg by EVEX.R' and a register rm by EVEX.X (rejecting EVEX.X == 0
%% on GPR rm forms 9/10), scale a disp8 by the memory operand size, build through `xcl-vex-build`, then set the exact
%% memory width; vpternlog and vpmadd52 also read their destination.
% -spec xcl_evex_op(string(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_evex_op(Code, P0, Q, End, Rx, Mm, Pp, Ll, V, E0) ->
    O = al_at(Code, Q),
    N1 = al_wrap((al_wrap((Q - P0)) + 1)),
    Fs = xcl_evex_form(Mm, Pp, O, Ll, ((Rx bsr 3) band 1)),
    F = al_car(Fs),
    Nm = al_cdr(Fs),
    Mr0 = xcl_modrm(Code, al_wrap((Q + 1)), End, Rx),
    case ((F =:= 0) orelse
        (Mr0 =:= nil orelse Mr0 =:= []) orelse
        ((Mm =:= 2) andalso (O =:= 90) andalso (al_at(Mr0, 1) =:= 3)) orelse
        (((F =:= 9) orelse (F =:= 10)) andalso (al_at(Mr0, 1) =:= 3) andalso ((E0 band 64) =:= 0))) of
        true -> xcl_bad(N1, ("unmodeled EVEX opcode map " ++ al_str(Mm) ++ " 0x" ++ xcl_hex(O)));
        false ->
            R3 = (al_at(Mr0, 1) =:= 3),
            M0 = al_at(Mr0, 4),
            L = case (Ll > 0) of
                true -> 1;
                false -> 0
            end,
            G = (al_at(Mr0, 2) bor case ((E0 band 16) =:= 0) of
    true -> 16;
    false -> 0
end),
            E = case (al_truthy(R3) andalso (not ((F =:= 9) orelse (F =:= 10)))) of
                true ->
                    (al_at(Mr0, 3) bor case ((E0 band 64) =:= 0) of
    true -> 16;
    false -> 0
end);
                false -> al_at(Mr0, 3)
            end,
            Mem = case ((not al_truthy(R3)) andalso (al_at(Mr0, 1) =:= 1)) of
                true -> vec_set(M0, 2, al_wrap((al_at(M0, 2) * Nm)));
                false -> M0
            end,
            Isz = case ((Mm =:= 3) orelse ((Mm =:= 1) andalso (O >= 112) andalso (O =< 115))) of
                true -> 1;
                false -> 0
            end,
            N = al_wrap((N1 + al_wrap((al_at(Mr0, 0) + Isz)))),
            case (al_wrap((P0 + N)) > End) of
                true -> xcl_bad(0, "truncated");
                false ->
                    Ins = xcl_vex_build(
                        N,
                        F,
                        al_vec([al_at(Mr0, 0), al_at(Mr0, 1), G, E, Mem]),
                        O,
                        L,
                        V,
                        4,
                        ((F =:= 1) andalso (Mm =:= 1) andalso (O =:= 239))
                    ),
                    Im = al_at(Ins, 4),
                    Ins1 = case (Im =:= nil orelse Im =:= []) of
                        true -> Ins;
                        false -> vec_set(Ins, 4, xcl_memw(Im, Nm, al_at(Im, 4)))
                    end,
                    case (((Mm =:= 3) andalso (O =:= 37)) orelse ((Mm =:= 2) andalso ((O =:= 180) orelse (O =:= 181)))) of
                        true -> vec_set(Ins1, 3, xav_append_fast(xcl_vk(G, L), al_at(Ins1, 3)));
                        false -> Ins1
                    end
            end
    end.

%% Lowercase hexadecimal rendering of a non-negative integer.
% -spec xcl_hex(integer()) -> string().
xcl_hex(N) ->
    case (N < 16) of
        true -> al_sub("0123456789abcdef", N, al_wrap((N + 1)));
        false -> (xcl_hex((N bsr 4)) ++ xcl_hex((N band 15)))
    end.

%% Bytes of an even-length hex string (whitespace ignored), nil when malformed.
% -spec xcl_unhex(string(), integer(), any()) -> any().
xcl_unhex(S, I, Acc) ->
    case (I >= al_len(S)) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> case al_truthy(xav_is_ws(al_at(S, I))) of
            true -> xcl_unhex(S, al_wrap((I + 1)), Acc);
            false -> case ((al_wrap((I + 1)) < al_len(S)) andalso
                al_truthy(xav_is_hex_char_p(al_at(S, I))) andalso
                al_truthy(xav_is_hex_char_p(al_at(S, al_wrap((I + 1)))))) of
                true -> xcl_unhex(
                    S,
                    al_wrap((I + 2)),
                    al_cons(bytes_byte(al_wrap((al_wrap((16 * xav_hex_val(al_at(S, I)))) + xav_hex_val(al_at(S, al_wrap((I + 1))))))), Acc)
                );
                false -> nil
            end
        end
    end.

%% NUL-terminated string at offset o.
% -spec xcl_cstr(string(), integer()) -> string().
xcl_cstr(S, O) ->
    E = string_find(S, bytes_byte(0), O),
    case (E < 0) of
        true -> "";
        false -> al_sub(S, O, E)
    end.

%% Section header field reader: (vec type flags addr off size link) of section i.
% -spec xcl_shdr(string(), integer(), integer()) -> any().
xcl_shdr(S, Shoff, I) ->
    H = al_wrap((Shoff + al_wrap((I * 64)))),
    al_vec([
        bytes_u32_at(S, al_wrap((H + 4))),
        bytes_u64_at(S, al_wrap((H + 8))),
        bytes_u64_at(S, al_wrap((H + 16))),
        bytes_u64_at(S, al_wrap((H + 24))),
        bytes_u64_at(S, al_wrap((H + 32))),
        bytes_u32_at(S, al_wrap((H + 40)))
    ]).

%% Index of the first SYMTAB section at or after i, or -1.
% -spec xcl_find_symtab(string(), integer(), integer(), integer()) -> integer().
xcl_find_symtab(S, Shoff, I, N) ->
    case (I >= N) of
        true -> -1;
        false -> case (al_at(xcl_shdr(S, Shoff, I), 0) =:= 2) of
            true -> I;
            false -> xcl_find_symtab(S, Shoff, al_wrap((I + 1)), N)
        end
    end.

%% Verify that virtual range [va, va + sz) maps uniquely into one executable file-backed PT_LOAD at file offset foff
%% with no other PT_LOAD overlapping any 4 KiB loader page intersecting [va, va + sz).
% -spec xcl_ptload_ok(string(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> boolean().
xcl_ptload_ok(S, Phoff, Phent, Phnum, I, Va, Sz, Foff, Hits) ->
    case (I >= Phnum) of
        true -> (Hits =:= 1);
        false ->
            P = al_wrap((Phoff + al_wrap((I * Phent)))),
            Pt = bytes_u32_at(S, P),
            case (not (Pt =:= 1)) of
                true -> xcl_ptload_ok(S, Phoff, Phent, Phnum, al_wrap((I + 1)), Va, Sz, Foff, Hits);
                false ->
                    Pf = bytes_u32_at(S, al_wrap((P + 4))),
                    Po = bytes_u64_at(S, al_wrap((P + 8))),
                    Pv = bytes_u64_at(S, al_wrap((P + 16))),
                    Pfsz = bytes_u64_at(S, al_wrap((P + 32))),
                    Pmsz = bytes_u64_at(S, al_wrap((P + 40))),
                    End = al_wrap((Va + Sz)),
                    Pve = al_wrap((Pv + Pmsz)),
                    Pfe = al_wrap((Po + Pfsz)),
                    VaPg = (Va band -4096),
                    EndPg = (al_wrap((End + 4095)) band -4096),
                    PvPg = (Pv band -4096),
                    PvePg = (al_wrap((Pve + 4095)) band -4096),
                    case ((Po < 0) orelse
                        (Pv < 0) orelse
                        (Pfsz < 0) orelse
                        (Pmsz < 0) orelse
                        (Pfsz > Pmsz) orelse
                        (Pve < Pv) orelse
                        (Pfe < Po) orelse
                        (Pfe > al_len(S)) orelse
                        (Va < 0) orelse
                        (End < Va) orelse
                        (EndPg < VaPg) orelse
                        (PvePg < PvPg)) of
                        true -> nil;
                        false -> case ((EndPg =< PvPg) orelse (VaPg >= PvePg)) of
                            true -> xcl_ptload_ok(S, Phoff, Phent, Phnum, al_wrap((I + 1)), Va, Sz, Foff, Hits);
                            false -> case ((not ((Pf band 1) =:= 0)) andalso
                                (Va >= 0) andalso
                                (End >= Va) andalso
                                (Va >= Pv) andalso
                                (End =< al_wrap((Pv + Pfsz))) andalso
                                (al_wrap((Po + al_wrap((Va - Pv)))) =:= Foff)) of
                                true -> xcl_ptload_ok(S, Phoff, Phent, Phnum, al_wrap((I + 1)), Va, Sz, Foff, al_wrap((Hits + 1)));
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% Collect executable STT_FUNC symbols: map name -> (vec file-offset address size), or 'dup if distinct ranges share a name.
% -spec xcl_syms(string(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), any()) -> any().
xcl_syms(S, Shoff, Shnum, So, Stro, Phoff, Phent, Phnum, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            E = al_wrap((So + al_wrap((I * 24)))),
            Shndx = bytes_u16_at(S, al_wrap((E + 6))),
            Val = bytes_u64_at(S, al_wrap((E + 8))),
            Sz = bytes_u64_at(S, al_wrap((E + 16))),
            Ok = (((al_at(S, al_wrap((E + 4))) band 15) =:= 2) andalso (Shndx > 0) andalso (Shndx < Shnum)),
            Sh = case al_truthy(Ok) of
                true -> xcl_shdr(S, Shoff, Shndx);
                false -> nil
            end,
            Foff = case al_truthy(Ok) of
                true -> al_wrap((al_at(Sh, 3) + al_wrap((Val - al_at(Sh, 2)))));
                false -> 0
            end,
            Good = case al_truthy(Ok) of
                true ->
                    case (not ((al_at(Sh, 1) band 4) =:= 0)) of
                        true ->
                            case (Sz > 0) of
                                true ->
                                    case (Val >= al_at(Sh, 2)) of
                                        true ->
                                            case (al_wrap((Val + Sz)) =< al_wrap((al_at(Sh, 2) + al_at(Sh, 4)))) of
                                                true ->
                                                    case (al_wrap((Foff + Sz)) =< al_len(S)) of
                                                        true ->
                                                            case (Phnum =:= 0) of
                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                _ ->
                                                                    xcl_ptload_ok(S, Phoff, Phent, Phnum, 0, Val, Sz, Foff, 0)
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
            Nm = case al_truthy(Ok) of
                true -> xcl_cstr(S, al_wrap((Stro + bytes_u32_at(S, E))));
                false -> ""
            end,
            Rec = case al_truthy(Good) of
                true -> al_vec([Foff, Val, Sz, Shndx]);
                false -> bad
            end,
            Prev = case al_truthy(Ok) of
                true -> maps:get(Nm, Acc, nil);
                false -> nil
            end,
            NextV = case (not al_truthy(Good)) of
                true -> bad;
                false -> case (Prev =:= bad) of
                    true -> bad;
                    false -> case ((Prev =:= nil orelse Prev =:= []) orelse (Prev =:= Rec)) of
                        true -> Rec;
                        false -> dup
                    end
                end
            end,
            xcl_syms(
                S,
                Shoff,
                Shnum,
                So,
                Stro,
                Phoff,
                Phent,
                Phnum,
                al_wrap((I + 1)),
                N,
                case (al_truthy(Ok) andalso (al_len(Nm) > 0)) of
                    true -> al_put(Acc, Nm, NextV);
                    false -> Acc
                end
            )
    end.

%% Parse an ELF64 little-endian image: (vec arch syms) or an error string.
% -spec xcl_elf(string()) -> any().
xcl_elf(S) ->
    case ((al_len(S) < 64) orelse
        (not (al_sub(S, 0, 4) =:= (bytes_byte(127) ++ "ELF"))) orelse
        (not (al_at(S, 4) =:= 2)) orelse
        (not (al_at(S, 5) =:= 1))) of
        true -> "not an ELF64 little-endian file";
        false ->
            Etype = bytes_u16_at(S, 16),
            Mach = bytes_u16_at(S, 18),
            Phoff = bytes_u64_at(S, 32),
            Phent = bytes_u16_at(S, 54),
            Phnum = bytes_u16_at(S, 56),
            Shoff = bytes_u64_at(S, 40),
            Shnum = bytes_u16_at(S, 60),
            Arch = case (Mach =:= 62) of
                true -> "x86-64";
                false -> case (Mach =:= 183) of
                    true -> "aarch64";
                    false -> nil
                end
            end,
            case (Arch =:= nil orelse Arch =:= []) of
                true -> "unsupported ELF machine (expected x86-64 or AArch64)";
                false -> case ((not (Etype =:= 1)) andalso
                    ((Phnum =:= 0) orelse
                        (Phent < 56) orelse
                        (Phoff < 0) orelse
                        (al_wrap((Phnum * Phent)) > al_wrap((al_len(S) - Phoff))))) of
                    true -> "missing or truncated ELF program headers";
                    false -> case (Shnum =:= 0) of
                        true -> "no section headers and no .symtab (build the binary with -g)";
                        false -> case (al_wrap((Shoff + al_wrap((Shnum * 64)))) > al_len(S)) of
                            true -> "truncated section headers";
                            false -> Si = xcl_find_symtab(S, Shoff, 0, Shnum),
                            case (Si < 0) of
                                true -> "no .symtab (build the binary with -g)";
                                false ->
                                    Sh = xcl_shdr(S, Shoff, Si),
                                    Lk = al_at(Sh, 5),
                                    case ((Lk >= Shnum) orelse (al_wrap((al_at(Sh, 3) + al_at(Sh, 4))) > al_len(S))) of
                                        true -> "corrupt .symtab";
                                        false ->
                                            al_vec([
                                                Arch,
                                                xcl_syms(
                                                    S,
                                                    Shoff,
                                                    Shnum,
                                                    al_at(Sh, 3),
                                                    al_at(xcl_shdr(S, Shoff, Lk), 3),
                                                    Phoff,
                                                    Phent,
                                                    case (Etype =:= 1) of
                                                        true -> 0;
                                                        false -> Phnum
                                                    end,
                                                    0,
                                                    al_wrap(al_div(al_at(Sh, 4), 24)),
                                                    #{}
                                                ),
                                                xcl_elf_text_relas(S, Shoff, Shnum, Etype)
                                            ])
                                    end
                            end
                        end
                    end
                end
            end
    end.

%% Print one leaf verdict line (and its errors); returns ok-p.
% !caps: !io
% -spec xcl_report(string(), string(), any(), integer()) -> boolean().
xcl_report(Arch, Sym, R, Size) ->
    case al_truthy(al_at(R, 0)) of
        true -> print(("CT-LEAF PASS " ++ Arch ++ " " ++ Sym ++ ": " ++ al_str(al_at(R, 2)) ++ " insns, " ++ al_str(Size) ++ " B, " ++ al_str(al_at(R, 3)) ++ " verdict branch(es)"));
        false ->
            print(("CT-LEAF FAIL " ++ Arch ++ " " ++ Sym ++ ": " ++ al_str(xav_list_len(al_at(R, 1))) ++ " violation(s)")),
            xcl_print_all(al_at(R, 1))
    end,
    al_at(R, 0).

%% Audit each name of names found in syms; missing names fail when required.
% !caps: !io
% -spec xcl_run_syms(string(), string(), any(), any(), any(), any(), boolean(), boolean(), integer()) -> {boolean(), integer()}.
xcl_run_syms(S, Arch, Syms, Asym, Relas, Names, Req, Ok, Cnt) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Ok, Cnt);
        false ->
            Nm = al_car(Names),
            E = maps:get(al_car(Names), Syms, nil),
            case (E =:= nil orelse E =:= []) of
                true -> case al_truthy(Req) of
                    true ->
                        print(("CT-LEAF FAIL " ++ Arch ++ " " ++ Nm ++ ": symbol not found")),
                        xcl_run_syms(S, Arch, Syms, Asym, Relas, al_cdr(Names), Req, nil, Cnt);
                    false -> xcl_run_syms(S, Arch, Syms, Asym, Relas, al_cdr(Names), Req, Ok, Cnt)
                end;
                false -> case (E =:= dup) of
                    true -> print(("CT-LEAF FAIL " ++ Arch ++ " " ++ Nm ++ ": duplicate executable symbol definitions")),
                    xcl_run_syms(S, Arch, Syms, Asym, Relas, al_cdr(Names), Req, nil, al_wrap((Cnt + 1)));
                    false -> case (E =:= bad) of
                        true -> print(("CT-LEAF FAIL " ++ Arch ++ " " ++ Nm ++ ": symbol failed executable PT_LOAD/section validation")),
                        xcl_run_syms(S, Arch, Syms, Asym, Relas, al_cdr(Names), Req, nil, al_wrap((Cnt + 1)));
                        false -> Pol = begin
                            P = xcl_policy(Arch, Nm),
                            case (P =:= nil orelse P =:= []) of
                                true -> al_vec([2, 0]);
                                false -> P
                            end
                        end,
                        R = xcl_audit_ex(S, al_at(E, 0), al_at(E, 2), al_at(E, 1), Arch, Nm, Pol, Asym, Relas),
                        xcl_run_syms(
                            S,
                            Arch,
                            Syms,
                            Asym,
                            Relas,
                            al_cdr(Names),
                            Req,
                            case al_truthy(xcl_report(Arch, Nm, R, al_at(E, 2))) of true -> Ok; false -> nil end,
                            al_wrap((Cnt + 1))
                        )
                    end
                end
            end
    end.

%% --ct-leaf <elf>: audit every known leaf present (and every --leaf name, which must be present). True on success.
% !caps: (!io !fs-ro !try)
% -spec xcl_run_elf(string(), any()) -> boolean().
xcl_run_elf(Path, Want) ->
    Rf = al_try(fun() -> read_file(Path) end),
    case (not ((is_tuple(Rf) andalso element(1, Rf) =:= al_vec) andalso (al_at(Rf, 0) =:= ok))) of
        true ->
            print(
                ("CT-LEAF FAIL " ++ Path ++ ": read error: " ++ al_str(case (is_tuple(Rf) andalso element(1, Rf) =:= al_vec) of
                    true -> al_at(Rf, 1);
                    false -> Rf
                end))
            ),
            nil;
        false ->
            S = al_at(Rf, 1),
            Pe = xcl_elf(S),
            case is_list(Pe) of
                true ->
                    print(("CT-LEAF FAIL " ++ Path ++ ": " ++ Pe)),
                    nil;
                false ->
                    Arch = al_at(Pe, 0),
                    Syms = al_at(Pe, 1),
                    Relas = al_at(Pe, 2),
                    WantSh = case ((is_tuple(Relas) andalso element(1, Relas) =:= al_vec) andalso (al_at(Relas, 0) =:= 1)) of
                        true -> al_at(Relas, 1);
                        false -> -1
                    end,
                    Asym = xcl_addr_sym_map_sec(Syms, WantSh),
                    R = case (Want =:= nil orelse Want =:= []) of
                        true -> xcl_run_syms(S, Arch, Syms, Asym, Relas, xcl_known_leaves(Arch), nil, true, 0);
                        false -> xcl_run_syms(S, Arch, Syms, Asym, Relas, Want, true, true, 0)
                    end,
                    print(
                        ("CT-LEAF SUMMARY " ++ Arch ++ " " ++ Path ++ ": " ++ al_str(al_cdr(R)) ++ " leaves audited, " ++ case al_truthy(al_car(R)) of
                            true -> "all pass";
                            false -> "FAIL"
                        end)
                    ),
                    case al_truthy(al_car(R)) of true -> (al_cdr(R) > 0); false -> nil end
            end
    end.

%% --ct-leaf-hex <hex>: audit a raw instruction stream for arch under the policy of leaf name nm (default: pointer
%% arguments, no verdict branches). True on success.
% !caps: !io
% -spec xcl_run_hex(string(), string(), any()) -> boolean().
xcl_run_hex(Hex, Arch, Nm) ->
    Code = xcl_unhex(Hex, 0, nil),
    case ((Code =:= nil orelse Code =:= []) orelse (al_len(Code) =:= 0)) of
        true ->
            print("CT-LEAF FAIL hex: malformed or empty hex stream"),
            nil;
        false ->
            Name = case (Nm =:= nil orelse Nm =:= []) of
                true -> "hex";
                false -> Nm
            end,
            Pol = begin
                P = case (Nm =:= nil orelse Nm =:= []) of
                    true -> nil;
                    false -> xcl_policy(Arch, Nm)
                end,
                case (P =:= nil orelse P =:= []) of
                    true -> al_vec([2, 0]);
                    false -> P
                end
            end,
            xcl_report(Arch, Name, xcl_audit(Code, 0, al_len(Code), 4194304, Arch, Name, Pol), al_len(Code))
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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

