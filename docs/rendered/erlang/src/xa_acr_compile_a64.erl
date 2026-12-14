% [Alien pure view (erlang) | 70 fns, 0 structs | 14 effectful]
-module(alien_mod).
-export([xa_acr_a64_manifest_for/2, xa_acr_a64_manifest/1, xa_acr_verify_post_ra_cfg_a64_opts/3, xa_acr_verify_post_ra_cfg_a64/2, xa_acr_a64_par_compile_user_chunk/1, xa_acr_compile_user_forms_a64/6, xa_acr_compile_a64_elf_packed/1, xa_acr_compile_a64_elf_o2_packed/1, xa_acr_compile_a64_elf_coop_packed/1, xa_acr_compile_a64_elf_opts/7, xa_acr_lib_shutdown_gate_a64/3, xa_acr_a64_check_obj_target/1, xa_acr_compile_a64_obj_td/7, xa_acr_compile_a64_obj_td_fpc/8, xa_acr_compile_a64_obj_cli/0, xa_acr_selftest_a64/0]).

%% Compare AArch64 labels in place, as on x86-64.
% local
xa_acr_a64_starts_with_p(S, Pfx) ->
    case is_list(S) of true -> string_eq_at(S, 0, Pfx); false -> nil end.

%% Verify lowered SSA argument types match the exact expected native ABI parameter types.
% local
xa_acr_a64_asm_args_match(Args, Types, Table) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> (Types =:= nil orelse Types =:= []);
        false -> case (Types =:= nil orelse Types =:= []) of
            true -> nil;
            false -> case (xa_air_v_op_type(al_car(Args), Table) =:= al_car(Types)) of
                true -> xa_acr_a64_asm_args_match(al_cdr(Args), al_cdr(Types), Table);
                false -> nil
            end
        end
    end.

%% Check a lowered call or tailcall against the indexed handwritten ASM root signature map.
% local
xa_acr_a64_asm_sig_ok(Args, Rets, Table, RootsM) ->
    Root = xa_sb_get_val(xa_air_v_callee_name(Args), RootsM),
    case (Root =:= nil orelse Root =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_nth(2, Root) =:= Rets) of
                true ->
                    xa_acr_a64_asm_args_match(al_cdr(Args), al_nth(1, Root), Table);
                false -> nil
            end
    end.

%% Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
% local
xa_acr_a64_check_asm_insts(Is, I, N, Table, RootsM) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = xa_air_v_inst_at(Is, I),
            Op = xa_air_inst_op(Ins),
            case (al_truthy(xa_air_v_any_call_op_p(Op)) andalso
                (not al_truthy(xa_acr_a64_asm_sig_ok(
                    xa_air_inst_args(Ins),
                    xa_acr_param_types(xa_air_inst_dsts(Ins), nil),
                    Table,
                    RootsM
                )))) of
                true -> error(("acr-compile-a64: ASM call signature mismatch: " ++ xa_air_v_callee_name(xa_air_inst_args(Ins))));
                false -> xa_acr_a64_check_asm_insts(Is, al_wrap((I + 1)), N, Table, RootsM)
            end
    end.

%% Walk all blocks and tailcall terminators of one AIR-L function to verify ASM root signatures.
% local
xa_acr_a64_check_asm_blocks(Bs, I, N, Table, Rets, RootsM) ->
    case (I >= N) of
        true -> true;
        false ->
            B = xa_air_v_blk_at(Bs, I),
            Is = xa_air_blk_insts(B),
            Term = xa_air_blk_term(B),
            Op = xa_air_term_op(Term),
            xa_acr_a64_check_asm_insts(Is, 0, xa_air_v_ninsts(Is), Table, RootsM),
            case (((Op =:= "tailcall.rt") orelse (Op =:= "tailcall") orelse (Op =:= "tailcall.u")) andalso
                (not al_truthy(xa_acr_a64_asm_sig_ok(xa_air_term_args(Term), Rets, Table, RootsM)))) of
                true -> error(("acr-compile-a64: ASM tailcall signature mismatch: " ++ xa_air_v_callee_name(xa_air_term_args(Term))));
                false -> xa_acr_a64_check_asm_blocks(Bs, al_wrap((I + 1)), N, Table, Rets, RootsM)
            end
    end.

%% Walk every lowered optional runtime routine against the indexed handwritten ASM root map.
% local
xa_acr_a64_check_asm_calls_m(Fs, RootsM) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false ->
            F = al_car(Fs),
            Bs = xa_air_fn_blocks(F),
            xa_acr_a64_check_asm_blocks(
                Bs,
                0,
                xa_air_v_nblks(Bs),
                xa_air_fn_valtbl(F),
                xa_air_fn_rets(F),
                RootsM
            ),
            xa_acr_a64_check_asm_calls_m(al_cdr(Fs), RootsM)
    end.

%% Check every lowered optional runtime routine against declared handwritten ASM root signatures.
% local
xa_acr_a64_check_asm_calls(Fs, Roots) ->
    xa_acr_a64_check_asm_calls_m(Fs, xa_acr_index_asm_roots(Roots, #{})).

%% Scan an AArch64 IR instruction list for all (lbl name) definitions, failing closed on duplicates
%% and returning normalized label-only placeholders ((label name) ...) for xa-acr-validate-manifest.
% local
xa_acr_a64_scan_asm_lbls(Insts, Seen, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> xa_acr_ok(lists:reverse(Acc));
        false ->
            Ins = al_car(Insts),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case (Op =:= lbl) of
                true ->
                    Nm = al_nth(1, Ins),
                    case (not is_list(Nm)) of
                        true -> xa_acr_err("acr-compile-a64: non-string label in AArch64 ASM IR");
                        false -> case (not al_null(xa_sb_get(Nm, Seen))) of
                            true -> xa_acr_err(("acr-compile-a64: duplicate AArch64 ASM label: " ++ Nm));
                            false -> xa_acr_a64_scan_asm_lbls(al_cdr(Insts), xa_sb_put(Nm, true, Seen), al_cons([0, Nm], Acc))
                        end
                    end;
                false -> xa_acr_a64_scan_asm_lbls(al_cdr(Insts), Seen, Acc)
            end
    end.

%% Rewrite Linux svc 0 traps/stubs in xa-acr-a64-switch-runtime-ir to public libSystem calls for Apple targets (zero svc).
% local
xa_acr_a64_strip_svc_apple(Ir, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Ir) =:= [lbl, "rt_acr_madvise"]) of
            true -> xa_acr_a64_strip_svc_apple(
                xa_acr_a64_skip_to_ret(al_cdr(Ir)),
                xa_rev_prepend(
                    [
                        [lbl, "rt_acr_madvise"],
                        ['stp-pre', 29, 30, 31, -2],
                        ['mov-rr', 29, 31],
                        [movz, 2, 5, 0],
                        [bl, "madvise"],
                        [sbfm, 0, 0, 0, 31],
                        ['ldp-post', 29, 30, 31, 2],
                        [ret]
                    ],
                    Acc
                )
            );
            false -> case (al_car(Ir) =:= [lbl, "rt_acr_sys_mremap"]) of
                true -> xa_acr_a64_strip_svc_apple(
                    xa_acr_a64_skip_to_ret(al_cdr(Ir)),
                    [[ret] | [[movn, 0, 21, 0] | al_cons([lbl, "rt_acr_sys_mremap"], Acc)]]
                );
                false -> case ((al_car(Ir) =:= [movz, 8, 94, 0]) andalso
                    al_pairp(al_cdr(Ir)) andalso
                    (al_car(al_cdr(Ir)) =:= [svc, 0])) of
                    true -> xa_acr_a64_strip_svc_apple(al_cdr(al_cdr(Ir)), al_cons([bl, "_exit"], Acc));
                    false -> xa_acr_a64_strip_svc_apple(al_cdr(Ir), al_cons(al_car(Ir), Acc))
                end
            end
        end
    end.

%% Skip instructions up to and including the next (ret) instruction.
% local
xa_acr_a64_skip_to_ret(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_car(Ir) =:= [ret]) of
            true -> al_cdr(Ir);
            false -> xa_acr_a64_skip_to_ret(al_cdr(Ir))
        end
    end.

%% Drop every `msr TPIDR_EL0` from AArch64 ACR ASM IR for Android: Bionic owns TPIDR_EL0 (its TLS, errno and
%% pthread_self), and the green-context switch only needs x28 to name the incoming TC.
% local
xa_acr_a64_strip_tpidr(Ir, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Ir)) andalso (al_car(al_car(Ir)) =:= 'msr-tpidr')) of
            true -> xa_acr_a64_strip_tpidr(al_cdr(Ir), Acc);
            false -> xa_acr_a64_strip_tpidr(al_cdr(Ir), al_cons(al_car(Ir), Acc))
        end
    end.

%% Build the combined AArch64 ACR runtime + dirty-I/O + optional Linux epoll reactor handwritten ASM IR.
%% Emits the raw Linux svc reactor stubs ONLY when td is nil or a Linux-kernel target (zero svc on Apple); Android keeps
%% the Linux epoll stubs (io_uring / epoll_pwait2 stubbed to -ENOSYS) but never writes TPIDR_EL0.
% local
xa_acr_a64_full_asm_ir_for(Td) ->
    case ((not (Td =:= nil orelse Td =:= [])) andalso al_truthy(xa_tgt_android_p(Td))) of
        true -> xa_acr_a64_strip_tpidr(
            xa_append_fast(xa_acr_a64_switch_runtime_ir(), xa_acr_reactor_a64_asm_ir_android()),
            nil
        );
        false -> case ((Td =:= nil orelse Td =:= []) orelse al_truthy(xa_tgt_linux_kernel_p(Td))) of
            true -> xa_append_fast(xa_acr_a64_switch_runtime_ir(), xa_acr_reactor_a64_asm_ir());
            false -> xa_acr_a64_strip_svc_apple(xa_acr_a64_switch_runtime_ir(), nil)
        end
    end.

%% Build the default Linux AArch64 ACR handwritten ASM IR (context switch + Linux epoll svc stubs).
% local
xa_acr_a64_full_asm_ir() ->
    xa_acr_a64_full_asm_ir_for(nil).

%% Build the validated AArch64 ACR runtime + dirty-I/O + reactor manifest for target descriptor td (nil = Linux).
xa_acr_a64_manifest_for(A64AsmIr, Td) ->
    Chk = xa_be_a64_check_ir_opts(A64AsmIr, nil, 0, true),
    case al_null(al_car(Chk)) of
        true -> error(("acr-compile-a64: AArch64 ASM IR check failed: " ++ xa_be_a64_join_errs(al_cdr(Chk))));
        false ->
            Lsr = xa_acr_a64_scan_asm_lbls(A64AsmIr, #{}, nil),
            case (not al_truthy(xa_acr_ok_p(Lsr))) of
                true -> error(al_cdr(Lsr));
                false ->
                    LinuxK = case (Td =:= nil orelse Td =:= []) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_tgt_linux_kernel_p(Td)
                    end,
                    AsmRoots = case al_truthy(LinuxK) of
                        true -> xa_append_fast(xa_acr_rt_asm_roots(), xa_acr_reactor_asm_roots(nil));
                        false -> xa_acr_rt_asm_roots()
                    end,
                    xa_acr_mk_manifest(
                        "xa_acr_runtime_dio_reactor_par_a64",
                        xa_append_fast(
                            xa_acr_rt_forms(),
                            xa_append_fast(
                                xa_acr_dio_forms(),
                                xa_append_fast(
                                    xa_acr_reactor_forms(),
                                    xa_append_fast(
                                        xa_acr_reactor_apple_forms_for(Td),
                                        xa_append_fast(xa_acr_par_forms(), xa_acr_lib_forms())
                                    )
                                )
                            )
                        ),
                        xa_append_fast(
                            xa_acr_rt_expected_sigs(),
                            xa_append_fast(
                                xa_acr_dio_expected_sigs(),
                                xa_append_fast(
                                    xa_acr_reactor_expected_sigs(),
                                    xa_append_fast(
                                        xa_acr_reactor_apple_sigs_for(Td),
                                        xa_append_fast(xa_acr_par_expected_sigs(), xa_acr_lib_expected_sigs())
                                    )
                                )
                            )
                        ),
                        nil,
                        al_cdr(Lsr),
                        AsmRoots,
                        xa_append_fast(
                            xa_acr_rt_data_ir(),
                            xa_append_fast(
                                xa_acr_dio_data_ir(),
                                xa_append_fast(
                                    xa_acr_reactor_data_ir(),
                                    xa_append_fast(xa_acr_par_data_ir(), xa_acr_uring_data_ir())
                                )
                            )
                        ),
                        xa_append_fast(
                            xa_acr_rt_data_labels(),
                            xa_append_fast(
                                xa_acr_dio_data_labels(),
                                xa_append_fast(
                                    xa_acr_reactor_data_labels(),
                                    xa_append_fast(xa_acr_par_data_labels(), xa_acr_uring_data_labels())
                                )
                            )
                        ),
                        xa_append_fast(
                            xa_acr_rt_reloc_targets(),
                            xa_append_fast(
                                xa_acr_dio_reloc_targets(),
                                xa_append_fast(xa_acr_reactor_reloc_targets(), xa_acr_par_reloc_targets())
                            )
                        )
                    )
            end
    end.

%% Build the validated AArch64 ACR runtime + dirty-I/O + epoll reactor manifest record for Linux AArch64.
xa_acr_a64_manifest(A64AsmIr) ->
    xa_acr_a64_manifest_for(A64AsmIr, nil).

%% Return t iff external target label lbl is a known noreturn error trap or unwind/guard exit.
% local
xa_acr_a64_known_trap_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case (not (Lbl =:= "rt_err_i64_msg")) of
                true ->
                    case xa_acr_a64_starts_with_p(Lbl, "rt_err_") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xa_acr_a64_starts_with_p(Lbl, "rt_prim_oob") of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case xa_acr_a64_starts_with_p(Lbl, "rt_tail_guard") of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            ((Lbl =:= "rt_div_zero") orelse
                                                (Lbl =:= "rt_fatal_str") orelse
                                                (Lbl =:= "rt_gc_oom") orelse
                                                (Lbl =:= "rt_sb_stack_err") orelse
                                                (Lbl =:= "rt_sb_cap_err") orelse
                                                (Lbl =:= "rt_sandbox_fuel_err") orelse
                                                (Lbl =:= "rt_b_error") orelse
                                                (Lbl =:= "rt_unwind_return"))
                                    end
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Update jump-table register tracking state across one non-terminating AArch64 instruction,
%% matching xa-be-a64-emit-switch-jtbl (`adr-lbl r xjtbl_*` -> `ldr-rx r r idx 1` -> `br r`).
% local
xa_acr_a64_step_jtbl(Op, Ins, Jst) ->
    case (Op =:= 'adr-lbl') of
        true -> Rd = al_nth(1, Ins),
        Lbl = al_nth(2, Ins),
        case (is_list(Lbl) andalso al_truthy(xa_acr_a64_starts_with_p(Lbl, "xjtbl_"))) of
            true -> [base, Rd, Lbl];
            false -> nil
        end;
        false -> case (Op =:= 'ldr-rx') of
            true -> Rd_1 = al_nth(1, Ins),
            Rn = al_nth(2, Ins),
            case ((is_list(Jst) andalso Jst =/= []) andalso
                (al_nth(0, Jst) =:= base) andalso
                (Rn =:= al_nth(1, Jst))) of
                true -> [loaded, Rd_1, al_nth(2, Jst)];
                false -> nil
            end;
            false -> nil
        end
    end.

%% Construct a raw AArch64 machine basic block record:
%% (list bid icnt poll-p tkind targ fall-p lbls-rev).
% local
xa_acr_a64_mk_raw(Bid, Icnt, PollP, Tkind, Targ, FallP, LblsRev) ->
    [Bid, Icnt, PollP, Tkind, Targ, FallP, LblsRev].

%% Record any address-taken label operand from one non-terminating AArch64 instruction into refs.
% local
xa_acr_a64_add_addr_ref(Op, Ins, Refs) ->
    case ((Op =:= 'adr-lbl') orelse (Op =:= 'adr-lbl-add') orelse (Op =:= 'adr-ldr-x')) of
        true -> xa_sb_put(al_nth(2, Ins), true, Refs);
        false -> case (Op =:= 'adr-str-x') of
            true -> xa_sb_put(al_nth(3, Ins), true, Refs);
            false -> case ((Op =:= 'u64-lbl') orelse (Op =:= addr)) of
                true -> xa_sb_put(al_nth(1, Ins), true, Refs);
                false -> Refs
            end
        end
    end.

%% Pre-scan AArch64 IR for exact cold poll stubs: (lbl .L...) (bl "rt_acr_poll_slow") (b|b-far resume-lbl).
%% Duplicate or malformed label definitions are marked 'bad so no spoofed stub can ever validate a poll site.
% local
xa_acr_a64_scan_cold_stubs(Xs, Cm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Cm;
        false ->
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            case ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= lbl) andalso al_pairp(al_cdr(Ins))) of
                true ->
                    Lbl = al_nth(1, Ins),
                    case al_truthy(xa_sb_has_p(Lbl, Cm)) of
                        true -> xa_acr_a64_scan_cold_stubs(Rest, xa_sb_put(Lbl, bad, Cm));
                        false -> case (is_list(Lbl) andalso
                            al_truthy(xa_acr_a64_starts_with_p(Lbl, ".L")) andalso
                            (is_list(Rest) andalso Rest =/= []) andalso
                            al_pairp(al_cdr(Rest)) andalso
                            (al_car(Rest) =:= [bl, "rt_acr_poll_slow"]) andalso
                            al_pairp(al_car(al_cdr(Rest))) andalso
                            ((al_car(al_car(al_cdr(Rest))) =:= b) orelse (al_car(al_car(al_cdr(Rest))) =:= 'b-far')) andalso
                            al_pairp(al_cdr(al_car(al_cdr(Rest)))) andalso
                            al_truthy(xa_acr_a64_local_lbl_p(al_nth(1, al_car(al_cdr(Rest)))))) of
                            true -> xa_acr_a64_scan_cold_stubs(Rest, xa_sb_put(Lbl, al_cons(ok, al_nth(1, al_car(al_cdr(Rest)))), Cm));
                            false -> xa_acr_a64_scan_cold_stubs(Rest, xa_sb_put(Lbl, bad, Cm))
                        end
                    end;
                false -> xa_acr_a64_scan_cold_stubs(Rest, Cm)
            end
    end.

%% Collect address-taken AArch64 label refs in one pre-pass so cold poll stubs cannot be address-taken.
% local
xa_acr_a64_scan_addr_refs(Xs, Refs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Refs;
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            xa_acr_a64_scan_addr_refs(
                al_cdr(Xs),
                case (Op =:= bl) of
                    true -> xa_sb_put(al_nth(1, Ins), true, Refs);
                    false -> xa_acr_a64_add_addr_ref(Op, Ins, Refs)
                end
            )
    end.

%% Match an exact verified AArch64 inline poll sequence starting at ins/rest:
%% (add-i12 16 28 30) (ldr-x 17 16 0) (subs-i 17 17 1) (str-x 17 16 0) (bcond|bcond-far "le" cold) (lbl resume)
%% where cold is not address-taken and resolves in cold-map to (ok . resume). Returns (cons resume tail) or nil.
% local
xa_acr_a64_match_inline_poll(Ins, Rest, ColdMap, AddrRefs) ->
    case ((Ins =:= ['add-i12', 16, 28, 30]) andalso
        (is_list(Rest) andalso Rest =/= []) andalso
        (al_car(Rest) =:= ['ldr-x', 17, 16, 0])) of
        true ->
            R1 = al_cdr(Rest),
            case ((is_list(R1) andalso R1 =/= []) andalso
                (al_car(R1) =:= ['subs-i', 17, 17, 1]) andalso
                al_pairp(al_cdr(R1)) andalso
                (al_car(al_cdr(R1)) =:= ['str-x', 17, 16, 0])) of
                true ->
                    R2 = al_cdr(al_cdr(R1)),
                    case ((is_list(R2) andalso R2 =/= []) andalso al_pairp(al_cdr(R2))) of
                        true ->
                            Bi = al_car(R2),
                            Li = al_car(al_cdr(R2)),
                            case ((is_list(Bi) andalso Bi =/= []) andalso
                                ((al_car(Bi) =:= bcond) orelse (al_car(Bi) =:= 'bcond-far')) andalso
                                al_pairp(al_cdr(Bi)) andalso
                                (al_nth(1, Bi) =:= "le") andalso
                                al_pairp(al_cdr(al_cdr(Bi))) andalso
                                (is_list(Li) andalso Li =/= []) andalso
                                (al_car(Li) =:= lbl) andalso
                                al_pairp(al_cdr(Li))) of
                                true ->
                                    ColdLbl = al_nth(2, Bi),
                                    ResLbl = al_nth(1, Li),
                                    St = xa_sb_get_val(ColdLbl, ColdMap),
                                    case ((not al_truthy(xa_sb_has_p(ColdLbl, AddrRefs))) andalso
                                        (is_list(St) andalso St =/= []) andalso
                                        (al_car(St) =:= ok) andalso
                                        (al_cdr(St) =:= ResLbl)) of
                                        true -> al_cons(ResLbl, al_cdr(al_cdr(R2)));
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

%% Partition compiled AArch64 IR into machine basic blocks while simultaneously collecting address-taken
%% label refs in one pass, splitting immediately after every `(bl "rt_acr_poll")` or verified inline poll.
% local
xa_acr_a64_cfg_split(Xs, Bid, Icnt, Jst, LblsRev, LblMap, RawAcc, Refs, ColdMap, AddrRefs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case ((Icnt > 0) orelse (not (LblsRev =:= nil orelse LblsRev =:= []))) of
                true ->
                    [
                        lists:reverse(al_cons(xa_acr_a64_mk_raw(Bid, Icnt, nil, none, nil, nil, LblsRev), RawAcc)),
                        LblMap,
                        Refs
                    ];
                false -> [lists:reverse(RawAcc), LblMap, Refs]
            end;
        false ->
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            InHit = case (Op =:= 'add-i12') of
                true -> xa_acr_a64_match_inline_poll(Ins, Rest, ColdMap, AddrRefs);
                false -> nil
            end,
            case (not (InHit =:= nil orelse InHit =:= [])) of
                true -> Blk = xa_acr_a64_mk_raw(Bid, al_wrap((Icnt + 5)), true, poll, nil, nil, LblsRev),
                Nbid = al_wrap((Bid + 1)),
                ResLbl = al_car(InHit),
                xa_acr_a64_cfg_split(
                    al_cdr(InHit),
                    Nbid,
                    0,
                    nil,
                    [ResLbl],
                    xa_sb_put(ResLbl, Nbid, LblMap),
                    al_cons(Blk, RawAcc),
                    Refs,
                    ColdMap,
                    AddrRefs
                );
                false -> case (Op =:= lbl) of
                    true -> Lbl = al_nth(1, Ins),
                    case (Icnt > 0) of
                        true ->
                            Blk_1 = xa_acr_a64_mk_raw(Bid, Icnt, nil, fall, nil, true, LblsRev),
                            Nbid_1 = al_wrap((Bid + 1)),
                            xa_acr_a64_cfg_split(
                                Rest,
                                Nbid_1,
                                0,
                                nil,
                                [Lbl],
                                xa_sb_put(Lbl, Nbid_1, LblMap),
                                al_cons(Blk_1, RawAcc),
                                Refs,
                                ColdMap,
                                AddrRefs
                            );
                        false ->
                            xa_acr_a64_cfg_split(
                                Rest,
                                Bid,
                                0,
                                nil,
                                al_cons(Lbl, LblsRev),
                                xa_sb_put(Lbl, Bid, LblMap),
                                RawAcc,
                                Refs,
                                ColdMap,
                                AddrRefs
                            )
                    end;
                    false -> case (Op =:= bl) of
                        true -> Tgt = al_nth(1, Ins),
                        Nic = al_wrap((Icnt + 1)),
                        Refs1 = xa_sb_put(al_nth(1, Ins), true, Refs),
                        case (Tgt =:= "rt_acr_poll") of
                            true -> Blk_2 = xa_acr_a64_mk_raw(Bid, Nic, true, poll, nil, nil, LblsRev),
                            xa_acr_a64_cfg_split(
                                Rest,
                                al_wrap((Bid + 1)),
                                0,
                                nil,
                                nil,
                                LblMap,
                                al_cons(Blk_2, RawAcc),
                                Refs1,
                                ColdMap,
                                AddrRefs
                            );
                            false -> case al_truthy(xa_acr_a64_known_trap_p(Tgt)) of
                                true -> HasBrk = ((is_list(Rest) andalso Rest =/= []) andalso
                                    al_pairp(al_car(Rest)) andalso
                                    (al_car(al_car(Rest)) =:= brk)),
                                Rest1 = case al_truthy(HasBrk) of
                                    true -> al_cdr(Rest);
                                    false -> Rest
                                end,
                                Nic1 = case al_truthy(HasBrk) of
                                    true -> al_wrap((Nic + 1));
                                    false -> Nic
                                end,
                                Blk_3 = xa_acr_a64_mk_raw(Bid, Nic1, nil, trap, Tgt, nil, LblsRev),
                                xa_acr_a64_cfg_split(
                                    Rest1,
                                    al_wrap((Bid + 1)),
                                    0,
                                    nil,
                                    nil,
                                    LblMap,
                                    al_cons(Blk_3, RawAcc),
                                    Refs1,
                                    ColdMap,
                                    AddrRefs
                                );
                                false -> xa_acr_a64_cfg_split(Rest, Bid, Nic, nil, LblsRev, LblMap, RawAcc, Refs1, ColdMap, AddrRefs)
                            end
                        end;
                        false -> case ((Op =:= bcond) orelse
                            (Op =:= 'bcond-far') orelse
                            (Op =:= cbz) orelse
                            (Op =:= cbnz) orelse
                            (Op =:= 'cbz-far') orelse
                            (Op =:= 'cbnz-far')) of
                            true -> Blk_4 = xa_acr_a64_mk_raw(Bid, al_wrap((Icnt + 1)), nil, jcc, al_nth(2, Ins), true, LblsRev),
                            xa_acr_a64_cfg_split(
                                Rest,
                                al_wrap((Bid + 1)),
                                0,
                                nil,
                                nil,
                                LblMap,
                                al_cons(Blk_4, RawAcc),
                                Refs,
                                ColdMap,
                                AddrRefs
                            );
                            false -> case ((Op =:= tbz) orelse (Op =:= tbnz) orelse (Op =:= 'tbz-far') orelse (Op =:= 'tbnz-far')) of
                                true -> Blk_5 = xa_acr_a64_mk_raw(Bid, al_wrap((Icnt + 1)), nil, jcc, al_nth(3, Ins), true, LblsRev),
                                xa_acr_a64_cfg_split(
                                    Rest,
                                    al_wrap((Bid + 1)),
                                    0,
                                    nil,
                                    nil,
                                    LblMap,
                                    al_cons(Blk_5, RawAcc),
                                    Refs,
                                    ColdMap,
                                    AddrRefs
                                );
                                false -> case ((Op =:= b) orelse (Op =:= 'b-far')) of
                                    true -> Blk_6 = xa_acr_a64_mk_raw(Bid, al_wrap((Icnt + 1)), nil, jmp, al_nth(1, Ins), nil, LblsRev),
                                    xa_acr_a64_cfg_split(
                                        Rest,
                                        al_wrap((Bid + 1)),
                                        0,
                                        nil,
                                        nil,
                                        LblMap,
                                        al_cons(Blk_6, RawAcc),
                                        Refs,
                                        ColdMap,
                                        AddrRefs
                                    );
                                    false -> case (Op =:= ret) of
                                        true -> Blk_7 = xa_acr_a64_mk_raw(Bid, al_wrap((Icnt + 1)), nil, ret, nil, nil, LblsRev),
                                        xa_acr_a64_cfg_split(
                                            Rest,
                                            al_wrap((Bid + 1)),
                                            0,
                                            nil,
                                            nil,
                                            LblMap,
                                            al_cons(Blk_7, RawAcc),
                                            Refs,
                                            ColdMap,
                                            AddrRefs
                                        );
                                        false -> case (Op =:= brk) of
                                            true -> Blk_8 = xa_acr_a64_mk_raw(Bid, al_wrap((Icnt + 1)), nil, trap, "brk", nil, LblsRev),
                                            xa_acr_a64_cfg_split(
                                                Rest,
                                                al_wrap((Bid + 1)),
                                                0,
                                                nil,
                                                nil,
                                                LblMap,
                                                al_cons(Blk_8, RawAcc),
                                                Refs,
                                                ColdMap,
                                                AddrRefs
                                            );
                                            false -> case (Op =:= br) of
                                                true -> R = al_nth(1, Ins),
                                                IsJtbl = ((is_list(Jst) andalso Jst =/= []) andalso
                                                    (al_nth(0, Jst) =:= loaded) andalso
                                                    (al_nth(1, Jst) =:= R)),
                                                Blk_9 = xa_acr_a64_mk_raw(
                                                    Bid,
                                                    al_wrap((Icnt + 1)),
                                                    nil,
                                                    case al_truthy(IsJtbl) of
                                                        true -> jtbl;
                                                        false -> 'br-ind'
                                                    end,
                                                    case al_truthy(IsJtbl) of
                                                        true -> al_nth(2, Jst);
                                                        false -> R
                                                    end,
                                                    nil,
                                                    LblsRev
                                                ),
                                                xa_acr_a64_cfg_split(
                                                    Rest,
                                                    al_wrap((Bid + 1)),
                                                    0,
                                                    nil,
                                                    nil,
                                                    LblMap,
                                                    al_cons(Blk_9, RawAcc),
                                                    Refs,
                                                    ColdMap,
                                                    AddrRefs
                                                );
                                                false -> xa_acr_a64_cfg_split(
                                                    Rest,
                                                    Bid,
                                                    al_wrap((Icnt + 1)),
                                                    xa_acr_a64_step_jtbl(Op, Ins, Jst),
                                                    LblsRev,
                                                    LblMap,
                                                    RawAcc,
                                                    xa_acr_a64_add_addr_ref(Op, Ins, Refs),
                                                    ColdMap,
                                                    AddrRefs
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

%% True iff any label in lbls starts with prefix pfx.
% local
xa_acr_a64_lbls_has_pfx_p(Lbls, Pfx) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> nil;
        false -> case al_truthy(xa_acr_a64_starts_with_p(al_car(Lbls), Pfx)) of
            true -> true;
            false -> xa_acr_a64_lbls_has_pfx_p(al_cdr(Lbls), Pfx)
        end
    end.

%% Fallback scanner for jump-table trampoline blocks (xjta_* .. xjtd_*) immediately after a br block.
% local
xa_acr_a64_scan_local_jtbl(RawVec, I, Nb, Acc) ->
    case (I >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Lbls = al_nth(6, al_at(RawVec, I)),
            case al_truthy(xa_acr_a64_lbls_has_pfx_p(Lbls, "xjta_")) of
                true -> xa_acr_a64_scan_local_jtbl(RawVec, al_wrap((I + 1)), Nb, al_cons(I, Acc));
                false -> case al_truthy(xa_acr_a64_lbls_has_pfx_p(Lbls, "xjtd_")) of
                    true -> lists:reverse(al_cons(I, Acc));
                    false -> lists:reverse(Acc)
                end
            end
    end.

%% Fallback scanner collecting all block IDs carrying any xjta_* or xjtd_* label in the function.
% local
xa_acr_a64_all_jtbl_targets(RawVec, I, Nb, Acc) ->
    case (I >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Lbls = al_nth(6, al_at(RawVec, I)),
            case (al_truthy(xa_acr_a64_lbls_has_pfx_p(Lbls, "xjta_")) orelse
                al_truthy(xa_acr_a64_lbls_has_pfx_p(Lbls, "xjtd_"))) of
                true -> xa_acr_a64_all_jtbl_targets(RawVec, al_wrap((I + 1)), Nb, al_cons(I, Acc));
                false -> xa_acr_a64_all_jtbl_targets(RawVec, al_wrap((I + 1)), Nb, Acc)
            end
    end.

%% Append block ID dst to succs if not already present.
% local
xa_acr_a64_add_succ(Dst, Succs) ->
    case al_truthy(xa_air_v_in_list_p(Dst, Succs)) of
        true -> Succs;
        false -> al_cons(Dst, Succs)
    end.

%% Resolve local jump-table targets with one membership lookup per slot, keeping AArch64's edge order.
% local
xa_acr_a64_resolve_jtbl_lbls(Lbls, LblMap, FnName, Seen, Acc) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> Acc;
        false ->
            L = al_car(Lbls),
            Bid = xa_sb_get_val(L, LblMap),
            case (Bid =:= nil orelse Bid =:= []) of
                true -> error(xa_cat4("acr-cfg-a64: jump table target not local in ", FnName, ": ", al_str(L)));
                false -> case al_truthy(xa_sb_has_p(Bid, Seen)) of
                    true -> xa_acr_a64_resolve_jtbl_lbls(al_cdr(Lbls), LblMap, FnName, Seen, Acc);
                    false -> xa_acr_a64_resolve_jtbl_lbls(
                        al_cdr(Lbls),
                        LblMap,
                        FnName,
                        xa_sb_put(Bid, true, Seen),
                        al_cons(Bid, Acc)
                    )
                end
            end
    end.

%% Resolve raw AArch64 machine blocks into (list icnt-vec succs-vec ext-vec) for the poll-free CFG.
% local
xa_acr_a64_cfg_resolve(RawVec, I, Nb, LblMap, JtblMap, FnName, IcAcc, ScAcc, ExAcc) ->
    case (I >= Nb) of
        true ->
            [
                xa_air_list_to_vec(lists:reverse(IcAcc)),
                xa_air_list_to_vec(lists:reverse(ScAcc)),
                xa_air_list_to_vec(lists:reverse(ExAcc))
            ];
        false ->
            Rb = al_at(RawVec, I),
            Icnt = al_nth(1, Rb),
            PollP = al_nth(2, Rb),
            Tkind = al_nth(3, Rb),
            Targ = al_nth(4, Rb),
            FallP = al_nth(5, Rb),
            Succs0 = case (al_truthy(FallP) andalso (al_wrap((I + 1)) < Nb)) of
                true -> [al_wrap((I + 1))];
                false -> nil
            end,
            Res = case al_truthy(PollP) of
                true -> [nil];
                false -> case ((Tkind =:= ret) orelse (Tkind =:= trap) orelse (Tkind =:= none)) of
                    true -> [nil];
                    false -> case (Tkind =:= fall) of
                        true -> [Succs0];
                        false -> case (Tkind =:= jcc) of
                            true -> Hit = xa_sb_get(Targ, LblMap),
                            case (not (Hit =:= nil orelse Hit =:= [])) of
                                true -> [xa_acr_a64_add_succ(al_cdr(Hit), Succs0)];
                                false -> case al_truthy(xa_acr_a64_known_trap_p(Targ)) of
                                    true -> [Succs0];
                                    false -> error(xa_cat4("acr-cfg-a64: unresolved cond branch in ", FnName, " -> ", al_str(Targ)))
                                end
                            end;
                            false -> case (Tkind =:= jmp) of
                                true -> Hit_1 = xa_sb_get(Targ, LblMap),
                                case (not (Hit_1 =:= nil orelse Hit_1 =:= [])) of
                                    true -> [[al_cdr(Hit_1)]];
                                    false -> case al_truthy(xa_acr_a64_known_trap_p(Targ)) of
                                        true -> [nil];
                                        false -> al_cons(nil, Targ)
                                    end
                                end;
                                false -> case (Tkind =:= jtbl) of
                                    true -> Jhit = case (JtblMap =:= nil orelse JtblMap =:= []) of
                                        true -> nil;
                                        false -> xa_sb_get(Targ, JtblMap)
                                    end,
                                    case (not (Jhit =:= nil orelse Jhit =:= [])) of
                                        true -> Ts = xa_acr_a64_resolve_jtbl_lbls(al_cdr(Jhit), LblMap, FnName, nil, nil),
                                        case (Ts =:= nil orelse Ts =:= []) of
                                            true -> error(("acr-cfg-a64: empty jump table in " ++ FnName));
                                            false -> [Ts]
                                        end;
                                        false -> case (not (JtblMap =:= nil orelse JtblMap =:= [])) of
                                            true -> error(xa_cat4("acr-cfg-a64: jump table ", al_str(Targ), " missing from .data metadata in ", FnName));
                                            false -> T1 = xa_acr_a64_scan_local_jtbl(RawVec, al_wrap((I + 1)), Nb, nil),
                                            Ts_1 = case (T1 =:= nil orelse T1 =:= []) of
                                                true -> xa_acr_a64_all_jtbl_targets(RawVec, 0, Nb, nil);
                                                false -> T1
                                            end,
                                            case (Ts_1 =:= nil orelse Ts_1 =:= []) of
                                                true -> error(("acr-cfg-a64: unresolved jump table in " ++ FnName));
                                                false -> [Ts_1]
                                            end
                                        end
                                    end;
                                    false -> case (Tkind =:= 'br-ind') of
                                        true -> al_cons(nil, "indirect:br");
                                        false -> error(("acr-cfg-a64: unexpected terminator in " ++ FnName))
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            xa_acr_a64_cfg_resolve(
                RawVec,
                al_wrap((I + 1)),
                Nb,
                LblMap,
                JtblMap,
                FnName,
                al_cons(Icnt, IcAcc),
                al_cons(al_car(Res), ScAcc),
                al_cons(al_cdr(Res), ExAcc)
            )
    end.

%% True iff an AArch64 label is function-local: a number or a ".L" string (as xa-be-a64-peep-local-lbl-p);
%% any other string label is global and can be entered from outside the function.
% local
xa_acr_a64_local_lbl_p(Lbl) ->
    case is_number(Lbl) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_acr_a64_starts_with_p(Lbl, ".L")
    end.

%% True iff a block's labels include a global entry label other than a jump-table target (xjta_/xjtd_ trampolines and
%% xjtb_ direct targets), which is entered only through a jtbl edge.
% local
xa_acr_a64_lbls_global_p(Lbls) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> nil;
        false -> case ((not al_truthy(xa_acr_a64_local_lbl_p(al_car(Lbls)))) andalso
            (not al_truthy(xa_acr_a64_starts_with_p(al_car(Lbls), "xjta_"))) andalso
            (not al_truthy(xa_acr_a64_starts_with_p(al_car(Lbls), "xjtd_"))) andalso
            (not al_truthy(xa_acr_a64_starts_with_p(al_car(Lbls), "xjtb_")))) of
            true -> true;
            false -> xa_acr_a64_lbls_global_p(al_cdr(Lbls))
        end
    end.

%% True iff any label in lbls is in the address-taken label set refs.
% local
xa_acr_a64_lbls_in_refs_p(Lbls, Refs) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> nil;
        false -> case al_truthy(xa_sb_has_p(al_car(Lbls), Refs)) of
            true -> true;
            false -> xa_acr_a64_lbls_in_refs_p(al_cdr(Lbls), Refs)
        end
    end.

%% Collect the poll-free entry roots: block 0, every block with a global entry label, and every block with an
%% address-taken label, regardless of incoming edges (an edge from a dead block or a polled path never shields a
%% landing pad that runtime unwind enters directly). An unreferenced local label never executes: not a root.
% local
xa_acr_a64_collect_roots(RawVec, I, Nb, Refs, Acc) ->
    case (I >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Lbls = al_nth(6, al_at(RawVec, I)),
            case ((I =:= 0) orelse
                al_truthy(xa_acr_a64_lbls_global_p(Lbls)) orelse
                al_truthy(xa_acr_a64_lbls_in_refs_p(Lbls, Refs))) of
                true -> xa_acr_a64_collect_roots(RawVec, al_wrap((I + 1)), Nb, Refs, al_cons(I, Acc));
                false -> xa_acr_a64_collect_roots(RawVec, al_wrap((I + 1)), Nb, Refs, Acc)
            end
    end.

%% Reject any path from an entry root to an external tail-jump without an intervening rt_acr_poll.
% local
xa_acr_a64_check_entry_tail(Stk, Seen, SuccsV, ExtV, FnName) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            U = al_car(Stk),
            Rest = al_cdr(Stk),
            case al_truthy(xa_sb_has_p(U, Seen)) of
                true -> xa_acr_a64_check_entry_tail(Rest, Seen, SuccsV, ExtV, FnName);
                false ->
                    Ext = al_at(ExtV, U),
                    case (not (Ext =:= nil orelse Ext =:= [])) of
                        true -> error(xa_cat4("acr-cfg-a64: unpolled external tail-jump in ", FnName, " -> ", al_str(Ext)));
                        false ->
                            xa_acr_a64_check_entry_tail(
                                xa_append_fast(al_at(SuccsV, U), Rest),
                                xa_sb_put(U, true, Seen),
                                SuccsV,
                                ExtV,
                                FnName
                            )
                    end
            end
    end.

%% Verify post-RA AArch64 machine CFG of one user function using optional jump-table map jtbl-map:
%% reject any poll-free cycle or unpolled external tail-jump, returning (cons t max-nonpoll-insts).
xa_acr_verify_post_ra_cfg_a64_opts(FnName, IrList, JtblMap) ->
    case (IrList =:= nil orelse IrList =:= []) of
        true -> error(("acr-cfg-a64: empty IR for " ++ FnName));
        false ->
            ColdMap = xa_acr_a64_scan_cold_stubs(IrList, #{}),
            AddrRefs0 = xa_acr_a64_scan_addr_refs(IrList, #{}),
            Sr = xa_acr_a64_cfg_split(IrList, 0, 0, nil, nil, #{}, nil, #{}, ColdMap, AddrRefs0),
            RawBlks = al_nth(0, Sr),
            LblMap = al_nth(1, Sr),
            AddrRefs = al_nth(2, Sr),
            RawVec = xa_air_list_to_vec(RawBlks),
            Nb = al_len(RawVec),
            case (Nb =< 0) of
                true -> error(("acr-cfg-a64: no machine blocks for " ++ FnName));
                false ->
                    Rr = xa_acr_a64_cfg_resolve(RawVec, 0, Nb, LblMap, JtblMap, FnName, nil, nil, nil),
                    IcntV = al_nth(0, Rr),
                    SuccsV = al_nth(1, Rr),
                    ExtV = al_nth(2, Rr),
                    Roots = xa_acr_a64_collect_roots(RawVec, 0, Nb, AddrRefs, nil),
                    _E = xa_acr_a64_check_entry_tail(Roots, #{}, SuccsV, ExtV, FnName),
                    Mx = xa_acr_cfg_all_paths(
                        0,
                        Nb,
                        nil,
                        0,
                        IcntV,
                        SuccsV,
                        FnName,
                        "acr-cfg-a64: poll-free cycle detected in "
                    ),
                    case (Mx > 100000) of
                        true -> error(xa_cat4("acr-cfg-a64: straight-line non-poll bound exceeded in ", FnName, " max=", al_str(Mx)));
                        false -> al_cons(true, Mx)
                    end
            end
    end.

%% Verify post-RA AArch64 machine CFG of one user function without an external jump-table map.
xa_acr_verify_post_ra_cfg_a64(FnName, IrList) ->
    xa_acr_verify_post_ra_cfg_a64_opts(FnName, IrList, nil).

%% Returns t when v is an exact integer (not an f64 float, NaN, or non-number).
% local
xa_acr_a64_int_p(V) ->
    (is_number(V) andalso (not is_float(V))).

%% Conservative upper bound on the stack bytes one compiled AArch64 function claims below its entry sp:
%% stp-pre to sp, sub-i/sub-i12 from sp. Fails closed on unresolvable SP decrements (sub-ext/sub-r/subs-*)
%% or malformed/non-integer/out-of-range immediates or >1 GiB frame accumulation so no entry can bypass the guard page.
% local
xa_acr_a64_user_frame_bytes(IrList, Acc) ->
    case (IrList =:= nil orelse IrList =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(IrList),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            Add = case ((Op =:= 'stp-pre') andalso (al_nth(3, Ins) =:= 31)) of
                true -> Imm = al_nth(4, Ins),
                case ((not al_truthy(xa_acr_a64_int_p(Imm))) orelse (Imm < -64) orelse (Imm > 63)) of
                    true -> error("acr-compile-a64: malformed stp-pre sp immediate");
                    false -> case (Imm < 0) of
                        true -> ((0 - Imm) * 8);
                        false -> 0
                    end
                end;
                false -> case ((Op =:= 'sub-i') andalso (al_nth(1, Ins) =:= 31)) of
                    true -> Imm_1 = al_nth(3, Ins),
                    case ((not (al_nth(2, Ins) =:= 31)) orelse
                        (not al_truthy(xa_acr_a64_int_p(Imm_1))) orelse
                        (Imm_1 < 0) orelse
                        (Imm_1 > 4095)) of
                        true -> error("acr-compile-a64: malformed sub-i sp immediate");
                        false -> Imm_1
                    end;
                    false -> case ((Op =:= 'sub-i12') andalso (al_nth(1, Ins) =:= 31)) of
                        true -> Pg = al_nth(3, Ins),
                        case ((not (al_nth(2, Ins) =:= 31)) orelse
                            (not al_truthy(xa_acr_a64_int_p(Pg))) orelse
                            (Pg < 0) orelse
                            (Pg > 4095)) of
                            true -> error("acr-compile-a64: malformed sub-i12 sp immediate");
                            false -> (Pg * 4096)
                        end;
                        false -> case (((Op =:= 'sub-ext') orelse
                                (Op =:= 'add-ext') orelse
                                (Op =:= 'sub-r') orelse
                                (Op =:= 'subs-i') orelse
                                (Op =:= 'subs-i12')) andalso
                            (al_nth(1, Ins) =:= 31)) of
                            true -> error(("acr-compile-a64: unresolvable dynamic sp update: " ++ al_str(Op)));
                            false -> 0
                        end
                    end
                end
            end,
            Next = (Acc + Add),
            case (Next > 1073741824) of
                true -> error("acr-compile-a64: frame stack claim exceeds 1 GiB limit");
                false -> xa_acr_a64_user_frame_bytes(al_cdr(IrList), Next)
            end
    end.

%% Larger of the running maximum frame claim mf and the claim of one compiled AArch64 function IR.
% local
xa_acr_a64_max_frame(Mf, IrList) ->
    Fb = xa_acr_a64_user_frame_bytes(IrList, 16),
    case (Fb > Mf) of
        true -> Fb;
        false -> Mf
    end.

%% Rewrite normalized ACR .data so the quad after (label "acr_max_frame") holds mf; fails closed
%% when the label or its quad is missing (the runtime would otherwise size the guard for a 0 frame).
% local
xa_acr_a64_patch_max_frame(Xs, Mf, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> error("acr-compile-a64: acr_max_frame missing from the ACR runtime .data");
        false -> case (al_pairp(al_car(Xs)) andalso
            (al_car(al_car(Xs)) =:= 0) andalso
            (al_nth(1, al_car(Xs)) =:= "acr_max_frame")) of
            true -> case (al_pairp(al_cdr(Xs)) andalso
                al_pairp(al_car(al_cdr(Xs))) andalso
                (al_car(al_car(al_cdr(Xs))) =:= 46)) of
                true -> xa_append_fast(lists:reverse(Acc), [al_car(Xs) | al_cons([46, Mf], al_cdr(al_cdr(Xs)))]);
                false -> error("acr-compile-a64: acr_max_frame is not followed by a quad")
            end;
            false -> xa_acr_a64_patch_max_frame(al_cdr(Xs), Mf, al_cons(al_car(Xs), Acc))
        end
    end.

%% Walk newly prepended cmod data entries (from cur down to stop-tail) and map each xjtbl_* label
%% to its list of target label strings for exact post-RA AArch64 jump-table CFG verification.
% local
xa_acr_a64_extract_jtbls(Cur, StopTail, Tgts, Acc) ->
    case ((Cur =:= nil orelse Cur =:= []) orelse (Cur =:= StopTail)) of
        true -> Acc;
        false ->
            It = al_car(Cur),
            Op = case (is_list(It) andalso It =/= []) of
                true -> al_car(It);
                false -> -1
            end,
            case (Op =:= 47) of
                true -> xa_acr_a64_extract_jtbls(al_cdr(Cur), StopTail, al_cons(al_nth(1, It), Tgts), Acc);
                false -> case ((Op =:= 0) andalso
                    is_list(al_nth(1, It)) andalso
                    al_truthy(xa_acr_a64_starts_with_p(al_nth(1, It), "xjtbl_"))) of
                    true -> xa_acr_a64_extract_jtbls(al_cdr(Cur), StopTail, nil, xa_sb_put(al_nth(1, It), Tgts, Acc));
                    false -> xa_acr_a64_extract_jtbls(al_cdr(Cur), StopTail, nil, Acc)
                end
            end
    end.

%% Run post-RA AArch64 preemption CFG verification on one compiled user function when preempt-p is truthy.
% local
xa_acr_a64_verify_user_ir(Fname, IrList, JtblMap, PreemptP) ->
    case (PreemptP =:= nil orelse PreemptP =:= []) of
        true -> true;
        false ->
            Vr = xa_acr_verify_post_ra_cfg_a64_opts(Fname, IrList, JtblMap),
            case ((is_list(Vr) andalso Vr =/= []) andalso al_truthy(al_car(Vr))) of
                true -> true;
                false -> error(("acr-compile-a64: post-RA AArch64 CFG verification failed in " ++ Fname))
            end
    end.

%% Compile a list of user AIR-L functions to AArch64 IR via stock xa-be-a64-compile-fn-with-tgt-sv,
%% verify post-RA CFG when preempt-p is truthy, track the max frame size, and stream into one chunk.
% local
xa_acr_a64_compile_user_loop(Funcs, FnLblMap, DataMap, Cmod, PreemptP, Target, Sst, Mf, SvM) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> [xa_be_a64_stream_finish_chunk(Sst), Cmod, Mf];
        false ->
            Afn = al_car(Funcs),
            Fname = xa_air_fn_name(Afn),
            OldData = xa_cmod_xcmdata(Cmod),
            Res = xa_be_a64_compile_fn_with_tgt_sv(Afn, FnLblMap, DataMap, Cmod, nil, nil, Target, SvM),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    IrList0 = al_nth(0, Payload),
                    IrList = case al_truthy(PreemptP) of
                        true -> xa_acr_inline_poll_a64(IrList0, Fname);
                        false -> IrList0
                    end,
                    NewCmod = al_nth(1, Payload),
                    JtblMap = case al_truthy(PreemptP) of
                        true -> xa_acr_a64_extract_jtbls(xa_cmod_xcmdata(NewCmod), OldData, nil, #{});
                        false -> nil
                    end,
                    xa_acr_a64_verify_user_ir(Fname, IrList, JtblMap, PreemptP),
                    xa_acr_a64_compile_user_loop(
                        al_cdr(Funcs),
                        FnLblMap,
                        DataMap,
                        xa_be_a64_cmod_reset_code(NewCmod),
                        PreemptP,
                        Target,
                        xa_be_a64_stream_add_fn_ir(xa_be_a64_qs_guard_fn_ir(IrList, NewCmod, Cmod), 0, Sst),
                        xa_acr_a64_max_frame(Mf, IrList),
                        SvM
                    )
            end
    end.

%% Parallel AArch64 ACR user codegen worker: compiles, post-RA verifies, tracks max frame, and packs one chunk.
xa_acr_a64_par_compile_user_chunk(Task) ->
    BaseId = al_nth(0, Task),
    ChunkFuncs = al_nth(1, Task),
    Cmod = al_nth(2, Task),
    FnLblMap = al_nth(3, Task),
    DataMap = al_nth(4, Task),
    PreemptP = al_nth(5, Task),
    SvM = al_nth(6, Task),
    M0 = xa_be_a64_cmod_chunk_init(Cmod, BaseId),
    R = xa_acr_a64_compile_user_loop(
        ChunkFuncs,
        FnLblMap,
        DataMap,
        M0,
        PreemptP,
        xa_air_ra_target_a64(),
        xa_be_a64_stream_new(0, nil),
        0,
        SvM
    ),
    xa_air_ok(R).

%% Fold the maximum frame byte claim across all parallel AArch64 worker chunk results.
% local
xa_acr_a64_fold_chunk_mf(ResVec, I, N, Mf) ->
    case (I >= N) of
        true -> Mf;
        false ->
            Cr = al_at(ResVec, I),
            case al_truthy(xa_air_err_p(Cr)) of
                true -> error(al_cdr(Cr));
                false ->
                    Cmf = al_nth(2, al_cdr(Cr)),
                    xa_acr_a64_fold_chunk_mf(
                        ResVec,
                        al_wrap((I + 1)),
                        N,
                        case (Cmf > Mf) of
                            true -> Cmf;
                            false -> Mf
                        end
                    )
            end
    end.

%% Compile a possibly empty list of user AIR-L functions into (list chunks cmod max-frame-bytes),
%% parallelizing across pmap-vec workers when >= 16 functions exist.
% local
xa_acr_a64_compile_user_chunks(Funcs, FnLblMap, DataMap, Cmod, PreemptP, Target, Mf, SvM) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> [nil, Cmod, Mf];
        false ->
            Nfuncs = xa_list_len(Funcs),
            case ((Nfuncs >= 16) andalso al_null(xa_cmod_sandbox_p(Cmod))) of
                true ->
                    Nworkers = case (Nfuncs >= 24) of
                        true -> 8;
                        false -> 4
                    end,
                    Cmodw = xa_air_strip_cmod_worker(Cmod, xa_cmod_xcmprof(Cmod)),
                    Id0 = xa_cmod_xcmid(Cmod),
                    IdStep = 10000000,
                    Tasks = xa_air_split_chunks_rr(Funcs, Nworkers, Id0, IdStep, Cmodw, FnLblMap, DataMap, PreemptP, SvM),
                    ResVec = pmap_vec(fun xa_acr_a64_par_compile_user_chunk/1, Tasks),
                    Mf1 = xa_acr_a64_fold_chunk_mf(ResVec, 0, Nworkers, Mf),
                    NewId = (Id0 + ((Nworkers + 1) * IdStep)),
                    Mres = xa_be_a64_par_merge_packed_res(
                        ResVec,
                        0,
                        Nworkers,
                        Cmod,
                        NewId,
                        nil,
                        xa_cmod_xcmsyms(Cmod),
                        xa_cmod_xcmsymord(Cmod),
                        xa_cmod_xcmstrs(Cmod),
                        xa_cmod_xcmstrord(Cmod),
                        xa_cmod_xcmbigs(Cmod),
                        xa_cmod_xcmbigord(Cmod),
                        xa_cmod_xcmquos(Cmod),
                        xa_cmod_xcmdata(Cmod)
                    ),
                    case al_truthy(xa_air_err_p(Mres)) of
                        true -> error(al_cdr(Mres));
                        false ->
                            Pl = al_cdr(Mres),
                            [al_nth(0, Pl), al_nth(1, Pl), Mf1]
                    end;
                false ->
                    R = xa_acr_a64_compile_user_loop(
                        Funcs,
                        FnLblMap,
                        DataMap,
                        Cmod,
                        PreemptP,
                        Target,
                        xa_be_a64_stream_new(0, nil),
                        Mf,
                        SvM
                    ),
                    [[al_nth(0, R)], al_nth(1, R), al_nth(2, R)]
            end
    end.

%% Route AArch64 rt_gc_entry's bl from stock rt_gc_run to ACR's pooled rt_acr_gc_run (fails closed if missing).
% local
xa_acr_a64_gc_run_gate(Ir, Seen, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> case al_truthy(Seen) of
            true -> lists:reverse(Acc);
            false -> error("acr-compile-a64: rt_gc_entry bl to rt_gc_run missing")
        end;
        false -> case (al_car(Ir) =:= [bl, "rt_gc_run"]) of
            true -> xa_acr_a64_gc_run_gate(al_cdr(Ir), true, al_cons([bl, "rt_acr_gc_run"], Acc));
            false -> xa_acr_a64_gc_run_gate(al_cdr(Ir), Seen, al_cons(al_car(Ir), Acc))
        end
    end.

%% Compile user Alien forms with the bundled ACR green-actor runtime into a packed Linux AArch64
%% static ELF64 binary. Runs the shared ACR front half (stage 1 + audit/rewrite/preempt pass), validates
%% the AArch64 ACR manifest + ASM IR, live-lowers only reachable optional Alien-S v2 routines for "aarch64",
%% verifies AIR + ASM call signatures + post-RA AArch64 CFG, tree-shakes stock AArch64 RT, and links packed ELF64.
%% caps-str/contracts/dbg are those of `xa-acr-front-opts`; a `:dbg` module returns the `xa-dwarf-a64-link` capture.
% !caps: (!jit !io !try)
xa_acr_compile_user_forms_a64(Forms, O2P, PreemptP, CapsStr, Contracts, Dbg) ->
    Fr = xa_acr_front_opts(
        Forms,
        O2P,
        PreemptP,
        "acr-compile-a64: JIT-host compilation is not supported by the ACR runtime",
        CapsStr,
        Contracts,
        Dbg
    ),
    TopFn = al_nth(0, Fr),
    FnLblMap0 = al_nth(1, Fr),
    Cmod0b = al_nth(2, Fr),
    DataMap = al_nth(3, Fr),
    Lmod1 = al_nth(4, Fr),
    BcloRefs1 = al_nth(5, Fr),
    FnLblMap = xa_acr_par_bclo_fn_lbls(xa_acr_reactor_bclo_fn_lbls(xa_acr_dio_bclo_fn_lbls(xa_acr_rt_bclo_fn_lbls(FnLblMap0)))),
    A64AsmIr = xa_acr_a64_full_asm_ir(),
    Man = xa_acr_a64_manifest(A64AsmIr),
    Manifest = xa_acr_prepare_manifest(Man),
    StockRaw = al_cdr(Manifest),
    Vr = al_car(Manifest),
    case (not al_truthy(xa_acr_ok_p(Vr))) of
        true -> error(al_cdr(Vr));
        false -> case (not al_null(xa_acr_man_bridge_map(Man))) of
            true -> error("acr-compile-a64: unexpected bridge-map in bundled AArch64 ACR runtime manifest");
            false -> Vv = al_cdr(Vr),
            OptData = al_nth(0, Vv),
            OptRforms0 = al_nth(1, Vv),
            OptSigs = al_nth(2, Vv),
            OptLbls = al_nth(3, Vv),
            DataNorm0 = al_nth(5, Vv),
            UserLfuncs = xa_air_mod_funcs(Lmod1),
            URefs0 = xa_air_rt_shake_scan_mod_fns(UserLfuncs, nil),
            HasStPut = xa_acr_refs_has_p("rt_b_recv_stash_put", URefs0),
            HasStTake = xa_acr_refs_has_p("rt_b_recv_stash_take", URefs0),
            OptUserRefs0 = xa_acr_add_stash_opt_refs(
                URefs0,
                case (BcloRefs1 =:= nil orelse BcloRefs1 =:= []) of
                    true -> URefs0;
                    false -> xa_rev_prepend(BcloRefs1, URefs0)
                end
            ),
            OptUserRefs1 = al_cons("rt_acr_gc_run", OptUserRefs0),
            OptUserRefs = case al_truthy(PreemptP) of
                true -> al_cons("rt_acr_poll_slow", OptUserRefs1);
                false -> OptUserRefs1
            end,
            AsmOptRefs = xa_acr_scan_a64_asm_refs(A64AsmIr, nil),
            Shaken = xa_acr_shake_opt_bundle(OptRforms0, DataNorm0, AsmOptRefs, OptUserRefs, FnLblMap, "aarch64"),
            OptRforms = al_nth(0, Shaken),
            DataNorm = al_nth(1, Shaken),
            MergedSigs = xa_acr_merge_map(OptSigs, al_nth(2, StockRaw)),
            MergedLbls = xa_acr_merge_map(OptLbls, al_nth(3, StockRaw)),
            OptFns0 = xa_air_rt_lower_routines(OptRforms, al_nth(3, Shaken), MergedSigs),
            OptFns = xa_air_l_fix_effects_opts(OptFns0, true),
            _AsmOk = xa_acr_a64_check_asm_calls(OptFns, xa_acr_man_asm_roots(Man)),
            OptLmod = xa_air_mk_mod(xa_acr_man_name(Man), OptData, OptFns, ["privileged"]),
            Ver = xa_acr_verify_mod_par(OptLmod, true),
            case al_null(al_nth(0, Ver)) of
                true -> error(("acr-compile-a64: optional AIR verification failed: " ++ xa_be_a64_join_errs(al_nth(1, Ver))));
                false ->
                    Cmod0p = xa_be_a64_cmod_with_dotprod(
                        xa_be_a64_cmod_with_lse(
                            xa_air_preintern_data_loop(xa_air_mod_data(Lmod1), Cmod0b),
                            xa_be_a64_cli_lse_p()
                        ),
                        xa_be_a64_cli_dotprod_p()
                    ),
                    FSp = xa_air_split_top_fn(UserLfuncs, TopFn, xa_cmod_xcmfuns(Cmod0p), nil, nil),
                    RaTgt = xa_air_ra_target_a64(),
                    SvM = xa_be_a64_compute_sv_lbls(UserLfuncs, FnLblMap),
                    UPr = xa_acr_a64_compile_user_chunks(al_car(FSp), FnLblMap, DataMap, Cmod0p, PreemptP, RaTgt, 0, SvM),
                    UChunks = al_nth(0, UPr),
                    Cmod0c1 = al_nth(1, UPr),
                    TPr = xa_acr_a64_compile_user_chunks(
                        al_cdr(FSp),
                        FnLblMap,
                        DataMap,
                        Cmod0c1,
                        PreemptP,
                        RaTgt,
                        al_nth(2, UPr),
                        SvM
                    ),
                    TopChunks = al_nth(0, TPr),
                    Cmod0c = al_nth(1, TPr),
                    Mf = al_nth(2, TPr),
                    BcloTbl = xa_air_rt_bclo_table(),
                    BcloRefs2 = xa_be_a64_merge_bclos(BcloRefs1, xa_air_rt_collect_bclo_refs(OptLmod, Cmod0c)),
                    BcloFlbls = xa_be_a64_collect_bclo_flbls(BcloRefs2, BcloTbl, nil),
                    URefs1 = xa_acr_drop_stash_refs(xa_air_rt_shake_scan_mod_fns(OptFns, URefs0), nil),
                    AsmRefs = xa_acr_rt_stock_asm_refs(),
                    URefs = case (AsmRefs =:= nil orelse AsmRefs =:= []) of
                        true -> URefs1;
                        false -> xa_append_fast(AsmRefs, URefs1)
                    end,
                    ExtraRoots = xa_append_fast(URefs, xa_be_a64_extra_roots(Cmod0c, BcloFlbls, nil)),
                    RtPr = xa_air_rt_shaken_mod_and_lbl_map_opts("aarch64", nil, ExtraRoots, nil),
                    RtMod = al_car(RtPr),
                    RtFnLblMap = al_cdr(RtPr),
                    BcloRefs3 = xa_be_a64_merge_bclos(BcloRefs2, xa_air_rt_collect_bclo_refs(RtMod, Cmod0c)),
                    RtModData = xa_air_mod_data(RtMod),
                    RtDm = xa_be_a64_build_data_map_loop(RtModData, #{}),
                    Cmod0r = xa_air_preintern_data_loop(RtModData, Cmod0c),
                    RtRes = xa_be_a64_compile_mod_packed_par(xa_air_mod_funcs(RtMod), RtFnLblMap, RtDm, Cmod0r, nil, nil),
                    RtPl = case al_truthy(xa_air_err_p(RtRes)) of
                        true -> error(al_cdr(RtRes));
                        false -> al_cdr(RtRes)
                    end,
                    RtChunks = al_nth(0, RtPl),
                    Cmod1 = xa_be_a64_cmod_reset_code(al_nth(1, RtPl)),
                    OptDm = xa_be_a64_build_data_map_loop(OptData, #{}),
                    Cmod1p = xa_air_preintern_data_loop(OptData, Cmod1),
                    OptRes = xa_be_a64_compile_mod_packed_par(OptFns, MergedLbls, OptDm, Cmod1p, nil, nil),
                    OptPl = case al_truthy(xa_air_err_p(OptRes)) of
                        true -> error(al_cdr(OptRes));
                        false -> al_cdr(OptRes)
                    end,
                    OptChunks = al_nth(0, OptPl),
                    Cmod2 = xa_be_a64_cmod_reset_code(al_nth(1, OptPl)),
                    StA640 = case al_truthy(HasStPut) of
                        true -> [[lbl, "rt_b_recv_stash_put"], [b, "rt_acr_recv_stash_put"]];
                        false -> nil
                    end,
                    StA64 = case al_truthy(HasStTake) of
                        true -> xa_append_fast(StA640, [[lbl, "rt_b_recv_stash_take"], [b, "rt_acr_recv_stash_take"]]);
                        false -> StA640
                    end,
                    AsmChunk = xa_be_a64_stream_finish_chunk(
                        xa_be_a64_stream_add_fn_ir(
                            xa_append_fast(StA64, xa_acr_shake_asm(A64AsmIr, lbl, Shaken)),
                            0,
                            xa_be_a64_stream_new(0, nil)
                        )
                    ),
                    Ipr = xa_be_a64_init_program_ir(Cmod2, TopFn, FnLblMap),
                    Modf = al_car(Ipr),
                    InitIr = al_cdr(Ipr),
                    BcloRefsF = xa_be_a64_merge_bclos(BcloRefs3, xa_air_rt_collect_bclo_refs(nil, Modf)),
                    JitStubs = xa_be_a64_unused_jit_cli_stubs(RtMod),
                    PfxIr = xa_append_fast(xa_acr_a64_gc_run_gate(xa_be_a64_trampoline_ir(), nil, nil), JitStubs),
                    PfxChunk = xa_be_a64_stream_finish_chunk(xa_be_a64_stream_add_fn_ir(PfxIr, 0, xa_be_a64_stream_new(0, nil))),
                    InitChunk = xa_be_a64_stream_finish_chunk(xa_be_a64_stream_add_fn_ir(InitIr, 0, xa_be_a64_stream_new(0, nil))),
                    CodeChunks = al_cons(PfxChunk, xa_append_fast(
    RtChunks,
    xa_append_fast(OptChunks, al_cons(AsmChunk, xa_append_fast(UChunks, al_cons(InitChunk, TopChunks))))
)),
                    RtData = xa_be_a64_rt_data_for_opts(BcloRefsF, nil),
                    DataSplit = xa_acr_uring_split_data(DataNorm),
                    AcrData = al_cons([align8], xa_be_a64_x86data_to_a64_loop(xa_acr_a64_patch_max_frame(al_car(DataSplit), Mf, nil), nil)),
                    Udata = xa_be_a64_x86data_to_a64_loop(xa_append_fast(xa_build_user_data(Modf), al_cdr(DataSplit)), nil),
                    xa_dwarf_a64_link(Modf, CodeChunks, RtData, xa_append_fast(AcrData, Udata), nil)
            end
        end
    end.

%% Compile user Alien forms with the preemptive AArch64 ACR runtime at -O1 into a packed ELF64.
% !caps: (!jit !io !try)
xa_acr_compile_a64_elf_packed(Forms) ->
    xa_acr_compile_user_forms_a64(Forms, nil, true, "all", nil, nil).

%% Compile user Alien forms with the preemptive AArch64 ACR runtime at -O2 into a packed ELF64.
% !caps: (!jit !io !try)
xa_acr_compile_a64_elf_o2_packed(Forms) ->
    xa_acr_compile_user_forms_a64(Forms, true, true, "all", nil, nil).

%% Compile user Alien forms with the cooperative (no-preempt ablation) AArch64 ACR runtime at -O1.
% !caps: (!jit !io !try)
xa_acr_compile_a64_elf_coop_packed(Forms) ->
    xa_acr_compile_user_forms_a64(Forms, nil, nil, "all", nil, nil).

%% Options entry of the AArch64 ACR ELF build, with the arguments of `xa-acr-compile-elf-opts`; `-g` flags the module
%% `:dbg` as the stock AArch64 `-g` build does and returns the ELF bytes with DWARF 4, AArch64 CFI and `.symtab`.
% !caps: (!jit !io !fs-ro !try)
xa_acr_compile_a64_elf_opts(Forms, O2P, PreemptP, RtQosP, CapsStr, Contracts, Dbg) ->
    R = xa_acr_compile_user_forms_a64(
        case al_truthy(RtQosP) of
            true -> xa_acr_rt_qos_stamp_forms(Forms);
            false -> Forms
        end,
        O2P,
        PreemptP,
        case is_list(CapsStr) of
            true -> CapsStr;
            false -> "all"
        end,
        Contracts,
        (not (Dbg =:= nil orelse Dbg =:= []))
    ),
    case (Dbg =:= nil orelse Dbg =:= []) of
        true -> R;
        false -> case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= 'xa-dwarf-capture')) of
            true -> xa_dwarf_elf_from_capture(R, Dbg, true);
            false -> error("-g: internal error: the ACR AArch64 pipeline dropped the debug-info request")
        end
    end.

%% Assert that xa-acr-verify-post-ra-cfg-a64 rejects a mutant AArch64 IR list fail-closed.
% local
% !caps: !try
xa_acr_a64_st_expect_cfg_err(Label, FnName, Ir) ->
    R = al_try(fun() -> xa_acr_verify_post_ra_cfg_a64(FnName, Ir) end),
    case (al_at(R, 0) =:= ok) of
        true -> error(("acr-a64-selftest: expected CFG reject for " ++ Label ++ ", but passed"));
        false -> true
    end.

%% Like xa-acr-a64-st-expect-cfg-err, verifying with the exact jump-table map jm and requiring an acr-cfg-a64 reject
%% whose message contains needle.
% local
% !caps: !try
xa_acr_a64_st_expect_cfg_err_jt(Label, FnName, Ir, Jm, Needle) ->
    R = al_try(fun() -> xa_acr_verify_post_ra_cfg_a64_opts(FnName, Ir, Jm) end),
    case ((al_at(R, 0) =:= err) andalso
        al_truthy(xa_acr_a64_starts_with_p(al_at(R, 1), "acr-cfg-a64:")) andalso
        (string_find(al_at(R, 1), Needle, 0) >= 0)) of
        true -> true;
        false -> error(("acr-a64-selftest: expected CFG reject containing \"" ++ Needle ++ "\" for " ++ Label ++ ": " ++ format_sexp(R)))
    end.

%% Lower optional ACR routines for target td and verify AIR together with PAL routines when td uses PAL syscall bridges.
% local
xa_acr_a64_lower_and_verify_opt(Man, OptData, OptRforms, MergedSigs, Td) ->
    OptFns0 = xa_air_rt_lower_routines(OptRforms, Td, MergedSigs),
    PalFns = case al_truthy(xa_air_rt_target_pal_sys_p(Td)) of
        true -> xa_air_rt_lower_routines(xa_air_rt_pal_routines(), Td, MergedSigs);
        false -> nil
    end,
    AllFns = xa_air_l_fix_effects_opts(xa_append_fast(OptFns0, PalFns), true),
    OptFns = xa_acr_a64_take_n(AllFns, xa_list_len(OptFns0), nil),
    _AsmOk = xa_acr_a64_check_asm_calls(OptFns, xa_acr_man_asm_roots(Man)),
    Vdata = case al_truthy(xa_air_rt_target_pal_sys_p(Td)) of
        true ->
            xa_append_fast(
                OptData,
                al_car(xa_air_rt_split_mod_items(
                    xa_append_fast(xa_air_rt_pal_data(), xa_append_fast(xa_air_rt_w1s_data(), xa_air_rt_w2s_data())),
                    nil,
                    nil
                ))
            );
        false -> OptData
    end,
    Vmod = xa_air_mk_mod(xa_acr_man_name(Man), Vdata, AllFns, ["privileged"]),
    Ver = xa_air_verify_mod_opts(Vmod, true),
    case al_null(al_nth(0, Ver)) of
        true -> error(("acr-compile-a64: optional AIR verification failed: " ++ xa_be_a64_join_errs(al_nth(1, Ver))));
        false -> al_cons(OptFns, xa_air_mk_mod(xa_acr_man_name(Man), OptData, OptFns, ["privileged"]))
    end.

%% Return the first n elements of xs tail-recursively.
% local
xa_acr_a64_take_n(Xs, N, Acc) ->
    case ((N =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> lists:reverse(Acc);
        false -> xa_acr_a64_take_n(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Compile user AIR-L functions to AArch64 IR lists for an ACR object, verifying the post-RA preemption CFG
%% when preempt-p is set. Returns (list cmod irs-rev max-frame-bytes).
% local
xa_acr_a64_obj_compile_user(Funcs, FnLblMap, DataMap, Cmod, PreemptP, RaTgt, SvM, Irs, Mf) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> [Cmod, Irs, Mf];
        false ->
            Afn = al_car(Funcs),
            Fname = xa_air_fn_name(Afn),
            OldData = xa_cmod_xcmdata(Cmod),
            Res = xa_be_a64_compile_fn_with_tgt_sv(Afn, FnLblMap, DataMap, Cmod, nil, nil, RaTgt, SvM),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    IrList0 = al_nth(0, Payload),
                    IrList = case al_truthy(PreemptP) of
                        true -> xa_acr_inline_poll_a64(IrList0, Fname);
                        false -> IrList0
                    end,
                    NewCmod = al_nth(1, Payload),
                    JtblMap = case al_truthy(PreemptP) of
                        true -> xa_acr_a64_extract_jtbls(xa_cmod_xcmdata(NewCmod), OldData, nil, #{});
                        false -> nil
                    end,
                    xa_acr_a64_verify_user_ir(Fname, IrList, JtblMap, PreemptP),
                    xa_acr_a64_obj_compile_user(
                        al_cdr(Funcs),
                        FnLblMap,
                        DataMap,
                        xa_be_a64_cmod_reset_code(NewCmod),
                        PreemptP,
                        RaTgt,
                        SvM,
                        al_cons(IrList, Irs),
                        xa_acr_a64_max_frame(Mf, IrList)
                    )
            end
    end.

%% Point the AArch64 `<pfx>alien_lib_shutdown` lifecycle wrapper at rt_acr_lib_shutdown when gate-p (every ACR library),
%% which stops and joins every ACR thread before the stock teardown (or fails closed with -1).
xa_acr_lib_shutdown_gate_a64(GateP, Ir, Acc) ->
    case (not al_truthy(GateP)) of
        true -> Ir;
        false -> case (Ir =:= nil orelse Ir =:= []) of
            true -> lists:reverse(Acc);
            false -> case (al_car(Ir) =:= [b, "rt_lib_shutdown"]) of
                true -> xa_acr_lib_shutdown_gate_a64(GateP, al_cdr(Ir), al_cons([b, "rt_acr_lib_shutdown"], Acc));
                false -> xa_acr_lib_shutdown_gate_a64(GateP, al_cdr(Ir), al_cons(al_car(Ir), Acc))
            end
        end
    end.

%% Validate and resolve a target descriptor for AArch64 ACR .o emission, rejecting unknown and non-AArch64 targets.
xa_acr_a64_check_obj_target(Td) ->
    Td1 = case is_list(Td) of
        true -> xa_tgt_lookup(Td);
        false -> Td
    end,
    case (Td1 =:= nil orelse Td1 =:= []) of
        true -> error(("acr-compile-a64-obj: unknown target: " ++ al_str(Td)));
        false -> case (not (xa_tgt_isa(Td1) =:= "aarch64")) of
            true -> error(("acr-compile-a64-obj: not an AArch64 target: " ++ al_str(Td)));
            false -> case (not (al_truthy(xa_tgt_apple_p(Td1)) orelse
                al_truthy(xa_tgt_linux_p(Td1)) orelse
                al_truthy(xa_tgt_android_p(Td1)))) of
                true -> error(("acr-compile-a64-obj: ACR is not supported on target " ++ xa_tgt_name(Td1) ++ " (supported AArch64 ACR targets: aarch64-linux, aarch64-linux-android, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)"));
                false -> Td1
            end
        end
    end.

%% Compile user Alien forms with the AArch64 ACR runtime into a relocatable .o (Mach-O on Apple with the kqueue
%% reactor, pthread trampoline and zero svc; ELF64 on Linux; ELF64 on Android with the Linux epoll reactor, Bionic
%% pthread_create threads and zero TPIDR_EL0 writes). Mirrors xa-acr-compile-user-forms-a64 (optional
%% routine shaking, post-RA CFG checks, acr_max_frame patch) and xa-obj-finish-a64 (object layout, .bss split);
%% nursery-bytes (--gc-size, xa-obj-main-nursery-bytes-td) sizes the main TC nursery of a non-library entry point.
% !caps: (!jit !io !try)
xa_acr_compile_a64_obj_td(Forms, Td, O2P, PreemptP, LibP, LibPfx, NurseryBytes) ->
    xa_acr_compile_a64_obj_td_fpc(Forms, Td, O2P, PreemptP, LibP, LibPfx, NurseryBytes, nil).

%% `xa-acr-compile-a64-obj-td` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
% !caps: (!jit !io !try)
xa_acr_compile_a64_obj_td_fpc(Forms, Td, O2P, PreemptP, LibP, LibPfx, NurseryBytes, FpContract) ->
    Td0 = xa_acr_a64_check_obj_target(Td),
    Td1 = xa_acr_lib_td(
        Td0,
        case LibP of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xa_tgt_ios_p(Td0) end
    ),
    AppleP = xa_tgt_apple_p(Td1),
    AndroidP = xa_tgt_android_p(Td1),
    PthreadP = case AppleP of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> AndroidP end,
    LibP1 = case LibP of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> xa_tgt_ios_p(Td1) end,
    Pfx = case is_list(LibPfx) of
        true -> LibPfx;
        false -> ""
    end,
    S1 = xa_air_m4b_stage1_user_mt_fpc(
        Forms,
        "all",
        true,
        true,
        O2P,
        xa_mt_opts_mk_cli(Td1, true, LibP1, Pfx, nil, nil, xa_be_a64_cli_lse_p()),
        PreemptP,
        FpContract
    ),
    TopFn = al_nth(0, S1),
    FnLblMap0 = al_nth(1, S1),
    Cmod0b = al_nth(2, S1),
    DataMap = al_nth(3, S1),
    Lmod0 = al_nth(4, S1),
    UsesJitP = al_nth(5, S1),
    BcloRefs0 = al_nth(6, S1),
    case al_truthy(UsesJitP) of
        true -> error("acr-compile-a64-obj: JIT-host compilation is not supported by the ACR runtime");
        false ->
            PassRes = xa_acr_audit_and_rewrite_mod(Lmod0, Cmod0b, BcloRefs0, PreemptP),
            Lmod1 = al_nth(0, PassRes),
            BcloRefs1 = al_nth(1, PassRes),
            FnLblMap = xa_acr_all_bclo_fn_lbls(FnLblMap0),
            A64AsmIr = xa_acr_a64_full_asm_ir_for(Td1),
            Man = xa_acr_a64_manifest_for(A64AsmIr, Td1),
            Manifest = xa_acr_prepare_manifest(Man),
            StockRaw = al_cdr(Manifest),
            Vr = al_car(Manifest),
            case (not al_truthy(xa_acr_ok_p(Vr))) of
                true -> error(al_cdr(Vr));
                false -> case (not al_null(xa_acr_man_bridge_map(Man))) of
                    true -> error("acr-compile-a64-obj: unexpected bridge-map in bundled AArch64 ACR runtime manifest");
                    false -> Vv = al_cdr(Vr),
                    OptData = al_nth(0, Vv),
                    OptRforms0 = al_nth(1, Vv),
                    OptSigs = al_nth(2, Vv),
                    OptLbls = al_nth(3, Vv),
                    DataNorm0 = al_nth(5, Vv),
                    UserLfuncs = xa_air_mod_funcs(Lmod1),
                    URefs0 = xa_air_rt_shake_scan_mod_fns(UserLfuncs, nil),
                    OptUserRefs = xa_acr_lib_user_refs(
                        LibP1,
                        xa_acr_add_core_opt_roots(
                            PreemptP,
                            case (BcloRefs1 =:= nil orelse BcloRefs1 =:= []) of
                                true -> URefs0;
                                false -> xa_rev_prepend(BcloRefs1, URefs0)
                            end
                        )
                    ),
                    AsmOptRefs = xa_acr_scan_a64_asm_refs(A64AsmIr, nil),
                    Shaken = xa_acr_shake_opt_bundle(OptRforms0, DataNorm0, AsmOptRefs, OptUserRefs, FnLblMap, Td1),
                    OptRforms = al_nth(0, Shaken),
                    DataNorm = al_nth(1, Shaken),
                    MergedSigs = xa_acr_merge_map(OptSigs, al_nth(2, StockRaw)),
                    MergedLbls = xa_acr_lib_lbls(LibP1, xa_acr_merge_map(OptLbls, al_nth(3, StockRaw))),
                    LvPr = xa_acr_a64_lower_and_verify_opt(Man, OptData, OptRforms, MergedSigs, Td1),
                    OptFns = al_car(LvPr),
                    OptLmod = al_cdr(LvPr),
                    Cmod0p = xa_air_preintern_data_loop(xa_air_mod_data(Lmod1), Cmod0b),
                    RaTgt = xa_air_ra_target_a64(),
                    SvM = xa_be_a64_compute_sv_lbls(UserLfuncs, FnLblMap),
                    Ur = xa_acr_a64_obj_compile_user(UserLfuncs, FnLblMap, DataMap, Cmod0p, PreemptP, RaTgt, SvM, nil, 0),
                    Cmod0c = al_nth(0, Ur),
                    UIrs = lists:reverse(al_nth(1, Ur)),
                    Mf = al_nth(2, Ur),
                    BcloTbl = xa_air_rt_bclo_table(),
                    BcloRefs2 = xa_be_a64_merge_bclos(BcloRefs1, xa_air_rt_collect_bclo_refs(OptLmod, Cmod0c)),
                    BcloFlbls = xa_be_a64_collect_bclo_flbls(BcloRefs2, BcloTbl, nil),
                    URefs1 = xa_air_rt_shake_scan_mod_fns(OptFns, URefs0),
                    AsmRefs = xa_acr_rt_stock_asm_refs(),
                    URefs = case (AsmRefs =:= nil orelse AsmRefs =:= []) of
                        true -> URefs1;
                        false -> xa_append_fast(AsmRefs, URefs1)
                    end,
                    Ffi = xa_cmod_ffi(Cmod0b),
                    Exts = case (is_list(Ffi) andalso Ffi =/= []) of
                        true -> al_car(Ffi);
                        false -> nil
                    end,
                    Exps = case (is_list(Ffi) andalso Ffi =/= []) of
                        true -> al_cdr(Ffi);
                        false -> nil
                    end,
                    Cbs = xa_ffi_collect_callbacks(Cmod0b),
                    HasFfi = ((not (Exps =:= nil orelse Exps =:= [])) orelse
                        (not (Exts =:= nil orelse Exts =:= [])) orelse
                        (not (Cbs =:= nil orelse Cbs =:= []))),
                    EbRoots = case al_truthy(LibP1) of
                        true -> xa_ffi_eb_rt_roots();
                        false -> nil
                    end,
                    ExtraRoots = xa_obj_a64_darwin_main_roots(
                        AppleP,
                        LibP1,
                        xa_append_fast(
                            EbRoots,
                            xa_append_fast(URefs, xa_obj_rt_roots_for(Cmod0c, LibP1, HasFfi, BcloFlbls))
                        )
                    ),
                    RtPr = xa_air_rt_shaken_mod_and_lbl_map_opts(Td1, nil, ExtraRoots, nil),
                    RtMod = al_car(RtPr),
                    RtFnLblMap = xa_acr_lib_rt_lbls(LibP1, MergedLbls, al_cdr(RtPr)),
                    BcloRefs3 = xa_be_a64_merge_bclos(BcloRefs2, xa_air_rt_collect_bclo_refs(RtMod, Cmod0c)),
                    RtModData = xa_air_mod_data(RtMod),
                    RtDm = xa_be_a64_build_data_map_loop(RtModData, #{}),
                    Cmod0r = xa_air_preintern_data_loop(RtModData, Cmod0c),
                    Pswap = xa_obj_a64_apple_pthread_swap(PthreadP, xa_air_mod_funcs(RtMod)),
                    RtFns = al_car(Pswap),
                    Rr = xa_obj_a64_compile_fns(RtFns, RtFnLblMap, RtDm, Cmod0r, RaTgt, nil),
                    Cmod1 = al_car(Rr),
                    RtIrs = al_cdr(Rr),
                    OptDm = xa_be_a64_build_data_map_loop(OptData, #{}),
                    Cmod1p = xa_air_preintern_data_loop(OptData, Cmod1),
                    Or1 = xa_obj_a64_compile_fns(OptFns, MergedLbls, OptDm, Cmod1p, RaTgt, nil),
                    Cmod2 = al_car(Or1),
                    OptIrs = al_cdr(Or1),
                    Ipr = xa_be_a64_init_program_ir(Cmod2, TopFn, FnLblMap),
                    Modf = al_car(Ipr),
                    InitIr = al_cdr(Ipr),
                    BcloRefsF = xa_be_a64_merge_bclos(BcloRefs3, xa_air_rt_collect_bclo_refs(nil, Modf)),
                    TrampIr = xa_append_fast(
                        xa_acr_a64_gc_run_gate(
                            xa_obj_a64_rt_tramps(
                                PthreadP,
                                case LibP1 of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> HasFfi end
                            ),
                            nil,
                            nil
                        ),
                        al_cdr(Pswap)
                    ),
                    ExpIr = xa_obj_a64_emit_tramps_indexed(
                        Exps,
                        Pfx,
                        Td1,
                        FnLblMap,
                        LibP1,
                        nil,
                        xa_be_a64_use_lse_p(Cmod0b),
                        nil
                    ),
                    CbIr = xa_be_a64_emit_callback_tramps_lse(Cbs, LibP1, Td1, FnLblMap, xa_be_a64_use_lse_p(Cmod0b)),
                    SaP = xa_obj_sa_anchor_p(LibP1, Exps, Cbs),
                    MainIr0 = case al_truthy(LibP1) of
                        true -> nil;
                        false -> case al_truthy(AppleP) of
                            true -> xa_be_a64_emit_darwin_main_sized(xa_obj_pick_entry_lbl(FnLblMap), Td1, NurseryBytes);
                            false -> xa_be_a64_emit_linux_c_main(xa_obj_pick_entry_lbl(FnLblMap), NurseryBytes)
                        end
                    end,
                    EntryIr = case al_truthy(LibP1) of
                        true -> xa_acr_lib_shutdown_gate_a64(true, xa_be_a64_emit_lib_lifecycle_wrappers(Pfx), nil);
                        false -> case al_truthy(SaP) of
                            true -> xa_obj_a64_sa_anchor_main(MainIr0);
                            false -> MainIr0
                        end
                    end,
                    CodeAll = xa_obj_flatten_irs_rev(
                        [
                            EntryIr,
                            ExpIr,
                            CbIr,
                            TrampIr,
                            case al_truthy(AppleP) of
                                true -> nil;
                                false -> xa_be_a64_emit_pthread_start_tramp()
                            end,
                            A64AsmIr,
                            xa_obj_flatten_irs_rev(RtIrs, nil),
                            xa_obj_flatten_irs_rev(OptIrs, nil),
                            xa_obj_flatten_irs_rev(UIrs, nil),
                            InitIr
                        ],
                        nil
                    ),
                    RtSplit = xa_rt_bss_split(
                        xa_append_fast(
                            xa_be_a64_rt_data_for_opts_tgt(BcloRefsF, nil, Td1, nil),
                            xa_be_a64_rt_data_pal(AppleP)
                        ),
                        lbl,
                        zeros
                    ),
                    DataSplit = xa_acr_uring_split_data(DataNorm),
                    AcrData = al_cons([align8], xa_be_a64_x86data_to_a64_loop(
    xa_acr_a64_patch_max_frame(
        al_car(DataSplit),
        case (Mf > 4096) of
            true -> Mf;
            false -> 4096
        end,
        nil
    ),
    nil
)),
                    Udata0 = xa_be_a64_x86data_to_a64_loop(xa_build_user_data(Modf), nil),
                    Udata = xa_append_fast(
                        case al_truthy(SaP) of
                            true -> xa_append_fast(Udata0, xa_obj_a64_sa_anchor_data());
                            false -> Udata0
                        end,
                        xa_be_a64_x86data_to_a64_loop(al_cdr(DataSplit), nil)
                    ),
                    DataAll = xa_append_fast(al_car(RtSplit), xa_append_fast(AcrData, Udata)),
                    ExpCsyms = xa_obj_export_c_syms(Exps, nil),
                    Gdefs = case al_truthy(LibP1) of
                        true -> xa_append_fast(xa_ffi_lifecycle_names_for_tgt(Pfx, Td1), ExpCsyms);
                        false -> al_cons("main", ExpCsyms)
                    end,
                    Opts = [
                        al_cons('lib-p', LibP1),
                        al_cons('lib-pfx', Pfx),
                        [minos],
                        [sdk],
                        al_cons('bss-lbls', al_cdr(al_cdr(RtSplit)))
                    ],
                    Bundle = xa_be_a64_emit_obj_bundle(CodeAll, DataAll, al_car(al_cdr(RtSplit)), Gdefs, nil, Td1, Opts),
                    AcrExts = xa_air_rt_pal_ext_names_loop(OptRforms0, ["madvise", "_exit"]),
                    _Xchk = xa_obj_check_exts(
                        xa_obj_b_exts(Bundle),
                        xa_obj_str_set_loop(AcrExts, xa_obj_allowed_exts_td(Exts, Td1))
                    ),
                    al_cons(case al_truthy(AppleP) of
    true -> xa_obj_macho_emit(Bundle);
    false -> xa_obj_elf_emit(Bundle)
end, Ffi)
                end
            end
    end.

%% CLI entrypoint compiling an AArch64 ACR source file to a relocatable .o (e.g. Apple Mach-O with kqueue reactor);
%% --gc-size sets the entry point's main nursery (16 KiB aligned on Apple).
% !caps: (!io !fs !try !jit)
xa_acr_compile_a64_obj_cli() ->
    Av = xa_obj_cli_after_dd(sys_argv()),
    Defaults = al_put(al_put(#{}, "target", "aarch64-apple-darwin"), "lib-prefix", ""),
    Opts = xa_obj_cli_parse(Av, Defaults),
    Tgt = maps:get("target", Opts, nil),
    OutObj = maps:get("out-obj", Opts, nil),
    FilePath = maps:get("file", Opts, nil),
    LibP = (not al_null(maps:get("lib", Opts, nil))),
    LibPfx = maps:get("lib-prefix", Opts, nil),
    O2 = maps:get("o2", Opts, nil),
    _Chk1 = case (is_list(OutObj) andalso (al_len(OutObj) > 0)) of
        true -> true;
        false -> error("xa-acr-compile-a64-obj-cli: missing --out-obj <path.o>")
    end,
    _Chk2 = case (is_list(FilePath) andalso (al_len(FilePath) > 0)) of
        true -> true;
        false -> error("xa-acr-compile-a64-obj-cli: missing --file <path.aln>")
    end,
    _ChkLtc = case (not al_null(maps:get("lib-tc", Opts, nil))) of
        true -> error(("Target error: --acr cannot be combined with --lib-tc=" ++ maps:get("lib-tc", Opts, nil)));
        false -> true
    end,
    _ChkW64 = case al_truthy(maps:get("win64-leaf-tier2", Opts, nil)) of
        true -> error("Target error: --acr cannot be combined with --win64-leaf-tier2");
        false -> true
    end,
    _Chk3 = xa_acr_a64_check_obj_target(Tgt),
    Forms = xa_obj_read_forms_loop([FilePath], nil),
    xa_acr_obj_write_outputs(
        Opts,
        OutObj,
        xa_acr_compile_a64_obj_td_fpc(
            Forms,
            _Chk3,
            O2,
            true,
            LibP,
            LibPfx,
            xa_obj_main_nursery_bytes_td(maps:get("gc-size", Opts, nil), _Chk3),
            maps:get("fp-contract", Opts, nil)
        )
    ).

%% Check that an AArch64 ASM IR list contains zero raw svc instructions.
% local
xa_acr_a64_ir_has_svc_p(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso (al_car(al_car(Ir)) =:= svc)) of
            true -> true;
            false -> xa_acr_a64_ir_has_svc_p(al_cdr(Ir))
        end
    end.

%% True when AArch64 ASM IR contains an `msr TPIDR_EL0` or an svc preceded by `movz x8, #n` for n in nums.
% local
xa_acr_a64_ir_bad_android_p(Ir, Nums, Prev) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso (al_car(al_car(Ir)) =:= 'msr-tpidr')) of
            true -> true;
            false -> case (al_pairp(al_car(Ir)) andalso
                (al_car(al_car(Ir)) =:= svc) andalso
                (is_list(Prev) andalso Prev =/= []) andalso
                (al_car(Prev) =:= movz) andalso
                (al_nth(1, Prev) =:= 8) andalso
                (not al_null(member(al_nth(2, Prev), Nums)))) of
                true -> true;
                false -> xa_acr_a64_ir_bad_android_p(al_cdr(Ir), Nums, al_car(Ir))
            end
        end
    end.

%% Check that Android uses permitted instructions and passes manifest and AIR verification.
% local
xa_acr_a64_st_android() ->
    AndTd = xa_tgt_lookup("aarch64-linux-android"),
    AndAsmIr = xa_acr_a64_full_asm_ir_for(AndTd),
    _AndIr = case al_truthy(xa_acr_a64_ir_bad_android_p(AndAsmIr, [220, 435, 425, 426, 427, 441], nil)) of
        true -> error("acr-a64-selftest: Android ACR ASM IR writes TPIDR_EL0 or issues a seccomp-blocked svc");
        false -> true
    end,
    AndMan = xa_acr_a64_manifest_for(AndAsmIr, AndTd),
    AndVr = xa_acr_validate_manifest(AndMan),
    _AndOk = case (not al_truthy(xa_acr_ok_p(AndVr))) of
        true -> error(("acr-a64-selftest: Android manifest failed: " ++ al_cdr(AndVr)));
        false ->
            Avv = al_cdr(AndVr),
            Araw = xa_air_rt_full_raw_and_lbl_map(),
            Asigs = xa_acr_merge_map(al_nth(2, Avv), al_nth(2, Araw)),
            _Alv = xa_acr_a64_lower_and_verify_opt(AndMan, al_nth(0, Avv), al_nth(1, Avv), Asigs, AndTd),
            true
    end,
    _AndOk.

%% Check that Darwin uses no svc instructions and passes manifest and AIR verification.
% local
xa_acr_a64_st_darwin() ->
    DarwinTd = xa_tgt_lookup("aarch64-apple-darwin"),
    DarwinAsmIr = xa_acr_a64_full_asm_ir_for(DarwinTd),
    _NoSvc = case al_truthy(xa_acr_a64_ir_has_svc_p(DarwinAsmIr)) of
        true -> error("acr-a64-selftest: Apple ACR ASM IR must contain zero svc instructions");
        false -> true
    end,
    DarwinMan = xa_acr_a64_manifest_for(DarwinAsmIr, DarwinTd),
    DarwinVr = xa_acr_validate_manifest(DarwinMan),
    _DOk = case (not al_truthy(xa_acr_ok_p(DarwinVr))) of
        true -> error(("acr-a64-selftest: Darwin manifest failed: " ++ al_cdr(DarwinVr)));
        false ->
            Dvv = al_cdr(DarwinVr),
            StockRaw = xa_air_rt_full_raw_and_lbl_map(),
            Dsigs = xa_acr_merge_map(al_nth(2, Dvv), al_nth(2, StockRaw)),
            _Dlv = xa_acr_a64_lower_and_verify_opt(DarwinMan, al_nth(0, Dvv), al_nth(1, Dvv), Dsigs, DarwinTd),
            true
    end,
    _DOk.

%% Check that polled CFGs verify and that poll bypasses fail closed.
% local
% !caps: !try
xa_acr_a64_st_cfg_cases() ->
    PosIr = [
        [lbl, "f_pos"],
        [bl, "rt_acr_poll"],
        [lbl, ".Lloop"],
        [bl, "rt_acr_poll"],
        ['subs-i', 0, 0, 1],
        [bcond, "gt", ".Lloop"],
        [ret]
    ],
    POk = xa_acr_verify_post_ra_cfg_a64("f_pos", PosIr),
    _M1 = xa_acr_a64_st_expect_cfg_err(
        "poll-free-loop",
        "f_bad_loop",
        [
            [lbl, "f_bad_loop"],
            [bl, "rt_acr_poll"],
            [lbl, ".Lloop"],
            ['subs-i', 0, 0, 1],
            [bcond, "gt", ".Lloop"],
            [ret]
        ]
    ),
    _M2 = xa_acr_a64_st_expect_cfg_err("unpolled-tail", "f_bad_tail", [[lbl, "f_bad_tail"], [b, "other_fn"]]),
    _M3 = xa_acr_a64_st_expect_cfg_err(
        "shield-bypass-dead-edge-into-pad",
        "f_shield",
        [
            [lbl, "f_shield"],
            ['adr-lbl', 0, 90000002],
            [bl, "rt_acr_poll"],
            [ret],
            [lbl, 90000001],
            [b, 90000002],
            [lbl, 90000002],
            [b, "other_fn"]
        ]
    ),
    _M4 = xa_acr_a64_st_expect_cfg_err(
        "polled-edge-into-pad",
        "f_polled_pad",
        [
            [lbl, "f_polled_pad"],
            ['adr-lbl', 0, 90000002],
            [bl, "rt_acr_poll"],
            [b, 90000002],
            [lbl, 90000002],
            [b, "other_fn"]
        ]
    ),
    M5Ir = [
        [lbl, "f_jt_missing"],
        [bl, "rt_acr_poll"],
        [lbl, ".Ldisp"],
        ['adr-lbl', 16, "xjtbl_9"],
        ['ldr-rx', 16, 16, 0, 1],
        [br, 16],
        [lbl, "xjta_1"],
        [ret],
        [lbl, "xjtb_2"],
        [b, ".Ldisp"]
    ],
    _M5 = xa_acr_a64_st_expect_cfg_err_jt(
        "jtbl-missing-table",
        "f_jt_missing",
        M5Ir,
        xa_sb_put("xjtbl_1", ["xjtb_2"], #{}),
        "missing from .data metadata"
    ),
    _M5e = xa_acr_a64_st_expect_cfg_err_jt(
        "jtbl-missing-table-empty-map",
        "f_jt_missing",
        M5Ir,
        #{},
        "missing from .data metadata"
    ),
    DtOk = xa_acr_verify_post_ra_cfg_a64(
        "f_dead_tramp",
        [
            [lbl, "f_dead_tramp"],
            [bl, "rt_acr_poll"],
            ['subs-i', 0, 0, 7],
            [bcond, "ne", 90000040],
            [b, 90000042],
            [lbl, 90000039],
            [b, 90000040],
            [lbl, 90000042],
            [b, "other_fn"],
            [lbl, 90000040],
            [bl, "rt_b_map_get_raw"],
            [b, 90000042]
        ]
    ),
    JtOk = xa_acr_verify_post_ra_cfg_a64_opts(
        "f_jt",
        [
            [lbl, "f_jt"],
            [bl, "rt_acr_poll"],
            ['adr-lbl', 16, "xjtbl_1"],
            ['ldr-rx', 16, 16, 0, 1],
            [br, 16],
            [lbl, "xjtb_2"],
            [b, "other_fn"],
            [lbl, "xjtb_3"],
            [ret]
        ],
        xa_sb_put("xjtbl_1", ["xjtb_2", "xjtb_3"], #{})
    ),
    case (not ((is_list(POk) andalso POk =/= []) andalso
        al_truthy(al_car(POk)) andalso
        (is_list(DtOk) andalso DtOk =/= []) andalso
        al_truthy(al_car(DtOk)) andalso
        (is_list(JtOk) andalso JtOk =/= []) andalso
        al_truthy(al_car(JtOk)))) of
        true -> error("acr-a64-selftest: positive CFG check failed");
        false -> true
    end.

%% Check frame-byte accounting, max-frame patching, and object target acceptance.
% local
% !caps: !try
xa_acr_a64_st_frame_guard() ->
    FgIr = [
        [lbl, "xfn_fg"],
        ['ldr-x', 16, 28, 504],
        ['cmp-sp', 31, 16],
        [bcond, "ls", "rt_sb_stack_err"],
        ['stp-pre', 29, 30, 31, -2],
        ['mov-rr', 29, 31],
        ['sub-i', 31, 31, 4095],
        ['sub-i12', 31, 31, 2],
        [bl, "rt_acr_poll"],
        [ret]
    ],
    Fb = xa_acr_a64_user_frame_bytes(FgIr, 16),
    ExpectedFb = (16 + (16 + (4095 + 8192))),
    Mf = xa_acr_a64_max_frame(xa_acr_a64_max_frame(0, FgIr), [[ret]]),
    Dn = xa_norm_insts(xa_acr_rt_data_ir()),
    Pd = xa_acr_a64_patch_max_frame(Dn, 54321, nil),
    Miss = al_try(fun() -> xa_acr_a64_patch_max_frame([[0, "acr_other"], [46, 0]], 1, nil) end),
    MissNil = al_try(fun() -> xa_acr_a64_patch_max_frame(nil, 1, nil) end),
    BadQ = al_try(fun() -> xa_acr_a64_patch_max_frame([[0, "acr_max_frame"], [0, "other"]], 1, nil) end),
    BadExt = al_try(fun() -> xa_acr_a64_user_frame_bytes([['sub-ext', 31, 31, 16]], 16) end),
    BadAext = al_try(fun() -> xa_acr_a64_user_frame_bytes([['add-ext', 31, 31, 16]], 16) end),
    BadSubr = al_try(fun() -> xa_acr_a64_user_frame_bytes([['sub-r', 31, 31, 16]], 16) end),
    BadSubsi = al_try(fun() -> xa_acr_a64_user_frame_bytes([['subs-i', 31, 31, 16]], 16) end),
    BadSubsi12 = al_try(fun() -> xa_acr_a64_user_frame_bytes([['subs-i12', 31, 31, 1]], 16) end),
    BadFlt = al_try(fun() -> xa_acr_a64_user_frame_bytes([['sub-i', 31, 31, 0.5]], 16) end),
    BadNeg = al_try(fun() -> xa_acr_a64_user_frame_bytes([['sub-i', 31, 31, -16]], 16) end),
    BadOvf = al_try(fun() -> xa_acr_a64_user_frame_bytes([['sub-i12', 31, 31, 1]], 1073741824) end),
    OkAnd = al_try(fun() -> xa_acr_a64_check_obj_target("aarch64-linux-android") end),
    OkAnd2 = al_try(fun() -> xa_acr_a64_check_obj_target("arm64-android") end),
    BadX64 = al_try(fun() -> xa_acr_a64_check_obj_target("x86-64-linux") end),
    BadWasm = al_try(fun() -> xa_acr_a64_check_obj_target("wasm32-wasi") end),
    case (not ((is_tuple(OkAnd) andalso element(1, OkAnd) =:= al_vec) andalso
        (al_at(OkAnd, 0) =:= ok) andalso
        al_truthy(xa_tgt_android_p(al_at(OkAnd, 1))))) of
        true -> error("acr-a64-selftest: aarch64-linux-android rejected by xa-acr-a64-check-obj-target");
        false -> case (not ((is_tuple(OkAnd2) andalso element(1, OkAnd2) =:= al_vec) andalso
            (al_at(OkAnd2, 0) =:= ok) andalso
            al_truthy(xa_tgt_android_p(al_at(OkAnd2, 1))))) of
            true -> error("acr-a64-selftest: arm64-android alias rejected by xa-acr-a64-check-obj-target");
            false -> case ((is_tuple(BadX64) andalso element(1, BadX64) =:= al_vec) andalso (al_at(BadX64, 0) =:= ok)) of
                true -> error("acr-a64-selftest: x86-64-linux accepted by xa-acr-a64-check-obj-target");
                false -> case ((is_tuple(BadWasm) andalso element(1, BadWasm) =:= al_vec) andalso (al_at(BadWasm, 0) =:= ok)) of
                    true -> error("acr-a64-selftest: wasm32-wasi accepted by xa-acr-a64-check-obj-target");
                    false -> case (not (Fb =:= ExpectedFb)) of
                        true -> error(("acr-a64-selftest: frame bytes " ++ (al_str(Fb) ++ (" != " ++ al_str(ExpectedFb)))));
                        false -> case (not (Mf =:= ExpectedFb)) of
                            true -> error(("acr-a64-selftest: max frame " ++ (al_str(Mf) ++ (" != " ++ al_str(ExpectedFb)))));
                            false -> case (not al_truthy(xa_acr_c_quad_after_p(Pd, "acr_max_frame", 54321))) of
                                true -> error("acr-a64-selftest: acr_max_frame was not patched");
                                false -> case ((is_tuple(Miss) andalso element(1, Miss) =:= al_vec) andalso (al_at(Miss, 0) =:= ok)) of
                                    true -> error("acr-a64-selftest: missing acr_max_frame label accepted");
                                    false -> case ((is_tuple(MissNil) andalso element(1, MissNil) =:= al_vec) andalso (al_at(MissNil, 0) =:= ok)) of
                                        true -> error("acr-a64-selftest: nil .data accepted");
                                        false -> case ((is_tuple(BadQ) andalso element(1, BadQ) =:= al_vec) andalso (al_at(BadQ, 0) =:= ok)) of
                                            true -> error("acr-a64-selftest: non-quad successor accepted");
                                            false -> case ((is_tuple(BadExt) andalso element(1, BadExt) =:= al_vec) andalso (al_at(BadExt, 0) =:= ok)) of
                                                true -> error("acr-a64-selftest: dynamic sub-ext sp update accepted");
                                                false -> case ((is_tuple(BadAext) andalso element(1, BadAext) =:= al_vec) andalso (al_at(BadAext, 0) =:= ok)) of
                                                    true -> error("acr-a64-selftest: dynamic add-ext sp update accepted");
                                                    false -> case ((is_tuple(BadSubr) andalso element(1, BadSubr) =:= al_vec) andalso (al_at(BadSubr, 0) =:= ok)) of
                                                        true -> error("acr-a64-selftest: dynamic sub-r sp update accepted");
                                                        false -> case ((is_tuple(BadSubsi) andalso element(1, BadSubsi) =:= al_vec) andalso
                                                            (al_at(BadSubsi, 0) =:= ok)) of
                                                            true -> error("acr-a64-selftest: dynamic subs-i sp update accepted");
                                                            false -> case ((is_tuple(BadSubsi12) andalso element(1, BadSubsi12) =:= al_vec) andalso
                                                                (al_at(BadSubsi12, 0) =:= ok)) of
                                                                true -> error("acr-a64-selftest: dynamic subs-i12 sp update accepted");
                                                                false -> case ((is_tuple(BadFlt) andalso element(1, BadFlt) =:= al_vec) andalso (al_at(BadFlt, 0) =:= ok)) of
                                                                    true -> error("acr-a64-selftest: fractional f64 immediate accepted");
                                                                    false -> case ((is_tuple(BadNeg) andalso element(1, BadNeg) =:= al_vec) andalso (al_at(BadNeg, 0) =:= ok)) of
                                                                        true -> error("acr-a64-selftest: negative sub-i immediate accepted");
                                                                        false -> case ((is_tuple(BadOvf) andalso element(1, BadOvf) =:= al_vec) andalso (al_at(BadOvf, 0) =:= ok)) of
                                                                            true -> error("acr-a64-selftest: >1GiB frame overflow accepted");
                                                                            false -> true
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Verify AArch64 inline preemption fast-path acceptance and fail-closed mutation rejection.
% local
% !caps: !try
xa_acr_a64_st_inline_poll() ->
    LoopSrc = [
        [lbl, "xfn_a64_ip"],
        [bl, "rt_acr_poll"],
        [lbl, ".Lhdr"],
        [bl, "rt_acr_poll"],
        ['subs-i', 0, 0, 1],
        [bcond, "ne", ".Lhdr"],
        [ret]
    ],
    InIr = xa_acr_inline_poll_a64(LoopSrc, "a64_ip"),
    Ok = xa_acr_verify_post_ra_cfg_a64("a64_ip", InIr),
    case (not ((is_list(Ok) andalso Ok =/= []) andalso (al_car(Ok) =:= true))) of
        true -> error("acr-a64-selftest: valid AArch64 inline poll loop rejected");
        false -> nil
    end,
    xa_acr_a64_st_expect_cfg_err(
        "a64-inline-wrong-off",
        "a64_ip_off",
        [
            [lbl, "xfn_a64_bo"],
            ['add-i12', 16, 28, 31],
            ['ldr-x', 17, 16, 0],
            ['subs-i', 17, 17, 1],
            ['str-x', 17, 16, 0],
            [bcond, "le", ".Lacr_p_0"],
            [lbl, ".Lacr_pr_0"],
            [b, "xfn_other"],
            [lbl, ".Lacr_p_0"],
            [bl, "rt_acr_poll_slow"],
            [b, ".Lacr_pr_0"]
        ]
    ),
    xa_acr_a64_st_expect_cfg_err(
        "a64-inline-wrong-cc",
        "a64_ip_cc",
        [
            [lbl, "xfn_a64_cc"],
            ['add-i12', 16, 28, 30],
            ['ldr-x', 17, 16, 0],
            ['subs-i', 17, 17, 1],
            ['str-x', 17, 16, 0],
            [bcond, "lt", ".Lacr_p_0"],
            [lbl, ".Lacr_pr_0"],
            [b, "xfn_other"],
            [lbl, ".Lacr_p_0"],
            [bl, "rt_acr_poll_slow"],
            [b, ".Lacr_pr_0"]
        ]
    ),
    xa_acr_a64_st_expect_cfg_err(
        "a64-inline-wrong-callee",
        "a64_ip_cal",
        [
            [lbl, "xfn_a64_cal"],
            ['add-i12', 16, 28, 30],
            ['ldr-x', 17, 16, 0],
            ['subs-i', 17, 17, 1],
            ['str-x', 17, 16, 0],
            [bcond, "le", ".Lacr_p_0"],
            [lbl, ".Lacr_pr_0"],
            [b, "xfn_other"],
            [lbl, ".Lacr_p_0"],
            [bl, "rt_acr_self"],
            [b, ".Lacr_pr_0"]
        ]
    ),
    xa_acr_a64_st_expect_cfg_err(
        "a64-inline-missing-str",
        "a64_ip_str",
        [
            [lbl, "xfn_a64_str"],
            ['add-i12', 16, 28, 30],
            ['ldr-x', 17, 16, 0],
            ['subs-i', 17, 17, 1],
            [bcond, "le", ".Lacr_p_0"],
            [lbl, ".Lacr_pr_0"],
            [b, "xfn_other"],
            [lbl, ".Lacr_p_0"],
            [bl, "rt_acr_poll_slow"],
            [b, ".Lacr_pr_0"]
        ]
    ),
    xa_acr_a64_st_expect_cfg_err(
        "a64-inline-wrong-res",
        "a64_ip_res",
        [
            [lbl, "xfn_a64_res"],
            ['add-i12', 16, 28, 30],
            ['ldr-x', 17, 16, 0],
            ['subs-i', 17, 17, 1],
            ['str-x', 17, 16, 0],
            [bcond, "le", ".Lacr_p_0"],
            [lbl, ".Lacr_pr_0"],
            [b, "xfn_other"],
            [lbl, ".Lacr_p_0"],
            [bl, "rt_acr_poll_slow"],
            [b, ".Lother"],
            [lbl, ".Lother"],
            [ret]
        ]
    ),
    true.

%% Verify AArch64 ACR manifests and runtime lowering, then check CFG and frame guards.
% !caps: (!jit !io !try)
xa_acr_selftest_a64() ->
    xa_acr_a64_st_android(),
    xa_acr_a64_st_darwin(),
    A64AsmIr = xa_acr_a64_full_asm_ir(),
    Man = xa_acr_a64_manifest(A64AsmIr),
    Vr = xa_acr_validate_manifest(Man),
    case (not al_truthy(xa_acr_ok_p(Vr))) of
        true -> error(("acr-a64-selftest: manifest validation failed: " ++ al_cdr(Vr)));
        false ->
            Vv = al_cdr(Vr),
            OptData = al_nth(0, Vv),
            OptRforms = al_nth(1, Vv),
            OptSigs = al_nth(2, Vv),
            StockRaw = xa_air_rt_full_raw_and_lbl_map(),
            MergedSigs = xa_acr_merge_map(OptSigs, al_nth(2, StockRaw)),
            OptFns0 = xa_air_rt_lower_routines(OptRforms, "aarch64", MergedSigs),
            OptFns = xa_air_l_fix_effects_opts(OptFns0, true),
            _AsmOk = xa_acr_a64_check_asm_calls(OptFns, xa_acr_man_asm_roots(Man)),
            OptLmod = xa_air_mk_mod(xa_acr_man_name(Man), OptData, OptFns, ["privileged"]),
            Ver = xa_air_verify_mod_opts(OptLmod, true),
            case al_null(al_nth(0, Ver)) of
                true -> error(("acr-a64-selftest: AIR verify failed: " ++ xa_be_a64_join_errs(al_nth(1, Ver))));
                false ->
                    _Cfg = xa_acr_a64_st_cfg_cases(),
                    _Ip = xa_acr_a64_st_inline_poll(),
                    _Frame = xa_acr_a64_st_frame_guard(),
                    ("acr-a64-selftest ok (" ++ al_str(xa_list_len(OptFns)) ++ " aarch64 routines, " ++ al_str(xa_list_len(xa_acr_man_asm_roots(Man))) ++ " asm roots, CFG + frame-guard verified)")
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

